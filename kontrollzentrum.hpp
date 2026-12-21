#pragma once
namespace campus::control {
constexpr C teal=0x5df0c5,slate=0x22334b,dim=0x9eb7cc,orange=0xff9858;
struct Tool {const char* command;const char* title;const char* help;int low=0,high=0;};
constexpr Tool tools[]={
    {"kaffee","Kaffee-Turbo","0–999 Tassen. Ab 42 läuft die eigene Figur schneller.",0,999},
    {"schwerkraft","Schweben","0 lässt deine Figur schweben. 1 bringt sie wieder auf den Boden.",0,1},
    {"alle_tanzen","Tanzpause","Die Figuren im Raum tanzen. Noch einmal drücken beendet die Pause."},
    {"chef_urlaub","Chef im Urlaub","Schickt Stefan in den Stadtpark und beendet die Jagd."},
    {"rita_wutmodus","Ritas Wutmodus","Rita kommt in deinen Raum und jagt die schmutzigen Schuhe."},
    {"ralf_bart","Ralfs Riesenbart","Wähle Ralf und eine Bartlänge zwischen 0 und 500.",0,500},
    {"zeit","Uhr stellen","Zeit als HH:MM eingeben. Die Schichtpläne werden neu berechnet.",0,1439},
    {"tempo","Zeitraffer","0 pausiert die Firmenuhr. 1–100 beschleunigt die Schicht.",0,100},
    {"wetter","Wetter","0 heiter, 1 Regen, 2 Schnee, 3 Gewitter. Sichtbar im Freien und am Fenster.",0,3},
    {"montag_entfernen","Montag überspringen","Springt vom Montag zum Dienstag. Andere Tage bleiben erhalten."},
    {"raum","Raum besuchen","Öffnet einen der 100 Orte in der Testkopie. F9 führt hierher zurück.",1,100},
    {"torsten_reparieren","Alles reparieren","Behebt alle Maschinenstörungen und meldet Torsten den Erfolg."},
    {"person","Person auswählen","1–100 oder eindeutigen Namen eingeben, etwa person rita.",1,100},
    {"folgen","Person beobachten","Die Kamera folgt dem Kollegen auch beim Raumwechsel. WASD löst die Kamera."},
    {"rufen","Kollegen rufen","Der Kollege besucht dich. Erneut drücken gibt seinen Tagesplan frei."},
    {"lob","Lob senden","Lob an den gewählten Organismus senden und seine Reaktion beobachten."},
    {"streit","Streit beginnen","Soziales Konfliktsignal an die gewählte Testkopie senden."},
    {"klaeren","Streit klären","Sendet ein klärendes Signal an denselben Gesprächspartner."},
    {"gegner","Gegner","1–100 oder einen eindeutigen Namen für das nächste Duell wählen.",1,100},
    {"arena","Kampfarena","1–100 wählt die Bühne für beide Testkämpfe.",1,100},
    {"ereignis","Chaosereignis","1–600 wählt den Effekt. Mit Chaos starten wird er im Duell ausgelöst.",1,600},
    {"duell","Duell starten","Zwei KI-Figuren kämpfen mit TATARUS-Einfluss. Esc kehrt hierher zurück."},
    {"chaos","Chaos starten","Startet das Duell und löst den gewählten Effekt nach einer Sekunde aus."},
    {"stoerung","Maschinenstörungen","Stellt 0–100 Defekte ein. Beobachte Torstens Reparaturdienst.",0,100},
    {"pause","Simulation anhalten","Pausiert Firmenuhr und neuronale Schritte in der Testkopie."},
    {"schritt","Eine Firmenminute","Bei angehaltener Uhr genau eine Minute mit 100 Entscheidungen simulieren."},
    {"protokoll","Protokoll ansehen","Zeigt Befehle, Fehler und Betriebsmeldungen. Erneut drücken wechselt zurück."},
    {"export","Messwerte exportieren","Schreibt CSV für alle Rollen und das Sitzungsprotokoll in dein Profil."},
    {"hilfe","Hilfe und Bedienung","Tippe einen Befehl, ergänze mit Tab und bestätige mit Enter. Beispiel: zeit 08:15."},
    {"reset","Test zurücksetzen","Verwirft sämtliche Teständerungen und holt eine frische Kopie. Zweimal bestätigen."}
};
static_assert(std::size(tools)==30);
const char* groups[]={"Effekte","Firmenwelt","Personal","Kampftest","Diagnose"};
struct Backup {
    firm::Ledger ledger=data;
    board::Snapshot holdings{economy::state,people::state,build160::state,board::progress};
    MoraleReport morale=moraleReport;
    Workday workforce=world;
    decltype(diary) journal=diary;
    decltype(history) news=history;
    std::array<NPC,castSize> staff{};
    int daySpeed=speed,bull=bulletins,person=actorId,drink=coffee,post=parcel,following=focus,
        path=destination,station=tourStop,stance=pose,watched=leben::watched.load();
    bool vehicle=car,walking=autoWalk,plan=map,write=writing,changed=dirty,fair=leben::competitive;
    float px=x,py=y,timer=minute,elapsed=clock,acc=worldAccumulator,next=saveAt,delay=wait,lift=travel,untilNews=bulletinAt;
    Backup(){std::copy_n(employees,castSize,staff.begin());}
    void restore(){
        economy::state=holdings.money;people::state=holdings.staff;build160::state=holdings.land;board::progress=holdings.game;
        moraleReport=morale;
        data=ledger;world=workforce;diary=journal;history=news;std::copy_n(staff.begin(),castSize,employees);
        roster::plan();
        actorId=person;coffee=drink;parcel=post;focus=following;destination=path;tourStop=station;pose=stance;
        speed=daySpeed;bulletins=bull;car=vehicle;autoWalk=walking;map=plan;dirty=changed;writing=write;
        x=px;y=py;minute=timer;clock=elapsed;worldAccumulator=acc;saveAt=next;wait=delay;travel=lift;bulletinAt=untilNews;
        dance=holiday=zeroG=beard=false;leben::competitive=fair;leben::watched=watched;
        traceCount=0;lastSample=0;
    }
};
std::unique_ptr<Backup> backup;
int origin=0,index=0,who=0,rival=1,arenaId=0,eventId=0,customRoom=0,beardLength=0,confirm=-1;

bool logging=false,showHelp=false,angry=false;
string inputLine,feedback;
std::deque<string> entries;
int logPage=0,historyIndex=0,failures=0,seenState=-999;
std::deque<string> commands;
bool warning=false;
float expiry=0;
string number(int k){return k<10?"0"+to_string(k):to_string(k);}
void logLine(string s,bool error=false){
    feedback=s;warning=error;if(error)++failures;
    entries.push_front(two(data.minutes/60)+":"+two(data.minutes%60)+(error?"   !   ":"   •   ")+s);
    if(entries.size()>100)entries.pop_back();
}
void keyboard(bool enabled){
    if(!win)return;
    if(enabled){if(!SDL_TextInputActive(win))SDL_StartTextInput(win);}else SDL_StopTextInput(win);
}
namespace monitor170 {void reset();bool shown=false;}
#include "sprachstudio180.hpp"
void openConsole(int from=0){
    if(online::inRoom()){note="Control Center nur außerhalb der Online-Tour";return;}
    if(!backup){
        monitor170::reset();origin=from;backup=std::make_unique<Backup>();
        who=world.pinned>=0?world.pinned:actorId;rival=who?0:1;customRoom=data.roomId;
        angry=false;beardLength=0;logging=showHelp=false;failures=0;seenState=-999;index=0;
        entries.clear();commands.clear();world.following=-1;
        if(!from){actorId=card.pic;x=640;y=483;car=false;}
        firm::testing=true;leben::competitive=false;leben::startTrial();
        speed=1;worldAccumulator=0;autoWalk=false;destination=-1;map=false;world.walkToX=-1;
        logLine("Testkopie wird vorbereitet. Dein Profil bleibt geschützt.");
    }
    inputLine.clear();confirm=-1;historyIndex=0;panel=56;selection=0;
    leben::watched=who;keyboard(true);
}
int ritaPhase=0,ritaA=0,ritaB=0;
std::uint64_t ritaInteractions=0;
void ritaStart(){
    if(!backup)return;
    who=5;leben::watched=who;ritaPhase=1;
}
int ritaDefense(){
    auto& m=leben::view.values[5];int guards=0;
    for(unsigned roll=0;roll<100;roll++)
        guards+=academy::protectiveResponse({float(m.caution),float(m.initiative)},roll,95,true,0,false);
    return guards;
}
void closeConsole(bool again=false){
    studio180::close();
    monitor170::reset();
    ritaPhase=0;
    if(!backup)return;
    keyboard(false);leben::endTrial();backup->restore();backup.reset();firm::testing=false;
    int target=origin;panel=origin;note="Test beendet   •   Original wieder aktiv";
    if(again){openConsole(target);logLine("Test verworfen. Neue Kopie wird geladen.");}
    else if(!target)portal::enter();
}
void refresh(){
    if(!backup||panel!=56)return;
    keyboard(true);
    if(angry&&data.dirt==0)angry=false;
    int status=leben::preview.load();
    if(leben::view.state<0&&leben::view.state!=-10)status=leben::view.state-20;
    if(seenState!=status){
        if(status==2)logLine("Testkopie aktiv. Wähle eine Aktion oder tippe einen Befehl.");
        if(status<0)logLine("TATARUS nicht bereit. Modul und Profilzugriff prüfen ("+to_string(leben::view.state)+").",true);
        seenState=status;
    }
    if(ritaPhase&&status<0){closeConsole();return;}
    if(ritaPhase&&status==2){
        const auto& m=leben::view.values[5];
        if(ritaPhase==1&&m.steps){ritaA=ritaDefense();ritaPhase=2;}
        if(ritaPhase==3&&m.interactions>ritaInteractions&&m.lastSignal==epclife::Dispute){
            ritaB=ritaDefense();ritaPhase=4;
        }
    }
    if(confirm>=0&&t>expiry)confirm=-1;
}
bool ready(){return backup&&leben::preview==2&&leben::view.state>=0&&leben::view.state!=3&&!online::inRoom();}
void goCampus(int j,bool follow=false){
    keyboard(false);panel=36;autoWalk=map=false;destination=-1;world.following=follow?who:-1;
    if(follow&&who==actorId)actorId=(who+1)%castSize;
    room(j);x=634;y=486;world.walkToX=-1;
    if(follow){pinPerson(who);x=clamp(employees[who].u-103,100.f,1170.f);y=employees[who].v;}
    note="Testkopie   •   F9 zurück zum Control Center";
}
string statusText(){
    string s;
    auto add=[&](string a){if(!s.empty())s+="  •  ";s+=a;};
    if(coffee>=42)add("Turbo");
    if(zeroG)add("Schweben");
    if(dance)add("Tanz");
    if(holiday)add("Chef frei");
    if(angry)add("Rita");
    if(beard)add("Bart "+to_string(beardLength));
    if(world.forced>=0)add("Besuch");
    if(!speed||leben::freezeTrial)add("Pause");else if(speed>1)add(to_string(speed)+"×");
    return s.empty()?"Keine Effekte":s;
}
int current(int id){
    switch(id){
    case 0:return coffee;case 1:return !zeroG;case 2:return dance;case 3:return holiday;case 4:return angry;
    case 5:return beardLength;case 6:return data.minutes;case 7:return speed;case 8:return data.weather;
    case 10:return customRoom+1;case 12:return who+1;case 14:return world.forced==who;
    case 18:return rival+1;case 19:return arenaId+1;case 20:return eventId+1;case 23:return data.faults;
    case 24:return leben::freezeTrial;case 26:return logging;case 28:return showHelp;default:return 0;}
}
string valueLabel(int i){
    int v=current(i);
    switch(i){
    case 0:return coffee>=42?to_string(v)+" • AN":"AUS";
    case 1:return zeroG?"AN":"AUS";
    case 2:case 3:case 4:case 14:case 24:case 26:case 28:return v?"AN":"AUS";
    case 5:return beard?to_string(beardLength):"AUS";
    case 6:return two(v/60)+":"+two(v%60);
    case 7:return to_string(speed)+"×";
    case 8:return weatherNames[data.weather];
    case 10:return names[customRoom];
    case 12:return roles[who].name;
    case 18:return roles[rival].name;
    case 19:return stages[arenaId];
    case 20:return to_string(v)+" "+events[eventId];
    case 23:return to_string(v);
    default:return "Starten";}
}
void replan(){
    for(int k=0;k<castSize;k++){world.crew[k].next=0;planShift(k);}
}
void exportFiles(){
    if(saveFile.empty()){logLine("Profilordner fehlt.",true);return;}
    auto dir=saveFile.parent_path();
    std::ofstream file(dir/"KR-Messwerte.csv"),log(dir/"KR-Protokoll.txt");
    file<<"id,room,target,duty,need,steps,pulse,respiration,oxygen,stress,initiative,caution,forecast,spikes,synapses,contacts\n";
    for(int k=0;k<castSize;k++){
        auto& m=leben::view.values[k];auto& c=world.crew[k];
        file<<k+1<<","<<employees[k].room+1<<","<<c.aim+1<<","<<c.task<<","<<employees[k].need<<","<<m.steps<<","<<m.pulse<<","<<m.respiration<<","<<m.oxygen<<","<<m.distress<<","<<m.initiative<<","<<m.caution<<","<<m.forecast<<","<<m.spikes<<","<<m.synapses<<","<<m.interactions<<"\n";
    }
    for(auto i=entries.rbegin();i!=entries.rend();++i)log<<*i<<"\n";
    std::ofstream company(dir/"KR-Konzern.csv");
    company<<"day,minutes,cash,debt,arrears,morale,stock,shipments,strategy,pressure,contracts,sites,staff,rank,trust,skill\n";
    for(int k=0;k<100;k++){
        auto& e=economy::state;auto& p=people::state.staff[k];
        company<<data.elapsedDays<<","<<data.minutes<<","<<data.budget<<","<<e.debt<<","<<e.arrears<<","<<data.morale<<","<<data.stock<<","<<data.output<<","<<e.strategy<<","<<people::state.pressure<<","<<e.wins<<","<<std::popcount(unsigned(e.sites))<<","<<k+1<<","<<p.rank<<","<<p.trust<<","<<p.skill<<"\n";
    }
    company.close();log.close();file.close();
    if(log&&file&&company)logLine("KR-Messwerte.csv, KR-Konzern.csv und KR-Protokoll.txt gespeichert.");
    else logLine("Export fehlgeschlagen. Prüfe den Profilordner.",true);
}
void execute(int id,int value=-1){
    if(!backup||online::inRoom()||unsigned(id)>=std::size(tools))return;
    if(id==29){
        if(confirm==id&&t<=expiry){closeConsole(true);return;}
        confirm=id;expiry=t+6;logLine("Alle Teständerungen verwerfen? Innerhalb von 6 Sekunden erneut bestätigen.");return;
    }
    confirm=-1;index=id;
    if(id==26){logPage=0;logging=!logging;showHelp=false;return;}
    if(id==28){showHelp=!showHelp;logging=false;return;}
    if(!ready()){logLine("Bitte die Testkopie abwarten. Bei einem Fehler siehe Diagnose.",true);return;}
    const auto& tool=tools[id];
    if(value!=-1&&(value<tool.low||value>tool.high)){logLine("Erlaubt sind "+to_string(tool.low)+" bis "+to_string(tool.high)+".",true);return;}
    int v=value<0?current(id):value;
    if(id>=15&&id<=17&&leben::freezeTrial){logLine("Simulation zuerst fortsetzen.",true);return;}
    switch(id){
    case 0:coffee=value<0?(coffee>=42?0:999):v;if(coffee)data.stock=100;break;
    case 1:zeroG=value<0?!zeroG:!v;break;
    case 2:dance=!dance;break;
    case 3:holiday=!holiday;if(holiday)employees[3].room=90;replan();break;
    case 4:angry=!angry;data.dirt=angry?100:0;if(angry){if(actorId==5)actorId=0;employees[5].room=data.roomId;}replan();break;
    case 5:beardLength=value<0?(beard?0:500):v;beard=beardLength>0;if(beard)actorId=devId;break;
    case 6:data.minutes=value<0?(v+60)%1440:v;replan();break;
    case 7:speed=value<0?(speed==1?10:speed==10?60:speed==60?100:speed==100?0:1):v;break;
    case 8:data.weather=value<0?(v+1)%4:v;break;
    case 9:if(data.elapsedDays%7==0){++data.elapsedDays;replan();}else{logLine("Heute ist bereits "+string(weekNames[data.elapsedDays%7])+".");return;}break;
    case 10:customRoom=v-1;goCampus(customRoom);break;
    case 11:data.faults=0;++data.repairs;leben::signal(1,epclife::Success,-1,1);break;
    case 12:who=v-1;leben::watched=who;world.pinned=who;break;
    case 13:goCampus(employees[who].room,true);break;
    case 14:world.forced=world.forced==who?-1:who;if(world.forced>=0){employees[who].room=data.roomId;if(actorId==who)actorId=(who+1)%castSize;}replan();break;
    case 15:case 16:case 17:{
        int other=who==devId?0:devId;
        leben::signal(who,id==15?epclife::Praise:id==16?epclife::Dispute:epclife::Clarify,other,employees[who].room);
        if(id==16)data.enemies[who]=other+1;
        else if(data.enemies[who]==other+1)data.enemies[who]=0;
        break;}
    case 18:rival=v-1;break;
    case 19:arenaId=v-1;break;
    case 20:eventId=v-1;break;
    case 21:case 22:
        if(who==rival){logLine("Bitte zwei verschiedene Personen wählen.",true);return;}
        if(leben::freezeTrial){logLine("Simulation vor dem Kampf fortsetzen.",true);return;}
        keyboard(false);broadcast::duel(56,who,rival,true,arenaId,LivingArena);
        opt.chaos=id==22;if(opt.chaos){opt.eventPick=eventId;nextEvent=60;}
        logLine(roles[who].name+" gegen "+roles[rival].name+"   /   "+stages[arenaId]);return;
    case 23:data.faults=value<0?(v+1)%101:v;replan();break;
    case 24:leben::freezeTrial=!leben::freezeTrial;break;
    case 25:
        if(speed&&!leben::freezeTrial){logLine("Zuerst Pause einschalten oder Tempo 0 wählen.",true);return;}
        elapse();break;
    case 27:exportFiles();return;
    }
    string detail=valueLabel(id);
    if(id==9||id==25)detail=timeText();
    if(id==11)detail="0 Defekte";
    if(id==13||(id>=15&&id<=17))detail=roles[who].name;
    logLine(string(tool.title)+"   /   "+detail);
}
string lower(string s){
    for(auto [key,value]:{std::pair{"ä","ae"},{"Ä","ae"},{"ö","oe"},{"Ö","oe"},{"ü","ue"},{"Ü","ue"},{"ß","ss"}}){
        for(size_t p=s.find(key);p!=string::npos;p=s.find(key,p+2))s.replace(p,2,value);
    }
    for(auto& c:s)if(c>='A'&&c<='Z')c+='a'-'A';
    return s;
}
int parse(string s){
    if(s.empty()||s.size()>5)return -1;
    int n=0;for(char c:s){if(c<'0'||c>'9')return -1;n=n*10+c-'0';}return n;
}
vector<int> matches(){
    vector<int> out;auto first=inputLine.substr(0,inputLine.find(' '));
    for(int i=0;i<30;i++)if(string(tools[i].command).starts_with(first))out.push_back(i);
    return out;
}
void suggest(){
    auto items=matches();
    if(!items.empty()&&std::find(items.begin(),items.end(),index)==items.end())index=items.front();
}
void type(string s){
    if(monitor170::shown||studio180::shown)return;
    if(panel!=56||!backup)return;
    for(char c:lower(s))if(inputLine.size()<48&&((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'||c==':'||(c==' '&&!inputLine.empty()&&inputLine.back()!=' ')))inputLine+=c;
    historyIndex=0;suggest();
}
void submit(){
    string line=inputLine;
    while(!line.empty()&&line.back()==' ')line.pop_back();
    if(line.empty()){execute(index);return;}
    auto space=line.find(' ');string name=line.substr(0,space),arg=space==string::npos?"":line.substr(space+1);
    int id=-1;for(int i=0;i<30;i++)if(name==tools[i].command)id=i;
    if(id<0){logLine("Unbekannter Befehl. Mit Tab ergänzen oder hilfe aufrufen.",true);return;}
    int v=-1;
    if(!arg.empty()){
        if(!tools[id].high){logLine("Dieser Befehl braucht keinen Wert.",true);return;}
        v=parse(arg);
        if(id==6&&arg.find(':')!=string::npos){
            auto pos=arg.find(':');int h=parse(arg.substr(0,pos)),m=parse(arg.substr(pos+1));
            if(h>=0&&h<24&&m>=0&&m<60&&pos+3==arg.size()&&pos<=2)v=h*60+m;
        }
        if((id==12||id==18)&&v<0){
            for(int i=0;i<castSize;++i)if(lower(roles[i].name).starts_with(arg)){
                if(v>=0){logLine("Mehrere Treffer. Gib die Personalnummer ein.",true);return;}
                v=i+1;
            }
        }
        if(v<tools[id].low||v>tools[id].high){logLine(string("Ungültige Eingabe. ")+tools[id].help,true);return;}
    }
    inputLine.clear();historyIndex=0;commands.push_front(line);if(commands.size()>40)commands.pop_back();
    execute(id,v);
}
void adjust(int id,int delta){
    auto& a=tools[id];
    if(!a.high){execute(id);return;}
    int step=id==6?15:id==0?42:id==5?50:1;
    int n=a.high-a.low+1;
    int v=a.low+(current(id)-a.low+delta*step+n)%n;
    if(id==10){customRoom=v-1;index=id;return;}
    execute(id,v);
}
#include "monitor170.hpp"
void key(SDL_Keycode k,int h,int v){
    if(!ritaPhase&&!monitor170::shown&&(studio180::shown||k==SDLK_F4)){studio180::key(k,h,v);return;}
    if(!ritaPhase&&(monitor170::shown||k==SDLK_F3)){monitor170::key(k,h,v);return;}
    if(ritaPhase){
        if(k==SDLK_ESCAPE||k==SDLK_BACKSPACE){closeConsole();return;}
        if(k==SDLK_RETURN||k==SDLK_SPACE){
            if(ritaPhase==4){closeConsole();return;}
            if(ritaPhase==2&&ready()){
                ritaInteractions=leben::view.values[5].interactions;
                execute(16);ritaPhase=3;
            }
        }
        return;
    }
    if(k==SDLK_ESCAPE){
        if(!inputLine.empty()){inputLine.clear();confirm=-1;return;}
        if(logging||showHelp){logging=showHelp=false;return;}
        closeConsole();return;
    }
    if(k==SDLK_F9){if(ready())goCampus(data.roomId);return;}
    if(k==SDLK_F1){execute(28);return;}
    if(k==SDLK_BACKSPACE){if(!inputLine.empty())inputLine.pop_back();suggest();return;}
    if(k==SDLK_DELETE){inputLine.clear();return;}
    if(k==SDLK_RETURN||k==SDLK_KP_ENTER){submit();return;}
    if(k==SDLK_PAGEUP||k==SDLK_PAGEDOWN){
        if(logging){logPage=clamp(logPage+(k==SDLK_PAGEUP?-1:1),0,max(0,int(entries.size())-1)/7);return;}
        adjust(12,k==SDLK_PAGEUP?-1:1);return;
    }
    if(k==SDLK_TAB&&!inputLine.empty()){
        auto options=matches();
        if(options.empty()){logLine("Kein passender Befehl.",true);return;}
        suggest();inputLine=tools[index].command;if(tools[index].high)inputLine+=" ";return;
    }
    if(v&&!commands.empty()&&win&&(SDL_GetModState()&SDL_KMOD_CTRL)){
        historyIndex=clamp(historyIndex-v,0,int(commands.size()));
        inputLine=historyIndex?commands[historyIndex-1]:"";suggest();return;
    }
    if(v&&!inputLine.empty()){
        auto options=matches();
        if(!options.empty()){
            auto it=std::find(options.begin(),options.end(),index);
            int n=int(options.size());index=options[(int(it-options.begin())+n+v)%n];return;
        }
        return;
    }
    if(v)index=index/6*6+(index%6+6+v)%6;
    if(h)adjust(index,h);
    if(k==SDLK_TAB){index=(index+6)%30;logging=showHelp=false;}
}
void click(float u,float v){
    if(studio180::shown){studio180::click(u,v);return;}
    if(monitor170::shown){monitor170::click(u,v);return;}
    if(!ritaPhase&&u>=650&&u<772&&v>=15&&v<60){key(SDLK_F3,0,0);return;}
    if(!ritaPhase&&u>=774&&u<908&&v>=15&&v<60){key(SDLK_F4,0,0);return;}
    if(ritaPhase){key(v<100?SDLK_ESCAPE:SDLK_RETURN,0,0);return;}
    if(v<81&&u>=1040){closeConsole();return;}
    if(v<81&&u>=910&&ready()){goCampus(data.roomId);return;}
    if(v>=88&&v<135&&u>=37&&u<1242){
        index=6*int((u-37)/241);logging=showHelp=false;inputLine.clear();return;
    }
    if(v>=145&&v<493&&u>=37&&u<=766){
        int id=index/6*6+int((v-145)/58);index=id;inputLine.clear();
        if(u>=655){execute(id);return;}
        if(tools[id].high&&(u>=596||(u>=336&&u<393))){adjust(id,u>=596?1:-1);return;}
        return;
    }
    if(v>=500&&v<555&&u>=37&&u<766){inputLine=tools[index].command;if(tools[index].high)inputLine+=" ";return;}
    if(u>=783&&u<=1244&&v>=145&&v<205){
        if(logging)logPage=clamp(logPage+(u<1010?-1:1),0,max(0,int(entries.size())-1)/7);
        else if(showHelp)showHelp=false;
        else adjust(12,u<1010?-1:1);
        return;
    }
    if(u>=783&&u<=1244&&v>=495&&v<557){execute(logging?26:showHelp?28:13);return;}
    if(v>=570&&v<627){
        if(u>=1070)submit();
        else if(u>=875)key(SDLK_TAB,0,0);
        else keyboard(true);
    }
    if(v>=637&&u>=1037)execute(29);
}
void draw(){
    if(studio180::shown){studio180::draw();return;}
    if(monitor170::shown){monitor170::draw();return;}
    auto text=[](string s,int x,int y,int z=18,C c=milk,int w=1120){label(s,x,y,z,c,1,0,w);};
    auto button=[&](int x,int y,int w,int h,string s,C c,C color){
        box(x,y,w,h,c);text(s,x+w/2,y+h/2,18,color,w-10);
    };
    box(0,0,1280,720,0x10182a);box(0,0,1280,75,0x182940);
    stripe(41,15,62,43,gold,7);text("KR",72,37,29,ink);
    text("Developer Control Center 2.0",263,37,25,milk,308);
    button(650,16,122,42,"F3  Monitor",gold,ink);
    button(774,16,134,42,"F4  Sprachen",gold,ink);
    text(ready()?"TESTKOPIE   /   "+timeText():leben::preview<0?"DIENST OFFLINE":"KOPIERE ORGANISMEN …",515,37,16,ready()?teal:orange,240);
    button(910,16,120,42,"F9  Campus",ready()?teal:dim,ink);
    button(1044,16,198,42,"Esc   Verlassen",0xab3746,milk);
    for(int i=0;i<5;i++)button(37+i*241,88,235,44,groups[i],i==index/6?gold:slate,i==index/6?ink:milk);
    for(int row=0;row<6;row++){
        int id=index/6*6+row,y=145+row*58;auto a=tools[id];bool hot=id==index;
        box(37,y,728,52,hot?0x344c6c:slate);
        if(hot)box(37,y,6,52,gold);
        text(a.title,192,y+26,20,hot?gold:milk,280);
        if(a.high){
            button(341,y+8,45,36,"−",ink,milk);button(599,y+8,45,36,"+",ink,milk);
        }
        string state=valueLabel(id);bool toggle=state=="AN"||state=="AUS";
        text(state=="Starten"?"":state,493,y+26,17,state=="AUS"?dim:teal,204);
        button(657,y+8,97,36,confirm==id?"Sicher?":toggle?(state=="AN"?"Aus":"Ein"):id==26?"Log":id==28?"Hilfe":"Start",id==29?0xb93243:hot?gold:0x42617d,hot&&id!=29?ink:milk);
    }
    box(37,499,728,56,0x182940);
    text(tools[index].help,401,517,17,milk,702);
    text(string("› ")+tools[index].command+"    •    Anklicken zum Eingeben",401,540,15,teal,696);
    box(785,145,457,410,slate);
    if(logging||showHelp){
        text(logging?"‹   Protokoll "+to_string(logPage+1)+"   •   "+to_string(failures)+" Fehler   ›":"So funktioniert die Testkopie",1013,173,20,gold,420);
        const char* hints[]={"Alle Aktionen gelten nur hier und auf dem Testcampus.","← → Wert ändern    •    ↑ ↓ Aktion wählen","Tab wechselt die Gruppe oder ergänzt deine Eingabe.","Bild ↑ / ↓ wechselt die Person oder die Logseite.","Tippe person rita, danach folgen.","F9 wechselt zwischen Campus und Control Center.","Esc verwirft den Test. Exportdateien bleiben erhalten."};
        for(int i=0;i<7;i++){
            int n=logPage*7+i;string line=showHelp?hints[i]:n<int(entries.size())?entries[n]:"";
            text(line,1013,219+39*i,17,line.find(" ! ")==string::npos?milk:orange,429);
        }
        button(801,500,425,42,"Zurück zu den Livewerten",0x35546a,milk);
    }else{
        auto& m=leben::view.values[who];auto& self=employees[who];
        text("‹   "+number(who+1)+"     "+roles[who].name+"   ›",1013,173,23,gold,416);
        actor(who,877,317,1.05f,1,.4f,0,0);
        text(names[self.room],1091,221,19,milk,266);
        text(duty(who),1091,248,17,teal,266);
        text("Puls "+unit(m.pulse)+"    /    O₂ "+unit(m.oxygen*100)+" %",1091,279,17,milk,270);
        text(to_string(m.steps)+" Schritte   •   "+to_string(m.interactions)+" Kontakte",1091,307,15,dim,270);
        box(803,337,421,49,ink);int samples=min(traceCount,80);
        for(int i=1;i<samples;++i){
            auto point=[&](int p){return 380.f-clamp((trace[who][(traceCount-samples+p)%80]-25)*.48f,0.f,39.f);};
            line(807+(i-1)*5.18f,point(i-1),807+i*5.18f,point(i),2,teal);
        }
        text("Initiative "+unit(m.initiative*100)+" %     /     Vorsicht "+unit(m.caution*100)+" %",1013,404,17,milk,410);
        int active=0,local=0;for(int k=0;k<castSize;k++){active+=leben::view.values[k].steps!=0;local+=employees[k].room==data.roomId;}
        text("TATARUS   "+to_string(active)+"/100   •   "+unit(leben::view.spent," ms")+"   •   "+to_string(local)+" vor Ort",1013,434,17,teal,418);
        text("Briefe "+to_string(data.output)+"   /   Moral "+to_string(data.morale)+" %   /   Störungen "+to_string(data.faults),1013,466,16,dim,423);
        button(801,500,425,42,"Auf dem Campus folgen",teal,ink);
    }
    box(37,571,826,53,0x080f20);box(37,621,826,3,teal);
    auto options=matches();
    string hint=inputLine.empty()?"Befehl eingeben   •   z. B. zeit 08:15":inputLine+" _";
    text("›   "+hint,442,597,21,inputLine.empty()?dim:milk,787);
    button(875,571,183,53,"Tab   Ergänzen",slate,milk);
    button(1070,571,172,53,"Enter   Start",gold,ink);
    string matchesLine;
    if(!inputLine.empty()){
        for(int id:options){if(matchesLine.size()>76)break;matchesLine+=string(id==index?"› ":"")+tools[id].command+"    ";}
    }
    text(feedback,531,648,18,warning?orange:milk,979);
    text(matchesLine.empty()?"F1 Hilfe    /    "+statusText()+"    /    Esc verwirft die Testkopie":matchesLine,531,683,16,teal,983);
    button(1043,643,198,48,confirm==29?"Wirklich zurücksetzen?":"Zurücksetzen",0x8c3649,milk);
    if(ritaPhase){
        box(80,115,1120,505,ink);
        text("Rita   /   Testkopie",640,169,32,teal,990);
        text("Ein Angriff aus 95 Pixeln Entfernung. Wie oft wählt Rita zusätzliche Deckung?",640,237,22,milk,1010);
        text(ritaPhase==1?"Testkopie wird geladen …":"Vor dem Streit   "+to_string(ritaA)+" von 100 KI-Werten",640,308,25,gold,995);
        if(ritaPhase>=3)text(ritaPhase==3?"Rita verarbeitet den Streit …":"Nach dem Streit   "+to_string(ritaB)+" von 100 KI-Werten",640,369,25,teal,995);
        text("Gleiche Situation, alle 100 Zufallswerte. Eine einzelne Aktion kann anders ausfallen.",640,446,19,milk,1030);
        text(ritaPhase==2?"Enter   Streit auslösen    /    Esc   Überspringen":ritaPhase==4?"Enter   Test beenden":"Esc   Überspringen",640,549,22,gold,960);
    }
}
}
