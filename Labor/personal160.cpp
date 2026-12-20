#include <algorithm>
#include <cassert>
#include <iostream>
#include <array>
#include <set>
#include <string>
using namespace std;
// Fixture exposes the campus inputs consumed by the HR module.
namespace economy { struct {int strategy=0,cups=0,discoveries=0,taken=0,wins=0;} state; }
namespace epclife {enum {Praise,Defeat};}
namespace leben {
struct Mind {double initiative=.6,distress=.1;};
struct {Mind values[100];} view;
int praised=0;
void signal(int,int event,int,int){if(event==epclife::Praise)++praised;}
}
namespace campus {
struct {int output=0,elapsedDays=0,minutes=0,shifts[100]{},temperament[100][12]{},friends[100]{},enemies[100]{},salary=15,staff=100,budget=150000,morale=80,accidents=0,stock=1,weather=0,coffeePrice=1,breaks=2,faults=0,machines=2,science=0,kitchen=1;} data;
struct {string name;} roles[100];
struct {int need=50,room=0;} employees[100];
enum {DutyWork,DutyCare};
struct {int task=DutyWork;} crew[100];
struct {int forced=-1;decltype(campus::crew) crew;} world;
string names[100],note;
string two(int x){return to_string(x);}
unsigned scramble(unsigned x){return x*13427u+1;}
void report(string s){assert(!s.empty());}
int job(int k){return k;}
#include "../personal160.hpp"
void test(){
    using namespace people;
    static_assert(is_trivially_copyable_v<State>);
    auto& p=state.staff[0];
    act(9,1,1);assert(!p.rank&&data.budget==150000);
    act(9,2,1);act(9,1,1);assert(p.rank==1&&leben::praised==1&&data.budget==149250);
    act(9,8,1);assert(!p.fired);
    act(9,8,-1);assert(absent(0));act(9,8,1);assert(!absent(0));
    act(9,4,1);assert(destination(0,0)==28);
    data.elapsedDays++;act(9,5,1);assert(destination(0,0)==1);
    act(9,6,1);encounter(1,0,true);assert(p.skill==12);
    act(9,0,-1);assert(state.selected==99);
    state.pressure=95;state.staff[99].trust=0;assert(absent(99));
    act(11,0,1);assert(!absent(99)&&data.coffeePrice==0);
    set<string> texts;
    for(int id=100;id<360;++id)texts.insert(render({1,1,id,1}));
    assert(texts.size()==260);
    for(int day=1;day<=1095;day++){
        data.elapsedDays=day;
        for(int minute=0;minute<1440;minute+=30){
            data.minutes=minute;for(auto& x:data.shifts)++x;
            tick(510);
        }
        for(int page=9;page<=13;++page)for(int r=0;r<count(page);r++){
            assert(!line(page,r).empty());assert(!detail(page,r).empty());
        }
        for(auto& x:state.staff)assert(x.cash>=0&&x.skill<=100&&x.trust>=0&&x.trust<=100);
    }
    assert(state.medals&(1u<<5));assert(p.property>0&&state.latest>=0);
    cout<<"1095 days, 100 careers, 260 distinct outcomes passed\n";
}
}
namespace campus {
float t=0;
using SDL_Keycode=int;
constexpr int SDLK_RETURN=13,SDLK_SPACE=32;
bool dirty=false;
const char* traits[]={"a","b","c","d","e","f","g","h","i","j","k","l"};
int gold=1,ink=2,milk=3,pale=4,red=5;
void actor(int,float,float,float,int,float,float,float){}
void box(float,float,float,float,int){}
void label(string,float,float,int,int,int,float=0,float=0){}
#include "../spiele160.hpp"
void testGames(){
    using namespace games160;
    assert(people::valid(people::state));
    auto broken=people::state;broken.staff[99].mentor=100;assert(!people::valid(broken));
    for(int id=0;id<10;id++){
        int won=0;
        for(int i=0;i<20;i++){
            data.minutes=i;start(id,true);
            for(int j=0;j<2300&&!g.done;j++){t+=.016f;update();if(j%100==0)draw();}
            assert(g.done);if(g.score==5)++won;
        }
        cout<<id<<" wins "<<won<<" /20\n";assert(won>=15);
        start(id,false);t+=36;update();assert(g.done&&g.score==0);
    }
    start(4,false);int z=g.pos;click(145,235,1);assert(g.pos==z);
    start(9,false);key(SDLK_RETURN,0,0);assert(g.miss==1);
    t+=g.window+.1f;click(500,350,1);assert(g.score==1);
}
}
int main(){campus::test();campus::testGames();}
