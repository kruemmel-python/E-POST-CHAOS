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
const Keys punch={0,false,true},skill={0,false,false,true},guard={0,false,false,false,true};
const Keys spell={0,false,false,true,true,true},cycle={0,false,true,false,true,true};
const Keys change={0,true,false,false,true,true},changeFinal={1,true,false,false,true,true};
void arena(int role=devId,bool modern=true,int dir=1){
    opt={};opt.stage=5;opt.lives=1;opt.chaos=false;opt.frequency=0;opt.modern=modern;opt.difficulty=14;
    cpuShow=false;mode[0]=1;mode[1]=2;mode[2]=mode[3]=0;slot[0]=role;slot[1]=2;
    rng.seed(3165);begin();frame=0;
    for(int j:{0,1}){auto& f=p[j];f.ground=0;f.y=535;f.x=600+dir*56*j;f.face=j?-dir:dir;}
}
void steps(int n,Keys a={},Keys b={}){
    Keys input[]={a,b,{},{}};
    while(n-->0)tick(input);
}
void equip(int n,int energy=100){
    p[0].cmd=n;p[0].compiler=energy;steps(1,spell);
}
void castle(){
    arena();opt.rule=Teams;mode[2]=4;slot[2]=3;begin();frame=0;
    p[0].x=240;p[0].ground=0;p[0].y=535;p[1].x=915;p[2].x=127;p[2].ground=-1;p[2].y=584;
    p[2].jumps=0;p[2].rescue=false;
}
int main(){
    static_assert(castSize==100&&std::size(decisionPeriod)==20&&std::size(shieldOdds)==20);
    std::set<string> names,gifts,finishes;
    for(int k=0;k<castSize;k++){
        check(gifts.insert(talent::passive(k)).second&&!talent::effect(k).empty(),"Passive "+roles[k].name);
        check(finishes.insert(talent::ultimate(k,1)).second&&finals[k]!=talent::ultimate(k,1),"Zweitfinale "+roles[k].name);
        arena(k);check(gift(p[0],talent::kits[k].trait)==talent::kits[k].rank,"Talent aktiv");
        arena(k,false);check(!gift(p[0],talent::kits[k].trait),"Klassik ohne Passive");
        for(int variant=1;variant<=3;variant++){
            check(names.insert(talent::skill(k,variant)).second,"Eindeutiger Trick "+talent::skill(k,variant));
            for(int d:{-1,1})for(bool rev:{false,true}){
                reverseOrder=rev;
                arena(k,true,d);
                steps(variant,change);steps(1,skill);steps(56);
                string name=roles[k].name+" "+talent::skill(k,variant)+" "+to_string(d);
                check(p[0].skillMode==variant&&p[1].stress>0&&shots.empty(),name);
                arena(k,true,d);steps(variant,change);steps(1,skill,guard);steps(55,{},guard);
                check(!p[1].stress&&desk::sheet.line[1].blocks==1,"Block "+name);
                arena(k,true,d);p[1].x=d>0?1090:182;p[0].x=d>0?182:1090;
                steps(variant,change);steps(1,skill);steps(56);
                check(!p[1].stress,"Distanz "+name);
            }
        }
        reverseOrder=false;
        for(int dir:{-1,1})for(bool closeBy:{true,false}){
            arena(k,true,dir);
            if(!closeBy){p[1].x=dir>0?1090:182;p[0].x=dir>0?182:1090;}
            steps(1,changeFinal);p[0].super=100;steps(1,skill);steps(17);
            check(p[0].move==Encore&&!p[1].stress,"Vorwarnung "+roles[k].name);
            steps(93);check(bool(p[1].stress)==closeBy&&shots.empty(),"Zweitfinale "+roles[k].name);
        }
    }
    arena(devId,false);steps(1,change);steps(1,changeFinal);steps(1,cycle);
    check(!p[0].skillMode&&!p[0].finishMode&&!p[0].cmd,"Klassisches Regelsystem");
    arena();steps(4,punch);check(p[0].compiler>0,"Compiler steigt durch Treffer");
    arena();steps(7,{0,false,false,false,true,true});steps(1,cycle);
    check(p[0].cmd==1&&!p[0].charge,"Compiler kann nach gehaltenem Block und Ladeschlag gewählt werden");
    p[0].compiler=100;steps(9,{0,false,false,false,true,true});steps(1,spell);
    check(p[0].compiler==82,"Compiler mit gehaltenen Zusatztasten ausführen");
    arena();steps(1,cycle);check(p[0].cmd==1,"Compiler weiter");
    auto left=cycle;left.move=-1;steps(1,left);check(!p[0].cmd,"Compiler zurück");
    for(int n=0;n<11;n++){
        arena();equip(n,cost[n]-1);
        check(p[0].compiler==cost[n]-1&&!p[0].godTime&&!p[0].attack,"Kosten "+tasks[n]);
    }
    arena();equip(0);check(p[0].debugBoxes==180&&p[0].compiler==88,"Debugger");
    arena();p[0].stun=9;p[0].glitch=60;p[0].drain=57;equip(1);
    check(!p[0].stun&&!p[0].glitch&&!p[0].drain&&p[0].compiler==82,"Reboot");
    arena();steps(4,{},punch);int before=p[0].stress;
    steps(50);equip(2);check(before==12&&p[0].stress==6&&!p[0].lastLoss,"Teilrücknahme");
    arena();equip(3);check(p[0].move==4&&shots.size()==1,"Kopie");
    arena();shots={{700,480,-500,0,1,55,1},{850,480,500,0,0,55,1}};equip(4);
    check(shots.size()==1&&shots[0].owner==0,"Nur feindliche Projektile entfernen");
    arena();p[1].x=813;equip(5);steps(34);steps(1,punch);steps(4);
    check(p[0].copyTime>0&&shots.size()==2,"Zwei Klone");
    steps(20);check(p[1].stress>0,"Klone treffen außerhalb der gewöhnlichen Reichweite");
    arena();run.props={56,23,0};equip(6);check(!run.props[0]&&!run.props[1],"Hotfix");
    arena();p[1].super=100;equip(7);steps(150);check(p[1].super==75,"Memory Leak");
    arena();equip(8);check(p[1].pixelTime&&p[1].glitch&&p[0].pixelTime,"Pixelumgebung");
    arena();auto pos=decks[1].x;decks[1].x+=86;run.props[1]=19;ev=5;evTime=100;equip(9);
    check(!evTime&&ev==-1&&!run.props[1]&&decks[1].x==pos,"Git Revert");
    arena();equip(10);check(!p[0].compiler&&p[0].godTime==240,"Godmode kostet volle Ladung");
    steps(17);check(!p[1].stress,"Godmode kündigt sich an");
    steps(1);check(p[1].stress==32&&p[1].pixelTime&&p[0].compiler==36,"Godmode zahlt Treffer neu ein");
    for(int dir:{-1,1}){
        arena(2);auto& f=p[0];f.x=dir>0?decks[0].x-7:decks[0].x+decks[0].w+7;
        f.ground=-1;f.y=562;f.vy=411;steps(6,guard);
        check(f.ledge>0&&f.vy==0&&f.y==decks[0].y+42,"Kante halten");
        steps(1,punch);check(!f.ledge&&f.move==Free&&f.vy<0,"Befreiungsschlag");
        arena(2);f.x=dir>0?decks[0].x-7:decks[0].x+decks[0].w+7;
        f.ground=-1;f.y=562;f.vy=411;Keys climb=guard;climb.move=dir;
        steps(8,climb);check(f.wallRun>0&&f.y<540,"Wandlauf");
        arena(2);p[0].ground=-1;p[1].ground=-1;p[0].y=p[1].y=370;p[1].x=600+dir*53;
        steps(1,{dir,false,true});steps(12);steps(1,{dir,false,true});
        check(p[0].move==AirCombo,"Luftfolge nach Treffer");
        arena(2);p[1].x=600+dir*48;steps(1,{dir,false,true,false,true});
        steps(1,guard);check(p[1].stress==17,"Wurf nach unten");
        arena(2);p[1].x=600+dir*48;steps(1,{dir,false,true,false,true});
        steps(1,{0,true});check(p[1].vy< -500,"Wurf nach oben");
    }
    arena(2);steps(1,{0,false,true,false,false,true});steps(6);
    check(p[1].stress==13,"Bodenangriff");
    arena(2);p[0].super=57;p[1].stress=140;steps(1,{0,false,true,false,false,true});
    check(p[0].move==Smash&&p[0].super==7,"Situationsfinisher");steps(14);check(p[1].stress>140,"Finisher trifft");
    arena(2);p[0].stun=25;p[0].super=32;steps(1,cycle);
    check(!p[0].stun&&p[0].super==2&&p[0].breakTime>0,"Kombobrecher");
    arena(2);shots={{725,500,-301,0,1,21,3},{704,500,301,0,0,21,1}};steps(1);check(shots.empty(),"Projektilkollision");
    arena(2,false);shots={{725,500,-301,0,1,21,3},{704,500,301,0,0,21,1}};steps(1);check(shots.size()==2,"Klassische Flugbahnen");
    Keys heavy{0,false,false,false,false,true};
    arena(2);steps(18,heavy,heavy);steps(5);check(!p[0].stress&&!p[1].stress&&p[1].stun,"Konterduell gleich stark");
    arena(2);steps(10,heavy);steps(18,heavy,heavy);steps(5);check(!p[0].stress&&p[1].stress,"Stärkere Ladung gewinnt");
    castle();auto rescue=spell;rescue.hit=true;steps(1,rescue);
    check(p[2].vy< -800&&p[2].rescue&&p[0].assistTime>0,"Teamrettung");
    arena(1);run.props[1]=360;steps(1,spell);
    check(run.props[1]==0&&p[0].move==Save,"Torsten repariert");
    namespace fs=std::filesystem;
    namespace l=academy;
    auto folder=fs::temp_directory_path()/("EPC120-Lernen-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
    if(!fs::create_directory(folder))return 2;
    saveFile=folder/"Probe";
    auto file=l::file();
    {
        std::ofstream out(file);
        out<<"EPC_ACADEMY_1 1 1\n";for(int n=0;n<l::End;n++)out<<(n?0:1)<<" ";
        for(int j=0;j<33;j++)out<<(j==1?"1 1 0 1 0":j==32?"1 0 0 0 1":"0 0 0 0 0")<<"\n";
        out<<"END\n";
    }
    l::load();
    check(!l::damaged&&l::data.roster==33&&l::data.board[1].wins==1&&l::seasonGames()==528,
        "Angefangene 33er-Saison retten");
    check(l::save(),"Migration speichern");l::load();
    check(!l::damaged&&l::data.roster==33&&l::data.learned[0]==1,"Migration neu laden");
    l::data={};l::data.enabled=true;l::local=true;
    castle();p[1].k=0;p[1].x=413;drop={p[0].x,p[0].y-43,0,80};
    steps(1,rescue);
    check(l::session[0].help==1&&l::session[0].coffee==1,"Hilfe und Kaffeeklau erfassen");
    p[1].x=995;for(int n=0;n<6;n++){steps(1,punch);steps(24);}
    check(l::session[0].spam>0,"Serienmuster");
    p[1].x=p[0].x+170;p[0].lastThreat=1;p[0].revengeTime=55;p[0].vx=-277;
    steps(1,{-1});check(l::session[0].fear>0,"Rückzug erfassen");
    p[1].x=-102;steps(1);l::load();
    auto mem=l::data.memory[devId];
    check(scene==Result&&mem.wins&&mem.teams&&mem.help&&mem.coffee&&mem.fear&&mem.spam,"Profil merkt alle sechs Werte");
    l::local=false;arena();steps(2,punch);check(!l::tracking,"Online bleibt privat");
    fs::remove(file);fs::remove(folder);
    std::cout<<tests<<" Prüfungen, "<<fails<<" Fehler\n";
    return fails?1:0;
}
