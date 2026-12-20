#pragma once
#include "modisport150.hpp"
// Only the host simulates the bracket. Seats coach alternating pools of entrants.
// Snapshots expose live entrants, wins and the champion, never private input.
struct CupRoster{
    int role[100]{},seat[100]{},count=100;
} roster;
struct TracePoint{float x,y;};
TracePoint mondayPath[4][600]{};
void tuesdaySetup(int* ids,int n){
    auto& d=run.shift;auto& s=d.room;
    limit=4200;d.leader=ids[0];d.x=640;d.y=490;
    s.index=roundKey%3;
    if(rule==MondayLoop)limit=7200;
    if(rule==RalfLab||rule==LivingArena)limit=6300;
    if(rule==LastDay||rule==TechCall)d.field.value=3;
    if(rule==DeskGames){
        s.index=sportPick<0?int(roundKey%12):clamp(sportPick,0,11);
        s.outcome=sportPick<0;limit=s.outcome?4800:1800;
        sportReset();
    }
    if(rule==MassCup){
        roster={};limit=7*480;
        for(int j=0;j<100;j++){
            roster.role[j]=(j*37+roundKey%100)%100;
            roster.seat[j]=ids[j%n];++s.cash[ids[j%n]];
        }
        d.field.value=100;
    }
}
void rosterRound(){
    auto& d=run.shift;auto& s=d.room;int kept=0;
    auto rank=[&](int j){
        auto& a=roles[roster.role[j]];
        int tactic=s.tools[roster.seat[j]]%3;
        return int(scramble(roundKey^unsigned(j+101*s.index))%90)+a.speed/10+a.weight/4
            +min(40,s.level[roster.seat[j]]*6)+(tactic==(roster.role[j]+s.index)%3?17:0);
    };
    int duels=roster.count==100?36:roster.count/2;
    std::fill_n(s.cash,4,0);
    for(int j=0;j<roster.count;){
        int best=j++;
        if(best<duels*2){
            if(rank(j)>rank(best))best=j;
            ++j;++run.stats[roster.seat[best]].points;
        }
        roster.role[kept]=roster.role[best];roster.seat[kept]=roster.seat[best];
        ++s.cash[roster.seat[best]];++kept;
    }
    ++s.index;roster.count=d.field.value=kept;
    d.field.token=roster.role[0];d.leader=roster.seat[0];
    std::fill_n(s.level,4,0);
}
float coffeeHeight(){return 540-218*(.5f-.5f*cos(max(0,frame)*.005f));}
int stackCursor(int i){return int(72*sin((frame+i*47)*(.039f+.002f*min(run.stats[i].points,10))));}
bool inspection(){return (frame+80)%360>=275;}
int nextPost(int i){
    auto& d=run.shift;auto& s=d.room;
    switch(rule){
        case PunchOut:return min(3,s.level[i]);
        case MissingMail:return (s.index+i+s.level[i]*2)%3;
        case SalaryTalk:return s.tools[i]>=2?1:s.tools[i]?2:0;
        case LastDay:return run.count%3;
        case TrafficRush:return (s.level[i]+i)%2?2:0;
        case MondayLoop:return ((max(1,frame)-1)%3600/240+i)%3;
        case MassCup:return (s.index+i+s.level[i])%3;
        default:return s.index%3;
    }
}
float postTarget(int i){
    auto& s=run.shift.room;
    if(rule==Evacuate)return s.tools[i]?982:293;
    if(rule==PunchOut&&s.level[i]>=3)return 215;
    return mondayDesk(nextPost(i));
}
int mailNumber(int i){return 101+(run.shift.room.level[i]*7+i*13)%70;}
void tuesdayInput(int i,Keys& k){
    auto& d=run.shift;auto& s=d.room;auto& f=p[i];
    if(rule==DeskGames){sportsInput(i,k);return;}
    if(rule==LivingArena||rule==RalfLab)return;
    float x=postTarget(i);auto& cd=s.cool[i];
    if(f.mode==3){
        if(rule==CoffeeFloor){
            auto& ledge=decks[1+(frame/440+i)%3];chase(i,k,ledge.x+ledge.w*.5f,ledge.y,true);
            if(f.y>coffeeHeight()&&f.jumps&&f.vy>=0)k.jump=true;
        }else if(rule==Promotion){
            if(d.owner!=i)chase(i,k,d.x,d.y+45,true);
        }else if(rule==LunchFight)k.hit=true;
        else if(rule==BossWatch){
            chase(i,k,640,535,false);k.guard=inspection();k.hit=!k.guard;
        }else if(rule==StackShift){
            chase(i,k,640,535,false);k.hit=abs(s.sector[i]-stackCursor(i))<7;
        }else{
            chase(i,k,x,535,rule==SocketWar);
            if(arrived(i,x)&&rule!=SocketWar&&rule!=MondayLoop&&rule!=TrafficRush)k.hit=true;
            if(rule==TrafficRush&&abs(spotlight()-f.x)<103&&f.ground==0)k.jump=true;
        }
    }
    if(f.stun||cd)return;
    if(rule==BossWatch&&k.hit&&!inspection()){
        scoreMonday(i,1,"FLEISS");cd=33;return;
    }
    if(rule==LunchFight&&k.hit){
        shots.push_back({f.x,f.y-43,586.f*f.face,-35,i,106,2});cd=39;
        return;
    }
    if(rule==StackShift){
        if(!k.hit)s.tail[i]=0;
        if(!k.hit||s.tail[i])return;
        int pos=stackCursor(i),offset=abs(s.sector[i]-pos);
        s.tail[i]=1;cd=14;
        if(offset<40){
            scoreMonday(i,1,offset<6?"PERFEKT":"GESTAPELT");
            s.sector[i]=(s.sector[i]+pos)/2;
        }else{s.sector[i]=0;scoreMonday(i,-2,"KIPPT!");}
        return;
    }
    if(rule==MissingMail&&k.hit&&!arrived(i,x)){
        for(int j=0;j<3;j++)if(arrived(i,mondayDesk(j))){cd=50;scoreMonday(i,-1,"FALSCHE NUMMER");}
        return;
    }
    if(!k.hit||!arrived(i,x))return;
    switch(rule){
        case PunchOut:
            cd=27;scoreMonday(i,1,s.level[i]==3?"FREI!":"ERLEDIGT");++s.level[i];break;
        case PrinterExam:case SpyCouncil:case TechCall:
            if(d.lock)return;
            d.lock=31;s.index=(s.index+1+int(scramble(roundKey+frame)%2))%3;
            ++d.score[rule==SpyCouncil&&d.hidden==i];
            ++run.count;s.pace=0;scoreMonday(i,1,rule==PrinterExam?"REPARIERT":rule==SpyCouncil?"BEARBEITET":"GEKÜHLT");break;
        case MissingMail:cd=30;++s.level[i];scoreMonday(i,1,"GEFUNDEN");break;
        case SalaryTalk:cd=28;if(++s.tools[i]>=3){s.tools[i]=0;scoreMonday(i,1,"+100 €");}break;
        case Evacuate:
            cd=28;
            if(s.tools[i]){s.tools[i]=0;++run.count;scoreMonday(i,1,"GERETTET");}
            else s.tools[i]=1;
            break;
        case MassCup:
            cd=38;++s.level[i];s.tools[i]=nextPost(i);burst(x,431,gold,"TRAINING",5);break;
        case LastDay:
            if(d.lock)return;
            d.lock=21;++run.count;s.pace=0;scoreMonday(i,1,"ERLEDIGT");break;
    }
}
void tuesdayTick(){
    auto& d=run.shift;auto& w=d.field;auto& s=d.room;
    if(d.lock)--d.lock;
    for(int& cd:s.cool)if(cd)--cd;
    if(rule==DeskGames){sportsTick();return;}
    if(rule==MassCup&&frame>0&&frame%480==0)rosterRound();
    if(rule==Promotion){
        if(d.owner>=0&&(!active(d.owner)||p[d.owner].stun)){
            d.owner=-1;d.lock=18;d.x=clamp(d.x,275.f,1005.f);d.y=488;
        }
        if(!d.lock&&d.owner<0)d.owner=claimant(d.x,d.y,58,72);
        if(d.owner>=0){
            d.x=p[d.owner].x;d.y=p[d.owner].y-76;
            if(++s.pace>=60){s.pace=0;++run.stats[d.owner].points;}
        }
    }
    if(rule==SocketWar&&frame%60==0){
        int sideMask=0;
        for(int i=0;i<4;i++)if(arrived(i,postTarget(i)))sideMask|=1<<d.team[i];
        if(sideMask==1||sideMask==2)++d.score[sideMask-1];
        if(frame%480==0)s.index=(s.index+1)%3;
    }
    if((rule==TechCall||rule==LastDay)&&++s.pace>(rule==TechCall?365:305)){
        s.pace=0;if(w.value)--w.value;
        burst(640,353,red,rule==TechCall?"HITZESCHADEN":"BESCHWERDE",9);
    }
    if(rule==RalfLab){
        s.index=frame/900%5;
        if(s.index==4&&frame%93==0)drop={640,315,frame/93%8,135};
    }
    for(int i=0;i<4;i++)if(p[i].mode){
        auto& f=p[i];auto& points=run.stats[i].points;
        if(rule==MondayLoop&&frame>0){
            int slotId=((frame-1)%3600)/6;
            if(frame<=3600){
                mondayPath[i][slotId]={f.x,f.y};
                if(frame==1){w.npc[i].vx=f.x;w.npc[i].vy=f.y;}
            }else{
                auto& u=w.npc[i];
                u.x=mondayPath[i][slotId].x;u.y=mondayPath[i][slotId].y;u.hp=1;
                if(frame==3601){
                    s.cash[i]=points;points=0;s.cool[i]=0;
                    f.x=u.vx;f.y=u.vy;f.stun=f.wait=f.stress=f.attack=f.cd=0;f.vx=f.vy=0;
                    if(i==d.leader){shots.clear();drop={};}
                }
            }
        }
        if(!active(i))continue;
        if(rule==MondayLoop&&arrived(i,postTarget(i))&&!s.cool[i]){
            s.cool[i]=55;++points;
        }
        if(rule==SocketWar&&arrived(i,postTarget(i))&&frame%60==0)++points;
        if(rule==CoffeeFloor){
            if(f.y<coffeeHeight()&&frame%30==0)++points;
            if(f.y>coffeeHeight()&&!s.cool[i]){hit(i,sign(640-f.x),9,90,true);s.cool[i]=42;}
        }
        if(rule==LunchFight)points=run.stats[i].hits;
        if(rule==BossWatch&&(frame+80)%360==315&&!f.guarding)scoreMonday(i,-5,"ERWISCHT!");
        if(rule==TrafficRush){
            if(abs(spotlight()-f.x)<69&&f.y>483&&!s.cool[i]){
                hit(i,sign(f.x-640),9,90,true);s.cool[i]=72;
            }
            if(arrived(i,postTarget(i))){++s.level[i];scoreMonday(i,1,"ETAPPE");}
        }
        if(rule==RalfLab){
            if(s.index==0&&f.ground<0)f.vy-=11;
            if(s.index==1&&f.ground<0)f.vy+=14;
            if(s.index==2)f.vx+=sign(640-f.x)*10;
            if(s.index==3&&frame%90==0)f.super=min(100,f.super+18);
        }
    }
}
constexpr int tuesdayGoals[]={4,73,8,15,12,22,12,55,9,0,4,15,15,12,0,6,0,0,0,15};
static_assert(std::size(tuesdayGoals)==RuleCount-PunchOut);
int tuesdayGoal(){return tuesdayGoals[rule-PunchOut];}
bool tuesdayEnd(){
    auto& d=run.shift;int goal=tuesdayGoal();
    if(rule==LivingArena||rule==RalfLab)return stockDone();
    if(coop(rule)){
        run.passed=run.count>=goal;
        if(!run.passed&&living()&&frame<limit&&(rule==Evacuate||d.field.value))return false;
        winner=run.passed?firstSeat():-1;return true;
    }
    if(rule==SpyCouncil){
        if(d.score[0]<goal&&d.score[1]<4&&frame<limit)return false;
        winner=d.score[0]>=goal?firstSeat(0):d.hidden;return true;
    }
    if(rule==SocketWar){
        if(max(d.score[0],d.score[1])<goal&&frame<limit)return false;
        winner=compareTeams();return true;
    }
    if(rule==MassCup){if(frame<limit)return false;winner=d.leader;return true;}
    if(rule==MondayLoop){
        if(frame<limit)return false;
        int best=-10000;winner=-1;
        for(int i=0;i<4;i++)if(p[i].mode){
            int total=run.stats[i].points+d.room.cash[i];
            if(total>best){best=total;winner=i;}else if(total==best)winner=-1;
        }
        return true;
    }
    if(frame<limit&&(!goal||std::none_of(std::begin(run.stats),std::end(run.stats),[&](Stats a){return a.points>=goal;})))return false;
    winner=topScorer();return true;
}
