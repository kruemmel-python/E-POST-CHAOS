#pragma once
// Included in namespace atelier. A league fixture is an ordinary CPU match.
// Keep the lobby intact even if the spectator cancels the current fixture.
int tab=0;
namespace league {
struct LobbyState {
    Options config{};
    std::array<int,4> slots{},modes{};
    bool cpu=false;
    int arena=0,modeId=0;
    std::mt19937 random;
} previous;
int action=0,page=0,remaining=0,confirm=-1;
string message;
void restore(){
    academy::competition=false;academy::finishLeague=nullptr;
    autoNext=0;scene=Lobby;visible=true;guide=true;tab=4;portal::visible=false;
    opt=previous.config;cpuShow=previous.cpu;stage=previous.arena;rule=previous.modeId;
    std::copy_n(previous.slots.begin(),4,slot);std::copy_n(previous.modes.begin(),4,mode);rng=previous.random;
    confirm=-1;remaining=0;radio::clear();
}
void fixture(){
    int n=academy::data.played;
    auto [a,b]=academy::pairing(n);
    opt={};opt.difficulty=9;opt.lives=1;opt.chaos=false;opt.frequency=0;opt.stage=n%6;
    slot[0]=a;slot[1]=b;mode[0]=mode[1]=3;mode[2]=mode[3]=0;cpuShow=true;
    rng.seed(26657+n*1337);
    begin();
}
void result(){
    auto& d=academy::data;
    auto previousBoard=d;
    for(int i=0;i<2;i++){
        auto& row=d.board[p[i].k];++row.played;row.wins+=winner==i;row.draws+=winner<0;
        row.kos+=run.stats[i].kos;row.falls+=run.stats[i].falls;
    }
    ++d.played;
    if(!academy::save()){
        d=previousBoard;message="Speichern fehlgeschlagen. Partie wiederholen.";restore();return;
    }
    message=winner<0?"Unentschieden":roles[p[winner].k].name+" gewinnt gegen "+roles[p[1-winner].k].name;
    if(--remaining>0&&d.played<academy::seasonGames())fixture();
    else restore();
}
void start(int matches){
    if(online::inRoom()||saveFile.empty()||academy::damaged){message="Bitte ein lokales, intaktes Profil verwenden.";return;}
    if(academy::data.played>=academy::seasonGames()){message="Saison abgeschlossen. Für eine neue Saison die Liga zurücksetzen.";return;}
    previous.config=opt;previous.cpu=cpuShow;previous.arena=stage;previous.modeId=rule;previous.random=rng;
    std::copy_n(slot,4,previous.slots.begin());std::copy_n(mode,4,previous.modes.begin());
    remaining=matches;visible=false;academy::competition=true;academy::finishLeague=result;
    fixture();
}
void activate(){
    auto& d=academy::data;
    if(action==1||action==2){start(action==1?1:academy::data.roster/2);return;}
    if(action>2&&confirm!=action){confirm=action;message="Zur Bestätigung erneut drücken.";return;}
    confirm=-1;
    auto old=d;
    if(action==0)d.enabled=!d.enabled;
    if(action==3){d.learned={};d.memory={};}
    if(action==4){d.played=0;d.roster=castSize;d.board={};page=0;}
    if(!academy::save()){d=old;message="Speichern fehlgeschlagen. Profil prüfen.";return;}
    message=action==3?"Lerndaten gelöscht":action==4?"Neue Saison gestartet":d.enabled?"Lokales Lernen aktiviert":"Lokales Lernen deaktiviert";
}
}
bool leagueKey(SDL_Keycode k){
    if(!academy::competition)return false;
    if(k==SDLK_ESCAPE){
        league::message="Partie abgebrochen. Frühere Ergebnisse bleiben bestehen.";
        league::restore();
    }
    return true;
}
void openLeague(){
    visible=guide=true;tab=4;league::confirm=-1;
}
void selectPage(int n){
    tab=n;guide=n!=0;league::confirm=-1;league::message.clear();
}
#include "figurenakte.hpp"
void guideKey(SDL_Keycode k){
    if(k==SDLK_ESCAPE){selectPage(0);return;}
    if(k==SDLK_TAB){selectPage(tab%7+1);return;}
    if(k==SDLK_F2){selectPage(4);return;}
    if(k==SDLK_F3){selectPage(5);return;}
    if(tab==5){
        if(k==SDLK_F5)biography=!biography;
        if(k==SDLK_UP||k==SDLK_DOWN)powerRow=(powerRow+(k==SDLK_UP?3:1))%4;
        if(k==SDLK_LEFT||k==SDLK_RIGHT||k==SDLK_RETURN)choosePower(k==SDLK_LEFT?-1:1);
        return;
    }
    if(tab==4){
        if(k==SDLK_UP||k==SDLK_DOWN){
            league::action=(league::action+(k==SDLK_UP?4:1))%5;
            league::confirm=-1;league::message.clear();
        }
        if(k==SDLK_LEFT||k==SDLK_RIGHT){
            int pages=(academy::data.roster+11)/12;
            league::page=(league::page+pages+(k==SDLK_LEFT?-1:1))%pages;
        }
        if(k==SDLK_RETURN)league::activate();
        return;
    }
    if(k==SDLK_RIGHT||k==SDLK_RETURN)selectPage(tab%7+1);
    if(k==SDLK_LEFT)selectPage(tab-1);
}
void guideClick(float x,float y){
    if(y>=650&&x>=40&&x<1240){selectPage(int((x-40)/150));return;}
    if(tab==5&&x>=671&&x<=1202&&y>=528&&y<=567){biography=!biography;return;}
    if(tab==5&&x>=66&&x<588&&y>=268&&y<492){
        powerRow=int(y-268)/56;choosePower(x<315?-1:1);return;
    }
    if(tab!=4)return;
    if(x>=49&&x<=491&&y>=133&&y<368){
        league::action=int(y-133)/47;league::activate();
    }
    if(x>=550&&x<=1230&&y>=563&&y<=593)guideKey(x<890?SDLK_LEFT:SDLK_RIGHT);
}
void drawLeague(){
    using namespace academy;
    const auto& d=data;const auto& m=d.learned;
    box(0,0,1280,720,ink);
    label("LOKALES KI-TRAINING",269,62,31,gold,1);
    label("Saison   /   "+to_string(d.played)+" von "+to_string(seasonGames())+" Partien",881,59,28,milk,1);
    if(d.played<seasonGames()){
        auto [a,b]=pairing(d.played);
        label("Als Nächstes     "+roles[a].name+"    gegen    "+roles[b].name,875,100,20,0x68f5d7,1);
    }else label("Saison abgeschlossen",875,101,20,gold,1);
    label("Profileinstellung   /   Ohne Netzwerk",269,102,18,pale,1);
    const string actions[]={string("Lokales Lernen     ")+(d.enabled?"AN":"AUS"),"Ein KI-Duell ansehen",
        to_string(d.roster/2)+" Duelle in Folge","Lerndaten löschen","Neue Saison beginnen"};
    for(int j=0;j<5;j++){
        float y=133+j*47;bool hot=league::action==j;
        box(48,y,444,42,hot?0x415879:0x282e47);
        if(hot)box(48,y,6,42,gold);
        label(league::confirm==j?"Noch einmal drücken zum Löschen":actions[j],266,y+21,20,hot?gold:milk,1,0,416);
    }
    box(48,383,444,202,0x20243d);
    label("LOKAL ERFASST   /   "+to_string(m[Games])+" SPIELE",269,405,18,0x68f5d7,1);
    int fav=int(std::max_element(m.begin()+academy::Pickup,m.end())-m.begin());
    string summary[]={"Schlag   "+to_string(m[Strikes])+"    •    Laden   "+to_string(m[Smashes])+"    •    Spezial   "+to_string(m[Specials]),
        "Laufrichtung in Ticks   ← "+to_string(m[Left])+"     "+to_string(m[Right])+" →",
        "Sprünge   "+to_string(m[Jumps])+"    •    Blocks   "+to_string(m[Guards])+"    •    Rettungen   "+to_string(m[Rescues]),
        m[fav]?"Häufigstes Extra    "+items[fav-academy::Pickup]+"    × "+to_string(m[fav]):"Keine Extras gesammelt",
        "Anpassung ab Teamleitung. Nur lokale Spiele."};
    for(int j=0;j<5;j++)label(summary[j],269,437+j*29,17,j==4?pale:milk,1,0,417);
    std::array<int,castSize> order{};
    for(int i=0;i<castSize;i++)order[i]=i;
    std::stable_sort(order.begin(),order.begin()+d.roster,[&](int a,int b){
        auto key=[&](int i){auto& row=d.board[i];return std::tuple(row.score(),row.kos-row.falls,row.wins);};
        return key(a)>key(b);
    });
    const string headings[]={"Platz","Rolle","Spiele","Siege","Remis","K. o.","Punkte"};
    const int x[]={565,710,852,930,1005,1087,1180};
    for(int j=0;j<7;j++)label(headings[j],x[j],145,17,pale,1);
    for(int n=0;n<12;n++){
        int pos=league::page*12+n;if(pos>=d.roster)break;
        int k=order[pos];auto& row=d.board[k];
        int y=178+32*n;
        box(523,y-16,710,33,n%2?0x232840:0x282e47);
        label(to_string(pos+1),x[0],y,19,pale,1);
        label(roles[k].name,x[1],y,20,roles[k].color,1,0,175);
        int values[]={row.played,row.wins,row.draws,row.kos,row.score()};
        for(int j=0;j<5;j++)label(to_string(values[j]),x[2+j],y,20,j==4?gold:milk,1);
    }
    label("‹    Tabelle    "+to_string(league::page+1)+" / "+to_string((d.roster+11)/12)+"    ›",874,576,19,gold,1);
    string note=league::message.empty()?"↑ ↓   Aktion    Enter   Bestätigen    ← →   Tabelle    Esc   Duell oder Serie abbrechen":league::message;
    if(academy::damaged)note="KI-Datei beschädigt. Die Datei bleibt erhalten.";
    label(note,640,618,20,milk,1,0,1170);
}
void helpPage(int id){
    bool first=id==2;
    box(0,0,1280,720,ink);
    label(first?"RALF    /    ENTWICKLERWERKZEUGE":"KAMPFTECHNIKEN",640,48,33,gold,1);
    label(first?"Spezial zusammen mit den angegebenen Aktionen drücken.":"Die Kombis verwenden deine persönliche Belegung.",640,91,20,milk,1);
    const string hot[]={"Block + Schlag","Block + Schlag + Richtung","Sprung + Block","Sprung + Block + Richtung",
       "Sprung + Ladeschlag","Sprung + Ladeschlag + Richtung","Schlag + Ladeschlag","Schlag + Ladeschlag + Richtung","Sprung + Schlag"};
    const string notes[]={"Kopiert das letzte getroffene Spezial oder die nächste Rolle.","Schleudert ein Fenster vorwärts.",
       "Setzt Position und Blickrichtung um drei Sekunden zurück.","Blockiert Geschosse vor dir.",
       "Lässt Fenster auf die Arena fallen.","Schickt eine wachsende Datenblase los.",
       "Bremst Geschosse in deiner Nähe.","Zwei Zeiger ziehen Ziele in deine Richtung.","Verwandelt das Extra in der Nähe in ein Geschoss."};
    const string keys[]={"Richtung + Spezial","Sprung + Spezial","Block + Spezial","Spezial + Ladeschlag halten",
        "Schlag in der Luft","Block + Schlag + Richtung","Block / Rolle im Trefferfenster",
        "Sprung + Richtung von der Wand weg","Spezial im Team bei 100 %"};
    const string moves[]={"SEITLICH","NACH OBEN","NACH UNTEN","AUFLADEN","LUFTANGRIFF","GREIFEN","KONTER","WANDSPRUNG","TEAM-FINALE"};
    const string details[]={"Kurzer Vorstoß. Vorsicht an der Kante.","Schleudert nach oben. Ralf braucht zusätzlich Richtung.",
        "Sturz und Druckwelle. Ralf nutzt Sprung + Schlag + Richtung.","Zum Feuern loslassen. Ralf braucht zusätzlich Richtung.",
        "Mit Richtung nach vorn, Sprung hoch oder Block nach unten.","Wirf das Ziel für einen Domino-Treffer auf einen Gegner.",
        "Direkt danach Schlag drücken.","Seitlich an der Plattform erneut abspringen.","Zu zweit, zu dritt oder zu viert nah beieinander auslösen."};
    for(int j=0;j<9;j++){
        int y=134+j*44;box(48,y-20,1184,41,j%2?0x252c47:0x303856);
        label(first?hot[j]:keys[j],239,y,19,milk,1,0,357);
        label(first?technique::tools[j]:moves[j],538,y,18,0x6aefd9,1,0,210);
        label(first?notes[j]:details[j],936,y,18,pale,1,0,554);
    }
    if(first){
        label("Ralf   /   Sprung + Block + Schlag wechselt die Forschungsform für 15 Sekunden.",640,543,20,gold,1);
        label("TATARUS   /   STRG + Z setzt bei 35 % Compiler auch den gestiegenen Stress zurück.",640,575,18,milk,1,0,1166);
        label("Gold    /    KR-IDE     •     Multicore    /    Kürzere Pausen     •     Robotik    /    Zielsuchdrohne",640,601,18,pale,1,0,1166);
        label("Developer Mode    /    Trefferbereiche, Compilerenergie und Reality Rebuild als Standardfinale",640,626,18,pale,1,0,1166);
    }else{
        label("Die Rettung am Rand und das geladene Finale haben Vorrang.",640,551,20,gold,1);
        label("Block + Schlag ohne Richtung wirft sofort. Spezial ohne Richtung löst den Rollenangriff aus.",640,590,19,pale,1);
    }
}
void guideTabs(){
    const string names[]={"Esc   Editor","Ralf","Forschung","Techniken","KI-Training","Kampfstil","Compiler","Modern"};
    for(int i=0;i<8;i++){
        box(40+i*150,650,146,48,i==tab?0xffd322:0x283450);
        label(names[i],113+i*150,674,18,i==tab?ink:milk,1,0,139);
    }
}
