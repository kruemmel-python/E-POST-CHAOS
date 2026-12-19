#pragma once
namespace modi {
bool invisible(int i){
    return rule==Dice&&run.shift.field.value==4&&active(i)&&frame%150>=45&&!p[i].attack&&!p[i].stun;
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
    for(int i=0;i<16;i++){
        auto& u=w.npc[i];u.id=i<4&&(d.activeSeats&(1<<i))?slot[i]:(roundKey%castSize+i*7)%castSize;
        if(rule==Forklift){
            if(i<4&&(d.activeSeats&(1<<i))){u.x=165;u.y=trackY(i);w.marker[i]=i;u.hp=1;}
        }else{
            float a=(i*5+int(roundKey%16))*tau/16.f;
            u.x=146.f*cos(a);u.y=146.f*sin(a);u.hp=1;
        }
    }
    w.remaining=rule==Royale?16:0;w.value=roundKey%12;
}
void rollChair(int i,Keys k,bool botSeat){
    auto& u=run.shift.field.npc[i];
    if(!u.hp)return;
    if(u.lock)--u.lock;
    float dx=k.move,dy=int(k.guard)-int(k.jump),radius=ringRadius();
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
    u.x+=u.vx;u.y+=u.vy;u.vx*=.949f;u.vy*=.949f;
}
bool chairsDone(){
    auto& d=run.shift;auto& w=d.field;
    for(int i=0;i<16;i++)if(i>=4||!p[i].mode)rollChair(i,{},true);
    for(int i=0;i<16;i++)if(w.npc[i].hp)for(int j=i+1;j<16;j++)if(w.npc[j].hp){
        auto& a=w.npc[i];auto& b=w.npc[j];
        float x=b.x-a.x,y=b.y-a.y,dist=std::hypot(x,y);
        if(dist>=34)continue;
        if(dist<.01f){x=1;y=0;dist=1;}
        x/=dist;y/=dist;
        float push=(34-dist)*.5f,impulse=max(0.f,(a.vx-b.vx)*x+(a.vy-b.vy)*y)+.35f;
        a.x-=push*x;a.y-=push*y;b.x+=push*x;b.y+=push*y;
        a.vx-=impulse*x;a.vy-=impulse*y;b.vx+=impulse*x;b.vy+=impulse*y;
    }
    float nearest=1e6f;w.rival=-1;w.remaining=0;
    for(int i=0;i<16;i++){
        auto& u=w.npc[i];if(!u.hp)continue;
        float dist=std::hypot(u.x,u.y);
        if(i<4&&p[i].mode){p[i].x=seatX(u.x);p[i].y=seatY(u.y)+18;}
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
        lane+=key.jump&&lane>0?-1:1;u.lock=21;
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
    u.vx+=clamp(target+(w.timer[i]?1.05f:0.f)-u.vx,-.027f,.025f);
    u.x+=u.vx;
    if(key.hit&&u.x>=438&&u.x<584&&abs(u.y-trackY((w.value%3+1)%4))<22){
        u.x=698;burst(u.x,u.y-32,gold,"ABKÜRZUNG!",9);
    }
    for(int j=0;j<3;j++)if(previous<390+232*j&&u.x>=390+232*j&&u.x-previous<15){
        int bad=(j*5+w.value%4)%4;
        if(abs(u.y-trackY(bad))<39){shiftFX::damage+=55;u.vx=-.36f;u.x+=8;burst(u.x,u.y-38,red,"BRUCH!",9);}
    }
    if(previous<745&&u.x>=745)w.power[i]=1+(i+lap)%2;
    if(u.x>=1120){u.x-=955;++w.lap[i];tone(490,820,.06f);}
    f.x=u.x;f.y=u.y+20;f.face=1;
    run.stats[i].points=w.lap[i];
}
bool drive(int i,Keys& key){
    if(!onWheels())return false;
    if(rule==Royale)rollChair(i,key,p[i].mode==3);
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
