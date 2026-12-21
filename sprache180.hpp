#pragma once
#include <filesystem>
#include <sstream>
#include "Lokalisierung/core.hpp"
#include "Lokalisierung/zahlen.hpp"
namespace language {
inline constexpr const char* localeCodes[]={"de-DE","en-GB","en-US","fr-FR","es-ES","it-IT","pt-PT","pt-BR","nl-NL","pl-PL","cs-CZ","tr-TR","uk-UA","ru-RU","sv-SE","da-DK","ja-JP","zh-CN","ko-KR","ar-SA"};
inline constexpr const char* localeNames[]={"Deutsch","English (UK)","English (US)","Français","Español","Italiano","Português (Portugal)","Português (Brasil)","Nederlands","Polski","Čeština","Türkçe","Українська","Русский","Svenska","Dansk","日本語","简体中文","한국어","العربية"};
inline bool english=false;
inline int current=0;
inline int localeIndex(){return current;}
inline void (*inspect)(const string&,const string&,float,float,float,float,int)=nullptr;
inline std::filesystem::path localeFolder(){
    wchar_t file[32768]{};
    auto n=GetModuleFileNameW(nullptr,file,32768);
    if(!n||n>=32768)return {};
    auto dir=std::filesystem::path(file).parent_path();
    std::error_code ec;
    if(dir.filename()==L"KR_BUILD"&&!std::filesystem::is_directory(dir/L"Sprachen",ec))dir=dir.parent_path();
    return dir/L"Sprachen";
}
inline std::unordered_map<string,string> translated;
inline string translate(const string& s);
inline bool setLocale(int index){
    if(unsigned(index)>=std::size(localeCodes)||!epci18n::load(localeFolder(),localeCodes[index]))return false;
    current=index;english=index==1||index==2;
    translated.clear();
    if(r&&SDL_GetWindowFromID(1))if(auto window=SDL_GetRenderWindow(r))
        SDL_SetWindowTitle(window,("E-POST CHAOS - "+translate("Feierabend oder Eskalation!")).c_str());
    return true;
}
inline const wchar_t* fontFor(const std::wstring& text,int face){
    if(!face && (text.c_str()==std::wstring(L"E-POST") || text.c_str()==std::wstring(L"CHAOS")))return L"Impact";
    for(auto c:text){
        if(c>=0x0600&&c<=0x08ff)return L"Segoe UI";
        if(c>=0xac00&&c<=0xd7af)return L"Malgun Gothic";
        if(c>=0x3040&&c<=0x30ff)return L"MS Gothic";
        if(c>=0x3400&&c<=0x9fff)return current==16||text==L"日本語"?L"MS Gothic":L"Microsoft YaHei";
    }
    return face||current>=9?L"Segoe UI":L"Impact";
}
// Dynamic HUD lines combine captions, keyboard shortcuts, counters and personal names.
// Resolve the longest known caption first and preserve unknown spans byte for byte.
inline string compose(const string& text){
    if(epci18n::contains(text))return epci18n::lookup(text);
    string out;
    for(size_t pos=0;pos<text.size();){
        auto first=text.find_first_not_of(" \n\t/|:,+()[]",pos);
        if(first==string::npos){out+=text.substr(pos);break;}
        out+=text.substr(pos,first-pos);pos=first;
        auto limit=min(text.size(),pos+256);
        size_t end=limit==text.size()?limit:text.rfind(' ',limit);
        bool hit=false;
        for(int tries=0;tries<24&&end!=string::npos&&end>pos;++tries){
            auto part=text.substr(pos,end-pos);
            if(epci18n::contains(part)){out+=epci18n::lookup(part);pos=end;hit=true;break;}
            end=text.find_last_of(" \n\t/|:,+()[]",end-1);
        }
        if(!hit){
            end=min(text.size(),text.find_first_of(" \n\t/|:,+()[]",pos));
            out+=text.substr(pos,end-pos);pos=end;
        }
    }
    return out;
}
inline string translate(const string& s){
    if(s.empty()||(!current&&!english))return s;
    if(!current)return legacyEnglish(s);
    if(auto it=translated.find(s);it!=translated.end())return it->second;
    string result=compose(s);
    if(translated.size()>=16384)translated.clear();
    translated.emplace(s,result);return result;
}
}
