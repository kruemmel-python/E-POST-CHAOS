#pragma once
#include "figurenduos.hpp"
namespace technique {
// Save the role before activating a copied attack. Changing the fighter id
// itself would silently change weight, team bookkeeping and unlocks.
void launch(int i,int k){
    auto& f=p[i];f.move=k>=64?k+70:k>=48?k+54:k>=33?k+31:2+k+(k>=4)+2*(k>=11)+6*(k>=21);
    // Keep the 21-frame attack and projectile paths intact. Re-aiming a
    // single lens saves 0.2 s, reloading the two shelves costs 0.2 s.
    f.attack=21;f.cd=k==80?40:k==89?64:52;f.mask=0;
    auto shot=[&](float h,float vx,float vy,int kind){shots.push_back({f.x,f.y-h,vx,vy,i,pathSpec[k].life,kind});};
    switch(k){
        case 0:f.vx=f.face*680;f.attack=15;break;
        case 1:f.vy=-380;f.ground=-1;break;
        case 2:shot(42,pathSpec[k].speed*f.face,0,0);break;
        case 4:shot(51,pathSpec[k].speed*f.face,0,3);break;
        case 5:f.vy=-810;f.ground=-1;f.vx=f.face*410;break;
        case 6:shot(72,pathSpec[k].speed*f.face,-425,4);break;
        case 7:for(int d:{-1,1})shot(51,pathSpec[k].speed*d,0,1);break;
        case 8:for(int n=-1;n<=1;n++)shot(45,pathSpec[k].speed*f.face,n*185.f,5);break;
        case 9:
            burst(f.x,f.y-46,roles[9].color,"",12);
            f.x=clamp(f.x+f.face*(opt.modern?135:164),183.f,1097.f);f.face=-f.face;f.inv=max(opt.modern?13:20,f.inv);
            burst(f.x,f.y-46,roles[9].color,"HOPPLA!",12);
            break;
        case devId:
            for(int d:{-1,1})shots.push_back({f.x+d*34,f.y-45,pathSpec[k].speed*d,0,i,pathSpec[k].life,d<0?8:9});
            break;
        default:if(k>=11)special(i,k);break;
    }
}
const string forms[]={"Original","TATARUS","AURELIS","KR Mycelia Memory","Sub-Quanten-Gravitation","KR Compiler Master","Multicore","Robotik","Developer Mode"};
constexpr C tint[]={0x36efda,0xff3f57,0x569bff,0x59fc86,0xc283ff,0xffcf26,0xff924c,0xace2f7,0x5dffc8};
static_assert(std::size(forms)==std::size(tint));
const string tools[]={"COPY & PASTE","ALT + F4","GIT RESET","FIREWALL","STACK OVERFLOW","MEMORY LEAK",
                      "DEBUGGER","MERGE CONFLICT","KR COMPILER"};
int nearestRole(int i){
    float best=1e9f;int target=-1;
    for(int j=0;j<4;j++)if(active(j)&&enemy(i,j)){
        float d=abs(p[j].x-p[i].x)+abs(p[j].y-p[i].y);
        if(d<best||(d==best&&p[j].k<target)){target=p[j].k;best=d;}
    }
    return target;
}
bool outside(const Fighter& f){
    return f.rescue&&f.ground<0&&(f.x<185||f.x>1095||f.y>535);
}
int commandId(const Keys& k){
    if(k.guard&&k.hit)return k.move?Close:Copy;
    if(k.jump&&k.guard)return k.move?Firewall:Git;
    if(k.jump&&k.heavy)return k.move?Leak:Stack;
    if(k.hit&&k.heavy)return k.move?Merge:Debug;
    if(k.hit&&k.jump)return k.move?Dive:Build;
    if(k.jump&&k.move)return Upper;
    if(k.guard)return k.move?Drag:Right;
    if(k.heavy)return k.move?Held:Blue;
    if(k.hit)return k.move?Manager:Compile;
    if(k.jump)return Undo;
    return k.move?Side:0;
}
int compilerOwner=-1;
std::array<float,4> weight{1,1,1,1};
void prepare(Keys* keys){
    weight.fill(1);
    compilerOwner=-1;float minDistance=201;
    for(int i=0;i<4;i++)if(active(i)){
        auto& f=p[i];const auto& k=keys[i];
        if(f.k==devId){
            f.borrowed=nearestRole(i);
            if(f.form==4)for(int j=0;j<4;j++)if(active(j)&&enemy(i,j)&&
                abs(p[j].x-f.x)<207&&abs(p[j].y-f.y)<142)weight[j]=1.7f;
            if(drop.id>=0&&k.special&&commandId(k)==Build&&f.super<100&&f.buff!=7&&
               f.cd<=1&&f.stun<=1&&f.roll<=1&&f.attack<=1&&!f.charge&&f.glitch<=1&&!outside(f)){
                float d=abs(f.x-drop.x)+abs(f.y-45-drop.y);
                if(d<minDistance){minDistance=d;compilerOwner=i;}
                else if(d==minDistance)compilerOwner=-1;
            }
        }
        if(!f.attack||f.move!=Pair)f.joined=f.tandem=0;
    }
    if(opt.modern&&(rule==Teams||rule==Chief||rule>=Cup))for(int i=0;i<4;i++)if(active(i)&&p[i].mode==3&&p[i].super==100&&p[i].cd<=1&&!p[i].stun&&!outside(p[i]))
        for(int j=0;j<4;j++)if(j!=i&&active(j)&&!enemy(i,j)&&p[j].super==100&&abs(p[i].x-p[j].x)<280&&
            abs(p[i].y-p[j].y)<130&&(p[j].mode==3||keys[j].special)){
            keys[i]={};keys[i].special=true;
        }
    auto ready=[&](int i){
        const auto& f=p[i];return active(i)&&keys[i].special&&f.super>=100&&f.buff!=7&&!outside(f)&&
            f.cd<=1&&f.attack<=1&&f.stun<=1&&f.roll<=1&&f.glitch<=1&&!f.charge;
    };
    // A group must fit in one rectangle. A line of widely dispersed allies
    // cannot relay the attack from one end of the arena to the other.
    if(opt.modern)for(int i=0;i<4;i++)if(ready(i)){
        int group=0,count=0;
        float l=p[i].x,r=l,t=p[i].y,b=t;
        for(int j=0;j<4;j++)if(ready(j)&&!enemy(i,j)){
            ++count;group|=1<<j;
            l=min(l,p[j].x);r=max(r,p[j].x);t=min(t,p[j].y);b=max(b,p[j].y);
        }
        if(count>=3&&r-l<280&&b-t<130)for(int j=0;j<4;j++)if(group&(1<<j)){
            p[j].joined=count;p[j].tandem=0;
        }
    }
    for(int i=0;i<4;i++)if(ready(i))for(int j=i+1;j<4;j++)if(ready(j)&&!enemy(i,j)&&
        abs(p[i].x-p[j].x)<280&&abs(p[i].y-p[j].y)<130&&!p[i].joined&&!p[j].joined){
        p[i].joined=p[j].joined=1;
        p[i].tandem=p[j].tandem=opt.modern?duo::index(p[i].k,p[j].k):0;
    }
}
void activateForm(int i,Keys& k){
    auto& f=p[i];f.form=(f.form%8)+1;f.formTime=900;f.cd=18;f.charge=0;k={};
    burst(f.x,f.y-80,tint[f.form],forms[f.form],15);tone(300,830,.13f);
}
void refresh(int i){
    auto& f=p[i];
    for(int* timer:{&f.ideTime,&f.parry,&f.dodge,&f.wall,&f.debugTime,&f.shieldTime,&f.styleTime})if(*timer)--*timer;
    if(f.k!=devId){f.form=f.formTime=f.debugTime=0;return;}
    if(f.formTime&&!--f.formTime)f.form=0;
    if(f.form==6&&f.cd>1&&f.cd>f.attack&&f.formTime%4==0)--f.cd;
    if(f.form==7&&f.formTime%150==0&&!f.stun&&!f.roll&&f.borrowed>=0)
        shots.push_back({f.x+f.face*31,f.y-78,f.face*555.f,0,i,39,19});
    if(f.form==8){
        if(f.formTime%30==0)f.compiler=min(100,f.compiler+2);
        f.debugBoxes=max(2,f.debugBoxes);
    }
    if(f.form==3&&f.formTime%120==0&&f.ground>=0)
        shots.push_back({f.x,f.y-14,0,0,i,144,35});
}
bool research(int i,Keys& key,int move){
    auto& f=p[i];
    auto& history=locations[i];
    if((move==Undo||move==Git)&&history.count<history.path.size()){
        burst(f.x,f.y-61,pale,"NOCH KEIN BACKUP",3);key={};f.cd=14;return true;
    }
    int source=f.copy>=0?f.copy:f.borrowed;
    if((move==Build&&compilerOwner!=i)||(move==Copy&&source<0)){
        burst(f.x,f.y-61,pale,move==Build?"GEGENSTAND FEHLT":"KEIN ORIGINAL",3);key={};f.cd=12;return true;
    }
    desk::start(i,desk::Skill);++skillsUsed[i];
    f.mask=f.charge=f.strength=0;f.move=move;f.attack=21;f.cd=56;
    if(key.move)f.face=key.move;
    key={};
    burst(f.x,f.y-88,tint[f.form],move>=Copy?tools[move-Copy]:names[move-Drag],10);
    auto fire=[&](float x,float y,float vx,float vy,int life,int kind){shots.push_back({x,y,vx,vy,i,life,kind});};
    float x=f.x,y=f.y-45;
    switch(move){
        case Git:case Undo:{
            auto old=history.previous();f.x=old.x;f.y=old.y;f.vx=f.vy=0;f.ground=-1;
            if(move==Git)f.face=old.face;
            // Spend compiler energy only for the enhanced, explicitly selected TATARUS form.
            if(move==Undo&&opt.modern&&f.form==1&&f.compiler>=35&&f.stress>old.stress){
                f.compiler-=35;f.stress=old.stress;f.lastLoss=0;
                burst(f.x,f.y-81,tint[f.form],"STRG + Z",9);
            }
            f.inv=max(f.inv,10);f.cd=90;f.attack=10;
            burst(f.x,f.y-50,roles[devId].color,"",12);break;
        }
        case Compile:for(int n=-1;n<=1;n++)fire(x,y-2,f.face*633.f,n*207.f,36,18);break;
        case Copy:
            launch(i,source);
            burst(f.x,f.y-49,roles[source].color,roles[source].special,7);break;
        case Close:fire(x,y,f.face*711.f,-41,42,32);break;
        case Firewall:
            f.fieldX=int(x+f.face*81);f.fieldY=int(y);f.shieldTime=146;break;
        case Stack:
            for(int n=-1;n<=1;n++)fire(x+f.face*133+n*88,y-220,0,577,52,32);
            break;
        case Leak:fire(x,y,f.face*218.f,0,68,33);break;
        case Debug:f.debugTime=142;break;
        case Merge:for(int d:{-1,1})fire(x+d*160,y,d*-552.f,0,17,34);break;
        case Build:
            fire(drop.x,drop.y,776.f*f.face,0,49,39);
            burst(drop.x,drop.y,gold,items[drop.id]+" → EXE",9);
            drop.id=-1;break;
    }
    tone(move==Undo||move==Git?740:255,move==Undo||move==Git?185:780,.12f,.1f);
    return true;
}
bool start(int i,Keys& key){
    auto& f=p[i];
    if(f.held){
        if(key.move)f.face=key.move;
        f.precharge=f.held;
        if(!key.special||!key.heavy||f.held>=50){
            desk::start(i,desk::Skill);++skillsUsed[i];
            f.mask=0;f.strength=f.held;f.held=f.charge=f.precharge=0;f.move=Held;f.attack=21;f.cd=52;
            tone(120,670,.18f);
        }else f.charge=++f.held;
        key={};return true;
    }
    if(f.cd)return false;
    if(f.k==devId&&key.hit&&key.guard&&key.jump&&key.special&&!key.heavy&&opt.modern){
        if(key.move)f.face=key.move;
        desk::start(i,desk::Skill);++skillsUsed[i];
        f.move=Beard;f.attack=21;f.cd=56;f.mask=f.charge=0;key={};
        burst(f.x,f.y-85,0xfec17e,"BART & DROP!",9);return true;
    }
    if(f.k==devId&&key.hit&&key.guard&&key.jump&&!key.special){
        activateForm(i,key);return true;
    }
    if(key.hit&&key.guard&&key.move&&!key.special&&f.ground>=0){
        f.face=key.move;f.move=Grip;f.attack=21;f.cd=39;f.grapple=-1;f.grip=0;f.charge=f.mask=0;
        desk::start(i,desk::Throw);return true;
    }
    if(key.hit&&!key.special&&!key.guard&&f.parry){
        desk::start(i,desk::Punch);
        f.flinch=opt.modern&&f.parry>=12?20:0;
        f.mask=f.charge=f.parry=0;f.move=Riposte;f.attack=13;f.cd=23;
        if(key.move)f.face=key.move;
        key={};return true;
    }
    if(key.hit&&!key.special&&f.ground<0&&(key.jump||key.guard||key.move)){
        desk::start(i,desk::Punch);
        f.move=key.guard?AirDown:key.jump?AirUp:AirFront;
        f.stance=key.guard?1:key.jump?-1:0;
        f.attack=f.combatStyle==1?12:13;f.cd=f.combatStyle==2?25:23;f.mask=f.charge=0;
        if(key.move)f.face=key.move;
        if(f.move==AirDown)f.vy=max(450.f,f.vy);
        if(f.move==AirUp)f.vy=min(-181.f,f.vy);
        key={};return true;
    }
    if(!key.special||outside(f)||f.buff==7||f.super>=100)return false;
    int move=f.k==devId?commandId(key):key.heavy?Held:key.jump?Upper:key.guard?Dive:key.move?Side:0;
    if(!move)return false;
    if(move<Upper)return research(i,key,move);
    if(key.move)f.face=key.move;
    key={};
    if(move==Held){f.charge=f.held=1;return true;}
    desk::start(i,desk::Skill);++skillsUsed[i];
    f.mask=f.charge=0;f.move=move;f.attack=21;f.cd=47;
    f.stance=move==Upper?-1:move==Dive?1:0;
    if(move==Upper){f.ground=-1;f.vy=-735;f.vx*=.5f;}
    if(move==Dive){if(f.ground<0)f.vy=900;else f.vx=0;}
    tone(370,630,.09f);return true;
}
void step(int i){
    auto& f=p[i];int age=21-f.attack;
    switch(f.move){
        case Upper:if(age<11)wave(i,91,14,103,true);break;
        case Dive:if(f.ground>=0&&age>=4)wave(i,132,15,103);break;
        case Side:
            if(age<10){f.vx=f.face*550;wave(i,77,13,100);}
            break;
        case AirFront:if(age>=10&&age<=15)wave(i,105,12,100);break;
        case AirUp:if(age>=10&&age<=15)wave(i,80,11,101,true);break;
        case AirDown:if(age>=10&&age<=16)wave(i,89,13,106);break;
        case Riposte:if(age>=11&&age<=16)wave(i,107,14+(f.flinch?3:0),108+(f.flinch?6:0));break;
        case Held:if(age>=4&&age<11)wave(i,93+f.strength*1.65f,10+f.strength/3,88+f.strength,true);break;
        case Beard:if(age>=5&&age<=9)wave(i,169,12,83);break;
        case Pair:duo::perform(i);break;
        case IDE:
            if(f.attack==24){
                wave(i,243,27,135,true);
                for(int d:{-1,1})for(int n=-1;n<=1;n++)shots.push_back({f.x,f.y-49,d*769.f,n*156.f,i,43,37});
                burst(f.x,f.y-89,gold,"FEIERABEND.EXE",35);tone(145,911,.32f);
            }
            break;
    }
    if(f.k==devId&&f.form==5&&f.move==1&&f.attack==9)
        shots.push_back({f.x,f.y-46,f.face*655.f,0,i,25,36});
}
bool wallJump(Fighter& f,const Keys& key){
    if(f.ground>=0||!key.jump||f.wall||!key.move||f.attack)return false;
    for(const auto& d:decks)if(f.y>=d.y+3&&f.y<d.y+59&&
       ((key.move<0&&abs(f.x-d.x)<25)||(key.move>0&&abs(f.x-(d.x+d.w))<25))){
        f.vy=-712;f.vx=key.move*565;f.wall=31;f.face=key.move;
        burst(f.x,f.y-18,pale,"WANDSPRUNG",5);tone(330,720,.09f);return true;
    }
    return false;
}
// Determine every claim in the same post-motion world. Two equally close
// hands cancel. Fighters cannot drag each other outside the stage in a cycle.
void grabs(const Keys* keys){
    // One collateral hit per opponent while an actual throw is airborne.
    // The impact has its own move type and cannot generate another throw.
    if(opt.modern)for(int i=0;i<4;i++)if(active(i)){
        auto& f=p[i];int source=f.last;
        if(source<0||!f.credit||f.ground>=0||!f.stun||frame-f.lastLossTick>11||
           desk::sheet.cause[i].move!=desk::Throw||abs(f.vx)<155)continue;
        for(int j=0;j<4;j++)if(j!=i&&active(j)&&enemy(source,j)&&!p[j].inv&&
            abs(f.x-p[j].x)<44&&abs(f.y-p[j].y)<64&&(p[j].x-f.x)*f.vx>=0){
            hit(j,sign(f.vx),9,91,false,source);
            contacts.back().event.move=desk::Object;
            burst(p[j].x,p[j].y-43,gold,"DOMINO!",6);
        }
    }
    int claim[4]={-1,-1,-1,-1};
    float dist[4]={1000,1000,1000,1000};
    for(int i=0;i<4;i++)if(active(i)&&p[i].move==Grip&&p[i].attack==21){
        auto& f=p[i];float best=1e6f;int target=-1;
        for(int j=0;j<4;j++)if(active(j)&&enemy(i,j)&&!p[j].inv&&!p[j].roll&&p[j].move!=Grip){
            float dx=(p[j].x-f.x)*f.face,dy=abs(p[j].y-f.y);
            if(dx< -8||dx>70||dy>65)continue;
            float d=abs(dx)+dy;
            if(d<best){best=d;target=j;}else if(d==best)target=-1;
        }
        if(target>=0){
            if(best<dist[target]){dist[target]=best;claim[target]=i;}
            else if(best==dist[target])claim[target]=-1;
        }
    }
    for(int j=0;j<4;j++)if(claim[j]>=0){
        auto& f=p[claim[j]];f.grapple=j;f.grip=15;
        burst(p[j].x,p[j].y-35,gold,"GEGRIFFEN!",5);
    }
    for(int i=0;i<4;i++){
        auto& f=p[i];int j=f.grapple;
        if(j<0)continue;
        if(!active(i)||!active(j)||f.move!=Grip||!enemy(i,j)||p[j].inv){f.grapple=-1;f.grip=0;continue;}
        auto& target=p[j];
        if(opt.modern&&f.grip<15&&keys[j].jump&&keys[j].hit){
            f.grapple=-1;f.grip=0;f.attack=0;f.stun=10;f.vx=-192*f.face;
            target.stun=0;target.inv=max(target.inv,11);target.vx=273*f.face;target.vy=-499;target.ground=-1;
            burst(target.x,target.y-78,roles[target.k].color,"LOSREISSEN!",8);continue;
        }
        target.x=f.x+40*f.face;target.y=f.y;target.vx=target.vy=0;
        target.move=target.attack=target.charge=target.held=0;target.stun=2;
        if(--f.grip<=0||!keys[i].hit){
            int dir=keys[i].move?keys[i].move:f.face;
            bool down=opt.modern&&keys[i].guard&&!keys[i].move&&!keys[i].jump;
            bool reverse=f.combatStyle==2&&dir!=f.face;
            hit(j,dir,down?17:14,down?95:reverse?126:116,keys[i].jump,i,true);
            if(down&&!contacts.empty())contacts.back().spike=true;
            f.grapple=-1;f.grip=0;
        }
    }
}
float timeScale(Missile& s){
    float scale=1;
    for(int j=0;j<4;j++)if(active(j)&&enemy(j,s.owner)&&(p[j].k==devId||p[j].shieldTime)){
        const auto& f=p[j];
        if(f.shieldTime&&abs(s.x-f.fieldX)<25&&abs(s.y-f.fieldY)<114){
            burst(s.x,s.y,0xfa823d,"",6);return 0;
        }
        if(f.debugTime&&abs(s.x-f.x)<230&&abs(s.y-f.y+45)<155)scale=.35f;
    }
    return scale;
}
}
