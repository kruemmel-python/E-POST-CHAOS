#pragma once
// Inputs, movement, geometry, then one reduction per target. No contact cancels another.
struct Zone {int id;float radius;int damage,power;bool up,grab;};
struct Contact {int victim,dir,damage,power;bool up;int owner;bool grab,glitch;desk::Event event{};bool pause=false,swapShift=false,spike=false;int source=0;};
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
const string comboAwards[]={"GUTE ARBEIT!","LEISTUNGSTRÄGER!","MITARBEITER DES MONATS!",
    "TARIFVERLETZUNG!","BETRIEBSRAT INFORMIERT!","FRISTLOSE KÜNDIGUNG!","PERSONALABTEILUNG ESKALIERT!"};
constexpr int comboSteps[]={3,5,8,12,15,20,30};
int comboAward(int hits){
    for(int j=0;j<int(std::size(comboSteps));j++)if(hits==comboSteps[j])return j;
    return -1;
}
void resolveContacts(){
    int swapWith[]={-1,-1,-1,-1};
    for(int i=0;i<4;i++){
        auto& f=p[i];
        if(!active(i)||f.inv)continue;
        if(f.roll){
            if(f.dodge&&std::any_of(contacts.begin(),contacts.end(),[&](const Contact& c){return c.victim==i;})){
                f.parry=28;f.dodge=0;burst(f.x,f.y-69,gold,"PERFEKT AUSGEWICHEN!",7);
            }
            continue;
        }
        bool shield=f.k==devId&&f.form==2&&!f.styleTime;
        bool autoBlock=false;
        int damage=0,blocked=0,push=0;
        for(auto c:contacts)if(c.victim==i){
            if(f.k==devId&&c.owner>=0&&c.event.move==desk::Skill)f.copy=p[c.owner].k;
            if((f.guarding||shield)&&!c.grab){
                autoBlock|=!f.guarding;
                ++blocked;push+=c.dir;c.event.effect=desk::Blocked;desk::contact(c.event);}
            else damage+=c.damage;
        }
        if(blocked){
            if(autoBlock){f.styleTime=135;burst(f.x,f.y-71,0x569bff,"AURELIS",6);}
            if(f.move==technique::Right&&!damage)f.strength=1;
            if(f.guarding&&f.block<=3&&!damage&&!f.attack){
                f.parry=15+(gift(f,7)?2+gift(f,7):0);burst(f.x,f.y-64,0x66ffbb,"PERFEKTER BLOCK!",5);
            }
            f.block+=(f.combatStyle==1?20:16)*blocked;f.vx=push?sign(push)*120:0;burst(f.x,f.y-50,pale,"",4);
            if(f.block>=90){desk::contact(desk::make(-1,i,desk::Broken));if(opt.modern)f.fatigue=47;f.stun=32;f.guarding=false;burst(f.x,f.y-75,red,"PAUSE!");}
        }
        if(!damage)continue;
        // Reset once per damaged target. An environmental hit must not
        // discard the credited player event when both land in this tick.
        desk::sheet.cause[i]={};
        bool guarded=blocked>0;
        f.intent={};
        f.lastLoss=damage;f.lastLossTick=frame;
        f.stress=min(999,f.stress+damage);
        int sx=0,up=0,peak=0,best=0,owner=-1,drag=-1;bool spike=false;
        for(auto c:contacts)if(c.victim==i&&(!guarded||c.grab)){
            int speed=knockback(f.stress,c.power*128/100,roles[f.k].weight);
            peak=max(peak,speed); // Keep stun and hit feedback independent of the passive.
            if(int rank=gift(f,6);rank&&f.stress>=140-rank*6)speed=speed*96/100;
            sx+=c.dir*speed*(c.up?65:100);up=max(up,speed*(c.up?105:59));
            if(c.glitch)f.glitch=92-(gift(f,4)?6+gift(f,4)*4:0);
            if(c.pause)f.stun=max(f.stun,32);
            if(c.spike)spike=true;
            if(c.swapShift&&c.owner>=0){
                int& j=swapWith[c.owner];
                if(j<0||physicalLess(i,j))j=i;
            }
            c.event.damage=c.damage;desk::contact(c.event);
            if(c.owner<0)continue;
            if(speed>best){best=speed;owner=c.owner;desk::sheet.cause[i]=c.event;}
            else if(speed==best){if(owner!=c.owner)owner=-1;desk::sheet.cause[i]={};}
#ifdef EPOST_LAB
            if(p[c.owner].mode==3&&c.power>95&&c.damage==12+p[c.owner].strength/3&&c.power==95+p[c.owner].strength)labActions[6]++;
#endif
            auto& a=p[c.owner];a.super=min(100,a.super+c.damage);run.stats[c.owner].hits++;
            a.chain=a.combo>0?a.chain+1:1;a.combo=75;
            if(opt.modern){
                if(a.k==devId)a.compiler=min(100,a.compiler+c.damage+4);
                if(int r=gift(a,10);r&&a.chain%3==0)a.super=min(100,a.super+r+2);
                f.lastThreat=c.owner;f.revengeTime=240;
                if(a.ground<0&&c.event.move==desk::Punch){
                    a.airChain=a.airClock?min(4,a.airChain+1):1;a.airClock=34;
                }
                if(c.source==technique::Relocate||c.source==technique::Beard)drag=c.owner;
                if(c.source==technique::Blue||c.source==technique::Interrupt)f.bluescreen=103;
                if(c.source==technique::Interrupt){f.cd=max(f.cd,51);f.stun=max(f.stun,24);}
                if(c.source==technique::Rebuild)f.pixelTime=129;
                if(c.source==technique::God||c.event.projectile==62){
                    f.pixelTime=106;burst(f.x,f.y-72,red,"ERROR 404: "+roles[f.k].name,5);
                }
            }
            int rank=comboAward(a.chain);
            if(rank>=0)burst(a.x,a.y-98,gold,to_string(a.chain)+"   "+comboAwards[rank],10);
            else if(a.chain>=3)burst(a.x,a.y-98,gold,to_string(a.chain)+"er SERIE!",4);
        }
        if(best){f.last=owner;f.credit=owner<0?0:240;}
        if(rule==Collect&&run.stats[i].points){
            --run.stats[i].points;
            run.coins.push_back({clamp(f.x+(sx?sign(sx)*56:0),210.f,1070.f),clamp(f.y-35,215.f,490.f),320});
        }
        if(drag>=0){
            auto& source=p[drag];
            f.x=clamp(source.x-source.face*97,174.f,1106.f);f.y=source.y-12;
            sx=-source.face*27000;
            burst(f.x,f.y-49,gold,"VERSCHOBEN!",8);
        }
        f.charge=f.held=f.parry=f.precharge=f.rebuild=0;f.guarding=false;f.super=min(100,f.super+damage/3);
        f.vx=clamp(sx/100.f,-1750.f,1750.f);f.vy=spike&&f.ground<0?up/100.f+270:-up/100.f-165;
        f.ground=-1;f.stun=max(f.stun,clamp(peak/35+5,12,44));f.attack=f.move=0;
        f.lastImpact=int(std::hypot(f.vx,f.vy));
        f.inv=12;shake=max(shake,peak>900?10:4);
        burst(f.x,f.y-48,gold,pops[rnd(4)],18);
        if(peak>1150)slow=f.koFocus?max(slow,f.hp==1&&f.stress>=100?16:6):6;
    }
    // A contested swap is cancelled instead of depending on seat order.
    int participants[4]{};
    for(int i=0;i<4;i++)if(swapWith[i]>=0){++participants[i];++participants[swapWith[i]];}
    for(int i=0;i<4;i++)if(swapWith[i]>=0&&participants[i]==1&&participants[swapWith[i]]==1){
        auto& a=p[i];auto& b=p[swapWith[i]];
        std::swap(a.x,b.x);std::swap(a.y,b.y);b.vx=-b.vx;a.ground=b.ground=-1;
        burst(a.x,a.y-60,roles[29].color,"SCHICHTTAUSCH!",8);
    }
    int best=0,role=0;
    for(auto& c:contacts){
        auto& l=desk::sheet.line[c.victim];
        if(l.when==frame&&l.signal>best){best=l.signal;role=p[c.owner<0?c.victim:c.owner].k;}
    }
    if(best){
        const int pitch[]={171,288,740,112,525,305,94,435,208,670,860,147,592,162,326,804,119,481,386,136,905,677,139,560,470,211,134,813,285,386,754,106,923,378,615,442,740,379,574,922,549,110,310,709,789,887,733,144,714,434,145,621,334,814,713,717,444,945,757,354,257,153,789,236,
    155,474,319,557,206,921,101,797,661,143,368,499,435,667,245,874,
    519,874,309,491,230,701,611,890,319,117,675,348,873,334,515,698,237,507,731,183};
        static_assert(std::size(pitch)==castSize);
        const int weight[]={0,100,150,55,80,190,43,130};
        float base=pitch[role]*weight[best]*.01f;
        tone(base,best==5||best==7?base*2:base*.29f,.055f+best*.012f,.18f);
    }
    contacts.clear();
}
void hit(int i,int dir,int damage,int power,bool rising=false,int attacker=-1,bool grab=false,bool glitch=false,const Missile* m=nullptr){
    if(!enemy(i,attacker))return;
    // Freeze special properties now. Simultaneous hits may clear a fighter's
    // animation before this contact is resolved.
    int move=attacker>=0&&!m?p[attacker].move:0;
    if(move==technique::Drag||move==technique::Beard)dir=-dir;
    if(m&&m->kind==34&&attacker>=0)dir=sign(p[attacker].x-p[i].x);
    if(move==technique::Manager||move==technique::Interrupt||move==34||move==70)glitch=true;
    contacts.push_back({i,dir,damage,power,rising,attacker,grab,glitch,desk::make(attacker,i,desk::Landed,m),move==18||move==42,move==40,move==technique::AirDown,move});
    if(!gathering)resolveContacts();
}
