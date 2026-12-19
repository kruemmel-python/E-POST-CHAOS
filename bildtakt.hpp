#pragma once

// Sample input late in the refresh cycle while leaving time for simulation,
// drawing and GPU submission. Never change the fixed simulation step.
struct FrameClock {
    Uint64 phase=0, period=0, work=0;
    bool synced=false;
    void refresh(){
        int interval=0;
        synced=SDL_GetRenderVSync(r,&interval)&&interval==1;
        auto mode=SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(win));
        period=mode&&mode->refresh_rate>0?Uint64(1.0e9/mode->refresh_rate):0;
        phase=work=0;
    }
    Uint64 inputDeadline() const{
        // A late return must not move all subsequent deadlines by the same amount.
        if(!phase||!synced||period<12000000||period>18000000)return 0;
        // Reserve at least 9 ms and react immediately to expensive frames.
        const Uint64 reserve=max<Uint64>(9000000,work+3000000);
        return period<=reserve?0:phase+period-reserve;
    }
    void beforeInput() const{
        const Uint64 now=SDL_GetTicksNS(), due=inputDeadline();
        if(now<due)SDL_DelayPrecise(due-now);
    }
    void presented(Uint64 start,Uint64 submitted,Uint64 end){
        work=max(submitted-start,work*3/4);
        // Recover the refresh phase after a stall without queuing catch-up frames.
        Uint64 correction=0;
        if(period&&phase&&end>phase+period){
            auto late=(end-phase)%period;
            if(late<period/2)correction=late*3/4;
        }
        phase=end-correction;
    }
    bool open(){
        refresh();
        // Submit the first real screen as soon as the renderer is ready.
        render();
        if(!SDL_RenderPresent(r))return false;
        phase=SDL_GetTicksNS();
        return true;
    }
};
