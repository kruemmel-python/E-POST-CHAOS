#include "core.inc"
#include <iostream>
int main(){
    int first[4]{},seen[4]{},checks=0,warnings=0;
    for(int game:{Clocked,Classic,Practice,Targets,Chief})for(bool on:{false,true})for(int seed=1;seed<=30;seed++){
        rng.seed(seed);opt={};opt.stage=5;opt.rule=game;opt.frequency=0;opt.chaos=on;opt.seconds=180;
        mode[0]=1;mode[1]=2;mode[2]=mode[3]=0;cpuShow=false;begin();frame=0;labEvents=0;
        bool excluded=!on||game==Practice||game==Targets||game==Chief;
        int announced=0,last=0,previous=-1;
        Keys keys[4]{};
        for(int tickId=0;scene==Round&&tickId<4000;tickId++){
            int old=frame;tick(keys);if(old==frame)continue;
            if(evTime==449){announced=frame;warnings++;if(announced<690)return 2;}
            if(labEvents>last){
                if(!announced||frame-announced!=119||ev<0||ev>=4||excluded)return 3;
                if(previous==ev)return 6;
                if(previous<0)first[ev]++;
                previous=ev;seen[ev]++;last=labEvents;
            }
        }
        if((excluded&&labEvents)||(!excluded&&!labEvents))return 4;
        checks++;
    }
    std::cout<<"Partien "<<checks<<" Warnungen "<<warnings<<" Vorlauf 119 aktive Schritte nach sichtbarer Warnung\n";
    for(int j=0;j<4;j++){std::cout<<j<<" "<<seen[j]<<" first "<<first[j]<<"\n";if(!seen[j]||!first[j])return 5;}
    return 0;
}
