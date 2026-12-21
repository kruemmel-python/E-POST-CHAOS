#pragma once
// The KR project consists of a single C++ translation unit.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "i18Token/i18n_engine.cpp"
#include <mutex>
#include <string_view>

namespace epci18n {
using std::string;
using Args=std::vector<string>;
namespace fs=std::filesystem;
inline string token(const string& german) {
    std::uint64_t id=14695981039346656037ULL;
    for(unsigned char c:german) id=(id^c)*1099511628211ULL;
    string s(16,'0');
    for(int i=15;i>=0;--i){s[i]="0123456789abcdef"[id&15];id>>=4;}
    return s;
}

namespace detail {
struct Pack {
    string name;
    I18nEngine engine;
};
struct Bundle {
    string name="de-DE";
    std::vector<std::unique_ptr<Pack>> chain;
    mutable std::mutex guard;
    mutable std::unordered_set<string> misses;
    void miss(const string& id) const {
        if(name=="de-DE")return;
        std::lock_guard lock(guard);
        if(misses.size()<65536)misses.insert(id);
    }
};
inline std::atomic<std::shared_ptr<const Bundle>> active{std::make_shared<Bundle>()};
inline thread_local string error;
inline bool validUtf8(std::string_view text) {
    size_t i=0;
    while(i<text.size()){
        unsigned char c=text[i++];
        if(!c)return false;
        if(c<128)continue;
        if(c<194||c>244)return false;
        unsigned n=c<=223?1:c<=239?2:3;
        if(text.size()-i<n)return false;
        auto second=static_cast<unsigned char>(text[i]);
        if((c==224&&second<160)||(c==237&&second>=160)||
           (c==240&&second<144)||(c==244&&second>=144))return false;
        while(n--)if((text[i++]&192)!=128)return false;
    }
    return true;
}
inline bool validName(const string& s){
    return s.size()>=2 && s.size()<=35 && s.find_first_not_of(
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-0123456789")==string::npos;
}
inline string baseFallback(const string& lang) {
    if(lang=="pt-BR")return "pt-PT";
    if(lang=="en-GB"||lang=="de-DE")return {};
    return "en-GB";
}
inline bool read(const fs::path& path,Pack& p) {
    std::ifstream input(path,std::ios::binary);
    if(!input){error="IO "+p.name;return false;}
    string data((std::istreambuf_iterator<char>(input)),{});
    if(!validUtf8(data)){error="UTF-8 "+p.name;return false;}
    if(!p.engine.load_txt_catalog(std::move(data),true)){
        error=p.engine.get_last_error();return false;
    }
    auto& lang=p.engine.get_meta_locale();
    if(!lang.empty()&&lang!=p.name){error="locale "+p.name+" / "+lang;return false;}
    int rc=0;
    string report=p.engine.check_catalog_report(rc);
    if(rc){error=std::move(report);return false;}
    return true;
}
// Use integer cardinal forms for supported locales. Explicit {zero} is
// an optional text override. Non-integer values are formatted by the UI.
inline string category(const string& lang,int n) {
    if(n<0)return "other";
    if(lang=="ja-JP"||lang=="zh-CN"||lang=="ko-KR")return "other";
    int d=n%10,h=n%100;
    if(lang=="ar-SA"){
        if(n==0)return "zero";
        if(n==2)return "two";
        if(h>=3&&h<=10)return "few";
        if(h>=11)return "many";
    }
    if(lang=="cs-CZ"&&n>=2&&n<=4)return "few";
    if(lang=="pl-PL"||lang=="uk-UA"||lang=="ru-RU"){
        if(n==1||(lang!="pl-PL"&&d==1&&h!=11))return "one";
        if(d>=2&&d<=4&&!(h>=12&&h<=14))return "few";
        return "many";
    }
    if(n==0&&(lang=="fr-FR"||lang=="pt-BR"))return "one";
    if(n>0&&n%1000000==0&&(lang=="fr-FR"||lang=="pt-PT"||lang=="pt-BR"||
                             lang=="es-ES"||lang=="it-IT"))return "many";
    return n==1?"one":"other";
}
inline string render(const Bundle& activePack,const string& id,const Args& args,const int* n=nullptr) {
    Args escaped;
    escaped.reserve(args.size());
    // Usernames and numbers are always literal, even if they look like IDs.
    for(const auto& a:args)escaped.push_back("="+a);
    for(const auto& entry:activePack.chain) {
        auto& e=entry->engine;
        string key=id;
        if(n) {
            string variant=id+"{"+category(entry->name,*n)+"}";
            if(*n==0&&e.contains(id+"{zero}"))key=id+"{zero}";
            else if(e.contains(variant))key=variant;
            else if(e.contains(id+"{other}"))key=id+"{other}";
        }
        if(!e.contains(key)){if(entry->name==activePack.name)activePack.miss(id);continue;}
        auto text=e.translate(key,escaped);
        if(!text.empty()&&text.find("⟦arg:")==string::npos&&text.find("⟦RECURSION_LIMIT")==string::npos)
            return text;
    }
    activePack.miss(id);
    return {};
}
inline string literal(const string& pattern,const Args& args) {
    if(args.empty())return pattern;
    string out;
    for(size_t i=0;i<pattern.size();) {
        if(pattern[i]!='%'||i+1==pattern.size()){out+=pattern[i++];continue;}
        if(pattern[i+1]=='%'){out+='%';i+=2;continue;}
        size_t j=i+1,index=0;
        while(j<pattern.size()&&pattern[j]>='0'&&pattern[j]<='9'){
            if(index<=1000000)index=index*10+(pattern[j]-'0');
            ++j;
        }
        if(j>i+1&&index<args.size())out+=args[index];
        else out.append(pattern,i,j-i);
        i=j;
    }
    return out;
}
} // namespace detail

inline void reset(){
    detail::error.clear();
    detail::active.store(std::make_shared<detail::Bundle>());
}
inline string lastError(){return detail::error;}
inline string locale(){return detail::active.load()->name;}
inline size_t missing(){
    auto view=detail::active.load();
    std::lock_guard lock(view->guard);
    return view->misses.size();
}
inline std::vector<string> missingTokens(){
    auto view=detail::active.load();
    std::lock_guard lock(view->guard);
    std::vector<string> out(view->misses.begin(),view->misses.end());
    std::sort(out.begin(),out.end());
    return out;
}
inline size_t count(){
    auto view=detail::active.load();
    return view->chain.empty()||view->chain.front()->name!=view->name?0:view->chain.front()->engine.size();
}
inline bool load(const fs::path& folder,const string& requested){
    detail::error.clear();
    auto view=std::make_shared<detail::Bundle>();
    view->name=requested;
    string lang=requested;
    std::unordered_set<string> seen;
    while(!lang.empty()){
        if(!detail::validName(lang)||!seen.emplace(lang).second||seen.size()>8){
            detail::error="fallback "+lang;return false;
        }
        const auto path=folder/(lang+".txt");
        std::error_code ec;
        if(!fs::exists(path,ec)){
            if(ec||(lang==requested&&lang!="de-DE")){detail::error="IO "+lang;return false;}
            lang=detail::baseFallback(lang);
            continue;
        }
        auto entry=std::make_unique<detail::Pack>();
        entry->name=lang;
        if(!detail::read(path,*entry))return false;
        auto next=entry->engine.get_meta_fallback();
        view->chain.push_back(std::move(entry));
        if(lang=="de-DE")break;
        lang=next.empty()?detail::baseFallback(lang):next;
        if(lang=="de-DE")break;
    }
    detail::active.store(view);
    return true;
}
inline bool containsToken(const string& id){
    auto view=detail::active.load();
    for(const auto& entry:view->chain)if(entry->engine.contains(id))return true;
    return false;
}
inline bool contains(const string& german){return containsToken(token(german));}
inline string lookupToken(const string& id,const Args& args={}){
    return detail::render(*detail::active.load(),id,args);
}
inline string format(const string& german,const Args& args){
    if(german.empty())return {};
    auto view=detail::active.load();
    if(view->chain.empty())return detail::literal(german,args);
    string result=detail::render(*view,token(german),args);
    return result.empty()?detail::literal(german,args):result;
}
inline string lookup(const string& german){return format(german,{});}
inline string lookup(const string& german,const Args& args){return format(german,args);}
inline string plural(const string& german,int n,const Args& args={}){
    Args values=args.empty()?Args{std::to_string(n)}:args;
    auto view=detail::active.load();
    string result=detail::render(*view,token(german),values,&n);
    return result.empty()?detail::literal(german,values):result;
}
} // namespace epci18n
