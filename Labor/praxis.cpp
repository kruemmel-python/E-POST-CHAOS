#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
#include <iostream>
int main(){
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
    if(!SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_GAMEPAD))return 2;
    if(!SDL_CreateWindowAndRenderer("E-POST Messung",1280,720,SDL_WINDOW_HIDDEN|SDL_WINDOW_HIGH_PIXEL_DENSITY,&win,&r))return 3;
    SDL_SetRenderLogicalPresentation(r,1280,720,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    if(!SDL_SetRenderVSync(r,1))return 5;
    std::ofstream out("Praxis.log");
    out<<"SDL "<<SDL_GetRendererName(r)<<" scale "<<SDL_GetWindowDisplayScale(win)<<" frequency "<<SDL_GetPerformanceFrequency()<<"\n";
    int failures=0;
    auto expect=[&](bool ok,const char* desc){out<<(ok?"OK ":"FEHLER ")<<desc<<std::endl;if(!ok)++failures;};
    FrameClock timing;
    timing.synced=true;timing.period=16666666;timing.phase=100000000;
    expect(timing.inputDeadline()==107666666,"Eingabefenster bei 60 Hz");
    timing.presented(107666666,109666666,119666666);
    expect(timing.inputDeadline()==125083332,"Takt nach verspaeteter Ausgabe");
    timing.presented(126000000,141000000,142000000);
    expect(!timing.inputDeadline(),"Kein Warten bei teurem Bild");
    timing.work=0;timing.period=8333333;
    expect(!timing.inputDeadline(),"Kein Zusatzlimit bei 120 Hz");
    timing.period=16666666;timing.synced=false;
    expect(!timing.inputDeadline(),"Kein Zusatztakt ohne VSync");
    auto reset=[](){
        opt={};opt.stage=5;opt.frequency=0;opt.chaos=false;chapter=0;cpuShow=false;saveFile.clear();
        for(int i=0;i<4;i++){mode[i]=1;slot[i]=0;}
        begin();frame=5;for(auto& x:p){x.y=535;x.ground=0;}
    };
    reset();gathering=true;
    hit(1,-1,12,92,false,0);hit(1,1,12,92,false,2);resolveContacts();gathering=false;
    expect(p[1].vx==0&&p[1].stress==24&&p[1].last==-1&&run.stats[0].hits==1&&run.stats[2].hits==1,"Gegenimpuls und geteilte Urheberschaft");
    fall(1);expect(!run.stats[2].kos&&!run.stats[0].kos,"Keine doppelte Gutschrift");
    reset();gathering=true;hit(1,1,8,90,false,0);hit(1,1,12,103,false,2);resolveContacts();gathering=false;
    fall(1);expect(run.stats[2].kos==1&&!run.stats[0].kos,"Eindeutiger staerkster Kontakt");
    reset();rule=Chief;run.chief.health=run.chief.maximum=100;gathering=true;bossDamage=0;
    for(int j=0;j<4;j++)objectiveHit(j,640,411,60,55,10,p[j].mask);
    gathering=false;applyBossHit(bossDamage);
    expect(run.chief.health==60&&run.stats[3].hits==1&&run.stats[0].hits==1,"Vier gleichzeitige Bosstreffer");
    reset();mode[2]=mode[3]=0;mode[0]=1;mode[1]=2;opt.stage=5;begin();frame=50;Keys idle[4]{};
    for(int j=0;j<14;j++)tick(idle);
    command(SDLK_ESCAPE);command(SDLK_ESCAPE);expect(scene==Round,"Pause und Fortsetzen");
    p[1].hp=1;p[1].x=-100;tick(idle);command(SDLK_R);tick(idle);expect(scene==Replay,"Rueckblick");stopFilm();
    command(SDLK_RETURN);expect(scene==Round&&p[1].hp==3,"Revanche mit zwei Tastaturen");
    command(SDLK_ESCAPE);command(SDLK_Q);expect(scene==Lobby,"Schichtplan nach Abbruch");
    for(int n=1;n<=4;n++){
        bool fair=true;int count=0,minWarn=999;std::unordered_map<string,int> sequences;
        for(int seed=1;seed<=25;seed++){
            reset();rng.seed(seed);opt.rule=Chief;opt.stage=5;opt.lives=5;
            for(int j=0;j<4;j++)mode[j]=j<n?3:0;
            begin();frame=0;int last=-1,warningFrame=-1;string seq;
            for(int j=0;j<10800&&scene==Round;j++){
                int previous=run.chief.cycle,action=run.chief.action;
                tick(idle);
                if(run.chief.cycle==90&&previous!=90)warningFrame=frame;
                if(previous>run.chief.cycle){
                    minWarn=min(minWarn,frame-warningFrame);
                    fair&=action!=last&&warningFrame>0&&frame-warningFrame>=54;
                    last=action;seq+=char(48+action);count++;
                }
            }
            sequences[seq]++;
        }
        out<<"players "<<n<<" patterns "<<sequences.size()<<" attacks "<<count<<" minWarning "<<minWarn<<"\n";
        expect(fair&&sequences.size()>1&&count>0,"Boss Vorlauf und Wiederholung");
    }
    reset();mode[0]=1;mode[1]=2;mode[2]=mode[3]=0;
    int distinct=0;
    for(int k=0;k<castSize;k++){
        slot[0]=k;begin();frame=2;p[0].super=100;movePlayer(0,{0,false,false,true});
        auto packet=online::makeView();
        if(online::receiveView(packet)&&p[0].move==6&&p[0].attack==42&&p[0].k==k)distinct++;
    }
    expect(distinct==castSize,"Alle Finalzustaende im Netz");
    SDL_VirtualJoystickDesc desc{};SDL_INIT_INTERFACE(&desc);
    desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    desc.name="EPOST Lab";
    for(int rep=0;rep<2;rep++){
        auto id=SDL_AttachVirtualJoystick(&desc);
        padChange(id,true);bool present=pads[0]!=nullptr;
        scene=Round;padChange(id,false);SDL_DetachVirtualJoystick(id);
        expect(present&&!pads[0]&&scene==Pause,"Virtuelles Pad an, ab und Pause");
    }
    Speaker singer;
    // Start from the actual lobby. No fight, sound or replay frame is pre-rendered.
    scene=Lobby;
    portal::enabled=true;hub::resize();portal::enter();
#ifndef BASIS
    leben::open(std::filesystem::current_path());
#endif
    FrameClock clock;
    const auto cold=SDL_GetTicksNS();
    if(!clock.open()||!clock.synced)return 6;
    auto previousPresent=SDL_GetTicksNS();
    out<<"VSync 1 period_ns "<<clock.period<<" initial_screen_ns "<<previousPresent-cold<<std::endl;
    std::ofstream data("Bilderzeit.csv");data<<"step,scene,tick_us,render_us,present_us,working_bytes,fx,voice\n";
    for(int j=0;j<4;j++){slot[j]=j+4;mode[j]=3;}
    portal::visible=false;
    opt={};opt.rule=Clocked;opt.seconds=180;opt.frequency=2;opt.stage=4;begin();frame=1;
    voice::Frame sample{};for(int n=0;n<voice::samples;n++)sample[n]=Sint16(3000*sin(tau*n/50));
    string audio=voice::encode(sample);settings::reopenGameAudio();
    std::ofstream intervals("Bildabstand.csv");
    intervals<<"step,interval_ns,pace_ns,input_ns,active_ns,present_ns\n";
    for(int k=0;k<2160;k++){
        auto start=SDL_GetTicksNS();
        clock.beforeInput();
        auto input=SDL_GetTicksNS();
        SDL_PumpEvents();
        if(k==1560)startFilm();
        bool talk=k>=780;
        if(talk&&k%6!=0)for(int j=1;j<=3;j++)voice::play(j,audio.data()+1);
        auto a=SDL_GetTicksNS();hub::previous();tick(idle);studio::record();auto b=SDL_GetTicksNS();t+=dt;
#ifndef BASIS
        hub::campus::senses(dt);
#endif
        playMusic(singer);hub::renderFrame(.5f);
        auto c=SDL_GetTicksNS();if(!SDL_RenderPresent(r))return 7;auto d=SDL_GetTicksNS();
        clock.presented(input,c,d);
        intervals<<k<<','<<d-previousPresent<<','<<input-start<<','<<a-input<<','<<d-a<<','<<d-c<<'\n';
        previousPresent=d;
        PROCESS_MEMORY_COUNTERS mem{};K32GetProcessMemoryInfo(GetCurrentProcess(),&mem,sizeof(mem));
        data<<k<<','<<scene<<','<<(b-a)/1000.<<','<<(c-b)/1000.<<','<<(d-c)/1000.<<','<<mem.WorkingSetSize<<','<<fx.size()<<','<<talk<<'\n';
    }
    int interval=0;expect(SDL_GetRenderVSync(r,&interval)&&interval==1,"VSync 1 bis zum letzten Bild");
    expect(scene==Replay,"Lastprobe Vierer mit Replay");
    expect(band::loaded,"Sampler geladen");
#ifndef BASIS
    auto &life=leben::view;
    out<<"Organismen "<<life.values.size()<<" Schritte "<<life.values[0].steps<<" Letzte CPU-ms "<<life.spent<<std::endl;
    for(auto& m:life.values)expect(m.steps>0&&m.pulse>0&&m.steps==life.values[0].steps,"Organismus aktiv");
    leben::close();
#endif
    voice::reset();if(sound)SDL_DestroyAudioStream(sound);if(music)SDL_DestroyAudioStream(music);
    clearText();SDL_DestroyRenderer(r);SDL_DestroyWindow(win);SDL_Quit();return failures?4:0;
}
