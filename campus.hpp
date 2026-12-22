#pragma once
namespace campus {
using firm::data;
constexpr const char* names[]={"Empfangshalle","Produktion","Kantine","Umkleide","Raucherunterstand","Geschäftsführung","Personalabteilung","Betriebsrat","Tiefgarage","Dachterrasse","Serverzentrum","Geheimlabor","Ralfs Entwicklerbüro","Untergrund","Weihnachtsfeier","Fitnessraum","Logistikzentrum","Verlassener Altbau","Roboterlager","Firmenmuseum",
    "Kaffeerösterei","Wohnblock","Supermarkt","Feierabendkneipe","Betriebsarzt","TATARUS-Zentrum","Firmenbank","U-Bahn","Urlaubsinsel","Alte Konzernzentrale",
    "Parallelbetrieb","AURELIS","MYCELIA","Compilerwerk","Robotik","Multicore","Logistikhof","Paketbahnhof","Sendestudio","Dachgarten",
    "Hauptbahnhof", "Bushof", "Paketpier", "Fähranleger", "Flughafen", "Zollhalle", "Radstation", "Waschstraße", "Tramdepot", "Stadtbrücke",
    "Marktplatz", "Kaffeerösterei", "Bäckerei", "Blumenladen", "Buchladen", "Apotheke", "Kiosk", "Schneiderei", "Flohmarkt", "Eiscafé",
    "Wohnhof", "Dachwohnung", "Schlaflabor", "Innenhof", "Gartenlaube", "Wohnturm", "Pension", "Parkbank", "Bungalow", "Bootshaus",
    "Stadion", "Kegelbahn", "Turnhalle", "Bolzplatz", "Eisbahn", "Freibad", "Sportklinik", "Fankurve", "Vereinshaus", "Pokalzimmer",
    "Campus West", "Sternwarte", "Funkmast", "Rechenzentrum", "Chipfabrik", "Windpark", "Kraftwerk", "Archiv Süd", "Testgelände", "Ideenwerk",
    "Stadtpark", "Freilichtkino", "Konzerthaus", "Fernsehturm", "Nachtschalter", "Leuchtturm", "Jazzkeller", "Riesenrad", "Feuerwache", "Feierabendtor"};
constexpr int decor[]={48,42,31,44,41,34,32,34,19,41,24,38,45,43,49,33,39,26,52,54,30,31,37,44,33,45,34,52,41,26,38,53,43,24,52,51,39,42,55,49,
    39, 42, 37, 43, 41, 34, 44, 52, 24, 41,
    49, 31, 31, 41, 54, 33, 45, 44, 49, 31,
    34, 45, 38, 44, 41, 42, 49, 41, 31, 37,
    33, 44, 33, 41, 44, 37, 38, 49, 44, 54,
    45, 41, 24, 24, 52, 41, 42, 54, 38, 45,
    41, 49, 51, 45, 42, 41, 49, 41, 52, 34};
const string research[]={"KR IDE","Compiler","Multicore","TATARUS","AURELIS","MYCELIA","Robotik","Hardware","Automatisierung","KR-Architekt","Developer Mode"};
const string secrets[]={"404 Sprünge","Git Merge Apocalypse","Berufserfahrung","Unkündbar","Lichtgeschwindigkeit","Geisterstunde","Freitag 15:59","Abmahnung","Buchhaltung","Unbehandelte Ausnahme","Chat-Bert tröstet","Geheime Etage 11","Hacker-Legende","Vorschau 2.0.0","Paketbote","Dienstwagen","Leerer Akku","Chefvisite","Beste Freunde","Hausverbot","Stammgast","Krach im Labor","Spindschlüssel","Nachtschichtzulage","Retro-Konsole","Drucker in Rente","Fehler 404","Doppelte Buchführung","Kaffeegott","Hundert Schichten","Trefferquote","Bühnenarbeiter",
    "Besucherausweis","Fließbandarbeit","Tagesgericht","Ersatzuniform","Luft holen","Goldener Füller","Unbefristet","Streikrecht","Parkticket","Hubschrauberpilot","Kabelsalat","Geheimhaltungsstufe","Zweite Maus","Rohrpost","Wichtelgeschenk","Rückenschule","Zollfrei","Altlasten","Automatisiert","Zeitreise",
    "Doppio","Eigene vier Wände","Großeinkauf","Stammtisch","Krankschreibung","Versuchsperson","Kreditwürdig","Fahrschein","Sonnenbrand","Staubschicht",
    "Andere Seite","Lichtblick","Pilzgeflecht","Warnungsfrei","Servomotor","Alle Kerne","Rückwärtsgang","Bahnsteigkante","Auf Sendung","Grüner Daumen",
    "Eingestellt","Vollbesetzung","Faire Bezahlung","Gratiskaffee","Automatisiert","Kantinenstern","Laborleitung","Spielgeld","Großauftrag","Millionenpost",
    "Sozialvertrag","Kapitaldecke","Unwetter","Erster Schnee","Nachtschwärmer","Frühaufsteher","Freundschaft","Rivalen","Selbstläufer","Unfallfrei beginnt morgen",
    "Experiment geglückt","Versuchsreihe","Renovierung","Schulden","Erspartes","Streik","Wunschkonzert","Wetterfrosch","Betriebsausgabe","Arztbesuch",
    "Nachtzug beladen", "Ersatzbus bestellen", "Fracht löschen", "Auto übersetzen", "Expresspost einchecken", "Päckchen verzollen", "Lastenrad leihen", "Dienstwagen waschen", "Weiche richten", "Schranke heben",
    "Briefmarken tauschen", "Bohnen mahlen", "Brezeln holen", "Blumen verschenken", "Handbuch lesen", "Pflaster besorgen", "Lokalblatt lesen", "Uniform ändern", "Restposten verkaufen", "Runde ausgeben",
    "Post verteilen", "Einrichtung wechseln", "Schlaf nachholen", "Hof fegen", "Beete wässern", "Aufzug entstören", "Zimmer beziehen", "Tauben füttern", "Grill anheizen", "Ruderboot lösen",
    "Staffel starten", "Kegel aufstellen", "Sprung üben", "Elfmeter trainieren", "Eis glätten", "Bahnen ziehen", "Verband anlegen", "Team anfeuern", "Trikot abholen", "Pokale polieren",
    "Vorlesung besuchen", "Umlaufbahn messen", "Relais ausrichten", "Speicher prüfen", "Prozessor löten", "Rotor prüfen", "Leistung erhöhen", "Akten digitalisieren", "Sensor eichen", "Patent einreichen",
    "Picknick verteilen", "Projektor starten", "Orchester dirigieren", "Sendung aufzeichnen", "Zuschlag kassieren", "Licht einschalten", "Zugabe spielen", "Gondeln besetzen", "Alarm prüfen", "Schicht abschließen",
    "Express nach Hauptbahnhof", "Express nach Bushof", "Express nach Paketpier", "Express nach Fähranleger", "Express nach Flughafen", "Express nach Zollhalle", "Express nach Radstation", "Express nach Waschstraße", "Express nach Tramdepot", "Express nach Stadtbrücke",
    "Express nach Marktplatz", "Express nach Kaffeerösterei", "Express nach Bäckerei", "Express nach Blumenladen", "Express nach Buchladen", "Express nach Apotheke", "Express nach Kiosk", "Express nach Schneiderei", "Express nach Flohmarkt", "Express nach Eiscafé",
    "Express nach Wohnhof", "Express nach Dachwohnung", "Express nach Schlaflabor", "Express nach Innenhof", "Express nach Gartenlaube", "Express nach Wohnturm", "Express nach Pension", "Express nach Parkbank", "Express nach Bungalow", "Express nach Bootshaus",
    "Express nach Stadion", "Express nach Kegelbahn", "Express nach Turnhalle", "Express nach Bolzplatz", "Express nach Eisbahn", "Express nach Freibad", "Express nach Sportklinik", "Express nach Fankurve", "Express nach Vereinshaus", "Express nach Pokalzimmer",
    "Express nach Campus West", "Express nach Sternwarte", "Express nach Funkmast", "Express nach Rechenzentrum", "Express nach Chipfabrik", "Express nach Windpark", "Express nach Kraftwerk", "Express nach Archiv Süd", "Express nach Testgelände", "Express nach Ideenwerk",
    "Express nach Stadtpark", "Express nach Freilichtkino", "Express nach Konzerthaus", "Express nach Fernsehturm", "Express nach Nachtschalter", "Express nach Leuchtturm", "Express nach Jazzkeller", "Express nach Riesenrad", "Express nach Feuerwache", "Express nach Feierabendtor",
    "Schichtende vor Sonnenaufgang", "Bus im Regen", "Zollfrei", "Radler im Schnee", "Waschtag", "Ein Kaffee für alle", "Blumengruß", "Lektüre nach Mitternacht", "Sommer in der Tüte", "Nachbarschaft",
    "Frühstück im Bett", "Blaue Stunde", "Gartenzwerg", "Dach über dem Kopf", "Training im Schnee", "Pokalregen", "Nachtstudium", "Sternschnuppe", "Sturmstrom", "Bühnenlicht",
    "Spätausgabe", "Drei Zugaben", "Nachtfahrt", "Weltreise", "Stammkurier", "Mäuse im Labor", "Kaffee-Effekt", "Hundert Köpfe"};
static_assert(std::size(secrets)==250);
const char* tasks[]={"Besucherausweise drucken","Band neu einstellen","Menü ausgeben","Uniform abholen","Durchatmen","Vorlage unterzeichnen","Urlaub beantragen","Pause durchsetzen","Wagen nehmen","Rundflug starten","Server neu starten","Probe sichern","KR IDE starten","Rohrpost öffnen","Geschenk auspacken","Gewichte stemmen","Paket sortieren","Sicherung wechseln","Roboter starten","Archiv lesen",
    "Espresso rösten","Wohnung einrichten","Kaffee einkaufen","Dart spielen","Erholen","Monitor öffnen","Kredit oder Tilgung","U-Bahn nehmen","Urlaub machen","Tresor suchen",
    "Welt wechseln","Licht bündeln","Netzwerk starten","Build ausführen","Roboter bauen","Last verteilen","Fahrzeug wechseln","Fracht abholen","Nachrichten lesen","Gemüse ernten",
    "Nachtzug beladen", "Ersatzbus bestellen", "Fracht löschen", "Auto übersetzen", "Expresspost einchecken", "Päckchen verzollen", "Lastenrad leihen", "Dienstwagen waschen", "Weiche richten", "Schranke heben",
    "Briefmarken tauschen", "Bohnen mahlen", "Brezeln holen", "Blumen verschenken", "Handbuch lesen", "Pflaster besorgen", "Lokalblatt lesen", "Uniform ändern", "Restposten verkaufen", "Runde ausgeben",
    "Post verteilen", "Einrichtung wechseln", "Schlaf nachholen", "Hof fegen", "Beete wässern", "Aufzug entstören", "Zimmer beziehen", "Tauben füttern", "Grill anheizen", "Ruderboot lösen",
    "Staffel starten", "Kegel aufstellen", "Sprung üben", "Elfmeter trainieren", "Eis glätten", "Bahnen ziehen", "Verband anlegen", "Team anfeuern", "Trikot abholen", "Pokale polieren",
    "Vorlesung besuchen", "Umlaufbahn messen", "Relais ausrichten", "Speicher prüfen", "Prozessor löten", "Rotor prüfen", "Leistung erhöhen", "Akten digitalisieren", "Sensor eichen", "Patent einreichen",
    "Picknick verteilen", "Projektor starten", "Orchester dirigieren", "Sendung aufzeichnen", "Zuschlag kassieren", "Licht einschalten", "Zugabe spielen", "Gondeln besetzen", "Alarm prüfen", "Schicht abschließen"};
struct NPC{float u=0,v=0;int room=0,need=0;float moving=0;};
NPC employees[castSize];
float x=623,y=460,minute=0,wait=0,travel=0,clock=0,saveAt=0;
bool car=false,autoWalk=false,map=false;
int tourStop=-1,destination=-1,parcel=-1,actorId=devId,coffee=0,focus=-1,pose=0;
int arcadeMode=0,points=0,column=2,lineId=1,round=0;
float until=0;
bool dirty=false;
void resetDay();
void extraOpen(int);
void operations();
int& flags(int j){return j<20?data.visited:j<40?data.visited2:data.visitedCity[j/20-2];}
int explored(){int n=0;for(int i=0;i<100;i+=20)n+=std::popcount(unsigned(flags(i)));return n;}
#include "stadt.hpp"
bool visited(int j){return flags(j)&(1<<(j%20));}
namespace board {bool persist();extern bool protectedFile;}
namespace stadt::zeitung {bool transit();}
namespace stadt {void reset();void persist();void meet(int,int,bool);extern int previousRoom[100];extern bool travelled;}
void save(){if(firm::testing||board::protectedFile)return;if(!online::inRoom())saveDiary();if(dirty&&!online::inRoom()){dirty=!firm::store()||!board::persist();if(!dirty)stadt::persist();if(dirty)note="Campus konnte nicht gespeichert werden";}}
void find(int n){
    if(firm::testing||n<0||n>=250||online::inRoom()||data.eggs[n]||firm::bad||firm::modded)return;
    data.eggs[n]=1;dirty=true;
    announcements.push_back("Geheimarchiv   /   "+secrets[n]);
}
int labPoints(){return 1+explored()/2+data.errands+card.a[Games]/4-std::popcount(unsigned(data.tree));}
bool ready(int j){return j<9?(j%3==0||(data.tree&(1<<(j-1)))):j==9?(data.tree&511)==511:(data.tree&512);}
void unlock(int j){
    if(data.tree&(1<<j)){note=research[j]+" ist einsatzbereit";return;}
    if(!ready(j)||labPoints()<1){note="Erkunde Räume und erledige Botengänge für Forschungspunkte";return;}
    data.tree|=1<<j;dirty=true;save();note=research[j]+" freigeschaltet";
}
namespace people {int destination(int,int);}
namespace roster {int workplace(int,int);}
#include "kollegen.hpp"
void room(int j,bool transit=false){
    if(unsigned(j)>=100)return;
    if(!transit){autoWalk=false;destination=tourStop=-1;}
    if(!online::inRoom()&&j>=40&&data.cityTarget==j+1){
        data.cityTarget=0;data.cash=min(999999,data.cash+25);++data.cityDay[actorId];
        find(162+j-40);if(data.cityDay[actorId]>=10)find(246);
        leben::signal(actorId,epclife::Success,-1,j);
    }
    world.resultTime=0;data.roomId=j;takePlace(j);world.walkToX=-1;world.effect=0;world.useAfter=false;
    if(!online::inRoom()){flags(j)|=1<<(j%20);dirty=true;}
    if(explored()==100)find(245);
    note=names[j];focus=-1;travel=0;
    if(j==12&&data.minutes/60==3){find(13);note="2.0.0   /   Der Build von morgen läuft schon.";}
    if(!online::inRoom()&&j==parcel){data.packages++;data.errands++;parcel=-1;find(14);note="Zugestellt!   "+firm::drawCard(data.packages+data.day);}
}
int job(int k){
    switch(k){case 0:return 2;case 1:return 1;case 3:return 5;case 4:return 10;case 5:return 0;case 9:return 10;case devId:return 12;case 32:return 11;default:return k>=80?80+(k*13)%20:k*13%40;}
}
void start(){
    world.following=-1;actorId=card.pic;clock=minute=wait=travel=0;saveAt=12;car=autoWalk=map=false;tourStop=destination=parcel=-1;coffee=0;
    x=623;y=460;room(data.roomId);
    car=data.vehicle!=0;
}
void go(int h,int v){
    int a=data.roomId%10+h,b=data.roomId/10+v;
    if(a<0||a>=10||b<0||b>=10)return;
    room(b*10+a,true);if(h)x=h>0?105:1175;if(v)y=v>0?305:543;
}
void move(float dx,float dy){
    x=clamp(x+dx,75.f,1205.f);y=clamp(y+dy,273.f,565.f);
    if(x<=76||x>=1204)go(x<640?-1:1,0);
    else if(y<=274||y>=564)go(0,y<420?-1:1);
}
string speech(int k){
    int n=data.meetings[k];if(!cityPlan[k].message.empty())return cityPlan[k].message;
    if(k==0)return n%2?"Ich bin nicht langsam. Mein Kaffee kompiliert noch.":"Wer meinen Kaffee anfasst, kündigt freiwillig.";
    if(k==5)return n%2?"Ich habe gerade gewischt! JETZT REICHT'S!":"Wenn ihr fertig seid, könnt ihr den Schaden selbst wegmachen!";
    if(k==3)return "Sehr schön. Ihr seid noch da. Dann könnt ihr ja weiterarbeiten.";
    if(k==1)return n%2?"Das Geräusch war vorher auch schon da.":"Wenn wir das Licht ausmachen, sieht man den Schaden nicht.";
    if(k==9)return "Hat jemand den WLAN-Schlüssel? Am Brett hängt nur der für den Keller.";
    if(k==4)return "Hast du schon versucht, die ganze Firma neu zu starten?";
    if(k==32)return n%2?"Ich habe die Situation analysiert. Wir haben mit einer Wahrscheinlichkeit von 147 Prozent gewonnen.":"Bitte beachten Sie, dass mein Absturz möglicherweise frei erfunden wurde.";
    if(k==devId)return n%3==0?"Das ist kein Absturz. Das ist eine spontane Systempause.":n%3==1?"Ich könnte das reparieren. Aber dann wäre das Spiel langweilig.":"Wer hat schon wieder meinen Quellcode angefasst?";
    return roles[k].quote;
}
void converse(int k,int stance){
    if(online::inRoom()){note="Online-Rundgang   /   Nutze den Sprachchat";return;}
    if(k<0){note="Geh näher an einen Kollegen heran";return;}
    auto& d=data;int prior=d.memories[k];++world.talks;pinPerson(k);d.meetings[k]++;d.memories[k]=d.roomId+1;
    if(stance>0)d.favors[k]++;else if(stance<0)d.disputes[k]++;
    if(!stance){
        record(k,9,actorId,d.roomId);
    }
    if(stance){
        stadt::meet(actorId,k,stance>0);
        int kind=stance<0?epclife::Dispute:d.enemies[k]==actorId+1?epclife::Clarify:epclife::Help;
        leben::signal(k,kind,actorId,d.roomId);
        if(stance<0){d.enemies[k]=actorId+1;if(d.friends[k]==actorId+1)d.friends[k]=0;}
        else{d.friends[k]=actorId+1;if(d.enemies[k]==actorId+1)d.enemies[k]=0;}
    }
    d.bonds[k]=clamp(d.bonds[k]+stance,0,20);
    if(stance<0&&d.roomId==11)find(21);
    if(d.favors[k]>=5)find(18);
    if(d.disputes[k]>=5)find(19);
    if(d.meetings[k]>=10)find(20);
    note=roles[k].name+"   /   "+(stance?stance>0?"Danke! Ich merke mir den Gefallen.":"Das gibt ein Gespräch mit dem Betriebsrat.":speech(k));
    if(!stance&&world.crew[k].strain>.38)note=roles[k].name+"   /   Ich brauche eine Pause. Kannst du kurz mit anpacken?";
    else if(!stance&&prior&&d.meetings[k]%2==0){
        string memory=d.disputes[k]>d.favors[k]?"Der Streit ist noch nicht vom Tisch.":d.favors[k]?"Für deine Hilfe schulde ich dir noch einen Kaffee.":"Wir kennen uns doch!";
        note=roles[k].name+"   /   "+names[prior-1]+"   /   "+memory;
    }
    dirty=true;save();
}
void performStation(bool tvVisit=false){
    if(online::inRoom()){note="Gemeinsame Tour   /   Stationen im lokalen Spiel";return;}
    int j=data.roomId;
    if(world.errand==j&&world.caller>=0){world.effect=1.6f;deliver();save();return;}
    if(firm::testing&&!tvVisit&&(j==12||j==19||j==23||j==25||(j>=31&&j<=35)||j==38)){
        note="Für den Bereich die Testkopie im Control Center verlassen.";return;
    }
    world.effect=1.6f;world.feedback=4;dirty=true;
    leben::signal(actorId,epclife::Success,focus,j);
    if(j>=40){cityAction(j);save();return;}
    find(32+j);
    note=tasks[j];
    switch(j){
        case 0:case 16:parcel=(j+1+int(scramble(data.packages+data.day)%39))%40;note="Eilpost nach "+string(names[parcel]);break;
        case 1:data.stock=min(100,data.stock+1);break;
        case 2:if(++coffee>=42){find(4);note="Lichtgeschwindigkeit!";}data.morale=min(100,data.morale+2);break;
        case 3:actorId=(actorId+1)%castSize;find(22);break;
        case 4:case 7:data.minutes=(data.minutes+15)%1440;break;
        case 5:find(17);data.minutes=(data.minutes+60)%1440;break;
        case 6:data.morale=100;break;
        case 8:car=!car;data.vehicle=car;find(15);break;
        case 9:room(0);break;
        case 10:data.faults=0;break;
        case 11:data.lab=1;break;
        case 12:panel=38;selection=0;actorId=devId;break;
        case 13:room(11);break;
        case 14:if(!data.eggs[23]){find(23);note=firm::drawCard(data.day);}break;
        case 15:pose=(pose+1)%3;break;
        case 17:data.dirt=0;break;
        case 18:autoWalk=!autoWalk;break;
        case 19:panel=39;selection=32+j;break;
        case 20:data.stock=min(100,data.stock+6);break;
        case 21:if(data.cash>=100){data.house=(data.house+1)%6;data.cash-=100;}else note="Einrichtung kostet 100 Euro";break;
        case 22:if(data.cash>=5){data.cash-=5;data.stock=min(100,data.stock+10);}else note="Fünf Euro fehlen";break;
        case 23:panel=42;arcadeMode=2;points=0;autoWalk=false;break;
        case 24:data.injury[actorId]=0;data.morale=min(100,data.morale+15);leben::signal(actorId,epclife::Help,33,j);find(101);break;
        case 25:extraOpen(43);selection=actorId;break;
        case 26:if(!data.loans){data.loans=500;data.cash+=500;}else if(data.cash>=data.loans){data.cash-=data.loans;data.loans=0;}else note="Tilgung ab 500 Euro";break;
        case 27:room(37);break;
        case 28:data.morale=100;data.minutes=600;break;
        case 29:
            if(data.minutes<360){
                data.cash+=50;data.minutes=361;
                note="Tresor offen! Nachtschichtzulage";
            }else note="Tresor gefunden! Öffnet nur nachts.";
            break;
        case 30:room(0);break;
        case 31:case 32:case 33:case 34:case 35:extraOpen(46);selection=j-30;break;
        case 36:data.vehicle=(data.vehicle+1)%4;car=data.vehicle;note=std::array<string,4>{"Zu Fuß","Dienstwagen","Gabelstapler","Paket-LKW"}[data.vehicle];break;
        case 37:parcel=16;note="Eilpost ins Logistikzentrum";break;
        case 38:extraOpen(48);break;
        case 39:data.morale=min(100,data.morale+3);data.stock=min(100,data.stock+2);break;
    }

    save();
}
void interact(bool tvVisit=false){
    const int j=data.roomId,k=actorId;
    const auto before=std::array<long long,12>{data.cash,data.stock,data.morale,data.minutes,data.faults,data.output,data.experiments,data.dirt,data.vehicle,data.house,data.injury[k],data.cityUses[j]};
    const bool wasWalking=autoWalk;
    world.useAfter=false;
    world.feedback=5;
    world.animationRoom=-1;
    const bool station=!online::inRoom()&&!(world.errand==j&&world.caller>=0);
    performStation(tvVisit);
    if(panel!=36)return;
    auto tr=[](const string& text){return language::translate(text);};

    world.resultTitle=tr(tasks[j]);
    world.resultLine=tr(note);
    if(note=="Tresor gefunden! Öffnet nur nachts."){
        world.resultTitle=tr(note);
        world.resultLine="00:00  –  05:59     /     +50 €";
    }else if(note=="Tresor offen! Nachtschichtzulage"){
        world.resultTitle=tr(note);
        world.resultLine="+50 €     /     "+tr("Kasse")+"   "+to_string(data.cash)+" €";
    }else if(note==tasks[j]){
        const auto after=std::array<long long,12>{data.cash,data.stock,data.morale,data.minutes,data.faults,data.output,data.experiments,data.dirt,data.vehicle,data.house,data.injury[k],data.cityUses[j]};
        constexpr const char* labels[]={"Kasse","Vorrat","Moral","Uhrzeit","Störungen","Produktion","Experimente","Schmutz","Fahrzeug","Wohnung","Verletzung","Einsätze"};
        string result;
        for(size_t i=0;i<after.size();++i){
            if(after[i]==before[i])continue;
            if(!result.empty())result+="     •     ";
            result+=tr(labels[i])+"  ";
            if(i==3){
                int h=data.minutes/60,m=data.minutes%60;
                result+=(h<10?"0":"")+to_string(h)+":"+(m<10?"0":"")+to_string(m);
            }else if(i==8||i==9||i==11)result+=to_string(after[i]);
            else{
                auto delta=after[i]-before[i];
                result+=(delta>0?"+":"")+to_string(delta);
                if(!i)result+=" €";
                if(i==2)result+=" %";
            }
        }
        if(k!=actorId)result=roles[actorId].name;
        if(j==18||j==8)result=tr((j==18?autoWalk:car)?"Ein":"Aus");
        if(result.empty())result=tr(j==15||j==11||j==14?"Erledigt":"Keine Änderung");
        world.resultLine=result;
    }
    world.resultDuration=world.resultTime=wasWalking&&autoWalk?2.f:5.f;
    if(station&&data.roomId==j&&world.effect>0&&note!="Für den Bereich die Testkopie im Control Center verlassen.")world.animationRoom=j;
}
void elapse(){
    stadt::travelled=true;
    for(int k=0;k<100;k++)stadt::previousRoom[k]=employees[k].room;
    ++world.shift;data.minutes=(data.minutes+1)%1440;dirty=true;
    for(int j=0;j<castSize;j++){
        auto& e=employees[j];
        if(panel==36&&j==actorId){e.room=data.roomId;e.u=x;e.v=y;e.moving=world.wasWalking?.85f:.03f;continue;}
        e.need=clamp(e.need+(e.room==2?-8:1),0,100);
        int previous=e.room;int target=schedule(j);e.moving=target==e.room?.02f:.71f;
        int distance=abs(e.room/10-target/10)+abs(e.room%10-target%10);
        int hops=distance>=4&&stadt::zeitung::transit()?2:1;
        while(hops--&&e.room!=target){
            if(e.room%10!=target%10)e.room+=target%10>e.room%10?1:-1;
            else e.room+=target>e.room?10:-10;
        }
        if(e.room!=previous){e.u=previous<e.room?117:1150;e.v=357+(j%3)*78;}
        reactAtDesk(j);
    }
    for(int k=0;k<castSize;k++){data.workplaceId[k]=employees[k].room+1;data.need[k]=employees[k].need;}
    operations();
    if(data.minutes%30==0){
        if(employees[1].room==1)data.faults=clamp(data.faults+(data.minutes%90==0?1:-1),0,100);
        if(employees[0].room==2)data.stock=max(0,data.stock-1);
        if(employees[devId].room==12&&data.minutes>=1200)note="Ralf installiert ein Update. Die Stechuhr behauptet, es wäre gestern.";
        if(employees[32].room==data.roomId)note="Chat-Bert ordnet an, dass ab sofort alle Pausen nachgeholt werden.";
    }
}
bool canDrive(int j){return j==8||j==16||j==36||j==37||(j>=40&&j<50)||j==65||j==98||j==99;}
void tick(float dt){
    dt=min(.12f,dt);clock+=dt;
    world.resultTime=max(0.f,world.resultTime-dt);world.feedback=max(0.f,world.feedback-dt);world.effect=max(0.f,world.effect-dt);
    if(!leben::freezeTrial)minute+=dt*(firm::testing?speed:1);
    wait-=dt;
    while(minute>=1){minute-=1;if(!online::inRoom())elapse();}
    if(clock>=saveAt){saveAt=clock+15;save();}
    if(!online::inRoom()&&data.roomId==8&&x<370&&y<395){travel+=dt;if(travel>=660){find(11);room(11);}}else travel=0;
    auto keys=SDL_GetKeyboardState(nullptr);float h=0,v=0;
    if(win&&SDL_GetKeyboardFocus()==win){
        h=keys[SDL_SCANCODE_D]-keys[SDL_SCANCODE_A];v=keys[SDL_SCANCODE_S]-keys[SDL_SCANCODE_W];
        for(auto pad:pads)if(pad){
            int a=SDL_GetGamepadAxis(pad,SDL_GAMEPAD_AXIS_LEFTX),b=SDL_GetGamepadAxis(pad,SDL_GAMEPAD_AXIS_LEFTY);
            if(abs(a)>9000)h=a/32768.f;
            if(abs(b)>9000)v=b/32768.f;
        }
    }
    if(h||v){destination=-1;autoWalk=false;world.walkToX=-1;world.following=-1;}
    if(world.following>=0&&!map){
        auto& person=employees[world.following];
        if(data.roomId!=person.room)room(person.room);
        x=clamp(person.u-103,100.f,1170.f);y=clamp(person.v+18,312.f,542.f);
    }
    if(!autoWalk)tourStop=-1;
    if(autoWalk&&destination<0){
        if(tourStop<0)tourStop=data.roomId;
        if(parcel>=0)destination=parcel;
        else destination=tourStop=(tourStop+1)%100;
    }
    if(destination>=0){
        if(destination==data.roomId){destination=-1;if(autoWalk&&parcel<0&&data.roomId<20&&data.roomId!=9&&data.roomId!=12&&data.roomId!=13&&data.roomId!=18&&data.roomId!=19)interact();}
        else if(destination%10!=data.roomId%10)h=destination%10>data.roomId%10?1:-1;
        else v=destination>data.roomId?1:-1;
    }
    float d=dt*(coffee>=42?715:car&&canDrive(data.roomId)?360+data.vehicle*78:223);
    world.wasWalking=(h||v||world.walkToX>=0)&&!map;
    if(!map&&world.walkToX>=0){
        float tx=world.walkToX,ty=world.walkToY;
        move(clamp(tx-x,-d,d),clamp(ty-y,-d,d));
        if(abs(tx-x)+abs(ty-y)<2){bool use=world.useAfter;world.walkToX=-1;world.useAfter=false;if(use){interact();return;}}
    }else if(!map)move(h*d,v*d);
    if(!online::inRoom()){employees[actorId].room=data.roomId;employees[actorId].u=x;employees[actorId].v=y;}
    if(online::inRoom())online::worldPosition(6+data.roomId,int(x),int(y),actorId);
    focus=-1;float best=166;int pos=0;
    for(int k=0;k<castSize;k++){
        auto& e=employees[k];if(e.room!=data.roomId||k==actorId)continue;
        bool chase=(k==5&&data.dirt>0)||(k==3&&!holiday&&data.minutes>=1080);
        int place=pos++;
        auto& life=world.crew[k];float pace=dt*(73+life.drive*65);
        float tx=chase?x:145+(place%8)*141+(place/8%2)*29+18*sin(clock*(.3+life.drive)+k);
        float ty=chase?y:355+(place/8%3)*85+7*sin(clock*.65f+k);
        e.moving=abs(tx-e.u)+abs(ty-e.v)>15?.76f:.08f;
        e.u+=clamp(tx-e.u,-pace,pace);e.v+=clamp(ty-e.v,-pace,pace);
        float distance=abs(e.u-x)+abs(e.v-y);
        if(distance<best){best=distance;focus=k;}
        if(!online::inRoom()&&chase&&distance<43&&wait<=0){
            wait=25;note=roles[k].name+"   /   "+speech(k);
            if(k==5){data.dirt=0;world.cleaned++;}else data.minutes=(data.minutes+5)%1440;
        }
    }
    if(!online::inRoom()&&(h||v)&&data.roomId==0&&data.dirt==0&&wait<=0)data.dirt=1;
}
void check(){
    if(firm::testing||!portal::enabled||firm::bad||firm::modded||saveFile.empty())return;
    static float next=0;
    if(t<next)return;
    next=t+.35f;
    if(data.jumps>=404)find(0);
    if(gross::active()&&std::all_of(std::begin(gross::state.seats),std::end(gross::state.seats),[](auto& b){return b.k==devId;})){find(1);data.merges=1;}
    if(card.a[Losses]>=100)find(2);
    if(card.a[Losses]>=1000)find(3);
    SYSTEMTIME now;GetLocalTime(&now);
    if(now.wHour==0||(!data.minutes&&panel==36))find(5);
    if(now.wDayOfWeek==5&&now.wHour==15&&now.wMinute==59)find(6);
    if(portal::visible&&t-portal::entered>=600)find(7);
    if(data.packages>=100)find(8);
    if(scene==Round)for(auto& a:p)for(auto& b:p)if(a.mode&&b.mode&&a.k==devId&&roles[b.k].name=="BUG-404")find(9);
    if(data.streak>=5)find(10);
    if(card.a[Hits]>=1337)find(12);
    if(!data.stock)find(16);
    if(portal::retro)find(24);
    if(data.press>=100)find(25);
    if(portal::hideUntil>t)find(26);
    if(firm::duplicate()>=25)find(27);
    if(card.a[Coffee]>=100)find(28);
    if(card.a[Games]>=100)find(29);
    if(data.success>=200&&data.success*2LL>=data.attempt)find(30);
    if(std::count_if(std::begin(card.visits),std::end(card.visits),[](int v){return v>0;})==arenaCount)find(31);
    if(dirty&&panel!=36&&panel!=44&&panel!=45&&panel!=48&&scene==Lobby)save();
}
}
