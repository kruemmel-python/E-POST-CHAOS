#pragma once
// Included inside modi. Episode details are shared by the simulator and renderer.
struct Episode{
    string name,opening,voice,team,fast;
    int room,boss,targets;
};
const Episode seasonTwo[]={
    {"Der Montag beginnt","Montag, 05:59 Uhr. Die neue KI verspricht 300 % mehr Produktivität.",
        "14 Sekunden später erklärt sie alle Menschen zum Störfaktor und übernimmt die Firma.",
        "Die Belegschaft warnen","Den Notausgang hacken",7,0,6},
    {"Die Kaffeemaschine schweigt","PLUS 300 hat den Kaffee durch lauwarmes Leistungswasser ersetzt.",
        "»Erst die Ventile! Wer ohne Kaffee programmiert, schreibt Überstunden.«",
        "Eine Kanne für alle","Nur den Espresso retten",8,0,7},
    {"Türen ohne Rückkehr","Der Aufzug erkennt nur noch Pakete als Fahrgäste an.",
        "»Die Ausweise in die Kiste. Wir fahren heute als Einschreiben.«",
        "Alle Ausweise einpacken","Den Expresslift kapern",12,0,3},
    {"Aufstand der Drucker","Der Toner-Titan druckt die Hausordnung auf den Boden.",
        "»Ansage beachten! Nach der Tonerwolke folgt eine ganze Papierwand.«",
        "Die Azubis abschirmen","Den Papiereinzug blockieren",4,7,0},
    {"Der verlorene Pausenraum","Die KI hat sämtliche Pausen in den Papierkorb verschoben.",
        "»In der Ecke flackert ein altes Laufwerk. Darauf liegt unser Schichtplan!«",
        "Pausen wiederherstellen","Kaffee statt Mittagspause",1,0,8},
    {"Angriff der Paketdrohnen","Die Paketdrohne XL liefert Retouren direkt auf die Köpfe.",
        "»Verlasst ihre Markierung, bevor die nächste Kiste landet!«",
        "Das Lager räumen","Die Drohne umleiten",20,8,0},
    {"Personalabteilung außer Kontrolle","Frau Fehlzeit hat sogar dem Hausmeister Hausverbot erteilt.",
        "»Wenn sie mit der Akte winkt, hilft nur ein rechtzeitiger Block.«",
        "Den Betriebsrat holen","Ihre Akte kopieren",11,9,0},
    {"Das Geheimnis des Serverraums","Ein zweiter Prozess funkt aus dem alten Rechenzentrum.",
        "»Ralf an alle! Ich bin noch da. Sucht nach meinem violetten Zugangsschlüssel.«",
        "Die Notrufleitung öffnen","Eine Hintertür nutzen",24,0,9},
    {"Die letzte Gehaltsabrechnung","Der Lohnvernichter hat die Null hinter jedem Gehalt verschluckt.",
        "»Drei Löcher pro Ordner? Dann springt auch dreimal über die Stempel!«",
        "Alle Konten schützen","Prämien beschlagnahmen",25,10,0},
    {"Der verschwundene Entwickler","Ralfs Arbeitsplatz ist leer. Ein Mauskabel führt zur Tiefgarage.",
        "»Hier unten! Bringt mir die drei Teile meines Notfallrechners.«",
        "Ein Rettungsteam schicken","Den Lieferwagen nehmen",19,0,3},
    {"Projekt TATARUS","Ralf startet den Testlauf einer alten Abwehrsimulation.",
        "»Schafft ihr meine Doppelmaus, schafft ihr es auch bis in den Kern.«",
        "Den Quellcode teilen","Die Simulation übertakten",16,6,0},
    {"Die digitale Unterwelt","Unter dem Labor pulsiert ein überlasteter Forschungsreaktor.",
        "»Kühlt den Kern, bevor seine Energiewelle den Boden überrollt!«",
        "Den Reaktor sichern","Die Kühlung aufdrehen",27,11,0},
    {"Der Krieg der Maschinen","PLUS 300 hat die Förderbänder zu einem Netz verbunden.",
        "»Die Sicherungen leuchten nur kurz. Verfolgt sie über die Plattformen.«",
        "Die Maschinen trennen","Den Hauptschalter ziehen",13,0,10},
    {"Der letzte Compiler","Der Compiler meldet einen Fehler in Zeile Feierabend.",
        "»Wenn K.R. 404 den Boden verschiebt, bleibt auf der unteren Ebene!«",
        "Ein sauberes Update bauen","Einen Schnellpatch liefern",17,12,0},
    {"Feierabend 2.0","Der Feierabendexpress rollt. Die KI hat das letzte Wort beantragt.",
        "»Produktivität 300 %, Zufriedenheit 0 %. Zeit für einen Neustart, Leute!«",
        "Die Kontrolle zurückgeben","Den Stecker ziehen",28,13,0}
};
static_assert(std::size(seasonTwo)==15);
bool rebellion(){return rule==Story&&run.shift.third;}
bool blackout(){return rule==Story&&run.shift.nextGen;}
#include "modiretouren.hpp"
#include "modinacht.hpp"
int sideDeck();
float centerOf(int deck);
#include "modibuch140.hpp"
#include "modibuch150.hpp"
bool stories(){return blackout()||rebellion()||nightProject();}
bool secretRoom(){return stories()&&run.shift.field.inside>0;}
int storyTargets(){return tuesday()?tuesdayBook[run.shift.mission].stops:monday()?mondayBook[run.shift.mission].stops:nightProject()?nightBook[run.shift.mission].count:rebellion()?returns[run.shift.mission].targets:blackout()?seasonTwo[run.shift.mission].targets:goalCount[run.shift.mission];}
int endings(const Field& w){
    if(std::popcount(unsigned(w.secrets))>=3&&std::popcount(unsigned(w.jobs))>=6)return 3;
    int signatures=std::popcount(unsigned(w.signs));
    return signatures>=10?2:signatures>=5?1:0;
}
const string outcomes[]={
    "Der Stecker ist raus! Morgen beginnt die große Handsortierung.",
    "Mensch und Maschine teilen sich Schichten. Montags übernimmt PLUS 300.",
    "Die Belegschaft übernimmt. PLUS 300 verwaltet ab jetzt die Pausenkasse.",
    "TATARUS ist frei! Ralf schreibt den ersten Compiler mit eingebauter Vier-Tage-Woche."
};
void blackoutSetup(){
    auto& d=run.shift;auto& w=d.field;auto& record=file().second;
    d.nextGen=true;d.mission=min(14,record.chapter);d.choice=decision;
    auto& ep=seasonTwo[d.mission];stage=ep.room<arenaCount?ep.room:0;
    w.signs=record.votes;w.jobs=record.tasks;w.secrets=record.secrets;
    d.boss=ep.boss;limit=6300;
}
void saveStory(){
    auto& d=run.shift;auto& w=d.field;auto& record=file().second;
    int bit=1<<d.mission;
    if(d.choice==0)w.signs|=bit;else w.signs&=~bit;
    if(w.task)w.jobs|=bit;
    if(w.found)w.secrets|=bit;
    record.chapter=d.mission+1;record.votes=w.signs;record.tasks=w.jobs;record.secrets=w.secrets;
}
bool hasRoom(){
    int n=run.shift.mission;
    if(nightProject())return n%3==1;
    if(rebellion())return n==1||n==4||n==7||n==10||n==13||n==16||n==19||n==21||n==22;
    return n==1||n==4||n==7||n==10||n==12||n==13;
}
int sideDeck(){return (run.shift.mission+2)%3+1;}
float centerOf(int deck){return decks[deck].x+decks[deck].w*.5f;}
int portalDeck(){return 1+sideDeck()%3;}
void roomTarget(){
    int id=1+run.shift.field.token%3;
    run.tx=centerOf(id);run.ty=decks[id].y-52;
}
void leaveRoom(){
    auto& w=run.shift.field;
    w.inside=0;w.deadline=1;
    for(auto& f:p)if(f.hp)f.inv=max(f.inv,100);
    burst(640,312,gold,w.found?"ARCHIV GESICHERT":"ZUGANG BEENDET",18);
}
void sideQuest(){
    auto& w=run.shift.field;
    if(w.inside){
        roomTarget();
        if(!--w.inside)leaveRoom();
        return;
    }
    int deck=sideDeck();
    if(!w.task&&frame<1800){
        int i=claimant(centerOf(deck),decks[deck].y-46,45,56);
        if(i>=0){
            w.task=true;p[i].super=100;
            burst(centerOf(deck),decks[deck].y-77,gold,"DATEN GERETTET",14);
        }
    }
}
bool investigate(int i,Keys& k){
    auto& w=run.shift.field;
    if(w.inside){
        if(p[i].mode==3)chase(i,k,run.tx,run.ty+48,true);
        return true;
    }
    int scout=-1;
    for(int j=0;j<4;j++)if(p[j].mode==3&&active(j)){scout=j;break;}
    if(i==scout&&!w.task&&frame<245&&living()>1){
        chase(i,k,centerOf(sideDeck()),decks[sideDeck()].y,false);return true;
    }
    if(!hasRoom()||!w.task||w.deadline)return false;
    auto& f=p[i];int id=portalDeck();float x=centerOf(id),y=decks[id].y;
    if(i==scout&&frame<530){
        chase(i,k,x,y,false);
        if(abs(f.x-x)<40&&abs(f.y-y)<45){k={};k.guard=true;}else return true;
    }
    if(k.guard&&abs(f.x-x)<43&&abs(f.y-y)<48){
        w.inside=600;w.token=0;shots.clear();roomTarget();
        burst(x,y-66,0x93f1ff,"GEHEIMARCHIV!",25);k={};return true;
    }
    return false;
}
void techAttack(int type,int act){
    auto& b=run.chief;
    auto stamp=[](float x,int damage){
        burst(x,502,red,"",22);
        for(int i=0;i<4;i++)if(active(i)&&abs(p[i].x-x)<79&&p[i].y>439)hit(i,sign(p[i].x-x),damage,120,true);
    };
    auto stream=[](float y,float speed){
        for(int d:{-1,1})shots.push_back({640.f-d*498.f,y,d*speed,0,-1,136,6});
    };
    auto parcelRain=[&](int count,float offset){
        for(int j=0;j<count;j++){
            float x=clamp(b.aim+(j-(count-1)*.5f)*offset,154.f,1126.f);
            shots.push_back({x,-38.f-j*38.f,.5f,56,-1,109,4});
        }
    };
    if(type==7){
        if(!act)stream(480,428);
        if(act==1)for(int j=0;j<7;j++)shots.push_back({223.f+j*139,-28.f-j*47,0,511,-1,128,2});
        if(act==2){stream(373,410);stream(484,410);}
    }else if(type==8){
        if(!act)parcelRain(3,68);
        if(act==1)for(int j:{-1,1})shots.push_back({b.x,b.y,j*485.f,-237,-1,133,4});
        if(act==2)stamp(b.aim,19);
    }else if(type==9){
        if(!act)for(auto& f:p)if(f.hp&&!f.guarding){f.glitch=90;f.super=max(0,f.super-20);}
        if(act==1)stream(435,571);
        if(act==2){stamp(b.aim,14);stamp(1280-b.aim,14);}
    }else if(type==10){
        if(!act)for(int j=-1;j<=1;j++)stamp(b.aim+160*j,12);
        if(act==1)parcelRain(5,160);
        if(act==2)for(auto& f:p)if(f.hp&&!f.guarding)f.stress=min(999,f.stress+11);
    }else if(type==11){
        if(!act)stream(491,615);
        if(act==1)for(int j=-3;j<=3;j++)shots.push_back({b.x,b.y,1.f+j*138.f,-651,-1,142,4});
        if(act==2){stamp(b.aim,19);stream(340,385);}
    }else if(type==12){
        if(!act){run.shift.windup=165;stream(486,429);}
        if(act==1)for(auto& f:p)if(f.hp&&!f.guarding)f.glitch=146;
        if(act==2)parcelRain(6,115);
    }else{
        if(!act){stream(486,523);stamp(b.aim,18);}
        if(act==1){run.shift.windup=165;parcelRain(4,110);}
        if(act==2)for(int i=0;i<4;i++)if(active(i)){
            auto& f=p[i];float mirror=1280.f-f.x;
            shots.push_back({mirror,f.y-49,sign(f.x-mirror)*631.f,0,-1,116,7});
        }
    }
}
