#include "core.inc"
#include "steuergriffe.hpp"
#include <iostream>
#include <set>
int tests=0,fails=0;
void check(bool value,string label){
    ++tests;
    if(!value){std::cerr<<"FEHLER "<<label<<"\n";++fails;}
}
using namespace technique;
const Keys skill={0,false,false,true},guard={0,false,false,false,true};
void arena(int role=devId,bool modern=true,int dir=1){
    opt={};opt.stage=5;opt.lives=1;opt.chaos=false;opt.frequency=0;opt.modern=modern;opt.difficulty=15;
    cpuShow=false;mode[0]=1;mode[1]=2;mode[2]=mode[3]=0;slot[0]=role;slot[1]=2;
    rng.seed(3165);begin();frame=0;
    for(int j:{0,1}){auto& f=p[j];f.ground=0;f.y=535;f.x=600+dir*56*j;f.face=j?-dir:dir;}
}
void steps(int n,Keys a={},Keys b={}){
    Keys input[]={a,b,{},{}};
    while(n-->0)tick(input);
}

void standardFinals(){
    for(int k=64;k<castSize;k++)for(int dir:{-1,1})for(bool rev:{false,true})for(bool block:{false,true}){
        reverseOrder=rev;arena(k,true,dir);
        p[0].super=100;auto defense=block?guard:Keys{};
        steps(1,skill);steps(17);
        string title=roles[k].name+" "+finals[k]+" "+to_string(dir);
        check(p[0].move==6&&!p[0].super&&!p[1].stress&&shots.empty(),"Warnzeit "+title);
        steps(49,{},defense);steps(50);
        check(block?!p[1].stress&&desk::sheet.line[1].blocks>0:p[1].stress>0,"Finale "+title+(block?" Block":" Treffer"));
        check(!p[0].stress&&shots.empty(),"Abschluss "+title);
    }
    reverseOrder=false;
}
void tunnel(){
    for(bool rev:{false,true})for(int dir:{-1,1})for(int distance:{72,198}){
        reverseOrder=rev;arena(77,true,dir);
        p[1].x=p[0].x+dir*distance;
        steps(1,skill);
        int facing=distance>129?dir:-dir;
        check(p[0].face==facing&&shots.size()==1&&shots[0].vx*facing>0,"Tunnelwechsel zielt auf die richtige Seite");
        steps(31);
        check(p[1].stress>0&&!p[0].stress,"Tunnelwechsel trifft vor und hinter dem Ausgang");
    }
    reverseOrder=false;
}
void rollback(){
    for(bool modern:{false,true})for(int form:{0,1,2})for(int energy:{34,35})for(int delta:{-20,20}){
        arena(devId,modern);
        auto& f=p[0];auto& hist=locations[0];
        f.stress=32;f.x=342;
        for(int n=0;n<180;n++){hist.sample(f);f.x+=1;}
        f.stress+=delta;f.form=form;f.formTime=900;f.compiler=energy;
        Keys undo={0,true,false,true};
        check(commandId(undo)==Undo&&research(0,undo,Undo),"Strg + Z auslösen");
        bool restore=modern&&form==1&&energy>=35&&delta>0;
        check(f.x==342&&f.stress==(restore?32:32+delta)&&f.compiler==(restore?0:energy),"Zeitfenster, Kosten und Schaden");
    }
    arena();p[0].form=1;p[0].compiler=77;p[0].stress=100;
    Keys key{};research(0,key,Undo);
    check(p[0].compiler==77&&p[0].stress==100,"Keine Kosten ohne Backup");
}
namespace a=academy;
int requests=0,lastRole=-1;
talent::Appraisal state{};
void decisions(){
    arena(79);scene=Round;
    a::local=true;a::competition=testBench=false;
    // Boundary test of the two AI inputs. The integration suite runs the actual kernel.
    talent::organism=[](int role){lastRole=role;++requests;return state;};
    auto& ai=p[0].ai;
    auto react=[](){p[0].ai={};a::respond(0,1,46,0,false,12);};
    state={.8f,.2f};p[1].attack=17;react();
    check(ai.guard&&requests==1&&lastRole==79,"Bedrohung führt zur Deckung der richtigen Rolle");
    state={.2f,.8f};p[1].attack=0;react();
    check(ai.hit&&requests==2,"Initiative in Reichweite");
    p[1].attack=18;state={1,0};a::competition=true;react();a::competition=false;
    testBench=true;react();testBench=false;a::local=false;react();a::local=true;
    scene=Result;react();scene=Round;
    a::respond(0,1,46,0,true,12);
    check(requests==2&&!ai.guard&&!ai.hit,"Keine Abfrage in Liga, Prüfstand, Netzspiel, Ergebnis oder Rettung");
    a::local=false;talent::organism=nullptr;
    auto& h=patterns[0][1];h.repeats=3;h.seen=frame;
    a::readStyle(0,1,53,0,false,18);
    check(ai.guard,"Stufe 16 erkennt beobachtete Serie");
    ai={};h.seen=frame-101;a::readStyle(0,1,53,0,false,18);
    check(!ai.guard,"Keine alte Prognose");
    p[1].attack=0;p[1].guarding=true;
    a::readStyle(0,1,53,0,false,18);
    check(ai.guard&&ai.hit&&ai.move==1,"Griff gegen Deckung");
}
void history(){
    namespace fs=std::filesystem;
    auto dir=fs::temp_directory_path()/("EPC140-Akademie-"+to_string(GetCurrentProcessId()));
    if(!fs::create_directory(dir)){check(false,"Prüfordner");return;}
    saveFile=dir/"Profil";
    {
        std::ofstream out(a::file());out<<"EPC_ACADEMY_3 1 1 64\n";
        for(int j=0;j<a::End;j++)out<<(j?0:1)<<" ";
        for(int j=0;j<64;j++)out<<(j==0?"1 1 0 1 0":j==63?"1 0 0 0 1":"0 0 0 0 0")<<"\n";
        for(int j=0;j<64;j++)out<<j<<" 1 1 0 0 0 1 1 1 0 0 0 1 0 0 1 "<<(10+j)<<"\n";
        out<<"END\n";
    }
    a::load();check(!a::damaged&&a::seasonGames()==2016&&a::data.memory[63].counters==73,"64er-Saison laden");
    check(a::data.memory[64].wins==0&&a::data.memory[79].counters==0,"Neue Rollen ohne erfundene Daten");
    a::data.memory[79].counters=86;
    check(a::save(),"Migration speichern");a::load();
    check(!a::damaged&&a::seasonGames()==2016&&a::data.played==1&&a::data.memory[63].wins==63&&
        a::data.memory[79].counters==86,"Fortschritt und neue Erinnerungen in laufender Saison");
    {
        std::ofstream out(a::file());out<<"EPC_ACADEMY_4 1 1 80\n";
        for(int j=0;j<a::End;j++)out<<(j?0:1)<<" ";
        for(int j=0;j<80;j++)out<<(j==0?"1 1 0 1 0":j==79?"1 0 0 0 1":"0 0 0 0 0")<<"\n";
        for(int j=0;j<80;j++)out<<j<<" 1 1 0 0 0 1 1 1 0 0 0 1 0 0 1 "<<(10+j)<<"\n";
        out<<"END\n";
    }
    a::load();
    check(!a::damaged&&a::seasonGames()==3160&&a::data.roster==80,"80er-Saison laden");
    check(a::data.memory[79].counters==89&&a::data.memory[80].counters==0,"80 Erinnerungen und frischer Start");
    a::data.memory[99].counters=58;check(a::save(),"Migration von 80 speichern");a::load();
    check(!a::damaged&&a::data.memory[99].counters==58&&a::data.roster==80,"Neue Teilnehmer in laufender 80er-Saison");
    a::data={};check(a::save(),"Neue Saison speichern");a::load();
    check(!a::damaged&&a::seasonGames()==4950&&a::data.roster==100,"100er-Saison laden");
    fs::remove(a::file());fs::remove(dir);saveFile.clear();
}
int main(){
    static_assert(castSize==100&&std::size(duo::list)==200&&std::size(shieldOdds)==20);
    std::set<string> names,moves,titles;
    for(int k=0;k<castSize;k++){
        check(names.insert(roles[k].name).second,"Figurenname "+roles[k].name);
        check(moves.insert(roles[k].special).second,"Grundangriff "+roles[k].special);
        check(titles.insert(finals[k]).second,"Hauptfinale "+finals[k]);
    }
    standardFinals();tunnel();rollback();decisions();history();
    std::cout<<tests<<" Prüfungen, "<<fails<<" Fehler\n";
    return fails?1:0;
}
