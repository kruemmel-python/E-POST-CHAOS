#pragma once
#include <cstdint>
// C ABI, no owning pointers or runtime library objects across the module boundary.
namespace epclife {
constexpr int capacity=80,version=14003;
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
using Start=int (*)(int,const wchar_t*,int);
using Tick=int (*)(const Stimulus*,const Signal*,int,Reading*);
using Finish=int (*)();
}
