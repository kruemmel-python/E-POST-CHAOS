#pragma once
// Simulated entirely on the authoritative machine. Decisions use the normal
// action bindings, including for network seats and computer-controlled desks.
const string sectors[]={"Poststelle","Kantine","Werkstatt","Empfang","Direktion","Serverraum","Archiv","Lager","Entwicklung"};
const string branches[]={"Versand","Forschung","Personal"};
const string roomNames[]={"Paketlager","Reparaturhalle","Knotenpunkt","Chefprüfung"};
bool captured(const Board& plan){return std::popcount(unsigned(plan.blue))>=5||std::popcount(unsigned(plan.red))>=5;}
int nextSector(const Board& plan,int from,int dir=1){
    for(int j=0;j<9;j++){
        int id=(from+dir*j+90)%9;
        if(!((plan.blue|plan.red)&(1<<id)))return id;
    }
    return 0;
}
int deepEarned(const DeepShift& c){return c.bonus[0]+c.bonus[1]+c.bonus[2]+c.bonus[3];}
bool owesPerk(const DeepShift& c){return deepEarned(c)<c.room-1;}
int seatTotal(){return std::popcount(unsigned(run.shift.activeSeats));}
void arcadeSetup(int ids[],int n){
    auto& d=run.shift;auto& w=d.field;auto& s=d.room;
    limit=4500;
    for(int j=0;j<4;j++)s.level[j]=vehicle[j];
    if(rule==Contract||rule==OfficeKart){setWheels();return;}
    if(rule==Golf||rule==Pilot){prepareSport();return;}
    s=Session{};
    if(rule==Outing){limit=6300;w.value=5;}
    if(rule==Bean){limit=10200;d.x=640;d.y=488;}
    if(rule==CaptureCoffee)limit=5400;
    if(rule==Express){d.x=640;d.y=488;s.index=roundKey%2;}
    if(rule==Inventory)for(int j=0;j<4;j++)s.tools[j]=2+int((roundKey+j)%3);
    if(rule==Empire){
        limit=5400;
        for(int i=0;i<4;i++){s.cash[i]=5;s.tools[i]=i%3;}
    }
    if(rule==Council||rule==Virus){
        d.leader=leader>=0&&leader<4&&(d.activeSeats&(1<<leader))?leader:ids[roundKey%n];
        if(rule==Virus){
            limit=2700;for(int i=0;i<4;i++)d.team[i]=int(i==d.leader);
            s.cool[d.leader]=260;
        }
    }
    if(rule==DebugTeam){d.leader=ids[0];w.deadline=1;limit=6100;}
    if(rule==Marathon){
        auto& z=file().deep;
        if(owesPerk(z))++z.bonus[roomPerk>=0?roomPerk%4:(z.room-2)%4];
        roomPerk=-1;d.wave=z.room;limit=5400;
        unsigned seed=scramble(0x5843a8u+unsigned(d.wave)*7717);
        s.index=d.wave%4==0?3:int(seed%3);
        stage=int((seed/3)%arenaCount);
        for(int j=0;j<4;j++)s.level[j]=z.bonus[j];
        w.value=s.index==0?3+min(5,d.wave/8):s.index==1?5+min(9,d.wave/5):s.index==2?450+min(1250,d.wave*20):0;
        if(s.index==3){
            d.boss=23+int(seed%10);
            auto& b=run.chief;s.pace=1;
            b.maximum=b.health=(215+min(1700,d.wave*14))*(n+1)/2;
        }
    }
    if(rule==CompanyWar){
        auto& map=file().map;
        if(captured(map))map=Board{};
        s.map=map;
        s.map.target=nextSector(map,mapTarget<0?int(roundKey%9):mapTarget);mapTarget=-1;
        stage=std::array<int,9>{0,8,7,48,18,17,54,32,45}[s.map.target];
        limit=2700;d.wave=map.rounds+1;
    }
}
float postGate(int id){return id?1018.f:262.f;}
bool arrived(int i,float x,float y=535.f){return active(i)&&abs(p[i].x-x)<54&&abs(p[i].y-y)<55;}
int nearestSeat(int i,bool opponent=true){
    int rival=-1;float span=5000;
    for(int j=0;j<4;j++)if(i!=j&&active(j)&&(!opponent||enemy(i,j))){
        float d=std::hypot(p[i].x-p[j].x,p[i].y-p[j].y);
        if(d<span){span=d;rival=j;}
    }
    return rival;
}
void coffeeStep(){
    auto& d=run.shift;auto& s=d.room;
    for(int teamId=0;teamId<2;teamId++){
        int i=s.cash[teamId]-1;
        if(i>=0&&(!active(i)||p[i].stun)){s.cash[teamId]=0;s.cool[teamId]=33;continue;}
        if(i<0){
            if(!s.cool[teamId])for(int j=0;j<4;j++)if(side(j)==teamId&&arrived(j,postGate(1-teamId))){
                s.cash[teamId]=j+1;burst(p[j].x,397,tags[j],"KAFFEE!",7);break;
            }
        }else if(arrived(i,postGate(teamId))){
            ++run.stats[i].points;++d.score[teamId];s.cash[teamId]=0;s.cool[teamId]=73;
            burst(p[i].x,397,tags[i],"SERVIERT",7);
        }
    }
}
void coffeeAI(int i,Keys& k){
    auto& s=run.shift.room;int teamId=side(i),carrier=s.cash[teamId]-1,enemyCarrier=s.cash[1-teamId]-1;
    if(carrier==i)chase(i,k,postGate(teamId),535,false);
    else if(enemyCarrier>=0&&active(enemyCarrier)&&(carrier>=0||i!=firstSeat(teamId,true)))
        chase(i,k,p[enemyCarrier].x,p[enemyCarrier].y,true);
    else chase(i,k,postGate(1-teamId),535,false);
}
void releaseOrder(int next=-1){
    auto& d=run.shift;
    d.owner=next;d.lock=next>=0?49:25;
    if(next<0){d.x=640;d.y=485;}
    else burst(p[next].x,p[next].y-96,gold,rule==Bean?"BOHNE!":"EXPRESS",7);
}
void packageStep(){
    auto& d=run.shift;
    if(d.lock)--d.lock;
    if(d.owner<0){
        if(!d.lock){
            int id=claimant(d.x,d.y,51,60);
            if(id>=0)releaseOrder(id);
        }
        return;
    }
    int i=d.owner;
    if(!active(i)){releaseOrder();return;}
    d.x=p[i].x;d.y=p[i].y-145;
    if(rule==Bean)++run.stats[i].points;
    if(rule==Express&&arrived(i,postGate(d.room.index))){
        ++run.stats[i].points;++run.count;d.room.index^=1;
        burst(p[i].x,411,gold,"ZUGESTELLT!",11);releaseOrder();
    }
}
void packageAI(int i,Keys& k){
    auto& d=run.shift;int j=d.owner;
    if(j<0)chase(i,k,d.x,d.y+44,false);
    else if(i!=j)chase(i,k,p[j].x,p[j].y,true);
    else if(rule==Express)chase(i,k,postGate(d.room.index),535,false);
    else{
        int close=nearestSeat(i);
        if(close>=0)chase(i,k,p[close].x>640?369.f:911.f,frame%345<172?376.f:535.f,true);
    }
}
int tripDeck(){return (run.count*5+2)%4;}
void busStep(){
    auto& d=run.shift;
    if(d.room.index==0&&run.count>=5){d.room.index=1;run.count=0;d.lock=0;burst(640,245,gold,"ALLE EINSTEIGEN!",18);}
    if(d.room.index==1){
        int id=tripDeck();
        int i=claimant(centerOf(id),decks[id].y-39,45,56);
        if(i>=0&&!d.lock){
            ++run.stats[i].points;++run.count;d.lock=26;burst(p[i].x,p[i].y-76,gold,"DABEI!",7);
        }
        if(d.lock)--d.lock;
        if(run.count==6){d.room.index=2;run.count=0;d.lock=0;burst(640,245,gold,"GEPÄCK EINLADEN!",18);}
    }
    if(d.room.index==2)pass();
}
float zoneCenter(){return centerOf((max(0,frame)/450+run.shift.room.map.target)%4);}
float zoneHeight(){return decks[(max(0,frame)/450+run.shift.room.map.target)%4].y;}
void defendSector(){
    auto& d=run.shift;int strength[2]{};
    for(int i=0;i<4;i++)if(arrived(i,zoneCenter(),zoneHeight()))++strength[side(i)];
    if(rule==Marathon){if(strength[0])++run.count;}
    else if(strength[0]!=strength[1]){
        int id=strength[0]<strength[1];++d.score[id];
        for(int i=0;i<4;i++)if(side(i)==id&&arrived(i,zoneCenter(),zoneHeight()))++run.stats[i].points;
    }
}
void empireChoice(int i,Keys& k){
    auto& s=run.shift.room;auto& f=p[i];
    if(f.mode==3&&!s.cool[i]&&s.cash[i]>=3){
        int focus=(i+frame/420)%3;
        k={};k.guard=true;k.hit=focus==0;k.heavy=focus==1;k.special=focus==2;
    }
    if(!k.guard||k.jump||int(k.hit)+int(k.heavy)+int(k.special)!=1||f.stun)return;
    if(!s.cool[i]&&s.cash[i]>=3){
        int pick=k.hit?0:k.heavy?1:2;
        s.tools[i]=pick;++s.sector[3*i+pick];s.cash[i]-=3;s.cool[i]=202;
        if(pick==2)f.stress=max(0,f.stress-30);
        burst(f.x,f.y-102,tags[i],branches[pick]+" +1",8);
    }
    k={};
}
void economy(){
    auto& s=run.shift.room;
    if(frame%900==1){
        s.index=(s.index+1+rnd(2))%3;
        burst(640,244,gold,branches[s.index]+" BOOM!",10);
    }
    if(frame%180)return;
    for(int i=0;i<4;i++)if(p[i].mode){
        int* dep=s.sector+i*3;
        s.cash[i]+=1+dep[0]/3+int(s.tools[i]==s.index);
        run.stats[i].points+=dep[0]+dep[1]+dep[2]+dep[s.index];
        if(p[i].hp)p[i].stress=max(0,p[i].stress-dep[2]);
    }
}
void inventoryInput(int i,Keys& k){
    auto& s=run.shift.room;auto& f=p[i];auto& w=run.shift.field;
    int amount=s.tools[i],closest=bureau(f.x);
    if(f.mode==3){
        int goal=amount-2;
        if(run.stats[i].points&&run.stats[i].points%3==0&&!w.timer[i])goal=3;
        chase(i,k,postX(goal),535,false);
        if(arrived(i,postX(goal))&&!s.cool[i]){k={};k.guard=k.hit=true;}
    }
    if(!k.guard||!k.hit||k.special||k.heavy||f.stun||s.cool[i]||!arrived(i,postX(closest)))return;
    if(closest==3&&!w.timer[i]){
        w.timer[i]=360;
        for(int j=0;j<4;j++)if(i!=j&&active(j)){s.tools[j]=2+(s.tools[j]-1)%3;s.cool[j]=75;}
        burst(f.x,401,red,"UMSORTIERT!",9);
    }else if(closest<3&&amount==closest+2){
        ++run.stats[i].points;s.tools[i]=2+(amount-1+rnd(2))%3;
        burst(f.x,401,tags[i],"+1",8);
    }else if(closest<3){run.stats[i].points=max(0,run.stats[i].points-1);burst(f.x,401,red,"VERZÄHLT",7);}
    s.cool[i]=82;k={};
}
void decay(){
    auto& s=run.shift.room;
    for(int j=0;j<12;j++){
        if(s.sector[j]>0&&!--s.sector[j])s.sector[j]=-139;
        if(s.sector[j]<0)++s.sector[j];
    }
    for(int i=0;i<4;i++)if(active(i)){
        auto& f=p[i];int ground=f.ground;
        if(ground<0)continue;
        if(!floorReady(ground,f.x)){f.ground=-1;f.y+=5;f.vy=111;continue;}
        if(!ground){
            int tile=floorTile(f.x);
            if(!s.sector[tile])s.sector[tile]=51;
        }else if(!s.level[ground])s.level[ground]=67;
    }
    for(int j=1;j<4;j++)if(s.level[j]&&!--s.level[j])s.disabled[j]=176;
}
void cableStep(){
    for(int i=0;i<4;i++)if(active(i))for(int j=i+1;j<4;j++)if(active(j)&&side(i)==side(j)){
        auto& a=p[i];auto& b=p[j];float x=b.x-a.x,y=b.y-a.y,span=std::hypot(x,y);
        if(span>231){
            float tension=min(94.f,(span-231)*.56f)/span;
            a.vx+=x*tension;b.vx-=x*tension;a.vy+=y*tension;b.vy-=y*tension;
        }else if(span<97&&frame%43==0){a.super=min(100,a.super+4);b.super=min(100,b.super+4);}
    }
}
void infect(){
    auto& d=run.shift;int sick=0;
    for(int i=0;i<4;i++)if(p[i].mode&&side(i)&&active(i)&&!d.room.cool[i]){
        for(int j=0;j<4;j++)if(!side(j)&&active(j)&&abs(p[i].x-p[j].x)<45&&abs(p[i].y-p[j].y)<65){
            d.team[j]=1;d.room.cool[j]=99;++run.stats[i].points;
            burst(p[j].x,p[j].y-98,0xb6ed56,"MONTAG!",8);
        }
    }
    for(int i=0;i<4;i++)if(p[i].mode&&side(i))++sick;
    run.count=sick;
}
void arcadeStep(){
    auto& d=run.shift;auto& s=d.room;
    for(int& v:s.cool)if(v)--v;
    if(rule!=Marathon)for(int& v:s.disabled)if(v)--v;
    if(rule==Pilot)mechStep();
    if(rule==Outing)busStep();
    if(rule==CaptureCoffee)coffeeStep();
    if(rule==Express||rule==Bean)packageStep();
    if(rule==Empire)economy();
    if(rule==Inventory)for(int& v:d.field.timer)if(v)--v;
    if(rule==Crumble)decay();
    if(rule==Ghosts&&s.pace)--s.pace;
    if(rule==Council){
        for(int i=0;i<4;i++)if(active(i))s.cash[i]=min(100,s.cash[i]+int(frame%3==0));
    }
    if(rule==Virus)infect();
    if(rule==Cable)cableStep();
    if(rule==CompanyWar)defendSector();
    if(rule==DebugTeam){
        battalion();
        if(frame%270==0)for(int i=0;i<4;i++)if(active(i))p[i].glitch=39;
    }
    if(rule==Marathon){
        if(s.index==0)pass();
        if(s.index==2)defendSector();
        if(s.index==3)nightPulse();
        if(frame%183==0)for(int j=0;j<min(9,d.wave/2+1);j++)
            shots.push_back({236.f+119.f*j,-24.f-j*38.f,0,410,-1,134,2});
        for(auto& f:p)if(f.hp){
            if(frame%300==0)f.stress=max(0,f.stress-4*min(10,s.level[1]));
            if(frame==1)f.inv=max(f.inv,45*min(4,s.level[2]));
        }
    }
    if(rule==Invisible)for(int i=0;i<4;i++)if(active(i)){
        auto& u=d.field.npc[i];auto& f=p[i];
        if(u.lock)--u.lock;
        if(frame%27==i*3&&f.ground>=0){
            u.x=f.x;u.y=f.y;u.lock=41;u.id=f.k;
            tone(122+i*88,83,.045f,.055f);
        }
    }
}
void arcadeInput(int i,Keys& k){
    auto& d=run.shift;auto& f=p[i];auto& s=d.room;
    if(rule==Empire)empireChoice(i,k);
    if(rule==Inventory)inventoryInput(i,k);
    if(rule==DebugTeam)squadInput(i,k);
    if(rule==Council){
        if(f.mode==3&&s.cash[i]==100){k={};k.guard=k.special=true;}
        if(k.guard&&k.special&&!k.heavy&&!k.hit&&s.cash[i]==100&&!f.stun){
            if(d.leader==i){
                for(int j=0;j<4;j++)if(active(j)&&j!=i)p[j].glitch=91;
                burst(f.x,f.y-101,red,"PAUSE GEKÜRZT",11);
            }else{
                p[d.leader].stun=max(p[d.leader].stun,34);
                for(int j=0;j<4;j++)if(j!=d.leader)p[j].stress=max(0,p[j].stress-13);
                burst(f.x,f.y-101,gold,"STREIK!",11);
            }
            s.cash[i]=0;k={};
        }
    }
    if(f.mode!=3)return;
    if(rule==Outing&&s.index==1)chase(i,k,centerOf(tripDeck()),decks[tripDeck()].y,false);
    if(rule==CaptureCoffee)coffeeAI(i,k);
    if(rule==Express||rule==Bean)packageAI(i,k);
    if(rule==Crumble){
        bool danger=f.ground==0?s.sector[floorTile(f.x)]>0&&s.sector[floorTile(f.x)]<22:
            f.ground>0&&s.level[f.ground]<22;
        if(danger&&f.jumps){k={};k.jump=true;k.move=sign(640-f.x);}
    }
    if(rule==CompanyWar||(rule==Marathon&&s.index==2))chase(i,k,zoneCenter(),zoneHeight(),rule==CompanyWar);
    if(rule==Virus){
        int j=nearestSeat(i);
        if(j>=0){
            if(side(i))chase(i,k,p[j].x,p[j].y,false);
            else chase(i,k,p[j].x>640?331.f:950.f,frame%260>125?362.f:535.f,true);
        }
    }
    if(rule==Invisible&&invisible(nearestSeat(i)<0?i:nearestSeat(i))){
        int j=nearestSeat(i);
        if(j>=0&&d.field.npc[j].lock)chase(i,k,d.field.npc[j].x,d.field.npc[j].y,true);
    }
}
void arcadeContacts(){
    auto& d=run.shift;auto& s=d.room;
    for(auto& c:contacts){
        auto& f=p[c.victim];
        if(f.inv||f.roll||(f.guarding&&!c.grab))continue;
        if((rule==Bean||rule==Express)&&d.owner==c.victim&&c.owner>=0&&!d.lock)releaseOrder(c.owner);
        if(rule==SlowChaos)slow=max(25,slow);
        if(rule==Council&&c.owner==d.leader){c.damage=c.damage*3/2;c.power+=18;}
        if(rule==Empire&&c.owner>=0){
            c.damage+=min(16,s.sector[3*c.owner+1]*2);
            if(!s.tail[c.owner]&&s.cash[c.victim]){--s.cash[c.victim];++s.cash[c.owner];s.tail[c.owner]=1;}
        }
    }
    if(rule==Empire&&frame%83==0)std::fill_n(s.tail,4,0);
}
bool stockDone(){
    int first=-1;bool competing=false;
    for(int i=0;i<4;i++)if(p[i].hp){
        if(first<0)first=i;
        else if(enemy(i,first))competing=true;
    }
    if(competing&&frame<limit)return false;
    winner=first;
    if(competing){
        int best=-100000;
        for(int i=0;i<4;i++)if(p[i].mode){
            int value=0;
            for(int j=0;j<4;j++)if(!enemy(i,j)&&p[j].hp)value+=1000*p[j].hp-p[j].stress;
            if(value>best){best=value;winner=i;}else if(value==best&&winner>=0&&enemy(i,winner))winner=-1;
        }
    }
    return true;
}
bool arcadeDone(){
    auto& d=run.shift;auto& s=d.room;auto& w=d.field;
    if(rule==Contract)return chairsDone();
    if(rule==OfficeKart)return raceDone();
    if(rule==Golf)return golfEnd();
    if(rule==Ghosts||rule==Crumble||rule==Council||rule==Cable)return stockDone();
    if(rule==Pilot){
        if(living()>1&&frame<limit)return false;
        for(int j=0;j<4;j++)run.stats[j].points=w.npc[j].hp;
        winner=topScorer();return true;
    }
    if(rule==CaptureCoffee||rule==CompanyWar){
        int required=rule==CompanyWar?710:4;
        if(max(d.score[0],d.score[1])<required&&frame<limit)return false;
        winner=compareTeams();
        if(rule==CompanyWar&&winner>=0){
            int bit=1<<s.map.target;
            if(side(winner))s.map.red|=bit;else s.map.blue|=bit;
            ++s.map.rounds;auto& state=file();state.map=s.map;state.dirty=true;
        }
        return true;
    }
    if(rule==Outing||rule==Marathon||rule==DebugTeam){
        bool done=rule==Outing?s.index==2&&run.count>=3:rule==DebugTeam?d.wave==roundCap()&&!w.remaining:
            s.index==3?run.chief.health==0:run.count>=w.value;
        if(!done&&frame<limit&&living())return false;
        run.passed=done;winner=done?firstSeat():-1;
        if(rule==Marathon){
            auto& state=file();auto& z=state.deep;
            if(done){z.best=max(z.best,d.wave);z.room=min(9999,d.wave+1);}
            else{z.room=1;std::fill_n(z.bonus,4,0);}
            state.dirty=true;
        }
        return true;
    }
    if(rule==Virus){
        if(run.count<seatTotal()&&frame<limit)return false;
        winner=firstSeat(run.count==seatTotal()?1:0);return true;
    }
    if(frame<limit){
        for(int j=0;j<4;j++)if((rule==Bean&&run.stats[j].points>=3600)||(rule==Express&&run.stats[j].points>=5)||(rule==Inventory&&run.stats[j].points>=10)){
            winner=j;return true;
        }
        return false;
    }
    if(rule==Invisible||rule==SlowChaos)for(auto& a:run.stats)a.points=a.kos-a.falls;
    winner=topScorer();return true;
}
