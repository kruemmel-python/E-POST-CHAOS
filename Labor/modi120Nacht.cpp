#include "core.inc"
#include <iostream>
int main(){
    saveFile.clear();modi::preview=true;cpuShow=false;
    for(int j=0;j<4;j++){mode[j]=j<2?3:0;slot[j]=j;}
    opt={};opt.rule=Zombie;opt.expanded=true;opt.stage=19;
    begin();
    Keys keys[4]{};
    int old[]={p[0].hp,p[1].hp};
    for(int j=0;j<12000&&scene==Round;j++){
        tick(keys);
        for(int i=0;i<2;i++)if(old[i]!=p[i].hp){
            auto& w=run.shift.field;
            std::cout<<frame<<" P"<<i<<" lebt "<<p[i].hp<<" Stress "<<p[i].stress<<" x "<<int(p[i].x)<<" y "<<int(p[i].y)<<" Welle "<<run.count
                <<" Id "<<ev<<" Zeit "<<evTime<<" Posten "<<w.marker[0]<<"/"<<w.marker[1]<<"/"<<w.marker[2]<<"/"<<w.marker[3]
                <<" Teile "<<w.token<<" Kollege "<<p[1-i].x<<" "<<p[1-i].y<<std::endl;
            old[i]=p[i].hp;
        }
    }
    std::cout<<"Nacht "<<frame<<" "<<run.passed<<" "<<run.shift.field.value<<"%"<<std::endl;
    return run.passed?0:1;
}
