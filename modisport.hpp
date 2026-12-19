#pragma once
// Golf and combat vehicles deliberately use the same positions and timing on
// clients, in the live simulation and on the replay timeline.
constexpr const char* fleet[]={"Bürostuhl","Hubwagen","Gabelstapler"};
constexpr const char* mechs[]={"Reinigungsroboter","Räumpanzer","Laderoboter"};
int ride(int i){return clamp(run.shift.room.level[i],0,2);}
float courseY(int i){return 195.f+i*115;}
float deskAt(int hole){return 481.f+hole*94;}
float flagAt(int hole){return 1047.f-hole*47;}
void prepareSport(){
    auto& d=run.shift;auto& w=d.field;
    limit=5400;
    for(int i=0;i<4;i++)if(d.activeSeats&(1<<i)){
        auto& u=w.npc[i];u.id=slot[i];u.hp=1;u.x=234;u.y=courseY(i);
        if(rule==Pilot){
            u.x=292.f+i*227;u.y=381.f+(i%2?109:-117);
            u.hp=ride(i)==1?155:ride(i)==2?133:105;
            u.lock=53;
        }
    }
}
void golfing(int i,Keys k){
    auto& w=run.shift.field;auto& u=w.npc[i];auto& r=run.shift.room;
    int hole=w.lap[i];if(hole>=3)return;
    float ground=courseY(i),target=flagAt(hole),barrier=deskAt(hole);
    p[i].x=u.x-30;p[i].y=ground;
    if(u.lock){--u.lock;return;}
    bool rest=abs(u.vx)<.04f&&u.y==ground;
    if(rest){
        int& force=w.power[i];
        if(p[i].mode==3){
            float remaining=target-u.x;
            k.move=remaining<0?-1:1;
            unsigned wobble=scramble(roundKey^unsigned((i+1)*2707+hole*1291+r.cash[i]*139));
            int spread=max(2,8-opt.difficulty/2);
            int variation=int(wobble%(spread*2+1))-spread;
            int charge=clamp(int((abs(remaining)-80)/13.7f)+variation,5,55);
            // A short putt cannot clear a desk. Hit a lofted shot when the
            // parcel has come to rest directly behind the obstacle.
            bool blocked=(u.x-barrier)*(target-barrier)<0;
            if(blocked)charge=max(36,charge);
            k.hit=force<charge;
            k.special=!blocked&&abs(remaining)<99;
        }
        if(k.move)r.tail[i]=k.move<0?1:0;
        if(k.hit&&force<55){++force;return;}
        if(!force&&!k.special)return;
        float speed=k.special?3.7f:2.f+force*.23f;
        u.vx=speed*(r.tail[i]?-1:1);u.vy=k.special?-1.4f:-4.6f-force*.057f;
        ++r.cash[i];force=0;tone(744,284,.08f);
    }
    float before=u.x;u.x+=u.vx;u.vy+=.38f;u.y+=u.vy;
    if(u.y>ground){u.y=ground;u.vy=0;u.vx*=.952f;}
    if(u.x>1110||u.x<202){u.vx=-u.vx*.6f;u.x=clamp(u.x,202.f,1110.f);}
    if((before-barrier)*(u.x-barrier)<=0&&u.y>ground-31&&u.vy>=0){
        u.x=barrier-sign(u.vx)*3;u.vx=-u.vx*.49f;
        burst(barrier,ground-29,red,"ABPRALL",5);
    }
    if(abs(u.x-target)<32&&u.y>ground-18&&abs(u.vx)<7){
        ++w.lap[i];run.stats[i].points=w.lap[i];r.tools[i]=frame;
        u.x=234;u.y=ground;u.vx=u.vy=0;u.lock=39;r.tail[i]=0;
        burst(target,ground-36,gold,"LOCH!",8);
    }
}
bool golfEnd(){
    auto& d=run.shift;auto& w=d.field;
    bool complete=true;int best=-999999,winnerId=-1;
    for(int i=0;i<4;i++)if(p[i].mode){
        if(w.lap[i]<3)complete=false;
        int value=(1000*w.lap[i]-d.room.cash[i])*6000-d.room.tools[i];
        if(value>best){best=value;winnerId=i;}else if(value==best)winnerId=-1;
    }
    if(!complete&&frame<limit)return false;
    winner=winnerId;return true;
}
void pilotInput(int i,Keys k){
    auto& d=run.shift;auto& w=d.field;auto& s=d.room;
    auto& u=w.npc[i];auto& shell=w.npc[i+4];int kind=ride(i);
    if(u.lock)--u.lock;
    if(s.cool[i])--s.cool[i];
    int target=-1;float span=1890;
    for(int j=0;j<4;j++)if(i!=j&&w.npc[j].hp){
        auto& q=w.npc[j];float distance=std::hypot(q.x-u.x,q.y-u.y);
        if(distance<span){span=distance;target=j;}
    }
    if(target<0)return;
    float dx=w.npc[target].x-u.x,dy=w.npc[target].y-u.y;
    if(p[i].mode==3){
        k={};k.move=abs(dx)>93?sign(dx):0;k.jump=dy<-23;k.guard=dy>23;
        k.hit=true;k.special=span<143;
    }
    float speed=kind==1?1.47f:kind==2?1.94f:2.55f;
    u.x=clamp(u.x+k.move*speed,235.f,1045.f);u.y=clamp(u.y+(int(k.guard)-int(k.jump))*speed,203.f,520.f);
    p[i].x=u.x;p[i].y=u.y;p[i].face=sign(dx);
    if(k.hit&&!u.lock&&!shell.hp){
        shell={};float v=kind==1?6.8f:8.5f;
        shell.vx=v*dx/max(span,1.f);shell.vy=v*dy/max(span,1.f);
        shell.x=u.x;shell.y=u.y;shell.hp=140;u.lock=kind==1?76:49;
    }
    if(k.special&&!s.cool[i]){
        s.cool[i]=178;
        if(kind==0)s.tools[i]=72;
        else if(kind==1){s.tools[i]=48;u.hp=min(155,u.hp+17);}
        else{u.x=clamp(u.x+sign(dx)*68,220.f,1060.f);s.tools[i]=23;}
        burst(u.x,u.y-50,tags[i],kind==0?"SAUGEN":kind==1?"REPARATUR":"RAMME",6);
    }
}
void mechStep(){
    auto& w=run.shift.field;auto& s=run.shift.room;
    int damage[4]{};
    for(int i=0;i<4;i++){
        auto& u=w.npc[i];auto& a=w.npc[i+4];if(!u.hp)continue;
        if(s.tools[i])--s.tools[i];
        if(a.hp){--a.hp;a.x+=a.vx;a.y+=a.vy;if(a.x<171||a.x>1109||a.y<113||a.y>567)a.hp=0;}
        for(int j=0;j<4;j++)if(i!=j&&w.npc[j].hp){
            auto& target=w.npc[j];
            if(a.hp&&std::hypot(a.x-target.x,a.y-target.y)<37){
                damage[j]+=ride(i)==1?22:14;a.hp=0;++run.stats[i].hits;
            }
            float distance=std::hypot(u.x-target.x,u.y-target.y);
            if(!s.tools[i]||distance>153)continue;
            if(ride(i)==0){target.x+=(u.x-target.x)*.04f;target.y+=(u.y-target.y)*.04f;if(frame%13==0)damage[j]+=6;}
            if(ride(i)==2&&distance<86){damage[j]+=31;s.tools[i]=0;}
        }
    }
    for(int i=0;i<4;i++)if(damage[i]){
        auto& u=w.npc[i];u.hp=max(0,u.hp-damage[i]);p[i].stress=min(999,p[i].stress+damage[i]);
        burst(u.x,u.y-31,red,"-"+to_string(damage[i]),6);
        if(!u.hp){p[i].hp=0;desk::lost(i);shiftFX::damage+=2100;}
    }
}
