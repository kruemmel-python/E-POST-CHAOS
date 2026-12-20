#pragma once
#include <cstdint>
// C ABI, no owning pointers or runtime library objects across the module boundary.
namespace epclife {
constexpr int capacity=100,version=15101;
struct Stimulus {
    int place=0,partner=-1;
    float movement=0,impact=0,light=.65f,noise=.05f,nearby=0,position=.5f;
};
enum Event { Help=1, Dispute, Clarify, Success, Defeat, Injury, Rescue, Praise };
struct Signal {int id=-1,kind=0,partner=-1,place=0;};
struct Reading {
    std::uint64_t steps=0,spikes=0,synapses=0,episodes=0,samples=0,interactions=0;
    double seconds=0,pulse=0,respiration=0,oxygen=0,glucose=0,filtration=0,distress=0,metabolism=0;
    double sympathetic=0,reflex=0,safety=0,threat=0,caution=0,initiative=0,novelty=0;
    double forecast=.5,energy=0,flow=0,pressure=0;
    int memory=2,lastSignal=0,restored=0;
};
struct Neural {
    int id=-1,nodes=0,links=0;
    float voltage[96]{},rate[96]{},energy[96]{};
    unsigned char pre[768]{},post[768]{};
    float weight[768]{},usage[768]{};
};
struct TrialDay {int goods=0,allies=0,conflicts=0,points=0,affected=0;double pulse=0,initiative=0;};
struct Trial {TrialDay days[2][10]{};};
using Experiment=int (*)(int,int,Trial*);
using Preview=int (*)(int);
using Inspect=int (*)(int,Neural*);
using Start=int (*)(int,const wchar_t*,int);
using Tick=int (*)(const Stimulus*,const Signal*,int,Reading*);
using Finish=int (*)();
}
