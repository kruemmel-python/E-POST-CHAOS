#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    using namespace hub;
    namespace ca=hub::campus;
    auto& d=firm::data;
    saveFile=std::filesystem::current_path()/"Stempelpass.txt";
    if(std::filesystem::exists(saveFile.parent_path()/"Firma.txt"))return 3;
    int errors=0;
    int reference=-1;
    for(int rate:{60,1,10,100}){
        d=firm::Ledger{};d.minutes=20*60+54;d.elapsedDays=2;d.weather=1;
        d.stock=0;d.morale=0;d.budget=18298;d.output=11440;
        panel=45;ca::resetDay();ca::speed=rate;
        int low=100,high=0,first=-1,previous=d.minutes;
        // At 100x, use 10 ms frames to observe the exact half-hour boundary.
        const int steps=rate==100?100:10;
        for(int i=0;i<3*1440*steps/rate;i++){
            ca::senses(1.f/steps);
            if(first<0&&d.morale>0)first=d.minutes;
            if(d.elapsedDays>=4){low=min(low,d.morale);high=max(high,d.morale);}
            if(d.morale<0||d.morale>100)++errors;
            previous=d.minutes;
        }
        std::cout<<rate<<"x first="<<first<<" range="<<low<<".."<<high<<" final="<<d.morale<<" output="<<d.output<<" time="<<previous<<std::endl;
        if(reference<0)reference=d.morale;
        if(reference!=d.morale)++errors;
        if(first!=1260||low<=0||high<=low||d.output<=11440||d.elapsedDays!=5||previous!=1254)++errors;
    }
    d=firm::Ledger{};ca::resetDay();
    int normal=ca::moraleTarget(0,0);
    if(ca::moraleTarget(0,d.staff)<=normal||ca::moraleTarget(d.staff,0)>=normal)++errors;
    d.stock=0;
    if(ca::moraleTarget(0,0)>=normal)++errors;
    d.salary=8;d.breaks=0;d.coffeePrice=9;d.morale=5;d.minutes=9*60+29;
    ca::elapse();
    std::cout<<"After first poor half hour "<<d.morale<<std::endl;
    if(d.morale!=3)++errors; // a quarter of five rounded up, not an instant strike
    for(int j=0;j<90;j++)ca::elapse();
    std::cout<<"Strike "<<d.morale<<std::endl;
    if(d.morale!=0)++errors;
    d.salary=20;d.breaks=3;d.coffeePrice=1;
    for(int j=0;j<30;j++)ca::elapse();
    std::cout<<"After policy change "<<d.morale<<std::endl;
    if(d.morale<=0)++errors;
    d.morale=100;d.minutes=29;d.salary=40;d.kitchen=10;
    ca::elapse();
    if(d.morale!=100)++errors;
    std::cout<<"Errors "<<errors<<std::endl;
    return errors?1:0;
}
