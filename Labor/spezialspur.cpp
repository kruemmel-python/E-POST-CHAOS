#include "core.inc"
#include <iostream>
// Reproduce the first unchanged duel with a different number of requested skills.
void requested(const Keys* keys){
    for(int i:{0,1})if(keys[i].special)
        std::cout<<frame<<','<<i<<','<<abs(p[1].x-p[0].x)<<','<<p[i].glitch<<','<<p[i].roll<<','<<p[i].cd<<','<<p[i].super<<'\n';
}
int main(){
    std::cout<<"tick,seat,distance,glitch,roll,cooldown,meter\n";
    rng.seed(70005);records={};cpuShow=true;chapter=0;opt={};opt.stage=0;opt.rule=Classic;
    opt.lives=3;opt.difficulty=1;opt.frequency=1;opt.chaos=true;
    slot[0]=4;slot[1]=1;mode[0]=mode[1]=3;mode[2]=mode[3]=0;
    begin();recordKeys=requested;
    Keys input[4]{};
    for(int n=0;scene==Round&&frame<10800&&n<25000;n++)tick(input);
    return scene==Result?0:1;
}
