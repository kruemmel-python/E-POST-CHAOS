#pragma once
#include "kursprofil.hpp"
Keys readControls(int m);
namespace portal {
bool visible=false,enabled=false,retro=false;
int tab=0,pick=0,secret=0;
float entered=0;
constexpr int count=7;
// Keep the existing dispatch IDs stable for shortcuts and the campus.
constexpr int tutorial=59;
int rows(){return count+(tab==0);}
int pitch(){return tab?54:48;}
int selection(){return tab?tab*count+pick:pick?pick-1:tutorial;}
int device=0;
bool testing=false,choosing=false;
int station=0;
void editControls(){
    bindings::open();
    bindings::col=device>=4?2:device-1;
    bindings::row=device>=4?2:0;
}
bool available(int m){return m==1||m==2||(m>=4&&m<=7&&pads[m-4]);}
string deviceName(int m){return (m>=4?"Controller ":language::english?"Keyboard ":"Tastatur ")+to_string(m>=4?m-3:m);}
void cycleDevice(int dir){
    do{device=(device+dir+8)%8;}while(!available(device));
}
const char* sections[]={"SPIELEN","EXTRAS","ZENTRALE","FIRMA","STUDIO","NACHT","LEBEN","DIENSTAG"};
const char* entries[][count]={
    {"Schnellspiel","Operation Feierabend","Firmenpokal","Nachtschicht","Online spielen","Alle Spielmodi","Erster Arbeitstag"},
    {"Personalakten","Mitarbeiterausweis","Firmenzeitung","Erfolge","Figureneditor","Arena-Werkstatt","Replay-Studio"},
    {"Einstellungen","Tastenbelegung","Jukebox","Bild & Sprache","Handbuch","Entwickler","Beenden"},
    {"Firmenrundgang","Statistikbüro","Sammelkarten","Karriere & Aufträge","Firmenwahnsinn","Mod-Verwaltung","Technik & Sicherung"},
    {"E-POST CHAOS TV","Firmenliga","Meisterschule","Chaos Studio","Mein Büro","Forschungslabor","Großkampf"},
    {"Nacht auf dem Campus","Der ganz normale Arbeitstag","Ralfs Entwicklerbüro","Geheimarchiv","TV • Sportredaktion","Bühnenregie","Pausen-Arcade"},
    {"TATARUS • Live-Monitor","Firma leiten","Firma sich selbst überlassen","Forschungswelten","Kollegen finden","Die Schichtschau","Spielsuche & Favoriten"},
    {"Neurozentrum","Lebensgeschichten","Schmetterlingseffekt","Sportmanager","TV • Tagesprogramm","Stadtwerkstatt","KR Developer Control Center"}
};
const char* tips[][count]={
    {"Plätze besetzen und loslegen","Sechs Kampagnen, 181 Kapitel","Turnier mit bis zu 64 Teilnehmern","Welle für Welle gegen die Maschinen","Gemeinsam im Netzwerk","Regeln und Arenen wählen","Von der ersten Übung zum Sieg"},
    {"Training und Ausrüstung","Profil wechseln und Karriere ansehen","Das war eure letzte Schicht","Alle Trophäen im Überblick","Eigene Kollegen gestalten","Plattformen, Fallen und Versand","Szenen sichten und Clips exportieren"},
    {"Audio, Mikrofon und Effekte","Zwei Tastaturen und Gamepad","Der Soundtrack zur Spätschicht","Darstellung, Kommentar und Updates","Bebilderte Spielanleitung","Ralf Krümmel und seine Forschung","Jetzt wirklich Feierabend machen"},
    {"Aufzug, Produktion und Untergrund","Spielbilanz, Heatmap und Export","1500 Karten und ein Tauschschalter","Wochenziele und Büroausstattung","Den Laden am Laufen halten","Eigene Kampagnen spielen","Ausgabe, Sprache, Effekte und Spielstände"},
    {"KI live, Tipp und Spielanalyse","Aufstieg, Abstieg und Pokal","Talente, Prüfungen und Prestige","Kampagnen entwerfen und teilen","Möbel, Auszeichnungen und Aufgaben","Experimente im Geheimlabor","Acht Plätze, eine letzte Schicht"},
    {"100 Orte frei erkunden","06:00 Uhr. Alles läuft nach Plan.","Forschungsbaum und Developer Mode","Geheimnisse, Briefe und Dokumente","Nachrichten, Interviews und Transfers","Objekte, Plattformen und Storypfade","Drei Spiele für die Kaffeepause"},
    {"Körper, Nervensystem und Gedächtnis","Personal, Kaffee und Forschung","Alle 100 Kollegen im Dienst beobachten","Sechs Experimente mit Ralf","Beziehungen und Persönlichkeit","Nachrichten aus eurem Betrieb","Modus, Figur und Arena schnell wählen"},
    {"Zehn Stationen am lebenden Modell","Was seit der ersten Schicht geschah","Zwei Firmen, ein zusätzlicher Kaffee","Kader, Training und zwölf Disziplinen","Von der Frühschicht bis zur Geisterstunde","Routen und Gespräche gestalten","Livewerte, Befehle und sichere Testkopien"}
};
string keys,caption;
int prints=0;
float hideUntil=0,displayUntil=0;
void enter(){visible=true;entered=t;secret=0;device=0;testing=false;keys.clear();}
void reveal(string text){caption=text;displayUntil=t+3;tone(441,880,.19f);}
void dispatch(int n);
void reward();
void printer();
bool special(SDL_Keycode k){
    if(k>=SDLK_A&&k<=SDLK_Z)keys+=char('A'+k-SDLK_A);
    else if(k>=SDLK_0&&k<=SDLK_9)keys+=char('0'+k-SDLK_0);
    else{keys.clear();return false;}
    if(keys.size()>10)keys.erase(0,1);
    if(keys.ends_with("ADMIN")){dispatch(55);}
    else if(keys.ends_with("TATARUS")){visible=false;dispatch(19);research=true;}
    else if(keys.ends_with("KR")){dispatch(26);keys.clear();}
    else if(keys.ends_with("404"))hideUntil=t+2;
    else if(keys.ends_with("1337")){reward();reveal("Hacker-Kostüm freigeschaltet!");}
    else if(keys.ends_with("42"))reveal("Die Antwort liegt in der Personalabteilung.");
    else if(keys.ends_with("TA")||keys.ends_with("TAT")||keys.ends_with("TATA")||keys.ends_with("TATAR")||keys.ends_with("TATARU"))return true;
    else return false;
    keys.clear();return true;
}
void point(float x,float y,bool press){
    if(device){
        if(press){
            if(testing){if(y>=539&&y<600&&x>=430&&x<850)testing=false;return;}
            if(choosing){
                if(y>=108&&y<636&&x>=76&&x<1204){station=int(y-108)/44+12*(x>=640);dispatch(tutorial);}
                else if(y>=637)choosing=false;
                return;
            }
            if(y>=448&&y<501&&x>=292&&x<=988){station=x<640?0:course::history.last;dispatch(tutorial);}
            else if(y>=510&&y<563&&x>=292&&x<=988){if(x<640){choosing=true;station=course::history.last;}else{station=12;dispatch(tutorial);}}
            else if(y>=223&&y<290&&x>=292&&x<988)cycleDevice(x<640?-1:1);
            else if(y>=328&&y<391&&x>=292&&x<988){
                if(x<640)editControls();else testing=true;
            }
            else if(y>=563&&y<610&&x>=430&&x<850)device=0;
        }
        return;
    }
    if(press){
        entered=t;
        if(x>=610&&x<1240&&y>=575&&y<628){int item=int(x-610)/158;dispatch(item==3?60:56+item);return;}
        if(x>1070&&x<1240&&y>=268&&y<403){printer();if(++prints%10==0&&prints!=100)reveal("Drucker im Urlaub. Vertretung ebenfalls.");return;}
        if(x>=935&&x<1210&&y>=404&&y<=545){reveal("Ralf programmiert gerade den nächsten Bug.");return;}
        if(x>802&&x<1010&&y>=660){dispatch(21);return;}
    }
    if(y>=174&&y<226&&x>=52&&x<577){
        if(press){tab=clamp(int(x-52)/65,0,7);pick=0;}
    }else if(x>=49&&x<=575&&y>=234&&y<234+rows()*pitch()){
        pick=int(y-234)/pitch();
        if(press)dispatch(selection());
    }
}
void key(SDL_Keycode k){
    if(device){
        if(testing){if(k==SDLK_ESCAPE)testing=false;return;}
        if(choosing){
            if(k==SDLK_ESCAPE||k==SDLK_BACKSPACE)choosing=false;
            if(k==SDLK_UP||k==SDLK_DOWN)station=(station+(k==SDLK_UP?23:1))%24;
            if(k==SDLK_LEFT||k==SDLK_RIGHT)station=(station+12)%24;
            if(k==SDLK_RETURN||k==SDLK_SPACE)dispatch(tutorial);
            return;
        }
        if(k==SDLK_F5){choosing=true;station=course::history.last;}
        else if(k==SDLK_F4||k==SDLK_F6){station=k==SDLK_F4?course::history.last:12;dispatch(tutorial);}
        else if(k==SDLK_F12)editControls();
        else if(k==SDLK_F3)testing=true;
        else if(k==SDLK_ESCAPE||k==SDLK_BACKSPACE)device=0;
        else if(k==SDLK_LEFT||k==SDLK_UP)cycleDevice(-1);
        else if(k==SDLK_RIGHT||k==SDLK_DOWN)cycleDevice(1);
        else if(k==SDLK_RETURN||k==SDLK_SPACE){station=0;dispatch(tutorial);}
        return;
    }
    entered=t;if(special(k))return;
    const SDL_Keycode code[]={SDLK_R,SDLK_E,SDLK_T,SDLK_R,SDLK_O};
    if(k==code[secret]){
        if(++secret==5){retro=!retro;secret=0;tone(330,940,.22f);}
        return;
    }
    secret=k==code[0];
    if(k==SDLK_4){dispatch(60);return;}
    if(k>=SDLK_1&&k<=SDLK_3){dispatch(56+int(k-SDLK_1));return;}
    if(k==SDLK_UP||k==SDLK_W)pick=(pick+rows()-1)%rows();
    else if(k==SDLK_DOWN||k==SDLK_S)pick=(pick+1)%rows();
    else if(k==SDLK_TAB||k==SDLK_RIGHT||k==SDLK_LEFT||k==SDLK_A||k==SDLK_D){
        tab=(tab+((k==SDLK_LEFT||k==SDLK_A)?7:1))%8;pick=0;
    }else if(k==SDLK_RETURN||k==SDLK_SPACE)dispatch(selection());
    else if(k==SDLK_ESCAPE){if(tab==2&&pick==6)quit=true;else{tab=2;pick=6;}return;}
    else if(k==SDLK_O)dispatch(14);
    else if(k==SDLK_F10)dispatch(21);
    else if(k==SDLK_F5)dispatch(4);
    else if(k==SDLK_F9)dispatch(6);
    else if(k==SDLK_F2)dispatch(5);
    else if(k==SDLK_F3)dispatch(12);
    else if(k==SDLK_F4)dispatch(7);
    else if(k==SDLK_F7)dispatch(19);
    else if(k==SDLK_F8)dispatch(18);
    else if(k==SDLK_F12)dispatch(15);
    else if(k==SDLK_F6){visible=false;if(tab>=6){dispatch(tab*count+pick);return;}if(tab==5&&pick==1)modi::workdayStart(true);else startMatch(false,true);return;}
    else return;
    tone(370,490,.04f,.05f);
}
void draw(){
    if(t<hideUntil){box(0,0,1280,720,ink);poster("404",640,315,121,gold);label("Menü nicht gefunden",640,450,40,milk);return;}
    SYSTEMTIME now;GetLocalTime(&now);
    bool friday=now.wDayOfWeek==5&&now.wHour==15&&now.wMinute==59;
    bool monday=now.wDayOfWeek==1&&now.wHour==6;
    const C orange=0xff7946,sky=0x203858,mint=0x56ebce;
    const float clock=viewOptions.calm()?0:t;
    const bool strike=t-entered>80;
    const float phase=std::fmod(clock,14.f);
    box(0,0,1280,720,sky);
    for(int j=0;j<20;j++)box(568,j*22,720,22,orange,j*11);
    oval(1010,294,174,174,0xffcb74);
    for(int j=0;j<8;j++)box(838,309+j*20,344,3+j,orange);
    for(int i=0;i<19;i++){
        int x=580+i*42,y=251+(i*79)%109;
        box(x,y,42,235,0x434060);
        for(int j=0;j<4;j++)box(x+6,y+9+j*14,23,5,0xffce88,(j+i)%2?220:55);
        box(x+10,y-9,13,9,0x434060);
    }
    for(int i=0;i<4;i++){
        float x=625+188*i;
        line(x,77,x+188,168,10,ink);box(x,0,14,432,ink);
        box(x+31,55,132,11,ink);box(x+36,64,122,5,milk);
        poly(milk,{{x+42,69},{x+155,69},{x+232,338},{x-29,338}},16);
    }
    box(563,0,717,44,ink);box(570,158,710,11,ink);
    box(550,379,740,241,0x262844);box(550,382,740,6,orange);
    for(int j=0;j<10;j++)line(930,369,349+j*128,625,3,sky);
    for(int y:{413,450,513,588})box(560,y,720,3,sky);
    float walker=std::fmod(clock*(friday?380:63),820.f);
    actor(2,1330-walker,421,.76f,-1,sin(clock*10),0,0);
    // Printer, service panel and flying sheets
    box(1073,314,165,146,ink);box(1079,320,153,124,0x8db5cb);
    box(1100,270,115,55,ink);box(1106,275,103,50,milk);
    box(1094,344,122,34,ink);box(1096,404,120,21,sky);
    oval(1200,361,6,6,phase>11?red:mint);
    for(int j=0;j<7;j++){
        float u=phase-11.f-.12f*j;
        if(u>=0&&u<1.6f)envelope(1138+(j-3)*58*u,320-u*495+275*u*u,51);
    }
    if(phase>11&&phase<12)star(1140,335,81,gold,13,clock);
    actor(1,1058,463,1.35f,1,0,phase>10,0);
    actor(5,713+33*sin(clock*1.6f),472,1.31f,-1,sin(clock*3),1,0);
    actor(0,828,534,1.92f,1,0,phase>5&&phase<8,0);
    if(phase>5&&phase<8)for(int j=0;j<8;j++)oval(914+6*sin(clock*8+j),444+std::fmod(clock*89+j*17,89.f),4,7,0x9e5e37);
    actor(devId,1130,569,1.86f,-1,0,1,0);
    box(945,434,119,78,ink);box(952,441,105,63,0x14303e);
    for(int i=0;i<6;i++)box(959,447+i*9,13+(i*31+int(clock*4))%81,4,mint);
    box(986,508,22,17,ink);box(920,521,258,15,ink);
    box(580,565,700,80,ink);box(580,568,700,8,gold);
    for(int j=0;j<18;j++){
        float a=clock*3,x=608+40*j;
        disc(x,600,17,17,sky);line(x-13*cos(a),600-13*sin(a),x+13*cos(a),600+13*sin(a),3,pale);
    }
    for(int j=0;j<5;j++)parcel(560+std::fmod(clock*92+177*j,880.f),541,24);
    stripe(737,80,413,58,ink,18);
    label(t-entered>=600?"BETRIEBSVERSAMMLUNG":friday?"15:59   /   ALLE RAUS!":monday?"MONTAG   /   300 % STRESS":strike?"STREIK! KEINE ÜBERSTUNDEN!":retro?"RETRO-SCHICHT":phase>11?"FACH 3 ÖFFNEN!":"DIE NACHTSCHICHT",952,109,35,gold,2,0,391);
    if(now.wDayOfWeek==5)label("STEFAN   /   Noch fünf Minuten!",938,580,22,gold,1);
    if(strike){box(756,411,12,110,ink);stripe(656,392,214,58,milk);label("FEIERABEND!",770,421,36,red);}
    poly(ink,{{0,0},{659,0},{568,660},{0,660}});
    line(656,0,565,659,8,gold);
    for(int i=0;i<7;i++)stripe(51+i*22,29,12,7,red,4);
    label("E-POST",172,93,85,milk,0,-3,216,false);
    label("CHAOS",410,86,92,gold,0,-3,238,false);
    label("FEIERABEND ODER ESKALATION!",282,144,19,pale,1);
    for(int i=0;i<8;i++){stripe(54+i*65,176,62,43,i==tab?gold:0x303653,6);label(sections[i],85+i*65,197,14,i==tab?ink:milk,1,0,59);}
    for(int i=0;i<rows();i++){
        float y=235+pitch()*i;bool hot=pick==i;
        stripe(52,y,hot?519:503,pitch()-5,hot?red:0x252a47,8);
        label("0"+to_string(i+1),90,y+24,18,hot?milk:0x96a3c7,1);
        box(119,y+11,2,26,hot?gold:0x49506e);
        label(!tab&&!i?"Kampftutorial":entries[tab][i-(!tab)],330,y+23,hot?27:23,milk,1,0,375);
        if(hot)label("›",535,y+20,40,milk);
    }
    const string paths[]={"1   Feierabend","2   Kampagne","3   Rita testen","4   "+language::translate("KI-Marathon")};
    for(int j=0;j<4;j++){
        box(610+j*158,575,154,53,j==3?gold:ink);
        label(paths[j],687+j*158,601,19,j==3?ink:j==2?mint:gold,1,0,142);
    }
    label(selection()==tutorial?"Schritt für Schritt mit deiner Steuerung":tips[tab][pick-(!tab)],299,637,18,gold,1,0,506);
    box(0,659,1280,61,0x0b1021);box(0,659,1280,2,0x3e4563);
    label("← →   Bereich        ↑ ↓   Auswahl        ENTER   Öffnen        F6   KI-Partie",395,690,18,milk,1);
    if(displayUntil>t){
        stripe(625,266,605,91,ink);label(caption,927,310,24,gold,1,0,551);
    }
    label("F10   Rundgang",904,690,18,gold,1);
    box(610,628,367,31,0x263850);
    box(981,628,259,31,0x176354);
    label(language::english?"N / LB   Wednesday":"N / LB   Mittwoch",1110,643,18,milk,1);
    label(language::english?"F1 / RS   Game hub and search":"F1 / RS   Spielzentrale & Suche",793,643,18,gold,1,0,350);
    label("E-POST   /   2.1.0",1167,690,18,mint,1);
    if(device){
        box(0,0,1280,720,ink,205);
        bool en=language::english;
        if(choosing){
            box(52,30,1176,662,sky);
            for(int col=0;col<2;++col){
                int left=76+col*564;
                label(col?(en?"Advanced":"Aufbaukurs"):(en?"Basics":"Grundkurs"),left+276,69,28,gold,1);
                for(int j=0;j<12;++j){
                    int id=col*12+j,status=course::history.result[id],y=108+44*j;
                    bool hot=station==id;
                    box(left,y,552,39,hot?gold:ink);
                    label(to_string(id+1),left+25,y+19,18,hot?ink:gold,1);
                    label(courseName(course::path[id]),left+207,y+19,20,hot?ink:milk,1,0,305);
                    label(status==2?(en?"Passed":"Bestanden"):status==1?(en?"Skipped":"Übersprungen"):(en?"Open":"Offen"),left+455,y+19,17,hot?ink:status==2?mint:pale,1,0,170);
                }
            }
            label(en?"Enter / A   Play     Esc / B   Back":"Enter / A   Üben     Esc / B   Zurück",640,662,22,milk,1);
            return;
        }
        stripe(250,91,780,528,sky);
        label(en?(testing?"Test controls":"Combat tutorial"):testing?"Steuerung testen":"Kampftutorial",640,138,40,gold,1);
        label(en?(testing?"Press your buttons to highlight the actions.":"Choose a device for the course."):testing?"Drücke deine Tasten. Aktive Aktionen leuchten auf.":"Wähle deine Steuerung für die Übungen",640,190,22,milk,1);
        stripe(292,223,696,67,ink);
        string name=deviceName(device)+(available(device)?"":" (getrennt)");
        label(testing?name:"‹      "+name+"      ›",640,256,29,mint,1);
        if(testing){
            Keys k=readControls(device);
            bool pressed[]={k.move<0,k.move>0,k.jump,k.hit,k.special,k.heavy,k.guard};
            for(int j=0;j<7;j++){
                int x=292+(j%4)*176+(j>=4?88:0),y=313+(j/4)*108;
                box(x,y,168,96,pressed[j]?mint:ink);
                label(bindings::actions[j],x+84,y+24,18,pressed[j]?ink:pale,1,0,156);
                label(actionName(device,j),x+84,y+63,24,pressed[j]?ink:gold,1,0,156);
            }
            label(en?"Esc / Back   Back to selection":"Esc / Back   Zurück zur Auswahl",640,569,21,milk,1);
        }else{
            stripe(292,328,338,63,ink);stripe(650,328,338,63,ink);
            label(en?"F12 / Y   Bindings":"F12 / Y   Tastenbelegung",461,359,22,gold,1);
            label(en?"F3 / X   Test controls":"F3 / X   Steuerung testen",819,359,22,gold,1);
            if(t<until)label(notice,640,418,18,mint,1,0,670);
            else label((en?"Last station  ":"Zuletzt  ")+to_string(course::history.last+1)+"   "+courseName(course::path[course::history.last]),640,418,18,pale,1,0,660);
            stripe(292,448,338,53,red);stripe(650,448,338,53,ink);
            stripe(292,510,338,53,ink);stripe(650,510,338,53,ink);
            label(en?"Enter / A   Start over":"Enter / A   Neu beginnen",461,474,21,milk,1,0,315);
            label(en?"F4 / LB   Resume":"F4 / LB   Fortsetzen",819,474,21,milk,1,0,315);
            label(en?"F5 / RB   Choose lesson":"F5 / RB   Übung wählen",461,536,21,milk,1,0,315);
            label(en?"F6 / LS   Advanced":"F6 / LS   Aufbaukurs",819,536,21,mint,1,0,315);
            label(en?"Esc / B   Back":"Esc / B   Zurück",640,588,20,pale,1);
        }
    }
}
}
