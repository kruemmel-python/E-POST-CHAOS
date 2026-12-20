#pragma once
const string sportGoal[]={
    "Lauft zum Ball und schießt mit Angriff in ein Außentor.",
    "Fahrt zwischen den Fahnen. Angriff am Wendepunkt gibt Schub.",
    "Holt links Paletten mit Angriff und ladet rechts ab.",
    "Haltet Angriff bis kurz vor 100 % und lasst dann los.",
    "Haltet Angriff. Werft bei 70 % und haltet Sprung für Auftrieb.",
    "Drückt Angriff genau zum Gong, möglichst alle gleichzeitig.",
    "Stemmt den Schrank mit Angriff. Bei 90 % mit Sprung loslassen!",
    "Schießt mit Angriff, sobald die Zielmarke die Mitte passiert.",
    "Springt über den Drucker in der Mitte und erreicht die Fahnen.",
    "Trefft mit Angriff am Ball den Korb aus dem Sprung.",
    "Schiebt den Puck am Boden mit Angriff ins Außentor.",
    "Fahrt durch die Tore. Rammt mit Angriff und sammelt Treffer."
};
int sportId(){return clamp(run.shift.room.index,0,11);}
int sportCycle(){return max(0,frame-1)/480;}
bool hasBall(int id){return id==0||id==9||id==10;}
float sportsGate(int i){return run.shift.room.tools[i]%2?965.f:315.f;}
int aimError(){return int(100*sin(frame*.055f));}
void sportReset(){
    auto& d=run.shift;auto& s=d.room;
    d.x=640;d.y=495;d.vx=d.vy=0;d.last=-1;d.lock=0;
    for(int i=0;i<4;i++){s.cash[i]=s.tools[i]=s.cool[i]=s.tail[i]=0;d.field.timer[i]=0;}
}
void sportsInput(int i,Keys& k){
    auto& f=p[i];auto& d=run.shift;auto& s=d.room;int id=sportId();
    auto& q=s.tail[i];auto& cd=s.cool[i];auto& score=s.cash[i];
    float gate=sportsGate(i);
    if(f.mode==3){
        if(hasBall(id)){
            chase(i,k,d.x,d.y+43,false);k.hit=abs(f.x-d.x)<109&&abs(f.y-45-d.y)<106;
            if(id==9&&abs(f.x-d.x)<130&&f.ground==0&&!cd)k.jump=true;
        }else if(id==1||id==2||id==8||id==11){
            chase(i,k,gate,535,id==11);if(arrived(i,gate))k.hit=true;
            if(id==8&&f.ground==0&&abs(f.x-640)<121&&(640-f.x)*k.move>0)k.jump=true;
        }else if(f.x>206&&f.x<1074&&f.y<540){
            k={};
            if(id==5)k.hit=abs(beat())<=3;
            else if(id==7)k.hit=abs(aimError())<=13;
            else{k.hit=q<(id==4?70:id==6?90:97)-(i+sportCycle())%4;k.jump=!k.hit&&id!=3;}
        }
    }
    if(cd||f.stun)return;
    if(hasBall(id)){
        if(k.hit&&!d.lock&&abs(f.x-d.x)<109&&abs(f.y-45-d.y)<106){
            int dir=k.move?k.move:abs(f.x-d.x)>12?sign(d.x-f.x):f.face;
            d.vx=dir*(id==10?9.8f:id==9?6.4f:7.7f);
            d.vy=id==9?-4.8f:id==0?-4.f:0;
            d.last=i;d.lock=id==0?25:8;cd=18;k.hit=false;
            if(id==9&&(k.jump||f.ground<0)){
                // A jump shot follows a discrete parabola to the basket in the chosen direction.
                // Keep the first part of the arc clear of immediate rebounds in a crowd.
                float distance=dir>0?1052-d.x:d.x-228;
                int steps=clamp(int(distance/6.4f)+1,19,83);
                d.vx=dir*(distance+.25f)/steps;
                d.vy=(327-d.y)/steps-.095f*(steps-1);
                d.lock=min(32,steps-1);
            }
        }
    }else if(id==1||id==2||id==8||id==11){
        if(arrived(i,gate)&&(id!=2||k.hit)){
            ++s.tools[i];cd=10;score+=id==2?(s.tools[i]%2?1:4):id==1&&k.hit?3:2;
            if(id==1&&k.hit){f.vx=sign(640-f.x)*462.f;d.field.timer[i]=53;}
            if(id==2||id==1)k.hit=false;
        }
    }else if(id==7||id==5){
        if(k.hit&&!q){
            int error=id==7?abs(aimError()):abs(beat())*4;
            int earned=max(0,10-error/5);
            score+=earned;cd=24;q=1;
            if(id==5&&earned){
                for(int j=0;j<4;j++)if(j!=i&&active(j)&&d.field.timer[j]){
                    score+=2;s.cash[j]+=2;
                }
                d.field.timer[i]=8;
            }
            burst(f.x,f.y-102,earned?gold:red,earned?"+"+to_string(earned):"DANEBEN",6);
        }
        if(!k.hit)q=0;
        k.hit=false;
    }else{
        if(k.hit){q=(q+(id==6?1:2))%112;k.hit=false;}
        else if(q){
            int best=id==3?100:id==4?70:90;
            int points=max(1,best-abs(best-q)+(id!=3&&k.jump?20:0));
            score+=points;cd=52;q=0;
            auto& u=d.field.npc[i];u={f.x,f.y-55,f.face*points*.053f,-(id==4?2.f:5.f),54,id,0};
            burst(f.x,f.y-106,gold,to_string(points)+" m",6);
        }
    }
}
void sportsTick(){
    auto& d=run.shift;auto& s=d.room;int id=sportId();
    for(int i=0;i<4;i++){
        auto& timer=d.field.timer[i];if(timer)--timer;
        auto& u=d.field.npc[i];
        if(u.hp){u.x+=u.vx;u.y+=u.vy;u.vy+=u.id==4?.07f:.192f;--u.hp;}
        if(!active(i))continue;
        if(id==8&&!s.cool[i]&&abs(p[i].x-640)<31&&p[i].y>490){
            s.cool[i]=60;p[i].stun=max(p[i].stun,20);s.cash[i]=max(0,s.cash[i]-1);
            burst(640,437,red,"PAPIERSTAU",6);
        }
        if(id==11&&run.stats[i].hits>s.tail[i]){
            s.cash[i]+=run.stats[i].hits-s.tail[i];s.tail[i]=run.stats[i].hits;
        }
    }
    if(hasBall(id)){
        d.x+=d.vx;d.y+=d.vy;
        if(id!=10)d.vy+=.19f;
        if(d.y>495){d.y=495;d.vy*=-.5f;}
        if(d.x<228||d.x>1052){
            bool goal=id==9?abs(d.y-327)<69:d.y>405;
            if(goal&&d.last>=0){
                s.cash[d.last]+=id==9?3:1;
                burst(d.x,d.y,gold,id==9?"KORB":"TOR!",9);
                d.x=640;d.y=495;d.vx=d.vy=0;d.last=-1;d.lock=16;
            }else{d.x=clamp(d.x,228.f,1052.f);d.vx*=-.78f;}
        }
    }
    if(frame==limit||(s.outcome==1&&frame>0&&frame%480==0)){
        for(int i=0;i<4;i++)if(p[i].mode){
            if(!s.outcome){run.stats[i].points=s.cash[i];continue;}
            int better=0;for(int j=0;j<4;j++)better+=s.cash[j]>s.cash[i];
            int pts=s.cash[i]?max(0,3-better):0;
            if(pts)scoreMonday(i,pts,pts==3?"GOLD":pts==2?"SILBER":"BRONZE");
        }
        if(frame<limit){
            s.index=(s.index+1)%12;sportReset();
            for(int i=0;i<4;i++){d.field.npc[i]={};if(s.index==11)s.tail[i]=run.stats[i].hits;}
        }
    }
}
