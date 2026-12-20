#include "../Tatarus/Schnittstelle.hpp"
#include <array>
#include <filesystem>
#include <iostream>
using namespace epclife;
extern "C" int epcStart(int,const wchar_t*,int);
extern "C" int epcTick(const Stimulus*,const Signal*,int,Reading*);
extern "C" int epcExperiment(int,int,Trial*);
extern "C" int epcSave();
extern "C" int epcFinish();
int main(){
    auto path=std::filesystem::current_path()/"TATARUS-150";
    if(std::filesystem::exists(path)||epcStart(version,path.c_str(),100)!=1)return 1;
    std::array<Stimulus,100> senses{};
    std::array<Reading,100> a{},b{};
    if(epcTick(senses.data(),nullptr,0,a.data())!=100)return 2;
    for(int k=0;k<100;k++)if((a[k].restored==1)!=(k<80)||(a[k].steps>1)!=(k<80))return 3;
    std::cout<<"80 restored, 20 new\n";
    Trial t{},u{};
    if(epcExperiment(17,0,&t)||epcExperiment(17,0,&u))return 4;
    int count=0;
    for(int k=0;k<2;k++)for(int i=0;i<10;i++){
        auto x=t.days[k][i],y=u.days[k][i];
        std::cout<<k<<" "<<i+1<<" "<<x.pulse<<" "<<x.goods<<" "<<x.affected<<std::endl;
        if(x.goods!=y.goods||x.pulse!=y.pulse||x.affected!=y.affected||x.initiative!=y.initiative||x.points!=y.points||x.allies!=y.allies||x.conflicts!=y.conflicts)return 5;
        count+=x.affected;
    }
    if(!count||epcTick(senses.data(),nullptr,0,b.data())!=100)return 6;
    for(int k=0;k<100;k++)if(a[k].steps+1!=b[k].steps||a[k].interactions!=b[k].interactions)return 7;
    if(epcSave()||epcFinish()||epcStart(version,path.c_str(),100)!=1||epcTick(senses.data(),nullptr,0,a.data())!=100)return 8;
    for(int k=0;k<100;k++)if(b[k].steps+1!=a[k].steps||a[k].restored!=1)return 9;
    std::cout<<"100 restored, repeated trial identical\n";return epcFinish();
}