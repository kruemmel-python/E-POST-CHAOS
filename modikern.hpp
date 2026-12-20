#pragma once
#include "modiraeder.hpp"
namespace modi {
bool tuesday(){return rule==Story&&run.shift.sixth;}
bool monday(){return rule==Story&&run.shift.fifth;}
bool nightProject(){return rule==Story&&run.shift.fourth;}
int arcadeSide(int i){
    if(rule==SpyCouncil)return i==run.shift.hidden;
    if(coop(rule))return 0;
    if(sides(rule)||rule==Virus)return run.shift.team[i];
    if(rule==DeveloperWar||rule==Council)return i!=run.shift.leader;
    return i;
}
bool needsRepair(){
    if(rule!=Crumble&&!nightProject()&&rule!=Marathon)return false;
    auto& s=run.shift.room;
    for(int q:s.disabled)if(q)return true;
    if(rule==Crumble)for(int q:s.sector)if(q)return true;
    return false;
}
void repair(){
    if(!needsRepair())return;
    auto& s=run.shift.room;
    std::fill_n(s.disabled,4,0);
    if(rule==Crumble){std::fill_n(s.sector,12,0);std::fill_n(s.level,4,0);}
}
int floorTile(float x){return clamp(int((x-decks[0].x)*12.f/max(1.f,decks[0].w)),0,11);}
bool floorReady(int j,float x){
    if(rule==DeskGames&&j!=0)return false;
    if(j<0||j>=4||run.shift.room.disabled[j]>0)return false;
    return rule!=Crumble||j||x<0||run.shift.room.sector[floorTile(x)]>=0;
}
void guideGhost(int i,Keys k){
    auto& d=run.shift;auto& u=d.field.npc[i];
    if(!u.hp){
        u={};u.x=clamp(p[i].x,247.f,1033.f);u.y=396;u.id=p[i].k;u.hp=1;u.lock=86;
    }
    if(u.lock)--u.lock;
    float x=run.shift.room.index?958.f:322.f;
    if(p[i].mode==3){
        k={};k.move=abs(u.x-x)>15?sign(x-u.x):0;k.hit=!u.lock;
    }
    u.x=clamp(u.x+k.move*5.7f,211.f,1069.f);u.y=394+17*sin(frame*.06f+i);
    if(k.hit&&!u.lock&&abs(u.x-x)<74){
        u.lock=155;d.room.index^=1;d.room.pace=90;
        for(int j=0;j<4;j++)if(p[j].hp)shots.push_back({p[j].x,-21,0,414,-1,125,2});
        ++run.stats[i].points;burst(x,435,gold,"SPUK!",9);
    }
}
int firstSeat(int sideId=-1,bool live=false){
    for(int i=0;i<4;i++)if(p[i].mode&&(sideId<0||side(i)==sideId)&&(!live||p[i].hp))return i;
    return -1;
}
constexpr int encounters[]={0,0,1,0,0,2,3,4,0,5,6};
constexpr int goalCount[]={5,6,0,7,3,0,0,0,8,0,0};
void chase(int i,Keys& k,float x,float y,bool attack);
#include "modikrise.hpp"
bool deliveryRoom(){return (rule==Marathon&&run.shift.room.index==0)||(rule==Outing&&run.shift.room.index==2);}
bool escort(){return deliveryRoom()||(rule==Story&&(tuesday()?tuesdayBook[run.shift.mission].cargo:monday()?mondayBook[run.shift.mission].cargo:nightProject()?nightBook[run.shift.mission].parcel:rebellion()?returningParcel():blackout()?run.shift.mission==2||run.shift.mission==9:run.shift.mission==4));}
bool terminals(){if(rule==Outing||rule==Marathon)return run.shift.room.index==(rule==Outing?0:1);if(run.shift.day)return run.shift.room.index==9&&run.count<6;return rule==Mole||(rule==Story&&!run.shift.boss&&!escort());}
bool battle(){return rule==Night||rule==Rush||(rule==Marathon&&run.shift.room.index==3)||(rule==Story&&run.shift.boss);}
void target(){
    static constexpr int route[]={0,1,2,3,2,0,3,1};
    auto a=decks[route[run.count%8]];
    run.tx=a.x+a.w*(run.count%8==5?.75f:run.count?0.5f:.35f);
    run.ty=a.y-48;
}
int topScorer();
#include "modischicht.hpp"
int compareTeams();
#include "modidienst.hpp"
void pass();
#include "modibetrieb.hpp"
#include "modimontag.hpp"
#include "modidienstag.hpp"
void seedCup(Bracket& b,int n){
    b={};b.size=n;b.stageId=opt.stage;
    // Local controllers occupy separate initial pairings where possible.
    int rank=0;
    for(int i=0;i<n;i++){
        b.field[i]=i;b.desk[i]=-1;b.role[i]=(i*5+4)%castSize;
    }
    for(int i=0;i<4;i++)if(mode[i]&&mode[i]!=3&&!preview){
        int pos=rank*2%n+rank*2/n;
        b.desk[pos]=i;b.role[pos]=slot[i];rank++;
    }
    for(int i=0;i<4;i++)if(mode[i]&&(mode[i]==3||preview)){
        for(int j=0;j<n;j++)if(b.desk[j]==-1){
            b.desk[j]=-2;b.role[j]=slot[i];break;
        }
    }
}
void setup(){
    auto& d=run.shift;
    int ids[4]{},n=0;
    for(int j=0;j<4;j++)if(lineup(j))ids[n++]=j;
    if(!n){ids[0]=0;ids[1]=1;n=2;}
    if(!coop(rule)&&n<2){ids[1]=ids[0]?0:1;++n;}
    if(rule==Cable){n=4;for(int j=0;j<4;j++)ids[j]=j;}
    if(hiddenRole(rule)&&n<3)for(int j=0;j<4;j++)if(ids[0]!=j&&ids[1]!=j){ids[n++]=j;break;}
    for(int j=0;j<n;j++)d.activeSeats|=1<<ids[j];
    d.seats[0]=ids[0];d.seats[1]=ids[1];
    if(sides(rule)){
        for(int i=0;i<4;i++)if(assignedSquad[i]>=0)d.team[i]=assignedSquad[i];
        // Keep the familiar P1/P3 and P2/P4 layout unless a team is empty.
        bool opposite=false;
        for(int a=1;a<n;a++)if(d.team[ids[a]]!=d.team[ids[0]])opposite=true;
        if(!opposite)d.team[ids[1]]=1-d.team[ids[0]];
        if(rule==Cable&&d.team[0]+d.team[1]+d.team[2]+d.team[3]!=2)for(int i=0;i<4;i++)d.team[i]=i%2;
    }
    if(rule==Cup){
        auto& b=file().cup;
        if(!b.size||b.complete())seedCup(b,4);
        stage=b.stageId;d.roundSize=b.roundSize();
        for(int a=0;a<2;a++)d.seats[a]=b.desk[b.entrant(a)];
        for(int a=0;a<2;a++)if(d.seats[a]<0)d.seats[a]=d.seats[1-a]==0?1:0;
        limit=5400;
    }
    if(rule==Chair)d.leader=leader>=0&&leader<4&&lineup(leader)?leader:ids[roundKey%n];
    if(rule==Mole||rule==SpyCouncil){
        d.hidden=secret>=0&&secret<4&&(d.activeSeats&(1<<secret))?secret:ids[roundKey%n];
        secret=-1;limit=max(2700,limit);
    }
    if(rule>=PunchOut){tuesdaySetup(ids,n);return;}
    if(rule>=MailAll){mondaySetup(ids);return;}
    if(rule>=Outing){arcadeSetup(ids,n);return;}
    if(thirdShift()){beginShift(ids,n);return;}
    if(onWheels())setWheels();
    if(rule==Sandbox)d.custom=lab;
    if(rule==Roulette){limit=max(3600,limit);std::copy_n(slot,4,d.switched);}
    if(rule==Combo)limit=5400;
    if(rule==Precision||rule==Detective||rule==Canteen)limit=4500;
    if(rule==HotParcel){d.owner=ids[roundKey%n];d.field.cycle=334+int(roundKey%211);limit=6300;}
    if(rule==Dice){limit=max(7200,limit);d.field.value=roundKey%6;d.field.signs=1<<d.field.value;}
    if(rule==Detective)d.field.rival=roundKey%4;
    if(rule==Precision)d.field.value=preview?0:file().second.precision;
    if(rule==Defense||rule==Zombie){
        limit=rule==Zombie?5400:6300;
        d.field.value=100;d.field.token=8+n*2;
        return;
    }
    if(!coop(rule))return;
    if(rule==Rush){
        limit=10800;d.boss=gauntlet[0];d.wave=1;
    }else if(rule==Story&&launchDay){
        startDay();
    }else if(rule==Story&&sixthStory){
        tuesdayStart();
    }else if(rule==Story&&fifthStory){
        mondayStart();
    }else if(rule==Story&&fourthStory){
        projectSetup();
    }else if(rule==Story&&thirdStory){
        thirdSetup();
    }else if(rule==Story&&secondStory){
        blackoutSetup();
    }else if(rule==Story){
        d.mission=min(10,file().mission);stage=rooms[d.mission];d.boss=encounters[d.mission];
        d.signatures=file().signatures;d.choice=decision;
        limit=5400;
    }else{
        d.wave=file().wave;d.boss=d.wave%5==0?(d.wave/5-1)%6+1:0;
        std::copy_n(file().medals,5,d.ability);
        limit=4500;
    }
    if(battle()){
        int diff=std::array<int,20>{1,2,4,0,2,3,5,4,5,5,6,6,7,7,8,9,10,11,12,13}[clamp(opt.difficulty,0,19)];
        auto& b=run.chief;
        int base=tuesday()?262+19*(d.boss-45):monday()?235+24*(d.boss-35):nightProject()?240+23*(d.boss-23):rebellion()?252+22*(d.boss-15):d.boss?152+19*d.boss:52+7*(d.wave%5);
        b.health=b.maximum=(rule==Rush?90+diff*6:base+diff*13+min(400,d.wave*5))*(1+n)/2;
        b.x=640;b.y=455;b.action=(d.boss+d.wave)%3;
    }
}
void spawnSeat(int i,int& m,int& k,int& hp){
    auto& d=run.shift;
    if(rule==Cup){
        auto& b=file().cup;
        if(i!=d.seats[0]&&i!=d.seats[1]){m=0;hp=0;return;}
        int rank=b.entrant(i==d.seats[1]);
        k=b.role[rank];
        if(b.desk[rank]<0||!m||cpuShow)m=3;
        hp=min(opt.lives,3);return;
    }
    if(!m&&(d.activeSeats&(1<<i)))m=3;
    if(timed())hp=1;
    if(rule==Roulette)k=d.switched[i];
    if(coop(rule))hp=max(2,opt.lives);
    if(onWheels())hp=1;
    if(rule==Rush)hp=max(4,opt.lives);
    if(rule==DebugTeam&&i==d.leader)k=devId;
    if(rule==Twins)k=slot[d.leader];
    if(rule==DeveloperWar){
        if(i==d.leader){k=devId;hp=max(3,2*(seatTotal()-1));}
        else hp=2;
    }
    if(rule==Council)hp=i==d.leader?max(2,2*(seatTotal()-1)):2;
    if(rule==Marathon)hp=min(9,hp+d.room.level[3]/2);
    if(rule==Executive||rule==Trainee){
        int n=std::popcount(unsigned(d.activeSeats))-1;
        hp=i==d.leader?(rule==Trainee?n+1:2*n):rule==Trainee?1:2;
    }
}
float speed(int i){
    auto& d=run.shift;
    if(rule==TrafficRush)return 1.56f;
    if(rule==DeskGames){
        if(sportId()==1)return d.field.timer[i]?1.94f:1.55f;
        if(sportId()==2)return d.room.tools[i]%2?.87f:1.3f;
        if(sportId()==11)return 1.68f;
    }
    if(rule==Marathon)return 1.f+.05f*min(8,d.room.level[0]);
    if(nightProject()&&escort()&&d.owner==i)return .91f+.08f*alliesAtNight(1);
    if((rule==Heist||escort())&&d.owner==i)return escort()&&d.choice?1.f:.75f;
    if(rule==MovingDay&&d.room.tools[i])return .79f;
    if(rule==Chair&&d.leader==i)return 1.18f;
    if(rule==Executive&&i==d.leader)return 1.22f;
    if(rule==Trainee&&i==d.leader)return .83f+.09f*d.field.value;
    if(rule==Olympics&&sport()==9)return 1.55f;
    if(rule==Roulette&&d.effect==3)return 1.45f;
    return 1.f;
}
float scale(){return rule==Dice&&run.shift.field.value==0?1.52f:rule==Sandbox?.70f+.30f*run.shift.custom.scale:1.f;}
float rate(){return scene==Round&&rule==Sandbox?.5f+.5f*run.shift.custom.tempo:1.f;}
void modifyContacts(){
    if(rule<Cup)return;
    if(rule==DeveloperWar){for(auto& c:contacts)if(c.owner==run.shift.leader)c.damage=c.damage*5/4;}
    else if(rule>=Outing)arcadeContacts();else if(thirdShift())shiftContacts();else if(rule>=Zombie)extraContacts();
    for(auto& c:contacts){
        if(rule==Sandbox)c.damage=max(1,c.damage*(1<<run.shift.custom.damage)/2);
        if(rule==Roulette&&run.shift.effect==0)c.power=c.power*3/2;
        if(rule==Chair&&c.owner==run.shift.leader)c.damage=c.damage*3/2;
        if(rule==Chair&&c.victim==run.shift.leader)c.damage=max(1,c.damage*2/3);
    }
}
void dropped(int i){
    auto& d=run.shift;
    int killer=p[i].credit?p[i].last:-1;
    if(rule==Roulette&&killer>=0)run.stats[killer].points+=d.effect==4?2:1;
    if(rule==Chair&&d.leader==i){
        int next=killer;
        if(next<0||!active(next))for(int j=1;j<4;j++)if(active((i+j)%4)){next=(i+j)%4;break;}
        if(next>=0&&next!=i){d.leader=next;burst(p[next].x,p[next].y-60,gold,"BEFÖRDERT!");}
    }
    if((rule==Heist||escort())&&i==d.owner){d.owner=-1;d.x=640;d.y=485;d.lock=20;}
}
int deliverySide(){return escort()?run.count%2:side(run.shift.owner);}
float gate(int which){return which?1040.f:240.f;}
void pass(){
    auto& d=run.shift;
    if(d.lock)--d.lock;
    if(d.owner<0){
        if(!d.lock){
            int id=claimant(d.x,d.y,45,65);
            if(id>=0){d.owner=id;tone(450,850,.08f);}
        }
        return;
    }
    int id=d.owner;auto& f=p[id];d.x=f.x;d.y=f.y-132;
    if(f.stun||!active(id)){
        d.owner=-1;d.x=clamp(f.x,257.f,1023.f);d.y=484;d.lock=14;return;
    }
    int dest=deliverySide();
    if(abs(f.x-gate(dest))<54&&f.y>=442){
        ++d.score[dest];++run.stats[id].points;++run.count;
        burst(f.x,419,gold,"ZUGESTELLT!",32);tone(660,1280,.21f);
        d.owner=-1;d.x=640;d.y=482;d.lock=42;
    }
}
void ball(){
    auto& d=run.shift;
    if(d.lock){--d.lock;return;}
    d.x+=d.vx*dt;d.y+=d.vy*dt;
    d.vx*=.995f;d.vy+=850*dt;
    if(d.y>498){d.y=498;d.vy=-abs(d.vy)*.62f;if(abs(d.vy)<23)d.vy=0;}
    if(d.y<82){d.y=82;d.vy=abs(d.vy);}
    if(d.x<=190||d.x>=1090){
        if(d.y>=340){
            int scoring=d.x>640?0:1;++d.score[scoring];
            if(d.last>=0&&side(d.last)==scoring)++run.stats[d.last].points;
            burst(d.x,428,gold,"TOOOR!",37);tone(340,1050,.3f);
            d.x=640;d.y=310;d.vx=d.vy=0;d.lock=54;d.last=-1;
        }else{d.x=clamp(d.x,190.f,1090.f);d.vx=-d.vx;}
    }
    if(d.windup>0){--d.windup;return;}
    int id=claimant(d.x,d.y,49,47);
    if(id>=0){
        auto& f=p[id];d.last=id;d.windup=7;
        d.vx=f.face*(f.guarding?82:352);d.vy=-125;
    }
}
void strike(int i,float x,float y,float reach,float height,int damage,int& mask){
    auto& d=run.shift;auto& b=run.chief;
    if(thirdShift()&&(strikeUnits(i,x,y,reach,height,damage,mask)||sportTarget(i,x,y,reach,height,mask)))return;
    if(specialTarget(i,x,y,reach,height,damage,mask))return;
    if(battle()&&!b.flash&&abs(x-b.x)<reach+51&&abs(y-b.y)<height+48){
        mask|=16;
        int power=damage+(rule==Night||rule==Rush?min(20,d.ability[2])*2:d.choice?3:0);
        if(rule==Marathon)power+=min(26,d.room.level[2]*2);
        if(tuesday())power+=d.choice*7+d.field.jobs/4;
        if(monday())power+=d.choice*6+(d.mission-d.field.signs)/4;
        if(nightProject())power=damage+nightPower();
        if(rebellion()&&returnHit(i,power))return;
        if(d.boss==1&&b.cycle>=85)power+=7;
        if(gathering)bossDamage+=power;
        else {b.health=max(0,b.health-power);b.flash=10;}
        p[i].super=min(100,p[i].super+damage);++run.stats[i].hits;
        return;
    }
    if(terminals()&&!d.lock&&abs(x-run.tx)<reach+29&&abs(y-run.ty)<height+20){
        mask|=16;
        bool traitor=rule==Mole&&i==d.hidden;
        if(traitor){run.count=max(0,run.count-1);++d.charge;d.fuse=75;}
        else{++run.count;++run.stats[i].points;}
        burst(run.tx,run.ty,traitor?red:gold,traitor?"SABOTAGE!":"FREI!",15);
        tone(traitor?800:440,traitor?100:1110,.11f);d.lock=nightProject()?34-4*alliesAtNight(4,1):rule==Story&&d.choice?20:34;
        target();return;
    }
    if(rule==Football&&!d.lock&&abs(x-d.x)<reach+31&&abs(y-d.y)<height+30){
        mask|=16;d.last=i;d.windup=9;
        d.vx=p[i].face*min(1100,430+damage*24);d.vy=-min(590,90+int(abs(damage-12))*27);
        burst(d.x,d.y,milk,"",7);tone(290,110,.07f);
    }
}
void machine(){
    auto& d=run.shift;auto& b=run.chief;
    if(b.flash)--b.flash;
    b.phase=b.health*2<b.maximum;
    if(d.boss==21&&d.field.value==99)return;
    b.x=640+(d.boss==4?314:244)*sin(frame*.019f+d.boss);
    b.y=450+(d.boss==3?62:42)*sin(frame*.026f+.3f*d.wave);
    b.cycle++;
    if(b.cycle==70){
        b.aim=b.x;float nearest=2000;
        for(int i=0;i<4;i++)if(active(i)&&abs(p[i].x-b.x)<nearest){
            nearest=abs(p[i].x-b.x);b.aim=p[i].x;
        }
        tone(254,960,.16f);
    }
    if(b.cycle<=(b.phase?112:139)){
        if(d.boss==1&&b.action==0&&b.cycle>70){
            for(int i=0;i<4;i++)if(active(i)&&abs(p[i].x-b.x)<235)p[i].vx+=sign(b.x-p[i].x)*64;
        }
        return;
    }
    auto swipe=[&](float x,float gap,int damage,int power){
        burst(x,495,red,"",16);
        for(int i=0;i<4;i++)if(active(i)&&abs(p[i].x-x)<gap&&p[i].y>439)
            hit(i,sign(p[i].x-x),damage,power,true);
    };
    auto rain=[&](int count,float speed){
        for(int j=0;j<count;j++)shots.push_back({220.f+830.f*(j+.5f)/count,-16.f-(j%2)*100,0,speed,-1,142,2});
    };
    auto surge=[&](float x,float floor,float speed){
        for(int j:{-1,1})shots.push_back({x,floor,speed*j,0,-1,144,6});
    };
    if(d.boss>=45)tuesdayAttack(d.boss,b.action);
    else if(d.boss>=35)mondayAttack(d.boss,b.action);
    else if(d.boss>=23)projectAttack(d.boss,b.action);
    else if(d.boss>=15)returnAttack(d.boss,b.action);
    else if(d.boss>=7)techAttack(d.boss,b.action);
    else switch(d.boss){
        case 0:
            if(d.wave%4==1)rain(4,444);
            else if(d.wave%4==2)surge(b.x,486,346);
            else if(d.wave%4==3)swipe(b.aim,81,12,101);
            else surge(b.x,385,470);
            break;
        case 1:
            if(b.action==0)swipe(b.x,118,22,126);
            if(b.action==1)rain(7,480);
            if(b.action==2)for(int j:{-1,1})shots.push_back({b.x,b.y,j*420.f,-26,-1,117,2});
            break;
        case 2:
            if(b.action==0)for(int i=0;i<4;i++){
                if(active(i)&&!p[i].guarding&&abs(p[i].x-b.aim)<132)p[i].glitch=100;
            }
            if(b.action==1){swipe(b.aim,87,18,112);swipe(1280-b.aim,71,12,104);}
            if(b.action==2)rain(5,621);
            break;
        case 3:
            if(b.action==0)surge(b.x,477,517);
            if(b.action==1){
                for(int j=-2;j<=2;j++)shots.push_back({b.x,b.y,161.f*j+.5f,-394,-1,126,4});
            }
            if(b.action==2){swipe(b.aim,116,14,137);d.windup=120;}
            break;
        case 4:
            if(b.action==0)swipe(b.aim,94,23,136);
            if(b.action==1)for(int i=0;i<4;i++)if(active(i))shots.push_back({b.x,b.y,sign(p[i].x-b.x)*570.f,0,-1,86,6});
            if(b.action==2){rain(4,570);surge(b.x,492,371);}
            break;
        case 5:
            if(b.action==0){
                for(int i=0;i<4;i++)if(active(i)){
                    float mirror=1280.f-p[i].x;burst(mirror,p[i].y-75,0x63ffe5,"KOPIE",10);
                    shots.push_back({mirror,p[i].y-45,sign(p[i].x-mirror)*530.f,0,-1,120,6});
                }
            }
            if(b.action==1){d.windup=165;rain(6,425);}
            if(b.action==2)for(int i=0;i<4;i++)if(active(i)){
                float speed=roles[p[i].k].speed+180.f;
                shots.push_back({b.x,b.y,sign(p[i].x-b.x)*speed,0,-1,143,7});
            }
            break;
        case 6:
            if(b.action==0)for(int j:{-1,1})for(int lane:{0,1})
                shots.push_back({b.x,b.y+lane*54.f-31.f,655.f*j,0,-1,72,0});
            if(b.action==1){
                b.x=b.aim;
                swipe(b.aim,112,23,133);
                surge(b.aim,486,377);
            }
            if(b.action==2){
                for(int i=0;i<4;i++)if(active(i)&&!p[i].guarding){
                    p[i].glitch=60;p[i].vx=sign(b.x-p[i].x)*519;
                }
                rain(6,615);
            }
            break;
    }
    b.cycle=0;b.action=(b.action+1+rnd(2))%3;tone(172,46,.2f);
}
void inShift(){
    auto& d=run.shift;
    if(d.windup&&--d.windup){
        if(d.boss==3){
            for(int i=0;i<4;i++)if(active(i)&&p[i].ground==0&&abs(p[i].x-run.chief.aim)<100){
                p[i].vy=-745;p[i].ground=-1;
            }
        }
        if(d.boss==5||d.boss==12||d.boss==13){
            auto& a=decks[3];float now=clamp(layout(stage)[3].x+128.f*sin((165-d.windup)*tau/164.f),1.f,1279.f-a.w);
            for(auto& f:p)if(f.ground==3)f.x+=now-a.x;
            a.x=now;
        }
    }
    if(battle()){if(d.boss==14)managerAction();else machine();}
    if(rule==Story){
        if(d.day||nightProject()||monday()||tuesday())return;
        if(d.choice==0&&frame==1)for(auto& f:p)if(f.hp)f.inv=max(f.inv,125);
        if(d.mission==0){
            if(frame%151==1)drop={300.f+int(roundKey%590),495,0,145};
        }else if(!d.boss&&frame%142==0)shots.push_back({220.f+rnd(835),-29,0,490,-1,114,2});
    }else{
        for(auto& f:p)if(f.hp){
            if(d.ability[0]&&f.cd>1&&frame%max(2,7-d.ability[0])==0)--f.cd;
            if(d.ability[1]&&f.ground>=0)f.jumps=max(f.jumps,2+min(3,d.ability[1]));
            if(d.ability[3]&&frame%320==0)f.stress=max(0,f.stress-7*min(20,d.ability[3]));
            if(d.ability[4]&&frame%320==0)f.inv=max(f.inv,25*min(10,d.ability[4]));
        }
    }
}
void advance(){
    auto& d=run.shift;
    if(rule>=PunchOut){tuesdayTick();return;}
    if(rule>=MailAll){officeTick();return;}
    if(rule>=Outing){arcadeStep();if(rule!=Marathon&&rule!=Outing)return;}
    else if(thirdShift()){shiftFrame();return;}
    if(rule>=Zombie&&rule<Outing)extraStep();
    if(stories())sideQuest();
    if(secretRoom())return;
    if(rebellion())returnTick();
    if(tuesday())loopTick();
    if(monday())mondayStoryTick();
    if(nightProject())nightPulse();
    if(d.day)dayStep();
    if(battle()||rule==Story)inShift();
    if(rule==Heist||(escort()&&!deliveryRoom()))pass();
    if(rule==Football)ball();
    if(terminals()){
        target();
        if(d.lock)--d.lock;
        if(d.fuse)--d.fuse;
    }
    if(rule==Chair&&frame%60==0&&active(d.leader))++run.stats[d.leader].points;
    if(rule==Roulette){
        if(frame==1)d.effect=roundKey%5;
        if(frame%1800==0&&frame<limit){
            d.effect=(d.effect+1+rnd(4))%5;
            for(int i=0;i<4;i++)if(p[i].mode){
                p[i].k=d.switched[i]=(p[i].k+1+rnd(castSize-1))%castSize;
                p[i].move=p[i].attack=p[i].charge=0;
                burst(p[i].x,p[i].y-56,roles[p[i].k].color,roles[p[i].k].name,12);
            }
            shots.clear();tone(370,1400,.18f);
        }
        for(auto& f:p)if(f.hp){
            if(d.effect==1&&f.ground<0)f.vy-=11;
            if(d.effect==2&&frame%90==1)f.super=100;
        }
    }
    if(rule==Sandbox&&d.custom.finals)for(auto& f:p)if(f.hp)f.super=100;
    if(rule==Combo){
        for(int i=0;i<4;i++){
            int& meter=d.meter[side(i)];
            meter=min(100,meter+13*(run.stats[i].hits-d.oldHits[i]));
            d.oldHits[i]=run.stats[i].hits;
        }
    }
}
void chase(int i,Keys& k,float x,float y,bool attack){
    auto& f=p[i];float dx=x-f.x,dy=y-f.y;
    if(f.x<191||f.x>1089||f.y>536)return;
    k={};
    if(abs(dx)>(battle()?46:16)||dx*f.face<0)k.move=sign(dx);
    if(dy<(battle()&&!secretRoom()?-113:-57)&&abs(dx)<280&&f.vy>=-86&&f.jumps)k.jump=true;
    if(dy>65&&f.ground>0&&abs(dx)<145){k.jump=k.guard=true;k.move=0;}
    if(attack&&abs(dx)<88&&abs(dy)<(battle()&&!secretRoom()?117:77)&&!f.cd&&!f.attack){
        k.hit=true;
        if(f.super==100&&abs(dx)<72){k.hit=false;k.special=true;}
    }
    if(battle()&&!secretRoom()&&f.ground>=0){
        auto& b=run.chief;
        int left=(b.phase?112:139)-b.cycle;
        // React to the public warning. Jump over ground stamps, block mail and outages.
        if(left>=0&&left<=14){
            int id=run.shift.boss;
            bool stamp=(id==2||id==6)?b.action==1:id==3?b.action==2:b.action==0;
            if(stamp&&abs(f.x-b.aim)<115){k={};k.jump=true;}
            else if(!stamp&&!f.attack&&f.block<58){k={};k.guard=true;}
        }
        for(const auto& shot:shots)if(shot.owner<0&&abs(shot.x-f.x)<93&&abs(shot.y-f.y+47)<75&&f.block<65&&!f.attack){
            k={};k.guard=true;break;
        }
    }
}
void inputs(Keys* keys){
    if(rule<Cup)return;
    if(rule==DeskGames){sportControls(keys);return;}
    auto& d=run.shift;
    for(int i=0;i<4;i++)if(active(i)){
        auto& k=keys[i];auto& f=p[i];
        if(rule>=PunchOut){tuesdayInput(i,k);continue;}
        if(rule>=MailAll){officeInput(i,k);continue;}
        if(rule>=Outing){arcadeInput(i,k);if(rule!=Outing&&rule!=Marathon)continue;}
        else if(thirdShift()){modernInput(i,k);continue;}
        if(rule>=Zombie)extraInput(i,k);
        if(stories()&&investigate(i,k))continue;
        if(d.day&&f.mode==3&&!d.boss&&!terminals()){
            chase(i,k,d.room.index==10?1020.f:339.f+i*192,535,false);continue;
        }
        if(nightProject()){
            if(f.mode!=3&&d.field.cycle&&d.room.outcome==4)std::swap(k.hit,k.special);
            if(f.mode==3&&d.field.cycle&&d.room.outcome==5){k={};k.guard=true;continue;}
            if(f.mode==3&&d.field.cycle&&d.room.outcome==6&&drop.id>=0){chase(i,k,drop.x,535,false);continue;}
        }
        if(rebellion()&&reflecting()&&f.mode==3){
            // Stay close enough to punish the shield drop; do not burn the guard
            // meter on the far side of the arena.
            chase(i,k,run.chief.x,run.chief.y+45,false);
            if(abs(f.x-run.chief.x)<82&&f.ground>=0&&f.block<58){k={};k.guard=true;}
            continue;
        }
        if(f.mode==3){
            if(battle())chase(i,k,run.chief.x,run.chief.y+45,true);
            if(terminals()){
                chase(i,k,run.tx,run.ty+48,true);
                if(rule==Mole&&i!=d.hidden&&d.charge>=2&&d.fuse&&active(d.hidden)){
                    chase(i,k,p[d.hidden].x,p[d.hidden].y,false);
                    if(abs(p[d.hidden].x-f.x)<83&&abs(p[d.hidden].y-f.y)<92)k.guard=k.heavy=true;
                }
            }
            if(rule==Heist||escort()){
                if(d.owner==i)chase(i,k,gate(deliverySide()),535,false);
                else if(d.owner<0)chase(i,k,d.x,d.y+45,false);
                else if(side(d.owner)!=side(i))chase(i,k,p[d.owner].x,p[d.owner].y,true);
            }
            if(rule==Football){
                float dir=side(i)?-1.f:1.f;
                float behind=d.x-dir*47-f.x;
                chase(i,k,d.x-dir*47,d.y+44,false);
                if(abs(behind)<55&&abs(f.y-d.y-47)<66){k.move=int(dir);k.hit=true;}
            }
            if(rule==Combo&&d.meter[side(i)]==100)k.guard=k.heavy=true;
        }
        if(k.guard&&k.heavy&&!k.jump&&!k.hit&&!k.special&&rule==Combo&&d.meter[side(i)]==100&&!f.stun){
            d.meter[side(i)]=0;
            for(int j=0;j<4;j++)if(active(j)){
                if(side(i)==side(j)){p[j].inv=max(21,p[j].inv);p[j].super=min(100,p[j].super+30);}
                else if(abs(f.x-p[j].x)<520)hit(j,sign(p[j].x-f.x),24,125,true,i);
            }
            burst(f.x,f.y-87,gold,"DOPPELSCHICHT!",35);k={};
        }
        if(k.guard&&k.heavy&&!k.jump&&!k.hit&&!k.special&&rule==Mole&&!d.lock&&!f.stun&&i!=d.hidden){
            int nearest=-1;float best=124;
            for(int j=0;j<4;j++)if(active(j)&&j!=i){
                float distance=abs(p[j].x-f.x)+abs(p[j].y-f.y);
                if(distance<best){nearest=j;best=distance;}
            }
            if(nearest==d.hidden){d.last=i;d.lock=90;}
            else if(nearest>=0){d.lock=90;run.count=max(0,run.count-1);burst(f.x,f.y-70,red,"FEHLALARM!");}
            k={};
        }
    }
}
int compareTeams(){
    auto& d=run.shift;
    if(d.score[0]==d.score[1])return -1;
    return firstSeat(d.score[1]>d.score[0]);
}
int topScorer(){
    int result=-1,score=-100000;
    for(int i=0;i<4;i++)if(p[i].mode){
        if(run.stats[i].points>score){result=i;score=run.stats[i].points;}
        else if(run.stats[i].points==score)result=-1;
    }
    return result;
}
// Returns true once, before desk::finish seals the result.
bool done(){
    if(rule>=PunchOut)return tuesdayEnd();
    if(rule>=MailAll)return officeEnd();
    if(rule>=Outing)return arcadeDone();
    if(thirdShift())return shiftDone();
    if(rule>=Zombie)return doneExtra();
    auto& d=run.shift;
    if(d.day){
        bool win=d.room.index==12&&!run.chief.health;
        if(!win&&frame<limit&&living())return false;
        run.passed=win;winner=win?firstSeat():-1;
        return true;
    }
    if(coop(rule)){
        bool won=battle()?run.chief.health==0:run.count>=storyTargets();
        if(!won&&living()&&frame<limit)return false;
        run.passed=won;
        winner=won?firstSeat():-1;
        if(won){
            auto& s=file();s.dirty=true;
            if(rule==Night)s.wave=min(9999,d.wave+1);
            else if(tuesday())tuesdaySave();
            else if(monday())mondaySave();
            else if(nightProject())projectSaved();
            else if(rebellion())saveThird();
            else if(blackout())saveStory();
            else{
                s.mission=min(10,d.mission+1);
                if(d.mission<10&&d.choice==0)++s.signatures;
                d.signatures=s.signatures;
            }
        }
    }else if(rule==Cup){
        if(living()>=2&&frame<limit)return false;
        int a=d.seats[0],b=d.seats[1];
        auto rank=[](int j){return std::tuple(p[j].hp,-p[j].stress,run.stats[j].hits);};
        winner=rank(a)==rank(b)?-1:rank(a)>rank(b)?a:b;
        if(winner>=0){
            auto& s=file();auto& bracket=s.cup;
            int id=bracket.entrant(winner==b);
            bracket.field[bracket.size+bracket.played]=id;
            ++bracket.played;s.dirty=true;
            d.charge=bracket.complete();
        }
    }else if(rule==Mole){
        if(d.last<0&&run.count<8&&frame<limit&&d.charge<4)return false;
        winner=d.last>=0||run.count>=8?firstSeat(0):d.hidden;
    }else if(rule==Football||rule==Heist){
        if(frame<limit&&max(d.score[0],d.score[1])<5)return false;
        winner=compareTeams();
    }else if(rule==Combo){
        int lives[2]{},stress[2]{};
        for(int i=0;i<4;i++){lives[side(i)]+=p[i].hp;if(p[i].hp)stress[side(i)]+=p[i].stress;}
        if(lives[0]&&lives[1]&&frame<limit)return false;
        auto a=std::pair(lives[0],-stress[0]),b=std::pair(lives[1],-stress[1]);
        winner=a==b?-1:firstSeat(a<b,true);
    }else if(rule==Sandbox){
        if(!d.custom.infinite){
            if(living()>=2&&frame<limit)return false;
            for(int i=0;i<4;i++)run.stats[i].points=p[i].hp;
            winner=topScorer();return true;
        }
        if(frame<limit)return false;
        for(int i=0;i<4;i++)run.stats[i].points=run.stats[i].kos-run.stats[i].falls;
        winner=topScorer();
    }else{
        if(frame<limit)return false;
        winner=topScorer();
    }
    return true;
}
}

namespace modi {
// Drawing state only. The bracket, input devices and campaign saves stay on the host.
template<class Writer> void write(Writer& w,const Progress& a,int recipient=-1){
    auto& d=a.shift;
    for(int q:d.team)w.byte(q);
    w.byte(d.leader);w.byte(recipient>0&&recipient!=d.hidden&&hiddenRole(rule)&&scene!=Result?4:d.hidden);w.word(d.wave);w.byte(d.mission);w.byte(d.boss);
    for(int q:d.score)w.word(q);
    for(int q:d.meter)w.byte(q);
    w.byte(d.owner+1);w.byte(d.lock);w.byte(d.windup);w.byte(d.charge);w.byte(d.fuse);w.byte(d.roundSize);
    w.byte(d.last+1);w.byte(d.choice);w.byte(d.signatures);w.byte(d.effect);
    w.point(d.x);w.point(d.y);
    auto& v=d.custom;
    w.byte(v.scale);w.byte(v.tempo);w.byte(v.damage);w.byte(v.infinite);w.byte(v.finals);
    w.number(d.invoice);w.byte(d.nextGen);w.byte(d.third);w.byte(d.sixth?3:d.fifth?2:d.fourth);w.byte(d.day);
    bool modern=rule>=Outing||d.fourth||d.fifth||d.sixth||d.day;w.byte(modern);
    if(modern){
        const auto& s=d.room;
        for(auto ptr:{s.cash,s.level,s.tools,s.disabled,s.cool,s.tail})for(int j=0;j<4;j++)w.word(ptr[j]);
        for(int q:s.sector)w.number(q);
        w.word(s.pace);w.byte(s.index);w.byte(s.outcome);
        w.word(s.map.blue);w.word(s.map.red);w.word(s.map.rounds);w.byte(s.map.target);
    }
    bool extra=rule>=Zombie||d.nextGen||d.third||modern;
    w.byte(extra);
    if(!extra)return;
    const auto& g=d.field;
    w.byte(g.rival+1);w.word(g.value);w.word(g.cycle);w.byte(g.token);w.byte(g.remaining);
    w.byte(g.boost);w.word(g.deadline);
    for(int q:g.marker)w.byte(q);
    for(int q:g.power)w.byte(q);
    for(int q:g.timer)w.word(q);
    for(int q:g.lap)w.byte(q);
    if(d.third||d.fourth){w.number(g.signs);w.number(g.jobs);w.number(g.secrets);}
    else{w.word(g.signs);w.word(g.jobs);w.word(g.secrets);}
    w.word(g.inside);
    w.byte(g.task);w.byte(g.found);
    int count=rule==Pilot?8:rule==Contract?64:rule==Weekend?32:rule==DebugTeam?16:rule==Royale||holdout()||rule==Endurance||rule==Uprising?16:rule==Forklift||rule>=Undercover?4:0;
    w.byte(count);
    for(int j=0;j<count;j++){
        const auto& u=g.npc[j];
        w.word(u.hp);w.byte(u.id);w.byte(u.lock);
        w.point(u.x);w.point(u.y);w.point(u.vx);w.point(u.vy);
    }
}
template<class Reader> bool read(Reader& in,Progress& a,bool legacy=false,bool epc10=false){
    bool old=legacy||epc10;
    auto& d=a.shift;
    for(int& q:d.team)q=in.byte(1);
    d.leader=in.byte(3);d.hidden=in.byte(4);d.wave=in.word();d.mission=in.byte(legacy?14:epc10?24:59);d.boss=in.byte(legacy?14:epc10?22:56);
    for(int& q:d.score)q=in.word();
    for(int& q:d.meter)q=in.byte(100);
    d.owner=in.byte(4)-1;d.lock=in.byte();d.windup=in.byte();d.charge=in.byte();d.fuse=in.byte();d.roundSize=in.byte(old?32:64);
    d.last=in.byte(4)-1;d.choice=in.byte(1);d.signatures=in.byte(10);d.effect=in.byte(4);
    d.x=in.point();d.y=in.point();
    auto& v=d.custom;
    v.scale=in.byte(2);v.tempo=in.byte(2);v.damage=in.byte(2);v.infinite=in.byte(1);v.finals=in.byte(1);
    d.invoice=in.number();if(d.invoice<0)return false;
    d.nextGen=in.byte(1);d.third=!legacy&&in.byte(1);
    int book=old?0:in.byte(3);d.sixth=book==3;d.fifth=book==2;d.fourth=book==1;d.day=!old&&in.byte(1);
    if(d.third+d.nextGen+d.fourth+d.fifth+d.sixth+d.day>1||(d.boss>44&&!d.sixth)||(d.boss>34&&!d.fifth&&!d.sixth)||d.mission>(d.sixth?59:d.fifth?39:d.fourth?29:d.third?24:d.nextGen?14:10))return false;
    bool modern=!old&&in.byte(1);
    if(modern){
        auto& s=d.room;
        for(auto ptr:{s.cash,s.level,s.tools,s.disabled,s.cool,s.tail})for(int j=0;j<4;j++)ptr[j]=in.word();
        for(int& q:s.sector){q=in.number();if(q<-9000||q>65535)return false;}
        s.pace=in.word();s.index=in.byte(63);s.outcome=in.byte(63);
        s.map.blue=in.word();s.map.red=in.word();s.map.rounds=in.word();s.map.target=in.byte(8);
        if(s.map.blue>511||s.map.red>511||(s.map.blue&s.map.red))return false;
    }
    if(in.byte(1)){
        auto& g=d.field;
        g.rival=in.byte(legacy?16:epc10?32:64)-1;g.value=in.word();g.cycle=in.word();g.token=in.byte();g.remaining=in.byte(legacy?16:epc10?32:64);
        g.boost=in.byte(4);g.deadline=in.word();
        for(int& q:g.marker)q=in.byte();
        for(int& q:g.power)q=in.byte(legacy?4:255);
        for(int& q:g.timer)q=in.word();
        for(int& q:g.lap)q=in.byte(legacy?3:255);
        if(d.third||d.fourth){
            // Chapter bitmaps exceed the generic numeric limit starting at chapter 27.
            // Read the same two little-endian words, then validate the exact story length.
            for(int* mask:{&g.signs,&g.jobs,&g.secrets}){
                int lo=in.word(),hi=in.word();
                if(hi>=(1<<(d.fourth?14:9)))return false;
                *mask=lo|(hi<<16);
            }
        }else{g.signs=in.word();g.jobs=in.word();g.secrets=in.word();}
        g.inside=in.word();
        g.task=in.byte(1);g.found=in.byte(1);
        int count=in.byte(legacy?16:epc10?32:64);
        for(int j=0;j<count;j++){
            auto& u=g.npc[j];
            u.hp=in.word();u.id=in.byte(castSize-1);u.lock=in.byte();
            u.x=in.point();u.y=in.point();u.vx=in.point();u.vy=in.point();
        }
        if(g.inside>600||(!modern&&(g.cycle>1000||g.value>10800)))return false;
    }
    return in.ok&&d.wave<=9999;
}
}
