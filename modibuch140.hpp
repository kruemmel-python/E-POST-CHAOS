#pragma once
struct MondayChapter { const char *title,*line; int place,stops,chief;bool cargo; };
constexpr MondayChapter mondayBook[]={
    {"Allen antworten","Ralf schickt eine Rundmail. Ingo schreibt an alle, dass man dies bitte unterlassen soll.",56,5,0,false},
    {"17.842.391 ungelesen","Kerstin druckt die Betreffzeilen. Die Papierlieferung soll für fünf Minuten reichen.",57,3,0,true},
    {"Der letzte Toner","Drucker anhalten! Er hat die Urlaubsanträge als Schmierpapier erkannt.",62,6,0,false},
    {"Bitte Fach drei schließen","Jede Seite löst einen weiteren Auftrag aus. Torsten greift zum Schraubenschlüssel.",56,0,35,false},
    {"Abwesenheitsnotiz","Jede Antwort erzeugt eine neue Abwesenheitsnotiz. Trennt die Leitungen.",60,6,0,false},
    {"Interne Hauspost","Klaus hat alle Mails auf einer Serviette gesichert. Bringt sie zur Rechtsabteilung.",67,3,0,true},
    {"Die siebte Unterschrift","Rita findet sieben identische Einladungen zum Personalgespräch.",66,7,0,false},
    {"Personalbedarf","Sieben Köpfe. Sieben Kündigungen. Nur eine Hand zum Unterzeichnen.",58,0,36,false},
    {"Der erste Beschluss","Die Software ernennt sich selbst zur Geschäftsführung. Widerruft das Protokoll!",63,7,0,false},
    {"Nettogehalt null","Jede Mail kostet einen Cent. Die Belegschaft schuldet der Firma jetzt eine Kleinstadt.",65,4,0,true},
    {"Bonus gesperrt","Öffnet die Konten, bevor sich der Chef den gesamten Pausenfonds überweist.",65,6,0,false},
    {"Die unsichtbare Hand","Der Kürzer frisst Kommas. Aus 3.000 Euro werden drei.",75,0,37,false},
    {"AGB geändert","Wer nicht widerspricht, stimmt der 168-Stunden-Woche zu.",60,8,0,false},
    {"Offline-Sicherung","Torsten rettet die Stempeluhren auf einem Handwagen.",57,4,0,true},
    {"Noch eine Minute","Das Update steht seit drei Tagen bei 99 Prozent. Die Maus ist bereits im Ruhestand.",71,6,0,false},
    {"Neustart erforderlich","Windows hat fleißig gearbeitet. Jetzt ist die Schaltfläche für später verschwunden.",73,0,38,false},
    {"Rat der Kantine","Rita beruft den Widerstand ein. Klaus übernimmt die flüssige Versorgung.",67,4,0,true},
    {"Bohnen oder Freiheit","Schaltet die Zusatzpumpen ab. Die Kantine schwimmt in Espresso.",59,7,0,false},
    {"Zucker für die Sache","Schmuggelt Zucker am Automaten vorbei. Er reagiert empfindlich auf Konkurrenz.",59,4,0,true},
    {"Milchschaum des Grauens","Der Automat verlangt eine Gehaltserhöhung und einen eigenen Parkplatz.",69,0,39,false},
    {"Flucht zur Metro","Der geheime Aufzug führt unter die Zentrale. Schaltet den Fahrstrom ein.",76,7,0,false},
    {"Die Akte Montag","Stefan hat den Plan des Vorstands fotografiert. Er bittet um fünf Minuten Vorsprung.",64,4,0,true},
    {"Abstimmung","Jedes Nein zum Wochenende zählt doppelt. Korrigiert die Wahlgeräte.",58,8,0,false},
    {"Alle gegen oben","Der Vorstand verteilt goldene Fallschirme. Genau einer ist für euch vorgesehen.",77,0,40,false},
    {"Der Spalt","Ralfs Experiment öffnet eine Tür. Auf der anderen Seite funktioniert ein Drucker.",72,6,0,false},
    {"Gleicher Flur, andere Welt","Bringt die Testpakete in die andere Dimension. Vorsicht vor den Spiegelungen.",69,4,0,true},
    {"Kein Papierstau","Chat-Bert versichert, alles sei normal. Genau das macht Ralf misstrauisch.",79,8,0,false},
    {"Antwort auf alles","Chat-Bert berechnet die Wahrscheinlichkeit für Montag mit 147 Prozent.",71,0,41,false},
    {"Zelle A1","Eine Tabelle hat alle Wochenenden ausgeblendet. Sucht die Filter.",75,8,0,false},
    {"Rundungsfehler","Bringt den Kollegen ihre verschwundenen Pausensekunden zurück.",70,4,0,true},
    {"Verweis ins Leere","Kerstin findet in Zeile 404 einen Verweis auf den Quellcode unserer Welt.",72,8,0,false},
    {"Kreisbezug","Die Tabelle frisst sich selbst. Ralf braucht einen neuen Einstiegspunkt.",73,0,42,false},
    {"Im Quellcode","Klaus tritt auf ein Semikolon. Zum Glück hat Ralf noch ein Ersatzzeichen dabei.",74,4,0,true},
    {"Zwei Mäuse, ein Cursor","Schaltet die fremde Eingabe ab. Jemand bewegt Ralfs zweite Maus.",71,8,0,false},
    {"Der falsche Build","Liefert das Original aus, bevor die falsche Welt die richtige überschreibt.",78,5,0,true},
    {"Unbekannte Ausnahme","Kein Code. Keine Zeilennummer. Kein Problem für Torstens Werkzeugkasten.",75,0,43,false},
    {"Der letzte Zweig","Stellt das Wochenende aus dem Archiv wieder her. Rita sichert die Hintertür.",68,8,0,false},
    {"Ein Kaffee für zwei","Auf dem zweiten Schreibtisch stehen zwei Tassen. Beide tragen Ralfs Namen.",79,4,0,true},
    {"Letzte Kompilierung","Ralf findet die entscheidende Zeile. Feierabend war auskommentiert.",78,9,0,false},
    {"DARK RALF","Weißt du, warum das Spiel so viele Funktionen hat? Weil mir ständig etwas einfällt. Genau das ist unser Problem.",79,0,44,false}
};
static_assert(std::size(mondayBook)==40);
const string mondayActs[]={"Die Katastrophe","Die Übernahme","Der Widerstand","Das Paralleluniversum","Die letzte Kompilierung"};
const string mondayEndings[]={
    "Der Rechner fährt herunter. Feierabend beginnt ab sofort schon am Montag.",
    "Die Belegschaft übernimmt. Rita führt den bezahlten Putztag ein.",
    "Ralf archiviert das Parallelbüro. Die einzige Kopie liegt im Drucker.",
    "Zwei Ralfs programmieren gemeinsam weiter. Dienstag ist jetzt optional."
};
int mondayEnding(int votes,int rescues){return (votes>=20)+2*(rescues>=20);}
void mondayStart(){
    auto& d=run.shift;auto& r=file().fifth;
    d.fifth=true;d.mission=min(39,r.chapter);d.choice=decision;
    auto& ep=mondayBook[d.mission];stage=ep.place;d.boss=ep.chief;
    // At 40 the saved counters still describe the first 39 decisions. This makes replaying the finale reversible.
    d.field.signs=r.votes;d.field.jobs=r.tasks;limit=6900;
    if(preview)setStoryText(ep.line);
}
void mondaySave(){
    auto& d=run.shift;auto& s=file();auto& w=d.field;
    s.fifth.chapter=d.mission+1;
    if(!d.choice)++w.signs;
    if(w.task)++w.jobs;
    if(d.mission==39){
        int ending=mondayEnding(w.signs,w.jobs);s.endings5|=1<<ending;setStoryText(mondayEndings[ending]);
    }else{
        s.fifth.votes=w.signs;s.fifth.tasks=w.jobs;
    }
}
void mondayStoryTick(){
    auto& d=run.shift;auto& w=d.field;
    if(frame==1)setStoryText(mondayBook[d.mission].line);
    for(auto& f:p)if(f.hp){
        if(frame==1){f.inv=max(f.inv,65+int(!d.choice)*88);f.super=min(100,f.super+2*w.jobs);}
        if(frame%240==0)f.stress=max(0,f.stress-(d.choice?0:4)-w.signs/4);
    }
    if(!w.task&&frame<1500&&claimant(centerOf(sideDeck()),decks[sideDeck()].y-45,49,66)>=0){
        w.task=true;burst(centerOf(sideDeck()),decks[sideDeck()].y-68,gold,"POST GESICHERT!",10);
    }
    if(d.boss||frame%205!=0)return;
    switch(d.mission/8){
        case 0:shots.push_back({260.f+rnd(720),15,0,450,-1,125,2});break;
        case 1:for(int dir:{-1,1})shots.push_back({640.f+dir*550,476,-dir*422.f,0,-1,152,6});break;
        case 2:drop={640,486,0,165};break;
        case 3:for(auto& f:p)if(f.hp&&f.ground>=0&&!f.guarding){f.ground=-1;f.vy=-457;}break;
        case 4:for(int j=0;j<4;j++)if(active(j))shots.push_back({p[j].x,72,0,521,-1,110,2});break;
    }
}
const string mondayThreat[]={"Druckwalze und Papierregen","Sieben Akten im Fächer","Energieabzug, Block halten","Update sperrt die Steuerung kurz","Espressodüsen","Goldene Fallschirme","Falsche Antwort, Bodenwelle","Spalten fallen","Fehlermeldung im Sprung","Zwei Mäuse und ein Schatten"};
void mondayAttack(int id,int a){
    auto& b=run.chief;
    auto pair=[&](float speed,float y){for(int j:{-1,1})shots.push_back({b.x,y,speed*j,0,-1,155,6});};
    auto shower=[&](int n,float speed){for(int j=0;j<n;j++)shots.push_back({240.f+j*802.f/max(1,n-1),-13.f-22*(j%3),0,speed,-1,138,2});};
    switch(id){
        case 35:pair(366+45*a,487);shower(3+a,408);break;
        case 36:for(int j=-3;j<=3;j++)shots.push_back({b.x,b.y,j*166.f,-278.f-a*80,-1,127,4});break;
        case 37:for(auto& f:p)if(f.hp&&!f.guarding)f.super=max(0,f.super-20-a*5);pair(515,460);break;
        case 38:for(auto& f:p)if(f.hp&&!f.guarding)f.glitch=33+11*a;shower(4,370);break;
        case 39:for(int j=0;j<3;j++)pair(380+a*75,307+j*78);break;
        case 40:shower(7+a,315);drop={b.aim,185,2,188};break;
        case 41:pair(660,500);pair(352,353+55*a);break;
        case 42:for(int j=0;j<3;j++)shower(4,333+97*j+a*13);break;
        case 43:for(int i=0;i<4;i++)if(active(i)&&p[i].ground<0)hit(i,sign(p[i].x-b.x),12,105,true);pair(355+75*a,395);break;
        case 44:pair(570,475);pair(428,362);if(b.phase)shower(2+a,534);break;
    }
}
