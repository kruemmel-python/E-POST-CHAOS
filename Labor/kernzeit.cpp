#include "core.inc"
#include <iostream>
unsigned long long threadTime(){
    FILETIME creation,finish,kernel,user;
    if(!GetThreadTimes(GetCurrentThread(),&creation,&finish,&kernel,&user))exit(2);
    auto ticks=[](FILETIME f){return (static_cast<unsigned long long>(f.dwHighDateTime)<<32)+f.dwLowDateTime;};
    return ticks(kernel)+ticks(user);
}
int main(){
    opt={};opt.stage=4;opt.rule=Clocked;opt.seconds=180;opt.frequency=2;
    for(int j=0;j<4;j++){mode[j]=3;slot[j]=j*3;}
    Keys idle[4]{};
    std::cout<<"group,steps,thread_us_per_step,cycles_per_step\n";
    for(int n=0;n<100;n++){
        rng.seed(30001+n);begin();frame=0;
        unsigned long long before,after;
        if(!QueryThreadCycleTime(GetCurrentThread(),&before))return 3;
        auto t=threadTime();
        int steps=0;
        while(scene==Round&&steps<16000){tick(idle);steps++;}
        auto u=threadTime();
        if(!QueryThreadCycleTime(GetCurrentThread(),&after)||scene!=Result)return 4;
        std::cout<<n<<","<<steps<<","<<double(u-t)/10/steps<<","<<double(after-before)/steps<<"\n";
    }
}
