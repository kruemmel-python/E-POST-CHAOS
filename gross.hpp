#pragma once
// Eight-seat simulation, 60 Hz. The authority owns stage, pickups and team scores.
namespace gross {
struct Body {
    int k=0,x=0,y=0,vx=0,vy=0,face=1,hp=3,stress=0,jumps=2,shield=0,stun=0,cd=0,attack=0,inv=0,ko=0,last=-1,charge=0;
    bool human=false;
};
constexpr int variants[]={Classic,Clocked,Teams,Collect,CaptureCoffee,Bean,SlowChaos,DeveloperWar};
bool supports(int kind){for(int id:variants)if(id==kind)return true;return false;}
int nextKind(int kind){int k=0;for(int id:variants){++k;if(id==kind)return variants[k%std::size(variants)];}return Classic;}
struct Match {
    Body seats[8]{};
    bool running=false;
    int clock=0,kind=Classic,stage=0,limit=7290,carrier=-1,lock=0,prizeX=640,prizeY=450;
    int team[8]{},score[8]{},falls[8]{},delay[8]{};
    int floors[4][3]{{116,1164,552},{206,492,410},{788,1074,410},{502,778,281}};
    unsigned winner=0;
} state;
// Only the authority stores these frames. No external RNG, sounds or stats in tick().
constexpr int rewindTicks=12;
struct SavedTick { Match before{}; Keys input[8]{}; unsigned corrected=0; };
SavedTick history[rewindTicks];
int validHistory=0;

bool uprising(){return state.kind==DeveloperWar;}
bool sided(){return uprising()||state.kind==Teams||state.kind==CaptureCoffee;}
bool points(){return !uprising()&&state.kind!=Classic&&state.kind!=Teams&&state.kind!=SlowChaos;}
bool prizes(){return state.kind==Collect||state.kind==CaptureCoffee||state.kind==Bean;}
bool slow(){return state.kind==SlowChaos&&state.clock%480>=330;}
int tally(int side){int v=0;for(int i=0;i<8;i++)if(state.team[i]==side)v+=state.score[i];return v;}
int sideMask(int side){int v=0;for(int i=0;i<8;i++)if(state.team[i]==side)v|=1<<i;return v;}
int home(int i){return state.floors[0][state.team[i]]+(state.team[i]?-44:44);}
void relocate(){
    int k=(state.clock*31+state.stage*19)%4;
    auto d=state.floors[k];state.prizeX=(d[0]+d[1])/2;state.prizeY=d[2]-39;
    state.carrier=-1;state.lock=30;
}
bool active(){return state.running;}
void human(int i,bool value){if(i>=0&&i<8&&state.seats[i].human!=value){state.seats[i].human=value;validHistory=0;}}
int x(int i){return state.seats[i].x;}
int y(int i){return state.seats[i].y;}
unsigned winnerMask(){return state.winner;}
void stop(){state=Match{};validHistory=0;}
void spawn(Body& a,int i){
    auto base=state.floors[0];
    a.x=base[0]+(base[1]-base[0])*(i+1)/9;a.y=max(100,base[2]-(i%2?150:225));a.inv=80;a.vx=a.vy=a.cd=a.stun=a.attack=a.shield=a.stress=a.charge=0;
    a.face=i<4?1:-1;a.jumps=2;a.last=-1;
}
void begin(const int rolesIn[8],const bool humans[8],int kind=Classic,int map=0,int lives=3,int seconds=120,const int* teams=nullptr){
    state=Match{};validHistory=0;state.running=true;state.kind=supports(kind)?kind:Classic;
    state.stage=clamp(map,0,arenaCount-1);state.limit=90+60*clamp(seconds,30,180);
    auto platforms=layout(state.stage);
    for(int j=0;j<4;j++){
        auto d=platforms[j];auto f=state.floors[j];
        f[0]=clamp(int(d.x),0,1140);f[1]=clamp(int(d.x+d.w),f[0]+90,1280);f[2]=clamp(int(d.y),100,600);
    }
    for(int i=0;i<8;i++){
        state.team[i]=teams&&teams[i]>=0&&teams[i]<=1?teams[i]:i%2;
        auto& a=state.seats[i];a.k=clamp(rolesIn[i],0,castSize-1);a.human=humans[i];a.hp=points()?1:clamp(lives,1,9);spawn(a,i);
    }
    if(uprising()){
        for(int i=0;i<8;i++)state.team[i]=int(i!=0);
        auto& architect=state.seats[0];
        architect.k=devId;architect.hp=min(9,architect.hp*2+1);architect.charge=100;
    }
    if(!sideMask(0)||!sideMask(1))state.team[7]=1-state.team[0];
    relocate();state.lock=0;
}
Keys ai(int i){
    auto& a=state.seats[i];int best=9999,j=i;
    for(int h=0;h<8;h++)if(i!=h&&state.seats[h].hp&&(!sided()||state.team[i]!=state.team[h])){
        int dist=abs(x(i)-x(h))+abs(y(i)-y(h));
        if(dist<best){best=dist;j=h;}
    }
    int dx=x(j)-x(i),dy=y(j)-y(i);Keys k;
    if(prizes()&&best>62){
        dx=(state.carrier==i?home(i):state.prizeX)-x(i);
        dy=(state.carrier==i?state.floors[0][2]:state.prizeY+39)-y(i);
    }
    bool edge=a.x<state.floors[0][0]+24||a.x>state.floors[0][1]-24;
    k.move=edge?sign((state.floors[0][0]+state.floors[0][1])/2-a.x):abs(dx)>36?sign(dx):0;
    k.jump=(edge||dy< -74)&&a.vy>=0&&a.jumps>0;
    k.hit=best<103;k.special=best<(uprising()&&i==0?218:162)&&a.charge>=50;
    k.guard=!edge&&best<90&&(state.clock+i*31)%89<11;
    k.heavy=best<78&&(state.clock+i*23)%74<29;
    return k;
}
void tick(const Keys input[8]){
    if(!active()||state.winner)return;
    ++state.clock;
    if(state.clock<90)return;
    if(slow()&&state.clock%2&&state.clock<state.limit){
        for(int i=0;i<8;i++)state.delay[i]=(input[i].jump?1:0)|(input[i].hit?2:0)|(input[i].special?4:0);
        return;
    }
    Keys key[8]{};
    for(int i=0;i<8;i++)key[i]=state.seats[i].human?input[i]:ai(i);
    for(int i=0;i<8;i++){
        auto& a=state.seats[i];auto& k=key[i];if(!a.hp)continue;
        if(uprising()&&i==0&&state.clock%10==0)a.charge=min(100,a.charge+1);
        if(a.human){k.jump|=state.delay[i]&1;k.hit|=bool(state.delay[i]&2);k.special|=bool(state.delay[i]&4);}
        state.delay[i]=0;
        for(int* timer:{&a.inv,&a.cd,&a.attack,&a.stun})if(*timer)--*timer;
        a.shield=k.guard&&!a.stun&&!a.attack&&a.shield<42?a.shield+1:0;
        if(!a.stun){
            if(k.move)a.face=k.move>0?1:-1;
            a.vx=(a.vx*2+(a.shield?0:clamp(k.move,-1,1)*(roles[a.k].speed/56+1)))/3;
            if(k.jump&&a.jumps){a.vy=-19;--a.jumps;}
            if((k.hit||k.heavy||k.special)&&!a.cd&&!a.shield){
                bool special=k.special&&a.charge>=50;
                a.attack=special?26:k.heavy?19:11;a.cd=a.attack+10;
                if(special)a.charge-=50;
            }
        }
        int old=a.y;a.x+=a.vx;a.y+=(a.vy=min(24,a.vy+1));
        for(auto& d:state.floors)if(a.vy>=0&&a.x>=d[0]&&a.x<=d[1]&&old<=d[2]&&a.y>=d[2]){
            a.y=d[2];a.vy=0;a.jumps=2;
        }
    }
    auto sampled=state;
    for(int j=0;j<8;j++){
        auto& b=state.seats[j];if(!b.hp||b.inv)continue;
        for(int i=0;i<8;i++){
            auto& a=sampled.seats[i];
            if(i==j||(sided()&&state.team[i]==state.team[j])||!a.hp||a.stun||(a.attack!=23&&a.attack!=16&&a.attack!=8))continue;
            bool special=a.attack==23;int dx=b.x-a.x;
            if(abs(dx)>(special?(uprising()&&i==0?232:172):95)||abs(b.y-a.y)>(special&&uprising()&&i==0?166:96)||(!special&&dx*a.face< -25))continue;
            if(b.shield){b.vx=a.face*3;continue;}
            int d=(special?25:a.attack==16?16:9)+a.k%4;
            if(uprising()){
                if(!i)d+=special?21:8;
                if(!j)d=max(2,d/2);
            }
            b.stress=min(999,b.stress+d);b.last=i;b.inv=12;b.stun=min(27,8+b.stress/11);
            b.vx=(dx?sign(dx):a.face)*min(32,(4+d/4+b.stress/10)*100/roles[b.k].weight);
            b.vy=-min(22,5+b.stress/12);
            if(uprising()&&j==0){
                b.inv=32;b.stun/=2;b.vx=b.vx*3/4;b.vy=b.vy*3/4;
                if(b.attack<20)b.attack=0;
            }else b.attack=0;
            if(state.carrier==j){state.carrier=-1;state.lock=15;state.prizeX=clamp(b.x,100,1180);state.prizeY=clamp(b.y-32,100,555);}
            state.seats[i].charge=min(100,state.seats[i].charge+22);
            b.charge=min(100,b.charge+11);break;
        }
    }
    if(state.lock>0)--state.lock;
    int living=0,last=-1,remaining=0;
    for(int i=0;i<8;i++){
        auto& a=state.seats[i];if(!a.hp)continue;
        if(a.y>720||a.x< -52||a.x>1332){
            if(a.last>=0){state.seats[a.last].ko++;if(state.kind==Clocked)state.score[a.last]++;}
            else if(state.kind==Clocked)--state.score[i];
            if(state.kind==Bean)state.score[i]=max(0,state.score[i]-1);
            if(state.carrier==i)relocate();
            ++state.falls[i];if(!points())--a.hp;spawn(a,i);
        }
        if(prizes()&&!state.lock&&state.carrier<0&&abs(a.x-state.prizeX)<46&&abs(a.y-40-state.prizeY)<58){
            if(state.kind==CaptureCoffee){state.carrier=i;state.lock=10;}
            else{
                state.score[i]+=state.kind==Bean?1:3;
                if(state.kind==Bean)a.charge=min(100,a.charge+35);
                relocate();
            }
        }
        if(state.carrier==i){
            state.prizeX=a.x;state.prizeY=a.y-66;
            if(!state.lock&&abs(a.x-home(i))<52&&abs(a.y-state.floors[0][2])<84){state.score[i]++;relocate();}
        }
        if(a.hp){last=i;++living;remaining|=1<<state.team[i];}
    }
    if(sided()){
        if((state.kind==Teams||uprising())&&(remaining==1||remaining==2)){state.winner=sideMask(remaining-1);return;}
        if(!remaining||state.clock>=state.limit||(state.kind==CaptureCoffee&&max(tally(0),tally(1))>=5)){
            int a=tally(0),b=tally(1);
            if(uprising()){
                // Compare fractions of the original stock rather than seven raw life totals.
                int soloLives=state.seats[0].hp+state.falls[0],crewLives=state.seats[1].hp+state.falls[1];
                a=state.seats[0].hp*crewLives*7;
                for(int j=1;j<8;j++)b+=state.seats[j].hp*soloLives;
            }
            if(state.kind==Teams)for(int j=0;j<8;j++){
                auto& f=state.seats[j];(state.team[j]?b:a)+=10000*f.hp+f.ko*100-f.stress;
            }
            state.winner=a==b?255:sideMask(a>b?0:1);
        }
        return;
    }
    if(living==1)state.winner=1u<<last;
    if(!living||state.clock>=state.limit){
        int best=-100000;
        for(int i=0;i<8;i++){
            auto& a=state.seats[i];int score=points()?state.score[i]:a.hp*10000+1000*a.ko-a.stress;
            if(score>best){best=score;state.winner=0;}
            if(score==best)state.winner|=1u<<i;
        }
    }
}
void rememberTick(const Keys input[8]){
    if(!active()||state.winner)return;
    auto& saved=history[state.clock%rewindTicks];saved.before=state;saved.corrected=0;
    for(int i=0;i<8;i++)saved.input[i]=input[i];
    validHistory=min(rewindTicks,validHistory+1);
    gross::tick(input);
}
// A repeated button press, stale timestamp, reconnect or match result falls
// through to the normal input path. A direction change also corrects the subsequent predicted holds.
bool rewindAction(int seat,int target,Keys action){
    if(!active()||state.winner||seat<0||seat>=8||!state.seats[seat].human||
       target<90||target>state.clock||target<=state.clock-validHistory)return false;
    auto& start=history[(target-1)%rewindTicks];
    auto& key=start.input[seat];
    if(start.before.clock!=target-1||!start.before.seats[seat].hp||(start.corrected&(1u<<seat))||key.jump||key.hit||key.special||online::pack(key)==online::pack(action))return false;
    int end=state.clock;
    start.corrected|=1u<<seat;
    Keys held=key;key=action;
    for(int t=target+1;t<=end;t++){
        auto& next=history[(t-1)%rewindTicks];auto& k=next.input[seat];
        if((next.corrected&(1u<<seat))||online::pack(k)!=online::pack(held))break;
        k.move=action.move;k.guard=action.guard;k.heavy=action.heavy;
    }
    state=start.before;
    for(int t=target;t<=end&&!state.winner;t++){
        auto& step=history[(t-1)%rewindTicks];step.before=state;
        gross::tick(step.input);
    }
    return true;
}
template<class W> void write(W& w){
    w.word(state.clock);w.byte(state.winner);
    w.byte(state.kind);w.byte(state.stage);w.word(state.limit);w.byte(state.carrier+1);w.byte(state.lock);
    w.word(state.prizeX+256);w.word(state.prizeY+636);
    for(auto& d:state.floors)for(int v:d)w.word(v);
    for(int i=0;i<8;i++){w.byte(state.team[i]);w.word(state.score[i]+32768);w.word(state.falls[i]);w.byte(state.delay[i]);}
    for(auto& a:state.seats){
        w.byte(a.k);w.byte(a.human);w.word(a.x+256);w.word(a.y+512);
        w.byte(a.vx+64);w.byte(a.vy+64);w.byte(a.face+1);w.byte(a.hp);w.word(a.stress);
        for(int v:{a.jumps,a.shield,a.stun,a.cd,a.attack,a.inv,a.last+1,a.charge})w.byte(v);
        w.word(a.ko);
    }
}
template<class R> bool read(R& in){
    Match next{};next.running=true;
    next.clock=in.word();next.winner=in.byte();
    next.kind=in.byte(RuleCount-1);next.stage=in.byte(arenaCount-1);next.limit=in.word();
    if(!supports(next.kind)||next.limit<1890||next.limit>10890||next.clock>next.limit)return false;
    // Aerial combos can carry several players beyond the nominal top margin.
    // Decode the original 16-bit wire value as signed before undoing the bias.
    auto signedHeight=[&](int bias){int v=in.word();return (v>=32768?v-65536:v)-bias;};
    next.carrier=in.byte(8)-1;next.lock=in.byte(30);next.prizeX=in.word()-256;next.prizeY=signedHeight(636);
    if(next.prizeX>1332||next.prizeY< -8258||next.prizeY>720)return false;
    for(auto& d:next.floors){
        for(int& v:d)v=in.word();
        if(d[0]+90>d[1]||d[1]>1280||d[2]<100||d[2]>600)return false;
    }
    for(int i=0;i<8;i++){
        next.team[i]=in.byte(1);next.score[i]=in.word()-32768;next.falls[i]=in.word();next.delay[i]=in.byte(7);
        if(next.falls[i]>1000||abs(next.score[i])>3000)return false;
    }
    for(auto& a:next.seats){
        a.k=in.byte(castSize-1);a.human=in.byte(1);
        a.x=in.word()-256;a.y=signedHeight(512);
        a.vx=in.byte(96,32)-64;a.vy=in.byte(88,42)-64;a.face=in.byte(2)-1;
        a.hp=in.byte(9);a.stress=in.word();a.jumps=in.byte(2);a.shield=in.byte(42);
        a.stun=in.byte(27);a.cd=in.byte(36);a.attack=in.byte(26);a.inv=in.byte(80);
        a.last=in.byte(8)-1;a.charge=in.byte(100);a.ko=in.word();if(a.ko>5000)return false;
        if(!a.face||a.x< -52||a.x>1332||a.y< -8192||a.y>720||a.stress>999)return false;
    }
    if(next.kind==DeveloperWar){
        if(next.seats[0].k!=devId)return false;
        for(int j=0;j<8;j++)if(next.team[j]!=int(j!=0))return false;
    }
    if(!in.done())return false;
    state=next;validHistory=0;return true;
}
}
