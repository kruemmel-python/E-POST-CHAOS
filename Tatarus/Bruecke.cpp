// GPL-3.0-only. E-POST CHAOS 1.4, 2026-12-19.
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
    v[place>=40?4:place/10]=1.;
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
        if(ev.place<0||ev.place>=120||ev.kind<Help||ev.kind>Praise)return;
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
        exp.spatialContext={double(s.place)/120.,s.position};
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
fs::path home;
int current=-1;
bool locked=false;
void saveAll(){
    if(home.empty()||locked||people.empty())return;
    fs::create_directories(home);
    const int next=current==0?1:0;
    auto slot=home/std::to_string(next);
    fs::remove(slot/"ready");
    for(std::size_t k=0;k<people.size();++k)people[k]->save(slot/std::to_string(k));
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
    if(!home.empty())for(int i:{0,1}){
        auto path=home/std::to_string(i)/"ready";
        found|=fs::exists(path);
        std::ifstream f(path);int count=0;std::uint64_t steps=0;
        if(f>>count>>steps&&count==n)age[i]=steps;
    }
    int latest=age[1]>age[0]?1:0;
    for(int id:{latest,1-latest})if(age[id]){
        try{
            for(int j=0;j<n;++j){
                auto p=std::make_unique<Person>(j);
                p->load(home/std::to_string(id)/std::to_string(j));
                if(p->state.steps!=age[id])throw std::runtime_error("age");
                p->restored=id==latest?1:2;
                people.push_back(std::move(p));
            }
            current=id;return id==latest?1:2;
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
    std::atomic<bool> failed=false;
    const auto run=[&](unsigned first){
        try{
            for(std::size_t k=first;k<people.size();k+=4)out[k]=people[k]->advance(senses[k]);
        }catch(...){failed=true;}
    };
    {
        std::jthread a(run,1),b(run,2),c(run,3);
        run(0);
    }
    if(failed){locked=true;return -2;}
    return int(people.size());
 }catch(...){locked=true;return -2;}
}
API epcSave() noexcept {try{if(locked)return -1;saveAll();return 0;}catch(...){return -2;}}
API epcFinish() noexcept {people.clear();return 0;}
