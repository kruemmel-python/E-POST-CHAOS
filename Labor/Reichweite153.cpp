#include <iostream>
#include "Online/Serverkern.cpp"
int main(){
    std::cout<<"role,opponent,level,modern,seat,gap,guard,hit,first,last,ready,damage,blocks,vx,vy\n";
    for(int k:{80,89})for(int other:{0,1,5,10,37,90})for(int level:{0,6,19})
    for(int modern:{0,1})for(int seat:{0,1})for(int gap=32;gap<=352;gap+=16)for(int guard:{0,1}){
        opt={};opt.stage=5;opt.rule=Classic;opt.modern=modern;opt.difficulty=level;
        opt.frequency=0;opt.chaos=opt.hazards=false;cpuShow=modi::preview=false;
        int target=1-seat;mode[seat]=1;mode[target]=2;mode[2]=mode[3]=0;slot[seat]=k;slot[target]=other;
        rng.seed(153089);begin();frame=0;
        for(int i:{seat,target}){
            auto& f=p[i];f.x=i==seat?440:440+gap;f.y=535;f.ground=0;f.face=i==seat?1:-1;
        }
        int first=0,last=0,ready=0,damage=0;float vx=0,vy=0;
        for(int j=1;j<=120&&scene==Round;j++){
            Keys keys[4]{};keys[seat].special=j==1;keys[target].guard=guard;
            tick(keys);
            if(p[target].lastLossTick==frame&&p[target].lastLoss){
                if(!first){first=j;vx=p[target].vx;vy=p[target].vy;}
                last=j;damage+=p[target].lastLoss;
            }
            if(j>1&&!ready&&!p[seat].attack&&!p[seat].cd&&!p[seat].stun)ready=j;
        }
        std::cout<<k<<','<<other<<','<<level<<','<<modern<<','<<seat<<','<<gap<<','<<guard<<','<<run.stats[seat].hits<<','<<first<<','<<last<<','<<ready<<','<<damage<<','<<desk::sheet.line[target].blocks<<','<<vx<<','<<vy<<'\n';
    }
}
