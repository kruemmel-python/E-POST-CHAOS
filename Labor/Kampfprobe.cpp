#include "Online/Serverkern.cpp"
#include "steuergriffe.hpp"
#include <iostream>
static int checks=0,errors=0;
void verify(bool ok,const char* msg){
    ++checks;if(!ok){std::cerr<<"FAIL "<<msg<<" frame "<<frame<<'\n';++errors;}
}
void resetFight(int n,bool modern=true){
    epc_lobby(Classic,5,1,3,90);combatAuthority=false;combatBuffer=n;
    opt.modern=modern;opt.chaos=opt.hazards=false;opt.frequency=0;
    mode[0]=1;mode[1]=2;slot[0]=0;slot[1]=1;epc_begin(21);frame=0;
    for(auto& h:griffe::held)h={};
    online::rollback::valid=0;
}
string canonical(){
    auto v=online::makeView(-1,true);std::ostringstream o;
    o<<v<<'/'<<frame<<'/'<<slow<<'/'<<nextEvent<<'/'<<rng;
    for(int i=0;i<4;i++){
        auto& f=p[i];auto& a=f.intent;
        for(int x:{f.mode,f.k,f.hp,f.stun,f.cd,f.attack,f.inv,f.charge,f.roll,f.block,f.parry,
            f.fatigue,f.airClock,f.held,f.lastLossTick,f.assistTime,f.breakTime,f.move,f.jumps,f.grip,
            int(f.rescue),a.kind,a.remaining,a.role,a.mode,int(online::pack(a.command)),int(a.air),
            int(a.ultimate),int(a.counter),int(a.skipped),int(desk::sheet.line[i].serial),f.inputFrame,f.inputNote,f.inputAction})
            o<<'/'<<x;
        o<<std::hexfloat<<'/'<<f.x<<'/'<<f.vx<<'/'<<f.y<<'/'<<f.vy;
    }
    return o.str();
}
string compare(bool late,int end){
    resetFight(5);p[1].mode=mode[1]=8;combatAuthority=true;p[1].cd=6;
    desk::sheet.id=735;
    for(int j=1;j<=end;++j){
        Keys k[4]{};k[1].hit=!late&&j==1;online::rollback::step(k);
    }
    if(late){
        Keys a{};a.hit=true;
        verify(online::rollback::change(1,1,735,a),"late accepted");
        verify(!online::rollback::change(1,1,735,a),"duplicate rejected");
    }
    return canonical();
}
int main(){
    for(int n:{0,1,5,8})for(bool modern:{false,true})for(bool hold:{false,true})
    for(int cd:{1,2,n+1,n+2})for(int kind:{0,1}){
        resetFight(n,modern);p[0].cd=p[1].cd=cd;
        Keys prev{};
        int counts[2]{},at[2]{};
        for(int j=0;j<90;j++){
            Keys raw{},k[4]{};
            if(hold||!j){raw.hit=kind==0;raw.special=kind==1;}
            for(int i:{0,1})k[i]=griffe::read(i,raw,prev);
            prev=raw;
            unsigned a=desk::sheet.line[0].serial,b=desk::sheet.line[1].serial;
            tick(k);
            for(int i:{0,1})if((i?b:a)!=desk::sheet.line[i].serial){counts[i]++;at[i]=j;}
        }
        for(int i:{0,1}){
            verify(counts[i]==int(cd<=n+1),"exact count");
            verify(!counts[i]||at[i]==cd-1,"earliest start");
        }
    }
    for(int n:{0,1,5,8}){
        resetFight(n);auto& f=p[0];f.ground=-1;f.y=534;f.vy=160;f.jumps=0;
        Keys k[4]{};k[0].jump=true;tick(k);k[0]={};tick(k);
        verify((f.vy<0)==(n>0),"landing jump");
    }
    Keys k[4]{};
    resetFight(5);p[0].cd=3;k[0].hit=true;tick(k);k[0]={};k[0].special=true;tick(k);k[0]={};tick(k);
    verify(skillsUsed[0]==1&&desk::sheet.line[0].serial==1,"latest command");
    resetFight(5);p[0].cd=2;k[0].special=true;tick(k);p[0].super=100;k[0]={};tick(k);
    verify(p[0].super==100&&!p[0].attack,"no stale ultimate");
    resetFight(5);p[0].cd=2;p[0].parry=2;k[0].hit=true;tick(k);k[0]={};tick(k);
    verify(!p[0].attack,"no expired counter");
    resetFight(5);p[0].cd=2;p[0].x=500;p[1].x=545;k[0].hit=k[0].guard=true;tick(k);k[0]={};tick(k);
    verify(p[0].move==15,"preserve throw");
    resetFight(5);p[0].cd=2;k[0].hit=k[0].guard=true;tick(k);k[0]={};tick(k);
    verify(!p[0].attack,"throw without target");
    resetFight(5);p[0].cd=3;p[0].ground=-1;p[0].x=100;k[0].special=true;tick(k);k[0]={};
    verify(!p[0].rescue&&p[0].move==2&&!p[0].intent.kind,"immediate rescue");
    resetFight(5);p[0].stun=12;p[0].super=30;k[0].guard=k[0].heavy=k[0].hit=true;tick(k);k[0]={};
    verify(p[0].breakTime==300&&!p[0].super&&!p[0].intent.kind,"immediate breaker");
    resetFight(5);p[0].cd=3;k[0].hit=true;tick(k);edge::reset();k[0]={};tick(k);tick(k);
    verify(!p[0].attack,"cancel");
    resetFight(5);slow=2;k[0].hit=true;tick(k);k[0]={};tick(k);
    verify(p[0].attack&&!p[0].intent.kind,"slow");
    resetFight(5);p[0].cd=3;k[0].hit=true;tick(k);k[0]={};Snapshot a{};snapshot(a);
    tick(k);tick(k);auto state=canonical();project(a);desk::sheet.line[0]={};tick(k);tick(k);
    verify(state==canonical(),"snapshot");
    for(int end:{2,5,6,9}){
        auto direct=compare(false,end);auto replay=compare(true,end);
        verify(direct==replay,"canonical correction");
    }
    std::cout<<checks<<" checks, "<<errors<<" errors\n";return errors?1:0;
}
