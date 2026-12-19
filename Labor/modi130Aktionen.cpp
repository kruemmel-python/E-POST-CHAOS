#include "core.inc"
#include <iostream>
namespace operationTests {
using namespace modi;
int errors=0,tests=0;
void verify(bool ok,string name){
    ++tests;if(!ok){++errors;std::cerr<<"Fehler "<<name<<"  /  "<<rule<<"  Frame "<<frame<<std::endl;}
}
void reset(int id){
    saveFile.clear();preview=true;cpuShow=false;demo={};fourthStory=id==Story;opt={};
    opt.rule=id;opt.frequency=0;opt.chaos=opt.hazards=false;
    for(int j=0;j<4;j++){mode[j]=j%2+1;slot[j]=j;}
    begin();frame=93;
    for(int i=0;i<4;i++){p[i].x=240+i*243;p[i].y=535;p[i].inv=0;p[i].ground=0;}
}
void applications(){
    auto& d=run.shift;auto& w=d.field;auto& s=d.room;
    reset(Outing);run.count=5;busStep();verify(s.index==1,"Bus repariert");
    for(int j=0;j<6;j++){
        int id=tripDeck();p[0].x=centerOf(id);p[0].y=decks[id].y;d.lock=0;busStep();
    }
    verify(s.index==2&&escort(),"Kollegen gesammelt");
    reset(Contract);verify(w.remaining==64,"64 Teilnehmer");
    for(int i=0;i<64;i++)for(int j=0;j<i;j++)if(std::hypot(w.npc[i].x-w.npc[j].x,w.npc[i].y-w.npc[j].y)<26){
        verify(false,"Keine überlappenden Startplätze");
    }
    reset(CaptureCoffee);p[0].x=postGate(1);coffeeStep();
    verify(s.cash[0]==1,"Kaffee übernommen");p[0].x=postGate(0);coffeeStep();
    verify(d.score[0]==1,"Kaffee zurückgebracht");
    reset(Express);p[0].x=640;packageStep();verify(d.owner==0,"Paket aufgenommen");
    d.lock=0;p[0].inv=0;contacts.clear();Contact c{};c.owner=1;c.victim=0;contacts.push_back(c);arcadeContacts();contacts.clear();
    verify(d.owner==1,"Paket abgefangen");p[1].x=postGate(s.index);packageStep();
    verify(run.stats[1].points==1,"Abgefangene Lieferung");
    reset(Empire);Keys k{};k.guard=k.heavy=true;empireChoice(0,k);
    verify(s.cash[0]==2&&s.sector[1]==1,"Forschung investiert");
    frame=180;economy();verify(s.cash[0]>=3&&run.stats[0].points>0,"Umsatz und Wert");
    reset(Bean);releaseOrder(2);
    for(int i=0;i<3600;i++)packageStep();
    verify(arcadeDone()&&winner==2,"60 Sekunden Ballbesitz");
    reset(Ghosts);p[0].hp=0;p[0].x=322;
    for(int i=0;i<90;i++)guideGhost(0,{});
    k={};k.hit=true;guideGhost(0,k);
    verify(!shots.empty()&&s.index==1&&run.stats[0].points==1,"Geistermaschine bedient");
    reset(Inventory);p[0].x=postX(s.tools[0]-2);k={};k.guard=k.hit=true;inventoryInput(0,k);
    verify(run.stats[0].points==1,"Bestand gezählt");s.cool[0]=0;p[0].x=postX(3);int order=s.tools[1];
    k={};k.guard=k.hit=true;inventoryInput(0,k);verify(order!=s.tools[1],"Regal sabotiert");
    reset(OfficeKart);w.npc[0].x=464;w.npc[0].y=trackY((w.value%3+1)%4);
    k={};k.hit=true;drive(0,k);verify(w.npc[0].x==698,"Abkürzung");
    reset(Crumble);float x=p[0].x;
    for(int j=0;j<53;j++)decay();
    verify(needsRepair()&&!floorReady(0,x)&&p[0].ground==-1,"Boden bricht");
    repair();verify(!needsRepair()&&floorReady(0,x),"Hotfix repariert");
    leader=0;reset(Council);s.cash[1]=100;k={};k.guard=k.special=true;arcadeInput(1,k);
    verify(p[0].stun&&s.cash[1]==0,"Streik");
    reset(DebugTeam);verify(p[0].k==devId,"Entwickler führt Team");
    reset(Virus);s.cool[0]=0;p[1].x=p[0].x;infect();verify(side(1)==1&&run.count==2,"Montagvirus");
    reset(Golf);k={};k.hit=true;for(int j=0;j<33;j++)golfing(1,k);
    golfing(1,{});verify(s.cash[1]==1&&w.npc[1].vx>0&&w.npc[1].vy<0,"Abschlag");
    reset(Cable);p[0].vx=p[2].vx=0;cableStep();verify(p[0].vx>0&&p[2].vx<0,"Kabelzug");
    reset(Invisible);frame=216;arcadeStep();verify(invisible(0)&&w.npc[0].lock>0,"Fußspur");
    p[0].attack=1;verify(!invisible(0),"Schlag verrät Position");
    reset(SlowChaos);contacts.clear();contacts.push_back(c);arcadeContacts();contacts.clear();verify(slow==25,"Treffer bremst");
    reset(Pilot);w.npc[0].lock=0;k={};k.hit=true;pilotInput(0,k);
    verify(w.npc[4].hp>0,"Roboter feuert");
    reset(Marathon);demo.deep.room=2;roomPerk=3;begin();verify(d.wave==2&&s.level[3]==1,"Upgrade übernommen");
    reset(CompanyWar);d.score[0]=711;verify(arcadeDone()&&demo.map.blue==(1<<s.map.target),"Gebiet erobert");
}
void attacks(){
    reset(Story);
    auto& d=run.shift;auto& w=d.field;auto& b=run.chief;auto& s=d.room;
    d.mission=29;d.boss=32;w.signs=0;
    for(int type=23;type<=31;type++){
        shots.clear();
        verify(currentThreat()==type,"NACHTSCHICHT.EXE imitiert "+to_string(type));
        projectAttack(32,0);
        if(type==23||type==24)verify(!shots.empty(),"Espresso und Papier");
        if(type==25)verify(s.pace==2&&limit>6900,"Mehrarbeit");
        if(type==26)verify(s.level[0]==1&&p[0].glitch,"Abmahnung");
        if(type==27)verify(s.outcome==5&&w.cycle==74,"Pause");
        if(type==28){
            b.health=42;b.maximum=180;w.cycle=2;nightPulse();
            verify(b.health==83&&drop.id<0,"Paketaufbau");
        }
        if(type==29)verify(s.outcome==1,"Regelwechsel");
        if(type==30)verify(!floorReady(1),"Löschung");
        if(type==31)verify(s.outcome==4,"Compiler");
    }
    int rush=nightPower();w.signs=(1<<29)-1;
    verify(nightPower()<rush&&alliesAtNight(0)>0,"Wahl beeinflusst Spiel");
}
}
int main(){
    operationTests::applications();operationTests::attacks();
    std::cout<<operationTests::tests<<" Aktionen / "<<operationTests::errors<<" Fehler\n";
    return operationTests::errors?1:0;
}
