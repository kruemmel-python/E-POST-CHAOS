#include "core.inc"
#include "modusablage.hpp"
#include <iostream>
#include <sstream>
namespace validation {
int games=0,errors=0,checks=0;
void expect(bool ok,const string& name){
    ++checks;
    if(ok)return;
    std::cerr<<"Fehler  "<<name<<"  /  "<<rule<<"  Frame "<<frame<<"\n";
    ++errors;
}
void seats(int n){
    saveFile.clear();modi::preview=true;
    cpuShow=false;
    for(int j=0;j<4;j++){mode[j]=j<n?3:0;slot[j]=j;}
}
void round(bool detailed=true){
    expect(scene==Round&&onlyBots(),"KI-Start");
    Keys keys[4]{};
    auto& d=run.shift;auto& w=d.field;
    int faceMask=0,bossMask=0,events=0,first=d.owner,archived=0;
    float initialRadius=modi::ringRadius();
    for(int j=0;j<12000&&scene==Round;j++){
        tick(keys);
        if(frame<=0)continue;
        if(rule==Dice)faceMask|=1<<w.value;
        if(rule==HotParcel&&d.owner>=0&&first!=d.owner){first=d.owner;++events;}
        if(rule==Rush)bossMask|=1<<d.boss;
        if(modi::secretRoom())++archived;
    }
    if(rule==Dice)expect(faceMask==63,"Alle sechs Würfelregeln");
    if(rule==HotParcel)expect(events>0,"Paket weitergereicht");
    if(rule==Royale){
        expect(w.remaining==1&&modi::ringRadius()<initialRadius,"Ein Überlebender im verkleinerten Kreis");
        expect(d.invoice==15*85,"Drehstuhl-Schaden");
    }
    if(rule==Zombie||rule==Defense)expect(run.passed&&w.value>0&&run.count==(rule==Zombie?6:7),"Verteidigung überlebt");
    if(rule==Detective)expect(winner>=0&&w.marker[winner]==2,"Zwei Zeugenaussagen bis zur Festnahme");
    if(rule==Canteen)expect(run.stats[0].points+run.stats[1].points>0,"Kontrollierte Zeit");
    if(rule==Forklift)expect(winner>=0&&w.lap[winner]==3,"Drei Runden gefahren");
    if(rule==Precision)expect(winner>=0&&w.marker[winner]==10,"Zehn bewegliche Ziele");
    if(rule==Rush)expect(run.passed&&bossMask==32766&&d.wave==14,"Alle 14 Bosse in Folge");
    if(w.found)expect(archived>0&&w.token==3,"Geheimraum durch drei Treffer gelöst");
    expect(scene==Result&&::desk::sheet.frozen,"Zeitlimit und Abrechnung");
    for(auto& f:p)expect(f.k>=0&&f.k<castSize&&std::isfinite(f.x)&&std::isfinite(f.y),"Spielfigur");
    if(detailed)std::cout<<rule<<" C"<<d.mission<<" win="<<winner<<" frame="<<frame<<" boss="<<d.boss<<"/"<<run.chief.health
        <<" wave="<<d.wave<<" done="<<run.count<<" value="<<w.value<<" quest="<<w.task<<"/"<<w.found
        <<" npc="<<w.remaining<<" rival="<<w.rival<<" score="<<run.stats[0].points<<"/"<<run.stats[1].points<<std::endl;
    ++games;
}
void campaign(int n){
    seats(n);modi::secondStory=true;
    opt={};opt.rule=Story;opt.expanded=true;
    modi::demo={};
    for(int id=0;id<15;id++){
        modi::decision=id%2;
        begin();
        expect(modi::blackout()&&run.shift.mission==id&&stage==modi::seasonTwo[id].room,"Kapitel");
        round(false);
        expect(run.passed&&modi::demo.second.chapter==id+1&&modi::demo.mission==0,"Kapitel geschafft");
        if(!run.passed)break;
        std::stringstream s;modi::pack(s,modi::demo);
        modi::Season restored;
        expect(modi::unpack(s,restored),"Laden nach Runde");
        std::stringstream copy;modi::pack(copy,restored);
        expect(copy.str()==s.str(),"Verlustfreier Spielstand");
        modi::demo=restored;
    }
    auto& q=modi::demo.second;
    expect(q.chapter==15&&q.secrets!=0&&q.tasks!=0&&q.votes==0x5555,"Geheimraum, Nebenmission und Entscheidungen");
    std::cout<<"Koop mit "<<n<<" Plätzen, Kapitel "<<q.chapter<<", Archive "<<std::popcount(unsigned(q.secrets))<<std::endl;
}
void edgeCases(){
    using namespace modi;
    seats(2);opt={};opt.chaos=false;opt.frequency=0;opt.hazards=false;
    // Controlled fixtures verify physical actions independent of the full KI runs.
    opt.rule=Zombie;mode[0]=1;mode[1]=2;begin();
    auto& g=run.shift.field;
    p[0].x=barricadeX(0);p[0].y=535;p[0].ground=0;
    int start=g.token;
    Keys key{};key.guard=key.hit=true;
    defenseInput(0,key);expect(g.token==start-3&&g.marker[0]>0,"Barrikade bezahlt und aufgestellt");
    key={};key.guard=key.special=true;defenseInput(0,key);
    expect(g.lap[0]==1&&g.token==start-8,"Werkzeug bezahlt und verbessert");
    p[1].x=p[0].x;p[1].hp=1;fall(1);expect(!p[1].hp,"Ausgeschiedener Kollege");
    key={};key.guard=key.heavy=true;defenseInput(0,key);expect(p[1].hp==1&&p[1].wait>0,"Wiederbelebung");
    opt.rule=Defense;begin();
    p[0].x=barricadeX(0);p[0].y=535;
    for(int j=0;j<3;j++){key={};key.guard=key.hit=true;defenseInput(0,key);}
    expect(run.shift.field.power[0]==3,"Anlage bis Stufe drei");
    opt.rule=Detective;begin();
    auto& caseData=run.shift.field;
    p[0].x=suspectX(0);p[0].y=535;
    key={};key.guard=key.hit=true;detectiveInput(0,key);
    caseData.timer[0]=0;key={};key.guard=key.hit=true;detectiveInput(0,key);
    expect(caseData.marker[0]==1,"Derselbe Zeuge gibt keinen zweiten Hinweis");
    p[0].x=suspectX(1);key={};key.guard=key.hit=true;detectiveInput(0,key);
    expect(caseData.marker[0]==2,"Zweiter Zeuge");
    p[0].x=suspectX((caseData.rival+1)%4);caseData.timer[0]=0;
    key={};key.guard=key.heavy=true;detectiveInput(0,key);
    expect(run.shift.last<0&&caseData.timer[0]>0&&!caseData.marker[0],"Fehlverdacht kostet Zeit");
    opt.rule=Precision;preview=false;begin();
    for(int j=0;j<10;j++){
        frame=60+30*j;float x,y;targetPoint(0,x,y);
        int mask=0;run.shift.field.timer[0]=0;
        objectiveHit(0,x,y,40,40,12,mask);
        expect((mask&16)&&run.shift.field.marker[0]==j+1,"Echter Zielkontakt");
    }
    evaluate();
    expect(scene==Result&&winner==0&&career.second.precision==frame,"Bestzeit lokal");
    int best=career.second.precision;
    seats(4);begin();round(false);expect(career.second.precision==best,"KI ohne Profiländerung");
    Field progress;
    expect(endings(progress)==0,"Alleingang");
    progress.signs=31;expect(endings(progress)==1,"Mittelweg");
    progress.signs=1023;expect(endings(progress)==2,"Team");
    progress.jobs=63;progress.secrets=7;expect(endings(progress)==3,"Geheimes Ende");
    Season legacy;
    std::istringstream old("EPOST_SCHICHT_1 8 6 1 0 0 0 0 0 0 0 0");
    expect(unpack(old,legacy)&&legacy.mission==8&&legacy.signatures==6&&!legacy.second.chapter,"Migration 1.0");
    for(string invalid:{"EPOST_SCHICHT_2 0 0 1 16 0 0 0 0 0 0 0 0 0 0 0 0 0","EPOST_SCHICHT_2 0 0 1 2 4 0 0 0 0 0 0 0 0 0 0 0 0"}){
        std::istringstream stream(invalid);
        expect(!unpack(stream,legacy)&&legacy.mission==8,"Beschädigter Fortschritt wird verworfen");
    }
}
}
int main(){
    using namespace validation;
    for(int count:{2,4}){
        seats(count);
        for(int id=Zombie;id<RuleCount;id++){
            opt={};opt.rule=id;opt.expanded=true;opt.stage=id%arenaCount;
            begin();round();
        }
    }
    for(int n:{2,4})campaign(n);
    edgeCases();
    std::cout<<games<<" Spiele / "<<checks<<" Kriterien / "<<errors<<" Fehler\n";
    return errors?1:0;
}
