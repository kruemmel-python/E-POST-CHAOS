#pragma once
#include "fortbildung.hpp"
namespace technique {
// The selection indexes a role's own three named techniques. A profile
// describes the path, reach, height and impulse for the chosen attack.
struct Attack {int kind,reach,damage,power,angle;};
Attack variation(int role,int mode){
    auto kit=talent::kits[role];
    int kind=(kit.trait+4*(mode-1)+kit.rank-1)%12;
    return {kind,style[role].reach+19+mode*8,12+(kit.rank+mode)%4,
            98+(style[role].power+2*kit.rank+mode)%10,(role%7-3)*13};
}
void alternate(int i,bool ultimate){
    auto& f=p[i];f.attack=ultimate?42:21;f.cd=ultimate?68:52;
    f.move=ultimate?int(Encore):int(ArtA)+f.skillMode-1;
    f.mask=f.charge=f.strength=0;
    burst(f.x,f.y-76,roles[f.k].color,ultimate?talent::ultimate(f.k,1):talent::skill(f.k,f.skillMode),12);
}
void variantStep(int i){
    auto& f=p[i];
    if(f.move==Encore){
        int age=24-f.attack;
        if(age<0)return;
        auto& kit=talent::kits[f.k];
        int type=kit.trait;
        if(!age){
            float speed=roles[f.k].speed*1.95f;
            float x=f.x,y=f.y-45;
            auto emit=[&](float a,float b,float vx,float vy,int id){
                shots.push_back({x+a,y+b,vx,vy,i,44,id});
            };
            for(int d:{-1,1}){
                if(type==0)emit(0,0,d*speed,-131,55);
                if(type==1)emit(0,0,d*speed,0,56);
                if(type==2)emit(0,0,d*speed,0,57);
                if(type==3)for(int j:{-1,0,1})emit(0,0,d*speed,j*172,58);
                if(type==4)for(int j:{0,1})emit(d*j*84,-133,0,660,59);
                if(type==5)emit(-d*156,0,d*speed,0,60);
            }
            burst(x,y,roles[f.k].color,"",17);
        }
        if(type>=6&&age<14){
            float r=109+kit.rank*9+age*(7+type-6);
            wave(i,r,22+kit.rank,129+type,type%2);
            if(type==8||type==11)f.vx=f.face*(190+kit.rank*70);
        }
        return;
    }
    if(f.move<ArtA||f.move>ArtC)return;
    auto a=variation(f.k,f.move-ArtA+1);
    int age=21-f.attack;
    float speed=roles[f.k].speed*1.87f;
    if(a.kind<6){
        if(age)return;
        auto emit=[&](float dx,float dy,float vx,float vy){
            shots.push_back({f.x+dx,f.y-48+dy,vx,vy,i,44,55+a.kind});
        };
        switch(a.kind){
            case 0:emit(0,0,f.face*speed,-145+a.angle);break;
            case 1:emit(0,0,f.face*speed,0);break;
            case 2:emit(0,0,f.face*speed,a.angle);break;
            case 3:for(int d:{-1,1})emit(0,0,f.face*speed,d*109+a.angle);break;
            case 4:for(int d:{0,1})emit(f.face*(51+d*77),-142,0,speed);break;
            case 5:for(int d:{-1,1})emit(0,0,d*speed,a.angle);break;
        }
    }else if(age>=2&&age<12){
        if(a.kind==6)f.vx=f.face*402;
        if(a.kind==7&&age==2){f.vy=-504;f.ground=-1;}
        if(a.kind==8&&age<6){f.guarding=f.block<64;return;}
        if(a.kind==9&&age<6)return;
        if(a.kind==10)f.vx=-183*f.face;
        wave(i,a.kind==11?70+age*7:a.reach,a.damage,a.power,a.kind==7||a.kind==9);
    }
}
const string tasks[]={"DEBUG","REBOOT","CTRL + Z","COPY & PASTE","GARBAGE COLLECTOR","MULTITHREADING",
    "HOTFIX","MEMORY LEAK","SEGMENTATION FAULT","GIT REVERT","KR COMPILER GODMODE",
    "DOPPELKLICK DELUXE","GIT BRANCH","DRAG & DROP","TASKMANAGER","REALITY REBUILD"};
constexpr int cost[]={12,18,25,20,20,35,18,30,30,45,100,24,12,25,30,100};
static_assert(std::size(tasks)==std::size(cost));
void compiler(int i){
    auto& f=p[i];int n=f.cmd;
    auto note=[&](string text){burst(f.x,f.y-84,gold,text,5);};
    if(f.compiler<cost[n]){note("BENÖTIGT "+to_string(cost[n])+" %");return;}
    if(n==2&&(!f.lastLoss||frame-f.lastLossTick>210)){note("KEIN TREFFER IM SPEICHER");return;}
    if(n==3&&f.copy<0&&f.borrowed<0){note("KEIN ORIGINAL");return;}
    if(n==6&&!modi::needsRepair()&&std::none_of(run.props.begin(),run.props.end(),[](int j){return j>0;})){note("ALLES INTAKT");return;}
    f.compiler-=cost[n];
    f.cd=32;f.attack=13;f.move=Tool+n;f.mask=f.strength=f.charge=f.held=0;
    note(tasks[n]);
    desk::start(i,(n==10||n==15)?desk::Ultimate:desk::Skill);++skillsUsed[i];
    switch(n){
        case 0:f.debugBoxes=180;break;
        case 1:f.glitch=f.stun=f.drain=f.pixelTime=f.block=0;f.inv=max(f.inv,10);break;
        case 2:f.stress=max(0,f.stress-(f.lastLoss+1)/2);f.lastLoss=0;break;
        case 3:launch(i,f.copy>=0?f.copy:f.borrowed);break;
        case 4:
            std::erase_if(shots,[&](auto& shot){
                if(!enemy(i,shot.owner)||abs(shot.x-f.x)>430)return false;
                burst(shot.x,shot.y,0x71ffc5,"",4);return true;
            });break;
        case 5:f.copyTime=180;break;
        case 6:run.props.fill(0);modi::repair();lastBreaker=-1;break;
        case 7:case 8:
            for(int j=0;j<4;j++)if(active(j)&&enemy(i,j)&&abs(p[j].x-f.x)<360&&abs(p[j].y-f.y)<220){
                auto& v=p[j];
                if(n==7){v.drain=150;v.drainedBy=i;}
                else{v.pixelTime=129;v.glitch=std::max(v.glitch,79);}
            }
            if(n==8)f.pixelTime=129;
            break;
        case 9:{
            auto saved=layout(stage);
            for(auto& q:p)if(q.ground>=0&&q.ground<4){
                q.x+=saved[q.ground].x-decks[q.ground].x;
                q.y+=saved[q.ground].y-decks[q.ground].y;
            }
            std::copy_n(saved.begin(),4,decks);
            run.props.fill(0);ev=-1;evTime=0;lastBreaker=-1;
            break;
        }
        case 11:case 12:case 13:case 14:case 15:transfer(i,n);break;
        case 10:
            f.move=God;f.godTime=240;f.cd=82;f.attack=42;f.inv=max(f.inv,18);
            tone(120,965,.4f);break;
    }
}
void maintenance(int i){
    auto& f=p[i];
    for(int* timer:{&f.godTime,&f.copyTime,&f.debugBoxes,&f.pixelTime,&f.breakTime,&f.assistTime,&f.revengeTime,
                    &f.climb,&f.airClock})if(*timer)--*timer;
    if(f.drain&&--f.drain%6==0&&f.super){
        --f.super;int owner=f.drainedBy;
        if(owner>=0&&active(owner)&&p[owner].k==devId)p[owner].super=min(100,p[owner].super+1);
    }
    if(!f.airClock||f.ground>=0)f.airChain=0;
    if(int r=gift(f,1);r&&f.block&&!f.guarding&&frame%(8-r)==0)--f.block;
    if(int r=gift(f,11);r&&f.stress>=110-r*5&&f.cd>1&&!f.attack&&frame%5==0)--f.cd;
}
}
namespace technique {
bool inReach(int i,int j,float gap){
    auto& a=p[i];auto& b=p[j];return active(j)&&abs(a.x-b.x)<=gap&&abs(a.y-b.y)<210;
}
bool ally(int i,int j){
    return i!=j&&active(j)&&!enemy(i,j)&&p[j].ground<0&&
        (p[j].x<decks[0].x||p[j].x>decks[0].x+decks[0].w||p[j].y>decks[0].y+30);
}
void aid(int i){
    auto& a=p[i];int target=-1;float best=1e6f;
    if(a.assistTime)return;
    for(int j=0;j<4;j++)if(ally(i,j)&&inReach(i,j,315)){
        float d=abs(p[j].x-a.x)+abs(p[j].y-a.y);
        if(d<best){best=d;target=j;}
        else if(d==best)target=-1;
    }
    if(target<0)return;
    auto& b=p[target];
    b.vx=sign(640-b.x)*478;b.vy=-902;b.stun=b.ledge=b.wallRun=0;b.inv=max(14,b.inv);b.jumps=max(1,b.jumps);
    b.rescue=true;a.assistTime=210;a.attack=12;a.cd=41;a.move=Save;
    academy::helped(i,target);
    burst(b.x,b.y-80,0x63efd2,"TEAMRETTUNG!",10);
}
bool rim(int i,Keys& key){
    auto& f=p[i];
    if(f.ground>=0||f.stun||f.attack||f.roll||rule==SpaceShift){f.wallRun=f.ledge=0;return false;}
    if(f.ledge){
        if(f.latch<0||!modi::floorReady(f.latch,f.x)){f.ledge=0;return false;}
        auto& deck=decks[f.latch];
        if(key.jump||key.hit||key.special||!key.guard||!--f.ledge){
            f.ledge=0;f.climb=33;f.jumps=max(f.jumps,1);
            if(key.hit){
                f.move=Free;f.attack=14;f.cd=27;f.vy=-557;f.vx=f.face*344;f.inv=max(f.inv,9);
                desk::start(i,desk::Punch);f.mask=0;key={};
            }
            return false;
        }
        f.x=deck.x+(f.face<0?deck.w+8:-8);f.y=deck.y+42;f.vx=f.vy=0;
        return true;
    }
    if(f.wallRun){
        if(!key.guard||key.jump||!--f.wallRun){
            f.climb=29;f.wallRun=0;return false;
        }
        f.vy=-369;f.vx=0;key={};return false;
    }
    if(f.climb||!key.guard||key.jump||key.special||key.hit||key.heavy)return false;
    for(int j=0;j<4;j++){
        if(!modi::floorReady(j,f.x))continue;
        const auto& d=decks[j];
        int reach=f.combatStyle==2?30:23;
        int dir=abs(f.x-d.x)<reach?1:abs(f.x-d.x-d.w)<reach?-1:0;
        if(!dir||f.y<d.y+2||f.y>d.y+73)continue;
        f.face=dir;f.latch=j;
        if(key.move==dir){
            f.wallRun=12+(gift(f,5)?gift(f,5)+2:0);f.vy=-389;f.vx=0;
            key={};return false;
        }
        if(!key.move&&f.vy>0){
            f.ledge=48;f.x=d.x+(dir<0?d.w+8:-8);f.y=d.y+42;f.vx=f.vy=0;
            f.rescue=true;f.jumps=max(f.jumps,1);burst(f.x,f.y-15,pale,"",4);return true;
        }
    }
    return false;
}
bool controls(int i,Keys& key){
    auto& f=p[i];
    maintenance(i);ballistics(i,key);
    if(rim(i,key))return true;
    bool chord=key.heavy&&key.guard;
    // Allow holding the two modifiers before pressing the third button.
    // After a held special, release either key normally instead of cancelling.
    if(chord&&!f.held){
        f.charge=0;
        if(!key.hit&&!key.jump&&!key.special)key.heavy=false;
    }
    if(f.stun&&chord&&key.hit&&!f.breakTime&&f.super>=30){
        f.breakTime=300;f.super-=30;f.stun=0;f.attack=14;f.cd=32;f.inv=max(f.inv,12);
        f.vy=-377;f.move=Free;f.mask=0;key={};desk::start(i,desk::Punch);
        burst(f.x,f.y-70,gold,"KOMBOBRECHER!",9);
    }
    if(f.attack||f.roll||f.charge||f.held)return false;
    if(chord&&key.special&&f.k==devId&&f.cmd==1&&!f.cd){
        compiler(i);key={};return false;
    }
    if(f.stun)return false;
    if(chord){
        if(key.jump&&!key.special){
            if(key.move){f.finishMode^=1;burst(f.x,f.y-84,gold,talent::ultimate(f.k,f.finishMode),5);}
            else{f.skillMode=(f.skillMode+1)%4;burst(f.x,f.y-84,gold,talent::skill(f.k,f.skillMode),5);}
            key={};return false;
        }
        if(key.hit&&!key.special&&f.k==devId){
            f.cmd=(f.cmd+(key.move<0?15:1))%16;
            burst(f.x,f.y-78,gold,tasks[f.cmd]+"   "+to_string(cost[f.cmd])+" %",3);key={};return false;
        }
        if(key.special){
            if(!f.cd){
                if(f.k==devId&&!key.hit)compiler(i);
                else if(f.k==1&&!key.hit&&std::any_of(run.props.begin(),run.props.end(),[](int j){return j>0;})){
                    run.props.fill(0);lastBreaker=-1;f.cd=71;f.move=Save;f.attack=18;
                    burst(f.x,f.y-76,gold,"REPARIERT!",10);
                }else aid(i);
            }
            key={};return false;
        }
    }
    if(key.hit&&!key.guard&&!key.special&&f.ground<0&&f.airChain&&f.airChain<4&&f.airClock&&f.cd<=(f.combatStyle==1?14:12)){
        f.move=AirCombo;f.attack=12;f.cd=21;f.mask=0;f.vy=-269;
        if(key.move)f.face=key.move;
        desk::start(i,desk::Punch);key={};return false;
    }
    if(key.hit&&key.heavy&&!key.special&&!key.guard&&!f.cd&&f.ground>=0){
        bool finish=false;
        for(int j=0;j<4;j++)if(enemy(i,j)&&inReach(i,j,142)&&p[j].stress>=140&&f.super>=50)finish=true;
        f.mask=0;f.cd=finish?56:33;f.attack=finish?27:16;f.move=finish?Smash:Ground;
        if(finish){f.super-=50;burst(f.x,f.y-80,red,"ABMAHNUNG!",10);}
        desk::start(i,desk::Heavy);key={};
    }
    return false;
}
void modernStep(int i){
    auto& f=p[i];
    advancedStep(i);variantStep(i);
    if(f.move==Free&&f.attack==12)wave(i,104,9,83,true);
    if(f.move==AirCombo&&f.attack==10)wave(i,124,9+f.airChain,91+f.airChain*4,true);
    if(f.move==Ground&&f.attack==11)wave(i,119,13,103);
    if(f.move==Smash&&f.attack==14)wave(i,146,21,142,true);
    if(f.move==God&&f.attack==24){
        wave(i,394,32,158,true);
        burst(f.x,f.y-84,0x8bfaf3,"BUILD SUCCESSFUL!",22);
        for(int d:{-1,1})shots.push_back({f.x,f.y-44,d*823.f,0,i,55,62});
    }
    if(f.copyTime&&f.move==1&&f.attack==9)
        for(int d:{-1,1})shots.push_back({f.x+d*81,f.y-48,f.face*603.f,0,i,21,65});
}
void projectileClash(){
    if(shots.size()<2)return;
    for(size_t i=0;i<shots.size();i++){
        auto& a=shots[i];
        if(a.owner<0||!a.life||a.kind==8||a.kind==9||a.kind==35)continue;
        for(size_t j=i+1;j<shots.size();j++){
            auto& b=shots[j];
            if(b.owner<0||!b.life||!enemy(a.owner,b.owner)||b.kind==8||b.kind==9||b.kind==35)continue;
            if(abs(a.x-b.x)>26||abs(a.y-b.y)>22||(a.x-b.x)*(a.vx-b.vx)+(a.y-b.y)*(a.vy-b.vy)>0)continue;
            bool pa=a.origin==desk::Ultimate,pb=b.origin==desk::Ultimate;
            burst((a.x+b.x)*.5f,(a.y+b.y)*.5f,pale,"",7);
            if(pb||!pa)a.life=0;
            if(pa||!pb)b.life=0;
            if(!a.life)break;
        }
    }
    std::erase_if(shots,[](auto& s){return s.life<=0;});
}
void clashes(){
    for(int i=0;i<4;i++)if(active(i)&&p[i].move==Held)for(int j=i+1;j<4;j++)
        if(enemy(i,j)&&active(j)&&p[j].move==Held&&abs(p[i].strength-p[j].strength)<6){
            auto connected=[](int a,int b){return std::any_of(contacts.begin(),contacts.end(),
                [&](const Contact& c){return c.owner==a&&c.victim==b&&c.event.projectile<0;});};
            if(!connected(i,j)||!connected(j,i))continue;
            std::erase_if(contacts,[&](const Contact& c){return c.event.projectile<0&&
                ((c.owner==i&&c.victim==j)||(c.owner==j&&c.victim==i));});
            auto& a=p[i];auto& b=p[j];a.vx=sign(a.x-b.x)*385;b.vx=-a.vx;
            a.stun=b.stun=12;a.move=b.move=Clash;a.attack=b.attack=11;
            burst((a.x+b.x)*.5f,(a.y+b.y)*.5f-72,gold,"DOPPELSTOPP!",12);
        }
    for(int i=0;i<4;i++)if(active(i)&&p[i].move==14)for(int j=i+1;j<4;j++)
        if(enemy(i,j)&&active(j)&&p[j].move==14&&inReach(i,j,160)){
            auto strike=[](int a,int b){return std::any_of(contacts.begin(),contacts.end(),
                [&](const Contact& c){return c.owner==a&&c.victim==b&&c.event.projectile<0;});};
            if(!strike(i,j)||!strike(j,i))continue;
            auto& a=p[i];auto& b=p[j];int diff=a.strength-b.strength;
            std::erase_if(contacts,[&](const Contact& c){return c.event.projectile<0&&
                ((c.owner==i&&c.victim==j&&diff<6)||(c.owner==j&&c.victim==i&&diff> -6));});
            if(abs(diff)<6){
                a.vx=sign(a.x-b.x)*321;b.vx=-a.vx;a.stun=b.stun=10;a.move=b.move=Clash;a.attack=b.attack=9;
            }
            burst((a.x+b.x)*.5f,(a.y+b.y)*.5f-72,gold,abs(diff)<6?"PATT!":"KONTERDUELL!",9);
        }
}
}
