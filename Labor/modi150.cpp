#include "core.inc"
#include "modusablage.hpp"
#include <iostream>
#include <sstream>
namespace nightLab {
using namespace modi;
int errors=0,tests=0;
void verify(bool ok,string name){
    ++tests;
    if(!ok){std::cerr<<"Fehler "<<name<<"  /  "<<rule<<"  Frame "<<frame<<std::endl;++errors;}
}
void seats(int n){
    saveFile.clear();preview=true;cpuShow=true;demo={};opt={};opt.expanded=true;
    for(int i=0;i<4;i++){mode[i]=i<n?3:0;slot[i]=i;}
}
void play(){
    Keys keys[4]{};
    for(int t=0;t<25000&&frame<10800&&scene==Round;t++)tick(keys);
    verify(scene==Result&&desk::sheet.frozen,"Runde abgerechnet");
}
void persist(){
    std::stringstream s;pack(s,demo);Season copy;verify(unpack(s,copy),"Laden");
    std::stringstream t;pack(t,copy);verify(s.str()==t.str(),"Verlustfreier Stand");demo=copy;
}
void stories(int n){
    for(int v=0;v<6;v++){
        seats(n);opt.rule=Story;secondStory=v==1;thirdStory=v==2;fourthStory=v==3;fifthStory=v==4;sixthStory=v==5;
        int chapters=std::array<int,6>{11,15,25,30,40,60}[v];
        unsigned mask=0;int attempts=0,completed=0;
        for(int id=0;id<chapters;id++){
            bool passed=false;
            for(int retry=0;retry<5&&!passed;retry++){
                decision=(id+retry)%2;
                begin();verify(run.shift.mission==id,"Kapitelnummer");
                if(v==5&&run.shift.boss)mask|=1u<<(run.shift.boss-45);
                if(v==3&&run.shift.boss)mask|=1u<<(run.shift.boss-23);
                if(v==4&&run.shift.boss)mask|=1u<<(run.shift.boss-35);
                ++attempts;play();persist();
                if(run.passed){passed=true;++completed;}
                std::cout<<"Buch "<<v+1<<" KI "<<n<<" Kapitel "<<id+1<<" Sieg "<<run.passed<<" Ziel "<<run.count<<" Boss "<<run.shift.boss<<" KP "<<run.chief.health<<" Frames "<<frame<<std::endl;
            }
            if(!passed)break;
        }
        verify(completed==chapters,"Vollständiger Durchlauf "+to_string(v+1));
        if(v==5)verify(mask==4095&&demo.endings6&&demo.sixth.chapter==60,"Zwölf Zeitbosse und Abschluss");
        if(v==4)verify(mask==1023&&demo.endings5&&demo.fifth.chapter==40,"Zehn Montagsbosse und Abschluss");
        if(v==3)verify(mask==1023&&demo.endings4&&demo.fourth.chapter==30,"Alle zehn Bosse und Abschluss");
        std::cout<<"Bilanz "<<v+1<<"  "<<n<<" KI  "<<completed<<" Kapitel / "<<attempts<<" Versuche"<<std::endl;
    }
}
void longPlay(){
    seats(4);opt.rule=Story;launchDay=true;begin();
    unsigned stagesSeen=0;
    Keys keys[4]{};
    for(int t=0;t<25000&&frame<10800&&scene==Round;t++){
        tick(keys);stagesSeen|=1u<<run.shift.room.index;
    }
    verify(stagesSeen==8191&&run.passed&&scene==Result&&run.shift.boss==33,"Alle 13 Tagesphasen und Stefan");
    verify(!demo.fourth.chapter,"Arbeitstag getrennt");
    seats(4);opt.rule=CompanyWar;
    for(int i=0;i<14&&!captured(demo.map);i++){
        begin();play();persist();
    }
    verify(captured(demo.map)&&demo.map.rounds>=5&&demo.map.rounds<=9,"Vollständiger Firmenkrieg");
    seats(4);opt.rule=Marathon;
    for(int i=0;i<8;i++){
        begin();verify(run.shift.wave==i+1,"Raumfortschritt");play();persist();
        if(!run.passed)break;
    }
    verify(demo.deep.room==9&&demo.deep.best==8,"Zwei prozedurale Bossräume");
    seats(2);opt.rule=Cup;seedCup(demo.cup,64);
    for(int i=0;i<80&&!demo.cup.complete();i++){
        begin();play();persist();
    }
    verify(demo.cup.complete()&&demo.cup.played==63&&demo.cup.field[126]<64,"64er-Pokal");
}
void coverage(){
    seats(2);opt.rule=Story;sixthStory=true;
    demo.sixth={32,12,16,0,0};demo.fork=demo.sixth;demo.branch=demo.forked=true;
    demo.fork.chapter=53;demo.fork.votes=29;persist();
    begin();verify(run.shift.mission==53&&run.shift.sixth&&run.shift.field.found,"Kopie ausgewählt");
    verify(demo.sixth.chapter==32&&demo.sixth.votes==12,"Original unverändert");
    for(int e=0;e<8;e++){
        begin();run.shift.mission=59;run.shift.field.signs=(e&1)?32:20;
        run.shift.field.jobs=(e&2)?16:11;run.shift.choice=(e&4)!=0;
        tuesdaySave();persist();
        verify(demo.endings6==(2<<e)-1&&demo.sixth.chapter==32&&demo.fork.chapter==60,"Alternatives Ende "+to_string(e));
    }
    int endings=0;
    for(unsigned i=0;i<8192;i++)endings|=1<<midnightEnding(int(scramble(i)&0x3fffffff));
    verify(endings==4095,"Alle zwölf Enden erreichbar");
    std::istringstream prior("EPOST_SCHICHT_3 4 2 1 5 15 7 2 521 2 25 2181038 7 2 3 0 0 0 0 0 0 0 0");
    Season s;verify(unpack(prior,s)&&s.mission==4&&s.second.precision==521&&s.third.chapter==25&&s.seen==3&&!s.fourth.chapter,"Migration 1.2");
    std::istringstream bad("EPOST_SCHICHT_4 0 0 1 0 0 0 0 0 3 0 0 0 0 0 29 1073741823 0 0 0");
    verify(!unpack(bad,s)&&s.mission==4,"Defekter Stand");
}
}
int main(){
    using namespace nightLab;
    rng.seed(49871);nightLab::stories(2);nightLab::stories(4);longPlay();coverage();
    std::cout<<tests<<" Kriterien / "<<errors<<" Fehler\n";return errors?1:0;
}
