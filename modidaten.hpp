#pragma once
// Persistent schedules are independent of match snapshots and replay playback.
namespace modi {
struct Bracket {
    int size=0,played=0,stageId=0;
    int role[32]{},desk[32]{},field[63]{};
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
struct Season {
    Bracket cup;
    int mission=0,signatures=0,wave=1,medals[5]{};
    bool dirty=false;
};
Season career,demo;
bool preview=false;
Season& file(){return preview?demo:career;}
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
};
constexpr int rooms[]={1,0,4,2,3,11,8,5,17,18,16};
const string chapters[]={"Die letzte Tasse","Aufstand der Maschinen","Der Toner schlägt zurück","Systemfehler 404",
    "Die verlorene Palette","Das Urlaubsgesuch","Currywurst-Katastrophe","Die Sitzung des Grauens","Der Angriff","Der letzte Stempel","Nachspiel im TATARUS-Labor"};
const string bosses[]={"Sortierdrohne","Drucker des Grauens","Personalchef","Kaffee-Koloss","Geschäftsführung","P.O.S.T.","Ralf Krümmel"};
const string perks[]={"Schnelle Hände","Dritter Sprung","Sprengpost","Pausenkaffee","Schutzschild"};
const string modifiers[]={"Doppelte Wucht","Federgewicht","Voller Balken","Eilzustellung","Doppeltes Porto"};
int decision=0,secret=-1,leader=-1;
bool prepared=false;
bool coop(int value){return value==Night||value==Story;}
bool sides(int value){return value==Football||value==Heist||value==Combo;}
int side(int i);
void setup();
void spawnSeat(int i,int& m,int& k,int& hp);
}
