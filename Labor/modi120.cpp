#include "core.inc"
#include "modusablage.hpp"
#include <iostream>
#include <sstream>
namespace thirdLab {
int tests=0,errors=0;
void verify(bool ok,string label){
    ++tests;
    if(!ok){std::cerr<<"Fehler "<<label<<"  /  "<<rule<<"  Frame "<<frame<<std::endl;++errors;}
}
void bots(int n){
    saveFile.clear();modi::preview=true;cpuShow=true;
    for(int i=0;i<4;i++){mode[i]=i<n?3:0;slot[i]=i;}
}
void shift(){
    Keys keys[4]{};
    for(int j=0;j<12000&&scene==Round;j++)tick(keys);
    verify(scene==Result&&desk::sheet.frozen&&frame<=limit,"Abrechnung");
}
void campaign(int n){
    using namespace modi;
    rng.seed(971+n);bots(n);opt={};opt.rule=Story;opt.expanded=true;
    thirdStory=true;secondStory=false;demo={};
    if(n==3){cpuShow=false;mode[0]=1;mode[3]=3;}
    unsigned machines=0;int entered=0;
    for(int chapter=0;chapter<25;chapter++){
        int serial=storyTextSerial;
        decision=chapter%2;begin();
        verify(rebellion()&&run.shift.mission==chapter&&stage==returns[chapter].room,"Kapitelstart");
        verify(storyTextSerial==serial+1&&!storyText.empty(),"Dialogtext");
        auto& d=run.shift;auto& w=d.field;
        if(d.boss)machines|=1u<<(d.boss-15);
        shift();
        bool passed=run.passed&&demo.third.chapter==chapter+1;
        verify(passed,"Koop-Kapitel "+to_string(chapter+1));
        std::cout<<chapter+1<<" KI="<<n<<" Sieg="<<passed<<" Ziel="<<run.count<<" Boss="<<d.boss
            <<" KP="<<run.chief.health<<" Neben="<<w.task<<" Archiv="<<w.found<<" Frames="<<frame<<std::endl;
        if(!passed)break;
        if(w.found)++entered;
        std::stringstream s;pack(s,demo);Season restored;
        verify(unpack(s,restored),"Speicherstand laden");std::stringstream t;pack(t,restored);
        verify(t.str()==s.str(),"Verlustfreier Stand");demo=restored;
    }
    verify(machines==255&&demo.third.chapter==25&&demo.seen>0,"Acht Bosse und ein Ende");
    verify(!demo.second.chapter&&demo.third.votes==0x1555555&&entered>0,"Getrennte Entscheidungen und Archive");
}
void features(){
    using namespace modi;
    std::istringstream old("EPOST_SCHICHT_2\n3 2 2\n5 15 7 2 521 1\n1 0 0 0 0\n0 0 0\n");
    Season s;verify(unpack(old,s)&&s.mission==3&&s.second.precision==521&&s.third.chapter==0&&s.wave==2,"1.1 laden");
    std::istringstream bad("EPOST_SCHICHT_3 0 0 1 0 0 0 0 0 2 24 33554431 0 0 0 0 0 0 0 0 0 0 0");
    verify(!unpack(bad,s)&&s.second.precision==521,"Unmögliche Wahlmaske ablehnen");
    int outcomes=0;
    for(int k=0;k<4096;k++){
        Field a;a.signs=int(scramble(k)&0x1ffffff);a.secrets=k%2?146:0;
        outcomes|=1<<finale(a);
    }
    verify(outcomes==255,"Alle acht Enden erreichbar");
    bots(4);thirdStory=false;opt={};opt.hazards=false;opt.chaos=false;opt.frequency=0;
    opt.rule=Weekend;begin();
    verify(run.shift.field.remaining==32,"32 Stühle");
    for(int i=0;i<32;i++)verify(run.shift.field.npc[i].hp==1,"Teilnehmer");
    shift();verify(run.shift.field.remaining==1&&run.shift.invoice==31*85,"Letzter Samstag");
    for(int id=Undercover;id<RuleCount;id++){
        opt.rule=id;begin();shift();
        std::cout<<rules[id]<<"  Sieg "<<winner<<" Wert "<<run.shift.field.value<<" Runde "<<run.shift.wave<<" Punkte "<<run.stats[0].points<<std::endl;
        if(coop(id))verify(run.passed,"KI besteht Koop");
        if(id==Olympics)verify(run.shift.wave==10&&run.stats[0].points>0,"Zehnkampf");
        if(id==Pong)verify(run.count>0&&std::max(run.shift.score[0],run.shift.score[1])>0,"Paketwechsel mit Tor");
        if(id==Cartel)verify(winner>=0&&run.stats[winner].points==4,"Vollständige Kaffeeversorgung");
        if(id==Bowling)verify(run.stats[0].points+run.stats[1].points>0,"Bowling-Treffer");
    }
}
}
int main(){
    using namespace thirdLab;
    campaign(2);campaign(3);campaign(4);features();
    std::cout<<tests<<" Kriterien / "<<errors<<" Fehler\n";
    return errors?1:0;
}
