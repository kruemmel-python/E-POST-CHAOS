// g++ -std=c++20 -Wall -Wextra -Werror Lokalisierung/qa.cpp -o qa.exe
#include "core.hpp"
#include <iostream>
#include <map>
#include <regex>

namespace {
using namespace epci18n;
using Catalog=std::unordered_map<string,string>;
using Slots=std::multiset<int>;
Slots slots(const string& s){
    Slots ids;
    for(size_t i=0;i+1<s.size();++i){
        if(s[i]!='%')continue;
        if(s[i+1]=='%'){++i;continue;}
        if(s[i+1]<'0'||s[i+1]>'9')continue;
        int n=0;
        while(i+1<s.size()&&s[i+1]>='0'&&s[i+1]<='9'){
            if(n<=1000000)n=n*10+s[i+1]-'0';
            ++i;
        }
        ids.insert(n);
    }
    return ids;
}
bool readCatalog(const fs::path& dir,const string& name,Catalog& out){
    detail::Pack p;
    p.name=name;
    if(!detail::read(dir/(name+".txt"),p)){
        std::cerr<<name<<" "<<lastError()<<"\n";return false;
    }
    if(p.engine.get_meta_locale()!=name){
        std::cerr<<name<<" missing @meta locale\n";return false;
    }
    out=p.engine.entries();
    return true;
}
}
int main(int argc,char** argv){
    using namespace epci18n;
    const auto folder=argc>1?fs::path(argv[1]):fs::path("Sprachen");
    Catalog base;
    if(!readCatalog(folder,"de-DE",base))return 2;
    std::map<string,Slots> expected;
    for(const auto& [id,s]:base) expected[id]=slots(s);
    std::regex key("[a-f0-9]{16}(\\{(zero|one|two|few|many|other)\\})?");
    std::cout<<"locale;entries;missing;unexpected;empty;placeholders;malformed;identical;errors\n";
    int failures=0;
    for(string lang:{"de-DE","en-GB","en-US","fr-FR","es-ES","it-IT","pt-PT","pt-BR","nl-NL","pl-PL",
                     "cs-CZ","tr-TR","uk-UA","ru-RU","sv-SE","da-DK","ja-JP","zh-CN","ko-KR","ar-SA"}){
        Catalog data;
        if(!readCatalog(folder,lang,data)){
            ++failures;std::cout<<lang<<";0;"<<base.size()<<";0;0;0;0;0;1\n";continue;
        }
        int absent=0,unexpected=0,empty=0,mismatch=0,malformed=0,same=0;
        auto flag=[&](int& n,const string& id,const char* why){
            ++n;std::cerr<<lang<<" "<<id<<" "<<why<<"\n";
        };
        for(auto& [id,sourceSlots]:expected){
            auto it=data.find(id);
            if(it==data.end()){flag(absent,id,"missing");continue;}
            if(lang!="de-DE"&&it->second==base.at(id))++same;
            if(sourceSlots!=slots(it->second))flag(mismatch,id,"placeholders");
        }
        for(const auto& [id,s]:data){
            if(!base.contains(id)){
                auto root=id.substr(0,id.find('{'));
                // Additional target-language plural variants are legitimate.
                auto ref=expected.find(root+"{other}");
                if(ref==expected.end())ref=expected.find(root);
                if(id==root||ref==expected.end())flag(unexpected,id,"unexpected");
                else if(ref->second!=slots(s))flag(mismatch,id,"placeholders");
            }
            if(s.find_first_not_of(" \n\r\t")==string::npos)flag(empty,id,"empty");
            if(!std::regex_match(id,key)||s.find("�")!=string::npos||s.find("⟦")!=string::npos)
                flag(malformed,id,"malformed");
        }
        int errors=absent+unexpected+empty+mismatch+malformed;
        if(!load(folder,lang)){++errors;std::cerr<<lang<<" "<<lastError()<<"\n";}
        std::cout<<lang<<';'<<data.size()<<';'<<absent<<';'<<unexpected<<';'<<empty<<';'<<mismatch
                 <<';'<<malformed<<';'<<same<<';'<<errors<<"\n";
        if(errors)++failures;
    }
    return failures?1:0;
}
