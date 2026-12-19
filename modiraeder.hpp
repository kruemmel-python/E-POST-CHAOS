#pragma once
namespace modi {
#include "modisport.hpp"
int chairCount(){return rule==Contract?64:rule==Weekend?32:16;}
float paddleX(int i){return side(i)?1077.f:203.f;}
float paddleY(int i){return run.shift.field.npc[i].y;}
void paddle(int i,Keys k){
    auto& d=run.shift;auto& u=d.field.npc[i];
    if(u.lock)--u.lock;
    float dir=int(k.guard)-int(k.jump);
    if(k.move)dir=k.move;
    if(p[i].mode==3){
        bool inbound=(d.vx>0)==bool(side(i));
        float aim=inbound?d.y+33.f*sin(.034f*frame+i*1.52f):321.f+(i<2?-1:1)*59;
        dir=abs(aim-u.y)>9?sign(aim-u.y):0;
        k.hit=inbound&&abs(d.x-u.x)<55&&abs(d.y-u.y)<80;
    }
    if(!u.lock&&k.hit)u.lock=22;
    float rate=p[i].mode==3?3.7f+clamp(opt.difficulty,0,14)*.11f:6.8f;
    u.y=clamp(u.y+dir*rate,145.f,503.f);p[i].x=u.x;p[i].y=u.y+49;
}
void pongStep(){
    auto& d=run.shift;
    if(d.lock){--d.lock;return;}
    d.x+=d.vx;d.y+=d.vy;
    if(d.y<=113||d.y>=541){d.y=clamp(d.y,113.f,541.f);d.vy=-d.vy;}
    for(int i=0;i<4;i++)if(p[i].mode&&((d.vx>0)==bool(side(i)))){
        auto& u=d.field.npc[i];
        if(abs(d.x-u.x)>24||abs(d.y-u.y)>59)continue;
        bool boost=u.lock>11;
        d.vy=clamp((d.y-u.y)*.19f+d.vy*.47f+((d.last+i+run.count)%2?1.f:-1.f)*2.4f,-13.f,13.f);
        d.vx=-sign(d.vx)*min(21.f,abs(d.vx)+(boost?1.13f:.49f));
        d.last=i;++run.stats[i].hits;++run.count;tone(431,boost?1100:661,.07f);
    }
    if(d.x<140||d.x>1140){
        int teamScored=d.x>640?0:1;
        d.score[teamScored]++;if(d.last>=0&&side(d.last)==teamScored)++run.stats[d.last].points;
        burst(d.x,d.y,gold,"PUNKT!",11);
        d.x=640;d.y=320;d.vx=teamScored?-6:6;d.vy=2.f+rnd(6);d.lock=75;d.last=-1;
    }
}
bool invisible(int i){
    return (rule==Invisible&&active(i)&&frame>138&&!p[i].stun&&!p[i].attack&&frame%270>=20)||(rule==Hide&&i!=run.shift.leader&&run.shift.field.marker[i]!=0)||(rule==Dice&&run.shift.field.value==4&&active(i)&&frame%150>=45&&!p[i].attack&&!p[i].stun);
}
float ringRadius(){
    return max(28.f,205.f-max(0,frame-390)*.044f);
}
float seatY(float a){return 354.f+a;}
float seatX(float a){return 640.f+2.10f*a;}
float trackY(int lane){return 204+lane*99;}
void setWheels(){
    shiftFX::reset();shiftFX::damage=0;
    auto& d=run.shift;
    auto& w=d.field;
    limit=5400;
    if(rule==Pong){
        d.x=640;d.y=320;d.vx=roundKey%2?6:-6;d.vy=4;d.lock=42;
        for(int i=0;i<4;i++)if(d.activeSeats&(1<<i)){
            Unit& u=w.npc[i];u.hp=1;u.x=paddleX(i);u.y=i<2?258:390;
        }
        return;
    }
    for(int i=0;i<chairCount();i++){
        auto& u=w.npc[i];u.id=i<4&&(d.activeSeats&(1<<i))?slot[i]:(roundKey%castSize+i*7)%castSize;
        if(rule==Forklift||rule==OfficeKart){
            if(i<4&&(d.activeSeats&(1<<i))){u.x=165;u.y=trackY(i);w.marker[i]=i;u.hp=1;}
        }else{
            float a=(i*5+int(roundKey%16))*tau/16.f+(i>=16?.2f:0.f);
            float r=rule==Weekend?(i<16?108.f:174.f):146.f;
            if(rule==Contract){
                int ring=i<12?12:i<32?20:32;
                int index=i<12?i:i<32?i-12:i-32;
                r=i<12?62.f:i<32?117.f:173.f;
                a=(index+roundKey%ring)*tau/ring;
            }
            u.x=r*cos(a);u.y=r*sin(a);u.hp=1;
        }
    }
    w.remaining=rule==Forklift||rule==OfficeKart?0:chairCount();w.value=roundKey%12;
}
void rollChair(int i,Keys k,bool botSeat){
    auto& u=run.shift.field.npc[i];
    if(!u.hp)return;
    if(u.lock)--u.lock;
    float dx=k.move,dy=int(k.guard)-int(k.jump),radius=ringRadius();
    if(rule==Weekend&&run.shift.field.deadline<=frame){
        // The last free Saturday moves. Each stamp buys one rescue from the rim.
        auto& d=run.shift;d.x=ringRadius()*.5f*cos(frame*.01f);d.y=ringRadius()*.5f*sin(frame*.01f);
        d.field.task=false;d.field.deadline=frame+450;
    }
    if(botSeat){
        float dist=std::hypot(u.x,u.y);
        float best=9999;
        for(auto& q:run.shift.field.npc)if(&q!=&u&&q.hp){
            float d=std::hypot(q.x-u.x,q.y-u.y);
            if(d<best){best=d;dx=q.x-u.x;dy=q.y-u.y;}
        }
        bool edge=dist>radius*.68f;
        if(edge){dx=-u.x;dy=-u.y;}
        else{dx-=u.x*.26f;dy-=u.y*.26f;}
        if(rule==Weekend&&!edge&&!run.shift.field.task&&u.hp==1){dx=run.shift.x-u.x;dy=run.shift.y-u.y;}
        k.hit=best<68&&!edge;
        k.jump=false;
    }
    // A quick tap of jump supplies vertical thrust without needing key repeat.
    if(!botSeat&&k.jump)u.vy-=2.2f;
    float n=std::hypot(dx,dy);
    if(n>.01f){
        float thrust=!u.lock&&(k.hit||k.special||k.heavy)?4.5f:.16f;
        if(thrust>1){u.lock=65;tone(175,331,.04f,.035f);}
        u.vx+=dx*thrust/n;u.vy+=dy*thrust/n;
    }
    if(rule==Weekend&&!run.shift.field.task&&u.hp==1&&std::hypot(u.x-run.shift.x,u.y-run.shift.y)<18){
        u.hp=2;run.shift.field.task=true;
        burst(seatX(u.x),seatY(u.y),gold,"FREI!",6);
    }
    u.x+=u.vx;u.y+=u.vy;u.vx*=.949f;u.vy*=.949f;
}
bool chairsDone(){
    auto& d=run.shift;auto& w=d.field;
    for(int i=0;i<chairCount();i++)if(i>=4||!p[i].mode)rollChair(i,{},true);
    for(int i=0;i<chairCount();i++)if(w.npc[i].hp)for(int j=i+1;j<chairCount();j++)if(w.npc[j].hp){
        auto& a=w.npc[i];auto& b=w.npc[j];
        float x=b.x-a.x,y=b.y-a.y,dist=std::hypot(x,y);
        float diameter=rule==Contract?26.f:34.f;
        if(dist>=diameter)continue;
        if(dist<.01f){x=1;y=0;dist=1;}
        x/=dist;y/=dist;
        float push=(diameter-dist)*.5f,impulse=max(0.f,(a.vx-b.vx)*x+(a.vy-b.vy)*y)+.35f;
        a.x-=push*x;a.y-=push*y;b.x+=push*x;b.y+=push*y;
        a.vx-=impulse*x;a.vy-=impulse*y;b.vx+=impulse*x;b.vy+=impulse*y;
    }
    float nearest=1e6f;w.rival=-1;w.remaining=0;
    for(int i=0;i<chairCount();i++){
        auto& u=w.npc[i];if(!u.hp)continue;
        float dist=std::hypot(u.x,u.y);
        if(i<4&&p[i].mode){p[i].x=seatX(u.x);p[i].y=seatY(u.y)+18;}
        if(dist>ringRadius()&&u.hp>1){
            u.hp=1;u.x*=.8f;u.y*=.8f;u.vx=-u.x*.04f;u.vy=-u.y*.04f;
            burst(seatX(u.x),seatY(u.y),gold,"ZEITAUSGLEICH",8);dist=std::hypot(u.x,u.y);
        }
        if(dist>ringRadius()){
            shiftFX::damage+=85;u.hp=0;burst(seatX(u.x),seatY(u.y),gold,"",8);
            if(i<4&&p[i].mode){p[i].hp=0;run.stats[i].falls++;desk::lost(i);}
        }else{
            ++w.remaining;
            if(dist<nearest){nearest=dist;w.rival=i;}
        }
    }
    if(w.remaining>1&&frame<limit)return false;
    winner=w.rival>=0&&w.rival<4&&p[w.rival].mode?w.rival:-1;
    return true;
}
void driveTruck(int i,Keys key){
    auto& d=run.shift;auto& w=d.field;auto& u=w.npc[i];auto& f=p[i];
    if(u.lock)--u.lock;
    if(w.timer[i])--w.timer[i];
    int& lane=w.marker[i];int lap=w.lap[i];
    if(f.mode==3){
        key={};key.move=1;
        int goal=(w.value%3+1)%4;
        for(int j=0;j<3;j++)if(u.x>=260+232*j&&u.x<390+232*j){
            int bad=(j*5+w.value%4)%4;
            if(lane==bad)goal=lane==3?2:lane+1;
            else goal=lane;
        }
        key.jump=goal<lane;key.guard=goal>lane;key.special=w.power[i]!=0;
        key.hit=lane==(w.value%3+1)%4&&u.x>433&&u.x<577;
    }
    if(!u.lock&&((key.jump&&lane>0)||(key.guard&&lane<3))){
        lane+=key.jump&&lane>0?-1:1;u.lock=rule==OfficeKart?13+ride(i)*6:21;
    }
    u.y+=clamp(trackY(lane)-u.y,-5.f,5.f);
    if(key.special&&w.power[i]){
        if(w.power[i]==1)w.timer[i]=117;
        else for(int j=0;j<4;j++)if(i!=j&&p[j].mode&&w.lap[j]*955+w.npc[j].x>w.lap[i]*955+u.x)
            w.npc[j].vx=-.45f;
        burst(u.x,u.y-42,gold,w.power[i]==1?"TURBO!":"ÖLSPUR!",7);w.power[i]=0;
    }
    float previous=u.x;
    float target=key.move<0?.35f:key.move>0?1.54f:1.04f;
    if(rule==OfficeKart)target+=ride(i)==0?.06f:ride(i)==1?.12f:0.f;
    u.vx+=clamp(target+(w.timer[i]?1.05f:0.f)-u.vx,-.027f,.025f);
    u.x+=u.vx;
    if(key.hit&&u.x>=438&&u.x<584&&abs(u.y-trackY((w.value%3+1)%4))<22){
        u.x=698;burst(u.x,u.y-32,gold,"ABKÜRZUNG!",9);
    }
    for(int j=0;j<3;j++)if(previous<390+232*j&&u.x>=390+232*j&&u.x-previous<15){
        int bad=(j*5+w.value%4)%4;
        if(abs(u.y-trackY(bad))<39){shiftFX::damage+=55;u.vx=rule==OfficeKart&&ride(i)==2?.88f:-.36f;u.x+=8;burst(u.x,u.y-38,red,"BRUCH!",9);}
    }
    if(previous<745&&u.x>=745)w.power[i]=1+(i+lap)%2;
    if(u.x>=1120){u.x-=955;++w.lap[i];tone(490,820,.06f);}
    f.x=u.x;f.y=u.y+20;f.face=1;
    run.stats[i].points=w.lap[i];
}
bool drive(int i,Keys& key){
    if(!onWheels())return false;
    if(rule==Golf)golfing(i,key);
    else if(rule==Pilot)pilotInput(i,key);
    else if(rule==Pong)paddle(i,key);
    else if(rule==Royale||rule==Weekend||rule==Contract)rollChair(i,key,p[i].mode==3);
    else driveTruck(i,key);
    return true;
}
bool raceDone(){
    auto& w=run.shift.field;
    int leader=-1;float best=-1;
    for(int i=0;i<4;i++)if(p[i].mode){
        float dist=w.lap[i]*955+w.npc[i].x;
        if(dist>best){best=dist;leader=i;}else if(dist==best)leader=-1;
    }
    if(best<165+3*955&&frame<limit)return false;
    winner=leader;return true;
}
}
