#include "../Tatarus/Schnittstelle.hpp"
#include <array>
#include <vector>
#include <cmath>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
using namespace epclife;
extern "C" int epcStart(int,const wchar_t*,int);
extern "C" int epcTick(const Stimulus*,const Signal*,int,Reading*);
extern "C" int epcSave();
extern "C" int epcPreview(int);
extern "C" int epcInspect(int,Neural*);
extern "C" int epcFinish();
namespace fs=std::filesystem;
using Clock=std::chrono::steady_clock;
void check(bool pass,const char* desc){if(!pass)throw std::runtime_error(desc);std::cout<<"OK "<<desc<<std::endl;}
int main(int argc,char** argv)try{
 struct Shutdown{~Shutdown(){epcFinish();}} shutdown;
 const int ticks=argc==1?200:std::stoi(argv[1]);
 if(ticks<200||ticks>10000||ticks%10)return 2;
 const int n=capacity;
 const auto path=fs::current_path()/"Simulationsprobe";
 if(fs::exists(path))return 3;
 std::array<Stimulus,n> input{};
 std::array<Reading,n> result{};
 check(epcStart(version,path.c_str(),n)==0,"100 Personen");
 for(int k=0;k<n;k++){input[k].place=k%40;input[k].movement=(k%8)/7.f;}
 auto before=Clock::now();
 std::set<double> rates;
 for(int i=1;i<=ticks;i++){
    Signal signal{5,i<=20?Dispute:Help,1,2};
    if(epcTick(input.data(),&signal,i%10==0,result.data())!=n)return 4;
    for(auto r:result)if(!std::isfinite(r.energy+r.pulse)||r.steps!=unsigned(i)||r.pulse<=0||r.synapses==0)return 5;
    if(i==20)check(result[5].threat>0&&result[6].threat==0&&result[5].caution>result[6].caution,"Soziale Trennung");
    if(i%50==0)std::cout<<i<<" HR "<<result[5].pulse<<" Nervus "<<result[5].reflex<<" O2 "<<result[5].oxygen<<" Spikes "<<result[5].spikes<<std::endl;
 }
 for(auto& r:result)rates.insert(r.pulse);
 std::cout<<ticks*n<<" steps in "<<std::chrono::duration<double>(Clock::now()-before).count()<<" seconds / "<<rates.size()<<" heart rates\n";
 check(rates.size()>1&&result[5].safety>0&&result[5].interactions==unsigned(ticks/10)&&result[5].samples>0,"Last und TACMR");
 Neural neural{};
 for(int i=0;i<100;i++)if(epcInspect(i,&neural)!=96||neural.id!=i||neural.links<=0||!std::isfinite(neural.voltage[0]))return 7;
 check(true,"100 echte neuronale Netzwerke");
 auto old=result;
 std::vector<Neural> snapshot(n);
 std::array<Signal,n> testSignals{};
 for(int k=0;k<n;++k){
    if(epcInspect(k,&snapshot[k])!=96)return 8;
    testSignals[k]={k,Praise,(k+1)%n,k};
 }
 check(epcPreview(1)==n&&epcPreview(1)<0&&epcSave()<0,"100 Kopien, kein Speichern oder Verschachteln");
 check(epcTick(input.data(),testSignals.data(),n,result.data())==n,"Lob an alle Kopien");
 for(int k=0;k<n;++k)if(result[k].interactions!=old[k].interactions+1||result[k].steps!=old[k].steps+1)return 9;
 check(epcPreview(0)==0,"Originale zurueck");
 for(int k=0;k<n;++k){
    if(epcInspect(k,&neural)!=96||neural.links!=snapshot[k].links||neural.id!=k)return 10;
    for(int j=0;j<96;j++)if(neural.voltage[j]!=snapshot[k].voltage[j]||neural.rate[j]!=snapshot[k].rate[j]||neural.energy[j]!=snapshot[k].energy[j])return 11;
    for(int j=0;j<neural.links;j++)if(neural.weight[j]!=snapshot[k].weight[j]||neural.usage[j]!=snapshot[k].usage[j])return 12;
 }
 check(true,"9600 Neuronen und alle ausgelesenen Verbindungen unveraendert");
 check(epcSave()==0,"Zustand speichern");
 epcFinish();check(epcStart(version,path.c_str(),n)==1,"Zustand laden");
 check(epcTick(input.data(),nullptr,0,result.data())==n,"Weiterlaufen");
 for(int k=0;k<n;k++)if(result[k].steps!=unsigned(ticks+1)||old[k].interactions!=result[k].interactions||old[k].samples!=result[k].samples||old[k].forecast!=result[k].forecast)return 6;
 check(result[5].safety>0&&result[5].restored==1,"100 individuelle Fortsetzungen");
 check(epcSave()==0,"Zweiter Stand");epcFinish();
 std::ofstream(path/"1/99.epc")<<"broken";
 check(epcStart(version,path.c_str(),n)==2,"Rueckgriff auf ersten Stand");
 epcFinish();
 std::ofstream(path/"0/99.epc")<<"broken";
 check(epcStart(version,path.c_str(),n)==3&&epcSave()<0,"Defekte Staende bleiben erhalten");
 epcFinish();return 0;
}catch(std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}