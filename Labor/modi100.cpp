#include "core.inc"
#include "modusablage.hpp"
#include <iostream>
#include <sstream>
// Run with Labor/Kern.ps1 -Job modi100. This test never opens a player profile.
namespace checks {
int errors=0,matches=0;
void expect(bool test,const string& name){
    if(test)return;
    std::cerr<<"FEHLER   "<<name<<"  /  "<<rule<<"  Frame "<<frame<<"\n";
    ++errors;
}
void desk(int count){
    for(int j=0;j<4;j++){mode[j]=j<count?3:0;slot[j]=(j+4)%castSize;}
    cpuShow=true;modi::preview=true;
}
void finishRound(){
    Keys keys[4]{};
    for(int tickId=0;tickId<12000&&scene==Round;tickId++)tick(keys);
    expect(scene==Result&&::desk::sheet.frozen,"Zeitlimit, Abrechnung");
    for(auto& f:p)expect(f.k>=0&&f.k<castSize&&std::isfinite(f.x)&&std::isfinite(f.y),"Spielfigur");
    ++matches;
}
void profile(){
    std::stringstream s;modi::pack(s,modi::demo);
    modi::Season restored;
    expect(modi::unpack(s,restored),"Laden nach Runde");
    std::stringstream copy;modi::pack(copy,restored);
    expect(copy.str()==s.str(),"Verlustfreier Spielstand");
    modi::demo=restored;
}
void campaign(int n){
    desk(n);
    opt={};opt.rule=Story;opt.expanded=true;
    modi::demo={};
    for(int j=0;j<11;j++){
        modi::decision=j%2;
        begin();
        expect(living()==n&&run.shift.mission==j&&stage==modi::rooms[j],"Kapitel und Team");
        expect(modi::battle()==bool(modi::encounters[j]),"Bossziel");
        finishRound();
        expect(run.passed&&winner>=0,"Story bestanden "+to_string(j));
        int next=min(j+1,10);
        expect(modi::demo.mission==next&&modi::demo.signatures==(next+1)/2,"Unterschriften");
        profile();
        startFilm();
        Keys keys[4]{};
        for(int i=0;i<750&&scene==Replay;i++)tick(keys);
        expect(scene==Result&&modi::demo.mission==next,"Rückkehr aus Zeitlupe ohne Fortschritt");
        if(!run.passed)break;
    }
}
void tournament(int size){
    desk(4);opt={};opt.rule=Cup;opt.stage=9;
    modi::demo={};modi::seedCup(modi::demo.cup,size);
    for(int duel=0;duel<size+8&&!modi::demo.cup.complete();duel++){
        auto prev=modi::demo.cup;
        begin();expect(living()==2&&stage==9,"Zweierduell");
        finishRound();
        if(winner>=0){
            int id=prev.entrant(winner==run.shift.seats[1]);
            auto now=modi::demo.cup;
            expect(now.played==prev.played+1&&now.field[size+prev.played]==id,"Sieger im nächsten Ast");
        }else expect(modi::demo.cup.played==prev.played,"Unentschieden wiederholen");
        profile();
    }
    expect(modi::demo.cup.complete()&&run.shift.charge,"Pokal vergeben");
}
void night(){
    desk(2);opt={};opt.rule=Night;opt.expanded=true;
    modi::demo={};int mask=0;
    for(int wave=1;wave<=30;wave++){
        if(wave>1)modi::demo.medals[(wave-2)%5]++;
        begin();
        expect(run.shift.wave==wave&&run.shift.boss==(wave%5?0:wave/5),"Wellenfolge");
        mask|=1<<run.shift.boss;
        finishRound();
        expect(run.passed&&modi::demo.wave==wave+1,"Nachtwelle "+to_string(wave));
        profile();
        if(!run.passed)break;
    }
    expect(mask==127,"Drohne und sechs Bosse");
}
void checksByMode(){
    desk(4);modi::demo={};
    for(int id=Cup;id<RuleCount;id++){
        opt={};opt.rule=id;opt.expanded=true;opt.seconds=60;
        begin();expect(onlyBots(),"Nur KI");
        if(id==Story||id==Night)expect(!enemy(0,3),"Koop-Team");
        if(modi::sides(id))expect(!enemy(0,2)&&enemy(1,2),"Teams");
        finishRound();
        if(id==Heist||id==Football)expect(run.shift.score[0]+run.shift.score[1]>0,"Zustellung bzw. Tor");
        if(id==Mole)expect(run.count==8||run.shift.charge==4||run.shift.last>=0,"Aktiver Sieg");
        if(id==Roulette)expect(slot[0]!=p[0].k,"Rollentausch");
    }
    cpuShow=false;
    for(int id=Cup;id<RuleCount;id++)for(int bits=0;bits<16;bits++){
        opt={};opt.rule=id;modi::demo={};
        for(int j=0;j<4;j++)mode[j]=(bits>>j)&1?3:0;
        begin();
        expect(onlyBots()&&living()>=(modi::coop(id)?1:id==Mole?3:2),"Leere und versetzte Plätze");
        if(modi::sides(id))expect(modi::firstSeat(0)>=0&&modi::firstSeat(1)>=0,"Kein leeres Team");
        if(id==Mole)expect(p[run.shift.hidden].mode!=0,"Geheime Rolle aktiv");
    }
}
}
int main(){
    saveFile.clear();
    using namespace checks;
    checksByMode();
    for(int n:{2,4})campaign(n);
    night();
    for(int n:{4,8,16,32})tournament(n);
    for(string bad:{"","EPOST_SCHICHT_1 1 4 2","EPOST_SCHICHT_1 0 0 1 0 0 0 0 0 4 1 0 1 0 2 0 3 2 4 3 0",
        "EPOST_SCHICHT_1 0 0 1 0 0 0 0 0 4 1 0 1 0 2 1 3 2 4 3 3","EPOST_SCHICHT_1 0 0 1 0 0 0 0 0 0 0 0 X"}){
        std::istringstream input(bad);modi::Season data;
        expect(!modi::unpack(input,data),"Defekter Spielstand");
    }
    std::cout<<matches<<" Spiele   /   "<<errors<<" Fehler\n";
    return errors?1:0;
}
