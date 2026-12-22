#pragma once
#include "Tatarus/Schnittstelle.hpp"
#include "Tatarus/Speicher.hpp"
#include <thread>
#include <cstring>
#include <mutex>
#include <chrono>
#include <condition_variable>
#include <atomic>
namespace leben {
using namespace epclife;
using namespace std::chrono;
static_assert(castSize==capacity);
using Senses=std::array<Stimulus,capacity>;
using Readings=std::array<Reading,capacity>;
std::atomic<int> watched{-1};
bool competitive=false,freezeTrial=false;
std::atomic<int> preview{0}; // 0 original, 1 copying, 2 trial, 3 discard, -1 failure
bool trialMode=false;
void (*observed)(int,int,int,int)=nullptr;
struct Snapshot {Neural net{};Readings values{};int state=-10;bool saving=false;int saved=0;double spent=0;};
Snapshot view,out;
std::mutex guard;
std::condition_variable changed;
Senses pending{};
std::vector<Signal> events;
std::jthread service;
bool ending=false,paused=false,requested=false;
int seen=-1;
std::array<int,4> oldStress{};
int lastFrame=-999,bigFrame=-1;
bool bigEnd=false;
std::array<int,8> bigStress{};
using Path=std::filesystem::path;
template<typename Fn> Fn resolve(HMODULE h,const char* key){
    Fn fn=nullptr;auto address=GetProcAddress(h,key);
    static_assert(sizeof fn==sizeof address);std::memcpy(&fn,&address,sizeof fn);
    return fn;
}
void startTrial(){
    if(trialMode)return;
    trialMode=true;
    std::lock_guard lock(guard);
    preview=service.joinable()?1:-1;changed.notify_one();
}
void endTrial(){
    if(!trialMode)return;
    trialMode=freezeTrial=false;
    std::unique_lock lock(guard);
    if(preview>0&&service.joinable()){
        if(preview==2)events.clear();
        preview=3;changed.notify_one();
        changed.wait(lock,[]{return preview==0||(out.state<0&&out.state!=-10);});
    }
    preview=0;view=out;watched=-1;
}
void run(Path folder,Path library){
    auto fail=[](int code){std::lock_guard lock(guard);out.state=code;changed.notify_all();};
    std::error_code ec;
    std::filesystem::create_directories(folder,ec);
    if(ec){fail(-3);return;}
    struct FileGuard{HANDLE file;~FileGuard(){if(file!=INVALID_HANDLE_VALUE)CloseHandle(file);}};
    FileGuard lockfile{CreateFileW((folder/L"spiel.lock").c_str(),GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr)};
    if(lockfile.file==INVALID_HANDLE_VALUE){fail(-5);return;}
    HMODULE h=LoadLibraryExW(library.c_str(),nullptr,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(!h){fail(-1);return;}
    auto start=resolve<Start>(h,"epcStart");
    auto tickLife=resolve<Tick>(h,"epcTick");
    auto save=resolve<Finish>(h,"epcSave"),finish=resolve<Finish>(h,"epcFinish");
    auto branch=resolve<Preview>(h,"epcPreview");
    auto inspect=resolve<Inspect>(h,"epcInspect");
    if(!branch||!inspect||!start||!tickLife||!save||!finish){fail(-2);FreeLibrary(h);return;}
    int status=start(epclife::version,folder.c_str(),capacity);
    if(status<0){fail(-3);FreeLibrary(h);return;}
    Snapshot next;
    next.state=status;
    auto due=steady_clock::now(),lastWrite=due;
    bool modified=false,trial=false;
    Snapshot original;
    Senses originalInputs{};
    for(;;){
        Senses senses;
        std::vector<Signal> signals;
        bool stop=false,flush=false;int action=0;
        {
            std::unique_lock lock(guard);
            changed.wait_until(lock,due,[]{return ending||requested||preview==1||preview==3;});
            senses=pending;stop=ending;flush=requested;requested=false;
            action=preview.load();
            if(stop||action==3){
                if(trial){branch(0);trial=false;next=original;out=next;pending=originalInputs;paused=false;events.clear();}
                if(action==3){preview=0;changed.notify_all();if(!stop){due=steady_clock::now()+milliseconds(100);continue;}}
            }
            if(paused&&!stop&&!flush&&action!=1){due=steady_clock::now()+milliseconds(100);continue;}
            signals.swap(events);
        }
        auto begin=steady_clock::now();
        if((!stop&&!flush)||!signals.empty()||!next.values[0].steps){
            if(tickLife(senses.data(),signals.data(),int(signals.size()),next.values.data())!=capacity){fail(-4);break;}
            int id=watched.load();if(id<0||inspect(id,&next.net)<=0)next.net={};
            next.spent=duration<double,std::milli>(steady_clock::now()-begin).count();
            if(!trial)modified=true;
            {std::lock_guard lock(guard);out=next;}
        }
        if(!stop&&action==1){
            original=next;originalInputs=senses;
            trial=branch(1)==capacity;
            std::lock_guard lock(guard);
            if(preview==1)preview=trial?2:-1;
            changed.notify_all();
        }
        if(!trial&&status!=3&&modified&&(stop||flush||begin-lastWrite>=minutes(5))){
            {std::lock_guard lock(guard);out.saving=true;}
            next.saved=save()==0?1:-1;lastWrite=steady_clock::now();modified=next.saved<0;
            {std::lock_guard lock(guard);out=next;}
        }
        if(stop)break;
        due=begin+milliseconds(100);
    }
    finish();FreeLibrary(h);
}
void close(){
    endTrial();
    talent::organism=nullptr;
    talent::standIn=nullptr;
    if(service.joinable()){
        {std::lock_guard lock(guard);ending=true;}
        changed.notify_one();service.join();
    }
}
void open(const Path& profile){
    close();
    seen=-1;oldStress={};lastFrame=-999;bigFrame=-1;bigEnd=false;bigStress={};
    out=view={};pending={};events.clear();ending=requested=paused=false;
    auto base=SDL_GetBasePath();
    if(profile.empty()||!base)return;
    service=std::jthread(run,profile/"TATARUS-150",Path(reinterpret_cast<const char8_t*>(base))/"EPostTatarus.dll");
    talent::standIn=[](int role)->talent::Appraisal{
        if(!online::host()||!online::internet::v2||competitive||trialMode||testBench||
           role<0||role>=capacity||view.state<0||!view.values[role].steps)return {};
        const auto& m=view.values[role];
        // As in LivingArena, fresh organisms without a social history still
        // bring their own current threat, safety and forecast to the seat.
        return {float(std::clamp(m.caution+.16*m.threat+.12*(1-m.forecast),0.,1.)),
                float(std::clamp(m.initiative+.19*m.forecast+.11*m.safety,0.,1.))};
    };
    talent::organism=[](int role)->talent::Appraisal{
        if(competitive||(rule==Story&&::run.shift.sixth)||role<0||role>=capacity||view.state<0||online::inRoom()||testBench||scene!=Round)return {};
        auto& m=view.values[role];
        if(rule==LivingArena)return {float(std::clamp(m.caution+.16*m.threat+.12*(1-m.forecast),0.,1.)),float(std::clamp(m.initiative+.19*m.forecast+.11*m.safety,0.,1.))};
        return {float(m.caution),float(m.initiative)};
    };
}
void commit(){
    {std::lock_guard lock(guard);requested=true;}
    changed.notify_one();
}
void signal(int k,int what,int other,int where){
    if((trialMode&&(preview!=2||freezeTrial))||competitive||(scene==Round&&rule==Story&&::run.shift.sixth)||k<0||k>=capacity||online::inRoom()||testBench||customSession||scene==Replay||!service.joinable())return;
    std::lock_guard lock(guard);
    if(events.size()<1024){events.push_back({k,what,other,where});if(observed)observed(k,what,other,where);}
}
void results(bool eight){
    std::array<int,capacity> status{};
    if(eight){
        const auto& g=gross::state;
        if(!g.winner||g.winner==255)return;
        for(int i=0;i<8;i++){
            int id=g.seats[i].k;if(unsigned(id)>=capacity)continue;
            status[id]|=(g.winner&(1u<<i))?1:2;
        }
    }else{
        if(winner<0&&rule!=Chief&&!modi::coop(rule))return;
        for(int i=0;i<4;i++){
            int id=p[i].k;if(!p[i].mode||unsigned(id)>=capacity)continue;
            status[id]|=winner>=0&&!enemy(i,winner)?1:2;
        }
    }
    // A role that played on both sides gets no contradictory result.
    for(int id=0;id<capacity;id++)if(status[id]==1||status[id]==2)
        {
        int rival=-1;
        for(int j=0;j<capacity;j++)if(status[j]==3-status[id]){rival=j;break;}
        signal(id,status[id]==1?Success:Defeat,rival,100+(eight?gross::state.stage:stage));
    }
}
void feed(Senses& senses){
    if(!service.joinable())return;
    bool hold=freezeTrial||(trialMode&&preview!=2)||competitive||((scene==Round||scene==Result)&&rule==Story&&::run.shift.sixth)||online::inRoom()||testBench||scene==Replay||scene==Pause||customSession;
    if(!hold&&gross::active()){
        auto& game=gross::state;
        if(game.clock<bigFrame)bigEnd=false;
        for(int i=0;i<8;i++){
            const auto& f=game.seats[i];if(f.k<0||f.k>=capacity)continue;
            auto& in=senses[f.k];in.place=100+game.stage;
            in.movement=std::min(1.f,(std::abs(f.vx)+std::abs(f.vy))/18.f);
            in.position=std::clamp(f.x/1280.f,0.f,1.f);
            in.impact=f.stun?1.f:0.f;in.noise=f.attack?.9f:.24f;
            if(game.clock>bigFrame&&bigFrame>=0&&f.stress>bigStress[i])
                signal(f.k,Injury,f.last>=0&&f.last<8?game.seats[f.last].k:-1,in.place);
            bigStress[i]=f.stress;
        }
        if(!bigEnd&&game.winner)results(true);
        bigEnd=game.winner!=0;bigFrame=game.clock;lastFrame=-999;
    }else if(!hold&&(scene==Round||scene==Result)){
        const bool ended=scene==Result&&seen!=desk::sheet.id;
        for(int i=0;i<4;i++){
            const auto& f=p[i];if(!f.mode||f.k<0||f.k>=castSize)continue;
            auto& in=senses[f.k];
            in.place=100+stage;
            in.movement=std::min(1.f,(std::abs(f.vx)+std::abs(f.vy))/550.f);
            in.position=std::clamp(f.x/1280.f,0.f,1.f);
            in.impact=f.stun>0?1.f:0.f;
            in.noise=f.attack?.9f:.24f;
            if(frame>lastFrame&&lastFrame>=0&&f.stress>oldStress[i])signal(f.k,Injury,f.last>=0&&f.last<4?p[f.last].k:-1,in.place);
            oldStress[i]=f.stress;
            for(int j=0;j<4;j++)if(j!=i&&p[j].mode){
                float nearValue=std::clamp(1-std::abs(p[j].x-f.x)/640.f,0.f,1.f);
                if(nearValue>in.nearby){in.nearby=nearValue;in.partner=p[j].k;}
            }
        }
        if(ended){results(false);seen=desk::sheet.id;}
        lastFrame=frame;
    }else{lastFrame=bigFrame=-1;bigEnd=false;}
    std::lock_guard lock(guard);paused=hold;if(!trialMode||preview==2)pending=senses;view=out;
}
}
