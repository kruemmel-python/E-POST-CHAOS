// Portable Windows TLS provider. OpenSSL is linked statically into this DLL.
// No persistent keys, session tickets, trust store, config files or plaintext path.
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <openssl/x509v3.h>
#include <cstring>
#include <memory>
#include <climits>
#define API extern "C" __declspec(dllexport)
namespace {
SSL_CTX* context=nullptr;
struct Session{SSL* ssl;char expected[65]{},found[65]{};};
bool fingerprint(X509* cert,char* dest){
    unsigned char hash[EVP_MAX_MD_SIZE];unsigned len=0;
    if(!cert||!X509_digest(cert,EVP_sha256(),hash,&len)||len!=32)return false;
    const char* digits="0123456789ABCDEF";
    for(unsigned i=0;i<len;i++){dest[2*i]=digits[hash[i]>>4];dest[2*i+1]=digits[hash[i]&15];}
    dest[64]=0;return true;
}
int verify(X509_STORE_CTX* store,void*){
    auto ssl=static_cast<SSL*>(X509_STORE_CTX_get_ex_data(store,SSL_get_ex_data_X509_STORE_CTX_idx()));
    auto s=static_cast<Session*>(SSL_get_app_data(ssl));
    X509* leaf=X509_STORE_CTX_get0_cert(store);
    if(!s||!fingerprint(leaf,s->found)||X509_cmp_current_time(X509_get0_notBefore(leaf))>=0||
       X509_cmp_current_time(X509_get0_notAfter(leaf))<=0||X509_verify(leaf,X509_get0_pubkey(leaf))!=1)return 0;
    if(!s->expected[0]){SSL_set_retry_verify(ssl);return 1;}
    if(CRYPTO_memcmp(s->expected,s->found,64)!=0){
        X509_STORE_CTX_set_error(store,X509_V_ERR_APPLICATION_VERIFICATION);return 0;
    }
    X509_STORE_CTX_set_error(store,X509_V_OK);return 1;
}
int result(SSL* ssl,int n){
    if(n>0)return n;
    int e=SSL_get_error(ssl,n);
    if(e==SSL_ERROR_WANT_RETRY_VERIFY)return -2;
    return (e==SSL_ERROR_WANT_READ||e==SSL_ERROR_WANT_WRITE)?0:-1;
}
}
API void endRoom(){SSL_CTX_free(context);context=nullptr;}
API int newRoom(int host,char* pin){
    endRoom();
    if(!OPENSSL_init_ssl(OPENSSL_INIT_NO_LOAD_CONFIG,nullptr))return 0;
    context=SSL_CTX_new(host?TLS_server_method():TLS_client_method());
    if(!context||!SSL_CTX_set_min_proto_version(context,TLS1_3_VERSION))return 0;
    SSL_CTX_set_mode(context,SSL_MODE_ACCEPT_MOVING_WRITE_BUFFER);
    SSL_CTX_set_session_cache_mode(context,SSL_SESS_CACHE_OFF);
    if(!host){
        SSL_CTX_set_verify(context,SSL_VERIFY_PEER,nullptr);
        SSL_CTX_set_cert_verify_callback(context,verify,nullptr);return 1;
    }
    SSL_CTX_set_num_tickets(context,0);
    std::unique_ptr<EVP_PKEY,decltype(&EVP_PKEY_free)> key(EVP_PKEY_Q_keygen(nullptr,nullptr,"EC","prime256v1"),EVP_PKEY_free);
    std::unique_ptr<X509,decltype(&X509_free)> cert(X509_new(),X509_free);
    auto c=cert.get();
    if(!key||!c||!X509_set_version(c,2)||!ASN1_INTEGER_set(X509_get_serialNumber(c),1)||
       !X509_gmtime_adj(X509_getm_notBefore(c),-600)||!X509_gmtime_adj(X509_getm_notAfter(c),86400)||
       !X509_set_pubkey(c,key.get()))return 0;
    auto name=X509_get_subject_name(c);
    return X509_NAME_add_entry_by_txt(name,"CN",MBSTRING_ASC,(const unsigned char*)"E-POST CHAOS",-1,-1,0)&&
        X509_set_issuer_name(c,name)&&X509_sign(c,key.get(),EVP_sha256())>0&&
        SSL_CTX_use_certificate(context,c)&&SSL_CTX_use_PrivateKey(context,key.get())&&
        SSL_CTX_check_private_key(context)&&fingerprint(c,pin);
}
API void releaseLink(Session* s){if(s){SSL_free(s->ssl);delete s;}}
API Session* makeLink(unsigned long long socket,int host,const char* expected){
    if(!context||socket>INT_MAX)return nullptr;
    auto s=new Session{SSL_new(context)};
    if(!s->ssl||!SSL_set_fd(s->ssl,int(socket))||!SSL_set_app_data(s->ssl,s)){releaseLink(s);return nullptr;}
    if(host)SSL_set_accept_state(s->ssl);else SSL_set_connect_state(s->ssl);
    if(expected&&std::strlen(expected)==64)std::memcpy(s->expected,expected,65);
    return s;
}
API int handshake(Session* s,char* actual,int confirm){
    if(confirm&&s->found[0]&&!s->expected[0])std::memcpy(s->expected,s->found,65);
    ERR_clear_error();
    int r=result(s->ssl,SSL_do_handshake(s->ssl));
    if(r==-2)std::memcpy(actual,s->found,65);
    if(r>0&&(!SSL_is_init_finished(s->ssl)||SSL_version(s->ssl)<TLS1_3_VERSION||
        (!SSL_is_server(s->ssl)&&(!s->expected[0]||SSL_get_verify_result(s->ssl)!=X509_V_OK))))return -1;
    return r;
}
API int pull(Session* s,char* data,int n){ERR_clear_error();return result(s->ssl,SSL_read(s->ssl,data,n));}
API int push(Session* s,const char* data,int n){ERR_clear_error();return result(s->ssl,SSL_write(s->ssl,data,n));}
API const char* protection(Session* s){return SSL_get_cipher_name(s->ssl);}
