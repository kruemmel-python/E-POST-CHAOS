#pragma once
namespace course {
struct Backup { Options rules; int modes[4],roles[4],mission;bool show; } old;
int step=-1,jumps=0,delay=0;
constexpr int path[]={8,9,10,11,2,12,3,13,4,6,5,7};
int lesson=-1;
bool intro(){return lesson>=0;}
constexpr int lessons=int(std::size(path));
bool passed=false,walk=false,rescued=false,first=false,again=false;
const string title[]={"Finde deinen Arbeitsplatz","Der Kaffee ist fertig!","Kollege im Weg","Beschwerde abwehren",
    "Retourensendung","Fast Feierabend","Jetzt reicht’s!","Probezeit bestehen",
    "Nach links laufen","Nach rechts laufen","Springen","Doppelsprung","Ladeschlag","Ausweichrolle"};
void stop(){
    if(step<0)return;
    step=lesson=-1;scene=Lobby;opt=old.rules;cpuShow=old.show;chapter=old.mission;
    std::copy_n(old.modes,4,mode);std::copy_n(old.roles,4,slot);
    desk::listener=nullptr;delay=0;
}
void event(const desk::Event& e){
    if(step<0||delay)return;
    if(e.actor==0){
        if(e.effect==desk::Jumped)++jumps;
        if(e.effect==desk::Jumped&&(step==10||(step==11&&jumps>=2)))passed=true;
        if(e.effect==desk::Start&&e.move==desk::Rescue)rescued=true;
        if(e.effect==desk::Land){
            passed|=(step==0&&walk&&jumps&&p[0].ground==1)||(step==1&&jumps>=2&&p[0].ground==3)||
                 (step==5&&rescued&&p[0].ground>=0);
            jumps=0;
        }
        if(e.effect==desk::Landed&&e.target==1){
            if(step==12&&e.move==desk::Heavy&&p[0].strength>=20)passed=true;
            passed|=(step==2&&e.move==desk::Punch)||(step==4&&e.move==desk::Throw&&e.guarded);
            if(step==6){
                first|=e.move==desk::Skill;
                passed|=first&&e.move==desk::Ultimate;
            }
        }
    }
    if(step==3&&e.effect==desk::Blocked&&e.target==0&&e.actor==1)passed=true;
}
void restart(){
    opt={};opt.music=old.rules.music;opt.rule=step==7?Classic:Practice;
    opt.stage=5;opt.lives=1;opt.frequency=0;opt.chaos=false;opt.difficulty=0;
    slot[0]=0;slot[1]=1;mode[1]=3;mode[2]=mode[3]=0;cpuShow=false;
    begin();desk::listener=event;
    walk=passed=rescued=first=false;delay=jumps=0;
    if(step==7)return;
    frame=0;auto& a=p[0];auto& b=p[1];
    a.x=step==0?505:step==5?108:620;b.x=step<=1||step==5||(step>=8&&step!=12)?990:665;
    if(step==5){a.y=569;a.ground=-1;a.super=100;frame=-90;}
    if(intro()&&(step==3||step==4||step==5))frame=-150;
}
void enter(int m,bool tutorial=false){
    if(step>=0)return;
    old.rules=opt;old.mission=chapter;old.show=cpuShow;
    std::copy_n(mode,4,old.modes);std::copy_n(slot,4,old.roles);
    lesson=tutorial?0:-1;
    step=tutorial?path[0]:book.station%8;mode[0]=m;again=false;restart();
}
void next(){
    if(intro()){
        if(++lesson==lessons){stop();return;}
        step=path[lesson];
    }else if(++step==8){stop();return;}
    again=false;restart();
}
void before(Keys* keys){
    if(step<0||step==7)return;
    walk|=p[0].ground>=0&&keys[0].move!=0&&!p[0].stun;
    keys[1]={};
    keys[1].hit=step==3&&frame==52;
    keys[1].guard=step==4&&frame<=85;
    if(step==8||step==9)keys[0]=Keys{keys[0].move};
    if(step==11&&p[0].ground>=0)jumps=0;
}
void after(){
    if(step<0)return;
    if(step==8&&p[0].x<=530)passed=true;
    if(step==9&&p[0].x>=710)passed=true;
    if(step==13&&p[0].roll>0)passed=true;
    if(step==7&&scene==Result){passed=winner==0;scene=Round;delay=95;}
    if(step==6&&first&&!passed&&p[0].super!=100&&!p[0].attack){
        auto& b=p[1];b={};b.k=1;b.mode=3;b.x=clamp(p[0].x+45*p[0].face,217.f,1060.f);
        b.y=535;b.ground=0;p[0].vx=0;p[0].super=100;p[0].cd=0;
    }
    if(passed){
        if(!intro()){book.station=step+1;bookDirty=true;}
        delay=80;
    }else if(step!=7&&(p[0].wait||p[1].wait||frame>(step==3?74:step==4?85:intro()?1800:360)))delay=60;
}
bool hold(){
    if(step<0||!delay)return false;
    if(!--delay){
        if(passed)next();
        else {again=true;restart();}
    }
    return true;
}
}
