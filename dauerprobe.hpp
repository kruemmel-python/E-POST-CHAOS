#pragma once
// Only entered by an explicit opt-in with an isolated, empty working directory.
namespace endurance {
int duration=0;
Uint64 start=0,stamp=0,change=0,frames=0,outAt=0,resultAt=0;
int cycle=-1,phase=0;
std::ofstream logFile;
bool open(){
    auto env=SDL_getenv("EPOST_LANGTEST");
    if(!env)return true;
    duration=SDL_atoi(env);
    if(duration<10||duration>86400||std::filesystem::exists("Dauer.csv"))return false;
    logFile.open("Dauer.csv");
    logFile<<"ms,images,cycle,rule,stage,scene,frame,audio_bytes,music_bytes,first_out_ms,result_ms,next_ms\n";
    start=SDL_GetTicks();stamp=start;return bool(logFile);
}
void record(Uint64 now,Uint64 next=0){
    logFile<<now-start<<','<<frames<<','<<cycle<<','<<opt.rule<<','<<stage<<','<<scene<<','<<frame<<','
        <<(sound?SDL_GetAudioStreamQueued(sound):-1)<<','<<(music?SDL_GetAudioStreamQueued(music):-1)
        <<','<<outAt<<','<<resultAt<<','<<next<<std::endl;
    stamp=now;
}
void update(){
    if(!duration)return;
    ++frames;auto now=SDL_GetTicks();
    if(now-start>=Uint64(duration)*1000){record(now);quit=true;return;}
    if(now-stamp>=1000)record(now);
    if(scene==Round&&course::step<0&&p[0].mode==1&&!p[0].hp&&!outAt)outAt=now-start;
    if(outAt&&council::eligible(0)&&frame>=council::panel.next[0])
        council::accept(0,desk::sheet.id,council::panel.action[0]+1,1+frame%7);
    if(scene==Result){
        if(!resultAt){resultAt=now-start;record(now);}
        if(!phase){startFilm();phase=1;return;}
        if(phase==1){command(SDLK_RETURN);phase=2;change=now;return;}
        scene=Lobby;
    }
    if(scene==Replay)return;
    if(phase==2&&resultAt&&scene==Round&&frame>0){record(now,now-start);outAt=resultAt=0;}
    if(scene==Round&&now-change<(course::step>=0?10000u:phase==2?9000u:rule==Practice?20000u:90000u))return;
    if(course::step>=0)course::stop();
    scene=Lobby;page=0;chapter=0;change=now;phase=0;outAt=resultAt=0;
    ++cycle;opt={};opt.stage=cycle%7;opt.rule=cycle%10;opt.lives=1;opt.seconds=30;
    for(int i=0;i<4;i++){mode[i]=3;slot[i]=(cycle+i)%11;}
    mode[0]=1;
    if(opt.rule==9){opt.rule=Practice;book.station=(cycle/10)%8;course::enter(1);return;}
    if(opt.stage==6){openPage(2);pageKey(SDLK_RIGHT);pageKey(SDLK_RETURN);if(pending)pageKey(SDLK_RETURN);openPage(0);}
    startMatch(false,opt.rule!=Classic&&opt.rule!=Teams);
    if(opt.rule==Classic)for(int j=1;j<4;j++)p[j].super=100;
}
}
