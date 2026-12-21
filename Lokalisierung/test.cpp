// g++ -std=c++20 -Wall -Wextra -Werror Lokalisierung/test.cpp -o test.exe
#include "core.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <stdexcept>
using namespace epci18n;
int main() {
    int checks=0;
    auto require=[&](bool ok,const char* key) {
        ++checks;
        if(!ok)throw std::runtime_error(string(key)+" / "+lastError());
    };
    fs::path dir=fs::temp_directory_path()/("epc-i18n-"+std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count()));
    require(fs::create_directory(dir),"temp");
    auto write=[&](string lang,string data) {
        std::ofstream out(dir/(lang+".txt"),std::ios::binary);
        out<<"@meta locale="<<lang<<"\n"<<data;
        out.close();require(out.good(),"write");
    };
    auto key=token("Pause"),cost=token("Kosten %0 €"),names=token("%0 hilft %1"),letters=token("%0 Briefe");
    require(token("hello")=="a430d84680aabd0b","FNV");
    require(token("A")!=token(" A"),"space");
    require(load(dir,"de-DE")&&lookup("Pause")=="Pause","German source");
    require(format("Kosten %0 €",{"23"})=="Kosten 23 €","source argument");
    write("en-GB",key+": Break\n"+cost+": Cost €%0\n"+names+": %1 gets help from %0\n"+
          token("Sonderzeichen")+": \\s@@a 100%%\\tOk\\n\\s\n"+token("Zusatz")+": @"+key+"!\n");
    write("pt-PT",key+": Pausa\n");
    write("pt-BR",names+": %0 ajuda %1\n");
    require(load(dir,"pt-BR")&&count()==1&&locale()=="pt-BR","load");
    require(contains("Pause")&&containsToken(key)&&!contains("abc"),"contains");
    require(lookup("Pause")=="Pausa"&&lookupToken(key)=="Pausa","fallback PT");
    require(lookup("Kosten %0 €",{"42"})=="Cost €42","fallback GB");
    require(lookup("%0 hilft %1",{key,"=abc"})==key+" ajuda =abc","literal names");
    require(lookup("Original")=="Original"&&missing()==3,"fallback DE");
    require(lookupToken("bad").empty(),"missing id");
    require(load(dir,"en-GB")&&missing()==0,"switch");
    require(lookup("Zusatz")=="Break!","inline");
    require(lookup("Sonderzeichen")==" @a 100%\tOk\n ","special");
    require(lookup("%0 hilft %1",{"A","B"})=="B gets help from A","argument order");
    require(!load(dir,"../en-GB")&&!load(dir,"fr-FR"),"bad name/file");
    write("fr-FR",key+": A\n"+key+": B\n");
    require(!load(dir,"fr-FR")&&lookup("Pause")=="Break","duplicate safe");
    write("fr-FR",key+": @"+key+"\n");
    require(!load(dir,"fr-FR")&&!lastError().empty(),"cycle");
    write("fr-FR",key+": \xc0\x80\n");
    require(!load(dir,"fr-FR"),"invalid UTF-8");
    write("fr-FR","@meta fallback=fr-FR\n"+key+": Pause\n");
    require(!load(dir,"fr-FR"),"fallback cycle");
    for(string lang:{"ja-JP","ko-KR","zh-CN","pl-PL","cs-CZ","uk-UA","ru-RU","fr-FR","ar-SA","pt-BR",
                     "de-DE","it-IT","en-US","pt-PT","nl-NL","da-DK","sv-SE","en-GB","es-ES","tr-TR"}){
        string variants=key+": "+lang+"\n"+token("Welt")+": 世界 • العالم • Мир • 안녕\n";
        for(string cat:{"zero","one","two","few","many","other"})
            variants+=letters+"{"+cat+"}: "+cat+" %0\n";
        write(lang,variants);
        require(load(dir,lang)&&lookup("Pause")==lang&&lookup("Welt")=="世界 • العالم • Мир • 안녕","switch");
        if(lang=="ar-SA")require(plural("%0 Briefe",2)=="two 2"&&plural("%0 Briefe",11)=="many 11","Arabic");
        if(lang=="ru-RU")require(plural("%0 Briefe",21)=="one 21"&&plural("%0 Briefe",22)=="few 22","Russian");
        if(lang=="pl-PL")require(plural("%0 Briefe",21)=="many 21","Polish");
        if(lang=="ja-JP")require(plural("%0 Briefe",1)=="other 1","Japanese");
    }
    std::atomic<bool> valid=true;
    std::thread reader([&]{
        for(int i=0;i<20000;++i){
            auto s=lookup("Pause");
            if(s!="tr-TR"&&s!="en-GB"&&s!="ja-JP")valid=false;
        }
    });
    for(int i=0;i<50;++i)if(!load(dir,i%2?"ja-JP":"en-GB"))valid=false;
    reader.join();
    require(valid,"parallel reads");
    reset();
    require(locale()=="de-DE"&&count()==0&&missing()==0,"reset");
    for(auto& file:fs::directory_iterator(dir))fs::remove(file.path());
    fs::remove(dir);
    std::cout<<checks<<" checks OK\n";
}
