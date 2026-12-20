#include <string>
#include <algorithm>
#include <cassert>
#include <iostream>
#include <bit>
using std::string,std::to_string,std::cout,std::clamp;
struct Ledger { int staff=20,morale=65,minutes=30,elapsedDays=0,weather=0,stock=8,faults=0,budget=18000,machines=3,coffeePrice=1,salary=15,breaks=2,repairs=0;} data;
namespace leben {struct View {struct Mind {float distress=.3f,initiative=.6f;} values[100];} view;}
struct Role {string name="Test";} roles[100];
string note;
void report(string){}
int seasonId(){return 1;}
unsigned scramble(unsigned n){return n*123457u;}
namespace language {bool english=false;}
namespace people {bool vacation=false;bool absent(int){return vacation;}}
#include "../wirtschaft160.hpp"
#include "../fonds170.hpp"
int main(){
    using namespace funds;
    assert(valid(state));
    for(bool en:{false,true}){
        language::english=en;
        for(int p=20;p<=23;p++)for(int i=0;i<funds::count(p);i++)
            for(bool help:{false,true})assert(!text(p,i,help).empty());
    }
    static_assert(std::size(strategy)==6);
    assert(funds::count(20)==11&&funds::count(21)==9&&funds::count(22)==26&&funds::count(23)==6);
    for(int i=0;i<6;i++){
        economy::state={};data={};data.morale=0;data.elapsedDays=strategy[i].interval-i;
        auto& e=economy::state;auto& c=e.rival[i];
        e.ally=1<<i;recruit(i);assert(!c.borrowed);
        e.ally=0;e.competition=1<<i;recruit(i);assert(!c.borrowed);
        e.competition=0;recruit(i);int k=c.borrowed-1;assert(k>=0&&economy::poached(k));
        economy::rivalDay(i);assert(c.remaining==7);
        data.morale=80;for(int j=0;j<7;j++)economy::rivalDay(i);
        assert(!economy::poached(k));
        int staff=c.workers;action(22,i+20,1);
        assert(c.workers==staff-1&&data.staff==21&&data.budget==18000-strategy[i].fee);
        e.competition=63^(1<<i);int cash=c.cash;
        assert(tender(0)==i&&c.cash>cash);
        e.competition=63;int won=state.contracts;
        assert(tender(1)==-1&&state.contracts==won+1);
    }
    data={};economy::state={};state={};
    action(20,9,1);assert(data.budget==18000&&!owns(9));
    for(int i=0;i<21;i++)action(20,10,1);
    assert(data.budget==20018000&&state.loan==20000000);
    for(int i=0;i<21;i++)action(20,10,-1);
    assert(data.budget==18000&&!state.loan);
    data.budget=200000000;
    for(int i=0;i<10;i++){
        int b=data.budget;action(20,i,1);action(20,i,1);assert(owns(i)&&data.budget==b-cost[i]);
    }
    people::vacation=true;action(21,2,1);tick(0);assert(state.active==1&&!state.progress);
    people::vacation=false;
    for(int i=0;i<6;i++)for(int n=0;n<2000&&!economy::bit(state.patents,i);n++){
        if(!state.active)action(21,i+2,1);
        tick(0);
    }
    assert(state.patents==63&&economy::state.science==63&&economy::state.discoveries==6);
    action(22,0,1);action(22,6,1);assert(!state.ventures);
    economy::act(7,0,-1);action(22,6,1);action(22,12,1);action(22,19,1);
    assert(state.licenses==1&&state.ventures==1&&state.marketing[0]==14&&state.expiry==7);
    for(int j=0;j<365*3*48;j++){
        data.minutes=(data.minutes+30)%1440;
        if(!data.minutes)++data.elapsedDays;
        economy::beginPeriod();
        tick(300);economy::tick(300,true);
        assert(valid(state)&&economy::valid(economy::state)&&data.budget>=0&&data.budget<=1000000000);
    }
    assert(!state.expiry&&!state.marketing[0]&&state.meetings>0);
    state.team=100;assert(!valid(state));
    cout<<"Fonds, patents, rivals, tender, 3 years OK\n";
}
