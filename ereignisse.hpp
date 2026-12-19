#pragma once
// Observation only. A missile keeps its launch identity even across the next action.
namespace desk {
enum Move {None, Punch, Heavy, Throw, Skill, Ultimate, Rescue, Object};
enum Effect {Start, Landed, Blocked, Broken, Lost, Jumped, Land};
struct Event {
    int round,tick,actor,target,side,other,projectile;
    unsigned serial;
    Move move;
    Effect effect;
    bool back,guarded,eliminated;
    int damage=0;
};
void (*listener)(const Event&)=nullptr;
void (*audit)(const Event&)=nullptr;
void (*learner)(const Event&)=nullptr;
struct Line {
    int starts=0,specials=0,breaks=0,tumbles=0,given=0,received=0,best=0,series=0,lastHit=-100;
    int life=0,rest=0,streak=0,counters=0,blocks=0,hit=0;
    int recent[4]{},reply[4]{},stress[60]{},head=0;
    int masks[4]{},returns[4]{};
    unsigned serial=0;
    Move move=None;
    bool over=false,hot=false,entry=false,tech=false,master=false;
    int awards[6]{};
    int signal=0,when=-100;
};
struct Sheet {
    Line line[4];
    int lastOut=-1,decisive=-1,remaining=0,id=0;
    bool frozen=false,peak=false;
    Event cause[4]{};
} sheet;
inline int nextRound=0;
void reset(){
    sheet={};sheet.id=nextRound=nextRound==99999999?1:nextRound+1;
    sheet.remaining=living();
}
Event make(int a,int v,Effect type,const Missile* m=nullptr){
    int op=m?m->origin:a<0?None:sheet.line[a].move;
    int k=m?m->kind:-1;
    return {sheet.id,frame,a,v,a<0?-1:team(a),v<0?-1:team(v),k,
        m?m->serial:a<0?0:sheet.line[a].serial,Move(op),type,
        m&&((k==0&&m->life<=36)||((k==8||k==9)&&m->life<=23)),v>=0&&p[v].guarding,false};
}
void observe(Event e){if(listener)listener(e);if(audit)audit(e);if(learner)learner(e);}
void start(int i,Move move){
    Line& s=sheet.line[i];
    if(move>=Punch&&move<=Ultimate){++s.starts;s.specials+=move==Skill||move==Ultimate;}
    s.move=move;int n=++s.serial%4;
    s.masks[n]=s.returns[n]=0;
    if(move!=Rescue&&move!=Object)s.rest=0;
    observe(make(i,-1,Start));
}
void contact(Event e){
    int i=e.actor,j=e.target;
    Line& b=sheet.line[j];
    observe(e);
    if(e.effect==Blocked){
        if(i>=0){
            ++b.blocks;b.reply[i]=frame+45;
            if(++b.streak>=5&&p[j].k==1)b.master=true;
        }
        b.signal=2;b.when=frame;return;
    }
    if(e.effect==Broken){++b.breaks;b.signal=6;b.when=frame;return;}
    b.streak=0;b.received+=e.damage;
    if(i<0)return;
    Line& a=sheet.line[i];int k=p[i].k;
    bool counter=a.reply[j]>=frame&&a.reply[j]>0;
    if(counter){++a.counters;a.reply[j]=0;}
    b.recent[i]=frame;
    int group=0;for(int at:b.recent)group+=at&&frame-at<=120;
    if(group>=3)radio::joke(radio::Crowd);
    int cue=e.move==Ultimate?7:counter?5:e.move==Throw?4:e.move==Heavy?3:1;
    b.signal=b.when==frame?max(b.signal,cue):cue;b.when=frame;
    ++a.hit;a.given+=e.damage;
    a.series=frame-a.lastHit<75?a.series+1:1;a.lastHit=frame;
    a.best=max(a.best,a.series);
    if(e.move==Punch)a.entry=true;
    if(e.move!=Skill||!e.serial||a.serial-e.serial>=4)return;
    int n=e.serial%4;
    a.tech=true;
    a.masks[n]|=1<<j;
    int count=std::popcount(unsigned(a.masks[n]));
    if(e.back&&e.projectile>=8)a.returns[n]|=1<<(e.projectile-8);
    switch(k){
        case 0:case 5:a.master|=count>=3;break;
        case 3:case 7:case 8:a.master|=count>=2;break;
        case 6:a.master|=p[j].ground<0;break;
        case 9:a.master|=counter;break;
        case 10:a.master|=a.returns[n]==3;break;
        case 11:case 12:case 15:case 18:case 19:a.master|=count>=2;break;
        case 13:case 16:a.master|=counter;break;
        case 14:case 20:a.master|=p[j].ground<0;break;
        case 17:a.master|=p[j].stress>=100;break;
        case 21:case 23:case 25:case 26:case 27:case 32:a.master|=count>=2;break;
        case 22:case 24:case 29:a.master|=counter;break;
        case 28:case 30:a.master|=p[j].ground<0;break;
        case 31:a.master|=p[j].stress>=100;break;
        default:if(k>=33)a.master|=count>=2;break;
    }
}
void lost(int i){
    auto& f=p[i];int a=f.credit?f.last:-1;
    auto& b=sheet.line[i];auto e=sheet.cause[i];
    if(a<0||e.actor!=a)e=make(a,i,Lost);
    e.effect=Lost;e.tick=frame;e.eliminated=f.hp==0;
    if(a>=0)if(int rank=gift(p[a],3))p[a].super=min(100,p[a].super+8+rank*2);
    observe(e);
    for(auto& line:sheet.line)line.reply[i]=0;
    if(a>=0&&p[a].k==2&&e.move==Skill&&e.projectile==0&&e.back)sheet.line[a].master=true;
    b.life=b.rest=b.streak=b.head=0;
    std::fill_n(b.reply,4,0);std::fill_n(b.recent,4,0);
    if(a<0){++b.tumbles;radio::joke(radio::Accident);}
    if(e.eliminated){
        if(!radio::first){radio::first=true;radio::joke(radio::Out);}
        sheet.decisive=sheet.lastOut==frame?-1:a;
        sheet.lastOut=frame;
    }
}
void sample(){
    if(sheet.remaining>=3&&living()==2)radio::joke(radio::Pair);
    sheet.remaining=living();
    bool last=true;
    for(int i=0;i<4;i++)if(active(i)){
        auto& f=p[i];auto& l=sheet.line[i];auto& a=l.awards;
        last&=f.hp==1;
        a[5]=max(a[5],++l.life);
        if(!f.stun&&!f.attack&&!f.charge&&!f.roll)a[2]=max(a[2],++l.rest);
        if(!l.hot&&f.stress>=200){l.hot=true;radio::joke(radio::Stress);}
        l.over|=f.stress>150;
        l.stress[l.head++%60]=f.stress;
        if(l.head>=60&&f.stress>a[1])a[1]=max(a[1],*std::min_element(l.stress,l.stress+60));
    }
    sheet.peak|=timed()?limit-frame<=900:rule==Chief?run.chief.phase!=0:
        rule==Survival?p[0].hp==1:rule!=Practice&&last&&living()>=2;
}
bool won(int i){
    return winner>=0&&p[i].mode&&team(i)==team(winner);
}
void finish(){
    sheet.frozen=true;
    if(sheet.lastOut!=frame||winner<0||sheet.decisive!=winner||opt.rule!=Classic)sheet.decisive=-1;
    for(int i=0;i<4;i++){
        auto& a=sheet.line[i];auto& v=a.awards;
        v[0]=won(i)?1:0;v[3]=run.stats[i].kos;v[4]=a.counters;
        if(p[i].k==4)a.master=won(i)&&a.over;
    }
}
}

namespace council {
bool accept(int i,int round,int action,int what){
    if(!eligible(i)||round!=desk::sheet.id||action<=panel.action[i]||action>99999999||what<1||what>7)return false;
    panel.action[i]=action;
    if(what>5){
        if(frame<panel.voteAt[i])return false;
        int n=panel.votes[i];
        panel.votes[i]=what==7?n%6+1:n<=1?6:n-1;
        panel.voteAt[i]=frame+12;return true;
    }
    if(frame<panel.next[i]||frame<panel.group)return false;
    panel.next[i]=frame+180;panel.group=frame+65;panel.end=frame+108;panel.who=i;panel.kind=what;
    return true;
}
int leaders(){
    int tally[7]{},high=0,mask=0;
    for(int v:panel.votes)if(v)high=max(high,++tally[v]);
    for(int j=1;j<=6;j++)if(high&&tally[j]==high)mask|=1<<(j-1);
    return mask;
}
}
