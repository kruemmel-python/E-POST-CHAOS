#pragma once
#include "figurenlicht.hpp"
#include "figurentrainer.hpp"
namespace personnel {
bool opened=false;
int hero=0,task=0,detail=-1;
const string mastery[]={
 "Koffein-Sprint trifft 3 Gegner auf einmal · 4 Plätze",
 "5 Angriffe in Folge blocken, ohne Schaden zu nehmen",
 "Ein zurückkehrender Spezialbrief erzielt einen K. o.",
 "Eine Überstunden-Welle · Treffer ab 100 % eigenem Stress",
 "Über 150 % Stress erreichen und die Runde gewinnen",
 "Ein Wischsalto trifft 3 Gegner · 4 Plätze",
 "Ein Paketbogen trifft einen Gegner in der Luft",
 "Eine Rundmail · Treffer gegen ein Ziel ab 100 % Stress",
 "Eine Tonersalve · Treffer nach eigenem Block in derselben Runde",
 "Block und Abtauchen treffen denselben Gegner in 45 Ticks",
 "Ein Doppelklick trifft auf dem Rückweg mit beiden Mäusen",
 "Ein Rohrbruch · Treffer ab 100 % eigenem Stress",
 "Ein DSGVO-Tornado · Treffer nach eigenem Block in derselben Runde",
 "Blocken und binnen 45 Ticks mit Zwangspause kontern",
 "Eine Currywurst trifft einen Gegner in der Luft",
 "Deine Kopien · Treffer gegen ein Ziel ab 100 % Stress",
 "Nach einem Block binnen 45 Ticks mit Spezial kontern",
 "Kostenexplosion bringt ein Ziel auf mindestens 100 %",
 "Eine Abmahnung · Treffer nach eigenem Block in derselben Runde",
 "Eine Expressfahrt · Treffer ab 100 % eigenem Stress",
 "Eine Drohne trifft den Gegner in der Luft",
 "Ein Termin · Treffer gegen ein Ziel ab 75 % Stress",
 "Binnen 45 Ticks nach einem Block mit der Schranke treffen",
 "Ein Kurzschluss · Treffer ab 100 % eigenem Stress",
 "Nach einem Block binnen 45 Ticks reklamieren und treffen",
 "Eine Pulverladung · Treffer nach eigenem Block in derselben Runde",
 "Ein Reifen · Treffer gegen ein Ziel ab 90 % Stress",
 "Eine Besuchergruppe · Treffer nach eigenem Standardschlag in derselben Runde",
 "Ein Kegel trifft einen Gegner in der Luft",
 "Innerhalb von 45 Ticks nach dem Block die Schicht tauschen",
 "Paketverlust trifft ein Ziel in der Luft",
 "Mit Spezial ein Ziel auf mindestens 100 % Stress bringen",
 "Eine Halluzination · Treffer nach eigenem Block in derselben Runde",
 "Riesenspritze · Treffer ab 75 % eigenem Stress",
 "Taschenrechner · Treffer gegen ein Ziel ab 90 % Stress",
 "Inventurscanner · Treffer nach eigenem Standardschlag in derselben Runde",
 "Werbebanner · Treffer nach eigenem Block in derselben Runde",
 "Radkreuz · Treffer gegen ein Ziel ab 75 % Stress",
 "Headset · Treffer ab 90 % eigenem Stress",
 "Lötkolben · Treffer nach eigenem Block in derselben Runde",
 "Taschenlampe · Treffer nach eigenem Standardschlag in derselben Runde",
 "Gesetzbuch · Treffer nach eigenem Block in derselben Runde",
 "Grafiktablett · Treffer gegen ein Ziel ab 90 % Stress",
 "Excel-Tabelle · Treffer nach eigenem Standardschlag in derselben Runde",
 "Feuerwehrschlauch · Treffer ab 60 % eigenem Stress",
 "Motivationskarten · Treffer gegen ein Ziel ab 75 % Stress",
 "Präsentationskoffer · Treffer nach eigenem Block in derselben Runde",
 "Fehlerfenster · Treffer ab 100 % eigenem Stress",
 "Vektorexplosion · Treffer nach eigenem Standardschlag in derselben Runde",
 "Digitale Schutzwand · Treffer nach eigenem Block in derselben Runde",
 "Turbolader · Treffer gegen ein Ziel ab 90 % Stress",
 "Datengewitter · Treffer ab 100 % eigenem Stress",
 "Wiederherstellung · Treffer nach eigenem Standardschlag in derselben Runde",
 "Normierungsstrahl · Treffer gegen ein Ziel ab 75 % Stress",
 "Ticketlawine · Treffer ab 90 % eigenem Stress",
 "Budgetkürzung · Treffer nach eigenem Standardschlag in derselben Runde",
 "Virtuelle Doppelgänger · Treffer nach eigenem Block in derselben Runde",
 "Laserfeuer · Treffer nach eigenem Standardschlag in derselben Runde",
 "Verbindung unterbrochen · Treffer gegen ein Ziel ab 90 % Stress",
 "Zwangserholung · Treffer nach eigenem Block in derselben Runde",
 "Papierwirbel · Treffer ab 60 % eigenem Stress",
 "Stromüberladung · Treffer nach eigenem Block in derselben Runde",
 "Endlosschleife · Treffer gegen ein Ziel ab 90 % Stress",
 "Generalstreik · Treffer nach eigenem Standardschlag in derselben Runde",
 "Gabelstoß · Treffer ab 60 % eigenem Stress",
 "Abzugsmarke · Treffer nach eigenem Block in derselben Runde",
 "Kabelpeitsche · Treffer nach eigenem Standardschlag in derselben Runde",
 "Löschsalve · Treffer nach eigenem Block in derselben Runde",
 "Schlüsselring · Treffer gegen ein Ziel ab 60 % Stress",
 "Barcodeblitz · Treffer nach eigenem Standardschlag in derselben Runde",
 "Deckbalken · Treffer ab 90 % eigenem Stress",
 "Roter Brief · Treffer nach eigenem Block in derselben Runde",
 "Fluchttür · Treffer nach eigenem Standardschlag in derselben Runde",
 "Spätstempel · Treffer gegen ein Ziel ab 75 % Stress",
 "Mondsichel · Treffer nach eigenem Standardschlag in derselben Runde",
 "Zellensperre · Treffer ab 100 % eigenem Stress",
 "Blattauswurf · Treffer nach eigenem Block in derselben Runde",
 "Tunnelwechsel · Treffer nach eigenem Standardschlag in derselben Runde",
 "Trillerpfeife · Treffer gegen ein Ziel ab 90 % Stress",
 "Ausnahmefehler · Treffer ab 100 % eigenem Stress",
 "Blinder Fleck · Treffer ab 60 % eigenem Stress",
 "Zahlungsziel · Treffer nach eigenem Standardschlag in derselben Runde",
 "Umkehretikett · Treffer gegen ein Ziel ab 90 % Stress",
 "Pausengong · Treffer nach eigenem Block in derselben Runde",
 "Serviceklappe · Treffer nach eigenem Standardschlag in derselben Runde",
 "Terminserie · Treffer ab 75 % eigenem Stress",
 "Dienstweg · Treffer gegen ein Ziel ab 90 % Stress",
 "Videokachel · Treffer nach eigenem Block in derselben Runde",
 "Speiseplan · Treffer nach eigenem Standardschlag in derselben Runde",
 "Hochregal · Treffer nach eigenem Standardschlag in derselben Runde",
 "Sperrcode · Treffer nach eigenem Block in derselben Runde",
 "Freistellung · Treffer ab 100 % eigenem Stress",
 "Rückrufschleife · Treffer gegen ein Ziel ab 60 % Stress",
 "Einbahnstraße · Treffer nach eigenem Standardschlag in derselben Runde",
 "Minutensprung · Treffer ab 90 % eigenem Stress",
 "Zählmarke · Treffer gegen ein Ziel ab 100 % Stress",
 "Folienschlacht · Treffer nach eigenem Standardschlag in derselben Runde",
 "Verhandlungsrunde · Treffer nach eigenem Standardschlag in derselben Runde",
 "Sonnenstich · Treffer gegen ein Ziel ab 90 % Stress",
 "Resetknopf · Treffer ab 100 % eigenem Stress"};
const string sayings[]={"Kaffee zählt als Arbeitszeit.","Mit Kabelbinder hält das.","Rückporto zahlt die Firma.",
 "Das war die kurze Besprechung.","Einmal aus und wieder an.","Hier kann man vom Boden essen.",
 "Passt auch quer.","Antwort an alle? Immer.","Endlich wieder Farbe.","War das schon die Prüfung?","Läuft auf meinem Rechner.",
 "Das tropft schon länger.", "Den Treffer bitte schwärzen.", "Jetzt ist aber Pause!",
 "Die Soße zählt als Gemüse.", "Das war die Kopie der Kopie.", "Ohne Ausweis kein Feierabend.",
 "Ein Minus auf ganzer Linie.", "Der Rest steht im Anhang.", "Achtung, Rückwärtsgang!", "Das macht jetzt der Bot.",
 "Den Sieg trage ich gleich ein.", "Feierabend nur mit Ausweis.", "Spannung war da.",
 "Das Siegel klebt schon.", "Die Flamme ist aus.", "Das geht noch durch den TÜV.",
 "Die nächste Nummer bitte.", "Bitte hinter der Linie jubeln!", "Nächste Woche bist du dran.",
 "Paket erfolgreich verloren.", "Sogar die Zukunft war früher besser.", "Bitte wenden Sie Ihre Schreibtischkante.",
 "Die nächste Runde geht aufs Rezept.","Das steht auf deiner Abrechnung.","Alle vollzählig?",
 "Das gibt Reichweite!","Ab in die Waschstraße.","Danke für Ihre Geduld.",
 "Sitzt, wackelt, hat Kontakt.","Nachtwache meldet Feierabend.","Einspruch abgelehnt!",
 "Das drucke ich mir aus.","Die Zahlen sprechen für mich.","Brand gelöscht!",
 "Wir sind aneinander gewachsen.","Meine Rechnung kommt später.","Erfolg nicht vorgesehen.",
 "Gerade eben noch Kunst.","Du bist jetzt abgemeldet.","Alles im grünen Drehzahlbereich.","Die Sonne ist wieder online.","Feierabend gesichert!","So sieht eine Linie aus.","Ich schließe das Ticket.","Und der Rest ist Rücklage.","Ich war auch da.","Das war gestochen scharf.","Jetzt habe ich Empfang.","Du kannst dich wieder hinlegen.","Das wird jetzt Streudeko.","Licht aus, Feierabend!","Die Schleife hat jetzt frei.","Einstimmig für Feierabend!",
 "Der Stapel gehört mir!",
 "Abzüge gibt es morgen.",
 "Das Kabel war doch blau?",
 "Übung beendet.",
 "Auch Sieger wischen die Füße ab!",
 "Abgescannt und abgelegt!",
 "Das bleibt unter uns.",
 "Die Kopie geht ans Archiv.",
 "Der Bus wartet nicht.",
 "Ich nehme noch eine Schicht.",
 "Guten Morgen, Feierabend!",
 "Summe stimmt.",
 "Die Schlange hat sich aufgelöst.",
 "Wieder verbunden!",
 "Der Tarif gilt für alle.",
 "Ich bleibe bis zum nächsten Patch.",
 "Abgenommen, ohne hinzusehen.",
 "Ich zähle bis Verzug.",
 "Empfänger leider anwesend.",
 "Die Arbeit kann noch kurz warten.",
 "Ersatzteile sind leider Verschleißteile.",
 "Bitte den Empfang der Bestätigung bestätigen.",
 "Ich überspringe mal drei Instanzen.",
 "Ich sehe euch. Hört ihr mich?",
 "Salat ist nur Deko.",
 "Hier steht doch noch eins.",
 "Bitte Ihr Lieblingspasswort vergessen.",
 "Die Bescheinigung ist unterwegs.",
 "Ihre Wartezeit beträgt ein Quartal.",
 "Der kürzeste Weg ist gesperrt.",
 "Ich war morgen schon hier.",
 "Eins fehlt. Wer von euch war das?",
 "Ich habe nur noch 98 Punkte.",
 "Es wird nachverhandelt.",
 "Der nächste Flieger wartet nicht.",
 "War die Steckdose eingeschaltet?"};
static_assert(std::size(sayings)==castSize&&std::size(mastery)==castSize);
void key(SDL_Keycode k){
    if(k==SDLK_ESCAPE)opened=false;
    if(k==SDLK_LEFT||k==SDLK_RIGHT)hero=(hero+castSize+(k==SDLK_LEFT?-1:1))%castSize;
    if(k==SDLK_UP||k==SDLK_DOWN)task=(task+(k==SDLK_UP?2:1))%3;
    if(k==SDLK_RETURN&&(book.earned[hero]&(1<<task))){book.wear[hero]^=1<<task;saveBook();}
}
void pose(int k,float x,float y,float zoom,int equipment){
    float a=viewOptions.calm()?0:sin(t*(3+(k%12)*.37f)),b=abs(a);
    float dx=0,dy=0,hand=0,leg=0;
    switch(k){
        case 0:leg=a;dx=14*a;break;
        case 1:hand=3*b;break;
        case 2:hand=a;dx=16*a;break;
        case 3:dy=-8*b;hand=-b;break;
        case 4:dx=9*std::round(a);hand=2*a;break;
        case 5:leg=-a;dy=-29*b;break;
        case 6:dy=9*b;leg=b;hand=b;break;
        case 7:hand=3*a;leg=-b;break;
        case 8:dx=-14*b;leg=a;hand=2*b;break;
        case 9:dy=-20*b;dx=21*a;leg=b;break;
        case 10:hand=2*a;leg=a;dy=-9*b;break;
        case 11:hand=2*b;dy=6*b;dx=-8*a;break;
        case 12:hand=a;leg=b;dy=-18*b;break;
        case 13:hand=2*a;dy=7*b;break;
        case 14:hand=1.7f*b;dx=7*a;break;
        case 15:leg=a;dx=9*a;dy=-18*b;break;
        case 16:hand=1+b;dx=-6*b;break;
        case 17:hand=a;leg=-a;dy=5*b;break;
        case 18:hand=1.5f*b;leg=-a;dx=11*a;break;
        case 19:leg=b;dx=12*a;hand=-b;break;
        case 20:dy=-19-8*a;hand=b;break;
        case 21:hand=1.6f*b;leg=-b;dx=6*a;break;
        case 22:hand=2.3f*b;dy=-5*b;break;
        case 23:hand=1.8f*std::round(a);dx=9*a;break;
        case 24:hand=1.6f*a;dy=-19*b;break;
        case 25:hand=-b;dx=-13*b;leg=a;break;
        case 26:hand=2*b;leg=-a;dy=2*b;break;
        case 27:leg=a;dx=18*a;dy=-13*b;break;
        case 28:hand=-a;dy=11*b;leg=-b;break;
        case 29:hand=2*a;dx=15*b;break;
        case 30:hand=b;dy=-15*b;dx=-6*a;break;
        case 31:hand=1-b;dy=3*b;dx=4*a;break;
        case 32:dy=-5*b;dx=21*a;leg=-a;break;
        case 33:hand=b;dy=-13*b;break;
        case 34:leg=b;hand=1.5f*b;break;
        case 35:dx=9*a;hand=-a;break;
        case 36:dy=-25*b;hand=a;leg=-b;break;
        case 37:hand=2*a;dx=12*b;break;
        case 38:leg=a;dy=-8*b;break;
        case 39:dy=-10*b;hand=1.9f*b;break;
        case 40:hand=std::round(a);dx=17*b;break;
        case 41:leg=-b;dy=8*b;break;
        case 42:dx=18*a;hand=-b;break;
        case 43:dy=3*b;hand=b;leg=-a;break;
        case 44:hand=b;dx=-16*b;break;
        case 45:dy=-22*b;leg=a;hand=b;break;
        case 46:hand=a;dy=-7*b;break;
        case 47:dx=18*std::round(a);hand=b;leg=-b;break;
        case 48:hand=1.2f*a;leg=b;star(x+39,y-89+18*a,8,gold,4,a);break;
        case 49:hand=-.45f;leg=-b;dy=-6*b;break;
        case 50:dx=28*a;leg=1.2f*a;hand=-b;break;
        case 51:dy=-22-11*a;leg=-.5f*a;hand=b;break;
        case 52:dx=11*std::round(a);dy=-11*b;leg=b;hand=.35f;break;
        case 53:hand=1.2f*std::round(a);dx=6;break;
        case 54:dx=12*a;hand=b;leg=1.5f*a;dy=-15*b;break;
        case 55:leg=-a;hand=1.5f*b;dy=-7;break;
        case 56:dx=19*std::round(a);leg=a;hand=-a;break;
        case 57:hand=1.9f*a;leg=.6f;star(x+65,y-129,8,red,4,a);break;
        case 58:hand=1.75f*b;dx=-8*a;dy=-3*b;break;
        case 59:leg=.7f*b;dy=-3+6*b;hand=-1.1f;break;
        case 60:leg=-1.2f*a;hand=a;dx=6*b;dy=-12*b;break;
        case 61:leg=b;hand=2*std::round(b);dy=-8*b;break;
        case 62:leg=.85f;hand=-b;dx=8*a;dy=-26*b;break;
        case 63:leg=-.44f;hand=2.1f*b;dy=-11*b;break;
    }
    switch(wardrobe::looks[k].victory){
        case 1:dy=-22*b;hand=1.6f*b;leg=a;break;
        case 2:dx=20*a;hand=-b;leg=-a;break;
        case 3:dy=9*b;dx=0;hand=2*b;leg=0;break;
        case 4:dy=-9;hand=2*a;star(x+68,y-127,19,gold,6,a);break;
    }
    if(equipment&4){dy-=12*b;hand+=b;star(x-73,y-149,21,gold,5,a);}
    actor(k,x+dx,y+dy,zoom,1,leg,hand,0,false,true,false,equipment);
}
void draw(){
    box(0,0,1280,720,ink);
    label("PERSONALAKTE    /    "+to_string(hero+1)+" VON "+to_string(castSize),640,58,27,pale,1);
    auto& role=roles[hero];int bits=book.earned[hero];
    stripe(67,119,331,453,role.shade,24);
    star(246,333,151,role.color,12);
    pose(hero,242,443,2.52f,book.wear[hero]|(1<<task));
    label("‹   "+role.name+"   ›",240,159,36,milk,2);
    label("VORSCHAU",240,491,18,pale,1);
    label(bits==7?"Geheimabzeichen   /   Unkündbar":sayings[hero],240,528,17,gold,1,0,299);
    const string targets[]={"Einen Standardschlag landen","Mit "+role.special+" treffen",mastery[hero]};
    const string gifts[]={"Einstieg   /   Nachtuniform","Technik   /   Namensschild und Spruch","Meister   /   Goldausweis und Jubel"};
    for(int j=0;j<3;j++){
        int y=117+j*154;bool on=(book.wear[hero]>>j)&1,earned=(bits>>j)&1;
        box(449,y,772,136,j==task?0x38456a:0x262b48);box(449,y,7,136,j==task?gold:role.color);
        label(gifts[j],821,y+30,22,gold,1);
        label(targets[j],826,y+71,23,milk,1,0,720);
        label(earned?(on?"1 / 1    •    angelegt":"1 / 1    •    verfügbar"):"0 / 1    •    offen",826,y+108,18,earned?0x6de67b:pale,1);
    }
    label("Duell mit Gegnern, auch gegen KI   /   Runde abschließen   /   Kein Training oder F6",640,614,20,milk,1);
    label(saveFailed?"Schreibfehler – Profil prüfen":"← →  Figur     ↑ ↓  Aufgabe     Enter / A  Anlegen oder ablegen     Esc / B  Zurück",640,669,20,gold,1);
}
void awards(){
    box(0,0,1280,720,ink);box(56,83,1168,518,0x1e223a);
    label("SCHICHTABRECHNUNG",640,127,37,gold,1);
    const string titles[]={"Mitarbeiter des Monats","Stressresistent","Pausenweltmeister","Unfallverursacher","Retourenspezialist","Überstundenkönig"};
    int y=200;
    for(int j=0;j<6;j++){
        int best=0;string names;
        for(auto& l:desk::sheet.line)best=max(best,l.awards[j]);
        if(!best||((j==2||j==5)&&best<60))continue;
        for(int i=0;i<4;i++)if(p[i].mode&&desk::sheet.line[i].awards[j]==best){
            if(names.size())names+="  +  ";
            names+="P"+to_string(i+1)+" "+wardrobe::nameFor(p[i].k);
        }
        string val=j==0?(rule==Clocked||rule==Collect?to_string(run.stats[winner].points)+" Pkt.":rule==Chief?"Teamsieg":rule==Targets?"10 Briefe":rule==Teams?"Teamsieg":"Sieg"):
            j==1?to_string(best)+" %":j==2||j==5?to_string(best/60)+" s":to_string(best)+(j==3?" K. o.":" Konter");
        box(89,y-24,1101,50,0x303451);
        label(titles[j],263,y,21,pale,1);label(names,710,y,21,milk,1,0,519);label(val,1084,y,23,gold,1);y+=60;
    }
    if(y==200)label("Keine Auszeichnung in dieser Schicht.",640,350,25,pale,1);
    label("Tab / X   Zurück zum Ergebnis",640,569,21,gold,1);
    label(online::client()?"F5   Online-Raum":"Enter   Weiterspielen     /     R   Zeitlupe     /     Esc   Schichtplan",640,644,20,pale,1);
}
}
int outfit(int i){
    return p[i].mode&&p[i].mode!=3&&p[i].mode!=8&&!online::client()?book.wear[p[i].k]:0;
}
string actionName(int m,int j){
    int id=bindings::index(m>=4?2:m==2?1:0,j);
    if(id<0)return language::english?(j?"Stick / D-pad right":"Stick / D-pad left"):(j?"Stick / Kreuz rechts":"Stick / Kreuz links");
    return language::translate(bindings::caption(id));
}
#include "kursanzeige.hpp"
void trainingHint(){
    using namespace course;
    auto key=[](int j){return actionName(mode[0],j);};
    string jump=key(2),hitKey=key(3),special=key(4),guard=key(6);
    if(advanced()){advancedHint();return;}
    if(intro()){
        bool pad=mode[0]>=4;
        string instruction;
        switch(step){
            case 8:instruction=key(0)+" halten und nach links zur gelben Linie laufen.";break;
            case 9:instruction=key(1)+" halten und nach rechts zur gelben Linie laufen.";break;
            case 10:instruction=jump+" einmal drücken, um zu springen.";break;
            case 11:instruction=jumps?jump+" jetzt in der Luft erneut drücken!":jump+" drücken, loslassen und in der Luft erneut drücken.";break;
            case 2:instruction=hitKey+" drücken und Torsten treffen. Mehr Stress lässt ihn weiter fliegen.";break;
            case 12:instruction=p[0].charge>=20?key(5)+" jetzt loslassen!":key(5)+" halten, bis der Schlag geladen ist. Dann loslassen und treffen.";break;
            case 3:instruction=guard+" halten, um Torstens Schlag zu blocken. Nicht bewegen.";break;
            case 13:instruction=guard+" halten und "+key(1)+" drücken, um auszuweichen.";break;
            case 4:instruction=guard+" halten, dann "+hitKey+" drücken. Der Wurf knackt Torstens Block.";break;
            case 6:instruction=first&&p[0].super==100?"Gelbe Leiste voll! Mit "+special+" erneut treffen und das Finale auslösen.":"Mit "+special+" Torsten treffen, um dein Spezial zu üben.";break;
            case 5:instruction="Bei LOS sofort "+special+" drücken und mit "+key(1)+" zurück auf die Bühne steuern.";break;
            case 7:instruction="Ein Leben pro Kopf! Mit "+hitKey+" und "+special+" Torsten von der Bühne befördern.";break;
        }
        bool en=language::english;
        if(en)switch(step){
            case 8:case 9:instruction="Hold "+key(step-8)+" to reach the yellow line.";break;
            case 10:instruction="Press "+jump+" once to jump.";break;
            case 11:instruction=jumps?"Press "+jump+" again in midair!":"Press "+jump+", release and press again in midair.";break;
            case 2:instruction="Hit Torsten with "+hitKey+". More stress means more knockback.";break;
            case 12:instruction=p[0].charge>=20?"Release "+key(5)+" now!":"Hold "+key(5)+" to charge, then release to hit.";break;
            case 3:instruction="Stand still and hold "+guard+" to block Torsten.";break;
            case 13:instruction="Hold "+guard+" and press "+key(1)+" to dodge.";break;
            case 4:instruction="Hold "+guard+", then press "+hitKey+" to throw Torsten through his guard.";break;
            case 6:instruction=first&&p[0].super==100?"Full yellow bar! Hit with "+special+" again for your final.":"Hit Torsten with "+special+".";break;
            case 5:instruction="At GO press "+special+" and steer back with "+key(1)+".";break;
            case 7:instruction="One life each! Knock Torsten off with "+hitKey+" and "+special+".";break;
        }
        box(0,0,1280,103,ink);
        label(to_string(lesson+1)+" / "+to_string(lessons)+"     "+courseName(step),237,24,23,gold,1,0,444);
        label((pad?"Controller ":en?"Keyboard ":"Tastatur ")+to_string(pad?mode[0]-3:mode[0]),635,24,18,0x56ebce,1);
        label(en?(pad?"Back   Skip     Start   Pause":"Tab   Skip     R   Retry     Esc   Pause"):pad?"Back   Weiter     Start   Pause":"Tab   Weiter     R   Neu     Esc   Pause",1012,24,17,pale,1,0,475);
        if(delay)instruction=passed?(step==7?"Probezeit bestanden! Weiter zum Schichtplan.":"Geschafft! Gleich geht’s weiter."):
            step==5?"Versuche es direkt bei LOS. Halte die Richtung zur Bühne.":"Noch ein Versuch! Lass die Tasten kurz los.";
        if(en&&delay)instruction=passed?(step==7?"Passed! Returning to the lobby.":"Well done! Next exercise coming up."):
            step==5?"Press Special at GO and steer toward the stage.":"Try again! Release your buttons first.";
        label(instruction,640,65,25,passed?gold:milk,1,0,1220);
        for(int i=0;i<lessons;++i)box(16+i*104,94,98,5,i==lesson?gold:history.result[i]==2?0x56ebce:history.result[i]==1?pale:0x303653);
        if(step==8||step==9)box(step==8?528:708,461,5,74,gold);
        if(step==12)box(16,100,1248.f*min(20,p[0].charge)/20,5,0x56ebce);
        return;
    }
    string tips[]={"Nach links mit "+key(0)+" laufen, mit "+jump+" springen und auf Gold landen",
        jump+" drücken, loslassen und am höchsten Punkt erneut drücken",
        "Neben Torsten stehen und "+hitKey+" für einen Schlag drücken",
        frame<34?"Torsten holt gleich aus. Warte auf das Signal.":"JETZT   "+guard+" halten!",
        "Am Boden "+guard+" halten und "+hitKey+" drücken",
        "Bei LOS sofort "+special+" drücken, dann mit "+key(1)+" zur Bühne",
        first&&p[0].super==100?"Finale bereit! Noch einmal "+special+" drücken":"Torsten mit "+special+" treffen",
        "Gewinne gegen den Azubi. Ihr habt je ein Leben."};
    string failed[]={"Weiter links landen","Den zweiten Sprung später auslösen","Näher an Torsten herangehen","Bis zum Treffer blocken",
        "Block und Schlag gleichzeitig, ohne Richtung","Spezial sofort nach dem Countdown","Zweimal einzeln Spezial drücken","Blocke und wirf den Gegner"};
    box(0,0,1280,92,ink);
    label(to_string(step+1)+" / 8     "+title[step],315,23,22,gold,1);
    label("Tab / Zurück   Weiter      R   Neu      Esc / Start   Pause",922,23,17,pale,1);
    label(passed?"Geschafft!":delay?failed[step]:tips[step],640,62,26,milk,1,0,1200);
    if(step<=1){
        auto d=decks[step==0?1:3];box(d.x,d.y,d.w,9,gold);poster("ZIEL",d.x+d.w/2,d.y+28,21,gold,0,2);
    }
}
