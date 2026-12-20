#pragma once
struct Presentation {
    int value[10]={1,1,0,1,1,1,8,7,8,1};
    bool calm()const{return value[2]!=0;}
} viewOptions;
inline bool actorCalm(){return viewOptions.calm();}
constexpr int limitsView[]={1,2,1,1,1,1,10,10,10,1};
int broadcaster=0;
namespace radio {
const char* sport[]={"Da fliegt die erste Karte!","Zweihundert Prozent, was für ein Comeback!","Drei Treffer, die Halle bebt!","Der Abgrund gewinnt das Duell!","Das Finale, nur noch zwei!","Ralf holt sich den Pokal!","Ralf kontert im letzten Moment!","Torsten kommt zurück!"};
enum Topic {Out,Stress,Crowd,Accident,Pair,Win,Bug,Restart,TopicCount};
const char* lines[][5]={
 {"Ein Mitarbeiter hat vorzeitig ausgestempelt.","Die erste Stelle ist frei.","Der erste Platz macht Feierabend.","Bitte den Ausgang auch benutzen, wenn er oben ist.","Stempelkarte im freien Fall."},
 {"Die Personalabteilung empfiehlt eine kurze Pause.","Zweihundert Prozent. Bitte den Kaffee absetzen.","Stresskonto überzogen!","Puls höher als das Porto.","Atmen zählt heute als Pause."},
 {"Die Teambesprechung eskaliert.","Alle in Kopie. Wieder mal.","Drei Beschwerden in zwei Sekunden!","Alle reden gleichzeitig. Ein ganz normales Meeting.","Der Betriebsrat schreibt mit."},
 {"Arbeitsunfall wurde dokumentiert.","Vorsicht an der Bahnsteigkante.","Der Boden fehlt im Inventar.","Das Geländer kommt im nächsten Quartal.","Sicherheitsbeauftragter im Urlaub."},
 {"Die Schicht ist derzeit unterbesetzt.","Nur noch zwei im Dienst.","Zwei Stempelkarten sind noch offen.","Zwei Kollegen. Ein Parkplatz.","Jetzt geht es um den letzten Keks."},
 {"Das war selbstverständlich so programmiert.","Ralf hat den Feierabend kompiliert.","Zwei Mäuse, ein Sieger.","Dieser Sieg geht direkt in die Versionsgeschichte.","Build erfolgreich."},
 {"Dieser Fehler konnte nicht reproduziert werden.","Ralf startet den Debugger.","Das war ein Testlauf, sagt Ralf.","Auf meinem Rechner lief es.","Ein Bug weniger, drei Features mehr."},
 {"Ein Neustart wird empfohlen.","Torsten bestellt ein Ersatzteil.","Die Wartung dauert länger.","Torsten hat das Kabel wiedergefunden.","Die Reparatur ist jetzt selbst defekt."}};
// Jeder Anlass hat acht Meldungen und acht passende Nachsätze.
const string extra[][3]={
 {"Eine Stelle wird frei.","Die Post hat Flügel.","Ausgang gefunden."},
 {"Die Pulsuhr kündigt.","Die Krawatte wird eng.","Das Stresskonto glüht."},
 {"Ein ganzer Stapel Beschwerden.","Alle auf einmal.","Willkommen im Jour fixe."},
 {"Die Schwerkraft mahnt.","Der Teppich war im Weg.","Die Kante war schneller."},
 {"Nur noch ein Duell.","Zwei Stühle, ein Schreibtisch.","Fast alle sind weg."},
 {"Ralf gewinnt.","Beide Mäuse jubeln.","Der Entwickler ist durch."},
 {"Update in Arbeit.","Debugger gesucht.","Der Quelltext schweigt."},
 {"Torsten greift ein.","Der Schraubenschlüssel ist zurück.","Das Ersatzteil passt."}};
const string aside[][8]={
 {"Der Betriebsrat winkt.","Wer leert jetzt das Fach?","Porto zahlt der Chef.","Der Schreibtisch ist noch warm.","Der Stuhl dreht sich noch.","Das ging per Luftpost.","Der Kalender ist wieder frei.","Die Maus bleibt hier."},
 {"Bitte keinen Doppio.","Das merkt sogar die Stechuhr.","Die Ampel steht auf Espresso.","Wir zählen nur bis hundert.","Die Kantine liefert Kamille.","Die Uhr braucht Urlaub.","Jetzt hilft nur Atmen.","Wo ist der Feierabendknopf?"},
 {"Kein Protokoll, bitte.","Das hätte eine Mail sein können.","Dafür gibt es keine Tagesordnung.","Alle wollen das letzte Wort.","Wer hat den Raum gebucht?","Die Akustik stimmt.","Sehr konstruktiv.","Der Kaffee ist längst kalt."},
 {"Das war die praktische Prüfung.","Wer haftet für die Fliesen?","Rita holt den Mopp.","Das Formular liegt unten.","Bitte in dreifacher Ausführung.","Die Versicherung hört mit.","Die Matte kommt morgen.","War das ein Dienstweg?"},
 {"Jetzt zählt die Pause.","Wer schließt ab?","Das wird persönlich.","Ein Stempel fehlt.","Die Leitung schaut zu.","Der Kaffee reicht für einen.","Die letzte Runde geht aufs Haus.","Kein Platz für Ausreden."},
 {"Bitte gleich speichern.","Das kommt ins Handbuch.","Ausrollen am Freitag?","Das gibt einen grünen Haken.","Heute keine Nachtschicht.","Die Konsole klatscht.","Sogar der Compiler grinst.","Eigene Liga."},
 {"Bitte ein Ticket öffnen.","Neustart erst nach Feierabend.","Im Test war alles grün.","Das war Absicht.","Die Logdatei ist im Urlaub.","Einmal rückgängig bitte.","Morgen kommt der Patch.","Wer hat das freigegeben?"},
 {"Das hält bis Montag.","Klebeband ist aus.","Hoffentlich bleibt keine Schraube übrig.","Bitte die Rechnung aufheben.","Garantie bis eben.","Das Geräusch ist normal.","Die Kiste schnurrt.","Sieht fast neu aus."}};
const string dispatches[][2]={
    {"Die Nachtschicht sucht Ersatz.","Wer bekommt jetzt den Spind?"},
    {"Die Smartwatch fordert eine Gehaltserhöhung.","Das war schon der achte Espresso."},
    {"Das Sitzungsprotokoll brennt.","Die Wand hat mit abgestimmt."},
    {"Ein Fall fürs Schadensformular.","Die Kamera hat alles gesehen."},
    {"Eine Unterschrift fehlt noch.","Die Pause gibt es nur einmal."},
    {"Der Entwickler bekommt Schreibrechte.","Er hat den Sieg selbst programmiert."},
    {"Die Anwendung antwortet mit Schweigen.","Das ist eine spontane Systempause."},
    {"Hat jemand Klebeband?","Das Geräusch war vorher auch schon da."}};
string commentary(int group,int n){
    if(n>=64){int j=n%64%8;return dispatches[group][n/64-1]+" "+(j<5?string(lines[group][j]):extra[group][j-5])+" "+aside[group][n/8%8];}
    int i=n%8;return (i<5?string(lines[group][i]):extra[group][i-5])+" "+aside[group][n/8%8];
}
struct Message {string text;int priority=0,end=0,id=-1;};
std::array<Message,6> queue;
std::array<int,5> recent{-1,-1,-1,-1,-1};
int cursor=0,last=-100000,serial=0;
string caption;
int until=0;
bool first=false;
void clear(){for(auto& x:queue)x.priority=0;caption.clear();until=0;}
void reset(){clear();first=false;last=-100000;}
void add(string text,int priority,int life,int id=-1){
    Message* dest=&queue[0];
    for(auto& q:queue){
        if(q.end<frame)q.priority=0;
        if(q.priority&&q.text==text)return;
        if(q.priority<dest->priority)dest=&q;
    }
    if(dest->priority<priority)*dest={std::move(text),priority,frame+life,id};
}
void joke(Topic topic,bool result=false){
    if(!viewOptions.value[1]||solo(opt.rule)||opt.rule==Chief||opt.rule==Teams)return;
    for(int j=0;j<5;j++){
        int n=(serial+j)%192,id=192*topic+n;
        if(std::find(recent.begin(),recent.end(),id)==recent.end()){
            add(broadcaster?sport[topic]:commentary(topic,n),result?4:1,180,id);serial=(serial+11)%192;return;
        }
    }
}
Message take(){
    Message* best=nullptr;
    for(auto& q:queue){
        if(q.end<frame)q.priority=0;
        if(q.priority==1&&frame-last<(viewOptions.value[1]==2?960:480))continue;
        if(q.priority&&(!best||best->priority<q.priority))best=&q;
    }
    if(!best)return {};
    Message m=*best;best->priority=0;
    if(m.id>=0){recent[cursor++%5]=m.id;last=frame;}
    caption=m.text;until=frame+158;return m;
}
void result(string standard){
    clear();
    if(winner>=0){
        if(viewOptions.value[1]){
            if(p[winner].k==3)add("Sehr schön! Dann können wir ja noch zwei Stunden dranhängen.",5,246);
            for(int j=0;j<4;j++)if(p[j].mode&&team(j)!=team(winner)&&p[j].k==devId)
                add("Das war kein Fehler. Das war ein undokumentiertes Feature.",5,218);
        }
        if(p[winner].k==devId)joke(Win,true);
        else for(int k:{devId,1})for(int i=0;i<4;i++)if(i!=winner&&p[i].mode&&p[i].k==k)
            joke(k==devId?Bug:Restart,true);
    }
    add(standard,3,200);
}
}
namespace council {
const char* messages[]={"Applaus!","Kaffee für alle!","Das geht an den Betriebsrat!","Bitte schriftlich!","Zugabe!"};
struct Panel {
    int votes[4]{},action[4]{},voteAt[4]{},next[4]{},group=0,who=-1,kind=0,end=0;
} panel;
bool eligible(int i){
    return scene==Round&&i>=0&&i<4&&p[i].mode&&p[i].mode!=3&&!p[i].hp&&
        (opt.rule==Classic||opt.rule==Teams||opt.rule==Chief)&&living()>0;
}
int select(Keys k){
    return k.hit?1:k.special?2:k.jump?3:k.heavy?4:k.guard?5:k.move<0?6:k.move>0?7:0;
}
void reset(){panel={};}
}
