#pragma once
// Cooperative fortifications. The same furniture can block zombies or feed visitors.
bool holdout(){return rule==Defense||rule==Zombie;}
float barricadeX(int j){return 301.f+226.f*j;}
int closestPost(float x){
    int n=int(std::round((x-301.f)/226.f));
    return clamp(n,0,3);
}
int nextGuest(int from,float reach){
    int pick=-1;
    auto& w=run.shift.field;
    for(int j=0;j<16;j++)if(w.npc[j].hp>0){
        auto& z=w.npc[j];float distance=abs(z.x-from);
        if(distance<reach){pick=j;reach=distance;}
    }
    return pick;
}
void guestWave(){
    auto& w=run.shift.field;
    bool zombie=rule==Zombie;
    int period=900;
    if((frame-1)%period==0){
        ++run.count;
        w.remaining=min(14,(zombie?4:6)+run.count+living());
        w.cycle=1;
        w.boost=zombie&&(run.count==3||run.count==6||!rnd(3));
        w.token+=3;
        radio::add(w.boost?"Der Abteilungszombie kommt!":"Welle "+to_string(run.count)+" ist unterwegs.",3,115);
    }
    if(w.remaining&&w.cycle>0&&!--w.cycle){
        for(auto& z:w.npc)if(!z.hp){
            bool boss=w.boost;
            int side=rnd(2);z={};z.x=side?1107:173;z.y=535;
            z.id=boss?devId:rnd(castSize);
            z.vx=(side?-1:1)*(.74f+.086f*run.count+rnd(21)*.01f);
            z.vy=boss?1.f:0.f;
            z.hp=boss?120+living()*32:17+run.count*3;
            --w.remaining;w.boost=0;break;
        }
        w.cycle=zombie?43:48;
    }
}
void hurtGuest(int target,int damage,int owner){
    auto& w=run.shift.field;
    auto& z=w.npc[target];
    if(!z.hp)return;
    z.hp=max(0,z.hp-damage);
    if(owner>=0)++run.stats[owner].hits;
    if(!z.hp){
        w.token=min(99,w.token+1);
        if(owner>=0)++run.stats[owner].points;
        burst(z.x,z.y-48,gold,rule==Zombie?"PAUSE!":"SATT!",5);
    }
}
void advanceDefense(){
    auto& w=run.shift.field;
    guestWave();
    for(int j=0;j<4;j++){
        if(w.timer[j])--w.timer[j];
        if(rule==Defense&&w.marker[j]>0&&!w.timer[j]){
            int target=nextGuest(int(barricadeX(j)),125+36*w.power[j]);
            if(target>=0){
                auto& z=w.npc[target];
                w.timer[j]=max(20,60-11*w.power[j]);
                burst(z.x,z.y-62,0x71ffd1,"",4);
                hurtGuest(target,8+5*w.power[j],-1);
            }
        }
    }
    for(auto& z:w.npc)if(z.hp){
        if(z.lock)--z.lock;
        bool stuck=false;
        for(int j=0;j<4;j++)if(w.marker[j]&&abs(z.x-barricadeX(j))<24){
            stuck=true;
            if(!z.lock){
                w.marker[j]=max(0,w.marker[j]-(z.vy?21:8));z.lock=47;
                if(!w.marker[j])burst(barricadeX(j),501,red,"DEFEKT",7);
            }
            break;
        }
        if(!stuck&&!z.lock&&rule==Zombie){
            for(int i=0;i<4;i++)if(active(i)&&abs(p[i].x-z.x)<35&&p[i].y>463){
                hit(i,sign(z.vx),z.vy?21:11,z.vy?128:92,false);z.lock=67;break;
            }
        }
        if(!stuck)z.x+=z.vx;
        if(abs(z.x-640)<19){
            w.value=max(0,w.value-(z.vy?24:6));z.hp=0;
            burst(640,450,red,rule==Zombie?"DURCHBRUCH!":"HUNGER!",10);
        }
    }
}
int reviveAt(int i){
    for(int j=0;j<4;j++)if(p[j].mode&&!p[j].hp&&abs(p[i].x-clamp(p[j].x,239.f,1041.f))<82&&p[i].y>446)return j;
    return -1;
}
void defenseInput(int i,Keys& k){
    auto& w=run.shift.field;auto& f=p[i];bool zombie=rule==Zombie;
    int j=closestPost(f.x);
    if(f.mode==3){
        bool assigned=false;
        if(zombie)for(int a=0;a<4;a++)if(!assigned&&p[a].mode&&!p[a].hp){
            // Clear a path before reviving. A downed ally behind a column of
            // zombies used to lock the surviving bot in a direction-only walk.
            int blocking=nextGuest(int(f.x),82);
            if(blocking>=0&&reviveAt(i)<0)chase(i,k,w.npc[blocking].x,535,true);
            else chase(i,k,clamp(p[a].x,239.f,1041.f),535,false);
            if(reviveAt(i)>=0){k={};k.guard=k.heavy=true;}
            assigned=true;
        }
        if(!assigned&&zombie&&w.lap[i]<2&&w.token>=5){k={};k.guard=k.special=true;assigned=true;}
        if(!assigned&&w.token>=3){
            for(int q=0;q<4;q++){
                int post=(q+i*3)%4;
                if(w.marker[post]>27&&(zombie||w.power[post]>=3))continue;
                chase(i,k,barricadeX(post),535,false);
                if(abs(f.x-barricadeX(post))<36&&f.y>=469){k={};k.guard=k.hit=true;}
                assigned=true;break;
            }
        }
        if(!assigned){
            int target=nextGuest(int(f.x),2000);
            if(target>=0)chase(i,k,w.npc[target].x,535,true);
            else chase(i,k,barricadeX(i),535,false);
        }
    }
    if(!k.guard||f.stun)return;
    if(zombie&&k.heavy){
        int down=reviveAt(i);
        if(down>=0){
            auto& friendSeat=p[down];
            friendSeat.hp=1;friendSeat.wait=20;
            burst(f.x,f.y-76,gold,"WIEDER DA!",16);++run.stats[i].points;
        }
        k={};
    }else if(zombie&&k.special){
        if(w.token>=5&&w.lap[i]<3){
            w.token-=5;++w.lap[i];burst(f.x,f.y-85,gold,"WERKZEUG +1",9);
        }
        k={};
    }else if(k.hit&&abs(f.x-barricadeX(j))<66&&f.y>455){
        if(w.token>=3&&(w.marker[j]<58||(!zombie&&w.power[j]<3))){
            w.token-=3;
            w.power[j]=!w.marker[j]?1:min(3,w.power[j]+1);
            w.marker[j]=85;w.timer[j]=0;
            burst(barricadeX(j),478,gold,zombie?"BARRIKADE":"IMBISS",8);
        }
        k={};
    }
}
float suspectX(int j){return 300.f+226*j;}
int suspectNear(float x){return closestPost(x);}
void detectiveInput(int i,Keys& k){
    auto& d=run.shift;auto& w=d.field;auto& f=p[i];
    int& clues=w.marker[i];int target=suspectNear(f.x);
    if(w.timer[i])--w.timer[i];
    if(f.mode==3){
        int dest=clues==0?(i+1)%4:clues==1?(i+3)%4:w.rival;
        chase(i,k,suspectX(dest),535,false);
        if(abs(f.x-suspectX(dest))<43&&!w.timer[i]&&frame>265){
            k={};k.guard=true;
            if(clues>=2)k.heavy=true;else k.hit=true;
        }
    }
    if(f.stun||w.timer[i]||!k.guard||f.y<454||abs(suspectX(target)-f.x)>71)return;
    if(k.hit&&clues<2){
        if(!clues||w.power[i]!=target+1){
            w.power[i]=target+1;clues++;w.timer[i]=f.mode==3?265+int(scramble(roundKey^unsigned(i*193+clues))%90):50;
            burst(f.x,393,gold,clues==1?(w.rival<2?"ROTE TASSE":"BLAUE TASSE"):(w.rival%2?"MIT MILCH":"SCHWARZ"),13);
        }else burst(f.x,393,red,"ANDERER ZEUGE!",6);
        k={};
    }else if(k.heavy){
        if(clues<2){burst(f.x,399,gold,"ZWEI HINWEISE!",7);w.timer[i]=60;}
        else if(target==w.rival){if(d.last<0)d.last=i;}
        else{clues=0;w.timer[i]=180;burst(f.x,395,red,"FALSCHE SPUR",8);}
        k={};
    }
}
void zone(){
    auto& d=run.shift;
    int id=(frame/540+int(roundKey%4))%4;
    d.x=centerOf(id);d.y=decks[id].y;
    int who=-1;
    for(int i=0;i<4;i++)if(active(i)&&abs(p[i].x-d.x)<79&&abs(p[i].y-d.y)<52){
        if(who>=0){who=-1;break;}
        who=i;
    }
    d.owner=who;if(who>=0)++run.stats[who].points;
}
void hotPass(int next,bool fresh){
    auto& d=run.shift;
    d.owner=next;d.lock=37;
    if(fresh)d.field.cycle=295+rnd(250);
    if(next>=0)burst(p[next].x,p[next].y-87,gold,fresh?"EILPAKET":"WEITER!",5);
}
void tickParcel(){
    auto& d=run.shift;
    if(d.lock)--d.lock;
    if(d.owner<0||!active(d.owner)){
        int next=firstSeat(-1,true);
        if(next>=0)hotPass(next,true);
        return;
    }
    auto& f=p[d.owner];
    if(--d.field.cycle<=0){
        int i=d.owner;
        burst(f.x,f.y-65,red,"KABUMM!",30);tone(435,41,.25f);
        fall(i);d.owner=-1;return;
    }
    if(!d.lock)for(int j=0;j<4;j++)if(j!=d.owner&&active(j)&&abs(f.x-p[j].x)<45&&abs(f.y-p[j].y)<59){
        hotPass(j,false);break;
    }
}
void targetPoint(int i,float& x,float& y){
    constexpr int route[]={0,1,3,2,0,3,1,0,2,3};
    auto& w=run.shift.field;
    int id=route[w.marker[i]%10];
    auto& deck=decks[id];x=centerOf(id)+deck.w*.32f*sin(frame*.032f+i*1.63f);y=deck.y-47;
}
void extraStep(){
    auto& d=run.shift;auto& w=d.field;
    if(holdout())advanceDefense();
    if(rule==HotParcel)tickParcel();
    if(rule==Canteen)zone();
    if(rule==Precision)for(int& n:w.timer)if(n>0)--n;
    if(rule==Dice){
        if(frame%1200==0&&frame<limit){
            if(w.signs==63)w.signs=1<<w.value;
            int roll=rnd(6-std::popcount(unsigned(w.signs)));
            for(int j=0;j<6;j++)if(!(w.signs&(1<<j))&&roll--==0){
                w.value=j;w.signs|=1<<j;break;
            }
            tone(593,1312,.19f);burst(640,233,gold,dieFaces[w.value],18);
        }
        for(auto& f:p)if(f.hp){
            if(w.value==1&&f.ground<0){
                f.vy=clamp(f.vy*.948f,-290.f,290.f)-(opt.gravity==0?1510.f:opt.gravity==1?2020.f:2440.f)*dt;
                if(f.y<120)f.vy=180;
            }
            if(w.value==5)f.super=100;
        }
    }
}
void extraInput(int i,Keys& k){
    auto& d=run.shift;auto& w=d.field;
    auto& f=p[i];
    if(holdout()){defenseInput(i,k);return;}
    if(rule==Detective){detectiveInput(i,k);return;}
    if(rule==Dice){
        if(w.value==3)std::swap(k.hit,k.special);
        if(w.value==1&&f.ground<0){
            if(k.guard||f.mode==3)f.vy+=62;
            if(k.jump)f.vy=-310;
        }
    }
    if(f.mode!=3)return;
    if(rule==Canteen)chase(i,k,d.x,d.y,true);
    if(rule==Precision){float x,y;targetPoint(i,x,y);chase(i,k,x,y+47,true);}
    if(rule==HotParcel&&d.owner>=0){
        if(i==d.owner){
            int closest=-1;float minDist=2000;
            for(int j=0;j<4;j++)if(j!=i&&active(j)){
                float distance=abs(p[j].x-f.x)+abs(p[j].y-f.y);
                if(distance<minDist){minDist=distance;closest=j;}
            }
            if(closest>=0)chase(i,k,p[closest].x,p[closest].y,true);
        }else if(d.field.cycle<112){
            chase(i,k,p[d.owner].x>640?310:970,406,false);
        }
    }
}
bool specialTarget(int i,float x,float y,float reach,float height,int damage,int& mask){
    auto& d=run.shift;auto& w=d.field;
    if(secretRoom()){
        if(abs(x-run.tx)<reach+26&&abs(y-run.ty)<height+21){
            mask|=16;
            if(++w.token==3){
                w.found=true;
                for(auto& f:p)if(f.hp){f.stress=0;f.super=100;}
                leaveRoom();
            }else roomTarget();
        }
        return true;
    }
    if(holdout()){
        bool hitAny=false;
        for(int j=0;j<16;j++){
            auto& guest=w.npc[j];
            if(guest.hp&&abs(x-guest.x)<reach+23&&abs(y-guest.y+45)<height+24){
                hurtGuest(j,damage+w.lap[i]*5,i);hitAny=true;
            }
        }
        if(hitAny)mask|=16;
        return true;
    }
    if(rule==Precision){
        float tx,ty;targetPoint(i,tx,ty);
        if(w.marker[i]<10&&!w.timer[i]&&abs(x-tx)<reach+19&&abs(y-ty)<height+18){
            mask|=16;++w.marker[i];w.timer[i]=18;
            run.stats[i].points=w.marker[i];tone(350+w.marker[i]*40,920,.07f);
            burst(tx,ty,tags[i],"P"+to_string(i+1),7);
            if(w.marker[i]==10&&d.last<0)d.last=i;
        }
        return true;
    }
    return false;
}
void extraContacts(){
    auto& d=run.shift;
    for(auto& c:contacts){
        auto& f=p[c.victim];
        if(f.inv||f.roll||(f.guarding&&!c.grab))continue;
        if(rule==HotParcel&&c.owner==d.owner&&!d.lock&&c.owner>=0&&active(c.victim))hotPass(c.victim,false);
        if(rule==Dice&&d.field.value==2){
            float next=clamp(1280-f.x,209.f,1071.f);
            if(abs(next-f.x)<78)next=f.x<640?912:321;
            f.x=next;f.y=405;f.ground=-1;
            burst(next,367,tags[c.victim],"SPRUNG!",7);
        }
    }
}
void nextBoss(){
    auto& d=run.shift;auto& w=d.field;
    d.boss=gauntlet[d.wave++];d.windup=0;
    w.boost=rnd(5);++d.ability[w.boost];w.deadline=frame+170;
    shots.clear();drop={};
    for(auto& f:p)if(f.hp){
        f.stress=max(0,f.stress-12);f.inv=max(f.inv,80);f.cd=0;
        f.attack=0;f.move=0;f.charge=0;
    }
    auto& b=run.chief;int hp=b.maximum+6;b={};
    b.health=b.maximum=hp;b.action=rnd(3);
    tone(415,980,.25f);burst(640,223,gold,perks[w.boost],20);
}
bool doneExtra(){
    auto& d=run.shift;auto& w=d.field;
    if(rule==Royale)return chairsDone();
    if(rule==Forklift)return raceDone();
    if(rule==Rush){
        if(run.chief.health==0&&d.wave<int(std::size(gauntlet))&&living()&&frame<limit){nextBoss();return false;}
        if(run.chief.health>0&&living()&&frame<limit)return false;
        run.passed=!run.chief.health&&d.wave==int(std::size(gauntlet));
        winner=run.passed?firstSeat(0):-1;
    }else if(holdout()){
        if(w.value>0&&living()&&frame<limit)return false;
        run.passed=w.value>0&&living();
        winner=run.passed?firstSeat(0):-1;
    }else if(rule==Detective||rule==Precision){
        if(d.last<0&&frame<limit)return false;
        winner=d.last;
        if(rule==Precision&&winner>=0&&!preview&&!cpuShow&&p[winner].mode!=3&&p[winner].mode!=8){
            auto& record=file().second.precision;
            if(!record||frame<record){record=frame;w.value=frame;file().dirty=true;w.task=true;}
        }
    }else if(rule==HotParcel){
        if(living()>1&&frame<limit)return false;
        for(int i=0;i<4;i++)run.stats[i].points=p[i].hp;
        winner=topScorer();
    }else{
        if(rule==Canteen)for(int i=0;i<4;i++)if(run.stats[i].points>=1200){winner=i;return true;}
        if(frame<limit)return false;
        if(rule==Dice)for(int i=0;i<4;i++)run.stats[i].points=run.stats[i].kos-run.stats[i].falls;
        winner=topScorer();
    }
    return true;
}
