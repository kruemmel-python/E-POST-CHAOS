#pragma once
#include "../KRVN/api/krvn.hpp"
namespace online::internet {
inline krvn::Context net;
inline bool active=false,relayOnly=true,ready=false,review=false,creating=false;
inline string broker,ticket,roomCode,claim;
inline bool v2=false;
inline bool shortValid(const string& s){
    return s.size()==10&&s.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ234567")==string::npos;
}
inline void clearRoom(){
    v2=false;roomCode.clear();claim.clear();
    net.title.clear();net.listed=false;net.limit=32;net.reclaimCode.clear();net.reclaimKey.clear();
}
inline Uint64 since=0,corrections=0;
inline string env(const char* key){
    auto p=SDL_getenv(key);return p?p:"";
}
inline bool begin(bool host,const string& pin,const string& password){
    net.ca=env("EPOST_KRVN_CA");
    auto path=env("EPOST_KRVN_MODE");
    net.mode=path.empty()?"auto":path;
    since=SDL_GetTicks();ready=false;
    if(v2&&host){
        net.reclaimCode=claim.empty()?"":roomCode;
        net.reclaimKey=claim;
    }
    active=host?net.create(broker,"EPOST14",pin,relayOnly,password):v2?net.joinCode(broker,"EPOST14",pin,roomCode,relayOnly,password):net.join(ticket,relayOnly,password);
    review=false;
    return active;
}
inline void end(bool preserve){
    if(active)net.stop();
    active=ready=review=false;
    if(!preserve){clearRoom();ticket.clear();broker.clear();creating=false;}
}
inline bool inspect(const string& text){
    if(text.size()>4096)return false;
    auto parsed=net.parse(text);
    if(parsed.app!="EPOST14"||parsed.broker.empty()||parsed.pin.size()!=64||
       parsed.pin.find_first_not_of("0123456789ABCDEFabcdef")!=string::npos)return false;
    clearRoom();ticket=text;broker=parsed.broker;
    creating=false;review=true;
    relayOnly|=parsed.relayOnly;
    return true;
}
inline int readStream(void* id,char* buf,int n){
    return net.read(*static_cast<uint32_t*>(id),buf,n);
}
inline int writeStream(void* id,const char* buf,int n){
    return net.write(*static_cast<uint32_t*>(id),buf,n);
}
}
