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
float sportsGate(int i){bool right=run.shift.room.tools[i]%2;
    if((sportId()==1||sportId()==8)&&spawnPoint[i]%2)right=!right;
    return right?965.f:315.f;}
int aimError(){return int(100*sin(frame*.055f));}
void sportReset(){
    auto& d=run.shift;auto& s=d.room;
    d.x=640;d.y=495;d.vx=d.vy=0;d.last=-1;d.lock=0;
    std::fill_n(s.sector,12,0);
    for(int i=0;i<4;i++){s.level[i]=s.cash[i]=s.tools[i]=s.cool[i]=s.tail[i]=0;d.field.timer[i]=0;}
}
// Keep steering towards the next gate, but time a normal punch against a
// reachable opponent. Impact is resolved after movement on ticks 4 to 9.
void derbyDrive(int i,Keys& k,float gate){
    const auto& f=p[i];
    if(f.x<191||f.x>1089||f.y>536)return; // retain the regular recovery input
    chase(i,k,gate,535,false);
    if(f.cd>1||f.attack>1||f.roll>1||f.stun>1||f.charge||k.jump||k.guard)return;
    int target=-1;
    float closest=1e6f;
    for(int j=0;j<4;j++)if(j!=i&&active(j)&&enemy(i,j)){
        const auto& other=p[j];
        float dx=other.x-f.x;
        int dir=dx?sign(dx):f.face;
        float closing=(f.vx-other.vx)*dir;
        float gap=abs(dx);
        // Do not turn to chase a car that has already gone by.
        if(dir!=k.move&&gap>style[f.k].reach)continue;
        if(closing<0&&gap>style[f.k].reach+closing*4*dt)continue;
        for(int ticks=4;ticks<=5;ticks++){
            float distance=gap-closing*ticks*dt;
            float height=other.y-f.y+(other.vy-f.vy)*ticks*dt;
            if(other.inv>ticks||abs(height)>=80||distance>style[f.k].reach-5||distance< -16)continue;
            if(gap<closest){closest=gap;target=j;}
            break;
        }
    }
    if(target>=0){
        k.move=p[target].x==f.x?f.face:sign(p[target].x-f.x);
        k.hit=true;
    }
}
void sportsInput(int i,Keys& k,bool mayTouch=true){
    auto& f=p[i];auto& d=run.shift;auto& s=d.room;int id=sportId();
    auto& q=s.tail[i];auto& cd=s.cool[i];auto& score=s.cash[i];
    float gate=sportsGate(i);
    if(f.mode==3){
        if(hasBall(id)){
            chase(i,k,clamp(d.x,240.f,1040.f),535,false);
            k.hit=abs(f.x-d.x)<109&&abs(f.y-45-d.y)<106;
            if(id==9&&mayTouch&&k.hit&&!cd&&!d.lock&&f.ground==0)k.jump=true;
        }else if(id==11){
            derbyDrive(i,k,gate);
        }else if(id==1||id==2||id==8){
            chase(i,k,gate,535,false);if(id!=8&&arrived(i,gate))k.hit=true;
            if(id==8&&f.ground==0&&abs(f.x-640)<clamp(abs(f.vx)*.31f,64.f,116.f)&&(640-f.x)*k.move>0)k.jump=true;
        }else if(f.x>206&&f.x<1074&&f.y<540){
            k={};
            if(id==5||id==7){
                // Stable reaction offset per attempt, including online and replay.
                unsigned attempt=id==5?(frame+40)/80:(frame*55+1571)/3142;
                unsigned n=(attempt+1)*2654435761u+(f.k+1)*2246822519u+unsigned(roundKey)*3266489917u;
                n^=n>>16;n*=2246822519u;n^=n>>13;
                int spread=2+(19-clamp(opt.difficulty,0,19))/7;
                int offset=int(n%(2*spread+1))-spread;
                k.hit=id==5?beat()==offset:abs(int(100*sin((frame-offset)*.055f)))<=3;
            }
            else{
                // A fixed release error per attempt, independent of the seat.
                unsigned start=unsigned(frame-q/(id==6?1:2));
                unsigned n=unsigned(roundKey)^((f.k+1)*2246822519u)^(start*3266489917u);
                n^=n>>16;n*=2246822519u;n^=n>>13;
                k.hit=q<(id==4?70:id==6?90:97)-int(n%4);
                k.jump=!k.hit&&id!=3;
            }
        }
    }
    if((id==5||id==7)&&!k.hit)q=0;
    if(cd||f.stun)return;
    if(hasBall(id)){
        if(mayTouch&&k.hit&&!d.lock&&abs(f.x-d.x)<109&&abs(f.y-45-d.y)<106&&(id!=9||k.jump||f.ground<0)){
            int dir=k.move?k.move:abs(f.x-d.x)>12?sign(d.x-f.x):f.face;
            d.vx=dir*(id==10?9.8f:id==9?6.4f:7.7f);
            d.vy=id==9?-4.8f:id==0?-4.f:0;
            d.last=i;d.lock=id==0?25:8;cd=18;k.hit=false;
            if(id==9){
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
        if(arrived(i,gate)&&(id!=2||k.hit)&&(id!=8||!s.tools[i]||s.level[i])){
            if(id==11)s.sector[4+i]=frame;
            s.level[i]=0;++s.tools[i];cd=10;score+=id==2?(s.tools[i]%2?1:4):id==1&&k.hit?3:2;
            if(id==1&&k.hit){f.vx=sign(640-f.x)*462.f;d.field.timer[i]=53;}
            if(id!=11)k.hit=false;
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
        k.hit=false;
    }else{
        if(k.hit){q=min(100,q+(id==6?1:2));k.hit=false;}
        else if(q){
            int best=id==3?100:id==4?70:90;
            int points=max(1,best-abs(best-q)+(id!=3&&k.jump?20:0));
            score+=points;cd=52;q=0;
            auto& u=d.field.npc[i];u={f.x,f.y-55,f.face*points*.053f,-(id==4?2.f:5.f),54,id,0};
            burst(f.x,f.y-106,gold,to_string(points)+" m",6);
        }
    }
}
// Sports share the movement simulation. Consume action keys even on cooldown
// so a held throw or a missed shot cannot turn into a combat attack.
void sportControls(Keys* keys){
    auto& d=run.shift;int id=sportId();
    int best=-1;float distance=1e9f;unsigned priority=0;
    if(hasBall(id)&&!d.lock){
        // Resolve competing touches by distance before any player changes the ball.
        for(int n=0;n<4;++n){
            int i=(n+int((roundKey+frame)%4))%4;
            if(!active(i)||p[i].stun||d.room.cool[i])continue;
            if(p[i].mode!=3&&(!keys[i].hit||(id==9&&!keys[i].jump&&p[i].ground>=0)))continue;
            float dx=p[i].x-d.x,dy=p[i].y-45-d.y;
            float score=dx*dx+dy*dy;
            if(abs(dx)>=109||abs(dy)>=106)continue;
            unsigned rank=(unsigned(p[i].k+1)*2654435761u)^unsigned(roundKey+frame*7919u);
            if(score<distance||(score==distance&&rank>priority)){distance=score;priority=rank;best=i;}
            else if(score==distance&&rank==priority)best=-1;
        }
    }
    for(int i=0;i<4;i++)if(active(i)){
        auto& k=keys[i];
        sportsInput(i,k,i==best);
        if(id==11)continue;
        int direction=k.move;
        bool jump=k.jump&&(id==8||id==9||id==0);
        k={};k.move=direction;k.jump=jump;
    }
}
void sportsTick(){
    auto& d=run.shift;auto& s=d.room;int id=sportId();
    for(int i=0;i<4;i++){
        auto& timer=d.field.timer[i];if(timer)--timer;
        auto& u=d.field.npc[i];
        if(u.hp){u.x+=u.vx;u.y+=u.vy;u.vy+=u.id==4?.07f:.192f;--u.hp;}
        if(!active(i))continue;
        if(id!=11){
            // Keep the entire playing field reachable even without combat recovery.
            float bounded=clamp(p[i].x,214.f,1066.f);
            if(p[i].x!=bounded){p[i].x=bounded;p[i].vx=0;}
        }
        if(id==8&&abs(p[i].x-640)<31){
            if(p[i].y<=490){
                if(!s.level[i])burst(640,437,gold,"FREI!",4);
                s.level[i]=1;
            }else if(!s.cool[i]){
                s.level[i]=0;s.cool[i]=35;p[i].stun=max(p[i].stun,15);s.cash[i]=max(0,s.cash[i]-1);
                p[i].x=640+(sportsGate(i)>640?-113:113);p[i].vx=0;
                burst(640,437,red,"PAPIERSTAU",6);
            }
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
}
// Commit the outgoing event only after input, motion and contacts. Tail stores
// the last counted hit total, including the baseline on entry to the derby.
void sportsCommit(){
    auto& d=run.shift;auto& s=d.room;int id=sportId();
    if(frame<=0||s.pace==frame)return;
    s.pace=frame;
    if(id==11)for(int i=0;i<4;i++)if(p[i].mode){
        int hits=run.stats[i].hits;
        if(hits>s.tail[i]){
            s.cash[i]+=hits-s.tail[i];
            s.sector[i]=frame;
        }
        s.tail[i]=hits;
    }
    if(frame==limit||(s.outcome==1&&frame>0&&frame%480==0)){
        for(int i=0;i<4;i++)if(p[i].mode){
            if(!s.outcome){run.stats[i].points=s.cash[i];continue;}
            int better=0;for(int j=0;j<4;j++)better+=p[j].mode&&s.cash[j]>s.cash[i];
            int pts=s.cash[i]?max(0,3-better):0;
            if(pts)scoreMonday(i,pts,pts==3?"GOLD":pts==2?"SILBER":"BRONZE");
        }
        if(frame<limit){
            shots.clear();
            s.index=(s.index+1)%12;sportReset();
            for(int i=0;i<4;i++)if(p[i].mode)spawn(i,true);
            for(int i=0;i<4;i++){d.field.npc[i]={};if(s.index==11)s.tail[i]=run.stats[i].hits;}
        }
    }
}
