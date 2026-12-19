#include "core.inc"
#include <iostream>
int main(){
    saveFile.clear();
    int finished=0,steps=0,failed=0;
    for(int id=Weekend;id<RuleCount;id++){
        int cpuWins=0,draws=0;
        for(int area=0;area<arenaCount;area++){
            rng.seed(1701+area*53+id*173);
            opt={};opt.stage=area;opt.rule=id;opt.difficulty=area%15;
            opt.gravity=area%3;opt.expanded=true;
            cpuShow=true;modi::preview=true;modi::demo={};
            for(int i=0;i<4;i++){slot[i]=(area*4+i+id)%castSize;mode[i]=(i+area)%4<2+area%3?3:0;}
            begin();
            Keys keys[4]{};
            for(int n=0;n<12000&&scene==Round;n++){
                tick(keys);++steps;
                for(auto& f:p)if(!std::isfinite(f.x)||!std::isfinite(f.y)||f.stress>999||f.k<0||f.k>=castSize)return 2;
                for(auto& u:run.shift.field.npc)if(!std::isfinite(u.x)||!std::isfinite(u.y)||u.hp<0||u.id<0||u.id>=castSize)return 3;
                if(shots.size()>96)return 4;
            }
            if(scene!=Result||stage!=area||frame>limit||!desk::sheet.frozen){
                ++failed;std::cout<<"Fehler "<<area<<" "<<id<<" "<<frame<<" "<<limit<<"\n";
            }else ++finished;
            bool extra=id==Weekend&&run.shift.field.rival>=0;
            if(winner>=0||extra)++cpuWins;else if(!modi::coop(id))++draws;
            if(id==Weekend&&run.shift.field.remaining>1&&frame<limit)return 5;
            if(id==Olympics&&run.shift.wave!=10)return 6;
            if(id==Undercover&&run.shift.hidden>=4)return 7;
            if(id==Pong&&run.count<1)return 8;
            if(id==Hide&&winner<0)return 9;
            if(id==Timeline&&run.shift.wave==0)return 10;
            if(id==Horror&&!run.count)return 11;
        }
        std::cout<<id<<"  Siege "<<cpuWins<<"  unentschieden oder Zeitablauf "<<draws<<"\n";
    }
    std::cout<<finished<<" Runden / "<<steps<<" Simulationsschritte / "<<failed<<" Fehler\n";
    return failed?1:0;
}
