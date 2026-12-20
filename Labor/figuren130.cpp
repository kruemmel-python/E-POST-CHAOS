#include "core.inc"
#include "steuergriffe.hpp"
#include <iostream>
#include <set>
int tests=0,fails=0;
void check(bool value,const string& label){
    ++tests;if(!value){std::cerr<<"FEHLER "<<label<<"\n";++fails;}
}
const Keys punch={0,false,true},skill={0,false,false,true},guard={0,false,false,false,true};
const Keys spell={0,false,false,true,true,true},cycle={0,false,true,false,true,true};
void arena(int role=devId,bool modern=true,int dir=1,int partner=-1){
    opt={};opt.stage=5;opt.lives=1;opt.chaos=false;opt.frequency=0;opt.modern=modern;opt.difficulty=14;
    cpuShow=false;mode[0]=1;mode[1]=2;mode[2]=mode[3]=0;slot[0]=role;slot[1]=2;
    if(partner>=0){opt.rule=Teams;mode[2]=4;slot[2]=partner;}
    rng.seed(3165);begin();frame=0;
    for(int j:{0,1,2})if(p[j].mode){
        auto& f=p[j];f.ground=0;f.y=535;f.x=600+dir*56*(j==2?-1:j);f.face=j==1?-dir:dir;
    }
}
void steps(int n,Keys a={},Keys b={},Keys c={}){
    Keys input[]={a,b,c,{}};
    while(n-->0)tick(input);
}
void equip(int n,int energy=100){
    p[0].cmd=n;p[0].compiler=energy;steps(1,spell);
}
void duos(){
    std::set<std::pair<int,int>> pairs;std::set<string> names;std::set<int> ids;
    for(auto& d:duo::list){
        string title=d.title;
        check(pairs.insert({min(d.left,d.right),max(d.left,d.right)}).second,"Paar doppelt "+title);
        check(names.insert(title).second,"Name doppelt "+title);
        ids.insert(d.left);ids.insert(d.right);
        for(int dir:{-1,1})for(bool flip:{false,true})for(bool block:{false,true}){
            reverseOrder=flip;
            int a=flip?d.right:d.left,b=flip?d.left:d.right;
            arena(a,true,dir,b);p[0].super=p[2].super=100;
            Keys defense=block?guard:Keys{};
            steps(1,skill,defense,skill);
            int id=duo::index(a,b);
            check(id>0&&p[0].tandem==id&&p[2].tandem==id&&p[0].super==0&&p[2].super==0,"Start "+title);
            steps(17,{},defense);
            check(!p[1].stress&&shots.empty(),"Warnzeit "+title);
            steps(42,{},defense);
            check(block?!p[1].stress&&desk::sheet.line[1].blocks>0:p[1].stress>0,"Wirkung "+title);
            check(!p[0].stress&&!p[2].stress,"Teamkontakt "+title);
        }
    }
    reverseOrder=false;
    check(ids.size()==100&&names.size()==200&&pairs.size()==200,"Alle 100 Figuren in 200 Paarungen");
    arena(10,false,1,1);p[0].super=p[2].super=100;steps(1,skill,{},skill);
    check(p[0].move==technique::Pair&&!p[0].tandem,"Klassisches Team-Finale erhalten");
    arena(10,true,1,1);p[0].super=p[2].super=100;p[2].x=240;steps(1,skill,{},skill);
    check(!p[0].tandem&&!p[2].tandem,"Keine Kombination über Distanz");
    arena(10,true,1,1);p[0].super=p[2].super=100;p[2].mode=3;steps(1,skill);
    check(p[0].tandem==1&&p[2].tandem==1,"KI antwortet auf Teamfinale");
}
void techniques(){
    using namespace technique;
    arena(2);p[1].x=707;steps(1,{1,false,false,false,true});steps(5);steps(1,punch);steps(5);
    check(p[0].move==RollCut&&p[1].stress>=10,"Angriff aus Rolle");
    arena(2);steps(1,{1,false,true,false,true});check(p[0].grapple==1,"Griff beginnt");
    steps(1,{0,false,true},{0,true,true});check(!p[1].stress&&p[0].grapple<0&&p[1].vy<0,"Aus Griff befreit");
    arena(2);p[0].x=decks[1].x+8;p[0].ground=1;p[0].y=decks[1].y;
    steps(1,{0,true,false,false,true});check(p[0].phasing&&p[0].ground<0&&p[0].y>decks[1].y,"Durchlässige Plattform");
    arena(2);p[0].x=decks[0].x-2;p[0].y=decks[0].y+29;p[0].stun=12;p[0].ground=-1;
    steps(1,{-1,true});check(!p[0].stun&&p[0].vx<0&&p[0].vy<0,"Abfedern an der Wand");
    arena(2);p[1].x=804;shots={{644,485,-460,0,1,42,1}};
    steps(1,{0,false,true,false,true});check(shots.empty()&&p[0].captured==2&&!p[0].stress,"Fangen");
    steps(1,punch);steps(19);check(!p[0].captured&&p[1].stress>0,"Zurückwerfen");
    arena(2);p[1].x=783;shots={{644,485,-460,0,1,42,1}};
    steps(1,{0,false,false,false,true,true});
    check(shots.size()==1&&shots[0].owner==0&&shots[0].vx>0&&!p[0].stress,"Reflexion");
    steps(25);check(p[1].stress>0,"Reflektiertes Geschoss trifft Absender");
    arena(2);shots={{644,485,-460,0,1,42,1,0,0,desk::Ultimate}};
    steps(1,{0,false,false,false,true,true});
    check(!p[0].stress&&shots[0].owner==1&&desk::sheet.line[0].blocks==1,"Finale nicht reflektierbar");
    arena(2);steps(90,guard);check(p[0].stun&&p[0].fatigue&&desk::sheet.line[0].breaks==1,"Erschöpfung");
    arena(2);Keys hold{0,false,false,true,false,true};steps(19,hold,hold);steps(5);
    check(p[0].move==Clash&&p[1].move==Clash&&!p[0].stress&&!p[1].stress,"Gleichzeitige Ladung");
    arena(2);stage=7;p[0].x=shiftFX::crateX(1);p[1].x=989;run.props[1]=180;
    steps(1,{0,false,true,false,false,true});steps(5);
    check(std::count_if(shots.begin(),shots.end(),[](auto& q){return q.kind==64;})==2,"Paketkombination");
}
void compiler(){
    using namespace technique;
    arena();steps(16,cycle);check(!p[0].cmd,"Compiler-Rundlauf vorwärts");
    Keys back=cycle;back.move=-1;steps(1,back);check(p[0].cmd==15,"Compiler rückwärts");
    for(int cmd=11;cmd<=15;cmd++){
        arena();equip(cmd,cost[cmd]-1);check(!p[0].attack&&p[0].compiler==cost[cmd]-1,"Kosten "+tasks[cmd]);
    }
    arena();p[1].x=970;equip(11);
    check(shots.size()==2&&shots[0].vx<0&&shots[1].vx>0&&shots[0].vy!=shots[1].vy,"Unabhängige Mäuse");
    steps(16);check(shots.size()==4,"Versetzte Rückwege");
    arena();equip(12);check(p[0].branchTime==360&&p[0].branchX==600,"Branch setzen");
    steps(40);p[0].x=743;equip(12);check(p[0].x==600&&p[0].branchX==743,"Branch wechseln");
    steps(40);equip(12);check(p[0].x==743&&p[0].branchX==600,"Branch zurück");
    arena();equip(13);steps(7);check(p[1].x<p[0].x&&p[1].stress>0,"Drag und Drop versetzt Gegner");
    arena();equip(14);steps(7,{},Keys{0,false,false,false,false,true});
    check(p[1].glitch&&p[1].bluescreen&&!p[1].charge&&p[1].cd>=51,"Taskmanager unterbricht");
    arena();p[1].super=50;equip(7);steps(150);check(p[0].super==25&&p[1].super==25,"Energie übertragen");
    arena();rule=Crumble;run.shift.room.disabled[1]=100;run.shift.room.sector[2]=-1;
    equip(6);check(!modi::needsRepair()&&p[0].compiler==82,"Hotfix schließt Plattformlücke");
    for(int defense=0;defense<4;defense++){
        arena();if(defense==3)p[1].x=1053;
        equip(15);steps(68);
        check(!p[1].stress&&p[0].attack==25&&p[0].rebuild&&p[0].compiler==0,"Reality Rebuild Warnzeit");
        Keys enemy=defense==1?guard:defense==2?Keys{1,false,false,false,true}:Keys{};
        steps(1,{},enemy);
        check(defense==0?p[1].stress==31:!p[1].stress,"Reality Rebuild vermeidbar "+to_string(defense));
        steps(160);check(!p[0].attack&&shots.empty(),"Rebuild-Räumung");
    }
}
void learning(){
    namespace a=academy;
    for(int k=0;k<castSize;k++){
        int n=talent::temper(k);check(n>=0&&n<10&&!talent::story(k).empty()&&talent::rival(k)>=0&&talent::rival(k)<castSize&&talent::rival(k)!=k,"Profil "+roles[k].name);
        for(int type=0;type<10;type++){
            wardrobe::looks[k].personality=type;check(talent::temper(k)==type,"KI-Stil");
        }
        wardrobe::looks[k].personality=-1;
    }
    namespace fs=std::filesystem;
    auto dir=fs::temp_directory_path()/("EPC130-Akademie-"+to_string(GetCurrentProcessId()));
    if(!fs::create_directory(dir)){check(false,"Prüfordner");return;}
    saveFile=dir/"Profil";a::local=true;
    {
        std::ofstream out(a::file());out<<"EPC_ACADEMY_2 1 1 48\n";
        for(int j=0;j<a::End;j++)out<<(j?0:1)<<" ";
        for(int j=0;j<48;j++)out<<(j==0?"1 1 0 1 0":j==47?"1 0 0 0 1":"0 0 0 0 0")<<"\n";
        for(int j=0;j<48;j++)out<<j<<" 1 1 0 0 0\n";
        out<<"END\n";
    }
    a::load();check(!a::damaged&&a::seasonGames()==1128&&a::data.memory[47].wins==47,"48er-Saison laden");
    check(a::save(),"Migration speichern");a::load();
    check(!a::damaged&&a::seasonGames()==1128&&a::data.memory[48].wins==0,"Neue Rollen ohne erfundene Daten");
    a::data={};a::data.enabled=true;
    arena(51);p[1].mode=3;p[0].x=decks[1].x+42;p[0].ground=1;p[0].y=decks[1].y;
    a::start();for(int j=0;j<90;j++)a::sample();
    desk::start(0,desk::Punch);p[1].charge=21;hit(1,1,13,91,false,0);
    winner=0;scene=Result;a::finish();a::load();
    check(a::data.memory[51].high==90&&a::data.memory[2].vsPunch==1&&a::data.memory[2].openings==1,"Plattform und eigene Lücke gespeichert");
    scene=Round;p[1].stun=0;p[1].cd=0;p[1].attack=p[1].roll=p[1].charge=0;p[1].ground=0;p[1].vy=0;p[1].jumps=2;p[1].ai={};
    a::predict(1,0,-94,-113,false,1);check(p[1].ai.jump&&p[1].ai.move<0,"KI folgt Plattformgewohnheit");
    a::data.enabled=false;p[1].ai={};a::predict(1,0,-94,-113,false,1);
    check(!p[1].ai.jump,"Lernen ausschaltbar");
    a::local=false;fs::remove(a::file());fs::remove(dir);saveFile.clear();
}
int main(){
    duos();techniques();compiler();learning();
    std::cout<<tests<<" Prüfungen, "<<fails<<" Fehler\n";
    return fails?1:0;
}
