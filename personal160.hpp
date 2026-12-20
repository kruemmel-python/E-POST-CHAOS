#pragma once
namespace people {
struct Log { int day=-1,minute=0,what=0,who=0; };
struct Person {
    int rank=0,skill=0,trust=55,cash=0,bonus=0,leave=0,dept=-1,mentor=-1;
    int fired=0,shift=-1,property=0,hobby=-1,wish=0,request=0,coachDay=-1;
    int last=-1,stamp=0;
    Log diary[6]{};
};
struct State {
    Person staff[100]{};
    int selected=0,pressure=0,ignored=0,days=0,loyal=0,accidents=0,monday=0;
    int warned=0,repairs=0,lastFault=-1,best=-1,automatic=0,balance=-1,started=-1;
    unsigned medals=0;
    Log news[16]{};
    int latest=-1;
} state;
const char* titles[]={"Praktikant","Aushilfe","Mitarbeiter","Fachkraft","Spezialist","Teamleitung","Abteilungsleitung","Bereichsleitung","Geschäftsführung","Vorstand","Firmenlegende"};
const char* interests[]={"Lektüre","Sport","Urlaub","Wohnung","Möbel","Auto","Konzert","Geschenke","Brezeln","Kurs"};
constexpr int price[]={25,30,450,3000,350,4800,60,55,5,120};
constexpr int places[]={54,70,28,61,57,47,92,53,52,80};
const char* moments[]={"half mir","stritt mit mir","Beförderung","Fortbildung","Lohnerhöhung","Urlaub","Versetzung","Mentor","Prämie","Entlassung","Wiedereinstellung","Gespräch","Schichtwechsel","Monatspreis","Gehaltswunsch","Versetzungswunsch","Urlaubswunsch","Projekt gestartet","vermittelt","Teamtag"};
const char* incidents[]={
    "Kaffee leer. Tassen werden vermisst.",
    "Störmeldung auf Endlospapier.",
    "Gewitter. Der Blitz hat Vorfahrt.",
    "Schnee blockiert die Rampe.",
    "Regen im Pausenbrot.",
    "Nachtschicht hört den Kopierer schnarchen.",
    "Montag beantragt Verlängerung.",
    "Wochenende ohne Wochenende.",
    "Der Betriebsrat tagt im Aufzug.",
    "Kaffee teurer als Suppe.",
    "Die Pause passt auf einen Bierdeckel.",
    "Der Lohnzettel weint.",
    "Die Portokasse hustet.",
    "Millionen auf der hohen Kante.",
    "Der Briefberg bekommt ein Gipfelkreuz.",
    "Der Poststrom versiegt.",
    "Roboter fordert Teilzeit.",
    "Labor entdeckt den Feierabend.",
    "Kantine testet Wackelpudding.",
    "Das Team ruft nach Zugabe.",
    "Lob für Teamarbeit.",
    "Streit um den letzten Keks.",
    "Der Praktikant entdeckt Excel.",
    "Führungskraft entdeckt Arbeit.",
    "Pausenbedarf am Anschlag.",
    "Die Stechuhr will mitreden."};
const char* reactions[]={"Pause!","Kaffee geteilt","Sparidee","Erfindergeist","Hut ab","Reparaturkurs","Dienst nach Vorschrift","Nervenkostüm dünn","Fonds gegründet","Tarifdebatte"};
static_assert(std::size(incidents)*std::size(reactions)==260);
string render(Log e){
    if(e.day<0)return "Noch kein Eintrag";
    string s="T"+to_string(e.day)+" "+two(e.minute/60)+":"+two(e.minute%60)+" ";
    int n=e.what;
    if(n>=100&&n<360)return s+incidents[(n-100)/10]+" "+reactions[n%10];
    if(n>=30&&n<40)return s+"Gekauft: "+interests[n-30];
    if(n<0||n>=20)return s+"–";
    if(n<2||n==18)return s+roles[clamp(e.who,0,99)].name+" "+moments[n];
    if(n==7)return s+"Mentor: "+roles[clamp(e.who,0,99)].name;
    return s+moments[n];
}
void remember(int k,int what,int who=0,bool publish=false){
    auto& p=state.staff[k];
    p.last=(p.last+1)%6;
    p.diary[p.last]={data.elapsedDays,data.minutes,what,who};
    if(publish){
        state.latest=(state.latest+1)%16;
        state.news[state.latest]={data.elapsedDays,data.minutes,what,k};
    }
}
void trust(Person& p,int delta){p.trust=clamp(p.trust+delta,0,100);}
void encounter(int a,int b,bool helps){
    remember(b,helps?0:1,a);
    trust(state.staff[b],helps?1:-1);
    if(helps&&state.staff[b].mentor==a)state.staff[b].skill=min(100,state.staff[b].skill+2);
}
bool absent(int k){
    auto& p=state.staff[k];
    return p.fired||p.leave>data.elapsedDays||(p.shift>=0&&p.shift!=data.minutes/480)||
        (state.pressure>=85&&p.trust<45&&data.minutes%120==0);
}
int destination(int k,int fallback){
    auto& p=state.staff[k];
    if(world.forced==k||world.crew[k].task==DutyCare)return fallback;
    if(p.hobby>=0&&p.hobby<10&&data.minutes/60==19)return places[p.hobby];
    if(absent(k))return p.leave>data.elapsedDays?28:60+k%10;
    if(p.dept>=0&&world.crew[k].task==DutyWork)return p.dept;
    return fallback;
}
void event(int k,int goods,unsigned seed){
    auto& p=state.staff[k];auto& d=data;
    bool ok[]={!d.stock,d.faults>0,d.weather==3,d.weather==2,d.weather==1,d.minutes<360,
        d.elapsedDays%7==0,d.elapsedDays%7>4,state.pressure>=50,d.coffeePrice>1,d.breaks<2,
        d.salary<15,d.budget<5000,d.budget>=1000000,goods>500,!goods,d.machines>=3,d.science>0,
        d.kitchen>1,d.morale>=80,d.friends[k]>0,d.enemies[k]>0,!p.rank,p.rank>=5,employees[k].need>=75,true};
    static_assert(std::size(ok)==std::size(incidents));
    int options[26],n=0;
    for(int i=0;i<26;i++)if(ok[i])options[n++]=i;
    int topic=options[seed%n];
    int reaction=(seed/31+int(10*leben::view.values[k].initiative)+data.temperament[k][4]/10)%10;
    switch(reaction){
        case 0:employees[k].need=max(0,employees[k].need-30);break;
        case 1:d.stock=min(100,d.stock+3);break;
        case 2:d.budget+=min(55,1000000000-d.budget);break;
        case 3:p.skill=min(100,p.skill+3);break;
        case 4:trust(p,5);break;
        case 5:if(d.faults){--d.faults;++state.repairs;}else p.skill=min(100,p.skill+1);break;
        case 6:trust(p,-3);break;
        case 7:employees[k].need=min(100,employees[k].need+15);break;
        case 8:p.cash=min(9999999,p.cash+20);break;
        case 9:state.pressure=min(100,state.pressure+5);break;
    }
    remember(k,100+10*topic+reaction,0,true);
}
void tick(int goods){
    auto& s=state;auto& d=data;auto& e=economy::state;
    if(s.started<0)s.started=d.elapsedDays;
    if(!e.strategy||s.balance<0)s.balance=d.budget;
    if(!d.minutes){
        int sum=0,present=0,top=-1;
        s.best=-1;
        for(int i=0;i<100;i++){
            auto& p=s.staff[i];if(p.fired)continue;
            ++present;
            auto& m=leben::view.values[i];auto q=d.temperament[i];
            int hrs=clamp(d.shifts[i]-p.stamp,0,48);p.stamp=d.shifts[i];
            int pay=min(d.budget,(p.bonus+p.rank)*hrs/2);
            d.budget-=pay;p.cash=min(9999999,p.cash+d.salary*hrs/2+pay);
            trust(p,clamp((d.morale-50)/12+int(4*m.initiative-5*m.distress)+p.bonus/3,-6,5));
            sum+=p.trust;
            if(hrs){
                p.skill=min(100,p.skill+1+int(m.initiative>.5)+int(p.mentor>=0&&!s.staff[p.mentor].fired));
                int score=p.skill+hrs+p.trust+int(m.initiative*20);
                if(score>top){top=score;s.best=i;}
                if(p.skill>=10*(p.rank+1)&&p.rank<10&&e.strategy&&p.trust>=50){++p.rank;remember(i,2,0,true);}
            }
            p.hobby=-1;
            p.wish=(i+q[10]+d.elapsedDays/7)%10;
            if(p.cash>=price[p.wish]){
                p.hobby=p.wish;p.cash-=price[p.wish];p.property|=1<<p.wish;
                trust(p,2);remember(i,30+p.wish);
                if(p.wish==9)p.skill=min(100,p.skill+5);
                if(p.wish==2)p.leave=d.elapsedDays+1;
            }
            int wish=m.distress>.72?16:p.trust<35?15:q[5]>75&&p.bonus<2?14:0;
            if(wish&&wish!=p.request)remember(i,wish);
            p.request=wish;
            if(e.strategy&&wish==16)p.leave=d.elapsedDays+1;
            if(m.initiative>.7&&p.skill>=50&&d.elapsedDays%7==i%7){remember(i,17);++p.cash;}
        }
        if(s.best>=0&&d.elapsedDays%30==0){trust(s.staff[s.best],10);remember(s.best,13,0,true);}
        s.pressure=clamp(s.pressure+(50-d.morale)/3+(50-sum/max(1,present))/5,-0,100);
        if(s.pressure>=50){s.warned++;report("Betriebsrat: Der Drucker druckt schon Streikplakate.");}
        if(d.elapsedDays%7==1&&d.elapsedDays-s.started>1&&d.accidents==s.accidents)s.monday=1;
        s.accidents=d.accidents;
        s.days=d.morale>=95?s.days+1:0;
        s.loyal=present==100&&d.staff==100?s.loyal+1:0;
    }
    if(d.minutes%180==0){
        unsigned seed=scramble(2239u*d.elapsedDays+d.minutes);
        for(int i=0;i<100;++i){int k=(seed%100+i)%100;if(!s.staff[k].fired){event(k,goods,seed);break;}}
    }
    if(d.morale<95)s.days=0;
    if(d.staff<100)s.loyal=0;
    bool goals[]={d.budget>=100000000,e.cups>=1000000,s.days>=30,s.ignored>=10,s.monday!=0,
        s.loyal>=30,s.repairs>=50,e.discoveries>=8,e.strategy&&d.budget-s.balance>=1000000,e.taken>=6,e.wins>=10};
    for(int i=0;i<11;i++)if(goals[i])s.medals|=1u<<i;
}
const char* awards[]={"Dagobert im Büro","Koffeinbaron","Chef des Jahres","Beratungsresistent","Das Wunder von Montag","Familienunternehmen","Torsten-Beauftragter","Forschung kennt keine Grenzen","Keine Ahnung, aber Geschäftsführer","Kapitalismus durchgespielt","Vertragskünstler"};
const char* goalsText[]={"100 Mio. € Kapital","Eine Million Tassen ausschenken","30 Tage Moral ab 95 %","10 Warnungen ignorieren","Montag ohne neue Störung","30 Tage Vollbesetzung","50 Reparaturen durch Kurse","8 Entdeckungen","1 Mio. € Zuwachs im Automatikbetrieb","Alle 6 Konkurrenten übernehmen","10 Aufträge erfolgreich abschließen"};
const char* commands[]={"Person","Befördern","Fortbildung","Lohnplus","Urlaub","Abteilung wechseln","Mentor zuweisen","Prämie","Entlassen / einstellen","Gespräch","Schicht","Teamtag"};
constexpr int cost[]={0,500,250,0,0,0,100,150,350,0,0,1200};
const char* council[]={"Tarifvertrag: Gratiskaffee und mehr Pause","Kompromiss: Pause verlängern","Vermittlung durch gewählte Person","Ausflug organisieren","Warnung ignorieren"};
constexpr int fees[]={2400,800,250,700,0};
int count(int page){return page==9?12:page==10?9:page==11?5:page==12?16:11;}
string line(int page,int row){
    int k=state.selected;auto& p=state.staff[k];
    if(page<=10&&!row)return roles[k].name+"  /  "+(p.fired?"Extern":titles[p.rank]);
    if(page==9){
        string suffix=cost[row]?to_string(cost[row])+" €":"";
        if(row==3)suffix="+"+to_string(p.bonus)+" €/h";
        if(row==4)suffix=to_string(max(0,p.leave-data.elapsedDays))+" Tage";
        if(row==5)suffix=names[p.dept<0?job(k):p.dept];
        if(row==6&&p.mentor>=0)suffix=roles[p.mentor].name;
        if(row==10)suffix=p.shift<0?"Flex":to_string(8*p.shift)+" Uhr";
        return string(commands[row])+"   "+suffix;
    }
    if(page==10){
        if(row==1)return "Privatkonto "+to_string(p.cash)+" €  /  Wunsch: "+interests[p.wish];
        if(row==2)return string("Anliegen: ")+(p.request?moments[p.request]:"keins");
        return render(p.diary[(p.last+9-row)%6]);
    }
    if(page==11)return string(council[row])+"   "+to_string(fees[row])+" €";
    if(page==12)return render(state.news[(state.latest+16-row)%16]);
    return string(state.medals&(1u<<row)?"[+] ":"[ ] ")+awards[row];
}
string detail(int page,int row){
    int k=state.selected;auto& p=state.staff[k];
    if(page==9)return "Können "+to_string(p.skill)+" / Vertrauen "+to_string(p.trust)+" / Dienste "+to_string(data.shifts[k])+" / Aufstieg ab "+to_string((1+p.rank)*10);
    if(page==10){
        string s="Käufe:";
        for(int i=0;i<10;i++)if(p.property&(1<<i))s+=" "+string(interests[i]);
        return s;
    }
    if(page==11)return "Streikdruck "+to_string(state.pressure)+" % / ab 85 % Warnstreik / Vermittlung: "+roles[k].name;
    if(page==12){
        auto n=state.news[(state.latest+16-row)%16];
        return n.day<0?"E-POST NEWS • Neue Meldungen alle drei Firmenstunden":"E-POST NEWS • "+roles[n.who].name;
    }
    return goalsText[row];
}
void act(int page,int row,int delta){
    auto& s=state;int k=s.selected;auto& p=s.staff[k];auto& d=data;
    if(page<=10&&!row){s.selected=(k+100+delta)%100;return;}
    if(page>11||page==10)return;
    if(page==9){
        if(p.fired&&row!=8){note="Erst wieder einstellen.";return;}
        if(row==1&&(p.rank==10||p.skill<(p.rank+1)*10)){note="Aufstieg noch nicht möglich.";return;}
        if(row==3&&p.bonus>=10){note="Zulage bereits bei 10 €.";return;}
        if(row==8&&!p.fired&&(delta>=0||p.rank==10)){note="Nur links entlassen. Firmenlegenden bleiben.";return;}
        if(row==8&&p.fired&&delta<0)return;
        if(row==9&&p.coachDay==d.elapsedDays){note="Morgen wieder sprechen.";return;}
        if(d.budget<cost[row]){note="Budget reicht nicht.";return;}
        d.budget-=cost[row];
        int log=row+1;
        switch(row){
            case 1:++p.rank;trust(p,12);break;
            case 2:p.skill=min(100,p.skill+10);break;
            case 3:++p.bonus;trust(p,5);if(p.request==14)p.request=0;break;
            case 4:p.leave=max(p.leave,d.elapsedDays)+1;trust(p,2);if(p.request==16)p.request=0;break;
            case 5:p.dept=((p.dept<0?job(k):p.dept)+100+delta)%100;if(p.request==15){trust(p,10);p.request=0;}break;
            case 6:p.mentor=((p.mentor<0?k:p.mentor)+100+delta)%100;if(p.mentor==k)p.mentor=(k+100+delta)%100;break;
            case 7:p.cash=min(9999999,p.cash+150);trust(p,8);break;
            case 8:p.fired=!p.fired;log=p.fired?9:10;trust(p,p.fired?-25:10);s.loyal=0;break;
            case 9:p.coachDay=d.elapsedDays;trust(p,7);employees[k].need=max(0,employees[k].need-30);log=11;break;
            case 10:p.shift=(p.shift+5+delta)%4-1;log=12;break;
            case 11:for(auto& x:s.staff)if(!x.fired)trust(x,4);log=19;break;
        }
        remember(k,log,p.mentor,row==1||row==8);
        if(row==1||row==7||row==9)leben::signal(k,epclife::Praise,-1,employees[k].room);
        if(row==8&&p.fired)leben::signal(k,epclife::Defeat,-1,employees[k].room);
    }else{
        if(d.budget<fees[row]){note="Budget reicht nicht.";return;}
        if(row==4&&!s.warned){note="Keine offene Warnung.";return;}
        d.budget-=fees[row];
        if(row<2)d.breaks=min(6,d.breaks+1);
        if(!row)d.coffeePrice=0;
        if(row==2)remember(k,18,k);
        if(row==3)d.morale=min(100,d.morale+15);
        if(row==4){++s.ignored;--s.warned;}else s.warned=0;
        int reduction[]={50,20,5+p.trust/5,15,-10};
        s.pressure=clamp(s.pressure-reduction[row],0,100);
    }
    note=line(page,row);report(note);
}
}

namespace people {
bool valid(const State& s){
    auto safe=[](const Log& l){return l.day>=-1&&unsigned(l.minute)<1440&&l.what>=0&&l.what<360&&l.who>=-1&&l.who<100;};
    if(unsigned(s.selected)>=100||unsigned(s.pressure)>100||s.latest< -1||s.latest>=16||s.best< -1||s.best>=100)return false;
    for(auto& n:s.news)if(!safe(n)||n.who<0)return false;
    for(auto& p:s.staff){
        if(unsigned(p.rank)>10||unsigned(p.skill)>100||unsigned(p.trust)>100||unsigned(p.bonus)>10||
           p.last< -1||p.last>=6||p.dept< -1||p.dept>=100||p.mentor< -1||p.mentor>=100||
           p.shift< -1||p.shift>=3||p.hobby< -1||p.hobby>=10||unsigned(p.wish)>=10||
           unsigned(p.request)>=20||unsigned(p.cash)>9999999||unsigned(p.fired)>1||p.leave<0||p.leave>100000000)return false;
        for(auto& l:p.diary)if(!safe(l))return false;
    }
    return true;
}
}
