#pragma once

#include "menue.hpp"
#include "durchsagen.hpp"

#include "orchester.hpp"
SDL_AudioStream* sound=nullptr;
SDL_AudioStream* music=nullptr;
SDL_AudioStream* ambience=nullptr;
void settings::reopenGameAudio(){
    if(ambience)SDL_DestroyAudioStream(ambience);
    ambience=nullptr;
    if(sound)SDL_DestroyAudioStream(sound);
    if(music)SDL_DestroyAudioStream(music);
    sound=music=nullptr;
    auto device=output.resolve(headset);
    if(!device||!SDL_WasInit(SDL_INIT_AUDIO))return;
    SDL_AudioSpec spec{SDL_AUDIO_F32,1,44100};
    sound=SDL_OpenAudioDeviceStream(device,&spec,nullptr,nullptr);
    if(sound)SDL_ResumeAudioStreamDevice(sound);
    spec.channels=2;
    music=SDL_OpenAudioDeviceStream(device,&spec,nullptr,nullptr);
    if(music)SDL_ResumeAudioStreamDevice(music);
    spec={SDL_AUDIO_S16,1,22050};ambience=SDL_OpenAudioDeviceStream(device,&spec,nullptr,nullptr);
    if(ambience)SDL_ResumeAudioStreamDevice(ambience);
}
// Eighth-note sequencer, separate stream so effects don't interrupt the music.
void officeSounds(){
    static std::array<vector<short>,5> bank;
    static float next=0;
    if(!ambience)return;
    const bool office=hub::panel==44||hub::panel==45||hub::panel==48||hub::panel==36;
    if(!wed::account.ambience||!office||muted||!viewOptions.value[6]||online::voiceActive()||settings::visible){
        if(SDL_GetAudioStreamQueued(ambience))SDL_ClearAudioStream(ambience);
        return;
    }
    if(t<next||SDL_GetAudioStreamQueued(ambience)>0)return;
    next=t+7;
    int room=hub::campus::stadt::visible?hub::campus::stadt::place:hub::firm::data.roomId;
    int id=room==2||room==20||room==51?2:room==1?1:room==8||(room>=35&&room<=49)?3:int(t/7)%3==0?4:0;
    auto& clip=bank[id];
    if(clip.empty()){
        const char* base=SDL_GetBasePath();if(!base)return;
        std::ifstream input(std::filesystem::path(reinterpret_cast<const char8_t*>(base))/"assets"/("Buero"+to_string(id)+".pcm"),std::ios::binary);
        clip.resize(66150);
        if(!input.read(reinterpret_cast<char*>(clip.data()),132300)){clip.clear();return;}
    }
    SDL_SetAudioStreamGain(ambience,.035f*viewOptions.value[6]);
    SDL_PutAudioStreamData(ambience,clip.data(),132300);
}
void playMusic(){
    officeSounds();
    if(!music)return;
    if(tatarusBoot()){SDL_ClearAudioStream(music);return;}
    band::open();if(!band::loaded)return;
    static int step=0,lastTrack=-1;
    bool listen=hub::panel==16;
    if(settings::visible||(!opt.music&&!listen)||muted||scene==Pause){SDL_ClearAudioStream(music);return;}
    const int playlist[]={0,1,4,3,2,5,0,0,1,7,3,5,2,2,9,7,6,4,8,10,11,12,13,14,15,16,17,18,19,
        25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35,36,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,100,101,102,103,
    120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139};
    static_assert(std::size(playlist)==arenaCount);
    int key=listen?hub::track:gross::active()?58:hub::panel==36?72+hub::firm::data.roomId%78:hub::panel==38?69:hub::panel==40?96:hub::panel==42?93:hub::panel==22?37:hub::panel==29?56:hub::panel==34?38:scene==Lobby?(hub::firm::season=="Weihnachtspost"?59:0):
        scene==Result?(winner>=0&&p[winner].mode!=3?53:54):rule==Chief?60:modi::nightProject()?65:rule==Cup?57:
        p[0].k==devId&&frame<0?32:
        frame<0?20+p[0].k%5:
        stage==6?clamp(run.custom[3],0,149):playlist[stage];
    key=wed::musicKey(key,listen);
    static std::ifstream own;
    static std::filesystem::path prior;
    static unsigned revision=0;
    if(key!=lastTrack||prior!=saveFile||revision!=hub::musicRevision){
        revision=hub::musicRevision;prior=saveFile;own={};
        if(hub::customMusic&&!saveFile.empty()){
            auto file=saveFile.parent_path()/"Musik"/(to_string(key+1)+".pcm");
            std::error_code ec;
            if(std::filesystem::is_regular_file(file,ec)){
                auto bytes=std::filesystem::file_size(file,ec);
                if(!ec&&bytes>=17640&&bytes<=105840000&&bytes%4==0)own.open(file,std::ios::binary);
            }
        }
        step=0;band::mix.reset();lastTrack=key;SDL_ClearAudioStream(music);}
    if(SDL_GetAudioStreamQueued(music)>37000)return;
    using band::tempo;using band::bass;using band::lead;
    bool intense=scene==Round&&(desk::sheet.peak||(limit>frame&&limit-frame<900));
    int n=int(44100*30/((hub::firm::modded?hub::mods::activePack().bpm:tempo[key])+intense*22));
    int root=bass[key][step/8%4]+key%5-3;
    int motif=hub::firm::modded?hub::mods::activePack().lead[step%8]:lead[key][step%8];
    hub::lyricLine=step/8;
    band::mix.arrange(key,step,n,root,motif,intense,!listen&&scene==Round&&frame<90);
    float gain=viewOptions.value[7]*.047f;
    if(scene==Round&&(slow>0||desk::sheet.peak))gain*=.28f;
    if(hub::cinema::peak())gain=0;
    if(online::voiceActive())gain*=.55f;
    if(own.is_open()){
        std::array<int16_t,8192> pcm{};
        own.read(reinterpret_cast<char*>(pcm.data()),sizeof pcm);
        int samples=int(own.gcount())/2;
        if(samples==0&&own.eof()){own.clear();own.seekg(0);return;}
        if(!own){own.clear();own.seekg(0);if(!own||!samples)own.close();}
        if(samples){
            std::array<float,8192> stereo{};
            for(int i=0;i<samples;++i)stereo[i]=pcm[i]*gain/32768.f;
            SDL_PutAudioStreamData(music,stereo.data(),int(samples*sizeof(float)));
            if(samples<int(pcm.size())){own.clear();own.seekg(0);}
            return;
        }
    }
    auto data=band::mix.render(n,gain);
    SDL_PutAudioStreamData(music,data.data(),int(data.size()*sizeof(float)));
    step=(step+1)%64;
}
void tone(float from,float end,float sec,float gain){
    if(online::rollback::replaying||settings::visible||!sound||muted||!viewOptions.value[6]||SDL_GetAudioStreamQueued(sound)>24000)return;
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
        voice::subtitles::mic.forget();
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
    online::voiceCommands(room&&focus&&online::canTalk());
}
void padChange(SDL_JoystickID id,bool add){
    if(!add)edge::reset();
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
    if(finder::shown)return finder::button(id);
    if(portal::visible&&!portal::device&&id==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)return SDLK_N;
    if(hub::panel==70&&id==SDL_GAMEPAD_BUTTON_BACK)return SDLK_SPACE;
    if(hub::panel==70||combatlab::menu){
        if(id==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)return SDLK_Q;
        if(id==SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)return SDLK_E;
        if(id==SDL_GAMEPAD_BUTTON_WEST)return SDLK_X;
        if(id==SDL_GAMEPAD_BUTTON_NORTH)return SDLK_F6;
    }
    if(portal::visible&&!portal::device&&id==SDL_GAMEPAD_BUTTON_RIGHT_STICK)return SDLK_F1;
    if(bindings::visible){
        if(id==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)return SDLK_F4;
        if(id==SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)return SDLK_F5;
        if(id==SDL_GAMEPAD_BUTTON_WEST)return SDLK_F6;
        if(id==SDL_GAMEPAD_BUTTON_START)return SDLK_F2;
        if(id==SDL_GAMEPAD_BUTTON_BACK||id==SDL_GAMEPAD_BUTTON_EAST)return SDLK_ESCAPE;
        if(id==SDL_GAMEPAD_BUTTON_NORTH)return SDLK_DELETE;
    }else if(portal::visible&&portal::device){
        if(!portal::testing){
            if(id==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)return SDLK_F4;
            if(id==SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)return SDLK_F5;
            if(id==SDL_GAMEPAD_BUTTON_LEFT_STICK)return SDLK_F6;
        }
        if(portal::testing)return id==SDL_GAMEPAD_BUTTON_BACK?SDLK_ESCAPE:0;
        if(id==SDL_GAMEPAD_BUTTON_NORTH)return SDLK_F12;
        if(id==SDL_GAMEPAD_BUTTON_WEST)return SDLK_F3;
    }
    if(scene==Lobby&&(hub::panel==44||hub::panel==45||hub::panel==48)&&!settings::visible){
        if(id==SDL_GAMEPAD_BUTTON_LEFT_STICK)return SDLK_B;
        if(hub::campus::board::open){
            if(id==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)return SDLK_Q;
            if(id==SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)return SDLK_E;
        }
    }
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
#include "tvprogramm.hpp"
#include "dauerwm210.hpp"
#include "test.hpp"
#include "netzcampus.hpp"
#include "netztest.hpp"
#include "bildtakt.hpp"

#include "dauerprobe.hpp"
int play(){
    if(wed::league::workerMode())return wed::league::worker();
    SDL_SetAppMetadata("E-POST CHAOS",gameVersion,"de.kr.epostchaos");
    if(GetEnvironmentVariableW(L"EPOST_COMBAT_AUDIT",nullptr,0))return combatlab::audit();
    if(GetEnvironmentVariableW(L"EPOST_BOARD_DIR",nullptr,0))return hub::campus::board::dedicated();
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
            bindings::file=saveFile.parent_path()/"Tasten.txt";bindings::load();bindings::loadCombat();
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
    if(smoke)std::ofstream("Audiotest.txt")<<"SDL "<<(music&&sound?"OK":"fehlt");
    if(!endurance::duration){
        portal::enabled=true;opt.expanded=true;
        if(!smoke)hub::init();
        hub::resize();portal::enter();
        if(!smoke&&finder::user.use)finder::open();
    }
    if(!smoke&&!endurance::duration)online::station::begin();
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
            if(portal::selection()!=portal::tutorial)return 10;
            // Tutorial is first. Select Quick Play before exercising bindings and pause.
            for(auto key:{SDLK_DOWN,SDLK_RETURN,SDLK_F12,SDLK_RETURN,SDLK_X,SDLK_F2}){
                SDL_Event e{};e.type=SDL_EVENT_KEY_DOWN;e.key.key=key;
                e.key.scancode=key==SDLK_X?SDL_SCANCODE_X:SDL_SCANCODE_UNKNOWN;SDL_PushEvent(&e);
            }
        }
        if(smoke&&step==1){
            if(portal::visible||scene!=Lobby)return 10;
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
        online::station::tick();
        online::syncTour();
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
                case SDL_EVENT_WINDOW_FOCUS_LOST:
                    online::cancelRemoteInput();
                    if(!online::client()){
                        for(int i=0;i<4;i++)if(p[i].mode!=online::remote)edge::cancel(i);
                        if(gross::active())gross::cancel(online::inRoom()?online::hostIndex:0);
                    }
                    settings::preview::stop(true);voice::stop();if(scene==Round&&online::state==online::Off&&!onlyBots())scene=Pause;break;
                case SDL_EVENT_TEXT_INPUT:
                    if(finder::shown){if(e.text.text)finder::text(e.text.text);break;}
                    if(hub::panel==49){if(e.text.text)hub::campus::searchText(e.text.text);break;}
                    if(atelier::visible&&e.text.text)atelier::text(e.text.text);
                    else if(hub::panel&&e.text.text)hub::text(e.text.text);
                    else if(naming&&e.text.text&&validName(draftName+e.text.text))draftName+=e.text.text;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    if(!e.key.repeat){
                        if(finder::shown||hub::panel==49)command(e.key.key);
                        else if(e.key.key==SDLK_F9&&(e.key.mod&SDL_KMOD_CTRL)&&!bindings::visible)hub::tech::telemetry=!hub::tech::telemetry;
                        else if(bindings::visible)bindings::key(e.key.key,e.key.scancode);
                        else command(e.key.key);
                    }
                    break;
                case SDL_EVENT_MOUSE_WHEEL:
                    if(hub::panel==45&&hub::campus::stadt::visible){hub::campus::stadt::zoom(e.wheel.y);break;}
                    if(finder::shown){if(e.wheel.y)finder::key(e.wheel.y>0?SDLK_UP:SDLK_DOWN);break;}
                    if(settings::visible&&settings::choice>=0&&e.wheel.y!=0)
                        settings::key(e.wheel.y>0?SDLK_UP:SDLK_DOWN);
                    else if(scene==Lobby&&hub::campus::board::open&&!settings::visible&&e.wheel.y!=0)
                        hub::key(e.wheel.y>0?SDLK_UP:SDLK_DOWN);
                    break;
                case SDL_EVENT_MOUSE_BUTTON_UP:hub::editor::drag=0;hub::director::drag=false;break;
                case SDL_EVENT_MOUSE_MOTION:
                    if(hub::panel==41&&hub::director::drag){float x,y;SDL_RenderCoordinatesFromWindow(r,e.motion.x,e.motion.y,&x,&y);hub::director::motion(x,y);}
                    if(hub::panel==32&&hub::editor::drag){float x,y;SDL_RenderCoordinatesFromWindow(r,e.motion.x,e.motion.y,&x,&y);hub::editor::motion(x,y);}
                    if(portal::visible&&!finder::shown){float x,y;SDL_RenderCoordinatesFromWindow(r,e.motion.x,e.motion.y,&x,&y);portal::point(x,y,false);}
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:click(e.button.x,e.button.y,e.button.button);break;
                case SDL_EVENT_GAMEPAD_ADDED:padChange(e.gdevice.which,true);break;
                case SDL_EVENT_GAMEPAD_REMOVED:
                    if(pads[0]&&SDL_GetGamepadID(pads[0])==e.gdevice.which){
                        online::cancelRemoteInput();
                        if(gross::active()&&!online::client())gross::cancel(online::inRoom()?online::hostIndex:0);
                    }
                    padChange(e.gdevice.which,false);break;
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
                    if(bindings::visible&&bindings::waiting){
                        if(e.gbutton.button==SDL_GAMEPAD_BUTTON_BACK)bindings::key(SDLK_ESCAPE);
                        else bindings::assign(e.gbutton.button,true);
                        break;
                    }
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
        finder::resume();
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
            if(combatlab::advance(keys)){lag-=dt;continue;}
            hub::previous();academy::local=!online::inRoom()&&!customSession;if(gross::active()&&!online::inRoom()){
                Keys party[8]{};party[0]=guest;gross::tick(party);
            }else online::advance(keys,guest);
            hub::mods::advance();hub::cinema::tickFX();if(!customSession)studio::record();hub::finish();hub::broadcast::tick();wed::advance();hub::broadcast::marathon::advance();lag-=dt;
        }
        course::flushStatus();flushBook();modi::update();hub::update(elapsed);updateCaptions();playMusic();hub::renderFrame(lag/dt);combatlab::draw();wed::overlay();hub::campus::control::studio180::inspectFrame();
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
    if(smoke){
        leben::open(std::filesystem::current_path()/"Fensterprofil");
        leben::Senses inputs{};
        for(int i=0;i<2000&&leben::view.state==-10;++i){SDL_Delay(10);leben::feed(inputs);}
        bool good=leben::view.state>=0&&leben::view.state!=3;
        for(auto& organism:leben::view.values)good&=organism.steps>0&&organism.pulse>0&&organism.synapses>0;
        std::ofstream("Lebensprobe.txt")<<leben::view.state<<" "<<leben::view.values.size()<<" "<<leben::view.values[0].steps;
        leben::close();
        if(!good||leben::out.saved!=1)return 11;
    }
    online::syncTour(true);hub::shutdown();course::flushStatus();flushBook();settings::close();online::shutdownNet();
    if(!smoke&&!settings::file.empty())settings::saveProfile();
    if(music)SDL_DestroyAudioStream(music);
    if(ambience)SDL_DestroyAudioStream(ambience);
    if(sound)SDL_DestroyAudioStream(sound);
    for(auto pad:pads)if(pad)SDL_CloseGamepad(pad);
    clearText();SDL_DestroyRenderer(r);SDL_DestroyWindow(win);SDL_Quit();return 0;
}

