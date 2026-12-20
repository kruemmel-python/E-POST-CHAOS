#include <iostream>
#include <cassert>
#include "Online/Serverkern.cpp"
#ifdef NDEBUG
#error Assertions required
#endif
int contacts153[4];
void count153(const desk::Event& e){
    if(e.actor>=0&&e.effect==desk::Landed&&e.damage>0)++contacts153[e.actor];
}
int main(){
    std::cout<<"arena,seed,a,b,gates0,gates1,hits0,hits1,score0,score1\n";
    for(int q=0;q<100;q++)for(int sw=0;sw<2;sw++){
        rng.seed(824000+q);opt={};opt.stage=q;opt.rule=DeskGames;opt.difficulty=q%20;
        modi::sportPick=11;modi::preview=cpuShow=true;modi::demo={};
        for(int i=0;i<4;i++){slot[i]=(q*37+((i+sw)%2)*29)%100;mode[i]=i<2?3:0;}
        begin();Keys keys[4]{};
        // Recreate the 1.5.2 physical fixture before the countdown.
        for(int i=0;i<2;++i){
            auto& f=p[i];f.x=i?896:384;f.face=i?-1:1;
            f.mind=scramble(roundKey^unsigned(f.x*32+f.y*1024+f.k*72331)^unsigned(frame));
            f.nextThink=1+int(f.mind%unsigned(decisionPeriod[opt.difficulty]));
            contacts153[i]=0;
        }
        desk::audit=count153;
        int gates[2]{};
        for(int t=0;t<5000&&scene==Round;t++){
            tick(keys);
            for(int i=0;i<2;++i){
                int n=run.shift.room.tools[i];
                assert(n==gates[i]||n==gates[i]+1);
                gates[i]=n;
            }
        }
        assert(scene==Result);
        for(int i=0;i<2;i++){
            assert(run.stats[i].hits==contacts153[i]);
            assert(run.stats[i].points==2*gates[i]+contacts153[i]);
        }
        std::cout<<q<<','<<824000+q<<','<<slot[0]<<','<<slot[1]<<','<<gates[0]<<','<<gates[1]<<','<<contacts153[0]<<','<<contacts153[1]<<','<<run.stats[0].points<<','<<run.stats[1].points<<std::endl;
    }
}
