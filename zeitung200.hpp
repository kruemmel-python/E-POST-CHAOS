#pragma once
// Part of the city journal, saved atomically with the existing social graph.
namespace zeitung {
struct Profile {
    int won=0,lost=0,confidence=50,frustration=0,sessions=0,rival=0;
    int friendId=0,fear=0,ambition=0,focus=0,day=0;
};
struct Edition {
    int day=0,weather=0,output=0,budget=0,star=0,skill=0,champ=0,other=0,news=0,bonus=0;
};
struct Ledger {
    Profile staff[100]{};
    int victories[100][100]{};
    int homes=0,holdings=0,shares[6]{},champ=0,other=0,issues=0,freeze=0;
    Edition paper[14]{};
};
constexpr int sites[]={67,74,15,73,75,63,16,72,64};
constexpr const char* talents[]={"Geduld","Präzision","Kraft","Zielgenauigkeit","Ausdauer","Koordination","Reaktion","Sprung","Erholung"};
constexpr const char* items[]={"Premium-Kaffeemaschine","Mitarbeiterrestaurant","Betriebskindergarten","Ausbildungszentrum","Buslinie","Forschungszentrum","Firmenstadion","Fernsehsender","Internationaler Standort","Logistikzentrum"};
constexpr int cost[]={15000,250000,500000,750000,1500000,5000000,12000000,20000000,50000000,100000000};
constexpr const char* jokes[]={"Der Montag fällt aus","Kaffee-Inflation","Das Meeting ohne Ende","Der Drucker wird Chef","Ralf startet ein Compiler-Update","Betriebsrat für den Betriebsrat","Die Tauben übernehmen die Geschäftsführung","Das WLAN hat Urlaub","Der Praktikant wird Vorstandsvorsitzender"};
bool read(std::istream& in,Ledger& z,bool expanded=true){
    if(!(in>>z.holdings>>z.champ>>z.other>>z.issues>>z.freeze)||unsigned(z.holdings)>1023||unsigned(z.champ)>100||unsigned(z.other)>100||unsigned(z.issues)>10000001||unsigned(z.freeze)>7)return false;
    for(int& n:z.shares)if(!(in>>n)||unsigned(n)>10)return false;
    for(int i=0;i<100;i++){
        auto& p=z.staff[i];
        if(!(in>>p.won>>p.lost>>p.confidence>>p.frustration>>p.sessions>>p.rival>>p.friendId>>p.fear>>p.ambition>>p.focus>>p.day)||
            unsigned(p.won)>1000000||unsigned(p.lost)>1000000||unsigned(p.confidence)>100||unsigned(p.frustration)>100||
            unsigned(p.sessions)>10000001||unsigned(p.rival)>100||unsigned(p.friendId)>100||unsigned(p.fear)>100||
            unsigned(p.ambition)>100||unsigned(p.focus)>=9||unsigned(p.day)>10000001)return false;
    }
    if(expanded&&(!(in>>z.homes)||unsigned(z.homes)>10))return false;
    if(expanded)for(auto& row:z.victories)for(int& n:row)if(!(in>>n)||unsigned(n)>1000000)return false;
    for(auto& e:z.paper)if(!(in>>e.day>>e.weather>>e.output>>e.budget>>e.star>>e.skill>>e.champ>>e.other>>e.news>>e.bonus)||
        unsigned(e.day)>10000001||unsigned(e.weather)>3||e.output<0||unsigned(e.budget)>1000000000||unsigned(e.star)>=100||
        unsigned(e.skill)>100||unsigned(e.champ)>100||unsigned(e.other)>100||unsigned(e.news)>=9||unsigned(e.bonus)>1000000000)return false;
    return true;
}
void write(std::ostream& out,const Ledger& z){
    out<<z.holdings<<" "<<z.champ<<" "<<z.other<<" "<<z.issues<<" "<<z.freeze<<"\n";
    for(int n:z.shares)out<<n<<" ";
    out<<"\n";
    for(auto& p:z.staff)out<<p.won<<" "<<p.lost<<" "<<p.confidence<<" "<<p.frustration<<" "<<p.sessions<<" "<<p.rival<<" "<<p.friendId<<" "<<p.fear<<" "<<p.ambition<<" "<<p.focus<<" "<<p.day<<"\n";
    out<<z.homes<<"\n";
    for(auto& row:z.victories){for(int n:row)out<<n<<" ";out<<"\n";}
    for(auto& e:z.paper)out<<e.day<<" "<<e.weather<<" "<<e.output<<" "<<e.budget<<" "<<e.star<<" "<<e.skill<<" "<<e.champ<<" "<<e.other<<" "<<e.news<<" "<<e.bonus<<"\n";
}
void score(Ledger& z,int a,int b){
    z.victories[a][b]=min(1000000,z.victories[a][b]+1);
    auto& w=z.staff[a];auto& l=z.staff[b];
    w.won=min(1000000,w.won+1);l.lost=min(1000000,l.lost+1);
    w.confidence=min(100,w.confidence+4);w.frustration=max(0,w.frustration-6);
    l.confidence=max(0,l.confidence-3);l.frustration=min(100,l.frustration+8);
    l.fear=l.rival==a+1?min(100,l.fear+10):10;l.rival=a+1;
    if(w.rival==b+1)w.fear=max(0,w.fear-20);
    z.champ=a+1;z.other=b+1;
}
}
