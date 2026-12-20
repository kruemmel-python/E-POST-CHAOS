#include "core.inc"
#include <iostream>
int main(){
    saveFile.clear();
    static_assert(RuleCount==100&&arenaCount==100&&castSize==100);
    int rounds=0,steps=0,failed=0,redirected=0;
    for(int id=0;id<RuleCount;id++){
        int winners=0,draws=0,losses=0,ends=0,train=0;
        for(int area=0;area<arenaCount;area++){
            rng.seed(2301+area*79+id*173);
            opt={};opt.stage=area;opt.rule=id;opt.difficulty=area%20;
            opt.gravity=area%3;opt.expanded=true;chapter=id==Tour?area%6:0;
            cpuShow=modi::preview=true;modi::demo={};
            if(id==Story)modi::demo.mission=area%11;
            for(int i=0;i<4;i++){slot[i]=(area*4+i+id)%castSize;mode[i]=(i+area)%4<2+area%3?3:0;}
            begin();
            bool valid=scene==Round&&onlyBots();
            if(stage!=area){
                ++redirected;
                if(id!=Tour&&id!=Story&&id!=Marathon&&id!=CompanyWar)valid=false;
            }
            if(id==Contract)valid&=run.shift.field.remaining==64;
            Keys keys[4]{};
            for(int n=0;n<25000&&scene==Round&&frame<10800;n++){
                tick(keys);++steps;
                for(auto& f:p)if(!std::isfinite(f.x)||!std::isfinite(f.y)||f.stress>999||f.k<0||f.k>=castSize)valid=false;
                for(auto& u:run.shift.field.npc)if(!std::isfinite(u.x)||!std::isfinite(u.y)||u.hp<0||u.id<0||u.id>=castSize)valid=false;
                if(stage<0||stage>=arenaCount||shots.size()>128||winner>3)valid=false;
                if(id==Practice&&frame>=1800)break;
            }
            if(id==Practice){valid&=scene==Round&&frame==1800;++train;}
            else{
                valid&=scene==Result&&desk::sheet.frozen;
                if(scene==Result)++ends;
                if(winner>=0||((id==Royale||id==Weekend||id==Contract)&&run.shift.field.rival>=0))++winners;
                else if(modi::coop(id)||id==Chief||id==Targets||id==Survival||id==Tour)++losses;
                else ++draws;
            }
            if(!valid){++failed;std::cout<<"Fehler Modus "<<id<<" Auswahl "<<area<<" Bühne "<<stage<<" Frame "<<frame<<" Ergebnis "<<winner<<std::endl;}
            ++rounds;
        }
        std::cout<<id<<" Ergebnisse="<<ends<<" Training="<<train<<" Siege="<<winners<<" Remis="<<draws<<" Niederlagen="<<losses<<std::endl;
    }
    std::cout<<rounds<<" Kombinationen / "<<steps<<" Simulationsschritte / "<<redirected<<" abweichende festgelegte Bühnen / "<<failed<<" Fehler"<<std::endl;
    return failed?1:0;
}
