#include <string>
#include <algorithm>
#include <cassert>
#include <iostream>
using std::string,std::to_string;
struct Ledger { int staff=20,morale=65,minutes=30,elapsedDays=0,weather=0,stock=8,faults=0,budget=18000,machines=3,coffeePrice=1,salary=15,breaks=2,repairs=0;} data;
namespace leben {struct View {struct Mind {float distress=.3f,initiative=.6f;} values[100];} view;}
struct Role {string name="Test";} roles[100];
string note;
void report(string){}
int seasonId(){return 1;}
unsigned scramble(unsigned n){return n*123457u;}
#include "../wirtschaft160.hpp"
int main(){
    using namespace economy;
    auto& s=state;
    for(int p=0;p<9;p++)for(int i=0;i<count(p);i++)assert(!line(p,i).empty()&&!detail(p,i).empty());
    act(1,0,1);assert(data.budget==13000);
    act(1,0,1);assert(data.budget==13000);
    act(0,5,1);assert(s.debt==50000);
    act(0,5,-1);assert(s.debt==0&&data.budget==13000);
    act(2,0,1);
    auto step=[](int goods){
        data.minutes=(data.minutes+30)%1440;
        if(!data.minutes)++data.elapsedDays;
        data.budget=std::clamp(data.budget+goods*3+data.coffeePrice*data.staff/5-data.salary*data.staff/2,0,1000000000);
        tick(goods);
    };
    step(280);assert(data.stock==100);
    int baseline=data.budget;
    long long initial=result(1);
    data.budget-=430; // Personalmaßnahme außerhalb der Bilanz
    act(0,5,1);act(4,0,1);act(0,5,-1);
    for(int j=0;j<46;j++)step(280);
    assert(s.wins==1&&s.discoveries==1&&result(7)-initial==data.budget-baseline);
    act(2,1,1);
    for(int j=0;j<120;j++)step(0);
    assert(!s.job&&s.rep==45);
    for(int mode=0;mode<=7;mode++){
        s={};data={};s.strategy=mode;
        for(int j=0;j<365*48*3;j++){
            data.stock=std::max(0,data.stock-2);
            step(production(280));
            assert(valid(s));assert(data.budget>=0&&data.budget<=1000000000&&s.spent<=s.limit&&data.stock<=100);
        }
        std::cout<<mode<<" balance "<<data.budget<<" contracts "<<s.wins<<"\n";
    }
    data.budget=500000000;
    for(int p:{1,3,5,7})for(int i=0;i<count(p);i++)act(p,i,1);
    assert(s.taken==6&&s.sites==2047);
    assert(s.driver[1]==1);
    act(3,31,-1);assert(s.driver[1]==0);
    data.weather=3;s.autoFix=0;s.strategy=0;
    act(2,5,1);
    for(int i=0;i<2000&&s.wear[2]<100;i++)step(500);
    assert(s.wear[2]==100);
    act(3,22,1);assert(s.wear[2]==0);
    assert(valid(s));
    for(int i=0;i<8;i++){act(4,i,1);for(int j=0;j<200;j++)step(300);}
    assert(s.discoveries==8);
    s={};data={};data.morale=15;
    for(int j=0;j<100&&!s.rival[0].remaining;j++){data.elapsedDays=j;rivalDay(0);}
    assert(s.rival[0].borrowed);
    int k=s.rival[0].borrowed-1;
    s.fleet[2]=1;s.driver[2]=k+1;
    s.job=1;s.left=40;s.dock[2]=2000;
    logistics(600);assert(s.dock[3]==150);
    data.morale=75;
    for(int j=0;j<7;j++)rivalDay(0);
    assert(!poached(k));
    logistics(600);assert(s.dock[3]==252);
    data.budget=9999999;
    s.rival[1].workers=200;s.rival[1].cash=20;
    rivalDay(1);assert(!s.rival[1].cash&&quote(1)==50000);
    act(7,1,1);assert(s.rival[1].cash&&s.taken==1);
    s.rival[2].cash=300000;s.rival[2].workers=10;
    act(7,2,-1);assert(rivalDay(2)>0&&s.rival[2].branches>1);
    assert(valid(s));
}
