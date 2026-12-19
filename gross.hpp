#pragma once
// Separate eight-seat match. Network authority simulates a fixed 60 Hz clock.
namespace gross {
struct Body {
    int k=0,x=0,y=0,vx=0,vy=0,face=1,hp=3,stress=0,jumps=2,shield=0,stun=0,cd=0,attack=0,inv=0,ko=0,last=-1,charge=0;
    bool human=false;
};
struct Match { Body seats[8];bool running=false;int clock=0;unsigned winner=0; } state;
bool active(){return state.running;}
void human(int i,bool value){if(i>=0&&i<8)state.seats[i].human=value;}
int x(int i){return state.seats[i].x;}
int y(int i){return state.seats[i].y;}
unsigned winnerMask(){return state.winner;}
void stop(){state={};}
void spawn(Body& a,int i){
    a.x=165+135*i;a.y=i%2?386:285;a.inv=80;a.vx=a.vy=a.cd=a.stun=a.attack=a.shield=a.stress=a.charge=0;
    a.face=i<4?1:-1;a.jumps=2;a.last=-1;
}
void begin(const int rolesIn[8],const bool humans[8]){
    state={};state.running=true;
    for(int i=0;i<8;i++){
        auto& a=state.seats[i];a.k=clamp(rolesIn[i],0,castSize-1);a.human=humans[i];spawn(a,i);
    }
}
constexpr int floors[][3]={{116,1164,552},{206,492,410},{788,1074,410},{502,778,281}};
Keys ai(int i){
    auto& a=state.seats[i];int best=9999,j=i;
    for(int h=0;h<8;h++)if(i!=h&&state.seats[h].hp){
        int dist=abs(x(i)-x(h))+abs(y(i)-y(h));
        if(dist<best){best=dist;j=h;}
    }
    int dx=x(j)-x(i),dy=y(j)-y(i);Keys k;
    bool edge=a.x<156||a.x>1124;
    k.move=edge?sign(640-a.x):abs(dx)>36?sign(dx):0;
    k.jump=(edge||dy< -74)&&a.vy>=0&&a.jumps>0;
    k.hit=best<103;k.special=best<162&&a.charge>=50;
    k.guard=!edge&&best<90&&(state.clock+i*31)%89<11;
    k.heavy=best<78&&(state.clock+i*23)%74<29;
    return k;
}
void tick(const Keys input[8]){
    if(!active()||state.winner)return;
    ++state.clock;
    if(state.clock<90)return;
    Keys key[8]{};
    for(int i=0;i<8;i++)key[i]=state.seats[i].human?input[i]:ai(i);
    for(int i=0;i<8;i++){
        auto& a=state.seats[i];auto& k=key[i];if(!a.hp)continue;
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
        for(auto& d:floors)if(a.vy>=0&&a.x>=d[0]&&a.x<=d[1]&&old<=d[2]&&a.y>=d[2]){
            a.y=d[2];a.vy=0;a.jumps=2;
        }
    }
    auto sampled=state;
    for(int j=0;j<8;j++){
        auto& b=state.seats[j];if(!b.hp||b.inv)continue;
        for(int i=0;i<8;i++){
            auto& a=sampled.seats[i];
            if(i==j||!a.hp||a.stun||(a.attack!=23&&a.attack!=16&&a.attack!=8))continue;
            bool special=a.attack==23;int dx=b.x-a.x;
            if(abs(dx)>(special?172:95)||abs(b.y-a.y)>96||(!special&&dx*a.face< -25))continue;
            if(b.shield){b.vx=a.face*3;continue;}
            int d=(special?25:a.attack==16?16:9)+a.k%4;
            b.stress=min(999,b.stress+d);b.last=i;b.inv=12;b.stun=min(27,8+b.stress/11);
            b.vx=(dx?sign(dx):a.face)*min(32,(4+d/4+b.stress/10)*100/roles[b.k].weight);
            b.vy=-min(22,5+b.stress/12);b.attack=0;
            state.seats[i].charge=min(100,state.seats[i].charge+22);
            b.charge=min(100,b.charge+11);break;
        }
    }
    int living=0,last=-1;
    for(int i=0;i<8;i++){
        auto& a=state.seats[i];if(!a.hp)continue;
        if(a.y>720||a.x< -52||a.x>1332){
            if(a.last>=0)state.seats[a.last].ko++;
            --a.hp;spawn(a,i);
        }
        if(a.hp){last=i;++living;}
    }
    if(living==1)state.winner=1u<<last;
    if(!living||state.clock>=7290){
        int best=-100000;
        for(int i=0;i<8;i++){
            auto& a=state.seats[i];int score=a.hp*10000+1000*a.ko-a.stress;
            if(score>best){best=score;state.winner=0;}
            if(score==best)state.winner|=1u<<i;
        }
    }
}
template<class W> void write(W& w){
    w.word(state.clock);w.byte(state.winner);
    for(auto& a:state.seats){
        w.byte(a.k);w.byte(a.human);w.word(a.x+256);w.word(a.y+512);
        w.byte(a.vx+64);w.byte(a.vy+64);w.byte(a.face+1);w.byte(a.hp);w.word(a.stress);
        for(int v:{a.jumps,a.shield,a.stun,a.cd,a.attack,a.inv,a.ko,a.last+1,a.charge})w.byte(v);
    }
}
template<class R> bool read(R& in){
    Match next{};next.running=true;
    next.clock=in.word();next.winner=in.byte();
    if(next.clock>7290)return false;
    for(auto& a:next.seats){
        a.k=in.byte(castSize-1);a.human=in.byte(1);
        a.x=in.word()-256;a.y=in.word()-512;
        a.vx=in.byte(96,32)-64;a.vy=in.byte(88,42)-64;a.face=in.byte(2)-1;
        a.hp=in.byte(3);a.stress=in.word();a.jumps=in.byte(2);a.shield=in.byte(42);
        a.stun=in.byte(27);a.cd=in.byte(36);a.attack=in.byte(26);a.inv=in.byte(80);
        a.ko=in.byte(24);a.last=in.byte(8)-1;a.charge=in.byte(100);
        if(!a.face||a.x< -52||a.x>1332||a.y>720||a.stress>999)return false;
    }
    if(!in.done())return false;
    state=next;return true;
}
}
