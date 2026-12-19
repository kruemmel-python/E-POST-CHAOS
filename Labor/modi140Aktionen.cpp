#include "core.inc"
#include "modusablage.hpp"
#include <iostream>
#include <sstream>
namespace tests140{
using namespace modi;
int errors=0,checks=0;
void check(bool state,const string& name){
    ++checks;
    if(!state){++errors;std::cerr<<"Fehler "<<name<<" in Modus "<<rule<<" Frame "<<frame<<std::endl;}
}
void stand(int i,float x){
    auto& f=p[i];f.x=x;f.y=535;f.ground=0;f.wait=0;f.stun=0;f.inv=0;f.hp=max(1,f.hp);
}
void start(int id){
    saveFile.clear();preview=true;cpuShow=false;demo={};opt={};opt.expanded=true;
    opt.rule=id;
    for(int i=0;i<4;i++){mode[i]=1;slot[i]=i+2;}
    begin();frame=61;
    for(int i=0;i<4;i++)stand(i,208);
    check(scene==Round&&rule==id,"Start mit Menschen");
}
void strike(int col){
    stand(0,mondayDesk(col));Keys k{};k.hit=true;officeInput(0,k);
}
void actions(){
    auto& d=run.shift;auto& w=d.field;auto& s=d.room;auto& pts=run.stats[0].points;
    start(MailAll);check(!enemy(0,1)&&w.value==10,"Gemeinsamer Posteingang");
    frame=1;officeTick();float x=w.npc[0].x;stand(0,x);p[0].attack=2;officeTick();
    check(run.count>=1&&pts>=1,"Brief abgewehrt");
    start(MovingDay);stand(0,640);officeTick();check(s.tools[0]&&speed(0)<1,"Möbel tragen");
    p[0].stun=1;officeTick();check(!s.tools[0],"Treffer lässt Möbel fallen");
    stand(0,640);officeTick();stand(0,furniture(0));officeTick();check(pts==1,"Möbel abgeliefert");
    start(Negotiate);frame=60;stand(0,311);stand(1,311);officeTick();check(!d.score[0]&&!d.score[1],"Tisch blockiert");
    frame=120;stand(1,969);officeTick();check(d.score[0]==1&&d.score[1]==1,"Zwei freie Tische");
    start(MadMonday);stand(0,mondayDesk(s.index));officeTick();
    Keys key{};key.move=1;officeInput(0,key);check(key.move==-1,"Gespiegelte Bewegung");
    for(int n=0;n<48;n++){stand(0,mondayDesk(s.index));officeTick();}
    key.hit=true;officeInput(0,key);check(key.jump&&!key.hit,"Sprung und Schlag vertauscht");
    start(RemoteHell);frame=60;stand(0,camera(0));officeTick();check(pts==1,"Kamera aktiv");
    s.tail[0]=1;officeTick();check(!s.tail[0]&&pts==1,"Router offline");
    stand(0,640);p[0].attack=1;officeTick();check(s.tail[0]>100,"Router repariert");
    start(PaperRoll);stand(0,640);officeTick();check(d.owner==0,"Rolle aufgenommen");
    stand(0,postGate(0));officeTick();check(pts==1&&d.owner==-1,"Rolle abgegeben");
    start(ParcelStack);
    for(int i=0;i<3;i++){s.tail[0]=1;stand(0,mondayDesk(i));officeTick();}
    check(pts==3&&shots.size()>=3&&!s.sector[0],"Volle Reihe und Paketattacke");
    start(ShiftBoss);strike(nextDesk(0));check(pts==1&&s.level[0]==1,"Richtiges Schichtziel");
    s.cool[0]=0;strike((nextDesk(0)+1)%3);check(!pts,"Falsches Schichtziel");
    start(MopRun);frame=90;officeTick();check(pts==1,"Saubere Schuhe");
    stand(0,spotlight());officeTick();check(!pts&&s.cool[0],"Nasse Schuhe");
    for(int id:{Theft,FakeSick}){
        start(id);frame=1;stand(0,982);officeTick();check(s.tools[0],"Abholung");
        stand(0,spotlight());p[0].guarding=true;officeTick();check(s.tools[0],"Schutz durch Block");
        p[0].guarding=false;officeTick();check(!s.tools[0]&&s.cool[0],"Wache entdeckt Spieler");
        frame=220;s.cool[0]=0;stand(0,982);officeTick();stand(0,296);officeTick();
        check(!pts&&!s.tools[0]&&s.cool[0],"Kontrolle am Ausgang");
        // Repeat the checkpoint crossing with the guard held, isolating the visiting-hours rule.
        frame=221;s.cool[0]=0;stand(0,982);officeTick();stand(0,296);p[0].guarding=true;officeTick();
        if(id==FakeSick){check(!pts&&s.tools[0],"Visite blockiert Ausgang");frame=315;officeTick();}
        check(pts==1&&!s.tools[0],"Ausgang erreicht");
    }
    start(Interview);strike(nextDesk(0));s.cool[0]=0;strike(nextDesk(0));check(pts==1,"Eine Antwort je Frage");
    start(Brew);for(int i=0;i<3;i++){s.cool[0]=0;strike(nextDesk(0));}
    check(pts==1&&!s.level[0],"Kaffee fertig");
    start(SecretParty);frame=40;strike(nextDesk(0));check(!pts,"Zu früh");
    frame=80;strike(nextDesk(0));check(pts==1,"Im Takt");
    start(Twins);check(p[0].k==p[1].k&&p[0].k==p[3].k&&enemy(0,1),"Doppelgänger");
    start(DeveloperWar);check(p[0].k==devId&&p[0].hp==6&&enemy(0,1)&&!enemy(1,2),"Ein Entwickler gegen drei");
    frame=306;p[0].super=0;officeTick();check(p[0].super==24,"Hotfix");
    p[0].hp=0;check(officeEnd()&&winner>0,"Teamsieg");
}
void recordsTest(){
    Season s;std::istringstream prior("EPOST_SCHICHT_4 0 0 1 0 0 0 0 0 3 0 0 0 0 0 30 55 37 1 2 0 0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0");
    check(unpack(prior,s)&&s.fourth.chapter==30&&s.endings4==2&&!s.fifth.chapter,"Migration 1.3");
    for(int votes:{19,20})for(int rescues:{19,20}){
        demo={};preview=true;demo.fifth.chapter=39;demo.fifth.tasks=rescues;demo.fifth.votes=votes;decision=1;
        mondayStart();run.shift.field.task=false;mondaySave();
        int expected=(votes==20?1:0)+(rescues==20?2:0);
        check(demo.endings5==(1<<expected)&&demo.fifth.chapter==40,"Ende "+to_string(expected));
        decision=0;mondayStart();run.shift.field.task=true;mondaySave();
        check((demo.endings5&8)&&demo.fifth.votes==votes&&demo.fifth.tasks==rescues,"Finale ohne Doppelzählung");
    }
    demo.fifth.tasks=40;
    std::stringstream s5;pack(s5,demo);check(!unpack(s5,s),"Ungültige Rettungszahl abgewiesen");
}
}
int main(){
    rng.seed(17014);
    tests140::actions();tests140::recordsTest();
    std::cout<<tests140::checks<<" Aktions- und Speicherprüfungen / "<<tests140::errors<<" Fehler\n";
    return tests140::errors?1:0;
}
