#include "core.inc"
#include <iostream>
using namespace desk;
std::ofstream trace,summary,inputs;
int trial=0;
std::array<Keys,2> actual;
void record(const Keys* keys){actual={keys[0],keys[1]};}
void collectEvent(const Event& e){
    int i=e.actor>=0?e.actor:e.target;
    trace<<trial<<','<<frame<<','<<int(e.effect)<<','<<e.actor<<','<<e.target<<','<<int(e.move)<<','<<e.serial
        <<','<<e.projectile<<','<<e.back<<','<<int(abs(p[0].x-p[1].x))<<','<<p[i].cd<<','<<p[i].stress
        <<','<<p[1-i].stress<<','<<p[i].buff<<','<<ev<<','<<evTime<<','<<e.eliminated<<'\n';
}
int main(){
    trace.open("Kontakt.csv");summary.open("Partie.csv");inputs.open("Eingabe.csv");
    trace<<"trial,tick,event,owner,target,action,serial,shot,return,range_px,recovery,stress,otherStress,buff,eventId,remaining,eliminated\n";
    summary<<"trial,role,opponent,seat,arena,seed,level,items,chaos,plan,winner,frames,goods0,goods1\n";
    inputs<<"trial,step,p1,p2\n";
    listener=collectEvent;recordKeys=record;
    for(int k:{5,8})for(int seat:{0,1})for(int arena=0;arena<6;arena++)for(int seed=1;seed<=20;seed++){
        vector<std::array<Keys,2>> tape;
        for(int plan=0;plan<8;plan++){
            ++trial;rng.seed(seed);opt={};opt.stage=arena;opt.difficulty=1;
            opt.frequency=plan==0||plan==2;opt.chaos=plan==0||plan==3;
            slot[seat]=k;slot[1-seat]=k==5?1:2;mode[0]=mode[1]=plan<=3?3:1;if(plan==5)mode[seat]=3;mode[2]=mode[3]=0;cpuShow=false;
            begin();
            if(plan==4||plan==6)for(int j=0;j<2;j++){p[j].x=1280-p[j].x;p[j].face*=-1;}
            int n=0;
            while(scene==Round&&frame<10800&&n<25000){
                Keys keys[4]{};
                if(plan==5||plan==6){
                    for(int j:{0,1}){
                        keys[j].move=sign(p[1-j].x-p[j].x);keys[j].hit=frame%32==0;
                        keys[j].special=frame%113==31;
                    }
                }else if((plan==4||plan==7)&&n<int(tape.size())){
                    for(int j:{0,1}){keys[j]=tape[n][j];if(plan==4)keys[j].move*=-1;}
                }
                actual={};tick(keys);
                if(plan==1){
                    tape.push_back(actual);
                    auto encode=[](Keys k){return k.move+1+(k.jump<<2)+(k.hit<<3)+(k.special<<4)+(k.guard<<5)+(k.heavy<<6);};
                    inputs<<trial<<','<<n<<','<<encode(actual[0])<<','<<encode(actual[1])<<'\n';
                }
                ++n;
            }
            summary<<trial<<','<<k<<','<<slot[1-seat]<<','<<seat<<','<<arena<<','<<seed<<",1,"<<opt.frequency<<','<<opt.chaos<<','<<plan<<','<<(scene==Result?winner:-2)<<','<<frame<<','<<run.stats[0].goods<<','<<run.stats[1].goods<<'\n';
        }
    }
    return trace&&summary&&inputs?0:1;
}
