// Authoritative, display-free binding for Server.py. Only the server process
// owns this state. All combat, arena and mode logic comes from the game.
#define EPC_DEDICATED 1
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
using std::string;
using std::to_string;
using std::vector;
using std::abs;
using std::sin;
using std::cos;
using std::min;
using std::max;
using std::clamp;
using C=unsigned;
constexpr C ink=0x14162b,milk=0xfffaeb,gold=0xffd322,red=0xff413b,pale=0xc4d8df;
constexpr float tau=6.2831853f;
float t=0;
struct Point {float x,y;Point(float a,float b):x(a),y(b){}};
// Same bounded integer calculation as launch_speed in main.kr.
int knockback(int stress,int power,int weight){
    return min(1750,(290+stress*6)*power/max(1,weight));
}
#include "figuren.hpp"
#include "kampf.hpp"
#include "simulation.hpp"
#include "netzbild.hpp"
#include "gross.hpp"
#include "netzrollback.hpp"
// No local playback devices on a dedicated host.
void tone(float,float,float,float){}
#ifdef _WIN32
#define SERVER_API extern "C" __declspec(dllexport)
#else
#define SERVER_API extern "C" __attribute__((visibility("default")))
#endif
SERVER_API const char* epc_label(int group,int index){
    if(index<0)return nullptr;
    if(group==0&&index<RuleCount)return rules[index].c_str();
    if(group==1&&index<arenaCount)return stages[index].c_str();
    if(group==2&&index<int(std::size(difficultyName)))return difficultyName[index].c_str();
    return nullptr;
}
SERVER_API int epc_count(int n){
    constexpr int sizes[]={online::version,castSize,arenaCount,RuleCount};
    return n>=0&&n<4?sizes[n]:-1;
}
// Only entrants controlled remotely at the start of this bout may reclaim a seat.
// A spare CPU can occupy a non-participant's numeric slot in the cup.
static int reserved=0;
SERVER_API int epc_controllers(int original){
    if(original)return reserved;
    int mask=0;
    for(int i=1;i<4;i++)if(p[i].mode==online::remote)mask|=1<<i;
    return mask;
}
SERVER_API int epc_lobby(int kind,int map,int difficulty,int lives,int seconds){
    if(kind<0||kind>=RuleCount||map<0||map>=arenaCount||difficulty<0||difficulty>=int(std::size(difficultyName))||
       lives<1||lives>9||seconds<30||seconds>180)return 0;
    combatAuthority=true;gross::stop();reserved=0;scene=Lobby;opt={};opt.rule=kind;opt.stage=map;opt.lives=lives;opt.seconds=seconds;
    opt.difficulty=difficulty;opt.expanded=true;opt.modern=true;chapter=0;cpuShow=false;modi::preview=false;
    for(int i=0;i<4;i++){slot[i]=i;mode[i]=i?0:3;assignedSquad[i]=-1;}
    return 1;
}
SERVER_API int epc_seat(int id,int hero,int side){
    if(id<1||id>3||hero< -1||hero>=castSize||side< -1||side>1)return 0;
    if(scene==Lobby){
        if(hero>=0)slot[id]=hero;
        mode[id]=hero>=0?online::remote:0;assignedSquad[id]=side;
    }else if((reserved&(1<<id))&&p[id].mode){
        if(mode[id]!=(hero>=0?online::remote:3)){edge::cancel(id);online::rollback::valid=0;}
        mode[id]=hero>=0?online::remote:3;
        p[id].mode=mode[id];
    }
    return 1;
}
SERVER_API void epc_cancel(int i){
    if(i>0&&i<4){edge::cancel(i);online::rollback::valid=0;}
}
SERVER_API int epc_winner(){return scene==Result?winner:-2;}
SERVER_API int epc_live_seat(int i,int replace){
    if(i<1||i>3||scene!=Round||solo(opt.rule)||opt.rule==Cup||p[i].mode!=3||p[i].hp<=0)return -1;
    if(replace){epc_cancel(i);reserved|=1<<i;p[i].mode=mode[i]=online::remote;}
    return p[i].k;
}
SERVER_API int epc_prepare(int size,int substitutes){
    if(scene!=Lobby)return 0;
    if(size){
        if(opt.rule!=Cup||(size!=4&&size!=8&&size!=16&&size!=32&&size!=64))return 0;
        auto& table=modi::file().cup;
        if(table.size!=size||table.complete())modi::seedCup(table,size);
    }
    if(substitutes&&opt.rule!=Cup&&!solo(opt.rule))for(int i=1;i<4;i++)if(!mode[i])mode[i]=3;
    return 1;
}
SERVER_API void epc_begin(unsigned seed){
    rng.seed(seed);begin();reserved=epc_controllers(0);
}
SERVER_API int epc_step(int a,int b,int c,int afk){
    Keys input[4]{};
    const int packet[4]={1,a,b,c};
    for(int i=1;i<4;i++)input[i]=online::bridgeHold(online::unpack(packet[i]&127),
        unsigned(packet[i])>>7,p[i].held,p[i].grip);
    for(int i=1;i<4;i++)if((reserved&(1<<i))&&mode[i]==online::remote&&p[i].mode)
        p[i].mode=(afk&(1<<i))?3:online::remote;
    t+=dt;online::rollback::step(input);return scene;
}
SERVER_API int epc_rewind(int i,int target,int round,int bits){
    if(bits<0||bits>127||(bits&3)==3)return 0;
    return online::rollback::change(i,target,round,online::unpack(bits));
}
SERVER_API int epc_near(int i,int j){
    if(i<0||j<0||i>7||j>7||i==j)return 0;
    if(gross::active())return std::hypot(gross::x(i)-gross::x(j),gross::y(i)-gross::y(j))<=260;
    return scene==Round&&i<4&&j<4&&p[i].hp&&p[j].hp&&std::hypot(p[i].x-p[j].x,p[i].y-p[j].y)<=260;
}
SERVER_API int epc_side(int i){
    return i>=0&&i<4&&scene!=Lobby&&(rule==Teams||modi::sides(rule))?team(i):-1;
}
SERVER_API int epc_vote(int i,int round,int key,int action){
    if(i<1||i>3||p[i].mode!=online::remote||key<=0||action<1||action>7)return 0;
    council::accept(i,round,key,action);return 1;
}
static int emitView(int recipient,char* buffer,int capacity,bool extended){
    if(recipient<1||recipient>=online::endpointCount||!buffer||capacity<1)return 0;
    auto view=online::makeView(recipient,extended);
    if(view.size()>size_t(capacity))return 0;
    std::memcpy(buffer,view.data(),view.size());return int(view.size());
}

SERVER_API int epc_view(int recipient,char* buffer,int capacity){return emitView(recipient,buffer,capacity,false);}
SERVER_API int epc_view_ex(int recipient,char* buffer,int capacity){return emitView(recipient,buffer,capacity,true);}
SERVER_API int epc_cup(char* data,int capacity){
    auto& cup=modi::file().cup;
    if(opt.rule!=Cup||!cup.size||cup.size>64||capacity<257||!data)return 0;
    online::Writer w;w.byte(cup.size);w.byte(cup.played);
    for(int i=0;i<cup.size;i++){w.byte(cup.role[i]);w.byte(cup.desk[i]+2);}
    for(int i=0;i<cup.size+cup.played;i++)w.byte(cup.field[i]);
    std::memcpy(data,w.data.data(),w.data.size());return int(w.data.size());
}

SERVER_API int epc_mass_ok(int kind){return gross::supports(kind);}
SERVER_API void epc_mass_cancel(int i){gross::cancel(i);}
SERVER_API int epc_mass_begin(const int* heroes,const int* teams,int mask){
    if(!heroes||!teams||!gross::supports(opt.rule))return 0;
    bool humans[8]{};
    for(int i=0;i<8;i++)humans[i]=(mask&(1<<i))!=0;
    gross::begin(heroes,humans,opt.rule,opt.stage,opt.lives,opt.seconds,teams);
    return 1;
}
SERVER_API int epc_mass_step(const int* actions,int mask){
    Keys input[8]{};
    for(int i=0;i<8;i++){
        gross::human(i,(mask>>i)&1);
        input[i]=online::unpack(actions[i]&127);
    }
    gross::rememberTick(input);
    return gross::winnerMask();
}
SERVER_API int epc_mass_rewind(int i,int target,int bits){
    if(bits<0||bits>127||(bits&3)==3)return 0;
    return gross::rewindAction(i,target,online::unpack(bits));
}
SERVER_API int epc_mass_seat(int i,int query){
    if(i<0||i>7||!gross::active())return -1;
    auto& a=gross::state.seats[i];
    if(query==1)return gross::sided()?gross::state.team[i]:-1;
    return a.hp?a.k:-1;
}
SERVER_API int epc_mass_view(char* dst,int capacity){
    if(!gross::active()||!dst)return 0;
    online::Writer out;gross::write(out,false,false);
    if(out.data.size()>size_t(capacity))return 0;
    std::memcpy(dst,out.data.data(),out.data.size());return int(out.data.size());
}
SERVER_API int epc_mass_view_ex(char* dst,int capacity){
    if(!gross::active()||!dst)return 0;
    online::Writer out;gross::write(out,true,false);
    if(out.data.size()>size_t(capacity))return 0;
    std::memcpy(dst,out.data.data(),out.data.size());return int(out.data.size());
}
