#include <iostream>
#include "Online/Serverkern.cpp"
int main(){
    int empty=0,total=0,errors=0;
    for(int q=0;q<32;q++){
        rng.seed(3171+q);opt={};opt.rule=DeskGames;opt.stage=89;opt.difficulty=6;
        modi::sportPick=11;modi::preview=cpuShow=true;modi::demo={};
        for(int i=0;i<4;i++){slot[i]=q<16?i*19:(q*7+i)%100;mode[i]=i<2?3:0;}
        begin();Keys keys[4]{};
        int first=-1,strikes=0,near=0;
        for(int j=0;j<2400&&scene==Round;j++){
            tick(keys);
            for(int i:{0,1})if(p[i].move==1&&p[i].attack==13){
                strikes++;near+=abs(p[i].x-p[1-i].x)<220;
            }
            if(first<0&&(run.stats[0].hits||run.stats[1].hits))first=frame;
        }
        int hits=run.stats[0].hits+run.stats[1].hits;empty+=hits==0;total+=hits;
        if(scene!=Result||first<0||first>120||strikes!=near)++errors;
        for(int i:{0,1}){
            int gates=run.shift.room.tools[i];
            if(!gates||!run.stats[i].hits||run.stats[i].points!=2*gates+run.stats[i].hits)++errors;
        }
        std::cout<<q<<" first="<<first<<" hits="<<run.stats[0].hits<<"+"<<run.stats[1].hits<<" gates="<<run.shift.room.tools[0]<<"+"<<run.shift.room.tools[1]<<" strikes="<<strikes<<" near="<<near<<"\n";
    }
    std::cout<<"Empty "<<empty<<" hits "<<total<<"\n";
    std::cout<<"Errors "<<errors<<"\n";
    return errors?1:0;
}
