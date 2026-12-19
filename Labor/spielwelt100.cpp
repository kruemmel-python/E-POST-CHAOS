#include "core.inc"
#include <iostream>
int main(){
    int failed=0,steps=0;
    for(int id=0;id<arenaCount;id++)for(int effect=0;effect<int(std::size(events));effect++){
        rng.seed(3200+effect);opt={};opt.stage=id;opt.eventPick=effect;opt.expanded=true;
        cpuShow=true;opt.lives=5;
        for(int i=0;i<4;i++){slot[i]=(effect+i*5+id)%castSize;mode[i]=3;}
        begin();nextEvent=24;frame=0;
        Keys keys[4]{};
        int n=0;
        for(;scene==Round&&n<1100&&frame<535;n++){
            tick(keys);++steps;
            for(auto& f:p)if(!std::isfinite(f.x)||!std::isfinite(f.y)||f.stress>999||f.k<0||f.k>=castSize)return 2;
            if(shots.size()>96)return 3;
        }
        if(frame<146||ev!=effect||stage!=id){++failed;std::cout<<"Fehler "<<id<<" "<<effect<<" "<<frame<<"\n";}
    }
    std::cout<<arenaCount<<" Arenen x "<<std::size(events)<<" Ereignisse, "<<steps<<" Aufrufe, "<<failed<<" Fehler\n";
    return failed?1:0;
}
