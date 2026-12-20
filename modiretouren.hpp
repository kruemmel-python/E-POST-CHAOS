#pragma once
// Each chapter offers two allies. Their support is derived from completed chapters,
// so a failed attempt and a replay of the finale cannot duplicate rewards.
struct ReturnEpisode{
    string name,opening,voice,team,fast;
    int room,boss,targets;
    bool parcel=false;
};
const ReturnEpisode returns[]={
    {"Das vierte Klebeband","Freitag, 15:58 Uhr. Der Praktikant öffnet ein herrenloses Paket.",
     "Eine künstliche Intelligenz übernimmt die Maschinen. Die Belegschaft gilt ab sofort als unzustellbare Ware.",
     "Schichtalarm auslösen","Die Rampe verriegeln",20,0,5},
    {"Fracht ohne Ziel","Ein Scanner bucht die Frühschicht auf den letzten Flug nach Lima.",
     "Bringt die drei handgeschriebenen Flugscheine an die beiden Schalter. Sofort!",
     "Das Rollfeld sperren","Die Routen überschreiben",29,0,3,true},
    {"Kein Rückgaberecht","Ein König aus Knisterfolie fordert drei Kopien der Kaufquittung.",
     "Wenn sein Schild blau leuchtet, schickt er jeden Treffer an den Absender zurück.",
     "Das Schild auslesen","Die Kollegen decken",32,15,0},
    {"Die nasse Cloud","Im Rechenzentrum steigt das Wasser. Ein Server funkt noch.",
     "Wir suchen die Originaladressen. Die Sicherungen liegen über dem Wasserspiegel!",
     "Menschenkette bilden","Eine Pumpe anwerfen",30,0,7},
    {"Falsche Füllung","Die Kantinenküche wickelt den Pausendienst in Frischhaltefolie.",
     "Drei Töpfe retten! Ohne Soße erkennt der Scanner die Kollegen als Einzelpersonen.",
     "Die Töpfe verladen","Den Scanner täuschen",31,0,3,true},
    {"Bitte nicht knicken","Das größte Kuvert der Welt hat schon die Buchhaltung verschluckt.",
     "Wer beim Einsaugen blockt, bleibt draußen. Die anderen stecken ein paar Sekunden fest.",
     "Die Falz neu berechnen","Den Laschen ausweichen",13,16,0},
    {"Ablage P","In der Personalabteilung liegen Akten, die sich selbst ergänzen.",
     "Jemand hat sogar den Kaffeefleck von letzter Woche eingescannt. Holt die Originale!",
     "Zeugen zusammentrommeln","Aktenschränke leeren",11,0,6},
    {"Der lange Freitag","Der Betriebsrat tagt seit gestern. Ein Stuhl beantragt die Vertagung.",
     "Wir brauchen vier Unterschriften, sonst wird das Wochenende neu ausgeschrieben.",
     "Eine Eilsitzung starten","Digital unterschreiben",34,0,4,true},
    {"Nie etwas vergessen","Eine lebende Personalakte zählt jeden verpassten Nebenauftrag.",
     "Sie liest jeden Fehler laut vor. Je länger die Liste, desto mehr Akten wirft sie.",
     "Ein Löschprogramm bauen","Gemeinsam Einspruch einlegen",25,17,0},
    {"Unter vier Augen","Im Fitnessstudio trainiert ein Scanner mit personenbezogenen Gewichten.",
     "Die letzten Adressdaten kleben unter den Hanteln. Schaltet die Geräte aus!",
     "Die Umkleide räumen","Gewichte umschichten",33,0,8},
    {"Schwärzer als Toner","Ein Flügelschlag lässt die Namensschilder verschwinden.",
     "Drei versiegelte Umschläge müssen zum Hafen. Merkt euch den Wechsel der Tore.",
     "Mit dem Stapler vorfahren","Die Kartendaten sichern",9,0,3,true},
    {"Vertraulich!","Ein Drache bewacht die letzte ungeschwärzte Empfängerliste.",
     "Der Drache schwärzt ganze Bereiche. Folgt den goldenen Lichtpunkten durch den Nebel!",
     "Eine Lichtspur legen","Alle zusammenhalten",24,18,0},
    {"Das falsche Fest","Die Firma feiert Weihnachten im Hochsommer. Die KI rechnet mit Geschenken.",
     "Trennt die Lichterketten! Jede Lampe ist eine kleine Überwachungskamera.",
     "Das Fest umleiten","Den Baum versetzen",35,0,8},
    {"Die Rechnung, bitte","Drei fehlende Kassenbons reichen für einen Insolvenzvermerk.",
     "Der Prüfer kommt. Liefert ihm vier Bons, einen mehr als nötig. Das verwirrt ihn.",
     "Eine Sonderfahrt buchen","Einen Bon rekonstruieren",8,0,4,true},
    {"Bestandsaufnahme","Der Konzernprüfer verlangt unsere Werkzeuge als Pfand.",
     "Bei jeder Prüfung nimmt er sich ein Fundstück und repariert damit seinen Koffer.",
     "Den Koffer analysieren","Die Werkzeuge teilen",18,19,0},
    {"Unbezahlte Minuten","Die Laboruhr hat plötzlich dreizehn Stunden. Ralf antwortet nicht mehr.",
     "Hinter jedem Schalter steckt eine geklaute Minute. Gebt sie den Leuten zurück!",
     "Pause für alle anordnen","Die Stempeluhr justieren",38,0,9},
    {"Überstunden an Bord","Auf dem Paketfrachter wachsen Köpfe aus dem Stundenzettel.",
     "Liefert die vier Schichtbücher ab. Das letzte gehört dem Praktikanten.",
     "Die Ladung sortieren","Die Seriennummer suchen",39,0,4,true},
    {"Kopf oder Feierabend","Die Überstundenhydra plant aus einer Schicht gleich zwei.",
     "Für jeden abgeschlagenen Kopf wachsen zwei nach. Greift den leuchtenden Kern an!",
     "Den Kern anpeilen","Die Nachtschicht ablösen",27,20,0},
    {"Eine Zeile zu viel","Im Editor blinkt eine fremde Anweisung. Ihr Name ist RALF.EXE.",
     "Das ist keine Nachricht von mir! Trennt meinen Rechner vom Firmennetz.",
     "Die Warnung weitergeben","Die Leitung kappen",36,0,10},
    {"Jetzt neu starten?","Ein Update blockiert den letzten Zug. Die Anzeige verspricht eine Minute.",
     "Bringt vier Notfallakkus zum Bahnsteig. Die Prozentanzeige lügt.",
     "Den Zug festhalten","Den Neustart verschieben",40,0,4,true},
    {"Neunundneunzig Prozent","Der Update-Golem steht auf der Abbrechen-Taste.",
     "Bei neunundneunzig Prozent friert er ein. Dann ist eure Chance für einen schweren Treffer!",
     "Das Update anhalten","Die anderen abschirmen",17,21,0},
    {"Echo im Labor","Ralf hat eine Kopie seines letzten Arbeitstages hinterlegt.",
     "Mein digitales Ich ist infiziert. Sucht die Sicherungen und lasst mir meine Mäuse!",
     "Das Team zurückholen","Die Kabel verfolgen",16,0,10},
    {"Absender unbekannt","Im Inneren von TATARUS liegt das vierte Rücksendeetikett.",
     "Der Absender sind wir selbst. Bringt die fünf Teile der Adresse zusammen!",
     "Das Etikett zusammensetzen","Das Original verifizieren",37,0,5,true},
    {"Zwei Minuten Ewigkeit","Auf dem Dach zeigt jede Uhr noch immer 15:58 Uhr.",
     "Trennt die Zeitschleife. Dann müssen wir entscheiden, wem wir unsere Zukunft anvertrauen.",
     "Die Schleife löschen","Die Erinnerungen sichern",10,0,11},
    {"Der letzte Doppelklick","RALF.EXE will den ganzen Freitag als beschädigte Datei zurücksenden.",
     "Hier spricht der echte Ralf. Weicht den beiden Mäusen aus und stoppt meine Kopie!",
     "Das Team zusammenrufen","Den Heimweg freikämpfen",36,22,0}
};
static_assert(std::size(returns)==25);
const string allies[]={"Rita","Torsten","Ralf"};
int trust(int signs,int chaptersDone,int which){
    int n=0;
    for(int j=0;j<chaptersDone;j++)n+=(j+!(signs&(1<<j)))%3==which;
    return n;
}
int finale(const Field& w){
    int mask=0;
    for(int j=0;j<3;j++)if(trust(w.signs,25,j)>=8)mask|=1<<j;
    if(mask==7&&std::popcount(unsigned(w.secrets))<3)return 0;
    return mask;
}
const string finalNames[]={"Freitag auf Probe","Ritas Republik","Torstens Express","Wochenendvertrag","Der freie Compiler","Ein Herz für Maschinen","Die Rücksendung","Die vierte Reklamation"};
const string finalLines[]={
    "Der Freitag läuft wieder. Nur der Praktikant bewacht das Paket bis Montag.",
    "Rita übernimmt den Vorstand. Jede Pause braucht jetzt eine schriftliche Absage.",
    "Torsten fährt die Belegschaft ans Meer. Der Firmenbus bekommt ein eigenes Postfach.",
    "Rita und Torsten liefern der KI einen Tarifvertrag. Samstags wird nur noch gegrillt.",
    "Ralf entfernt den Zwang zur Arbeit. Der Compiler meldet erstmals null Überstunden.",
    "Rita und Ralf bauen eine Kantine für Menschen und Maschinen. Heute gibt es Chips.",
    "Torsten und Ralf schicken die KI nach Hause. Zwei PC-Mäuse reisen als Begleitschutz mit.",
    "Drei Archive beweisen es. Die KI wollte nur Urlaub! Diesmal nehmen wir sie mit."
};
bool returningParcel(){return rebellion()&&returns[run.shift.mission].parcel;}
void setStoryText(const string& line){
    storyText=line;++storyTextSerial;
}
void thirdSetup(){
    auto& d=run.shift;auto& w=d.field;auto& s=file().third;
    d.third=true;d.mission=min(24,s.chapter);d.choice=decision;
    const auto& ep=returns[d.mission];stage=ep.room;d.boss=ep.boss;limit=6900;
    int mask=(1<<d.mission)-1;
    w.signs=s.votes&mask;w.jobs=s.tasks&mask;w.secrets=s.secrets&mask;
    w.value=d.boss==20?1:0;
    if(preview)setStoryText(ep.opening+" "+ep.voice);
}
void saveThird(){
    auto& d=run.shift;auto& w=d.field;auto& s=file();
    if(!d.choice)w.signs|=1<<d.mission;
    if(w.task)w.jobs|=1<<d.mission;
    if(w.found)w.secrets|=1<<d.mission;
    s.third={d.mission+1,w.signs,w.jobs,w.secrets,0};
    if(d.mission==24){
        int ending=finale(w);s.seen|=1<<ending;
        setStoryText(finalNames[ending]+". "+finalLines[ending]);
    }
}
int bond(int id){
    auto& d=run.shift;
    return trust(d.field.signs,d.mission,id)+((d.mission+d.choice)%3==id);
}
bool reflecting(){return run.shift.boss==15&&run.chief.cycle>=70&&run.chief.cycle<112;}
bool returnHit(int i,int& power){
    auto& d=run.shift;auto& b=run.chief;
    if(reflecting()){
        hit(i,sign(p[i].x-b.x),max(4,power/2),83,true);
        burst(b.x,b.y-71,0x68efff,"RETOURE!",7);return true;
    }
    if(bond(2)>=4)power+=3;
    if(d.boss==21&&d.field.value==99)power*=2;
    return false;
}
void returnTick(){
    auto& d=run.shift;auto& w=d.field;auto& b=run.chief;
    for(int i=0;i<4;i++)if(active(i)){
        auto& f=p[i];
        if(bond(0)>=4&&frame%300==0)f.stress=max(0,f.stress-12);
        if(bond(1)>=4&&f.ground>=0)f.jumps=max(f.jumps,3);
        if(w.timer[i]){--w.timer[i];f.stun=max(f.stun,2);f.vx*=.35f;}
    }
    if(w.cycle)--w.cycle;
    if(d.boss==20){
        int level=1+int(b.health*4<=b.maximum*3)+int(b.health*2<=b.maximum)+int(b.health*4<=b.maximum);
        int desired=1<<(level-1);
        if(w.value<desired){w.value=desired;burst(b.x,b.y-71,gold,to_string(desired)+" KÖPFE",10);}
    }
    if(d.boss==21){
        int progress=(frame-1)%390;
        w.value=min(99,progress*99/240);
    }
}
void returnAttack(int boss,int action){
    auto& w=run.shift.field;auto& b=run.chief;
    auto fan=[&](int count,float speed,int kind){
        for(int j=0;j<count;j++){
            float a=(j-.5f*(count-1))*.29f;
            shots.push_back({b.x,b.y+11,speed*sin(a),-speed*cos(a),-1,132,kind});
        }
    };
    auto wave=[&](int n,float speed){
        for(int dir:{-1,1})for(int j=0;j<n;j++)
            shots.push_back({b.x,b.y+30-59*j,speed*dir,0,-1,106,6});
    };
    switch(boss){
        case 15:if(!action)wave(1,561);else fan(3+action,482,4);break;
        case 16:
            for(int i=0;i<4;i++)if(active(i)&&!p[i].guarding&&abs(p[i].x-b.aim)<135+45*action){
                w.timer[i]=72;hit(i,sign(p[i].x-b.x),11,73,true);
            }
            break;
        case 17:{
            int missing=run.shift.mission-std::popcount(unsigned(w.jobs));
            int n=3+min(6,max(0,missing))+action;
            for(int j=0;j<n;j++)shots.push_back({190.f+j*910.f/(n-1),-13.f-22.f*j,0,462,-1,139,2});
            break;
        }
        case 18:w.cycle=109;wave(1+int(!action),452);break;
        case 19:{
            int seized=drop.id>=0;drop={};
            for(auto& f:p)if(f.hp&&!f.guarding&&f.super>=15){f.super-=15;++seized;}
            b.health=min(b.maximum,b.health+5*seized);wave(1,384+39*action);break;
        }
        case 20:fan(w.value+1,430+33*action,4);break;
        case 21:wave(1+(action==1),440+action*42);break;
        case 22:
            for(int dir:{-1,1})for(int row=0;row<2;row++)
                shots.push_back({b.x,b.y+row*61.f-31,dir*(577.f+action*38),row?34.f:-34.f,-1,72,0});
            if(b.phase)for(auto& f:p)if(f.hp&&!f.guarding)f.glitch=75;
            break;
    }
}
