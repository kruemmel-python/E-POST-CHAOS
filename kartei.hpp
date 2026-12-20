#pragma once
namespace hub {
namespace fs=std::filesystem;
fs::path home;
int profile=0,panel=0,selection=0;
string note,draft;
bool editing=false;
const string ranks[]={"Praktikant","Azubi","Auszubildender","Aushilfe","Mitarbeiter","Sachbearbeiter","Fachkraft","Vorarbeiter","Schichtleiter","Teamleiter","Abteilungsleiter","Bereichsleiter","Geschäftsführer","Vorstandsvorsitzender","Chaos-Legende","Firmenlegende","Gott des Feierabends"};
const string songs[]={"Feierabend oder Eskalation","Kaffee vor der Arbeit","Papierstau","Die letzte Schicht","Serverraum 404","Tarifverhandlung","TATARUS","Freitag 15:59","Der Geschäftsführer","Endlich Wochenende",
    "Kantinenfunk","Rolltor-Rave","Sommerfest","Aktenstaub","Pausenstreik","Kabelsalat","Lieferblues","Rutschpartie","Schneeschicht","Luftpost",
    "Fehler 0815","Nachtschalter","Firmenhymne","Verlorenes Päckchen","König der Rampe",
    "Luftfracht",
    "Tauchgang im Rack",
    "Haute Cuisine",
    "Hoch hinaus",
    "Beinpresse",
    "Mitbestimmung",
    "Zimt und Zunder",
    "Compiler of Chaos – The Developer Awakens",
    "TATARUS • Resonanz",
    "Rasterfahndung",
    "Sturm an Deck",
    "Ersatzverkehr",
    "Fahrstuhlmusik",
    "Labor Null",
    "Sternenhimmel",
    "Ruhestörung",
    "Reklamation",
    "Sprint zum Tor",
    "Abseits im Lager",
    "Büroderby",
    "Finale am Freitag",
    "MYCELIA",
    "AURELIS",
    "Feiertagsdienst",
    "Rollende Räder",
    "Nachzahlung",
    "Wiederaufbau",
    "Druckreif",
    "Siegerehrung",
    "Knapp daneben",
    "Morgengrauen",
    "Sondersendung",
    "Pokalnacht",
    "Großversammlung",
    "Weihnachtsfrieden",
    "Compiler of Destiny",
    "No Coffee No Peace",
    "The Last Mop",
    "Overtime Apocalypse",
    "Return to Sender",
    "Nightshift Protocol",
    "Error 404 – Reality Not Found",
    "TATARUS Awakening",
    "Friday 15:59",
    "The Developer Never Sleeps",
    "Postal Thunder",
    "Feierabend für immer",
    "Boarding Group Z",
    "Werkstor 7",
    "Underground Express",
    "Kassensturz",
    "Doppelter Mausklick",
    "Lunar Mail",
    "Hot Swap",
    "Zimmer 502",
    "Klingelpost",
    "Auf hoher See",
    "Gleiswechsel",
    "Deep Shift",
    "Looping mit Porto",
    "Das letzte Exponat",
    "Kernspaltung",
    "Einspruch!",
    "Brief ohne Absender",
    "Neon über der Kantine",
    "Toner Noir",
    "Lichter der Nachtschicht",
    "Rückruf in C",
    "Rasender Hausmeister",
    "Kein Netz",
    "Der letzte Bus",
    "Widerspruch in Moll",
    "Funkstille",
    "Mitternachtskurier",
    "Nachtzulage",
    "Montagmorgen",
    "Rita hat gewischt",
    "Klaus dreht durch",
    "Torstens Werkzeugkasten",
    "Der letzte Druckauftrag",
    "Developer Theme",
    "TATARUS im Takt",
    "Chat-Bert übernimmt",
    "Betriebsrat schlägt zurück",
    "Die Kantine brennt",
    "Dark Ralf",
    "Fünf vor Feierabend",
    "Party am Werkstor",
    "Abspann im Regen",
    "Parallelpost",
    "Kalte Pizza im Labor",
    "Lichter von Leipzig",
    "Freier Fall",
    "Rohrpost-Express",
    "Ein letzter Build",
    "Ausstempeln!", "Milchschaum auf Parkett", "Verdeckte Zustellung", "Mehrfachstecker", "Gelb blinkt leer", "Die letzte Frikadelle", "Fach ohne Boden", "Wachwechsel", "Blinker links", "Vier Schläger", "Netto vom Brutto", "Treppe nach oben", "Zwischen den Stapeln", "Hotline in Moll", "Noch ein Morgen", "Alle raus", "Synapsenfeuer", "Zwei Mäuse im Takt", "Hundert Startnummern", "Der letzte Brief", "Klaus vor Sonnenaufgang", "U-Bahn ins Labor", "Ritas Regenwalzer", "Die Nachtlinie", "Nebenwirkung", "Zwillingsfirma", "Abseits im Büro", "Die Stadtuhr", "Dienstag um drei", "Abspann am Fluss"};
static_assert(std::size(songs)==150);
enum Metric {XP,Wins,Losses,KO,Coffee,Crates,Hits,Goods,Games,Clean,Short,Long,Perfect,Crash,Support,Debug,Coding,Party,Oops,Printer,Falls,Meeting,Recover,Overtime,Champ,Final,Online,Team,Shift,Raise,Count};
struct Card {
    string name="Neue Fachkraft";
    int pic=0,title=0;
    int a[Count]{},played[castSize]{},won[castSize]{},outs[castSize]{},rivals[castSize]{},visits[arenaCount]{},jobs[RuleCount]{},chart[castSize]{};
    int last=0,place=0,hero=0,top=-1,score=0,month=0,leader[castSize]{};
    template<class F> void fields(F fn){
        for(int& v:a)fn(v);
        for(auto row:{played,won,outs,rivals,chart,leader})for(int j=0;j<castSize;j++)fn(row[j]);
        for(int& v:visits)fn(v);
        for(int& v:jobs)fn(v);
    }
} card;
constexpr int thresholds[]={0,750,1050,1500,1900,2250,3000,3750,4500,4900,5250,6000,6750,7100,7500,9000,12000};
int rank(){return int(std::upper_bound(std::begin(thresholds),std::end(thresholds),card.a[XP])-thresholds)-1;}
bool immutable=false;
fs::path file(){return saveFile.parent_path()/"Ausweis.txt";}
bool save(){
    if(saveFile.empty()||immutable)return false;
    auto path=file(),tmp=path;tmp+=".tmp";
    std::ofstream out(tmp);
    out<<"EPC_CARD_6 "<<std::quoted(card.name)<<' '<<card.pic<<' '<<card.title<<' '<<card.last<<' '<<card.place<<' '<<card.hero<<' '<<card.top<<' '<<card.score<<' '<<card.month<<"\n";
    card.fields([&](int& n){out<<n<<" ";});out<<"END\n";out.close();
    if(!out)return false;
    std::error_code ec;
    auto bak=path;bak+=".bak";
    if(fs::exists(path,ec)&&!CopyFileW(path.c_str(),bak.c_str(),FALSE))return false;
    return MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
void read(){
    card={};immutable=false;
    std::error_code ec;if(!fs::exists(file(),ec))return;
    immutable=true;
    if(fs::file_size(file(),ec)>16384||ec)return;
    std::ifstream in(file());
    Card c;string h;
    if(!(in>>h>>std::quoted(c.name)>>c.pic>>c.title>>c.last>>c.place>>c.hero>>c.top>>c.score>>c.month)||(h!="EPC_CARD_1"&&h!="EPC_CARD_2"&&h!="EPC_CARD_3"&&h!="EPC_CARD_4"&&h!="EPC_CARD_5"&&h!="EPC_CARD_6")||!validName(c.name)||c.name.empty())return;
    if(c.pic<0||c.pic>=castSize||c.title<0||c.title>16||c.last<0||c.last>=RuleCount||c.place<0||c.place>=arenaCount||c.hero<0||c.hero>=castSize||c.top< -1||c.top>=castSize||c.score<0||c.score>100000||c.month<0||c.month>100000)return;
    bool ok=true;
    auto number=[&](int& n){if(!(in>>n)||n<0||n>50000000)ok=false;};
    if(h=="EPC_CARD_1"){
        constexpr int earlier[]={0,1,3,5,6,7,8,10,11,12,14};
        if(c.title>10)return;
        c.title=earlier[c.title];
        for(auto& n:c.a)number(n);
        for(auto row:{c.played,c.won,c.outs,c.rivals,c.chart,c.leader})for(int j=0;j<21;j++)number(row[j]);
        for(int j=0;j<19;j++)number(c.visits[j]);
        for(int j=0;j<19;j++)number(c.jobs[j]);
    }else if(h=="EPC_CARD_2"){
        for(auto& n:c.a)number(n);
        for(auto row:{c.played,c.won,c.outs,c.rivals,c.chart,c.leader})for(int j=0;j<33;j++)number(row[j]);
        for(int j=0;j<29;j++){number(c.visits[j]);}
        for(int j=0;j<29;j++){number(c.jobs[j]);}
    }else if(h=="EPC_CARD_3"){
        for(auto& n:c.a)number(n);
        for(auto row:{c.played,c.won,c.outs,c.rivals,c.chart,c.leader})for(int j=0;j<48;j++)number(row[j]);
        for(int j=0;j<41;j++)number(c.visits[j]);
        for(int j=0;j<44;j++)number(c.jobs[j]);
    }else if(h=="EPC_CARD_4"){
        for(auto& n:c.a)number(n);
        for(auto row:{c.played,c.won,c.outs,c.rivals,c.chart,c.leader})for(int j=0;j<64;j++)number(row[j]);
        for(int j=0;j<56;j++)number(c.visits[j]);
        for(int j=0;j<64;j++)number(c.jobs[j]);
    }else if(h=="EPC_CARD_5"){
        for(auto& n:c.a)number(n);
        for(auto row:{c.played,c.won,c.outs,c.rivals,c.chart,c.leader,c.visits,c.jobs})for(int j=0;j<80;j++)number(row[j]);
    }else c.fields(number);
    if(!ok||!(in>>h)||h!="END"||in>>h)return;
    card=c;immutable=false;
}
#include "betrieb.hpp"
struct Prize {string title,task;int have,need;bool done()const{return have>=need;}};
vector<Prize> prizes(){
    auto& a=card.a;
    vector<Prize> v{
        {"Feierabend!","Erste Schicht abschließen",a[Games],1},{"Dienst nach Vorschrift","Ohne Spezial gewinnen",a[Clean],1},
        {"Ich war das nicht!","Ohne K. o. gewinnen",a[Oops],1},{"Kaffeekönig","25 Kaffee einsammeln",a[Coffee],25},
        {"Gelber Schein","10 Niederlagen überstehen",a[Losses],10},{"Unkündbar","Über 250 % Stress überleben",a[Long],1},
        {"Überstundenverweigerer","Unter 30 Sekunden gewinnen",a[Short],1},{"IT-Support","Im Serverraum gewinnen",a[Support],1},
        {"Debug-Modus","Boss Ralf besiegen",a[Debug],1},{"Spaghetticode","Mit Ralf 10 Treffer in einer Runde",a[Coding],1},
        {"Betriebsausflug","Vier aktive Plätze",a[Party],1},{"Tarifvertrag","Ohne Stress und Sturz gewinnen",a[Perfect],1},
        {"Montagsmodell","In zehn Sekunden rausfliegen",a[Crash],1},{"Es druckt!","Den seltenen fehlerfreien Druck erleben",a[Printer],1},
        {"Inventur","30 Kisten zerlegen",a[Crates],30},{"Schichtzulage","50 K. o.",a[KO],50},
        {"Betriebsrat","Ein Teamspiel gewinnen",a[Team],1},{"Pünktlich","100 Lieferungen einsammeln",a[Goods],100},
        {"WLAN steht","Eine Online-Schicht als Host spielen",a[Online],1},{"Pokalpolitur","Turnier gewinnen",a[Champ],1},
        {"Nachtwache","10 Wellen überleben",a[Shift],10},{"Endlich frei","Operation Feierabend beenden",a[Final],1},
        {"Wir reden drüber","Drei Meetings miterleben",a[Meeting],3},{"Lohnbuchhaltung","Eine Gehaltspanne erleben",a[Raise],1},
        {"Bürosport","100 Treffer landen",a[Hits],100},{"Unbefristet","100 Schichten beenden",a[Games],100},
        {"Hintertür","100 Siege mit Ralf",card.won[devId],100}};
    for(int k=0;k<castSize;k++){
        auto n=roles[k].name;
        v.push_back({n+" im Dienst","Erste Schicht mit "+n,card.played[k],1});
        v.push_back({n+" dreht auf","Drei Siege mit "+n,card.won[k],3});
        v.push_back({n+" räumt ab","Zehn K. o. mit "+n,card.outs[k],10});
    }
    for(int k=0;k<castSize;k++){
        auto n=roles[k].name;
        v.push_back({n+" in Vollzeit","Zehn Schichten mit "+n,card.played[k],10});
        v.push_back({n+" im Höhenflug","Zehn Siege mit "+n,card.won[k],10});
        v.push_back({n+" stempelt aus","50 K. o. mit "+n,card.outs[k],50});
        v.push_back({n+" komplett","Alle vier Karten sammeln",firm::copies(k),4});
    }
    for(int i=0;i<arenaCount;i++)v.push_back({stages[i],"Zwei Einsätze an diesem Ort",card.visits[i],2});
    for(int i=0;i<RuleCount;i++)if(i!=Practice&&i!=Sandbox)v.push_back({rules[i],"Drei Schichten in diesem Modus",card.jobs[i],3});
    for(int k=0;k<castSize;k++){
        auto n=roles[k].name;
        v.push_back({n+" im Dauereinsatz","50 Schichten mit "+n,card.played[k],50});
        v.push_back({n+" unaufhaltsam","25 Siege mit "+n,card.won[k],25});
        v.push_back({n+" auf dem Cover","Beide Sonderdrucke sammeln",int(firm::data.count[firm::specialCard(k)]>0)+int(firm::data.count[firm::specialCard(k)+1]>0),2});
    }
    int total=0;for(int z:firm::data.count)total+=z>0;
    for(int z:{50,150,300})v.push_back({"Sammlung "+to_string(z),"Verschiedene Karten",total,z});
    v.push_back({"Koffein-Gott","1000 Kaffee trinken",a[Coffee],1000});
    v.push_back({"An der Zeit","Eine Stunde kämpfen",firm::data.seconds,3600});
    v.push_back({"Großschaden","Sachschaden verursachen",firm::data.invoice,50000});
    v.push_back({"Express","10 schnelle Siege",a[Short],10});
    v.push_back({"Vorbild","25 Siege ohne Spezial",a[Clean],25});
    v.push_back({"Volltreffer","Fünferkombo",firm::data.combo,5});
    v.push_back({"Firmenlegende","12.000 XP",a[XP],12000});
    for(int k=0;k<castSize;k++){
        auto n=roles[k].name;
        v.push_back({n+" im Nachtdienst","Stufe 50 erreichen",firm::data.experience[k],4900});
        v.push_back({n+" im Ruhestand","Stufe 150 erreichen",firm::data.experience[k],14900});
        v.push_back({n+" unter Beobachtung","20 Siege gegen "+n,firm::data.wins[k],20});
    }
    for(int z:{350,400,450,475,500})v.push_back({"Sammlung "+to_string(z),"Verschiedene Karten",total,z});
    for(int z:{10,25,50,100})v.push_back({"Prognose "+to_string(z),"Gewinner im Fernsehen vorhersagen",firm::data.tips,z});
    for(int z:{5,10,20,40})v.push_back({"Dienstjahre "+to_string(z),"Stunden im Ring",firm::data.seconds/3600,z});
    for(int k=0;k<castSize;k++){
        auto n=roles[k].name;
        v.push_back({n+" erzählt","Zehn Gespräche auf dem Campus",firm::data.meetings[k],10});
        v.push_back({n+" hilft aus","Fünf Gefallen auf dem Campus",firm::data.favors[k],5});
        v.push_back({n+" in der Frühschicht","20 Dienste im laufenden Betrieb",firm::data.shifts[k],20});
    }
    for(int z:{525,550,575,600,625,650,675,700,725,750,775,800})v.push_back({"Sammlung "+to_string(z),"Verschiedene Karten",total,z});
    for(int i=0;i<100;i++){
        auto n=roles[i].name;
        v.push_back({n+" in der Stadt","Schließe eine Stadtroute ab",firm::data.cityDay[i],1});
        v.push_back({n+" auf Tour","Fünf Stadtrouten abschließen",firm::data.cityDay[i],5});
        v.push_back({n+" wird Stammgast","25 Gespräche führen",firm::data.meetings[i],25});
        v.push_back({n+" ist verlässlich","100 Dienste übernehmen",firm::data.shifts[i],100});
        v.push_back({stages[i]+" • Heimspiel","Zehn Einsätze auf dieser Bühne",card.visits[i],10});
        v.push_back({n+" im Rampenlicht","Drei Siege in einem Monat",card.leader[i],3});
    }
    for(int i=1;i<=20;i++){
        int goal=i*35+800;
        v.push_back({"Sammlung "+to_string(goal),"Verschiedene Karten",total,goal});
        v.push_back({"Poststelle "+to_string(i),"Briefe im Betrieb sortieren",firm::data.output,5000*i});
    }
    return v;
}
std::deque<string> announcements;
float untilToast=0;
void toast(){
    if(announcements.empty())return;
    if(!untilToast){untilToast=t+2.7f;tone(580,940,.11f);}
    float y=81-75*clamp((untilToast-t-2.42f)*4,0.f,1.f);
    stripe(382,y,516,56,ink);star(426,y+28,21,gold);label(announcements.front(),653,y+27,20,gold,1,0,443);
    if(t>=untilToast){announcements.pop_front();untilToast=0;}
}
int counted=-1;
void finish(){
    if(scene!=Result||counted==desk::sheet.id||online::client()||!portal::enabled)return;
    counted=desk::sheet.id;
    if(testBench||course::step>=0||cpuShow||rule==Sandbox||rule==Practice||immutable||firm::modded)return;
    int i=0;
    while(i<4&&(!p[i].mode||p[i].mode==3||p[i].mode==8))i++;
    if(i==4)return;
    auto old=prizes();
    int level=rank();
    auto& a=card.a;auto s=run.stats[i];int k=p[i].k;
    bool won=winner>=0&&team(i)==team(winner);
    SYSTEMTIME now;GetLocalTime(&now);
    int month=12*now.wYear+now.wMonth;
    if(month!=card.month){card.month=month;std::fill_n(card.leader,castSize,0);}
    card.top=winner<0?-1:p[winner].k;
    if(card.top>=0){card.chart[card.top]++;card.leader[card.top]++;}
    card.last=opt.rule;card.place=stage;card.hero=k;card.score=s.kos;
    card.played[k]++;card.won[k]+=won;card.outs[k]+=s.kos;card.visits[stage]++;card.jobs[opt.rule]++;
    int participants=0;
    for(int j=0;j<4;j++)if(p[j].mode){participants++;if(enemy(i,j))card.rivals[p[j].k]++;}
    a[Games]++;a[Wins]+=won;a[Losses]+=winner>=0&&!won;a[XP]+=35+s.kos*12+won*50;
    a[Coffee]+=coffeeCups[i];a[Crates]+=shiftFX::crates;a[KO]+=s.kos;a[Falls]+=s.falls;a[Goods]+=s.goods;a[Hits]+=s.hits;
    a[Clean]+=won&&!skillsUsed[i];a[Short]+=won&&frame<1800;a[Long]+=maximumStress[i]>250&&p[i].hp>0;
    a[Perfect]+=won&&!s.falls&&!maximumStress[i]&&!p[i].stress;a[Crash]+=(firstOut[i]&&firstOut[i]<600)||(frame<600&&s.falls);
    a[Support]+=won&&(stage==2||stage==17);a[Debug]+=run.shift.boss==6&&run.passed;
    a[Coding]+=k==devId&&s.hits>=10;a[Party]+=participants==4;a[Oops]+=won&&!s.kos;
    a[Online]+=online::host();a[Team]+=rule==Teams&&won;a[Meeting]+=shiftFX::meetings;
    a[Champ]+=rule==Cup&&won&&run.shift.charge==1;a[Final]+=rule==Story&&run.passed&&run.shift.mission==9&&!run.shift.nextGen&&!run.shift.third&&!run.shift.fourth&&!run.shift.fifth&&!run.shift.sixth;
    if(rule==Night&&run.passed)a[Shift]=max(a[Shift],run.shift.wave);
    if(stage==4&&scramble(roundKey)%13==0)a[Printer]++;
    if(scramble(roundKey+42)%47==0){a[Raise]++;announcements.push_back("Gehalt +50 % … Buchung storniert!");}
    firm::award(i,won,announcements);
    if(!save()){announcements.push_back("Ausweis konnte nicht gespeichert werden");return;}
    if(level<rank())announcements.push_back("Befördert  /  "+ranks[rank()]);
    auto list=prizes();
    for(size_t j=0;j<list.size();j++)if(!old[j].done()&&list[j].done())announcements.push_back(list[j].title);
}
}
