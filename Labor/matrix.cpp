#include "core.inc"
#include <bit>
#include <sstream>
#include "inputs.cpp"
using std::cout;
void mix(uint64_t& h,unsigned n){h=(h^n)*1099511628211ULL;}
#ifndef BASIS
#include "symmetrie.hpp"
#include "spur.hpp"
#endif
int main(int argc,char** argv){
 if(argc==1){
    directTests();
#ifndef BASIS
    extended();recordTrace("Headless.trace");
#endif
    return failures!=0;
 }
 std::ifstream jobs(argv[1]);
 std::ofstream out(argv[2]);
 out<<"series,seed,arena,level,mission,a,b,c,d,group,rotation,w,f,eliminated,first,raw,clash,visible,expected,longest,shift,warn,effect,kind,slow,timeout,state,hp0,hp1,hp2,hp3,stress0,stress1,peak0,peak1,chief,patterns,injuries,decision0,decision1,times0,times1,charge,release,success,basics,specials,guards,hits0,hits1,initial,realArena,realRule,startHp0,startHp1,frequency,chaos,fxmax\n";
 string series;int seed,level,mission,a,b,c,d,g,rot,map;
 while(jobs>>series>>seed>>map>>level>>mission>>a>>b>>c>>d>>g>>rot){
    int ids[]={a,b,c,d};int fxmax=0;
    rng.seed(seed);records={};cpuShow=true;chapter=mission;
    opt={};opt.stage=map;opt.rule=series.starts_with("career")?Tour:series=="boss"?Chief:Classic;
    opt.lives=3;opt.difficulty=level;opt.frequency=1;opt.chaos=true;
    if(series=="clean"||series=="script"||series=="rush")opt.frequency=opt.chaos=false;
    for(int i=0;i<4;i++){slot[i]=max(0,ids[i]);mode[i]=ids[i]<0?0:3;}
#ifndef BASIS
    labPlan=series=="swap"?1:series=="sync"?2:series=="old"?3:0;
    labActions={};labEvents=0;
#endif
#ifdef BASIS
    historicPlan=series=="swap"?1:series=="sync"?2:0;
#endif
    begin();
    if(series=="career1")p[0].hp=1;
    if(series=="career2")p[0].hp=2;
    if(series=="career3")p[0].hp=3;
    if(series=="careerStress")p[0].stress=40;
    if(series=="careerRival")p[1].k=1;
    if(series=="careerStage"){stage=5;std::copy_n(presets[5].begin(),4,decks);}
    if(series=="script"||series=="rush")p[0].mode=p[1].mode=1;
    int eliminated=0,first=0,raw=0,clash=0,vis=0,expected=0,longest=0,streak=0,shift=0;
    int warnings=0,effects=0,kind=-1,extra=0,peak[2]{},injuries=0;
    uint64_t hash=1469598103934665603ULL;
    string patterns;
    auto digest=[&]{
        mix(hash,frame);mix(hash,evTime);mix(hash,ev);mix(hash,run.chief.health);mix(hash,run.count);
        for(int j=0;j<4;j++)if(p[j].mode){
            auto& x=p[j];
            for(float q:{x.x,x.y,x.vx,x.vy})mix(hash,std::bit_cast<unsigned>(q));
            for(int q:{x.hp,x.stress,x.attack,x.move,x.super,x.stun,x.inv,x.wait,x.cd,x.block,x.charge,x.ground,x.k,run.stats[j].hits,run.stats[j].kos})mix(hash,q);
        }
        for(auto& s:shots){mix(hash,s.kind);mix(hash,s.mask);mix(hash,std::bit_cast<unsigned>(s.x));}
    };
    digest();auto initial=hash;int start0=p[0].hp,start1=p[1].hp;
    Keys keys[4]{};
    for(int n=0;scene==Round&&frame<10800&&n<25000;n++){
        int old=frame,hp=living(),action=run.chief.action,cycle=run.chief.cycle,stress=p[0].stress;
        if(series=="rush"||series=="script")for(int i=0;i<2;i++){
            float dx=p[1-i].x-p[i].x;
            keys[i]={};keys[i].move=sign(dx);
            if(series=="script"){keys[i].hit=frame%26==0;keys[i].special=frame%114==38;keys[i].jump=frame%140==0;}
            else{keys[i].hit=abs(dx)<94;keys[i].jump=p[i].y>p[1-i].y+90;keys[i].special=abs(dx)>170&&frame%80==0;}
        }
        tick(keys);if(frame<=0)continue;if(old==frame){extra++;continue;}
        digest();
        if(p[0].stress>stress)injuries++;
        if(run.chief.cycle<cycle)patterns+=char('0'+action);
        if(hp>living()&&!eliminated)eliminated=frame;
        for(int j=0;j<2;j++)peak[j]=max(peak[j],p[j].stress);
        if(evTime==449)warnings++;
#ifdef BASIS
        if(evTime==330){effects++;if(kind<0)kind=ev;}
#else
        if(labEvents>effects){effects=labEvents;if(kind<0)kind=ev;}
#endif
        if(series!="four"){
            if(!first&&run.stats[0].falls+run.stats[1].falls)first=frame;
            continue;
        }
        fxmax=max(fxmax,int(std::count_if(fx.begin(),fx.end(),[](const auto& e){return !e.msg.empty();})));
        bool overlap=false,adjusted=false;
#ifndef BASIS
        auto marks=markers();
#endif
        for(int i=0;i<4;i++){
            if(!first&&p[i].hp<3)first=frame;
            if(!active(i))continue;
            expected++;
            float x=clamp(p[i].x,30.f,1250.f),y=clamp(p[i].y-126,43.f,585.f);
#ifndef BASIS
            auto q=marks[i];vis+=q.x>=25&&q.x<=1255&&q.y>=14&&q.y<=595;
            shift=max(shift,int(std::ceil(std::hypot(q.x-x,q.y-y))));
#else
            vis++;
#endif
            for(int j=0;j<i;j++)if(active(j)){
                overlap|=abs(x-clamp(p[j].x,30.f,1250.f))<44&&abs(y-clamp(p[j].y-126,43.f,585.f))<28;
#ifndef BASIS
                adjusted|=abs(q.x-marks[j].x)<44&&abs(q.y-marks[j].y)<28;
#else
                adjusted=overlap;
#endif
            }
        }
        raw+=overlap;clash+=adjusted;streak=adjusted?streak+1:0;longest=max(longest,streak);
    }
    out<<series;
    for(int v:{seed,map,level,mission,a,b,c,d,g,rot,winner,frame,eliminated,first,raw,clash,vis,expected,longest,shift,warnings,effects,kind,extra,int(scene!=Result)})out<<','<<v;
    out<<','<<hash;
    for(auto& f:p)out<<','<<f.hp;
    out<<','<<p[0].stress<<','<<p[1].stress<<','<<peak[0]<<','<<peak[1]<<','<<run.chief.health<<','<<patterns<<','<<injuries;
#ifndef BASIS
    for(auto v:labActions)out<<','<<v;
#else
    out<<",0,0,0,0,0,0,0,0,0,0";
#endif
    out<<','<<run.stats[0].hits<<','<<run.stats[1].hits<<','<<initial<<','<<stage<<','<<rule<<','<<start0<<','<<start1<<','<<opt.frequency<<','<<opt.chaos<<','<<fxmax<<'\n';
 }
 return !jobs.eof()||!out?1:0;
}
