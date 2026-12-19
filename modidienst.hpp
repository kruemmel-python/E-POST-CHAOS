#pragma once
// Competitive and cooperative shifts added after first contact with the returns AI.
// All timers are simulation frames. Role assignment and scoring happen on the host.
int sport(){return min(9,max(0,frame-1)/720);}
constexpr const char* disciplines[]={"Hochsprung","Pendelstaffel","Aktenziel","Platzhirsch","Kaffeeflut",
    "Kistenwerfen","Blitzboxen","Briefsammler","Pausenwache","Finalsprint"};
const string sportsRules[]={
    "Höchsten Punkt mit Doppelsprung erreichen","Zwischen den markierten Toren pendeln",
    "Trefft euer Ziel mit Angriffen","Die markierte Plattform halten","Über dem Kaffee bleiben",
    "Schlag wirft Pakete. Gegner treffen!","Treffer landen","Goldene Briefe sammeln",
    "Grüne Zone ohne Konkurrenz besetzen","Mit Turbo zwischen den Toren laufen"};
bool boxing(){return rule==Bowling||(rule==Olympics&&sport()==5);}
bool molten(){return rule==Lava||(rule==Olympics&&sport()==4);}
bool enemiesAI(){return rule==Endurance||rule==Uprising||rule==Timeline||rule==DebugTeam;}
int unitCount(){return rule==Timeline?4:16;}
int roundCap(){return rule==Timeline?3:rule==Uprising?4:rule==DebugTeam?5:6;}
bool thirdShift(){return rule>=Weekend;}
void beginShift(int ids[],int n){
    auto& d=run.shift;auto& w=d.field;
    limit=4500;
    if(rule==Weekend||rule==Pong){setWheels();return;}
    if(asymmetry(rule)){
        d.leader=leader>=0&&leader<4&&(d.activeSeats&(1<<leader))?leader:ids[roundKey%n];
        if(rule==Hide)limit=2460;
    }
    if(rule==Undercover){
        d.hidden=secret>=0&&secret<4&&(d.activeSeats&(1<<secret))?secret:ids[roundKey%n];
        secret=-1;
    }
    if(rule==Horror){w.value=5;d.x=640;d.y=269;limit=4200;}
    if(enemiesAI()){limit=rule==Endurance?9000:6300;w.deadline=1;}
    if(rule==Olympics)limit=7200;
    if(rule==Lava)limit=3600;
}
float keyX(int door){
    return door==5?1011.f:centerOf((door*3+1)%4);
}
float keyY(int door){
    return door==5?535.f:decks[(door*3+1)%4].y;
}
void nightShift(){
    auto& d=run.shift;auto& w=d.field;
    int n=min(5,run.count),i=claimant(keyX(n),keyY(n)-49,39,50);
    if(i>=0&&!d.lock){
        run.count++;++run.stats[i].points;
        burst(keyX(n),keyY(n)-62,gold,n==5?"FREI!":"SCHLÜSSEL",12);
        d.lock=31;tone(360,1250,.19f);
    }
    if(d.lock)--d.lock;
    float nearest=10000;
    for(int j=0;j<4;j++)if(active(j)){
        auto& f=p[j];float dist=std::hypot(f.x-d.x,f.y-43-d.y);
        if(dist<nearest){nearest=dist;d.last=j;}
    }
    if(d.last<0||!active(d.last))return;
    auto& f=p[d.last];
    float pace=w.cycle?-.97f:(1.13f+.19f*n);
    d.x=clamp(d.x+(f.x-d.x)*pace/max(1.f,nearest),177.f,1103.f);
    d.y=clamp(d.y+(f.y-43-d.y)*pace/max(1.f,nearest),116.f,497.f);
    if(w.cycle){--w.cycle;return;}
    if(nearest<41){
        if(!f.guarding){hit(d.last,sign(f.x-d.x),18,117,true);w.value=max(0,w.value-1);}
        w.cycle=109;burst(d.x,d.y,0x928fff,"BUH!",12);tone(740,51,.24f);
    }
}
float coffeeLevel(){
    float phase=max(0,frame-120)*tau/604.f;
    return 553.f-(1.f-cos(phase))*85.f;
}
void lavaStep(){
    for(int i=0;i<4;i++)if(active(i)){
        auto& f=p[i];
        if(f.y>coffeeLevel()){
            if(frame%19==0){
                hit(i,sign(f.x-640),8,82,true);
                burst(f.x,coffeeLevel(),0xfda655,"",4);
            }
        }else if(rule==Lava)++run.stats[i].points;
        else ++run.shift.field.timer[i];
    }
}
float postX(int j){return 271.f+246.f*j;}
int bureau(float x){return clamp(int(std::round((x-271.f)/246.f)),0,3);}
void agentInput(int i,Keys& k){
    auto& f=p[i];auto& d=run.shift;auto& w=d.field;
    bool spy=i==d.hidden;
    int target=bureau(f.x);
    if(w.timer[i])--w.timer[i];
    if(f.mode==3){
        int culprit=-1;
        if(!spy)for(int j=0;j<4;j++)if(active(j)&&w.marker[j]>=2)culprit=j;
        if(culprit>=0){
            chase(i,k,p[culprit].x,p[culprit].y,false);
            if(abs(p[culprit].x-f.x)<66&&abs(p[culprit].y-f.y)<69){k={};k.guard=k.heavy=true;}
        }else{
            int post=(i+frame/320)%4;
            if(!spy)for(int j=0;j<4;j++)if(w.lap[(j+post)%4]){post=(j+post)%4;break;}
            if(spy)for(int j=0;j<4;j++)if(!w.lap[(j+post)%4]){post=(j+post)%4;break;}
            chase(i,k,postX(post),535,false);
            if(abs(f.x-postX(post))<47&&f.y>=470&&!w.timer[i]){
                k={};k.guard=true;if(spy)k.special=true;else k.hit=true;
            }
        }
    }
    if(f.stun||w.timer[i]||!k.guard||k.jump||int(k.hit)+int(k.special)+int(k.heavy)!=1)return;
    if(k.heavy&&!spy){
        int suspect=-1;float nearestDistance=132;
        for(int j=0;j<4;j++)if(j!=i&&active(j)){
            float dist=std::hypot(f.x-p[j].x,f.y-p[j].y);
            if(dist<nearestDistance){nearestDistance=dist;suspect=j;}
        }
        if(suspect==d.hidden){d.last=i;burst(f.x,f.y-90,gold,"ENTTARNT!",14);}
        else if(suspect>=0){w.timer[i]=195;run.count=max(0,run.count-2);burst(f.x,f.y-90,red,"IRRTUM",7);}
        k={};return;
    }
    if(abs(f.x-postX(target))>65||f.y<460)return;
    if(k.special&&spy&&!w.lap[target]){
        w.lap[target]=1;w.timer[i]=228;++d.charge;
        for(int j=0;j<4;j++)if(j!=i&&active(j)&&abs(p[j].x-f.x)<239){++w.marker[i];break;}
        burst(f.x,412,red,"STÖRUNG!",8);k={};
    }else if(k.hit){
        if(w.lap[target]){w.lap[target]=0;++w.marker[d.hidden];}
        else ++run.count;
        ++run.stats[i].points;w.timer[i]=186;burst(f.x,412,gold,"SORTIERT",6);k={};
    }
}
void pitch(int i,Keys& k){
    auto& w=run.shift.field;auto& u=w.npc[i];auto& f=p[i];
    if(w.marker[i])--w.marker[i];
    if(f.mode==3){
        int rival=-1;float farthest=0;
        for(int j=0;j<4;j++)if(i!=j&&active(j)&&abs(p[j].x-f.x)>farthest){rival=j;farthest=abs(p[j].x-f.x);}
        if(rival>=0){
            float aim=p[rival].x;
            chase(i,k,aim<640?933:347,535,false);
            if(f.y>467&&!w.marker[i]&&!u.hp){k={};k.move=sign(aim-f.x);k.hit=true;}
        }
    }
    if(k.hit&&!u.hp&&!w.marker[i]&&!f.stun){
        int face=k.move?k.move:f.face;
        u={};u.x=f.x+24*face;u.y=f.y-42;u.vx=face*11;u.vy=-2.4f;u.hp=94;
        w.marker[i]=39;k.hit=false;tone(260,97,.1f);
    }
}
void bowlingStep(){
    auto& w=run.shift.field;
    for(int i=0;i<4;i++){
        auto& u=w.npc[i];if(!u.hp)continue;
        u.x+=u.vx;u.vy+=.48f;u.y=min(507.f,u.y+u.vy);
        if(u.y>=507)u.vy=0;
        --u.hp;
        if(u.x<143||u.x>1137){u.hp=0;continue;}
        for(int j=0;j<4;j++)if(j!=i&&active(j)&&!(u.lock&(1<<j))&&abs(p[j].x-u.x)<44&&abs(p[j].y-u.y-36)<58){
            bool guarded=p[j].guarding;u.lock|=1<<j;
            hit(j,sign(u.vx),guarded?5:21,guarded?90:164,true,i);
            if(guarded){u.hp=0;break;}
            int n=std::popcount(unsigned(u.lock));
            if(rule==Olympics)w.timer[i]+=n;
            else run.stats[i].points+=n;
            burst(u.x,u.y,gold,n==1?"+1":n==2?"DOPPELT!":"STRIKE!",11);
        }
    }
}
void launchWave(){
    auto& d=run.shift;auto& w=d.field;++d.wave;
    int n=0;
    if(rule==Timeline){
        for(int i=0;i<4;i++)if(p[i].mode){
            auto& u=w.npc[i];u={};u.id=p[i].k;u.x=clamp(1280-p[i].x,233.f,1047.f);u.y=535;
            u.hp=53+31*d.wave;u.lock=57;++n;
        }
    }else{
        n=min(16,2+d.wave+living());
        for(int j=0;j<n;j++){
            auto& u=w.npc[j];u={};u.x=j%2?1083.f-j*9:200.f+j*9;u.y=535;
            u.hp=(rule==Uprising?37:16)+d.wave*4;u.id=rule==Uprising||rule==DebugTeam?(j+d.wave)%3:rnd(castSize);
            u.lock=53+j*6;
        }
    }
    w.remaining=n;w.deadline=0;
    for(auto& f:p)if(f.hp){f.stress=max(0,f.stress-12);f.inv=max(50,f.inv);}
    burst(640,241,gold,rule==Timeline?"ZEITSPRUNG":"WELLE "+to_string(d.wave),11);
}
void battalion(){
    auto& d=run.shift;auto& w=d.field;
    if(w.deadline&&frame>=w.deadline)launchWave();
    int alive=0;
    for(int j=0;j<unitCount();j++){
        auto& u=w.npc[j];if(!u.hp)continue;
        ++alive;
        int target=-1;float nearestDistance=1e5f;
        for(int i=0;i<4;i++)if(active(i)){
            float dist=abs(p[i].x-u.x);
            if(dist<nearestDistance){nearestDistance=dist;target=i;}
        }
        if(target<0)continue;
        auto& f=p[target];
        float dir=sign(f.x-u.x);
        u.vx=dir*(1.07f+.21f*d.wave);
        if(nearestDistance>44)u.x=clamp(u.x+u.vx,187.f,1093.f);
        if(rule==Timeline){
            // Delayed mirror of this player's own recent motion; the oldest copy
            // knows only a jab, the second adds a shot and the third recalls a finisher.
            int delay=(4-d.wave)*28;
            if(int(film.size())>delay){
                auto& echo=film[film.size()-1-delay].actors[j];
                if(echo.hp){
                    u.x+=clamp(1280-echo.x-u.x,-1.7f,1.7f);
                    u.y=clamp(echo.y,227.f,535.f);
                    if(echo.attack&&d.wave>=2&&u.lock>12)u.lock=12;
                }
            }
        }
        if(u.lock){--u.lock;continue;}
        bool ranged=rule==Uprising||rule==DebugTeam?u.id==1:rule==Timeline&&d.wave>=2;
        if(ranged&&nearestDistance>85){
            shots.push_back({u.x,u.y-51,dir*399.f,0,-1,133,6});u.lock=120;
        }else if(nearestDistance<64&&abs(f.y-u.y)<80){
            int power=rule==Timeline&&d.wave==3?129:83;
            if((rule==Uprising||rule==DebugTeam)&&u.id==2&&!f.guarding)f.glitch=65;
            hit(target,dir,6+d.wave,power,true);u.lock=107;
            burst(u.x,u.y-47,red,"",4);
        }
    }
    if(!alive&&w.remaining){
        w.deadline=d.wave<roundCap()?frame+240:0;
        if(rule==Endurance)for(int i=0;i<4;i++)if(p[i].hp)w.marker[i]=1;
    }
    w.remaining=alive;
}
void squadInput(int i,Keys& k){
    auto& w=run.shift.field;auto& f=p[i];
    if(f.mode==3){
        int rival=nextGuest(int(f.x),2000);
        if(rival>=0){auto& u=w.npc[rival];chase(i,k,u.x,u.y,true);}
        else chase(i,k,395+i*150,535,false);
        if(rule==Endurance&&w.marker[i]){
            int choice=(run.shift.wave+i)%3;
            k={};k.guard=true;k.hit=choice==0;k.heavy=choice==1;k.special=choice==2;
        }
    }
    if(rule!=Endurance)return;
    if(w.marker[i]&&k.guard&&!k.jump&&int(k.hit)+int(k.special)+int(k.heavy)==1){
        if(k.hit)++w.power[i];
        if(k.special){f.stress=max(0,f.stress-45);f.super=100;}
        if(k.heavy)++w.lap[i];
        burst(f.x,f.y-95,gold,k.hit?"WERKZEUG +1":k.special?"PAUSE!":"TEMPO +1",8);
        w.marker[i]=0;k={};
    }
    if(w.lap[i]&&f.cd>1&&frame%max(2,7-w.lap[i])==0)--f.cd;
}
bool strikeUnits(int i,float x,float y,float reach,float height,int damage,int& mask){
    auto& w=run.shift.field;
    if(rule==Horror){
        auto& d=run.shift;
        if(!w.cycle&&abs(x-d.x)<reach+29&&abs(y-d.y)<height+22){mask|=16;w.cycle=116;}
        return true;
    }
    if(!enemiesAI())return false;
    for(int j=0;j<unitCount();j++){
        auto& u=w.npc[j];if(!u.hp||abs(x-u.x)>reach+26||abs(y-u.y+45)>height+26)continue;
        mask|=16;++run.stats[i].hits;
        u.hp=max(0,u.hp-damage-5*w.power[i]);
        if(!u.hp){++run.stats[i].points;burst(u.x,u.y-61,gold,"+1",6);}
    }
    return true;
}
float propX(int j){return 242.f+99.f*j;}
int nearestProp(float x){return clamp(int(std::round((x-242.f)/99)),0,8);}
void hiding(int i,Keys& k){
    auto& d=run.shift;auto& w=d.field;auto& f=p[i];
    int here=nearestProp(f.x);bool seeker=d.leader==i;
    if(w.timer[i])--w.timer[i];
    if(seeker){
        if(frame<420){k={};return;}
        if(f.mode==3){
            int goal=(w.power[i]*5+int(roundKey%9))%9;
            chase(i,k,propX(goal),535,false);
            if(!w.timer[i]&&abs(f.x-propX(goal))<39){k={};k.hit=true;}
        }
        if(!w.timer[i]&&k.hit&&!f.stun&&f.y>=448){
            bool found=false;
            for(int j=0;j<4;j++)if(p[j].mode&&i!=j&&w.marker[j]!=255&&abs(p[j].x-propX(here))<49&&p[j].y>436){
                found=true;w.marker[j]=255;++run.stats[i].points;
                burst(p[j].x,389,red,"GEFUNDEN!",9);
            }
            if(!found)burst(propX(here),410,pale,"LEER",5);
            ++w.power[i];w.timer[i]=found?58:142;k={};
        }
        return;
    }
    if(w.marker[i]==255){k={};f.inv=4;return;}
    ++run.stats[i].points;
    if(f.mode==3){
        int goal=(i*2+int(roundKey%9))%9;
        if(!w.marker[i]){
            chase(i,k,propX(goal),535,false);
            if(abs(f.x-propX(goal))<34&&f.y>480){k={};k.guard=true;}
        }else k={};
    }
    if(w.marker[i]){
        if(k.move||k.jump){w.marker[i]=0;w.timer[i]=32;}
        else{f.x=propX(w.marker[i]-1);f.y=535;f.vx=f.vy=0;f.inv=4;k={};}
    }else if(!w.timer[i]&&k.guard&&!k.hit&&!k.heavy&&!k.special&&f.y>466){
        w.marker[i]=here+1;f.x=propX(here);f.vx=0;k={};
    }
}
float brewStop(int i,int step){return step==0?640.f:step==1?(i%2?879.f:401.f):(i%2?259.f:1021.f);}
void distribution(int i,Keys& k){
    auto& w=run.shift.field;auto& f=p[i];
    int& step=w.marker[i];float dest=brewStop(i,step);
    if(f.mode==3){
        chase(i,k,dest,535,false);
        if(abs(f.x-dest)<43&&f.y>469){k={};k.guard=true;}
    }
    if(abs(f.x-dest)<58&&f.y>462&&!f.stun&&k.guard){
        k={};
        if(++w.timer[i]>=(step==1?70:25)){
            w.timer[i]=0;
            if(++step==3){step=0;++run.stats[i].points;}
            burst(f.x,425,gold,step==1?"BOHNEN":step==2?"FRISCH!":"+1 KANNE",7);
        }
    }else if(w.timer[i])--w.timer[i];
}
float relayX(int i){return (run.shift.field.marker[i]+i)%2?247.f:1033.f;}
int zoneDeck(){return (max(frame-1,0)/180)%4;}
float letterX(){return 348.f+292.f*((max(0,frame-1)/79)%3);}
void gamesStep(){
    auto& d=run.shift;auto& w=d.field;int id=sport();
    if((frame-1)%720==0){
        d.wave=id+1;w.task=false;
        for(int i=0;i<4;i++){
            w.npc[i]={};w.timer[i]=w.marker[i]=0;
            if(p[i].mode){p[i].stress=0;p[i].super=id==9?100:0;}
        }
        burst(640,231,gold,disciplines[id],9);
    }
    if(id==5)bowlingStep();
    if(id==4)lavaStep();
    if(id==7&&(frame-1)%79==0)w.task=false;
    for(int i=0;i<4;i++)if(active(i)){
        auto& f=p[i];auto& score=w.timer[i];
        if(id==0)score=max(score,clamp(535-int(f.y),0,650));
        if((id==1||id==9)&&abs(f.x-relayX(i))<53&&f.y>450){
            ++score;++w.marker[i];burst(f.x,411,tags[i],"+1",6);
        }
        if(id==3&&abs(f.y-decks[zoneDeck()].y)<50&&abs(f.x-centerOf(zoneDeck()))<97)++score;
        if(id==7&&!w.task&&abs(f.x-letterX())<45&&f.y>443){++score;w.task=true;burst(f.x,420,gold,"+1",6);}
        if(id==8&&f.x>524&&f.x<756&&f.y>451){
            bool alone=true;
            for(int j=0;j<4;j++)if(j!=i&&active(j)&&abs(p[j].x-640)<116&&p[j].y>451)alone=false;
            if(alone)++score;
        }
    }
}
void awardSport(){
    auto& w=run.shift.field;
    int high=0;
    for(int q:w.timer)high=max(high,q);
    for(int i=0;i<4;i++)if(p[i].mode&&w.timer[i]){
        int rank=1;
        for(int q:w.timer)if(q>w.timer[i])++rank;
        run.stats[i].points+=max(0,4-rank);
        if(w.timer[i]==high)++w.lap[i];
    }
}
bool sportTarget(int i,float x,float y,float reach,float height,int& mask){
    if(rule!=Olympics||sport()!=2)return false;
    float tx,ty;targetPoint(i,tx,ty);auto& w=run.shift.field;
    if(abs(x-tx)<reach+22&&abs(y-ty)<height+21){
        ++w.timer[i];++w.marker[i];mask|=16;burst(tx,ty,tags[i],"+1",5);
    }
    return true;
}
void shiftFrame(){
    if(rule==Horror)nightShift();
    if(rule==Lava)lavaStep();
    if(rule==Bowling)bowlingStep();
    if(rule==Olympics)gamesStep();
    if(rule==Pong)pongStep();
    if(enemiesAI())battalion();
    if(rule==Trainee){
        auto& w=run.shift.field;int i=run.shift.leader;
        w.value=min(5,run.stats[i].hits/4+frame/1500);
        if(w.value>w.power[i]){w.power[i]=w.value;p[i].super=100;burst(p[i].x,p[i].y-90,gold,"BEFÖRDERT!",12);}
    }
}
void modernInput(int i,Keys& k){
    auto& f=p[i];auto& d=run.shift;
    if(rule==Undercover)agentInput(i,k);
    if(rule==Hide)hiding(i,k);
    if(rule==Cartel)distribution(i,k);
    if(boxing())pitch(i,k);
    if(enemiesAI())squadInput(i,k);
    if(rule==SpaceShift){
        if(f.mode==3){
            int j=-1;float nearestDistance=2000;
            for(int other=0;other<4;other++)if(i!=other&&active(other)){
                float dist=std::hypot(p[other].x-f.x,p[other].y-f.y);
                if(dist<nearestDistance){nearestDistance=dist;j=other;}
            }
            if(j>=0){
                k.jump=p[j].y<f.y-31;k.guard=p[j].y>f.y+31;
                if(abs(p[j].x-f.x)>66)k.move=sign(p[j].x-f.x);
                if(nearestDistance<84&&!f.cd)k.hit=true;
            }
        }
        if(k.jump||k.guard){
            if(k.guard&&f.ground>0)f.y+=5;
            f.vy=k.jump?-302:302;f.ground=-1;
            k.jump=k.guard=false;
        }else if(!f.stun)f.vy*=.987f;
        if(f.y<124&&!f.stun)f.vy=165;
    }
    if(f.mode!=3)return;
    if(rule==Horror){
        int q=min(5,run.count);chase(i,k,keyX(q),keyY(q),false);
        if(std::hypot(f.x-d.x,f.y-43-d.y)<74&&!d.field.cycle)k.hit=true;
    }
    if(molten()&&coffeeLevel()<550){
        int highest=1;
        for(int j=2;j<=3;j++)if(decks[j].y<decks[highest].y)highest=j;
        chase(i,k,centerOf(highest),decks[highest].y,true);
        if(f.y>coffeeLevel()-35&&f.jumps>0&&f.vy>=-20)k.jump=true;
    }
    if(rule==Olympics){
        if(sport()==0){k={};k.jump=f.vy>=-80&&f.jumps>0;k.move=sign(640-f.x);}
        if(sport()==1||sport()==9)chase(i,k,relayX(i),535,false);
        if(sport()==2){float x,y;targetPoint(i,x,y);chase(i,k,x,y+47,true);}
        if(sport()==3)chase(i,k,centerOf(zoneDeck()),decks[zoneDeck()].y,true);
        if(sport()==7)chase(i,k,letterX(),535,false);
        if(sport()==8)chase(i,k,640,535,true);
    }
}
void shiftContacts(){
    auto& d=run.shift;
    for(auto& c:contacts){
        auto& f=p[c.victim];
        if(f.inv||f.roll||(f.guarding&&!c.grab))continue;
        if(rule==Executive){
            if(c.owner==d.leader){c.damage=c.damage*3/2;c.power+=24;}
            if(c.victim==d.leader)c.damage=max(1,c.damage*2/3);
        }
        if(rule==Trainee&&c.owner==d.leader)c.damage=max(1,c.damage*(6+2*d.field.value)/10);
        if(rule==Cartel&&c.owner>=0&&d.field.marker[c.victim]==2){
            d.field.marker[c.victim]=1;d.field.timer[c.victim]=0;
            burst(f.x,f.y-103,red,"VERSCHÜTTET!",9);
        }
        if(rule==Olympics&&sport()==6&&c.owner>=0)++d.field.timer[c.owner];
    }
}
bool shiftDone(){
    auto& d=run.shift;auto& w=d.field;
    if(rule==Weekend)return chairsDone();
    if(rule==Undercover){
        if(d.last<0&&d.charge<4&&run.count<15&&frame<limit)return false;
        winner=d.last>=0||run.count>=15?firstSeat(0):d.hidden;
    }else if(rule==Horror||enemiesAI()){
        run.passed=rule==Horror?run.count>=6:d.wave==roundCap()&&!w.remaining;
        if(!run.passed&&living()&&frame<limit&&(rule!=Horror||w.value>0))return false;
        winner=run.passed?firstSeat():-1;
    }else if(rule==Pong){
        if(max(d.score[0],d.score[1])<7&&frame<limit)return false;
        winner=compareTeams();
    }else if(rule==Hide){
        int survivor=-1;
        for(int i=0;i<4;i++)if(p[i].mode&&i!=d.leader&&w.marker[i]!=255)survivor=i;
        if(survivor>=0&&frame<limit)return false;
        winner=survivor<0?d.leader:survivor;
    }else if(rule==Executive||rule==Trainee){
        int lives=0;for(int i=0;i<4;i++)if(i!=d.leader)lives+=p[i].hp;
        auto& lead=p[d.leader];
        if(lives&&lead.hp&&frame<limit)return false;
        winner=lives==lead.hp?-1:lead.hp>lives?d.leader:firstSeat(1,true);
    }else{
        if(rule==Olympics&&frame%720==0)awardSport();
        if(rule==Cartel)for(int i=0;i<4;i++)if(run.stats[i].points>=4){winner=i;return true;}
        if(frame<limit)return false;
        if(rule==SpaceShift)for(auto& a:run.stats)a.points=a.kos-a.falls;
        winner=topScorer();
    }
    return true;
}
