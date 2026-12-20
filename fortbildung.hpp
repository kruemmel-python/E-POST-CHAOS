#pragma once
namespace technique {
// Held projectiles lose their original allegiance and any ultimate modifier.
// Tethers, traps, hazards and finals cannot be picked up.
bool throwable(const Missile& s){
    return s.owner>=0&&s.life>0&&s.kind!=8&&s.kind!=9&&s.kind!=35&&s.origin!=desk::Ultimate;
}
bool intercept(int i,Missile& s){
    auto& f=p[i];
    if(!throwable(s)||f.inv||f.stun||f.roll||!f.guarding||f.fatigue)return false;
    bool caught=f.catchTime&&!f.captured;
    if(!caught&&(!f.burstCharge||f.block>3))return false;
    if(caught){
        f.captured=s.kind+1;s.life=0;f.catchTime=0;
        burst(f.x,f.y-76,gold,"GEFANGEN!",6);
    }else{
        s.owner=i;s.mask=1<<i;s.vx=s.vx?-s.vx:f.face*612.f;s.vy=-s.vy;
        s.life=std::max(28,s.life);s.serial=desk::sheet.line[i].serial;s.origin=desk::Object;
        f.parry=15;burst(f.x,f.y-72,gold,"RETOURE!",7);
    }
    return true;
}
void ballistics(int i,Keys& key){
    auto& f=p[i];
    for(int* timer:{&f.catchTime,&f.fatigue,&f.phasing,&f.flinch,&f.branchTime,&f.bluescreen,&f.rebuild})if(*timer)--*timer;
    f.burstCharge=key.guard&&key.heavy&&!key.hit&&!key.special&&!key.jump;
    if(f.fatigue)key.guard=false;
    if(f.stun&&!f.wall&&f.ground<0&&key.jump&&key.move){
        for(int j=0;j<4;j++)if(modi::floorReady(j,f.x)){
            auto d=decks[j];
            if(f.y<d.y||f.y>d.y+68)continue;
            if((key.move<0&&abs(f.x-d.x)<25)||(key.move>0&&abs(f.x-d.x-d.w)<25)){
                f.stun=0;f.inv=max(f.inv,7);f.wall=34;f.face=key.move;
                f.vx=key.move*591;f.vy=-641;key={};
                burst(f.x,f.y-11,gold,"ABGEFEDERT!",7);
                break;
            }
        }
    }
    if(f.stun||f.attack||f.held||f.charge)return;
    if(f.roll&&f.roll<=10&&key.hit&&!f.cd){
        f.mask=f.roll=f.dodge=0;f.attack=12;f.cd=32;f.move=RollCut;
        f.face=sign(f.vx);desk::start(i,desk::Punch);key={};return;
    }
    if(f.roll||f.cd||!key.hit||key.special||key.heavy||key.jump)return;
    if(f.captured){
        if(key.move)f.face=key.move;
        desk::start(i,desk::Object);f.attack=13;f.cd=29;f.mask=0;f.move=15;
        shots.push_back({f.x+f.face*31,f.y-47,f.face*755.f,-23,i,41,f.captured-1});
        f.captured=0;key={};return;
    }
    if(key.guard&&!key.move&&f.ground>=0&&!f.fatigue&&f.block<65){
        for(auto& s:shots)if(throwable(s)&&enemy(i,s.owner)&&abs(f.x-s.x)<143&&abs(f.y-49-s.y)<87){
            f.catchTime=10;key.hit=false;return;
        }
    }
}
void transfer(int i,int command){
    auto& f=p[i];float x=f.x,y=f.y-45;
    switch(command){
        case 11:
            f.move=DoubleMouse;f.attack=26;f.cd=46;
            shots.push_back({x-36,y+11,-614,82,i,45,65});
            shots.push_back({x+36,y-14,774,-62,i,38,65});
            break;
        case 12:{
            f.move=Branch;
            const int a=int(f.x),b=int(f.y);
            if(f.branchTime){
                burst(f.x,f.y-42,pale,"",15);f.x=f.branchX;f.y=f.branchY;
                f.vx=f.vy=0;f.ground=-1;f.inv=max(f.inv,9);
            }
            f.branchX=a;f.branchY=b;f.branchTime=360;
            burst(f.x,f.y-42,0x71edc6,"BRANCH",9);break;
        }
        case 13:
            f.move=Relocate;f.attack=23;f.cd=50;break;
        case 14:
            f.move=Interrupt;f.attack=24;f.cd=55;break;
        case 15:
            f.move=Rebuild;f.attack=93;f.cd=126;f.rebuild=240;
            f.inv=max(f.inv,18);tone(132,811,.42f);
            break;
    }
}
void advancedStep(int i){
    auto& f=p[i];float x=f.x,y=f.y-46;
    if(f.move==RollCut&&f.attack>=6&&f.attack<=10){
        f.vx=f.face*344;wave(i,103,10,99);
    }
    if(f.move==Relocate&&f.attack==16)wave(i,226,11,65);
    if(f.move==Interrupt&&f.attack==17)wave(i,214,11,85,true);
    if(f.move==DoubleMouse&&f.attack==10){
        for(int d:{-1,1})shots.push_back({x+193*d,y-24*d,d*-836.f,d*67.f,i,26,65});
    }
    if(f.move==Rebuild){
        if(f.attack>24){
            if(f.attack%9==0)burst(x,y,0x6ceace,"",3);
        }else if(f.attack==24){
            // A single pulse can be avoided by rolling, blocking or leaving its range.
            wave(i,372,31,161,true);
            if(f.form==8){
                run.props.fill(0);modi::repair();lastBreaker=-1;
                ev=-1;evTime=0;
            }
            burst(x,y,0x75edc1,"FEIERABEND.EXE",35);tone(191,963,.26f);
        }
    }
    if(f.k==devId&&f.copyTime&&(f.move==14||f.move==Side||f.move==Riposte)&&f.attack==10){
        for(int d:{-1,1})shots.push_back({x+d*74,y+7*d,f.face*597.f,-39,i,21,65});
    }
    // A ground slam rattles a previously broken parcel. The two fragments
    // share one contact within the attack and expire after a short flight.
    if(f.move==Ground&&f.attack==11&&shiftFX::live()&&stage>=7&&f.ground==0)
        for(int j=0;j<3;j++)if(run.props[j]>0&&abs(x-shiftFX::crateX(j))<100){
            for(int d:{-1,1})shots.push_back({shiftFX::crateX(j),501,d*525.f,-111,i,27,64});
            burst(x,489,gold,"PAKETKOMBO!",9);break;
        }
}
}
