#include "core.inc"
#include <iostream>
#include <sstream>
int main(int argc,char** argv){
    if(argc!=2)return 2;
    labFixedStarts=true;
    std::ifstream file(argv[1]);
    std::string line;std::getline(file,line);
    std::cout<<"seed,arena,group,rotation,standard,reverse,f,reverse_f\n";
    int total=0;
    while(std::getline(file,line)){
        std::replace(line.begin(),line.end(),',',' ');
        std::istringstream row(line);
        std::string name;int seed,map,level,mission,ids[4],group,rot,w,frames;
        if(!(row>>name>>seed>>map>>level>>mission>>ids[0]>>ids[1]>>ids[2]>>ids[3]>>group>>rot>>w>>frames)||name!="four")return 3;
        for(int rev=-1;rev<2;rev++){
            labFixedStarts=rev>=0;
            rng.seed(seed);records={};cpuShow=true;chapter=mission;
            opt={};opt.stage=map;opt.rule=Classic;opt.lives=3;opt.difficulty=level;opt.frequency=1;opt.chaos=true;
            for(int j=0;j<4;j++){slot[j]=ids[rev>0?3-j:j];mode[j]=3;}
            begin();
            // Keep each fighter in their original seat. Only reverse the initial physical spawn assignment.
            if(rev>0)for(int j=0;j<2;j++){std::swap(slot[j],slot[3-j]);std::swap(p[j],p[3-j]);}
            for(int j=0;j<4;j++)if(p[j].k!=ids[j])return 4;
            Keys keys[4]{};
            for(int j=0;scene==Round&&frame<10800&&j<25000;j++)tick(keys);
            if(scene!=Result)return 5;
            if(rev<0&&(winner!=w||frame!=frames))return 6;
            if(!rev){w=winner;frames=frame;}
        }
        std::cout<<seed<<','<<map<<','<<group<<','<<rot<<','<<w<<','<<winner<<','<<frames<<','<<frame<<'\n';
        total++;
    }
    return total==2400?0:7;
}
