#pragma once
// The authority keeps pre-tick states. Late intent changes are applied once,
// before the original tick. Never cross a round, seat transfer or slow-motion gap.
namespace online::rollback {
constexpr int window=gross::rewindTicks;
struct State {
    Snapshot view{};
    std::mt19937 generator;
    unsigned paint=0,corrected=0;
    desk::Sheet sheet{};
    LocationHistory trail[4]{};
    Habit habits[4][4]{};
    int skills[4]{},cups[4]{},first[4]{},stress[4]{};
    int event=0;
    std::array<int,7> hazards{};
    Keys keys[4]{};
    void save(){
        snapshot(view);
        generator=rng;paint=paintSeed;sheet=desk::sheet;event=nextEvent;
        using namespace shiftFX;
        hazards={crates,coffee,meetings,healed,drops,damage,lastBreaker};
        for(int i=0;i<4;i++){
            trail[i]=locations[i];std::copy_n(patterns[i],4,habits[i]);
            skills[i]=skillsUsed[i];cups[i]=coffeeCups[i];first[i]=firstOut[i];stress[i]=maximumStress[i];
        }
    }
    void restore()const{
        project(view);
        rng=generator;paintSeed=paint;desk::sheet=sheet;nextEvent=event;
        using namespace shiftFX;
        crates=hazards[0];coffee=hazards[1];meetings=hazards[2];healed=hazards[3];
        drops=hazards[4];damage=hazards[5];lastBreaker=hazards[6];
        for(int i=0;i<4;i++){
            locations[i]=trail[i];std::copy_n(habits[i],4,patterns[i]);
            skillsUsed[i]=skills[i];coffeeCups[i]=cups[i];firstOut[i]=first[i];maximumStress[i]=stress[i];
        }
    }
} history[window];
bool replaying=false;
int valid=0;
bool supported(){
    return scene==Round&&!slow&&frame>=0&&course::step<0&&rule==opt.rule&&
           (rule==Classic||rule==Teams||rule==Clocked)&&!gross::active();
}
bool sameSeats(const State& a){
    if(a.sheet.id!=desk::sheet.id)return false;
    for(int i=0;i<4;i++)if(a.view.actors[i].mode!=p[i].mode)return false;
    return true;
}
void step(Keys* input){
    if(!supported()){valid=0;tick(input);return;}
    if(valid){
        const auto& prev=history[(frame+window-1)%window];
        if(prev.view.frame+1!=frame||!sameSeats(prev))valid=0;
    }
    int before=frame;auto& state=history[frame%window];
    state.save();state.corrected=0;std::copy_n(input,4,state.keys);
    tick(input);valid=(frame==before+1&&supported())?min(window,valid+1):0;
}
bool change(int seat,int target,int round,Keys action){
    if(!supported()||round!=desk::sheet.id||target<=frame-valid||target>frame||seat<=0||seat>=4||
       p[seat].mode!=remote||target<1)return false;
    auto& start=history[(target-1)%window];auto& k=start.keys[seat];
    if(start.view.frame+1!=target||!sameSeats(start)||(start.corrected&(1u<<seat))||
       !start.view.actors[seat].hp||k.jump||k.hit||k.special||pack(k)==pack(action))return false;
    const int end=frame;Keys predicted=k;
    start.corrected|=1u<<seat;k=action;
    for(int n=target+1;n<=end;n++){
        auto& state=history[(n-1)%window];auto& hold=state.keys[seat];
        if((state.corrected&(1u<<seat))||pack(hold)!=pack(predicted))break;
        hold.move=action.move;hold.guard=action.guard;hold.heavy=action.heavy;
    }
    // Never double count a hit in long-term learning, achievements or the audio mixer.
    auto listener=desk::listener,audit=desk::audit,learner=desk::learner;
    desk::listener=desk::audit=desk::learner=nullptr;replaying=true;
    while(!film.empty()&&film.back().frame>=target)film.pop_back();
    start.restore();
    for(int n=target;n<=end&&scene==Round;n++){
        auto& state=history[(n-1)%window];
        if(n!=target)state.save();
        do{tick(state.keys);}while(slow&&scene==Round&&frame<n);
    }
    replaying=false;desk::listener=listener;desk::audit=audit;desk::learner=learner;
    if(!supported()||frame!=end)valid=0;
    return true;
}
}
