#pragma once
#include "schichtchaos.hpp"
#include "kampftechnik.hpp"
#include "forschung.hpp"
#include "kampfkunst.hpp"
#include "kampfpuffer.hpp"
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
        case 10:
            if(!age){wave(i,152,14,97,false);burst(x,y,0x36efda,"SYSTEM ONLINE",26);tone(78,579,.47f,.23f);}
            break;
        case 11:
            if(!age)for(int d:{-1,1})fire(x,y,d*831.f,-35,42,10);
            break;
        case 12:
            if(age<13){f.vy=-315;f.ground=-1;wave(i,97+age*7,26,145,true);}
            break;
        case 13:if(age==5)wave(i,255,28,138);break;
        case 14:
            if(!age)for(int n=-2;n<=2;n++)fire(x+n*91,y-186,0,45,54,13);
            break;
        case 15:
            if(!age)for(int n=-1;n<=1;n++)fire(x,y+n*64,915.f*f.face,0,39,14);
            break;
        case 16:
            if(age<9)f.guarding=f.block<65;
            if(age<15)wave(i,165,27,142,true);
            break;
        case 17:
            if(!age)for(int d:{-1,1})for(int n:{0,1})fire(x,y-65*n,740.f*d,0,38,16);
            break;
        case 18:if(!age)for(int n=-2;n<=2;n++)fire(x,y,f.face*655.f,138.f*n,44,17);break;
        case 19:
            if(age<19){f.vx=f.face*min(860.f,abs((f.face>0?1090.f:190.f)-x)*7);wave(i,98,25,142);}
            break;
        case 20:
            if(!age)for(int d:{-1,1})fire(x,y-11,727.f*d,-88,48,19);
            break;
        case 21:
            if(!age)for(int d=-2;d<=2;d++)fire(x+d*86,y-154,0,510,42,20);
            break;
        case 22:if(age==2)wave(i,194,27,145,true);break;
        case 23:if(age<14)wave(i,65+age*12,24,139);break;
        case 24:
            if(!age)for(int d:{-1,1})fire(x,y,813.f*d,0,70,23);
            break;
        case 25:
            if(!age)for(int n=-2;n<=2;n++)fire(x,y,750.f*f.face,n*145.f,37,24);
            break;
        case 26:
            if(!age)for(int d:{-1,1})for(int j:{0,1})fire(x,y-j*89,d*825.f,j*70.f,42,25);
            break;
        case 27:
            if(!age)for(int d:{-1,1})fire(x-140*d,y,644.f*d,0,54,26);
            break;
        case 28:
            if(!age)for(int d=-2;d<=2;d++)fire(x+d*113,y-203,0,128,56,27);
            break;
        case 29:
            if(!age){f.x=clamp(x+f.face*128,180.f,1100.f);f.face=-f.face;}
            if(age<7)wave(i,186,25,132);
            break;
        case 30:if(!age)for(int d:{-1,1})for(int j=-1;j<=1;j++)fire(x,y,d*632.f,j*155.f,39,29);break;
        case 31:if(age==8)wave(i,241,28,144,true);break;
        case 33:if(age<11)wave(i,155+age*7,25,141,true);break;
        case 34:if(!age)for(int n=-2;n<=2;n++)fire(x+n*87,y-194,0,451,56,41);break;
        case 35:if(!age)for(int d:{-1,1})for(int n=0;n<3;n++)fire(x,y+21-n*48,840.f*d,0,35,42);break;
        case 36:if(age<12){f.vx=f.face*620;wave(i,142,26,142,true);}break;
        case 37:if(!age)for(int n:{-1,0,1})fire(x+81*n,y-25,f.face*655.f,80,40,44);break;
        case 38:if(!age)for(int d:{-1,1})fire(x,y,692.f*d,0,68,45);break;
        case 39:if(age<=12)wave(i,78+age*14,28,149);break;
        case 40:if(!age)for(int n=-2;n<=2;n++)fire(x,y,f.face*764.f,n*146.f,42,47);break;
        case 41:if(age==5)wave(i,223,27,146,true);break;
        case 42:if(!age)for(int n=-3;n<=3;n++)fire(x+n*52,y-183,0,493,58,49);break;
        case 43:if(!age)for(int d:{-1,1})for(int j=0;j<2;j++)fire(x,y-66*j,721.f*d,0,48,50);break;
        case 44:if(!age)for(int d:{-1,1})fire(x,y,913.f*d,-41,38,51);break;
        case 45:if(!age)for(int d:{-1,1})fire(x-130*d,y,644.f*d,0,54,52);break;
        case 46:if(age<13)wave(i,125+age*9,26,144,true);break;
        case 47:if(!age)for(int d:{-1,1})for(int n=-1;n<=1;n++)fire(x,y-n*41,741.f*d,n*95.f,51,54);break;
        case 48:if(!age)for(int d:{-1,1})for(int n=-1;n<=1;n++)fire(x,y,762*d,n*169,44,66);break;
        case 49:if(age<13){f.guarding=f.block<64;wave(i,143+age*6,24,139,true);}break;
        case 50:if(age<15){f.vx=f.face*739;wave(i,119,27,141);}break;
        case 51:if(!age)for(int n=-3;n<=3;n++)fire(x+n*79,y-186,0,517+n*23,47,69);break;
        case 52:if(!age)for(int d:{-1,1})fire(x+d*172,y,-d*758,-56,57,70);break;
        case 53:if(age==6)wave(i,258,25,148);break;
        case 54:if(!age)for(int n=-2;n<=2;n++)fire(x,y-14*n,772*f.face,n*91,50,72);break;
        case 55:if(age<13)wave(i,86+age*13,25,141,true);break;
        case 56:if(!age)for(int d:{-1,1})for(int n:{0,1})fire(x+d*193,y-75*n,-d*779,92*n,49,74);break;
        case 57:if(!age)for(int d:{-1,1})for(int j=-1;j<3;j++)fire(x,y-37*j,959*d,0,34,75);break;
        case 58:if(!age)for(int d:{-1,1})fire(x,y-6,742*d,0,45,76);break;
        case 59:if(age==8)wave(i,274,28,149,true);break;
        case 60:if(age<14){f.vy=-280;f.ground=-1;wave(i,121+age*5,26,143,true);}break;
        case 61:if(!age)for(int d:{-1,1})for(int n:{-1,0,1})fire(x,y-57*n,787*d,96*n,45,79);break;
        case 62:if(!age)for(int d:{-1,1})for(int n:{0,1})fire(x,y-69*n,817*d,92*n,42,80);break;
        case 63:if(age<14)wave(i,118+age*11,26,145,true);break;
        case 64:
            if(age<13){f.vx=f.face*min(720.f,abs((f.face>0?1090.f:190.f)-x)*7);wave(i,125,27,147,true);}
            break;
        case 65:if(!age)for(int n=-2;n<=2;n++)fire(x,y-38*n,757*f.face,n*97-61,39,83);break;
        case 66:if(age<19)wave(i,83+age*12,24,142);break;
        case 67:if(!age)for(int d:{-1,1})for(int n:{-1,0,1})fire(x,y,d*739,n*192,41,85);break;
        case 68:if(!age)for(int d:{-1,1})fire(x+154*d,y,-d*703,0,51,86);break;
        case 69:if(!age)for(int d:{-1,1})for(int n=-1;n<=1;n++)fire(x,y+47*n,d*860,0,32,87);break;
        case 70:if(age==6)wave(i,244,27,141);break;
        case 71:if(!age)for(int n=-2;n<=2;n++)fire(x+78*n,y-149,0,532,47,89);break;
        case 72:if(age==3||age==11)wave(i,age==3?151:244,26,147,true);break;
        case 73:if(!age)for(int n=-3;n<=3;n++)fire(x+66*n,y-169,0,452+24*abs(n),48,91);break;
        case 74:if(!age)for(int d:{-1,1})for(int n:{-1,1})fire(x,y-23,d*826,-84+n*112,44,92);break;
        case 75:if(age<14)wave(i,98+13*age,25,142);break;
        case 76:if(!age)for(int n=-3;n<=3;n++)fire(x+n*79,y-162,-n*22,495,44,94);break;
        case 77:if(!age)for(int d:{-1,1})for(int n:{0,1})fire(x+201*d,y-48*n,-d*733,n*68,52,95);break;
        case 78:if(age>=4&&age<15)wave(i,80+age*16,24,141,true);break;
        case 79:if(!age)for(int d:{-1,1})for(int n:{-1,0,1})fire(x,y+36*n,d*761,93*n,50,97);break;
        case 80:if(!age)for(int d:{-1,1})fire(x+d*21,y,d*840,0,38,98);break;
        case 81:if(age==5||age==12)wave(i,age==5?169:257,26,145,true);break;
        case 82:if(!age)for(int d:{-1,1})for(int n:{0,1})fire(x+d*n*207,y+n*22,d*(n?-713:715),-48*n,44,100);break;
        case 83:if(age<16)wave(i,87+age*14,25,141,true);break;
        case 84:if(!age)for(int n=-2;n<=2;n++)fire(x+n*91,y-132,0,661,45,102);break;
        case 85:if(!age)for(int n=-3;n<=3;n++)fire(x,y+n*22,821*f.face,n*57,40,103);break;
        case 86:if(age==3||age==9||age==15)wave(i,115+age*12,27,145,true);break;
        case 87:if(age==6){burst(x,y,pale);wave(i,262,27,142);}break;
        case 88:if(!age)for(int d:{-1,1})for(int n:{0,1,2})fire(x,y+20-37*n,d*791,-102*n,41,106);break;
        case 89:if(!age)for(int n=-2;n<=2;n++)fire(x+84*n,y-161-abs(n)*29,0,720,43,107);break;
        case 90:if(!age)for(int d:{-1,1})for(int n:{-1,0,1})fire(x+d*231,y+n*37,-d*778,0,39,108);break;
        case 91:if(age<13)wave(i,189+4*age,26,141);break;
        case 92:if(!age)for(int d:{-1,1})for(int n:{-1,1})fire(x,y+19*n,d*738,0,54,110);break;
        case 93:if(age==4)wave(i,252,28,149);break;
        case 94:if(age<10){f.vx=f.face*573;wave(i,119,24,142,true);}break;
        case 95:if(!age)for(int n=-2;n<=2;n++)fire(x,y,765*f.face,129*n,44,113);break;
        case 96:if(!age)for(int n=-2;n<=2;n++)fire(x,y+n*47,f.face*880,0,38,114);break;
        case 97:if(age==2||age==13)wave(i,age==2?159:282,26,144,true);break;
        case 98:if(!age)for(int n=-3;n<=3;n++)fire(x+72*n,y-131,29*n,640,42,116);break;
        case 99:if(age==1||age==11)wave(i,age==1?112:261,28,146);break;
        case 32:
            if(!age)for(int d:{-1,1})for(int j=-1;j<=1;j++)fire(x,y+j*64,d*705.f,-j*70.f,44,31);
            break;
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
    if(rule==Ghosts&&!f.hp&&f.mode){modi::guideGhost(i,key);return;}
    if(!f.hp)return;
    if(modi::drive(i,key))return;
    if(f.wait){if(!--f.wait)spawn(i,false);return;}
    for(int* timer:{&f.inv,&f.stun,&f.attack,&f.cd,&f.roll,&f.credit,&f.combo,&f.glitch})if(*timer>0)--*timer;
    if(!f.inv)f.respawnGuard=false;
    if(opt.modern&&technique::controls(i,key))return;
    if(f.glitch)key.special=false;
    if(chaosActive(4)&&evTime>258){key.hit=key.heavy=false;if(f.ground>=0)key.special=false;}
    if(f.btime && !--f.btime)f.buff=-1;
    if(!f.attack)f.move=0;
    bool free=!f.stun&&!f.roll&&!f.attack;
    technique::refresh(i);
    if(free&&key.special&&(technique::outside(f)||(!f.cd&&(f.buff==7||f.super>=100)))){
        key.guard=key.jump=key.hit=key.heavy=false;
        f.charge=f.held=0;
    }else if(free&&technique::start(i,key))free=false;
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
        if(opt.modern)f.phasing=8;
        f.ground=-1;f.y+=5;f.vy=160;key.jump=key.guard=false;
    }
    f.guarding=free&&key.guard&&f.block<90&&f.ground>=0;
    if(f.guarding){
        f.block++;
        if(key.move){f.roll=15;f.dodge=f.combatStyle==2?4:3;f.vx=key.move*(f.combatStyle==2?576:540);f.block+=f.combatStyle==1?23:19;f.guarding=false;}
        if(f.block>=90){if(opt.modern){f.fatigue=47;desk::contact(desk::make(-1,i,desk::Broken));}f.stun=32;f.guarding=false;burst(f.x,f.y-75,red,"PAUSE!");}
    }else if(!key.guard)f.block=max(0,f.block-2);
    if(!f.stun&&!f.roll && f.move!=2){
        float speed=roles[f.k].speed*(f.buff==0?1.5f:1.f)*(ev==3&&evTime>0&&evTime<=330?1.55f:1.f)*(f.glitch?.55f:1.f);
        if(int r=gift(f,2);r&&f.stress<60)speed*=1+.01f*(r+2);
        speed*=modi::speed(i);
        if(f.combatStyle==2&&f.ground<0)speed*=1.08f;
        if(chaosActive(5))speed*=.63f;
        if(chaosActive(6))speed*=1.62f;
        float target=key.move*speed*(f.guarding?0.f:f.attack?.46f:1.f);
        float traction=f.ground==0&&(chaosActive(18)||(shiftFX::live()&&(stage==23||(stage==8&&abs(f.x-470)<140))))?9.f:51.f;
        f.vx+=clamp(target-f.vx,-traction,traction);
        if(key.move&&free)f.face=key.move;
        if(technique::wallJump(f,key))desk::observe(desk::make(i,i,desk::Jumped));
        else if(key.jump&&f.jumps&&!f.guarding){
            f.vy=-798;f.ground=-1;f.jumps--;desk::observe(desk::make(i,i,desk::Jumped));tone(330,690,.085f,.07f);
            burst(f.x,f.y,pale,"",4);
        }
        bool recover=key.special && f.ground<0 && f.rescue && (f.x<185||f.x>1095||f.y>535);
        if(free&&!f.guarding&&(!f.cd||recover)&&(key.hit||key.special)){
            if(key.special)++skillsUsed[i];
            desk::start(i,recover?desk::Rescue:!key.special?desk::Punch:(f.super>=100||f.buff==7)?desk::Ultimate:desk::Skill);
            f.mask=0;
            f.attack=13;f.cd=style[f.k].recovery;f.move=1;
            if(!key.special&&f.combatStyle==1){f.attack=11;f.cd=max(12,f.cd-3);}
            if(!key.special&&f.combatStyle==2)f.cd+=2;
            if(key.special){
                f.cd=52;f.attack=21;f.move=0;
                if(recover){
                    f.rescue=false;f.move=2;f.vy=-920;f.vx=sign(640-f.x)*590;
                }
                else if(f.buff==7||f.super>=100){
                    f.move=f.joined?technique::Pair:f.k==devId&&f.form==5?technique::IDE:6;if(f.buff==7)f.buff=-1;else f.super=0;
                    if(opt.modern&&!f.joined&&f.finishMode)technique::alternate(i,true);
                    if(f.move==technique::IDE)f.ideTime=240;
                    f.attack=42;f.cd=68;f.inv=max(f.inv,18);
                    if(opt.modern&&f.k==devId&&f.form==8&&f.move==6){
                        f.move=technique::Rebuild;f.attack=93;f.cd=126;f.rebuild=240;
                    }
                    if(f.move!=technique::Encore)burst(f.x,f.y-75,gold,f.joined>=3?(f.joined==4?"VIER GEWINNT!":"DREIFACHSCHICHT!"):f.joined?duo::name(f.tandem):f.move==technique::IDE?"KR-IDE":f.move==technique::Rebuild?"REALITY REBUILD":finals[f.k],34);
                    if(f.k==devId&&f.move==6)for(int d:{-1,1})shots.push_back({f.x+d*34,f.y-45,1120.f*d,0,i,65,d<0?8:9});
                }
                else if(opt.modern&&f.skillMode)technique::alternate(i,false);
                else technique::launch(i,f.k);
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
        technique::step(i);
        if(opt.modern)technique::modernStep(i);
        if(f.move>=16)technique::animate(i);
        if(f.move==8)wave(i,mopFlip.radius,mopFlip.damage,mopFlip.power,true);
        if(f.move==12&&f.attack<=16)wave(i,116,15,99);
        if(f.move==14&&f.attack<=13&&f.attack>=9)wave(i,98+f.strength*.64f,12+f.strength/3,95+f.strength);
    }
    if(f.k==devId)locations[i].sample(f);else locations[i].count=0;
    float prev=f.y;
    float gravity=opt.gravity==0?1510.f:opt.gravity==1?2020.f:2440.f;
    if(chaosActive(21))gravity=1120;
    if(shiftFX::live()&&stage==16)gravity+=600*sin(frame*.022f);
    if(rule==SpaceShift)gravity=0;
    f.vy=min(1100.f,f.vy+gravity*dt*technique::weight[i]);
    // Round the displacement, not the absolute position. Both sides of x=640
    // then use identical binary spacing even across a floating-point binade.
    float travel=f.vx*dt+(f.ground==0?belt()*38*dt:0)+(f.ground<0?wind()*143*dt:0);
    if(shiftFX::live()&&stage==13&&f.ground>=0)travel+=(f.ground%2?-1:1)*118*dt;
    if(shiftFX::live()&&stage==10&&f.ground<0)travel+=sin(frame*.013f)*137*dt;
    if(chaosActive(27))travel-=97*dt;
    f.x+=std::round(travel*4096)/4096;
    f.y+=f.vy*dt;f.ground=-1;
    for(int j=3;j>=0;j--){
        if((f.phasing&&j>0)||!modi::floorReady(j,f.x))continue;
        auto d=decks[j];
        if(f.x>=d.x-6 && f.x<=d.x+d.w+6 && prev<=d.y && f.y>=d.y && f.vy>=0){
            f.y=d.y;f.vy=0;f.ground=j;f.jumps=f.buff==3?3:2;f.rescue=true;break;
        }
    }
    if(customSession&&studioFloor)studioFloor(i,prev);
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
    if(slow && --slow%2){
        for(int i=0;i<4;i++)edge::skip(i,input[i]);
        return;
    }
    frame++;
    if(frame<=0){if(frame%50==0)tone(frame?350:780,frame?350:950,.14f);return;}
    if(shake)shake--;
    for(auto& e:fx){e.x+=e.vx*dt;e.y+=e.vy*dt;if(e.msg.empty())e.vy+=530*dt;e.life--;}
    std::erase_if(fx,[](auto& e){return e.life<=0;});
    gathering=preparing=true;bossDamage=0;targetClaimed=false;zones.clear();contacts.clear();
    objectives();
    if(rule!=DeskGames&&frame==nextEvent&&opt.chaos&&!modi::onWheels()&&rule!=Practice&&rule!=Chief&&rule!=Targets){
        const int count=opt.expanded?int(std::size(events)):4;
        ev=opt.eventPick>=0?min(int(std::size(events))-1,opt.eventPick):ev<0?rnd(count):(ev+1+rnd(count-1))%count;
        evTime=450;nextEvent+=opt.expanded?840:1500;
    }
    if(evTime){
        if(--evTime==330)eventStart();
        if(ev==0 && evTime<330 && evTime%22==0)shots.push_back({200.f+rnd(880),-20,0,387,-1,120,2});
    }
    for(int i=0;i<4;i++){
        maximumStress[i]=max(maximumStress[i],p[i].stress);
        if(!firstOut[i]&&run.stats[i].falls)firstOut[i]=frame;
    }
    if(!modi::onWheels())shiftFX::world();
    if(drop.id>=0 && --drop.life<=0)drop.id=-1;
    if(rule!=DeskGames&&opt.frequency>0&&!modi::onWheels()&&rule!=Practice&&rule!=Targets&&frame%(opt.frequency==1?385:185)==142){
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
    modi::inputs(decisions);
    for(int i=0;i<4;i++)edge::prepare(i,decisions[i]);
    if(!modi::onWheels())technique::prepare(decisions);
    for(int i:order){
        size_t first=shots.size();int ground=p[i].ground;
        unsigned serial=desk::sheet.line[i].serial;int jumps=p[i].jumps;
        bool charged=p[i].charge||p[i].held;
        movePlayer(i,decisions[i]);
        edge::finish(i,serial,jumps,charged);
        if(ground<0&&p[i].ground>=0&&active(i))desk::observe(desk::make(i,i,desk::Land));
        for(;first<shots.size();first++){
            // Automatic nodes are independent of the last manual action.
            bool node=shots[first].kind==35;
            shots[first].serial=node?0:desk::sheet.line[i].serial;
            shots[first].origin=node?desk::Skill:desk::sheet.line[i].move;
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
    if(!modi::onWheels())technique::grabs(decisions);
    for(auto z:zones)if(active(z.id))wave(z.id,z.radius,z.damage,z.power,z.up,z.grab);
    if(drop.id>=0){
        int i=claimant(drop.x,drop.y,42,59);if(i>=0){if(drop.id==0)++shiftFX::coffee;collect(i);}
    }
    if(opt.modern&&!modi::onWheels())technique::projectileClash();
    for(auto& s:shots){
        float tempo=technique::timeScale(s);
        if(!tempo){s.life=0;continue;}
        s.life--;
        if(s.kind==8||s.kind==9){
            auto& owner=p[s.owner];
            if(!active(s.owner)||s.life<=0){s.life=0;continue;}
            if(s.life>46){s.x=owner.x+(s.kind==8?-34:34);s.y=owner.y-45;continue;}
            // The outgoing mouse and TATARUS shockwave share one contact.
            if(s.life==46&&s.origin==desk::Ultimate&&owner.move==6)s.mask|=owner.mask;
            if(s.life==23)s.mask=0;
            if(s.life<=23){
                s.vx=(owner.x+(s.kind==8?-32:32)-s.x)/(s.life*dt);
                s.vy=(owner.y-44-s.y)/(s.life*dt);
            }else s.vy=-193*cos((45-s.life)*tau/44);
        }
        if(s.kind==0&&s.life==36){s.vx=-s.vx;s.mask=0;}
        if(s.kind==4)s.vy+=1040*dt;
        if(s.kind>=10)technique::advance(s);
        s.x+=s.vx*dt*tempo;s.y+=s.vy*dt*tempo;
        int grow=s.kind==33?(68-s.life)/2:(s.kind==8||s.kind==9)&&s.owner>=0&&p[s.owner].form==1?11:0;
        if(s.kind==37&&s.owner>=0)s.mask|=p[s.owner].mask;
        int damage=s.kind>=10?technique::damage(s):s.kind==2?7:s.kind==4?17:s.kind==6?16:s.kind==7?22:(s.kind==1||s.kind==3)&&s.origin==desk::Skill?(opt.modern?14:13):11;
        objectiveHit(s.owner,s.x,s.y,27,25,damage,s.mask);
        for(int i=0;i<4;i++)if(enemy(i,s.owner)&&active(i)&&!(s.mask&(1<<i))&&abs(p[i].x-s.x)<42+grow&&abs(p[i].y-50-s.y)<55+grow){
            if(opt.modern&&!modi::onWheels()&&technique::intercept(i,s))break;
            // A fan of toner is a single volley per target.
            if(s.kind==5||s.kind==7||s.kind>=10){
                bool spent=false;
                for(auto& q:shots)if(q.owner==s.owner&&q.kind==s.kind&&q.serial==s.serial&&q.life-( &q>&s ? 1:0)==s.life){
                    spent|=(q.mask&(1<<i))!=0;q.mask|=1<<i;
                }
                if(spent)continue;
            }
            hit(i,s.kind==2?sign(p[i].x-640):s.vx==0?sign(p[i].x-(s.owner<0?640.f:p[s.owner].x)):sign(s.vx),damage,s.kind>=10?technique::force(s):damage>=16?121:s.kind==2?66:94,false,s.owner,false,s.kind==3||s.kind==29||s.kind==54||s.kind==76,&s);
            s.mask|=1<<i;if(s.kind==2)s.life=0;
        }
    }
    std::erase_if(shots,[](auto& s){return s.life<=0;});
    gathering=false;modi::modifyContacts();shiftFX::contactsTick();
    if(opt.modern&&!modi::onWheels())technique::clashes();
    resolveContacts();
    if(rule==DeskGames)modi::sportsCommit();
    if(bossDamage)applyBossHit(bossDamage);
    if(targetClaimed)finishTarget();
    desk::sample();academy::sample();capture();evaluate();course::after();
    if(scene==Result){edge::reset();academy::finish();}
}

