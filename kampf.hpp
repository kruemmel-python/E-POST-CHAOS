#pragma once
constexpr float dt=1.f/60;
std::mt19937 rng{17};
int rnd(int n){return int(rng()%n);}
int sign(float n){return n<0?-1:1;}
enum State{Lobby,Round,Pause,Result,Replay};
State scene=Lobby;
struct Keys { int move=0; bool jump=false,hit=false,special=false,guard=false,heavy=false; };
struct Platform {float x,w,y;};
Platform decks[]={{172,936,535},{300,227,409},{753,227,409},{531,218,292}};
const C tags[]={0xff5241,0x46c5ff,0x6de67b,0xffbb39};
const string items[]={"Kaffee","Pausenbrot","Warnweste","Energy-Drink","Krankenschein","Megafon","Hubwagen","Stempelkarte","Papierstapel","Feuerlöscher"};
const string events[]={"PAPIERSTAU!","SCHICHTWECHSEL!","ÜBERSTUNDEN!","FEIERABENDSPRINT!"};
const string eventInfo[]={"Achtung, Papier von oben!","Alle tauschen die Plätze","Alle bekommen 25 % Stress","55 % mehr Tempo"};
const string pops[]={"ZACK!","WUMMS!","KLATSCH!","PORTO!"};
struct Fighter {
    int k=0,mode=0,hp=3,stress=0,face=1,jumps=2,ground=-1;
    float x=0,y=0,vx=0,vy=0;
    int stun=0,inv=0,wait=0,cd=0,attack=0,move=0,mask=0,roll=0,block=0,buff=-1,btime=0;
    int charge=0,strength=0,last=-1,credit=0,super=0,chain=0,combo=0,glitch=0;
    bool guarding=false,rescue=true;
    Keys ai;
};
struct Missile {float x,y,vx,vy;int owner,life,kind,mask=0;};
struct FX {float x,y,vx,vy;C color;int life;string msg;};
struct Pickup {float x=0,y=0;int id=-1,life=0;} drop;
vector<Missile> shots;
vector<FX> fx;
int slot[]={0,1,2,3},mode[]={1,3,0,0}; // off, keyboard 1/2, computer, pads 1-4
string modes[]={"Aus","Tastatur 1","Tastatur 2","Computer","Pad 1","Pad 2","Pad 3","Pad 4","Online"};
Fighter p[4];
bool cpuShow=false;
int autoNext=0;
bool onlyBots(){
    return std::all_of(p,p+4,[](auto& f){return !f.mode||f.mode==3;});
}
string announcement;
int frame=0,winner=-1,shake=0,ev=-1,evTime=0,nextEvent=0,slow=0;
#include "regeln.hpp"
int belt(){return stage==0||stage==4?((frame/360)%2?-1:1)*(stage==4?2:1):0;}
bool active(int i){return p[i].hp>0 && !p[i].wait;}
int living(){int n=0;for(auto& f:p) n+=f.hp>0;return n;}
void tone(float from,float end,float sec,float gain=.13f);
void burst(float x,float y,C color,string msg="",int count=12){
    if(!msg.empty())fx.push_back({x,y-32,0,-70,color,48,msg});
    for(int j=0;j<count;j++){
        float a=rnd(628)*.01f,v=70+rnd(340);
        fx.push_back({x,y,cos(a)*v,sin(a)*v-100,j%3?color:milk,12+rnd(22),""});
    }
}
void spawn(int i,bool first){
    auto& f=p[i]; int life=first?opt.lives:f.hp,m=lineup(i),k=slot[i];
    int meter=first?0:f.super;
    int initial=life;setupPlayer(i,m,k,initial);
    f={};f.k=k;f.mode=m;f.hp=m?(first?initial:life):0;f.super=meter;
    float start[]={384,896,574,706};
    f.x=first?(i<2?start[i]:decks[3].x+decks[3].w*(i==2?.25f:.75f)):600+i*26;
    f.y=first?(i<2?535:decks[3].y):115;
    f.face=f.x>640?-1:1;f.inv=first?0:105;
    f.ground=first?(i<2?0:3):-1;
}
void begin(){
    autoNext=0;
    scene=Round;frame=-150;winner=-1;shake=evTime=slow=0;ev=-1;nextEvent=1380;
    shots.clear();fx.clear();drop={};configure();
    announcement=opt.rule==Tour?orders[chapter]:rule==Chief?"Achtung. Der Chef kommt!":rule==Targets?"Zehn Briefe. Die Zeit läuft!":"Alle an die Arbeit!";
    for(int i=0;i<4;i++) spawn(i,true);
    if(rule==Practice&&onlyBots())run.dummy=false;
}
void hit(int i,int dir,int damage,int power,bool rising=false,int attacker=-1,bool grab=false){
    auto& f=p[i];
    if(!active(i)||f.inv||f.roll)return;
    if(!enemy(i,attacker))return;
    if(f.guarding&&!grab){
        f.block+=16;f.vx=dir*120;burst(f.x,f.y-50,pale,"",4);tone(290,130,.06f);return;
    }
    if(attacker>=0){
        f.last=attacker;f.credit=240;
        auto& a=p[attacker];a.super=min(100,a.super+damage);run.stats[attacker].hits++;
        a.chain=a.combo>0?a.chain+1:1;a.combo=75;
        if(a.chain>=3)burst(a.x,a.y-98,gold,to_string(a.chain)+"er SERIE!",4);
    }
    if(rule==Collect&&run.stats[i].points){
        --run.stats[i].points;
        run.coins.push_back({clamp(f.x+dir*56,210.f,1070.f),clamp(f.y-35,215.f,490.f),320});
    }
    f.charge=0;f.guarding=false;f.super=min(100,f.super+damage/3);
    f.stress=min(999,f.stress+damage);
    float v=knockback(f.stress,power,roles[f.k].weight);
    f.vx=dir*v*(rising?.65f:1.f);f.vy=-v*(rising?1.05f:.59f)-165;
    f.ground=-1;f.stun=clamp(int(v/35)+5,12,44);f.attack=f.move=0;
    f.inv=12;shake=v>900?10:4;
    burst(f.x,f.y-48,gold,pops[rnd(4)],18);tone(165,38,.12f,.21f);
    if(v>1150)slow=6;
}
void wave(int i,float radius,int damage,int power,bool up=false,bool grab=false){
    auto& f=p[i];
    bool front=f.move==1||f.move==14||grab;
    objectiveHit(i,f.x+(front?f.face*radius*.4f:0),f.y-48,front?radius*.65f:radius,up?126:82,damage,f.mask);
    for(int j=0;j<4;j++) if(enemy(i,j) && active(j) && !(f.mask&(1<<j))){
        float dx=p[j].x-f.x,dy=p[j].y-f.y;
        if(abs(dx)<=radius && abs(dy)<(up?126:82) && (!front||dx*f.face>=-18)){
            hit(j,grab?-f.face:sign(dx),damage,power,up,i,grab);f.mask|=1<<j;
        }
    }
}
void collect(int i){
    run.stats[i].goods++;
    auto& f=p[i];int id=drop.id;drop.id=-1;
    burst(f.x,f.y-80,gold,items[id]);tone(480,1050,.16f);
    switch(id){
        case 1:case 4:f.stress=max(0,f.stress-(id==1?20:40));break;
        case 2:f.inv=210;break;
        case 5:f.mask=0;f.move=0;wave(i,260,14,115);break;
        case 6:f.vx=f.face*970;f.attack=26;f.move=2;f.mask=0;f.cd=44;break;
        case 8:for(int d:{-1,1})shots.push_back({f.x,f.y-45,d*570.f,0,i,72,1});break;
        case 9:f.vy=-1090;f.ground=-1;f.jumps=2;break;
        default:f.buff=id;f.btime=id==7?720:420;break;
    }
}
void eventStart(){
    const string lines[]={"Papierstau! Fach drei bitte öffnen.","Achtung, Schichtwechsel!","Heute machen wir länger.","Der Bus fährt gleich!"};
    announcement=lines[ev];
    if(ev==1){
        vector<int> ids;
        for(int i=0;i<4;i++)if(active(i))ids.push_back(i);
        for(size_t j=1;j<ids.size();j++){
            auto &a=p[ids[j-1]],&b=p[ids[j]];
            std::swap(a.x,b.x);std::swap(a.y,b.y);a.ground=b.ground=-1;
            burst(a.x,a.y-50,gold);
        }
    } else if(ev==2) for(auto& f:p) if(f.hp)f.stress=min(999,f.stress+25);
    tone(650,225,.32f);
}
Keys bot(int i){
    auto& f=p[i];float best=1e5f;int target=-1;
    if(rule==Practice&&run.dummy&&i==1)return {};
    for(int j=0;j<4;j++)if(enemy(i,j)&&active(j)){
        float d=abs(p[j].x-f.x)+abs(p[j].y-f.y);
        if(d<best){best=d;target=j;}
    }
    Keys keys;
    bool danger=f.x<187||f.x>1093||f.y>545;
    if(danger){
        keys.move=sign(640-f.x);
        if(f.vy>-160){keys.jump=f.jumps>0;keys.special=!keys.jump;}
        return keys;
    }
    bool boss=rule==Chief;
    if(target==-1&&!boss&&rule!=Targets&&rule!=Collect)return keys;
    if(target<0)target=i;
    auto& other=p[target];
    float dx=other.x-f.x,dy=other.y-f.y;
    if(boss){dx=run.chief.x-f.x;dy=run.chief.y+45-f.y;}
    if(rule==Targets){dx=run.tx-f.x;dy=run.ty+48-f.y;}
    if(rule==Collect)for(auto c:run.coins){
        float d=abs(c.x-f.x)+abs(c.y+45-f.y);
        if(d<best*1.5f){dx=c.x-f.x;dy=c.y+45-f.y;best=d*.6f;}
    }
    if(rule!=Targets&&drop.id>=0 && abs(drop.x-f.x)<best*.73f){dx=drop.x-f.x;dy=drop.y+38-f.y;}
    if(rule==Targets){
        if(abs(dx)>30||dx*f.face<0)keys.move=sign(dx);
        if(dy < -56 && abs(dx)<190 && f.vy>=-90)keys.jump=true;
        if(dy>80 && abs(dx)<107 && f.ground>0){keys.jump=keys.guard=true;keys.move=0;}
        if(abs(dy)<79 && abs(dx)<76 && !f.cd)keys.hit=true;
        return keys;
    }
    int period=opt.difficulty==0?16:opt.difficulty==1?8:5;
    if((frame+i*2)%period==0){
        f.ai={};
        if(abs(dx)>40||dx*f.face<0) f.ai.move=sign(dx);
        if(abs(dx)<240 && dy<-70 && f.vy>=-60) f.ai.jump=true;
        if(abs(dx)<145 && dy>90 && f.ground>0) f.ai.jump=f.ai.guard=true;
        if(abs(dy)<(boss?125:72) && !f.cd){
            if(abs(dx)<91 && rnd(5))f.ai.hit=true;
            else if(abs(dx)<(f.k==2||f.k==devId?310:155)&&rnd(3)==0)f.ai.special=true;
        }
        if(f.super==100&&abs(dx)<280&&abs(dy)<100)f.ai.special=true;
        if(other.attack && best<100 && rnd(8-opt.difficulty*3)==0)f.ai.guard=true;
        if(other.guarding&&abs(dx)<58&&opt.difficulty>0){f.ai.hit=f.ai.guard=true;f.ai.move=0;}
        if(boss&&run.chief.cycle>105&&abs(f.x-run.chief.aim)<96)f.ai.move=sign(f.x-run.chief.aim);
    }
    keys=f.ai;f.ai.jump=f.ai.hit=f.ai.special=false;
    return keys;
}
#include "auftraege.hpp"

