#include <cassert>
#include <iostream>
#include "Online/Serverkern.cpp"
#ifdef NDEBUG
#error Assertions required
#endif
void start153(int sport,int n,unsigned seed){
    rng.seed(seed);opt={};opt.stage=89;opt.rule=DeskGames;modi::sportPick=sport;
    modi::preview=cpuShow=true;modi::demo={};
    for(int i=0;i<4;i++){slot[i]=i;mode[i]=i<n?3:0;}
    begin();
}
int main(){
    // A real punch connects on the fourth active step. Without that contact
    // both drivers would finish level. Repeat with the gate on the last tick.
    for(int delta:{0,1})for(bool gate:{false,true}){
        opt={};opt.stage=89;opt.rule=DeskGames;modi::sportPick=11;
        modi::preview=true;cpuShow=false;modi::demo={};rng.seed(1531800);
        slot[0]=0;slot[1]=1;mode[0]=1;mode[1]=2;mode[2]=mode[3]=0;begin();
        frame=limit-4-delta;
        p[0].x=580;p[1].x=650;p[0].face=1;
        Keys keys[4]{};keys[0].hit=true;
        for(int j=0;j<3;j++)tick(keys);
        assert(!run.stats[0].hits&&scene==Round);
        if(gate){p[0].x=315;p[1].x=385;}
        tick(keys);
        assert(run.stats[0].hits==1&&frame==limit-delta);
        if(delta)tick(keys);
        assert(scene==Result&&winner==0&&run.stats[0].points==(gate?3:1));
        assert(modi::tuesdayEnd()&&winner==0&&run.stats[0].points==(gate?3:1));
        std::cout<<"Derby delta "<<delta<<" gate "<<gate<<" OK"<<std::endl;
    }
    bool seen[12]{};int starts=0;
    for(int q=0;q<300&&starts<12;q++){
        start153(-1,2,150300+q);
        int first=modi::sportId();
        if(seen[first])continue;
        seen[first]=true;++starts;
        Keys keys[4]{};
        int elapsed=0,base[2]{};
        for(int j=0;j<8000&&scene==Round;j++){
            int old=frame,id=modi::sportId();
            auto& s=run.shift.room;
            if(old>=0&&old%480==0)for(int i=0;i<2;++i)base[i]=run.stats[i].hits;
            tick(keys);
            if(frame<=0||old==frame)continue;
            assert(frame==++elapsed);
            assert(id==(first+(frame-1)/480)%12);
            assert(modi::sportId()==(first+std::min(9,frame/480))%12);
            if(id==11&&(frame%480||frame==4800))
                for(int i=0;i<2;i++)assert(s.cash[i]==2*s.tools[i]+run.stats[i].hits-base[i]);
            if(frame%480==0){
                int before=run.stats[0].points,next=modi::sportId();
                modi::sportsCommit();
                assert(before==run.stats[0].points&&next==modi::sportId());
            }
        }
        assert(elapsed==4800&&scene==Result);
        std::cout<<"Start "<<first<<" 10 x 480 OK\n";
    }
    assert(starts==12);
    for(int n:{3,4})for(int id:{3,4,6}){
        int order[]={5,20,53,89},points[100]{};
        do{
            start153(id,n,153172);
            for(int i=0;i<n;i++)slot[i]=order[i];
            rng.seed(153172);begin();Keys keys[4]{};
            for(int j=0;j<4000&&scene==Round;j++)tick(keys);
            assert(scene==Result);
            for(int i=0;i<n;i++){
                int& score=points[order[i]];
                assert(run.stats[i].points>0&&(!score||run.stats[i].points==score));
                score=run.stats[i].points;
            }
        }while(std::next_permutation(order,order+n));
        std::cout<<"Permutation "<<id<<" x "<<n<<" OK\n";
    }
    for(int n=2;n<=4;n++){
        start153(11,n,150322);rule=MondayLoop;frame=limit=7200;
        auto check=[&](int a,int b,int c,int d,int expected){
            auto& room=run.shift.room;room.cash[0]=a;room.cash[1]=c;
            run.stats[0].points=b;run.stats[1].points=d;
            assert(modi::tuesdayEnd()&&winner==expected);
            assert(modi::tuesdayEnd()&&winner==expected);
        };
        check(0,57,55,55,1);check(18,26,27,31,1);check(20,30,25,25,-1);
        check(47,32,31,33,0);
        for(int i=2;i<n;i++)run.stats[i].points=79;
        assert(modi::tuesdayEnd()&&winner==(n==2?0:-1));
    }
    std::cout<<"Montag 2-4 OK\n";
}
