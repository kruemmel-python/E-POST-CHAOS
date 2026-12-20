#include "core.inc"
#include "steuergriffe.hpp"
#include <iostream>
#include <set>
int totalChecks=0,errors=0;
void verify(bool ok,string name){
    ++totalChecks;
    if(!ok){std::cerr<<"Fehler: "<<name<<'\n';++errors;}
}
void resetFight(int hero=devId,int mode1=2){
    opt={};opt.stage=5;opt.frequency=0;opt.chaos=false;opt.difficulty=9;opt.lives=1;
    cpuShow=false;
    mode[0]=1;mode[1]=mode1;mode[2]=mode[3]=0;slot[0]=hero;slot[1]=1;
    begin();frame=0;
    for(int i=0;i<2;++i){
        auto& f=p[i];f.ground=0;f.x=600+68*i;f.y=535;f.face=i?-1:1;
    }
}
void advanceSteps(int ticks,Keys a={},Keys b={}){
    Keys keys[]={a,b,{},{}};
    for(int n=0;n<ticks;n++)tick(keys);
}
int main(){
    using namespace technique;
    Keys hitKey{0,false,true},guard{0,false,false,false,true},jump{0,true},cast{0,false,false,true};
    Keys copy{0,false,true,true,true},close{1,false,true,true,true},git{0,true,false,true,true},
        wall{1,true,false,true,true},stack{0,true,false,true,false,true},leak{1,true,false,true,false,true},
        debug{0,false,true,true,false,true},merge{1,false,true,true,false,true},kr{0,true,true,true},
        transform{0,true,true,false,true},hold{0,false,false,true,false,true};
    static_assert(castSize==100);
    for(int role=0;role<castSize;role++){
        resetFight();p[1].k=role;advanceSteps(1,copy);
        verify(p[0].move==role+2+(role>=4)+2*(role>=11)+6*(role>=21)+20*(role>=33)+23*(role>=48)+16*(role>=64)&&p[0].k==devId&&
            desk::sheet.line[0].move==desk::Skill,"Kopie von "+roles[role].name);
    }
    resetFight();advanceSteps(1,close);advanceSteps(5);
    verify(p[1].stress==16&&run.stats[0].hits==1,"Fensterwurf");
    resetFight();advanceSteps(1,git);verify(!p[0].attack,"Git vor erstem Backup nicht möglich");
    resetFight();advanceSteps(168);advanceSteps(12,{-1});
    verify(p[0].face<0&&p[0].x<600,"Ausgangslage vor Git");
    advanceSteps(1,git);verify(p[0].face==1&&p[0].x==600,"Git setzt Richtung und Position zurück");
    resetFight();p[1].x=970;advanceSteps(1,wall);
    shots.push_back({812,490,-650,0,1,55,1});advanceSteps(22);
    verify(!p[0].stress&&shots.empty()&&p[0].shieldTime,"Firewall fängt Schuss ab");
    advanceSteps(150);verify(!p[0].shieldTime,"Firewall endet");
    resetFight();advanceSteps(1,stack);verify(shots.size()==3,"Fensterregen");
    advanceSteps(24);verify(run.stats[0].hits==1,"Fensterregen nur ein Treffer pro Ziel");
    resetFight();p[1].x=832;advanceSteps(1,leak);
    int weak=damage(shots.front());advanceSteps(32);
    verify(shots.size()==1&&damage(shots.front())>weak,"Memory Leak wächst");
    advanceSteps(40);verify(p[1].stress>weak,"Später Blasentreffer");
    resetFight();p[1].x=950;shots={{748,500,-600,0,1,44,1}};advanceSteps(1,debug);
    verify(p[0].debugTime&&shots.front().x>744&&shots.front().x<745,"Debugger verlangsamt");
    resetFight();advanceSteps(1,merge);advanceSteps(8);verify(p[1].vx<0&&p[1].stress>0,"Merge zieht heran");
    resetFight();advanceSteps(1,kr);verify(shots.empty()&&p[0].move==0,"KR Compiler benötigt Gegenstand");
    resetFight();drop={626,489,6,150};advanceSteps(1,kr);
    verify(drop.id<0&&shots.size()==1&&shots[0].kind==39&&!run.stats[0].goods,"Gegenstand kompiliert");
    advanceSteps(8);verify(p[1].stress==17,"Kompilierter Gegenstand trifft");
    resetFight();p[1].x=915;
    for(int j=1;j<=5;j++){
        advanceSteps(1,transform);verify(p[0].form==j&&p[0].formTime==900,forms[j]);advanceSteps(18);
    }
    p[0].super=100;advanceSteps(1,cast);verify(p[0].move==IDE&&p[0].ideTime==240,"Geheimes KR-IDE Finale");
    advanceSteps(17);verify(!p[1].stress,"KR-IDE Vorwarnung");
    advanceSteps(1);verify(shots.size()>=6,"KR-IDE Bits und Mäuse");
    advanceSteps(28);verify(p[1].stress>0,"KR-IDE Fernwirkung");
    resetFight();advanceSteps(1,transform);advanceSteps(19);advanceSteps(1,transform);advanceSteps(4,{},hitKey);
    verify(!p[0].stress&&p[0].styleTime>0,"AURELIS blockiert");
    resetFight();p[0].form=3;p[0].formTime=121;advanceSteps(1);
    verify(shots.size()==1&&shots.front().kind==35,"Mycelia setzt Knoten");
    resetFight();p[1].x=934;p[0].super=100;advanceSteps(1,cast);advanceSteps(76);
    p[0].form=3;p[0].formTime=121;advanceSteps(1);
    verify(shots.size()==1&&shots.front().kind==35&&shots.front().origin==desk::Skill&&
           !shots.front().serial&&damage(shots.front())==11,"Mycelia erbt kein vorheriges Finale");
    resetFight();p[0].form=4;p[0].formTime=90;
    for(int j:{0,1}){p[j].ground=-1;p[j].y=460;}
    advanceSteps(1);verify(p[1].vy>p[0].vy*1.5f,"Lokales Schwerkraftfeld");
    resetFight();p[0].form=5;p[0].formTime=120;advanceSteps(1,hitKey);advanceSteps(4);
    verify(!shots.empty()&&shots[0].kind==36,"Master-Codefragmente");
    resetFight();p[0].formTime=1;p[0].form=5;advanceSteps(1);verify(!p[0].form,"Form endet");
    for(bool reverse:{false,true}){
        reverseOrder=reverse;
        for(int dir:{-1,1}){
            resetFight(2);p[1].x=600+dir*56;advanceSteps(1,{dir,false,false,true});advanceSteps(3);
            verify(p[0].move==Side&&p[1].stress>0&&p[0].vx*dir>0,"Spezial seitlich");
            resetFight(2);p[0].ground=-1;p[0].y=390;advanceSteps(1,{0,false,false,true,true});
            verify(p[0].move==Dive&&p[0].vy>=900,"Sturz");
            advanceSteps(15);verify(p[1].stress>0,"Bodenwelle");
            resetFight(2);advanceSteps(1,{0,true,false,true});
            verify(p[0].move==Upper&&p[0].vy<0&&p[1].stress>0,"Aufwärts-Spezial");
            for(int id:{AirFront,AirUp,AirDown}){
                resetFight(2);for(int j:{0,1}){p[j].ground=-1;p[j].y=387;}
                p[1].x=600+dir*56;advanceSteps(1,{dir,id==AirUp,true,false,id==AirDown});advanceSteps(3);
                verify(p[0].move==id&&p[1].stress>0&&(id!=AirDown||p[1].vy>0),"Luftangriff "+to_string(id));
            }
            resetFight(2);p[0].ground=-1;p[0].jumps=0;
            p[0].x=dir<0?decks[0].x:decks[0].x+decks[0].w;p[0].y=554;
            advanceSteps(1,{dir,true});verify(p[0].vy<0&&p[0].wall>0&&p[0].vx*dir>0,"Wandabsprung ohne Sprungreserve");
            resetFight(2);p[1].x=600+dir*48;
            advanceSteps(3,{dir,false,true,false,true},guard);
            verify(p[0].grapple==1&&abs(p[1].x-p[0].x)<=40&&p[1].stun,"Griff gegen Deckung");
            advanceSteps(1,{-dir});verify(p[1].stress==14&&p[1].vx*dir<0,"Wurf entgegen Griffrichtung");
        }
    }
    reverseOrder=false;
    // The original counter remains available under classic rules.
    resetFight(2);opt.modern=false;advanceSteps(2,{},hitKey);advanceSteps(2,guard);
    verify(p[0].parry>0&&!p[0].stress,"Perfekter Block");
    advanceSteps(1,hitKey);advanceSteps(3);verify(p[0].move==Riposte&&p[1].stress==14,"Konter");
    for(int delay:{0,2,3,6}){
        resetFight(2);advanceSteps(2,{},hitKey);advanceSteps(2,guard);
        verify(p[0].parry==15&&!p[0].stress,"Modernes Zeitfenster");
        advanceSteps(delay);advanceSteps(1,hitKey);advanceSteps(3);
        verify(p[0].move==Riposte&&p[1].stress==(delay<3?17:14),
               "Konter nach "+to_string(delay)+" Schritten");
    }
    resetFight(2);advanceSteps(3,{},hitKey);advanceSteps(1,{1,false,false,false,true});
    verify(p[0].parry>0&&p[0].roll>0&&!p[0].stress,"Perfekte Rolle");
    resetFight(2);advanceSteps(32,hold);verify(p[0].held==32&&!p[1].stress,"Spezial laden");
    advanceSteps(5);verify(p[0].move==Held&&p[1].stress>=20,"Spezial entladen");
    resetFight(2);advanceSteps(4,hold,hitKey);verify(!p[0].held&&p[0].stun,"Ladung unterbrochen");
    resetFight(2);opt.rule=Teams;mode[2]=4;slot[2]=3;begin();frame=0;
    for(int j:{0,1,2}){p[j].x=531+j*72;p[j].y=535;p[j].ground=0;p[j].super=j==1?0:100;}
    Keys teamMoves[]={cast,{},cast,{}};tick(teamMoves);
    verify(p[0].move==Pair&&p[2].move==Pair&&!p[0].super&&!p[2].super,"Gemeinsames Finale");
    advanceSteps(17);verify(!p[1].stress,"Team-Vorwarnung");
    advanceSteps(1);verify(p[1].stress>0&&!p[0].stress&&!p[2].stress,"Team-Finale trifft nur Gegner");
    resetFight();
    for(int h=1;h<=31;h++){
        p[1].inv=0;hit(1,1,1,1,false,0);
        verify(p[0].chain==h,"Serie "+to_string(h));
        if(int tag=comboAward(h);tag>=0)
            verify(std::any_of(fx.begin(),fx.end(),[&](const FX& q){return q.msg.find(comboAwards[tag])!=string::npos;}),"Combo-Spruch "+to_string(h));
    }
    // Exercise the playable input filter, including guest channel 4.
    for(int channel=0;channel<5;channel++){
        Keys previous{};
        auto button=[&](Keys raw){
            Keys k=griffe::read(channel,raw,previous);
            previous=raw;
            advanceSteps(1,k);
        };
        resetFight(2);button({});
        for(int n=0;n<31;n++)button(hold);
        verify(p[0].held==31&&!p[1].stress,"Eingabekanal hält Spezialladung");
        button({});advanceSteps(4);
        verify(p[0].move==Held&&p[1].stress==20,"Loslassen löst Spezial aus");
        resetFight(2);button({});button({1,false,true,false,true});
        for(int n=0;n<7;n++)button(hitKey);
        verify(p[0].grapple==1&&p[0].grip>0&&!p[1].stress,"Schlag hält den Griff nach Loslassen von Block");
        button({-1});verify(p[1].stress==14&&p[1].vx<0,"Wurf beim Loslassen");
        resetFight(2);button({});button(hitKey);
        for(int n=0;n<45;n++)button(hitKey);
        verify(run.stats[0].hits==1,"Gehaltener Standardschlag wiederholt sich nicht");
        resetFight(2);button({});button(cast);
        for(int n=0;n<85;n++)button(cast);
        verify(skillsUsed[0]==1,"Gehaltener Berufstrick wiederholt sich nicht");
    }
    namespace a=academy;
    namespace fs=std::filesystem;
    auto folder=fs::temp_directory_path()/("EPC-Akademie-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
    if(!fs::create_directory(folder))return 2;
    saveFile=folder/"Probe";
    a::load();a::local=true;resetFight();
    advanceSteps(2,hitKey);verify(!a::tracking&&!fs::exists(a::file()),"Standardmäßig kein Lernprofil");
    a::data.enabled=true;
    resetFight();p[1].x=970;
    advanceSteps(3,guard);advanceSteps(1);advanceSteps(3,guard);advanceSteps(1);
    advanceSteps(1,hitKey);advanceSteps(24,{-1});
    drop={p[0].x,p[0].y-42,0,100};advanceSteps(1);
    advanceSteps(1,jump);advanceSteps(5,{1});
    p[0].x=151;p[0].y=533;p[0].ground=-1;advanceSteps(1,cast);
    verify(a::tracking&&!a::data.learned[a::Games],"Keine Speicherung vor Rundenende");
    p[1].y=736;advanceSteps(1);
    auto learned=a::data.learned;
    verify(scene==Result&&learned[a::Games]==1&&learned[a::Guards]>=2&&learned[a::Strikes]&&learned[a::Jumps]&&
           learned[a::Left]&&learned[a::Right]&&learned[a::Pickup]&&learned[a::Rescues],"Aggregat aus echten Spielaktionen");
    a::load();verify(a::data.learned==learned&&a::data.enabled,"Lernprofil lesen");
    resetFight();p[1].x=648;p[0].ai={};
    a::predict(0,1,48,0,false,2);verify(p[0].ai.guard&&p[0].ai.hit,"Antwort auf häufiges Blocken");
    a::local=false;resetFight();p[1].x=648;p[0].ai={};a::predict(0,1,48,0,false,2);
    verify(!a::tracking&&!p[0].ai.guard,"Keine Online-Auswertung");
    a::local=true;resetFight(0,8);verify(!a::tracking,"Online-Gegner deaktiviert Erfassung");
    resetFight();advanceSteps(8,guard);resetFight();verify(a::pending[a::Guards]==0,"Abbruch verwirft Beobachtungen");
    auto original=a::file();saveFile=folder/"zweites"/"Probe";a::load();
    verify(!a::data.learned[a::Games]&&!a::data.enabled,"Lokale Profile getrennt");
    saveFile=folder/"Probe";a::load();a::data.learned={};verify(a::save(),"Lerndaten zurücksetzen");a::load();
    verify(a::data.learned==a::Counts{},"Reset dauerhaft");
    std::set<std::pair<int,int>> pairs;
    for(int n=0;n<a::total;n++){
        auto [left,right]=a::pairing(n);
        verify(left!=right&&left>=0&&right>=0&&left<castSize&&right<castSize&&pairs.insert({min(left,right),max(left,right)}).second,
            "Einmalige Ligapaarung "+to_string(n));
    }
    verify(pairs.size()==4950,"Vollständiger Ligaspielplan");
    {std::ofstream corrupt(original);corrupt<<"EPC_ACADEMY_1 1 55555\n";}
    auto size=fs::file_size(original);
    a::load();verify(a::damaged&&!a::save()&&fs::file_size(original)==size,"Defektes KI-Profil bleibt erhalten");
    fs::remove(original);fs::remove(folder);
    std::cout<<totalChecks<<" Prüfungen, "<<errors<<" Fehler\n";
    return errors?1:0;
}
