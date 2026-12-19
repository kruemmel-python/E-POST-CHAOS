#pragma once
// All supers telegraph for 18 steps. The mask is shared for the entire melee move.
void finisher(int i){
    auto& f=p[i];int age=24-f.attack;
    if(age<0)return;
    auto fire=[&](float x,float y,float vx,float vy,int life,int kind){
        shots.push_back({x,y,vx,vy,i,life,kind});
    };
    float x=f.x,y=f.y-45;
    switch(f.k){
        case 0:
            if(age<14){f.vx=f.face*min(900.f,abs((f.face>0?1100.f:180.f)-x)*8);wave(i,86,26,145);}
            break;
        case 1:wave(i,146,25,143,true);break;
        case 2:if(!age){fire(x,y,920.f*f.face,0,72,0);fire(x,y-90,920.f*f.face,0,72,0);}break;
        case 3:wave(i,80+age*16,24,140);break;
        case 4:if(!age)for(int d:{-1,1})fire(x,y,d*780.f,0,38,3);break;
        case 5:if(!age){f.vy=-820;f.ground=-1;}if(age<16)wave(i,118,27,143,true);break;
        case 6:if(!age)for(int n=-2;n<=2;n++)fire(x+n*105,y-205,0,135,65,4);break;
        case 7:if(!age)for(int d:{-1,1})fire(x,y,810.f*d,0,49,7);break;
        case 8:if(!age)for(int n=-2;n<=2;n++)fire(x,y,780.f*f.face,175.f*n,39,7);break;
        case 9:
            if(!age){f.x=clamp(x+f.face*145,180.f,1100.f);f.face=-f.face;burst(x,y,gold);}
            if(age<5)wave(i,126,25,141);
            break;
        case 10:break; // Tethered mice were armed at the start of the telegraph.
    }
}
void movePlayer(int i,Keys key){
    auto& f=p[i];
#ifdef EPOST_LAB
    if(f.mode==3){
        if(!f.charge&&key.heavy&&!f.cd&&!f.attack&&!f.stun)labActions[4]++;
        if(key.hit)labActions[7]++;
        if(key.special)labActions[8]++;
        if(key.guard)labActions[9]++;
    }
#endif
    if(!f.hp)return;
    if(f.wait){if(!--f.wait)spawn(i,false);return;}
    for(int* timer:{&f.inv,&f.stun,&f.attack,&f.cd,&f.roll,&f.credit,&f.combo,&f.glitch})if(*timer>0)--*timer;
    if(!f.inv)f.respawnGuard=false;
    if(f.glitch)key.special=false;
    if(f.btime && !--f.btime)f.buff=-1;
    if(!f.attack)f.move=0;
    bool free=!f.stun&&!f.roll&&!f.attack;
    if(free&&!f.cd&&key.guard&&key.hit&&f.ground>=0){
        desk::start(i,desk::Throw);f.mask=f.charge=0;f.move=15;f.attack=14;f.cd=34;free=false;
        if(key.move)f.face=key.move;
        wave(i,65,13,109,true,true);tone(175,340,.12f);
    }else if(free&&!f.cd&&(key.heavy||f.charge)){
        bool holding=key.heavy;f.charge++;
        if(key.move)f.face=key.move;
        key={};free=false;
        if(f.charge>=50||!holding){
#ifdef EPOST_LAB
            if(f.mode==3)labActions[5]++;
#endif
            desk::start(i,desk::Heavy);f.strength=f.charge;f.charge=0;f.mask=0;f.move=14;f.attack=17;f.cd=40;
            tone(120,51,.14f);
        }
    }
    if(free&&key.guard&&key.jump&&f.ground>0){
        f.ground=-1;f.y+=5;f.vy=160;key.jump=key.guard=false;
    }
    f.guarding=free&&key.guard&&f.block<90&&f.ground>=0;
    if(f.guarding){
        f.block++;
        if(key.move){f.roll=15;f.vx=key.move*540;f.block+=19;f.guarding=false;}
        if(f.block>=90){f.stun=32;f.guarding=false;burst(f.x,f.y-75,red,"PAUSE!");}
    }else if(!key.guard)f.block=max(0,f.block-2);
    if(!f.stun&&!f.roll && f.move!=2){
        float speed=roles[f.k].speed*(f.buff==0?1.5f:1.f)*(ev==3&&evTime>0&&evTime<=330?1.55f:1.f)*(f.glitch?.55f:1.f);
        float target=key.move*speed*(f.guarding?0.f:f.attack?.46f:1.f);
        f.vx+=clamp(target-f.vx,-51.f,51.f);
        if(key.move&&free)f.face=key.move;
        if(key.jump&&f.jumps&&!f.guarding){
            f.vy=-798;f.ground=-1;f.jumps--;desk::observe(desk::make(i,i,desk::Jumped));tone(330,690,.085f,.07f);
            burst(f.x,f.y,pale,"",4);
        }
        bool recover=key.special && f.ground<0 && f.rescue && (f.x<185||f.x>1095||f.y>535);
        if(free&&!f.guarding&&(!f.cd||recover)&&(key.hit||key.special)){
            desk::start(i,recover?desk::Rescue:!key.special?desk::Punch:(f.super>=100||f.buff==7)?desk::Ultimate:desk::Skill);
            f.mask=0;
            f.attack=13;f.cd=style[f.k].recovery;f.move=1;
            if(key.special){
                f.cd=52;f.attack=21;f.move=2+f.k+(f.k>=4);
                if(recover){
                    f.rescue=false;f.move=2;f.vy=-920;f.vx=sign(640-f.x)*590;
                }
                else if(f.buff==7||f.super>=100){
                    f.move=6;if(f.buff==7)f.buff=-1;else f.super=0;
                    f.attack=42;f.cd=68;f.inv=max(f.inv,18);
                    burst(f.x,f.y-75,gold,finals[f.k],34);
                    if(f.k==devId)for(int d:{-1,1})shots.push_back({f.x+d*34,f.y-45,1120.f*d,0,i,64,d<0?8:9});
                }
                else if(f.k==0){f.vx=f.face*680;f.attack=15;}
                else if(f.k==1){f.vy=-380;f.ground=-1;}
                else if(f.k==2) shots.push_back({f.x,f.y-42,pathSpec[2].speed*f.face,0,i,pathSpec[2].life,0});
                else if(f.k==4)shots.push_back({f.x,f.y-51,pathSpec[4].speed*f.face,0,i,pathSpec[4].life,3});
                else if(f.k==5){f.vy=-810;f.ground=-1;f.vx=f.face*410;}
                else if(f.k==6)shots.push_back({f.x,f.y-72,pathSpec[6].speed*f.face,-425,i,pathSpec[6].life,4});
                else if(f.k==7)for(int d:{-1,1})shots.push_back({f.x,f.y-51,pathSpec[7].speed*d,0,i,pathSpec[7].life,1});
                else if(f.k==8)for(int n=-1;n<=1;n++)shots.push_back({f.x,f.y-45,pathSpec[8].speed*f.face,n*185.f,i,pathSpec[8].life,5});
                else if(f.k==9){
                    burst(f.x,f.y-46,roles[9].color,"",12);
                    f.x=clamp(f.x+f.face*164,183.f,1097.f);f.face=-f.face;f.inv=max(20,f.inv);
                    burst(f.x,f.y-46,roles[9].color,"HOPPLA!",12);
                }
                else if(f.k==devId){
                    for(int d:{-1,1})shots.push_back({f.x+d*34,f.y-45,pathSpec[10].speed*d,0,i,pathSpec[10].life,d<0?8:9});
                }
            }
            tone(key.special?180:290,key.special?620:120,.075f,.09f);
        }
    }
    if(f.stun)f.vx*=.988f;
    if(!f.roll&&!f.stun){
        if(f.move==1&&f.attack<=10&&f.attack>=5)wave(i,style[f.k].reach,12,style[f.k].power);
        if(f.move==2)wave(i,73,16,104);
        if(f.move==3)wave(i,keySpin.radius,keySpin.damage,keySpin.power,true);
        if(f.move==5&&f.attack<15)wave(i,(15-f.attack)*13,15,99);
        if(f.move==6)finisher(i);
        if(f.move==8)wave(i,mopFlip.radius,mopFlip.damage,mopFlip.power,true);
        if(f.move==12&&f.attack<=16)wave(i,116,15,99);
        if(f.move==14&&f.attack<=13&&f.attack>=9)wave(i,98+f.strength*.64f,12+f.strength/3,95+f.strength);
    }
    float prev=f.y;
    float gravity=opt.gravity==0?1510.f:opt.gravity==1?2020.f:2440.f;
    f.vy=min(1100.f,f.vy+gravity*dt);
    // Round the displacement, not the absolute position. Both sides of x=640
    // then use identical binary spacing even across a floating-point binade.
    float travel=f.vx*dt+(f.ground==0?belt()*38*dt:0)+(f.ground<0?wind()*143*dt:0);
    f.x+=std::round(travel*4096)/4096;
    f.y+=f.vy*dt;f.ground=-1;
    for(int j=3;j>=0;j--){
        auto d=decks[j];
        if(f.x>=d.x-6 && f.x<=d.x+d.w+6 && prev<=d.y && f.y>=d.y && f.vy>=0){
            f.y=d.y;f.vy=0;f.ground=j;f.jumps=f.buff==3?3:2;f.rescue=true;break;
        }
    }
    if(f.x< -48||f.x>1328||f.y>724||f.y< -130){
        burst(clamp(f.x,100.f,1180.f),clamp(f.y,120.f,570.f),tags[i],"AUSGESTEMPELT!",46);
        fall(i);shake=16;tone(530,36,.42f,.23f);
    }
}
#ifdef EPOST_LAB
void (*recordKeys)(const Keys*)=nullptr;
#endif
void tick(Keys* input){
    if(scene==Result&&autoNext>0&&!--autoNext){
        if(run.passed)++chapter;
        begin();
        return;
    }
    if(scene==Replay){
        if(playback/3>=int(film.size()))stopFilm();
        else project(film[playback++/3]);
        return;
    }
    if(scene!=Round||course::hold())return;
    if(slow && --slow%2)return;
    frame++;
    if(frame<=0){if(frame%50==0)tone(frame?350:780,frame?350:950,.14f);return;}
    if(shake)shake--;
    for(auto& e:fx){e.x+=e.vx*dt;e.y+=e.vy*dt;if(e.msg.empty())e.vy+=530*dt;e.life--;}
    std::erase_if(fx,[](auto& e){return e.life<=0;});
    gathering=preparing=true;bossDamage=0;targetClaimed=false;zones.clear();contacts.clear();
    objectives();
    if(frame==nextEvent&&opt.chaos&&rule!=Practice&&rule!=Chief&&rule!=Targets){
        ev=ev<0?rnd(4):(ev+1+rnd(3))%4;evTime=450;nextEvent+=1500;
    }
    if(evTime){
        if(--evTime==330)eventStart();
        if(ev==0 && evTime<330 && evTime%22==0)shots.push_back({200.f+rnd(880),-20,0,387,-1,120,2});
    }
    if(drop.id>=0 && --drop.life<=0)drop.id=-1;
    if(opt.frequency>0&&rule!=Practice&&rule!=Targets&&frame%(opt.frequency==1?385:185)==142){
        auto d=decks[rnd(4)];
        drop={d.x+45+rnd(int(d.w)-90),d.y-36,rnd(10),355};
    }
    Keys decisions[4]{};
    std::array<int,4> order{0,1,2,3};
#ifdef EPOST_LAB
    if(reverseOrder)std::reverse(order.begin(),order.end());
#endif
    for(int i:order)decisions[i]=p[i].mode==3&&active(i)?bot(i):input[i];
#ifdef EPOST_LAB
    if(recordKeys)recordKeys(decisions);
#endif
    course::before(decisions);
    for(int i:order){
        size_t first=shots.size();int ground=p[i].ground;
        movePlayer(i,decisions[i]);
        if(ground<0&&p[i].ground>=0&&active(i))desk::observe(desk::make(i,i,desk::Land));
        for(;first<shots.size();first++){
            shots[first].serial=desk::sheet.line[i].serial;
            shots[first].origin=desk::sheet.line[i].move;
        }
    }
    // After a knockout, shorten idle time in four-way stock matches. Test the whole
    // post-movement roster once so two simultaneous falls cannot depend on seat order.
    if(opt.rule==Classic&&living()<4&&std::all_of(p,p+4,[](const Fighter& f){return f.mode!=0;})){
        for(auto& f:p)if(f.hp){
            f.wait=min(f.wait,30);
            if(f.respawnGuard)f.inv=min(f.inv,48);
        }
    }
    preparing=false;
    for(auto z:zones)if(active(z.id))wave(z.id,z.radius,z.damage,z.power,z.up,z.grab);
    if(drop.id>=0){
        int i=claimant(drop.x,drop.y,42,59);if(i>=0)collect(i);
    }
    for(auto& s:shots){
        s.life--;
        if(s.kind==8||s.kind==9){
            auto& owner=p[s.owner];
            if(!active(s.owner)||s.life<=0){s.life=0;continue;}
            if(s.life>46){s.x=owner.x+(s.kind==8?-34:34);s.y=owner.y-45;continue;}
            if(s.life==23)s.mask=0;
            if(s.life<=23){
                s.vx=(owner.x+(s.kind==8?-32:32)-s.x)/(s.life*dt);
                s.vy=(owner.y-44-s.y)/(s.life*dt);
            }else s.vy=-193*cos((45-s.life)*tau/44);
        }
        if(s.kind==0&&s.life==36){s.vx=-s.vx;s.mask=0;}
        if(s.kind==4)s.vy+=1040*dt;
        s.x+=s.vx*dt;s.y+=s.vy*dt;
        int damage=s.kind==2?7:s.kind==4?17:s.kind==6?16:s.kind==7?22:s.kind==5?10:11;
        objectiveHit(s.owner,s.x,s.y,27,25,damage,s.mask);
        for(int i=0;i<4;i++)if(enemy(i,s.owner)&&active(i)&&!(s.mask&(1<<i))&&abs(p[i].x-s.x)<42&&abs(p[i].y-50-s.y)<55){
            // A fan of toner is a single volley per target.
            if(s.kind==5||s.kind==7){
                bool spent=false;
                for(auto& q:shots)if(q.owner==s.owner&&q.kind==s.kind&&q.life-( &q>&s ? 1:0)==s.life){
                    spent|=(q.mask&(1<<i))!=0;q.mask|=1<<i;
                }
                if(spent)continue;
            }
            hit(i,s.kind==2?sign(p[i].x-640):s.vx==0?sign(p[i].x-p[s.owner].x):sign(s.vx),damage,damage>=16?121:s.kind==2?66:94,false,s.owner,false,s.kind==3,&s);
            s.mask|=1<<i;if(s.kind==2)s.life=0;
        }
    }
    std::erase_if(shots,[](auto& s){return s.life<=0;});
    gathering=false;resolveContacts();
    if(bossDamage)applyBossHit(bossDamage);
    if(targetClaimed)finishTarget();
    desk::sample();capture();evaluate();course::after();
}

