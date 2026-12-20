#include "Online/Serverkern.cpp"
#include <cassert>
#include <iostream>
int main(){
    saveFile.clear();
    static_assert(RuleCount==100&&arenaCount==100&&castSize==100);
    int redirected=0;std::cout<<"mode,arena,stage,reason,parameter\n";
    for(int id=0;id<RuleCount;id++){

        for(int area=0;area<arenaCount;area++){
            rng.seed(2301+area*79+id*173);
            opt={};opt.stage=area;opt.rule=id;opt.difficulty=area%20;
            opt.gravity=area%3;opt.expanded=true;chapter=id==Tour?area%6:0;
            cpuShow=modi::preview=true;modi::demo={};
            if(id==Story)modi::demo.mission=area%11;
            for(int i=0;i<4;i++){slot[i]=(area*4+i+id)%castSize;mode[i]=(i+area)%4<2+area%3?3:0;}
            begin();
            int expected=area,param=0;const char* reason="selection";
            if(id==Tour){
                param=chapter;reason="route";expected=std::array<int,6>{1,2,3,4,0,5}[param];
            }else if(id==Story){
                param=area%11;reason="chapter";expected=std::array<int,11>{1,0,4,2,3,11,8,5,17,18,16}[param];
            }else if(id==Marathon){
                param=run.shift.wave;reason="room";expected=(scramble(0x5843a8u+unsigned(param)*7717)/3)%100;
            }else if(id==CompanyWar){
                param=run.shift.room.map.target;reason="sector";expected=std::array<int,9>{0,8,7,48,18,17,54,32,45}.at(param);
            }
            assert(stage==expected);
            if(stage!=area){
                ++redirected;std::cout<<id<<','<<area<<','<<stage<<','<<reason<<','<<param<<std::endl;
            }
        }
    }
    assert(redirected==397);
}
