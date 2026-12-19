#include "core.inc"
#include <iostream>
namespace actionLab {
using namespace modi;
int errors=0,tests=0;
void test(bool condition,const string& name){
    ++tests;
    if(!condition){std::cerr<<"Fehler: "<<name<<' '<<rule<<"   "<<frame<<std::endl;++errors;}
}
void start(int id){
    cpuShow=false;saveFile.clear();preview=true;opt={};opt.chaos=false;opt.hazards=false;opt.frequency=0;opt.rule=id;
    for(int i=0;i<4;i++){mode[i]=i%2+1;slot[i]=i;}
    begin();frame=456;
    for(int i=0;i<4;i++){p[i].x=240+229*i;p[i].y=535;p[i].ground=0;p[i].inv=0;}
}
void behaviors(){
    auto& d=run.shift;auto& w=d.field;
    start(Weekend);
    d.x=w.npc[0].x;d.y=w.npc[0].y;w.deadline=600;
    rollChair(0,{},false);test(w.npc[0].hp==2&&w.task,"Samstagsmarke");
    w.npc[0].x=ringRadius()+5;w.npc[0].y=0;
    chairsDone();test(w.npc[0].hp==1&&p[0].hp,"Rettung am Rand");
    secret=2;start(Undercover);p[2].x=p[1].x=postX(1);
    Keys k{};k.guard=k.special=true;agentInput(2,k);
    test(w.lap[1]&&w.marker[2]==1&&d.charge==1,"Maulwurf stört unter Beobachtung");
    k={};k.guard=k.hit=true;agentInput(1,k);
    test(!w.lap[1]&&w.marker[2]==2,"Reparatur und Verdacht");
    p[0].x=p[2].x-7;p[1].x-=50;
    k={};k.guard=k.heavy=true;agentInput(0,k);
    test(shiftDone()&&winner>=0&&side(winner)==0,"Maulwurf enttarnt");
    start(Horror);d.x=240;d.y=492;int before=w.value;nightShift();
    test(w.value==before-1&&w.cycle>0,"Geist kostet Mut");
    w.cycle=0;int mask=0;strikeUnits(0,d.x,d.y,15,20,7,mask);test(w.cycle>0&&(mask&16),"Geist vertrieben");
    start(Bowling);p[0].face=1;k={};k.hit=true;pitch(0,k);
    for(int j=0;j<90;j++)bowlingStep();
    test(run.stats[0].points==6,"Strike durch drei Figuren");
    leader=2;start(Executive);
    test(d.leader==2&&p[2].hp==6&&p[0].hp==2&&side(1)==side(3),"Chef und drei Mitarbeiter");
    start(Lava);frame=422;p[0].y=296;lavaStep();
    test(run.stats[0].points==1&&!run.stats[1].points,"Kaffeegrenze");
    start(Endurance);w.marker[0]=1;k={};k.guard=k.hit=true;squadInput(0,k);
    test(w.power[0]==1&&!w.marker[0],"Kraft gewählt");
    w.marker[0]=1;k={};k.guard=k.heavy=true;squadInput(0,k);
    test(w.lap[0]==1&&!w.marker[0],"Tempo gewählt");
    w.marker[0]=1;k={};k.guard=k.special=true;squadInput(0,k);
    test(p[0].super==100&&!w.marker[0],"Pause gewählt");
    start(Timeline);battalion();
    test(d.wave==1&&w.remaining==4&&w.npc[3].id==p[3].k,"Vier frühere Ichs");
    start(Uprising);battalion();test(w.remaining>4&&w.npc[0].id!=w.npc[1].id,"Maschinentypen");
    start(Olympics);
    for(int i=0;i<10;i++){
        frame=720*i+1;gamesStep();
        test(d.wave==i+1&&sport()==i,"Disziplinwechsel");
    }
    w.timer[0]=3;w.timer[1]=2;w.timer[2]=1;w.timer[3]=0;awardSport();
    test(run.stats[0].points==3&&run.stats[1].points==2&&run.stats[2].points==1&&run.stats[3].points==0,"Medaillen");
    leader=0;start(Hide);p[1].x=propX(0);k={};k.guard=true;hiding(1,k);
    test(invisible(1),"Gegenstand");
    k={};k.hit=true;hiding(0,k);test(w.marker[1]==255&&run.stats[0].points==1,"Durchsucht");
    start(Cartel);
    for(int n=0;n<3;n++){
        p[0].x=brewStop(0,n);
        for(int j=0;j<(n==1?70:25);j++){k={};k.guard=true;distribution(0,k);}
        test(w.marker[0]==(n+1)%3,"Produktionsschritt");
    }
    test(run.stats[0].points==1,"Kaffee geliefert");
    start(Pong);d.x=w.npc[0].x+7;d.y=w.npc[0].y;d.vx=-6;d.vy=1;d.lock=0;
    k={};k.hit=true;paddle(0,k);pongStep();
    test(d.vx>7&&run.count==1&&run.stats[0].hits==1,"Beschleunigte Rückgabe");
    start(SpaceShift);k={};k.jump=true;modernInput(0,k);test(p[0].vy<0,"Schub hoch");
    k={};k.guard=true;modernInput(0,k);test(p[0].vy>0,"Schub runter");
    leader=0;start(Trainee);float old=speed(0);run.stats[0].hits=4;shiftFrame();
    test(speed(0)>old&&w.value==1&&p[0].super==100,"Beförderung nach vier Treffern");
}
void bosses(){
    thirdStory=true;secondStory=false;
    for(int j=0;j<25;j++)if(returns[j].boss){
        demo={};demo.third.chapter=j;start(Story);
        auto& d=run.shift;auto& b=run.chief;auto& w=d.field;
        b.aim=p[0].x;b.cycle=85;
        if(d.boss==15){int damage=16;test(returnHit(0,damage),"Reflexion");}
        if(d.boss==16){returnAttack(16,0);test(w.timer[0]>0,"Eintüten");}
        if(d.boss==17){
            returnAttack(17,0);int errors=int(shots.size());shots.clear();w.jobs=(1<<d.mission)-1;
            returnAttack(17,0);test(errors>int(shots.size()),"Frühere Fehler");
        }
        if(d.boss==18){returnAttack(18,0);test(w.cycle>0,"Schwärzung");}
        if(d.boss==19){drop={500,500,2,70};b.health-=50;int old=b.health;returnAttack(19,0);test(drop.id<0&&b.health>old,"Beschlagnahme");}
        if(d.boss==20){
            for(int i=0;i<4;i++){b.health=b.maximum*(4-i)/4;returnTick();test(w.value==(1<<i),"Hydraköpfe");}
        }
        if(d.boss==21){
            frame=300;returnTick();machine();test(w.value==99&&b.cycle==85,"99 Prozent");
            int damage=10;returnHit(0,damage);test(damage>=20,"Doppelschaden");
        }
        if(d.boss==22){returnAttack(22,0);test(shots.size()==4&&shots[0].vx*shots[3].vx<0,"Doppelklick");}
    }
}
}
int main(){
    using namespace actionLab;
    behaviors();actionLab::bosses();
    std::cout<<tests<<" Aktionsprüfungen / "<<errors<<" Fehler\n";
    return errors?1:0;
}
