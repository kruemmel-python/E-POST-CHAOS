#pragma once
// Inputs, movement, geometry, then one reduction per target. No contact cancels another.
struct Zone {int id;float radius;int damage,power;bool up,grab;};
struct Contact {int victim,dir,damage,power;bool up;int owner;bool grab,glitch;};
vector<Zone> zones;
vector<Contact> contacts;
bool preparing=false,gathering=false;
int bossDamage=0;
bool targetClaimed=false;
bool physicalLess(int a,int b){
    auto key=[](int i){auto& x=p[i];return std::tuple(x.x,x.y,x.k,x.face,x.vx,x.vy,x.stress);};
    return key(a)<key(b);
}
int claimant(float x,float y,float off,float height){
    float best=1e8f;int result=-1;
    for(int i=0;i<4;i++)if(active(i)){
        float dx=p[i].x-x,dy=p[i].y-off-y,d=dx*dx+dy*dy;
        if(abs(dx)>=42||abs(dy)>=height)continue;
        if(d<best){best=d;result=i;}else if(d==best)result=-1;
    }
    return result;
}
void resolveContacts(){
    for(int i=0;i<4;i++){
        auto& f=p[i];
        if(!active(i)||f.inv||f.roll)continue;
        int damage=0,blocked=0,push=0;
        for(auto c:contacts)if(c.victim==i){
            if(f.guarding&&!c.grab){++blocked;push+=c.dir;}
            else damage+=c.damage;
        }
        if(blocked){
            f.block+=16*blocked;f.vx=push?sign(push)*120:0;burst(f.x,f.y-50,pale,"",4);tone(290,130,.06f);
            if(f.block>=90){f.stun=32;f.guarding=false;burst(f.x,f.y-75,red,"PAUSE!");}
        }
        if(!damage)continue;
        bool guarded=blocked>0;
        f.stress=min(999,f.stress+damage);
        int sx=0,up=0,peak=0,best=0,owner=-1;
        for(auto c:contacts)if(c.victim==i&&(!guarded||c.grab)){
            int speed=knockback(f.stress,c.power*128/100,roles[f.k].weight);
            sx+=c.dir*speed*(c.up?65:100);up=max(up,speed*(c.up?105:59));peak=max(peak,speed);
            if(c.glitch)f.glitch=92;
            if(c.owner<0)continue;
            if(speed>best){best=speed;owner=c.owner;}
            else if(speed==best&&owner!=c.owner)owner=-1;
#ifdef EPOST_LAB
            if(p[c.owner].mode==3&&c.power>95&&c.damage==12+p[c.owner].strength/3&&c.power==95+p[c.owner].strength)labActions[6]++;
#endif
            auto& a=p[c.owner];a.super=min(100,a.super+c.damage);run.stats[c.owner].hits++;
            a.chain=a.combo>0?a.chain+1:1;a.combo=75;
            if(a.chain>=3)burst(a.x,a.y-98,gold,to_string(a.chain)+"er SERIE!",4);
        }
        if(best){f.last=owner;f.credit=owner<0?0:240;}
        if(rule==Collect&&run.stats[i].points){
            --run.stats[i].points;
            run.coins.push_back({clamp(f.x+(sx?sign(sx)*56:0),210.f,1070.f),clamp(f.y-35,215.f,490.f),320});
        }
        f.charge=0;f.guarding=false;f.super=min(100,f.super+damage/3);
        f.vx=clamp(sx/100.f,-1750.f,1750.f);f.vy=-up/100.f-165;
        f.ground=-1;f.stun=max(f.stun,clamp(peak/35+5,12,44));f.attack=f.move=0;
        f.inv=12;shake=max(shake,peak>900?10:4);
        burst(f.x,f.y-48,gold,pops[rnd(4)],18);tone(165,38,.12f,.21f);
        if(peak>1150)slow=6;
    }
    contacts.clear();
}
void hit(int i,int dir,int damage,int power,bool rising=false,int attacker=-1,bool grab=false,bool glitch=false){
    if(!enemy(i,attacker))return;
    contacts.push_back({i,dir,damage,power,rising,attacker,grab,glitch});
    if(!gathering)resolveContacts();
}
