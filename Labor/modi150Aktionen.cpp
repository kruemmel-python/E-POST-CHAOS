#include "core.inc"
#include <iostream>
namespace futureLab {
using namespace modi;
int errors=0,tests=0;
void verify(bool ok,string msg){
    ++tests;
    if(!ok){++errors;std::cout<<"Fehler Modus "<<rule<<" Frame "<<frame<<" "<<msg<<std::endl;}
}
void reset(int id){
    opt={};opt.rule=id;opt.stage=0;opt.chaos=opt.hazards=false;
    preview=true;cpuShow=false;demo={};secret=0;
    for(int i=0;i<4;i++){slot[i]=i;mode[i]=i?3:1;}
    begin();frame=1;
    for(int i=0;i<4;i++){auto& f=p[i];f.x=i?853:640;f.y=535;f.ground=0;f.wait=f.inv=0;}
}
void press(){
    p[0].x=postTarget(0);
    Keys key{};key.hit=true;tuesdayInput(0,key);
    for(int j=0;j<41;j++){++frame;tuesdayTick();}
}
void actions(){
    reset(PunchOut);
    for(int j=0;j<4;j++)press();
    verify(tuesdayEnd()&&winner==0,"Ausstempeln");
    reset(CoffeeFloor);frame=30;p[0].y=248;tuesdayTick();verify(run.stats[0].points==1,"Trockene Füße");
    reset(SpyCouncil);
    for(int j=0;j<4;j++)press();
    verify(tuesdayEnd()&&winner==0&&run.shift.score[1]==4,"Sabotage");
    reset(SocketWar);frame=60;p[0].x=postTarget(0);tuesdayTick();
    verify(run.shift.score[run.shift.team[0]]==1,"Steckdose");
    reset(PrinterExam);press();verify(run.stats[0].points==1&&run.count==1,"Reparatur");
    reset(LunchFight);press();verify(shots.size()==1&&shots[0].owner==0,"Wurf");
    reset(MissingMail);press();verify(run.stats[0].points==1&&run.shift.room.level[0]==1,"Paket angenommen");
    reset(BossWatch);press();frame=235;tuesdayTick();verify(run.stats[0].points==0,"Erwischt bei Kontrolle");
    reset(TrafficRush);p[0].x=postTarget(0);tuesdayTick();verify(run.stats[0].points==1,"Etappe");
    reset(SalaryTalk);press();press();press();verify(run.stats[0].points==1&&run.shift.room.tools[0]==0,"Verhandlung");
    reset(Promotion);tuesdayTick();verify(run.shift.owner==0,"Mappe");
    p[0].stun=10;tuesdayTick();verify(run.shift.owner==-1,"Mappe fällt");
    reset(StackShift);press();verify(run.stats[0].points==1,"Gestapelt");
    reset(TechCall);for(int j=0;j<12;j++)press();
    verify(tuesdayEnd()&&run.passed&&run.shift.field.value==3,"Notdienst");
    reset(MondayLoop);p[0].x=317;p[0].y=430;tuesdayTick();
    frame=3600;p[0].x=793;run.stats[0].points=14;tuesdayTick();
    frame=3601;tuesdayTick();
    verify(run.shift.field.npc[0].x==317&&p[0].x==317&&run.shift.room.cash[0]==14,"Erste Spur und Wiederanlauf");
    reset(Evacuate);for(int j=0;j<12;j++)press();
    verify(tuesdayEnd()&&run.passed&&run.count==6,"Evakuierung");
    reset(LivingArena);for(int i=1;i<4;i++)p[i].hp=0;
    verify(tuesdayEnd()&&winner==0,"Letzter Überlebender");
    reset(RalfLab);frame=2700;tuesdayTick();verify(run.shift.room.index==3&&p[0].super>=18,"Energiegesetz");
    reset(MassCup);bool rolesSeen[100]{};
    for(int j:roster.role){verify(j>=0&&j<100&&!rolesSeen[j],"Eindeutiger Startplatz");rolesSeen[j]=true;}
    for(int j=1;j<=7;j++){frame=j*480;tuesdayTick();verify(roster.count==(128>>j),"Turnierrunde");}
    int duels=0;for(auto a:run.stats)duels+=a.points;
    verify(tuesdayEnd()&&winner==roster.seat[0]&&duels==99,"99 Duelle");
    reset(LastDay);for(int j=0;j<15;j++)press();
    verify(tuesdayEnd()&&run.passed&&run.count==15,"Letzter Arbeitstag");
}
void competitions(){
    for(sportPick=-1;sportPick<12;sportPick++){
        int score=0,draws=0,empty=0;
        for(int j=0;j<24;j++){
            rng.seed(3171+j);opt={};opt.rule=DeskGames;opt.stage=j*4;opt.difficulty=j%20;
            preview=cpuShow=true;demo={};
            for(int i=0;i<4;i++){slot[i]=(j*4+i)%castSize;mode[i]=i<2+j%3?3:0;}
            begin();Keys keys[4]{};unsigned mask=0;
            for(int t=0;t<12000&&scene==Round;t++){
                mask|=1u<<sportId();tick(keys);
            }
            verify(scene==Result&&desk::sheet.frozen,"Sport beendet");
            verify(sportPick<0?std::popcount(mask)==10:mask==(1u<<sportPick),"Disziplinen");
            int points=0;for(auto v:run.stats)points+=v.points;
            draws+=winner<0;empty+=!points;score+=points;
        }
        std::cout<<"Sport "<<sportPick<<" Wertungen "<<score<<" Remis "<<draws<<" ohne Punkte "<<empty<<std::endl;
        verify(score>0&&empty==0,"Sportwertung mit CPU");
        verify(draws<24,"CPU-Wettbewerb mit mindestens einer Entscheidung");
    }
}
}
int main(){
    saveFile.clear();rng.seed(8050);
    futureLab::actions();futureLab::competitions();
    std::cout<<futureLab::tests<<" Kriterien / "<<futureLab::errors<<" Fehler"<<std::endl;
    return futureLab::errors?1:0;
}
