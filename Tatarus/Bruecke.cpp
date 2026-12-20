// GPL-3.0-only. E-POST CHAOS 1.5, 2026-12-20.
#include "Schnittstelle.hpp"
#include <tatarus/organism.hpp>
#include <tatarus/contextual_memory.hpp>
#include <algorithm>
#include <array>
#include <thread>
#include <atomic>
#include <cmath>
#include <fstream>
#include <memory>
#include <limits>
#include <filesystem>
#include <condition_variable>
#include <mutex>
#include <tatarus_neural_network.hpp>
#include "Speicher.hpp"
namespace {
using namespace epclife;
using namespace tatarus;
using namespace tatarus::organism;
using namespace tatarus::social;
using namespace tatarus::cortex;
namespace fs=std::filesystem;
constexpr double dt=.1;
struct State {
    std::uint64_t magic=0x455043313430ULL,token=0,steps=0;
    int id=0,last=0;
    SocialAppraisalState social{};
};
static_assert(std::is_trivially_copyable_v<State>);
OrganismConfig settings(int id){
    OrganismConfig c;
    c.mind.seed=140001+id*173;
    c.mind.microstepsPerObservation=6;
    c.mind.neuronCount=96;
    c.social.enabled=true;
    return c;
}
std::vector<double> context(int place){
    std::vector<double> v(5);
    v[place>=100?4:place<40?place/10:place/25]=1.;
    return v;
}
const char* key="Zusammenarbeit";
struct Person {
    State state;
    SyntheticOrganism body;
    AdaptiveContextualMemory memory;
    int restored=0;
    explicit Person(int id):body(settings(id)){
        state.id=id;
        body.resetSocialSession(id+1);
    }
    void signal(const Signal& ev){
        if(ev.place<0||ev.place>=200||ev.kind<Help||ev.kind>Praise)return;
        auto& step=state.token;
        SocialObservation obs;
        obs.sessionId=state.id+1;obs.conversationId=ev.partner+2;obs.eventId=++step;
        obs.modalities=ModalityVision;
        obs.target=SocialTarget::Tatarus;obs.targetConfidence=1.;
        obs.meaningConfidence=.96;
        obs.capturedAtSimS=obs.arrivedAtSimS=state.steps*dt;
        obs.goalRelevant=true;
        switch(ev.kind){
        case Clarify:obs.revisesEventId=step-1;obs.meaning.clarification=1;obs.meaning.support=.7;break;
        case Dispute:obs.meaning.criticism=1;obs.conflictScore=.7;break;
        case Injury:obs.meaning.warning=1;break;
        case Defeat:obs.meaning.warning=.75;break;
        case Praise:case Success:obs.meaning.praise=1;break;
        default:obs.meaning.support=1;break;
        }
        if(!body.submitSocialObservation(obs))throw std::runtime_error("social input");
        state.last=ev.kind;
        auto ctx=context(ev.place);
        const bool ok=ev.kind!=Defeat&&ev.kind!=Injury&&ev.kind!=Dispute;
        const double estimate=memory.status(key,ctx).forecast;
        (void)memory.observe({key,ctx,estimate,ok,step});
    }
    Reading advance(const Stimulus& s){
        const double walk=std::clamp<double>(s.movement,0,1);
        const double pain=std::clamp<double>(s.impact,0,1);
        Experience exp;
        exp.timestampNs=100000000ULL*(state.steps+1);
        exp.vision={s.light,s.nearby,s.position,walk};
        exp.audio={s.noise,walk,pain,0};
        exp.touch={pain,walk,0,0,0,0};
        exp.imu.acceleration={walk,9.81,0};
        exp.environment.light=s.light;exp.environment.soundLevel=s.noise;
        exp.environment.proximity=s.nearby;exp.environment.temperature=21.;
        exp.body.battery=.95;
        exp.spatialContext={double(s.place)/200.,s.position};
        exp.spatialEpisodeContext=1+s.place;
        if(s.partner>=0)exp.entity=EntityContext{std::uint64_t(s.partner+1),1.,0.,false,false};
        RobotPhysicalLoad load;
        load.mechanicalPowerW=walk*56+pain*8;
        load.angularVelocityRadPerS=walk*4;
        load.jointTorqueNm=2+walk*14+pain*6;
        load.motorCurrentA=1+walk*2;
        load.cpuGpuPowerW=3;
        const auto mind=body.stepWithLoad(exp,{},load,dt);
        const auto t=body.telemetry();
        if(!mind.metrics.finite||t.stepCount!=++state.steps)throw std::runtime_error("step");
        auto m=memory.status(key,context(s.place));
        Reading r;
        r.steps=t.stepCount;r.seconds=t.simulatedTimeSeconds;r.restored=restored;
        r.spikes=mind.metrics.totalSpikes;r.synapses=mind.metrics.activeSynapses;
        r.pulse=t.heart.heartRateBpm;r.respiration=t.lung.respirationRateBpm;
        r.oxygen=t.circulation.arterialOxygenSaturation;r.glucose=t.circulation.plasmaGlucoseMm;
        r.filtration=t.kidney.glomerularFiltrationRateMlPerMin;
        r.flow=t.heart.cardiacOutputLPerMin;r.pressure=t.circulation.meanArterialPressureMmHg;
        r.distress=t.interoception.visceralDistress;r.metabolism=t.interoception.metabolicDepletion;
        r.sympathetic=t.nervus.sympathetic;r.reflex=t.nervus.spinalReflex;
        r.safety=t.social.safety;r.threat=t.social.threatLoad;
        r.caution=t.social.cautionBias;r.initiative=t.social.initiativeBias;
        r.interactions=t.social.processedEvents;r.lastSignal=state.last;
        r.novelty=mind.novelty;r.energy=mind.metrics.meanEnergy;
        r.forecast=m.forecast;r.samples=m.activeSamples;r.episodes=m.archivedEpisodes;r.memory=int(m.state);
        if(!std::isfinite(r.pulse+r.oxygen+r.energy+r.caution+r.forecast+r.glucose+r.pressure+r.filtration+r.respiration+r.distress))throw std::runtime_error("nonfinite");
        return r;
    }
    void save(const fs::path& path){
        body.saveSnapshot(path);
        memory.saveState(path/"context.tacmr");
        state.social=body.socialState();
        std::ofstream out(path/"personal.bin",std::ios::binary);
        out.write(reinterpret_cast<const char*>(&state),sizeof state);out.close();
        if(!out)throw std::runtime_error("personal.bin");
    }
    void load(const fs::path& path){
        State s;
        std::ifstream in(path/"personal.bin",std::ios::binary);
        if(!in.read(reinterpret_cast<char*>(&s),sizeof s)||s.magic!=state.magic||s.id!=state.id||
           s.social.sessionId!=unsigned(s.id+1)||s.social.lastEventId!=s.token||
           s.last<0||s.last>Praise||!body.loadSnapshot(path)||body.telemetry().stepCount!=s.steps||
           body.config().mind.seed!=settings(s.id).mind.seed)throw std::runtime_error("snapshot");
        memory.loadState(path/"context.tacmr");
        body.restoreGameSocialState(s.social);
        state=s;restored=1;
    }
};
std::vector<std::unique_ptr<Person>> people;
struct Team {
    std::mutex guard;std::condition_variable next,done;
    bool stop=false;unsigned generation=0,waiting=0;
    std::atomic<bool> failed=false;
    const Stimulus* senses=nullptr;Reading* out=nullptr;
    std::vector<std::jthread> workers;
    void partition(unsigned index){
        try{
            for(size_t k=index;k<people.size();k+=4)out[k]=people[k]->advance(senses[k]);
        }catch(...){failed=true;}
    }
    void worker(unsigned i){
        unsigned seen=0;
        for(;;){
            std::unique_lock lock(guard);next.wait(lock,[&]{return stop||seen!=generation;});
            if(stop)return;
            seen=generation;lock.unlock();partition(i);lock.lock();
            if(!--waiting)done.notify_one();
        }
    }
    void start(){for(unsigned i=1;i<4;i++)workers.emplace_back(&Team::worker,this,i);}
    ~Team(){
        {std::lock_guard lock(guard);stop=true;}
        next.notify_all();workers.clear();
    }
    bool advance(const Stimulus* input,Reading* result){
        {std::lock_guard lock(guard);senses=input;out=result;waiting=3;generation++;failed=false;}
        next.notify_all();partition(0);
        std::unique_lock lock(guard);done.wait(lock,[&]{return !waiting;});
        return !failed;
    }
};
std::unique_ptr<Team> pool;
decltype(people) originals;
fs::path home;
int current=-1;
bool locked=false;
void saveAll(){
    if(home.empty()||locked||people.empty())return;
    fs::create_directories(home);
    const int next=current==0?1:0;
    auto slot=home/std::to_string(next);
    fs::remove(slot/"ready");
    fs::create_directories(slot);
    for(std::size_t k=0;k<people.size();++k){
        speicher::Temp tmp(home);people[k]->save(tmp.path);
        speicher::pack(tmp.path,slot/(std::to_string(k)+".epc"));
    }
    std::ofstream done(slot/"ready");
    done<<people.size()<<" "<<people.front()->state.steps;done.close();
    if(!done)throw std::runtime_error("write");
    current=next;
}
}
#define API extern "C" __declspec(dllexport) int
API epcStart(int api,const wchar_t* profile,int n) noexcept {
 try{
    if(api!=epclife::version||!people.empty()||n<1||n>capacity)return -1;
    locked=false;current=-1;
    home=profile?fs::path(profile):fs::path{};
    std::uint64_t age[2]{};
    bool found=false;
    auto source=home;
    bool migrate=!home.empty()&&home.filename()=="TATARUS-150"&&!fs::exists(home/"0/ready")&&!fs::exists(home/"1/ready")&&fs::exists(home.parent_path()/"TATARUS-140");
    if(migrate)source=home.parent_path()/"TATARUS-140";
    int countExpected=migrate?80:n;
    if(!home.empty())for(int i:{0,1}){
        auto path=source/std::to_string(i)/"ready";
        found|=fs::exists(path);
        std::ifstream f(path);int count=0;std::uint64_t steps=0;
        if(f>>count>>steps&&count==countExpected)age[i]=steps;
    }
    int latest=age[1]>age[0]?1:0;
    for(int id:{latest,1-latest})if(age[id]){
        try{
            for(int j=0;j<n;++j){
                auto p=std::make_unique<Person>(j);
                if(j<countExpected){
                    auto dir=source/std::to_string(id);
                    if(migrate)p->load(dir/std::to_string(j));
                    else{
                        speicher::Temp tmp(home);
                        speicher::extract(dir/(std::to_string(j)+".epc"),tmp.path);
                        p->load(tmp.path);
                    }
                    if(p->state.steps>age[id]||(j<80&&p->state.steps!=age[id]))throw std::runtime_error("age");
                    p->restored=id==latest?1:2;
                }
                people.push_back(std::move(p));
            }
            current=migrate?-1:id;return id==latest?1:2;
        }catch(...){people.clear();}
    }
    locked=found;
    for(int j=0;j<n;++j)people.push_back(std::make_unique<Person>(j));
    return locked?3:0;
 }catch(...){people.clear();return -2;}
}
API epcTick(const Stimulus* senses,const Signal* signals,int count,Reading* out) noexcept {
 try{
    if(people.empty()||!senses||!out||count<0||(count&&!signals))return -1;
    for(int j=0;j<count;++j)if(unsigned(signals[j].id)<people.size())people[signals[j].id]->signal(signals[j]);
    if(!pool){pool=std::make_unique<Team>();pool->start();}
    if(!pool->advance(senses,out)){locked=true;return -2;}
    return int(people.size());
 }catch(...){locked=true;return -2;}
}
// Called only by the owner thread, between completed population ticks.
// Build every copy before switching. Originals never receive trial stimuli.
API epcPreview(int enable) noexcept {
 try{
    if(!enable){
        if(!originals.empty()){people.swap(originals);originals.clear();}
        return 0;
    }
    if(!originals.empty()||people.size()!=capacity||home.empty()||locked)return -1;
    // A native client can request its first preview before the first save.
    fs::create_directories(home);
    decltype(people) copies;
    for(int k=0;k<capacity;++k){
        speicher::Temp tmp(home);
        people[k]->save(tmp.path);
        auto copy=std::make_unique<Person>(k);
        copy->load(tmp.path);
        copies.push_back(std::move(copy));
    }
    people.swap(copies);originals.swap(copies);
    return capacity;
 }catch(...){return -2;}
}
API epcSave() noexcept {try{if(locked||!originals.empty())return -1;saveAll();return 0;}catch(...){return -2;}}
API epcFinish() noexcept {pool.reset();people.clear();originals.clear();return 0;}
API epcInspect(int id,Neural* data) noexcept {
 try{
    if(!data||unsigned(id)>=people.size())return -1;
    auto view=people[id]->body.mind().inspectGameNetwork();
    *data={};data->id=id;
    for(const auto& neuron:view.neurons){
        if(data->nodes>=96)break;
        int n=data->nodes++;
        data->voltage[n]=float(neuron.somaMv);data->rate[n]=float(neuron.fastRateHz);data->energy[n]=float(neuron.energy);
    }
    for(const auto& s:view.synapses)if(s.active&&s.pre<unsigned(data->nodes)&&s.post<unsigned(data->nodes)&&data->links<768){
        int n=data->links++;data->pre[n]=s.pre;data->post[n]=s.post;data->weight[n]=float(s.weight);data->usage[n]=float(s.usage);
    }
    return data->nodes;
 }catch(...){return -2;}
}

// Two new, isolated populations. Only the intervention differs between arms.
// A round represents a sampled shift, not 24 hours of physiological time.
API epcExperiment(int seed,int who,Trial* result) noexcept {
 try{
    if(!result||unsigned(who)>=capacity||seed<0||seed>9999)return -1;
    *result={};
    std::array<int,10*capacity> previous{};
    for(int arm=0;arm<2;++arm){
        std::vector<std::unique_ptr<Person>> lab;
        for(int i=0;i<capacity;++i)lab.emplace_back(std::make_unique<Person>(i));
        std::array<int,capacity> mood{},after{};
        for(int day=0;day<10;++day){
            auto& d=result->days[arm][day];
            for(int j=0;j<capacity;++j){
                int peer=(j+1+(seed*13+day*17)%99)%capacity;
                bool extra=arm&&day==0&&j==who;
                Stimulus s;s.place=2;s.partner=peer;s.nearby=.8f;
                s.noise=extra?.75f:.12f;s.movement=extra?.85f:.26f;
                auto& actor=*lab[j];
                if(extra)actor.signal({j,Praise,peer,2});
                int favor=(seed*29+j*41+day*31)%17-8+mood[j]+mood[peer]/2;
                actor.signal({j,favor>=0?Help:Dispute,peer,2});
                auto r=actor.advance(s);
                if(favor>=0)++d.allies;else ++d.conflicts;
                int drive=int(20*(r.initiative-r.caution)+6*(r.forecast-.5));
                after[j]=std::clamp(favor/2+drive+(extra?9:0),-16,16);
                d.goods+=std::max(0,30+after[j]);d.points+=after[j]>mood[peer];
                if(arm&&after[j]!=previous[day*capacity+j])++d.affected;
                if(j==who){d.pulse=r.pulse;d.initiative=r.initiative;}
            }
            if(!arm)std::copy(after.begin(),after.end(),previous.begin()+day*capacity);
            mood=after;
        }
    }
    return 0;
 }catch(...){return -2;}
}
