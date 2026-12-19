#pragma once
struct Presentation {
    int value[10]={1,1,0,1,1,1,8,7,8,1};
    bool calm()const{return value[2]!=0;}
} viewOptions;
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
        int n=(serial+j)%5,id=5*topic+n;
        if(std::find(recent.begin(),recent.end(),id)==recent.end()){
            add(broadcaster?sport[topic]:lines[topic][n],result?4:1,180,id);serial=(serial+1)%5;return;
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
