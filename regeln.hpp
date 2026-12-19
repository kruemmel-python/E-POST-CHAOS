#pragma once
#include <deque>
#include <filesystem>
enum Rule {Classic,Clocked,Teams,Collect,Practice,Targets,Chief,Tour,Survival,RuleCount};
const string rules[]={"Feierabend","Zeitvertrag","Schichtduell","Portojagd","Einarbeitung","Express-Check","Chefvisite","Karriere","Dauerschicht"};
const string goals[]={
    "Der letzte Platz mit Leben gewinnt.",
    "K. o. gibt +1, Rausfliegen −1. Die meisten Punkte gewinnen.",
    "P1 und P3 gegen P2 und P4. Eigene Leute sind sicher.",
    "Sammle Marken. Wer rausfliegt, verliert die Hälfte.",
    "P1 trainiert am Dummy. T wechselt die KI, I ruft Gegenstände.",
    "P1 trifft zehn Zielbriefe, bevor die Uhr abläuft.",
    "Alle aktiven Plätze gegen den Produktionsleiter. Trefft den Stuhl!",
    "P1 besteht fünf Einsätze und stellt sich dann dem Chef.",
    "P1 gegen immer neue Kollegen. Wie viele schaffst du?"};
const string stages[]={"Kuvertierhalle","Pausenraum","Servernacht","Laderampe","Drucksaal","Direktion","Werkstatt"};
const string taglines[]={"Richtungswechsel am Band","Kaffeetische auf Rollen","Datenlift in Bewegung","Achtung, Seitenwind!","Papierwalzen im Eilgang","Konferenztisch mit Aussicht","Deine eigene Bühne"};
const string difficultyName[]={"Azubi","Profi","Legende"};
const string missions[]={"Probezeit","Nachtschicht","Expressauftrag","Doppelschicht","Die Chefetage","Letzte Abmahnung"};
const string orders[]={"Besiege Alex","Besiege Ingo im Serverraum","Triff zehn Briefe in 45 Sekunden",
    "Schlage Lutz und Dieter im Doppel","Gewinne gegen Stefan mit nur einem Leben","Zerlege den Bürostuhl!"};
struct Options {int rule=Classic,stage=0,lives=3,seconds=90,difficulty=1,frequency=1,gravity=1;bool chaos=true,music=true;} opt;
struct Records {
    int rounds=0,kos=0,chiefs=0,targetTime=0,wave=0,cups=0,stamps=0,heroes=0,arenas=0;
} records;
using Layout=std::array<Platform,4>;
const Layout presets[]={
    {{{172,936,535},{300,227,409},{753,227,409},{531,218,292}}},
    {{{172,936,535},{268,185,428},{827,185,428},{478,324,318}}},
    {{{172,936,535},{202,244,360},{834,244,360},{534,212,405}}},
    {{{172,936,535},{216,195,425},{835,228,310},{480,274,383}}},
    {{{172,936,535},{261,286,337},{732,286,337},{547,186,435}}},
    {{{172,936,535},{218,244,399},{818,244,399},{464,352,272}}}
};
Layout workshop=presets[0];
Layout layout(int id){return id==6?workshop:presets[id];}
std::filesystem::path saveFile;
bool saveFailed=false;
void saveBook(){
    if(saveFile.empty())return;
    std::ofstream out(saveFile);
    auto a=records;
    out<<a.rounds<<" "<<a.kos<<" "<<a.chiefs<<" "<<a.targetTime<<" "<<a.wave<<" "<<a.cups<<" "<<a.stamps<<" "<<a.heroes<<" "<<a.arenas<<"\n";
    for(auto d:workshop)out<<d.x<<" "<<d.w<<" "<<d.y<<"\n";
    out.flush();saveFailed=!out;
}
void readBook(){
    std::ifstream in(saveFile);
    Records a;
    if(in>>a.rounds>>a.kos>>a.chiefs>>a.targetTime>>a.wave>>a.cups>>a.stamps>>a.heroes>>a.arenas)records=a;
    Layout work=presets[0];
    for(auto& d:work)if(!(in>>d.x>>d.w>>d.y))return;
    for(int i=1;i<4;i++){
        auto d=work[i];
        if(!(d.x>=120&&d.x+d.w<=1160&&d.w>=120&&d.w<=360&&d.y>=205&&d.y<=462))return;
    }
    work[0]=presets[0][0];workshop=work;
}
int rule=0,stage=0,chapter=0,limit=0,trainingItem=0;
int team(int i){return rule==Teams?i%2:rule==Chief?0:opt.rule==Tour&&chapter==3?(i!=0):i;}
bool enemy(int i,int j){return j<0||team(i)!=team(j);}
bool timed(){return rule==Clocked||rule==Collect||rule==Targets;}
bool solo(int n){return n==Practice||n==Targets||n==Tour||n==Survival;}
struct Stats {int kos=0,falls=0,hits=0,points=0,goods=0;};
struct Manager {
    float x=640,y=411,aim=640;
    int health=0,maximum=0,flash=0,cycle=0,action=0,phase=0;
};
struct Bonus {float x=0,y=0;int life=0;};
struct Progress {
    Stats stats[4];
    Manager chief;
    vector<Bonus> coins;
    int count=0,target=0;
    float tx=0,ty=0;
    bool dummy=true,passed=false;
} run;
struct Snapshot {
    int frame,ev,evTime,shake;
    Fighter actors[4];
    Platform ground[4];
    vector<FX> effects;
    vector<Missile> projectiles;
    Pickup item;
    Progress progress;
};
std::deque<Snapshot> film;
int playback=-1;
void snapshot(Snapshot& a){
    a.frame=frame;a.ev=ev;a.evTime=evTime;a.shake=shake;
    std::copy_n(p,4,a.actors);std::copy_n(decks,4,a.ground);
    a.effects=fx;a.projectiles=shots;a.item=drop;a.progress=run;
}
void capture(){
    if(frame<=0 || frame%2)return;
    if(film.size()>=240)film.pop_front();
    snapshot(film.emplace_back());
}
void project(const Snapshot& a){
    frame=a.frame;ev=a.ev;evTime=a.evTime;shake=a.shake;
    std::copy_n(a.actors,4,p);std::copy_n(a.ground,4,decks);
    fx=a.effects;shots=a.projectiles;drop=a.item;run=a.progress;
}
Snapshot finalFrame;
void stopFilm(){
    if(playback>=0){project(finalFrame);playback=-1;scene=Result;}
}
void startFilm(){
    if(film.empty())return;
    autoNext=0;
    snapshot(finalFrame);
    playback=0;scene=Replay;
}
// F6 keeps the player's keyboard/gamepad assignments intact for the next local round.
int lineup(int i){
    if(!cpuShow)return mode[i];
    if(solo(opt.rule))return i?0:3;
    int total=0;for(int m:mode)total+=m!=0;
    if(opt.rule==Teams){
        if(i<2&&!mode[i]&&!mode[i+2])return 3;
    }else if(total<2&&i<2&&opt.rule!=Chief)return 3;
    if(!total&&i==0)return 3;
    return mode[i]?3:0;
}
void configure(){
    run={};film.clear();playback=-1;
    stage=opt.stage;rule=opt.rule;limit=opt.seconds*60;
    if(rule==Tour){
        const int route[]={1,2,3,4,0,5};
        stage=route[chapter];rule=chapter==5?Chief:chapter==2?Targets:Classic;
        if(rule==Targets)limit=45*60;
    }
    auto d=layout(stage);std::copy_n(d.begin(),4,decks);
    if(rule==Chief){
        int n=0;for(int i=0;i<4;i++)n+=lineup(i)!=0;
        if(opt.rule==Tour)n=1;
        auto& b=run.chief;
        b.health=b.maximum=(225+85*opt.difficulty)+(n-1)*155;
    }
    if(rule==Targets){
        run.tx=640;run.ty=475;
    }
}
void positionTarget(){
    int order[]={0,2,1,3,0,1,2,0,3,0};
    auto d=decks[order[run.count%10]];
    run.tx=d.x+d.w*(run.count%2?.28f:.72f);run.ty=d.y-48;
}
void setupPlayer(int i,int& m,int& k,int& hp){
    if(opt.rule==Tour){
        const int rival[]={9,4,0,6,3,0};
        if(i>0){
            m=(i==1&&chapter!=2&&chapter!=5)||(i==2&&chapter==3)?3:0;
            k=i==1?rival[chapter]:8;
        }
        hp=i==0?(chapter==4?1:3):(chapter==3?1:2);
    }else if(rule==Practice&&i)m=i==1?3:0;
    else if(rule==Targets&&i)m=0;
    else if(rule==Survival&&i){m=i==1?3:0;hp=1;k=(run.count+slot[0]+1)%castSize;}
    if(rule==Clocked||rule==Collect||rule==Practice||rule==Targets)hp=1;
    if(cpuShow&&m)m=3;
}
void shiftPlatforms(){
    auto moveDeck=[](int j,float x,float y){
        auto& d=decks[j];
        for(auto& f:p)if(f.ground==j){f.x+=x-d.x;f.y+=y-d.y;}
        if(drop.id>=0&&abs(drop.y+36-d.y)<1&&drop.x>=d.x&&drop.x<=d.x+d.w){
            drop.x+=x-d.x;drop.y+=y-d.y;
        }
        d.x=x;d.y=y;
    };
    float s=sin(frame*.022f);
    if(stage==1){moveDeck(1,268+94*s,428);moveDeck(2,827-94*s,428);}
    if(stage==2)moveDeck(3,534,340+105*cos(frame*.023f));
    if(stage==4)moveDeck(3,547+s*158,435);
}
void objectiveHit(int i,float x,float y,float reach,float height,int damage,int& mask);
void fall(int i);
void objectives();
void evaluate();
