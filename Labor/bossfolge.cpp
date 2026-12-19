#include "core.inc"
#include <iostream>
// Compare idle players and deliberate blocks in the same danger zone.
int main(){
    std::cout<<"players,phase,first,second,seed,idle_stress,defended_stress,guard_steps\n";
    for(int count=1;count<=4;count++)for(int phase=0;phase<=1;phase++)for(int initial=0;initial<3;initial++){
        bool checked[3]{};
        for(int seed=1;seed<=64;seed++){
            int second=-1,damage[2]{},blocks=0;
            for(int defend=0;defend<=1;defend++){
                rng.seed(seed);opt={};opt.stage=5;opt.rule=Chief;opt.frequency=0;opt.chaos=false;cpuShow=false;
                for(int i=0;i<4;i++){mode[i]=i<count?1:0;slot[i]=0;}
                begin();frame=0;
                for(int i=0;i<count;i++){p[i].x=641;p[i].y=535;p[i].ground=0;}
                auto& chief=run.chief;chief.action=initial;
                if(phase)chief.health=chief.maximum/3;
                int actions=0,tail=0;
                for(int t0=0;t0<600&&tail<92;t0++){
                    Keys in[4]{};
                    for(int i=0;i<count&&defend;i++){
                        // Last part of the warning for the stamp and ground wave.
                        bool guard=chief.action!=1&&chief.cycle>=(phase?137:155);
                        for(auto& shot:shots)if(shot.owner<0&&!(shot.mask&(1<<i))&&
                            abs(shot.x-p[i].x)<105&&abs(shot.y-p[i].y+50)<109)guard=true;
                        in[i].guard=guard;blocks+=guard;
                    }
                    int cycle=chief.cycle;
                    tick(in);
                    if(chief.cycle<cycle){
                        if(++actions==1){
                            if(defend&&second!=chief.action)return 2;
                            second=chief.action;
                        }
                    }
                    if(actions==2)tail++;
                    for(int i=0;i<count;i++){
                        damage[defend]=max(damage[defend],p[i].stress);
                        if(defend&&(p[i].stun||run.stats[i].falls))return 3;
                    }
                }
                if(actions!=2||second==initial)return 4;
            }
            if(!checked[second]){
                std::cout<<count<<','<<phase+1<<','<<initial<<','<<second<<','<<seed<<','<<damage[0]<<','<<damage[1]<<','<<blocks<<'\n';
                checked[second]=true;
                if(!damage[0]||damage[1]||!blocks)return 5;
            }
            if(checked[(initial+1)%3]&&checked[(initial+2)%3])break;
        }
        if(!checked[(initial+1)%3]||!checked[(initial+2)%3])return 6;
    }
}
