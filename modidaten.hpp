#pragma once
// Persistent schedules are independent of match snapshots and replay playback.
namespace shiftFX { extern int damage; void reset(); }
string storyText;
int storyTextSerial=0;
int assignedSquad[4]{-1,-1,-1,-1};
namespace modi {
bool arcadeTimed(int id){
    if(id>=PunchOut)return id!=LivingArena&&id!=RalfLab&&id!=TechCall&&id!=Evacuate&&id!=LastDay;
    return (id>=MailAll&&id<=FakeSick&&id!=Twins&&id!=MailAll)||id==Outing||id==CaptureCoffee||id==Express||id==Empire||id==Bean||id==Inventory||id==OfficeKart||
        id==Virus||id==Golf||id==Invisible||id==SlowChaos||id==CompanyWar;
}
int arcadeSide(int i);
bool floorReady(int j,float x=-1);
void guideGhost(int i,Keys k);
void workdayStart(bool automatic=false);
bool nightProject();
bool monday();
bool tuesday();
int sportPick=-1;
const string sportNames[]={"Firmenfußball","Bürostuhlrennen","Gabelstapler-Rennen","Paketweitwurf","Papierflieger-Weltmeisterschaft","Kaffee-Synchrontrinken","Aktenschrank-Weitwurf","Büroklammer-Bogenschießen","Drucker-Hindernislauf","Firmen-Basketball","Hallenhockey mit Wischmopp","Dienstwagen-Derby"};
bool onWheels(){return rule==Forklift||rule==Royale||rule==Weekend||rule==Pong||rule==Contract||rule==OfficeKart||rule==Golf||rule==Pilot;}
bool drive(int i,Keys& key);
bool invisible(int i);
struct StrikeRecord{
    int chapter=0,votes=0,tasks=0,secrets=0,precision=0;
};
struct Unit{
    float x=0,y=0,vx=0,vy=0;
    int hp=0,id=0,lock=0;
};
struct Field{
    Unit npc[64]{};
    int rival=-1,value=0,cycle=0,token=0,remaining=0,boost=0,deadline=0;
    int marker[4]{},power[4]{},timer[4]{},lap[4]{};
    int signs=0,jobs=0,secrets=0,inside=0;
    bool task=false,found=false;
};
struct Bracket {
    int size=0,played=0,stageId=0;
    int role[64]{},desk[64]{},field[127]{};
    bool complete()const{return size&&played==size-1;}
    int entrant(int side)const{return field[played*2+side];}
    int roundSize()const{
        int first=0;
        for(int n=size;n>=2;n/=2){
            if(played<first+n/2)return n;
            first+=n/2;
        }
        return 1;
    }
};
struct Board{
    int campaign=0,blue=0,red=0,rounds=0,target=0;
};
struct DeepShift{
    int room=1,bonus[4]{},best=0;
};
struct Session{
    int cash[4]{},level[4]{},tools[4]{},disabled[4]{},cool[4]{};
    int sector[12]{},tail[4]{},pace=0,index=0,outcome=0;
    Board map;
};
struct Season {
    StrikeRecord second,third,fourth,fifth,sixth,fork;
    int endings6=0;
    bool branch=false,forked=false;
    StrikeRecord& timeline(){return branch?fork:sixth;}
    int endings5=0;
    int endings4=0;
    Board map;DeepShift deep;
    int seen=0;
    Bracket cup;
    int mission=0,signatures=0,wave=1,medals[5]{},lastStory=0;
    bool dirty=false;
};
Season career,demo;
bool preview=false;
Season& file(){return preview||customSession?demo:career;}
struct SandboxOptions {
    int scale=1,tempo=1,damage=1,frequency=1,gravity=1,event=0;
    bool infinite=false,finals=false;
} lab;
struct State {
    int seats[2]{0,1},team[4]{0,1,0,1},leader=0,hidden=0;
    int wave=0,mission=0,boss=0,score[2]{},meter[2]{},oldHits[4]{},switched[4]{};
    int owner=-1,lock=0,windup=0,charge=0,fuse=0,roundSize=0;
    int activeSeats=0,last=-1,choice=0,signatures=0,ability[5]{},effect=0;
    float x=640,y=473,vx=0,vy=0;
    SandboxOptions custom;
    Field field;
    int invoice=0;
    bool nextGen=false,third=false,fourth=false,fifth=false,sixth=false,day=false;
    Session room;
};
constexpr int rooms[]={1,0,4,2,3,11,8,5,17,18,16};
const string chapters[]={"Die letzte Tasse","Aufstand der Maschinen","Der Toner schlägt zurück","Systemfehler 404",
    "Die verlorene Palette","Das Urlaubsgesuch","Currywurst-Katastrophe","Die Sitzung des Grauens","Der Angriff","Der letzte Stempel","Nachspiel im TATARUS-Labor"};
const string bosses[]={"Sortierdrohne","Drucker des Grauens","Personalchef","Kaffee-Koloss","Geschäftsführung","P.O.S.T.","Ralf Krümmel","Toner-Titan","Paketdrohne XL","Frau Fehlzeit","Lohnvernichter","Kernschmelze","K.R. 404","PLUS 300","Produktionsleiter","Retourenkönig","MEGA-KUVERT 9000","Die Personalakte","Datenschutzdrache","Konzernprüfer","Überstundenhydra","Windows-Update-Golem","RALF.EXE",
    "Autonomer Kaffeeautomat","PRINTOS 9000","Digitaler Schichtleiter","Personalakten-Titan","Betriebsrats-Golem","Paketkoloss",
    "Chat-Bert Ultra","BUG-404 Omega","Korrumpierter Compiler","NACHTSCHICHT.EXE","Stefan","Montagsfehler",
    "Unsterblicher Netzwerkdrucker",
    "Siebenköpfige Personalabteilung",
    "Gehaltskürzer",
    "Windows-Update-Titan",
    "Mutierte Kaffeemaschine",
    "Konzernvorstand",
    "CHAT-BERT ULTRA",
    "Excel-Monster",
    "Fehler ohne Fehlercode",
    "DARK RALF",
    "Der unsterbliche Montag", "Die Stechuhr der Verdammnis", "Microsoft-Update um 15:59 Uhr", "Der hundertköpfige Betriebsrat", "Der allwissende Kaffeeautomat", "Ralf aus einer anderen Zeitlinie", "Die fehlerhafte Sicherungskopie", "Der Compiler ohne Fehlermeldung", "Die Geschäftsleitung aus der Zukunft", "Der personifizierte Dienstag", "Die ewige Überstunde", "RALF PRIME"};
const string perks[]={"Schnelle Hände","Dritter Sprung","Sprengpost","Pausenkaffee","Schutzschild"};
const string modifiers[]={"Doppelte Wucht","Federgewicht","Voller Balken","Eilzustellung","Doppeltes Porto"};
int decision=0,secret=-1,leader=-1;
constexpr int gauntlet[]={14,1,2,3,4,5,6,7,8,9,10,11,12,13};
const string dieFaces[]={"Riesen","Schwerelos","Teleport-Treffer","Schlag und Spezial vertauscht","Unsichtbar","Finale ohne Ende"};
bool prepared=false,secondStory=false,thirdStory=false,fourthStory=false,fifthStory=false,sixthStory=false,launchDay=false;
int vehicle[4]{0,1,2,0},mapTarget=-1,roomPerk=-1;
string bookTitle(){return sixthStory?"Die Zeitschleife":fifthStory?"Der Montag des Grauens":fourthStory?"Projekt Nachtschicht":thirdStory?"Operation Retouren-Rebellion":secondStory?"Operation Betriebsstillstand":"Operation Feierabend";}
bool rebellion();
bool hiddenRole(int r){return r==SpyCouncil||r==Mole||r==Undercover;}
bool asymmetry(int r){return r==Council||r==Executive||r==Trainee||r==Hide;}
bool coop(int value){return value==Evacuate||value==TechCall||value==LastDay||value==MailAll||value==Night||value==Story||value==Zombie||value==Defense||value==Rush||value==Horror||value==Uprising||value==Endurance||value==Timeline||value==Outing||value==Marathon||value==DebugTeam;}
bool sides(int value){return value==SocketWar||value==Negotiate||value==Football||value==Heist||value==Combo||value==Pong||value==CaptureCoffee||value==Cable||value==CompanyWar;}
int side(int i);
void setup();
void spawnSeat(int i,int& m,int& k,int& hp);
}
