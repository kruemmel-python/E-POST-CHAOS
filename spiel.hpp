#pragma once

#include "menue.hpp"
#include "durchsagen.hpp"

SDL_AudioStream* sound=nullptr;
SDL_AudioStream* music=nullptr;
void settings::reopenGameAudio(){
    if(sound)SDL_DestroyAudioStream(sound);
    if(music)SDL_DestroyAudioStream(music);
    sound=music=nullptr;
    auto device=output.resolve(headset);
    if(!device||!SDL_WasInit(SDL_INIT_AUDIO))return;
    SDL_AudioSpec spec{SDL_AUDIO_F32,1,44100};
    sound=SDL_OpenAudioDeviceStream(device,&spec,nullptr,nullptr);
    if(sound)SDL_ResumeAudioStreamDevice(sound);
    music=SDL_OpenAudioDeviceStream(device,&spec,nullptr,nullptr);
    if(music)SDL_ResumeAudioStreamDevice(music);
}
// Eighth-note sequencer, separate stream so effects don't interrupt the music.
void playMusic(){
    if(!music)return;
    if(tatarusBoot()){SDL_ClearAudioStream(music);return;}
    static int step=0,lastTrack=-1;
    bool listen=hub::panel==16;
    if(settings::visible||(!opt.music&&!listen)||muted||scene==Pause){SDL_ClearAudioStream(music);return;}
    const int playlist[]={0,1,4,3,2,5,0,0,1,7,3,5,2,2,9,7,6,4,8,10,11,12,13,14,15,16,17,18,19,
        25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36};
    static_assert(std::size(playlist)==arenaCount);
    int key=listen?hub::track:gross::active()?58:hub::panel==22?37:hub::panel==29?56:hub::panel==34?38:scene==Lobby?(hub::firm::season=="Weihnachtspost"?59:0):
        scene==Result?(winner>=0&&p[winner].mode!=3?53:54):rule==Chief?8:rule==Cup?57:
        p[0].k==devId&&frame<0?32:
        frame<0?20+p[0].k%5:
        stage==6?clamp(run.custom[3],0,59):playlist[stage];
    if(key!=lastTrack){step=0;lastTrack=key;SDL_ClearAudioStream(music);}
    if(SDL_GetAudioStreamQueued(music)>16000)return;
    const int tempo[]={124,105,143,97,128,112,151,134,92,118,117,166,123,136,140,110,126,150,95,137,156,119,123,99,148,
        152, 102, 128, 121, 147, 97, 135, 156, 98, 165, 113, 139, 92, 113, 90, 145, 139, 151, 163, 122, 166, 98, 119, 107, 150, 127, 99, 110, 162, 94, 105, 155, 148, 165, 120};
    const int bass[][4]={{0,5,7,3},{0,-2,3,5},{0,0,6,5},{0,3,-2,-5},{0,7,6,2},
        {0,4,7,9},{0,-1,-5,2},{0,5,9,7},{0,-5,1,3},{0,7,5,4},
        {0,4,7,5},{0,-5,2,-1},{0,7,5,7},{0,-3,5,10},{0,-5,-3,-2},{0,2,4,5},{0,3,-2,7},{0,7,3,2},
        {0,-2,-4,-5},{0,5,4,7},{0,1,6,5},{0,3,5,-2},{0,4,5,9},{0,2,3,-5},{0,7,10,5},
        {0, 3, 10, 5}, {0, -2, 2, -2}, {0, -2, 2, 5}, {0, 3, 2, 3}, {0, -2, 7, 5}, {0, 3, 2, 5}, {0, -5, 10, 3}, {0, -2, 10, 5}, {0, 5, 2, 3}, {0, 5, 10, 5}, {0, 5, 10, 5}, {0, -5, 7, 7}, {0, -2, -3, -2}, {0, 5, 7, -2}, {0, -5, 2, 7}, {0, -5, 2, -2}, {0, -2, 10, -2}, {0, 3, 7, 3}, {0, 3, 7, 5}, {0, -5, -3, -2}, {0, 5, 10, 7}, {0, -5, 10, 3}, {0, -2, 2, 3}, {0, 3, -3, 5}, {0, 3, -3, -2}, {0, -5, 7, 3}, {0, -5, 2, 3}, {0, -2, 2, 7}, {0, 3, -3, -2}, {0, 5, 10, 5}, {0, -2, -3, 5}, {0, 3, 7, 7}, {0, -2, -3, 7}, {0, 5, 2, 3}, {0, -5, -3, 7}};
    const int lead[][8]={{12,19,15,0,22,19,15,10},{12,16,19,24,21,19,14,16},{0,12,15,13,0,19,13,15},
        {19,15,12,0,10,7,10,12},{24,19,0,12,18,14,12,19},{12,12,16,19,21,0,16,14},
        {12,13,19,18,13,24,18,7},{19,21,24,19,26,24,21,24},{7,12,0,13,19,15,12,7},{12,19,24,23,21,16,19,24},
        {12,0,16,19,0,24,21,19},{7,12,7,13,7,15,13,7},{19,19,21,24,0,21,19,16},
        {12,10,0,12,15,19,0,17},{24,19,15,10,7,10,15,19},{16,19,24,0,19,16,14,0},
        {15,12,19,0,22,17,15,12},{12,24,0,22,19,0,14,15},{24,0,23,19,21,0,19,16},
        {19,12,19,14,19,16,17,19},{12,13,18,24,12,13,18,0},{12,0,12,15,17,0,19,22},
        {16,19,21,24,19,21,24,28},{7,10,14,15,14,10,12,0},{24,22,19,0,19,17,12,10},
        {19, 0, 17, 24, 24, 21, 19, 10}, {24, 16, 19, 0, 22, 0, 14, 12}, {12, 16, 17, 0, 22, 24, 19, 12}, {12, 10, 19, 24, 22, 0, 15, 10}, {12, 14, 15, 0, 19, 19, 14, 17}, {24, 0, 19, 10, 19, 0, 14, 17}, {19, 14, 19, 0, 26, 21, 14, 12}, {12, 10, 19, 10, 19, 19, 19, 17}, {24, 15, 19, 10, 19, 19, 16, 17}, {19, 16, 21, 10, 26, 24, 16, 10}, {24, 14, 17, 10, 22, 24, 16, 12}, {12, 14, 21, 0, 26, 24, 15, 7}, {24, 14, 17, 24, 24, 19, 15, 12}, {19, 10, 19, 0, 24, 0, 19, 17}, {12, 10, 21, 12, 24, 0, 19, 17}, {19, 16, 21, 10, 22, 21, 15, 10}, {19, 14, 19, 12, 24, 21, 19, 10}, {12, 16, 19, 0, 19, 19, 19, 17}, {19, 15, 17, 24, 19, 24, 19, 10}, {24, 10, 19, 10, 24, 24, 15, 10}, {24, 0, 19, 10, 19, 24, 19, 10}, {19, 15, 19, 12, 19, 0, 19, 10}, {12, 10, 17, 10, 24, 21, 15, 7}, {12, 10, 19, 0, 19, 21, 15, 17}, {24, 0, 17, 10, 24, 21, 16, 17}, {24, 14, 19, 0, 22, 0, 16, 12}, {24, 10, 19, 12, 24, 19, 15, 12}, {12, 16, 19, 12, 19, 24, 14, 12}, {19, 14, 15, 24, 26, 19, 14, 17}, {12, 15, 19, 12, 26, 19, 16, 7}, {19, 15, 15, 0, 22, 21, 16, 7}, {24, 10, 15, 10, 22, 0, 19, 7}, {24, 10, 15, 10, 19, 21, 19, 7}, {24, 14, 17, 24, 26, 0, 14, 12}, {12, 14, 15, 10, 24, 0, 14, 17}};
    static_assert(std::size(tempo)==60&&std::size(bass)==60&&std::size(lead)==60);
    bool intense=scene==Round&&(desk::sheet.peak||(limit>frame&&limit-frame<900));
    int n=int(44100*30/((hub::firm::modded?hub::mods::activePack().bpm:tempo[key])+intense*22));
    vector<float> data(n);
    auto pitch=[](int semis){return 110.f*std::pow(2.f,semis/12.f);};
    int hero=scene==Lobby||listen?0:p[0].k;
    int root=bass[key][step/8%4]+key%5-3;
    float base=pitch(root);
    int motif=hub::firm::modded?hub::mods::activePack().lead[step%8]:lead[key][(step+hero%8)%8];
    float note=pitch(root+motif+12+hero/8);
    for(int j=0;j<n;j++){
        float u=float(j)/n,a=j*tau/44100.f;
        float kick=step%(intense?2:4)==0?.085f*sin(a*(94-64*u))*std::exp(-u*11):0;
        float hihat=step%2?.016f*sin(a*6301+7*sin(a*3018))*std::exp(-u*19):0;
        float leadSound=(motif?.026f:0)*(sin(a*note)+.33f*sin(a*note*(2+key%3)))*std::exp(-u*(2+key%4));
        if(scene==Round&&!listen){
            if(frame<180)kick*=.4f;
            if(p[0].stress>=100||p[1].stress>=100)leadSound+=.014f*sin(a*note*.75f)*sin(tau*u*.5f);
            if(rule==Chief||p[0].k==p[1].k)leadSound+=.013f*sin(a*base*1.5f)*std::exp(-u*2);
        }
        if(intense)leadSound+=.012f*sin(a*note*.5f)*sin(2*tau*u);
        if(step>=32)leadSound+=.011f*sin(a*base*3)*sin(tau*u*.5f);
        float low=.042f*sin(a*base*(step%4==3?2:1));
        data[j]=viewOptions.value[7]*.1f*(kick+hihat+leadSound+low)*min(1.f,j/93.f)*min(1.f,(n-j)/465.f);
    }
    SDL_PutAudioStreamData(music,data.data(),n*sizeof(float));step=(step+1)%64;
}
void tone(float from,float end,float sec,float gain){
    if(settings::visible||!sound||muted||!viewOptions.value[6]||SDL_GetAudioStreamQueued(sound)>24000)return;
    if(gain==.18f&&SDL_GetAudioStreamQueued(sound)>5500)SDL_ClearAudioStream(sound);
    int n=int(sec*44100);
    vector<float> data(n);
    float phase=0;
    for(int i=0;i<n;i++){
        float f=float(i)/n;
        phase+=tau*(from+(end-from)*f)/44100;
        float wave=sin(phase)+.3f*sin(phase*2);
        if(gain==.18f){
            float noise=(int(scramble(unsigned(i))%2001)-1000)*.001f;
            if(from>=680)wave=noise*.8f+.3f*wave;
            else if(from<210)wave=wave*.8f+noise*.42f;
            else wave*=f<.23f||f>.5f?1.f:.18f;
        }
        data[i]=viewOptions.value[6]*.1f*gain*(1-f)*min(1.f,i/115.f)*wave;
    }
    SDL_PutAudioStreamData(sound,data.data(),n*sizeof(float));
}
void hub::crowdSound(bool cheer){
    if(muted||!sound||!display::activeFX(display::Crowd)||settings::visible||online::voiceActive()||SDL_GetAudioStreamQueued(sound)>10000)return;
    std::array<float,19600> samples{};float filtered=0;
    for(int j=0;j<int(samples.size());j++){
        float f=j/19600.f,a=tau*j/44100.f;
        filtered=filtered*.77f+.23f*(int(scramble(j+95)%2001)-1000)*.001f;
        float roar=0;for(int u=0;u<7;u++)roar+=sin(a*((cheer?320:158)+u*9+(cheer?48:-19)*f));
        samples[j]=(.006f*roar+filtered*(cheer?.13f:.06f))*sin(f*3.14159f)*viewOptions.value[6]*.1f;
    }
    SDL_PutAudioStreamData(sound,samples.data(),sizeof(samples));
}
void headset(){
    if(settings::visible){
        settings::preview::update(SDL_GetKeyboardFocus()==win&&!quit);
        return;
    }
    const bool* keyboard=SDL_GetKeyboardState(nullptr);
    bool pressed=keyboard[bindings::current[bindings::talk]],padHeld=false;
    for(auto pad:pads)if(pad&&bindings::padKey(pad,bindings::current[20]))padHeld=true;
    bool shortcut=!voice::automatic&&pressed&&(SDL_GetModState()&(SDL_KMOD_CTRL|SDL_KMOD_ALT|SDL_KMOD_GUI));
    bool focus=SDL_GetKeyboardFocus()==win&&!shortcut&&!quit&&!bindings::visible;
    bool room=online::state==online::Guest||(online::host()&&online::people()>0);
    voice::capture(room&&online::canTalk(),focus,pressed||padHeld,online::sendAudio);
}
void padChange(SDL_JoystickID id,bool add){
    for(auto& pad:pads)if(pad && SDL_GetGamepadID(pad)==id){
        if(!add){
            SDL_CloseGamepad(pad);pad=nullptr;
            bool alive=true;
            for(int i=0;i<4;i++)if(mode[i]==int(&pad-pads)+4&&council::eligible(i))alive=false;
            if(scene==Round&&!online::client()&&!onlyBots()&&alive)scene=Pause;
            info("Gamepad getrennt");
        }
        return;
    }
    if(add)for(auto& pad:pads)if(!pad){pad=SDL_OpenGamepad(id);return;}
}
SDL_Keycode mapped(int id){
    if(portal::visible||hub::panel>=22||modi::visible||atelier::visible){
        if(id==SDL_GAMEPAD_BUTTON_BACK)return SDLK_ESCAPE;
        if(id==SDL_GAMEPAD_BUTTON_NORTH)return atelier::visible?SDLK_F2:SDLK_F6;
        if(id==SDL_GAMEPAD_BUTTON_LEFT_STICK)return SDLK_F10;
        if(id==SDL_GAMEPAD_BUTTON_RIGHT_STICK)return SDLK_X;
    }
    if(settings::visible){
        if(id==SDL_GAMEPAD_BUTTON_EAST)return SDLK_ESCAPE;
        if(id==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER||id==SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)return SDLK_TAB;
    }
    if(scene==Lobby&&!settings::visible&&!online::inRoom()&&id==SDL_GAMEPAD_BUTTON_BACK&&(!page||page==1))return SDLK_F9;
    if(((scene==Lobby&&!page)||scene==Pause||online::panel)&&!settings::visible&&id==SDL_GAMEPAD_BUTTON_LEFT_STICK)return SDLK_O;
    if(scene==Result&&id==SDL_GAMEPAD_BUTTON_NORTH)return SDLK_F3;
    if(settings::visible&&id==SDL_GAMEPAD_BUTTON_NORTH)return SDLK_F2;
    if(scene==Pause&&course::step>=0&&id==SDL_GAMEPAD_BUTTON_WEST)return SDLK_R;
    if(restartAsk){
        if(id==SDL_GAMEPAD_BUTTON_WEST)return SDLK_R;
        if(id==SDL_GAMEPAD_BUTTON_NORTH)return SDLK_N;
    }
    if(page==2&&!naming){
        if(id==SDL_GAMEPAD_BUTTON_BACK)return SDL_Keycode(SDLK_1+(selectedPlan+1)%5);
        if(id==SDL_GAMEPAD_BUTTON_NORTH)return SDLK_L;
        if(id==SDL_GAMEPAD_BUTTON_RIGHT_STICK)return SDLK_DELETE;
    }
    switch(id){
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT:return SDLK_LEFT;
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:return SDLK_RIGHT;
        case SDL_GAMEPAD_BUTTON_DPAD_UP:return SDLK_UP;
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN:return SDLK_DOWN;
        case SDL_GAMEPAD_BUTTON_SOUTH:return SDLK_RETURN;
        case SDL_GAMEPAD_BUTTON_EAST:return scene==Pause?SDLK_Q:SDLK_ESCAPE;
        case SDL_GAMEPAD_BUTTON_WEST:return SDLK_SPACE;
        case SDL_GAMEPAD_BUTTON_NORTH:return SDLK_F1;
        case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:return scene==Result?SDLK_R:page==2?SDLK_E:SDLK_TAB;
        case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:return page==2?SDLK_Q:SDLK_TAB;
        case SDL_GAMEPAD_BUTTON_START:return scene==Lobby||scene==Result?SDLK_RETURN:SDLK_ESCAPE;
        default:return 0;
    }
}
#include "steuergriffe.hpp"
Keys readControls(int m){
    const bool* b=SDL_GetKeyboardState(nullptr);
    if(m==1||m==2)return bindings::keyboard(m-1,b);
    if(m<4||m>7||!pads[m-4])return {};
    auto pad=pads[m-4];
    auto held=[pad](SDL_GamepadButton k){return SDL_GetGamepadButton(pad,k);};
    auto action=[&](int i){return bindings::padKey(pad,bindings::current[bindings::padStart+i]);};
    int a=SDL_GetGamepadAxis(pad,SDL_GAMEPAD_AXIS_LEFTX);
    return {(a>10000||held(SDL_GAMEPAD_BUTTON_DPAD_RIGHT))-(a< -10000||held(SDL_GAMEPAD_BUTTON_DPAD_LEFT)),
        action(0),action(1),action(2),action(4),action(3)};
}
#include "test.hpp"
#include "netztest.hpp"
#include "bildtakt.hpp"

#include "dauerprobe.hpp"
int play(){
    SDL_SetAppMetadata("E-POST CHAOS",gameVersion,"de.kr.epostchaos");
    if(SDL_getenv("EPOST_TEST"))return testGame();
    if(auto job=SDL_getenv("EPOST_NET_TEST"))return networkTest(job);
    const bool smoke=SDL_getenv("EPOST_WINDOW_TEST")!=nullptr;
    if(!smoke)FreeConsole();
    rng.seed((unsigned)SDL_GetPerformanceCounter());
    if(!SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMEPAD))return 1;
    if(!endurance::open())return 9;
    if(!smoke&&!endurance::duration){
        if(char* dir=SDL_GetPrefPath("KR","EPostChaos")){
            saveFile=std::filesystem::path(reinterpret_cast<const char8_t*>(dir))/"Stempelpass.txt";SDL_free(dir);readBook();
            bindings::file=saveFile.parent_path()/"Tasten.txt";bindings::load();
            settings::file=saveFile.parent_path()/"Optionen.txt";settings::loadProfile();
        }else saveFailed=true;
    }
    SDL_Rect bounds{0,0,1440,900};
    SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(),&bounds);
    int w=min(1280,min(bounds.w-60,(bounds.h-88)*16/9));
    if(!SDL_CreateWindowAndRenderer("E-POST CHAOS - Feierabend oder Eskalation!",w,w*9/16,
          SDL_WINDOW_RESIZABLE|(smoke||endurance::duration?SDL_WINDOW_HIDDEN:0),&win,&r)){
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"E-POST CHAOS",SDL_GetError(),nullptr);
        SDL_Quit();return 2;
    }
    SDL_SetWindowMinimumSize(win,640,360);
    SDL_SetRenderLogicalPresentation(r,1280,720,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    SDL_SetRenderVSync(r,1);
    if(full&&!SDL_SetWindowFullscreen(win,true))full=false;
    if(SDL_InitSubSystem(SDL_INIT_AUDIO)){
        settings::input.refresh();settings::output.refresh();
        settings::reopenGameAudio();
        if(!sound||!music)info("Audioausgabe prüfen   /   O   Einstellungen");
    }
    Keys previous[4]{},previousGuest{};
    Speaker speaker;
    speaker.open();
    if(smoke){
        speech=false;
        std::ofstream("Audiotest.txt")<<"SAPI "<<(speaker.voice?"OK":"fehlt")<<"  SDL "<<(music&&sound?"OK":"fehlt");
    }
    if(!endurance::duration){
        portal::enabled=true;opt.expanded=true;
        if(!smoke)hub::init();
        hub::resize();portal::enter();
    }
    FrameClock clock;
    if(!clock.open())info("Bildausgabe prüfen");
    if(smoke){
        if(!portal::visible)return 10;
        hub::renderFrame(0);
        auto startup=SDL_RenderReadPixels(r,nullptr);
        if(!startup||!SDL_SavePNG(startup,"Hauptmenue.png"))return 10;
        SDL_DestroySurface(startup);
    }
    Uint64 last=SDL_GetTicksNS();
    double lag=0;
    int step=0;
    int stickH=0,stickV=0;
    while(!quit){
        clock.beforeInput();endurance::update();
        if(smoke&&step==0){
            for(auto key:{SDLK_RETURN,SDLK_F12,SDLK_RETURN,SDLK_X,SDLK_F2}){
                SDL_Event e{};e.type=SDL_EVENT_KEY_DOWN;e.key.key=key;
                e.key.scancode=key==SDLK_X?SDL_SCANCODE_X:SDL_SCANCODE_UNKNOWN;SDL_PushEvent(&e);
            }
        }
        if(smoke&&step==1){
            for(auto key:{SDLK_O,SDLK_TAB,SDLK_TAB,SDLK_ESCAPE}){
                SDL_Event e{};e.type=SDL_EVENT_KEY_DOWN;e.key.key=key;SDL_PushEvent(&e);
            }
        }
        if(smoke && (step==2||step==15||step==18||step==20)){
            SDL_Event e{};
            e.type=step==20?SDL_EVENT_QUIT:SDL_EVENT_KEY_DOWN;
            e.key.key=step==2?SDLK_RETURN:SDLK_ESCAPE;
            SDL_PushEvent(&e);
        }
        Uint64 now=SDL_GetTicksNS();
        double elapsed=min(.1,double(now-last)*1e-9);last=now;
        if(scene!=Pause)t+=elapsed;
        lag+=elapsed*modi::rate()*hub::cinema::speed();
        online::poll();
        if(online::openWorld){online::openWorld=false;portal::visible=false;hub::open(22);}
        if(hub::panel==22&&(scene!=Lobby||gross::active()))hub::panel=0;
        if(hub::panel!=22&&online::inRoom())online::worldPosition(-1,0,0,0);
        if(scene!=Lobby)biography=false;
        if(scene!=Lobby&&scene!=Pause)bindings::visible=false;
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            switch(e.type){
                case SDL_EVENT_QUIT:quit=true;break;
                case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:if(portal::enabled)hub::resize();break;
                case SDL_EVENT_WINDOW_DISPLAY_CHANGED:
                case SDL_EVENT_WINDOW_ENTER_FULLSCREEN:
                case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:
                case SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED:clock.refresh();break;
                case SDL_EVENT_RENDER_TARGETS_RESET:discardSkyline();clock.refresh();break;
                case SDL_EVENT_RENDER_DEVICE_RESET:hub::discard();clearText();clock.refresh();break;
                case SDL_EVENT_AUDIO_DEVICE_ADDED:case SDL_EVENT_AUDIO_DEVICE_REMOVED:settings::refresh();break;
                case SDL_EVENT_WINDOW_FOCUS_LOST:settings::preview::stop(true);voice::stop();if(scene==Round&&online::state==online::Off&&!onlyBots())scene=Pause;break;
                case SDL_EVENT_TEXT_INPUT:
                    if(atelier::visible&&e.text.text)atelier::text(e.text.text);
                    else if(hub::panel&&e.text.text)hub::text(e.text.text);
                    else if(naming&&e.text.text&&validName(draftName+e.text.text))draftName+=e.text.text;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    if(!e.key.repeat){
                        if(bindings::visible)bindings::key(e.key.key,e.key.scancode);
                        else command(e.key.key);
                    }
                    break;
                case SDL_EVENT_MOUSE_WHEEL:
                    if(settings::visible&&settings::choice>=0&&e.wheel.y!=0)
                        settings::key(e.wheel.y>0?SDLK_UP:SDLK_DOWN);
                    break;
                case SDL_EVENT_MOUSE_BUTTON_UP:hub::editor::drag=0;break;
                case SDL_EVENT_MOUSE_MOTION:
                    if(hub::panel==32&&hub::editor::drag){float x,y;SDL_RenderCoordinatesFromWindow(r,e.motion.x,e.motion.y,&x,&y);hub::editor::motion(x,y);}
                    if(portal::visible){float x,y;SDL_RenderCoordinatesFromWindow(r,e.motion.x,e.motion.y,&x,&y);portal::point(x,y,false);}
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:click(e.button.x,e.button.y,e.button.button);break;
                case SDL_EVENT_GAMEPAD_ADDED:padChange(e.gdevice.which,true);break;
                case SDL_EVENT_GAMEPAD_REMOVED:padChange(e.gdevice.which,false);break;
                case SDL_EVENT_GAMEPAD_AXIS_MOTION:
                    if(scene==Lobby&&hub::panel!=22&&!bindings::visible&&
                        (e.gaxis.axis==SDL_GAMEPAD_AXIS_LEFTX||e.gaxis.axis==SDL_GAMEPAD_AXIS_LEFTY)){
                        bool vertical=e.gaxis.axis==SDL_GAMEPAD_AXIS_LEFTY;
                        auto& lastDirection=vertical?stickV:stickH;
                        if(abs(e.gaxis.value)<9000)lastDirection=0;
                        if(abs(e.gaxis.value)>19999){
                            int direction=e.gaxis.value>0?1:-1;
                            if(lastDirection!=direction)command(vertical?(direction>0?SDLK_DOWN:SDLK_UP):(direction>0?SDLK_RIGHT:SDLK_LEFT));
                            lastDirection=direction;
                        }
                    }
                    if(bindings::visible&&bindings::waiting&&e.gaxis.value>20000){
                        if(e.gaxis.axis==SDL_GAMEPAD_AXIS_LEFT_TRIGGER)bindings::assign(bindings::lt,true);
                        if(e.gaxis.axis==SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)bindings::assign(bindings::rt,true);
                    }
                    break;
                case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
                    if(bindings::visible&&bindings::waiting){bindings::assign(e.gbutton.button,true);break;}
                    if(scene==Round&&!online::panel&&!modi::visible){
                        bool spectator=false;
                        for(int i=0;i<4;i++)if(mode[i]>=4&&mode[i]<=7&&pads[mode[i]-4]&&
                            SDL_GetGamepadID(pads[mode[i]-4])==e.gbutton.which&&council::eligible(i))spectator=true;
                        if(spectator)break;
                        if(course::step>=0&&e.gbutton.button==SDL_GAMEPAD_BUTTON_BACK)command(SDLK_TAB);
                        if(e.gbutton.button==SDL_GAMEPAD_BUTTON_START)command(SDLK_ESCAPE);
                    }else command(mapped(e.gbutton.button));
                    break;
            }
        }
        if(!endurance::duration)headset();
        while(lag>=dt){
            Keys keys[4]{};
            for(int i=0;i<4;i++){
                Keys k=readControls(mode[i]);
                keys[i]=griffe::read(i,k,previous[i]);
                previous[i]=k;
            }
            Keys local=readControls(1);
            if(pads[0]){
                auto g=readControls(4);if(g.move)local.move=g.move;
                local.jump|=g.jump;local.hit|=g.hit;local.special|=g.special;
                local.guard|=g.guard;local.heavy|=g.heavy;
            }
            Keys guest=griffe::read(4,local,previousGuest);
            previousGuest=local;
            if(settings::visible||endurance::duration||(!smoke&&SDL_GetKeyboardFocus()!=win)){std::fill_n(keys,4,Keys{});guest={};}
            hub::previous();academy::local=!online::inRoom()&&!customSession;if(gross::active()&&!online::inRoom()){
                Keys party[8]{};party[0]=guest;gross::tick(party);
            }else online::advance(keys,guest);
            hub::mods::advance();hub::cinema::tickFX();if(!customSession)studio::record();hub::finish();hub::broadcast::tick();lag-=dt;
        }
        flushBook();modi::update();hub::update(elapsed);speaker.update();playMusic();hub::renderFrame(lag/dt);
        if(smoke){
            if(step==0&&(bindings::visible||bindings::current[0]!=SDL_SCANCODE_X))return 7;
            if(step==4)frame=10;
            if(step==12){
                auto shot=SDL_RenderReadPixels(r,nullptr);
                if(!shot||!SDL_SavePNG(shot,"Fenstertest.png"))return 5;
                SDL_DestroySurface(shot);
            }
            if((step==16&&scene!=Pause)||(step==19&&scene!=Round)||step>21)return 6;
            ++step;
        }
        auto submitted=SDL_GetTicksNS();
        const bool shown=SDL_RenderPresent(r);
        auto end=SDL_GetTicksNS();
        if(shown)clock.presented(now,submitted,end);else{hub::tech::log(SDL_GetError());clock.refresh();}
        auto used=end-now;
        Uint64 minimum=clock.synced&&clock.period?min<Uint64>(8000000,clock.period*8/10):8000000;
        if(hub::tech::cap)minimum=1000000000ULL/hub::tech::limits[hub::tech::cap];
        if(used<minimum)SDL_DelayPrecise(minimum-used);
    }
    hub::shutdown();flushBook();settings::close();online::shutdownNet();
    if(!smoke&&!settings::file.empty())settings::saveProfile();
    if(music)SDL_DestroyAudioStream(music);
    if(sound)SDL_DestroyAudioStream(sound);
    for(auto pad:pads)if(pad)SDL_CloseGamepad(pad);
    clearText();SDL_DestroyRenderer(r);SDL_DestroyWindow(win);SDL_Quit();return 0;
}

