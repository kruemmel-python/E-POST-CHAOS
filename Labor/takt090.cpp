// Adapted from Nachtest82/Pruefstand/taktprobe.cpp. Both versions use their real header.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <stdexcept>
using Uint64=std::uint64_t;
using std::max;
struct Display {float refresh_rate=60;} screen;
int r=0,win=0,interval=1;
Uint64 nowNS=0;
bool SDL_GetRenderVSync(int,int* p){*p=interval;return true;}
int SDL_GetDisplayForWindow(int){return 0;}
Display* SDL_GetCurrentDisplayMode(int){return &screen;}
Uint64 SDL_GetTicksNS(){return nowNS;}
void SDL_DelayPrecise(Uint64 n){nowNS+=n;}
void render(){}
bool SDL_RenderPresent(int){return true;}
#include "bildtakt.hpp"
void check(bool b){if(!b)throw std::runtime_error("timing check");}
int main(){
 FrameClock c;nowNS=100000000;check(c.open()&&c.inputDeadline()==107666666);
 c.presented(107666666,109666666,119666666);check(c.inputDeadline()==125083332);
 c.presented(126000000,141000000,142000000);check(c.inputDeadline()==0);
 for(float hz:{50.f,59.94f,60.f,75.f,85.f,120.f,144.f})for(int vs:{0,1}){
    screen.refresh_rate=hz;interval=vs;c.refresh();check(c.work==0&&c.phase==0);
    nowNS=100000000;check(c.open());c.beforeInput();
    bool enabled=vs&&hz>=59.f&&hz<=75.f;
    check(nowNS==100000000+(enabled?c.period-9000000:0));
 }
 std::cout<<"hz,profile,version,frames,missed_refreshes,avg_sample_to_present_ms,avg_present_interval_ms\n";
 for(int hz:{60,75,120,144})for(int profile:{0,1,2})for(int version:{BUILD_NO}){
    interval=1;screen.refresh_rate=float(hz);c.refresh();nowNS=60*c.period;check(c.open());
    auto begin=nowNS, end=nowNS;Uint64 sum=0;
    constexpr int frames=2160;
    for(int i=1;i<=frames;i++){
        c.beforeInput();
        auto sample=nowNS;
        Uint64 work=profile==1?11000000:profile==2&&i%120==0?11000000:3000000;
        auto submit=sample+work;
        end=((submit+c.period-1)/c.period)*c.period;
        c.presented(sample,submit,end);
        sum+=end-sample;
        nowNS=max(end,sample+8000000);
    }
    auto missed=(end-begin)/c.period-frames;
    std::cout<<hz<<','<<profile<<','<<version<<','<<frames<<','<<missed<<','<<double(sum)/frames/1e6<<','<<double(end-begin)/frames/1e6<<'\n';
 }
}
