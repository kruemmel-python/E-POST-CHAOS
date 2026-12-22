#pragma once
namespace economy {
struct Rival {
    int cash=120000,workers=18,branches=1,contracts=0,net=0,borrowed=0,remaining=0;
};
struct State {
    Rival rival[6]{};
    int strategy=0,reserve=5000,limit=50000,spent=0,approval=20000,goal=60,autoFix=1,autoBuy=1,autoBuild=1;
    int cups=0,discoveries=0,taken=0,wins=0,assets=0,science=0,project=0,hours=0,sites=0,blend=1;
    int driver[10]{},fleet[10]{},wear[10]{},mods[10]{},job=0,left=0,delivered=0,dock[4]{},rep=50;
    int price[6]{},share[6]{},ally=0,deal=0,competition=0;
    int debt=0,insurance=0,arrears=0,days=0;
    long long last=-1,known=0;
    long long year[365]{},book[10]{};
} state;
bool valid(const State& s){
    auto range=[](int v,int top){return v>=0&&v<=top;};
    if(!range(s.strategy,7)||!range(s.reserve,10000000)||!range(s.limit,110000000)
       ||!range(s.spent,110000000)||!range(s.approval,110000000)||!range(s.goal,100)
       ||!range(s.job,6)||!range(s.project,8)||!range(s.blend,7)||!range(s.days,10000000)
       ||!range(s.assets,16383)||!range(s.science,255)||!range(s.sites,2047)
       ||!range(s.debt,500000)||!range(s.arrears,100000000)||!range(s.rep,100)
       ||!range(s.taken,6)||!range(s.wins,1000000000)||!range(s.cups,1000000000)
       ||!range(s.discoveries,8)||!range(s.delivered,15000000)||!range(s.left,9000)
       ||(s.job&&!s.left)||s.hours< -1||s.hours>192||s.last< -1||s.last>1000000000||s.known>1000000000000LL||s.known< -1000000000000LL)return false;
    for(int v:{s.autoBuy,s.autoFix,s.autoBuild,s.insurance})if(!range(v,1))return false;
    for(int i=0;i<10;i++)if(!range(s.driver[i],100)||!range(s.fleet[i],10)||!range(s.wear[i],100)||!range(s.mods[i],4))return false;
    for(int i=0;i<6;i++)if(!range(s.price[i],10000000)||!range(s.share[i],100))return false;
    for(auto& c:s.rival){
        if(!range(c.cash,100000000)||!range(c.workers,250)||!range(c.branches,12)||!range(c.contracts,100)
           ||!range(c.borrowed,100)||!range(c.remaining,7)||c.net< -1000000||c.net>1000000)return false;
    }
    for(int n:s.dock)if(!range(n,100000000))return false;
    for(auto n:s.year)if(n>1000000000000LL||n< -1000000000000LL)return false;
    for(auto n:s.book)if(n>1000000000000000000LL||n< -1000000000000000000LL)return false;
    return true;
}
constexpr const char* costs[]={"Versand","Kaffeekasse","Löhne","Strom und Wasser","Betrieb und Werkstatt","Versicherung","Zinsen","Steuern","Verträge und Filialen","Sonstige Änderungen"};
constexpr const char* plans[]={"Manuell","Gewinn","Personal","Forschung","Logistik","Ausgewogen","Chaos","TATARUS"};
constexpr const char* items[]={"Kaffeeautomaten","Rösterei","Kantinenmodernisierung","Massagezimmer","Klimaanlage","Sortieranlage","Robotikzentrum","Kindergarten","Firmenwohnungen","Forschungszentrum","Flughafen","Firmeninsel","Orbitales Paketzentrum","Goldene Vorstandstoilette"};
constexpr int price[]={5000,85000,35000,25000,45000,150000,350000,120000,450000,750000,2500000,5000000,50000000,99999};
constexpr const char* effects[]={"Füllt bei 20 Portionen automatisch auf","Senkt die Kosten der Nachfüllung auf ein Drittel","Moral +6","Moral +4","Sommermoral +10","Durchsatz +15 %","Durchsatz +25 %","Moral +7","Durchsatz +12 %","Halbiert die Forschungsdauer","Erlaubt Flüge und internationale Expansion","Moral +10 und Tourismus","Öffnet Mondstation und Weltraumpost","Vorstand glücklich. Moral der übrigen Belegschaft −8"};
constexpr const char* client[]={"Schief & Krumm","Finanzamt","Weihnachtsmann","KR Research Labs","Bürokratie AG","Weltraumpost"};
constexpr int amount[]={5000,50000,250000,100,1000000,15000000},reward[]={25000,120000,850000,150000,2500000,15000000},deadline[]={48,120,240,12,600,7200};
constexpr const char* cars[]={"Fahrrad","Lastenrad","Lieferwagen","E-Transporter","Lkw","Stapler","Drohne","Güterzug","Flugzeug","Lieferroboter"};
constexpr int list[]={500,1200,11000,15000,60000,8500,22000,170000,800000,50000},capacity[]={6,16,85,110,400,55,180,1200,4000,340};
constexpr const char* research[]={"TATARUS","AURELIS","MYCELIA","KR Compiler","Robotik","Multicore","Energie","Prototypen"};
constexpr const char* perks[]={"Teamfeedback stärkt die Moral +3","Vertragsfristen +25 %","Lagerleistung verdoppelt","Durchsatz +5 %","Lieferroboter verfügbar","Durchsatz +12 %","Halbiert Strom und Wasser","Durchsatz +20 % dank selbstfahrender Bürostühle"};
constexpr const char* places[]={"Hamburg","Berlin","München","Köln","Wien","Zürich","London","New York","Tokio","Mallorca","Mondstation Ralf I"};
constexpr const char* rivals[]={"BlitzBrief","Schneckenpost","Paketpiraten","Bürokratia","RoboPost","Kaffee & Versand"};
constexpr const char* beans[]={"Behördenkaffee","Standardplörre","Büro Arabica","Espresso Eskalation","Betriebsratsmischung","Entwicklerkaffee","TATARUS Black Edition","Entkoffeiniert"};
constexpr const char* flavor[]={"Billig. Moral −3","Gewohnte Grundversorgung","Moral +6","Durchsatz +10 %","Moral +9, Durchsatz −5 %","Doppeltes Forschungstempo","Wechselnde Tageswirkung auf Moral","Vertrauenskrise. Moral −8"};
int bit(int mask,int i){return (mask>>i)&1;}
int own(int i){return bit(state.assets,i);}
int tech(int i){return bit(state.science,i);}
int moraleBonus(){
    int bonus[]={-3,0,6,0,9,0,data.elapsedDays%19-9,-8};
    return 6*own(2)+4*own(3)+10*own(4)*(seasonId()==1)+7*own(7)+10*own(11)-8*own(13)+3*tech(0)+(data.stock?bonus[state.blend]:0);
}
int production(int n){
    int bonus=15*own(5)+25*own(6)+12*own(8)+5*tech(3)+12*tech(5)+20*tech(7);
    if(data.stock)bonus+=state.blend==3?10:state.blend==4?-5:0;
    return n*(100+bonus)/100;
}
int market(int item){
    // Published daily price index. Day zero is the reference period.
    return !data.elapsedDays?100:85+int(scramble(data.elapsedDays*23u+item*773u)%31);
}
int electricity(){return (data.machines*3+data.staff)*market(0)/(100*(1+tech(6)));}
int refill(){return (100-data.stock)*(2+state.blend)*market(1)/(100*(1+2*own(1)));}
int siteCost(int i){return 90000*(i+1)*(i+1);}
int quote(int i){return state.rival[i].cash?150000*(i+1)+state.price[i]:50000;}
bool poached(int k){
    for(auto& c:state.rival)if(c.borrowed==k+1&&c.remaining)return true;
    return false;
}
void book(int index,long long value){
    auto& s=state;
    s.book[index]+=value;
    s.year[s.days%365]+=value;
}
void post(int index,int value){
    auto& s=state;
    int total=data.budget+value;
    int balance=std::clamp(total,0,1000000000);
    if(total<0)s.arrears=std::min(100000000,s.arrears-total);
    book(index,value);
    if(s.last>=0)s.known+=balance-data.budget;
    data.budget=balance;
}
long long result(int days){
    long long total=0;
    for(int i=0;i<days;i++)total+=state.year[(state.days+365-i)%365];
    return total;
}
int count(int page){
    constexpr int n[]={21,14,7,40,8,11,8,12,9};
    return page>=0&&page<9?n[page]:0;
}
string eur(long long v){return to_string(v)+" €";}
string line(int p,int i){
    auto& s=state;
    if(i<0||i>=count(p))return "";
    if(p==0){
        if(i==0)return "Kasse "+eur(data.budget)+" / offen "+eur(s.arrears);
        if(i<=4){int spans[]={0,1,7,30,365};return to_string(spans[i])+" Tage   "+eur(result(spans[i]));}
        if(i==5)return "Kredit 50.000 €   /   Schuld "+eur(s.debt);
        if(i==6)return string("Kasko 240 €/Tag   ")+(s.insurance?"an":"aus");
        if(i==7)return "Sanierung   /   Rückstände "+eur(s.arrears);
        if(i==8)return "Firmenwert   "+eur(data.budget+data.machines*1500LL+s.taken*150000LL-s.debt-s.arrears);
        if(i==9)return "Vertragsruf "+to_string(s.rep)+" %   /   Erfüllt "+to_string(s.wins);
        if(i==10)return "Buchungen seit Simulationsstart";
        return string(costs[i-11])+"   "+eur(s.book[i-11]);
    }
    if(p==1)return string(items[i])+"   "+(own(i)?"im Besitz":eur(price[i]));
    if(p==2){
        if(i==6)return "Eingang/Lager/Rampe/Fahrt   "+to_string(s.dock[0])+"/"+to_string(s.dock[1])+"/"+to_string(s.dock[2])+"/"+to_string(s.dock[3]);
        return string(client[i])+"  "+to_string(s.job==i+1?s.delivered:0)+"/"+to_string(amount[i])+"   "+(s.job==i+1?to_string(s.left)+" Takte":eur(reward[i]));
    }
    if(p==3){
        int k=i%10;
        if(i>=30)return string(cars[k])+" · "+(s.driver[k]?roles[s.driver[k]-1].name:string("Fahrdienst"));
        return string(cars[k])+" ×"+to_string(s.fleet[k])+"   "+(i<10?eur(list[k]):i<20?"Ausbau "+to_string(s.mods[k])+"   "+eur(list[k]/3):"Verschleiß "+to_string(s.wear[k])+" %");
    }
    if(p==4)return string(research[i])+"   "+(tech(i)?"erforscht":s.project==i+1?to_string(s.hours)+" Takte":eur(8000*(i+1)));
    if(p==5)return string(places[i])+"   "+(bit(s.sites,i)?"aktiv":eur(siteCost(i)));
    if(p==6){
        string labels[]={"Strategie   "+string(plans[s.strategy]),"Reserve   "+eur(s.reserve),"Tageslimit   "+eur(s.limit),"Einzelkauf bis   "+eur(s.approval),"Moralziel   "+to_string(s.goal)+" %","Wartung   "+string(s.autoFix?"an":"aus"),"Kaffee   "+string(s.autoBuy?"an":"aus"),"Investitionen   "+string(s.autoBuild?"an":"aus")};
        return labels[i];
    }
    if(p==7&&i>=6){
        auto& c=s.rival[i-6];
        return string(rivals[i-6])+"   "+eur(c.cash)+"   "+to_string(c.workers+(c.borrowed?1:0))+" MA   "+to_string(c.branches)+" Orte";
    }
    if(p==7&&!s.rival[i].cash&&!bit(s.competition,i))return string(rivals[i])+"   Insolvenz   "+eur(quote(i));
    if(p==7)return string(rivals[i])+"   "+(bit(s.competition,i)?"übernommen":bit(s.ally,i)?"Partner   "+eur(quote(i)):eur(quote(i)));
    return i==8?"Auffüllen   "+eur(refill()):string(beans[i])+(s.blend==i?"   aktiv":"");
}
string detail(int p,int i){
    if(i<0||i>=count(p))return "";
    if(p==0){
        if(i==5)return "Rechts Kredit bis 500.000 €, links tilgen. Zins 0,1 % pro Tag.";
        if(i==6)return "Übernimmt 75 % der Werkstattkosten des Fuhrparks.";
        if(i==7)return "Gläubiger übernehmen eine Linie gegen bis zu 25.000 € Rückstände.";
        if(i==8)return "Kasse + Linien + 150.000 € je Übernahme abzüglich Schulden.";
        return "Rollierende Bilanz inklusive Investitionen, ohne Kreditbewegungen.";
    }
    if(p==1)return string(effects[i])+" · Betrieb "+eur(price[i]/10000+1)+"/Takt";
    if(p==2){
        if(i==6)return "Die langsamste Station bestimmt das Tempo. Takt = 30 Firmenminuten.";
        return to_string(deadline[i]*(4+tech(1))/4)+" Takte · Strafe 10 % · "+(i==3?"Drohne nötig":i==5?"Orbitalzentrum nötig":"Lieferbonus bei gutem Ruf");
    }
    if(p==3&&i>=30)return "Links/rechts Fahrer wählen. Initiative beschleunigt, Stress bremst.";
    if(p==3)return i<10?to_string(capacity[i])+" Sendungen/Takt · Verschleiß bei Transport":i<20?"Je Ausbau +25 % Kapazität, maximal vier Stufen.":"Werkstatt für "+eur((list[i%10]/10+10)*(4-3*state.insurance)/4);
    if(p==4)return perks[i];
    if(p==5)return i==10?"Orbitalzentrum nötig. Laufende Erträge nach Moral.":i>=4?"Flughafen nötig. Laufende Erträge nach Moral.":"Filialertrag hängt von Moral und Wetter ab.";
    if(p==6)return "Links/rechts ändern. Heute ausgegeben "+eur(state.spent)+" · Manuell stoppt Delegation.";
    if(p==7&&i>=6){
        auto& c=state.rival[i-6];
        return "Verträge "+to_string(c.contracts)+" · Ergebnis "+eur(c.net)+(c.borrowed?" · "+roles[c.borrowed-1].name+" für "+to_string(c.remaining)+" T.":"");
    }
    if(p==7)return "Rechts kaufen, links kooperieren (10.000 €). Marktstärke "+to_string(state.share[i]);
    return i==8?"Rösterei spart zwei Drittel. Automaten füllen bei 20 Portionen auf.":flavor[i];
}
void act(int p,int i,int delta){
    if(i<0||i>=count(p))return;
    auto& s=state;
    delta=delta<0?-1:1;
    auto buy=[&](int cost){
        if(cost>data.budget){note="Dafür fehlt das Budget.";return false;}
        post(9,-cost);return true;
    };
    note="Schon erledigt oder derzeit nicht verfügbar.";
    if(p==0){
        if(i==5){
            int n=delta*50000;
            if(s.debt+n<0||s.debt+n>500000||data.budget+n<0||data.budget+n>1000000000)return;
            data.budget+=n;s.debt+=n;
            if(s.last>=0)s.known+=n;
        }else if(i==6)s.insurance^=1;
        else if(i==7&&s.arrears&&data.machines>1){data.machines--;s.arrears=std::max(0,s.arrears-25000);}
        else {note=detail(p,i);return;}
    }
    if(p==1){
        if(own(i)||!buy(price[i]))return;
        s.assets|=1<<i;
    }
    if(p==2){
        if(s.job||i==6||(i==3&&!s.fleet[6])||(i==5&&!own(12)))return;
        s.job=i+1;s.left=deadline[i]*(4+tech(1))/4;s.delivered=0;
        for(int& n:s.dock)n=0;
    }
    if(p==3){
        int k=i%10;
        if((k==8&&!own(10))||(k==9&&!tech(4))){note=k==8?"Flughafen fehlt":"Robotik fehlt";return;}
        if(i<10){
            if(s.fleet[k]>=10||!buy(list[k]))return;
            ++s.fleet[k];
        }else if(!s.fleet[k])return;
        else if(i<20){
            if(s.mods[k]>=4||!buy(list[k]/3))return;
            ++s.mods[k];
        }else if(i>=30){
            s.driver[k]=(s.driver[k]+101+delta)%101;
        }else{
            int cost=(list[k]/10+10)*(4-3*s.insurance)/4;
            if(!s.wear[k]||data.budget<cost)return;
            post(4,-cost);s.wear[k]=0;
        }
    }
    if(p==4){
        if(s.project||tech(i)||!buy(8000*(i+1)))return;
        s.project=i+1;s.hours=24*(i+1)/(1+own(9));
    }
    if(p==5){
        if(bit(s.sites,i)||(i==10?!own(12):i>=4&&!own(10))||!buy(siteCost(i)))return;
        s.sites|=1<<i;
    }
    if(p==6){
        int* entry[]={&s.strategy,&s.reserve,&s.limit,&s.approval,&s.goal,&s.autoFix,&s.autoBuy,&s.autoBuild};
        int steps[]={1,5000,10000,5000,5,1,1,1};
        int top[]={7,10000000,110000000,110000000,100,1,1,1};
        int& v=*entry[i];
        if((i==2||i==3)&&((v>=1000000&&delta>0)||(v>1000000&&delta<0)))steps[i]=1000000;
        v=i>=5?1-v:std::clamp(v+steps[i]*delta,0,top[i]);
    }
    if(p==7){
        if(i>=6){note=detail(p,i);return;}
        if(bit(s.competition,i))return;
        auto& c=s.rival[i];
        if(delta<0){
            if(!c.cash||bit(s.ally,i)||!buy(10000))return;
            c.cash=std::min(100000000,c.cash+10000);
            s.ally|=1<<i;
        }else{
            if(!buy(quote(i)))return;
            s.competition|=1<<i;++s.taken;
            c.remaining=c.borrowed=0;
            if(!c.cash)c=Rival{};
        }
    }
    if(p==8){
        if(i<8)s.blend=i;
        else if(buy(refill()))data.stock=100;
        else return;
    }
    note=line(p,i);report(note);
}
bool approve(int cost){
    const auto& s=state;
    return cost<=s.approval&&cost+s.spent<=s.limit&&data.budget-cost>=s.reserve;
}
void autonomy(){
    auto& s=state;
    int plan=s.strategy;
    if(plan==7){
        auto& m=leben::view.values[(data.elapsedDays+data.minutes/30)%100];
        plan=m.distress>.5?2:m.initiative>.5?3:5;
        if(!data.minutes){
            int best=0;
            for(int j=1;j<100;j++){
                auto& a=leben::view.values[j];auto& b=leben::view.values[best];
                if(a.initiative-a.distress>b.initiative-b.distress)best=j;
            }
            for(int j=0;j<10;j++)if(s.fleet[j])s.driver[j]=best+1;
        }
    }
    if(s.autoFix&&data.faults&&approve(450)){
        post(4,-450);s.spent+=450;data.faults=0;++data.repairs;
    }
    if(s.autoBuy&&data.stock<=20&&approve(refill())){
        s.spent+=refill();post(4,-refill());data.stock=100;
    }
    if(s.autoFix)for(int i=0;i<10;i++){
        int fee=(list[i]/10+10)*(4-3*s.insurance)/4;
        if(s.wear[i]>=90&&s.fleet[i]&&approve(fee)){act(3,20+i,1);s.spent+=fee;}
    }
    if(!data.minutes){
        if(data.morale<s.goal||plan==2){data.breaks=std::min(6,data.breaks+1);data.salary=std::min(40,data.salary+1);}
        else if(plan==1&&data.morale>s.goal+10)data.breaks=std::max(1,data.breaks-1);
        if(plan==4&&s.autoBuild&&s.fleet[3]<3&&approve(list[3])){
            act(3,3,1);s.spent+=list[3];
        }
        if(!s.job)act(2,plan==4&&s.fleet[3]>=3&&s.wear[3]<80&&data.machines>=6&&data.staff>=32?1:0,1);
        if(!s.autoBuild)return;
        if(plan==3&&!s.project){
            for(int i=0;i<8;i++)if(!tech(i)&&approve(8000*(i+1))){
                s.spent+=8000*(i+1);act(4,i,1);return;
            }
        }
        int first[]={0,5,2,9,6,0,int(scramble(data.elapsedDays)%14)};
        for(int j=0;j<14;j++){
            int i=(j+first[plan])%14;
            if((i!=13||plan==6)&&!own(i)&&approve(price[i])){
                act(1,i,1);s.spent+=price[i];break;
            }
        }
    }
}
void logistics(int goods){
    auto& s=state;
    int k=s.job-1;
    int cargo=150+50*s.taken,expenses=0;
    for(int i=0;i<10;i++)if(s.fleet[i]&&s.wear[i]<100){
        int factor=100;
        if(s.driver[i]){
            if(poached(s.driver[i]-1))continue;
            auto& m=leben::view.values[s.driver[i]-1];
            factor+=(m.initiative>.5?20:0)-(m.distress>.7?35:0);
        }
        if(data.weather>=2&&scramble(data.elapsedDays*1440u+data.minutes+i*13)%1000u<unsigned(data.weather*3)){
            s.wear[i]=100;
            report(string(cars[i])+" bleibt im Unwetter liegen. Werkstatt nötig!");
            continue;
        }
        cargo+=capacity[i]*s.fleet[i]*(4+s.mods[i])*factor/400;
        expenses+=s.fleet[i]*(i+1);
        if(data.minutes%90==0)s.wear[i]++;
    }
    post(4,-expenses);
    auto& q=s.dock;
    s.delivered+=std::min(amount[k]-s.delivered,q[3]);q[3]=0;
    auto moveCargo=[&](int i,int volume){
        int n=std::min(q[i],volume);q[i]-=n;q[i+1]+=n;
    };
    moveCargo(2,cargo);
    moveCargo(1,(200+200*data.machines)*(1+tech(2)));
    moveCargo(0,goods);
    q[0]=std::min(amount[k],q[0]+3000);
    if(s.delivered==amount[k]){
        post(8,reward[k]+reward[k]/1000*s.rep);s.rep=std::min(100,s.rep+5);s.job=0;++s.wins;
        report("Pünktlich! Selbst das Finanzamt winkt.");
    }else if(!--s.left){
        post(8,-reward[k]/10);s.rep=std::max(0,s.rep-10);s.job=0;
        report("Frist verpasst. Der Stapler hat die Ausrede schon verladen.");
    }
    if(!s.job)for(int& n:q)n=0;
}
// Rivals bid for local deliveries each midnight. Regional deals are independent
// of the player’s guaranteed main contract. Subsidiaries remit daily profits.
int rivalDay(int i){
    auto& s=state;
    auto& c=s.rival[i];
    bool subsidiary=bit(s.competition,i),partner=bit(s.ally,i);
    if(!c.cash)return 0;
    unsigned seed=scramble(59u*i+1031u*data.elapsedDays);
    if(c.remaining&&!--c.remaining)c.borrowed=0;
    if(!c.remaining&&!partner&&!subsidiary&&c.cash>=5000&&data.staff>=5&&data.morale<35&&seed%12==0){
        int k=(data.elapsedDays*13+int(seed%data.staff))%100;
        if(!poached(k)){
            c.borrowed=k+1;c.remaining=7;c.cash-=5000;
            report(roles[k].name+" wechselt für eine Woche zu "+rivals[i]);
        }
    }
    int staff=c.workers+(c.borrowed?1:0);
    int orders=std::clamp(7+int(seed%9)+c.branches*3+i+(50-s.rep)/5-data.weather*2,0,100);
    c.contracts=std::min(orders,staff*(i==4?2:1));
    int revenue=c.contracts*(i==1?340:500)+c.contracts*i*25;
    int expenses=staff*(i==5?380:285)+c.branches*1150;
    if(i==4)expenses+=1800;
    if(data.weather==3&&seed%23==1){
        expenses+=24000;
        report(string(rivals[i])+": Blitz trifft Sortierhalle. BlitzBrief dementiert.");
    }
    c.net=revenue-expenses;
    c.cash=std::clamp(c.cash+c.net,0,100000000);
    if(!c.cash){
        report(string(rivals[i])+" ist pleite. Selbst die Mahnung ging zurück.");
        c.workers=c.contracts=c.borrowed=c.remaining=c.branches=0;
        s.price[i]=s.share[i]=0;s.ally&=~(1<<i);
        return 0;
    }
    if(c.cash>180000&&c.net>0&&c.branches<12){++c.branches;c.cash-=60000;}
    if(c.cash>15000&&staff<orders&&c.workers<250){++c.workers;c.cash-=1800;}
    else if(c.net<0&&c.workers>4)--c.workers;
    s.share[i]=std::min(100,c.contracts*2+c.branches);
    s.price[i]=std::min(10000000,c.cash/3+c.branches*25000+c.workers*800);
    if(subsidiary){
        int payout=std::clamp(c.net/2,0,c.cash/2);
        c.cash-=payout;return payout;
    }
    if(partner){
        int commission=std::min(c.cash/10,revenue/10);
        c.cash-=commission;return commission;
    }
    return -std::min(500,c.contracts*12);
}
void beginPeriod(){
    auto& s=state;
    if(!data.minutes){
        ++s.days;s.year[s.days%365]=0;s.spent=0;
        post(6,-s.debt/1000);
    }
}
void tick(int goods,bool started=false){
    if(!started)beginPeriod();
    auto& s=state;
    int sales=goods*3,coffee=data.coffeePrice*data.staff/5,wages=data.staff*data.salary/2;
    if(s.last>=0)book(9,data.budget-s.last-s.known-sales-coffee+wages);
    book(0,sales);book(1,coffee);book(2,-wages);
    if(s.strategy)autonomy();
    if(own(0)&&data.stock<=20&&data.budget>=refill()&&!s.strategy){
        post(4,-refill());data.stock=100;
    }
    if(data.stock)s.cups=std::min(1000000000,s.cups+std::max(1,data.staff/10));
    if(s.project){
        s.hours-=1+(s.blend==5&&data.stock>0);
        if(s.hours<=0){
            s.science|=1<<(s.project-1);
            report(string("Durchbruch im Labor: ")+research[s.project-1]);
            s.project=0;++s.discoveries;
        }
    }
    post(3,-electricity());
    post(5,-5*s.insurance);
    int income=own(11)*850+own(12)*5500,upkeep=0;
    for(int i=0;i<14;i++)if(own(i))upkeep+=price[i]/10000+1;
    for(int i=0;i<11;i++)if(bit(s.sites,i))income+=(i+1)*(i+1)*(data.morale-30-data.weather*4);
    if(!data.minutes)for(int i=0;i<6;i++)income+=rivalDay(i);
    post(4,-upkeep);post(8,income);post(7,-std::max(0,sales+income-wages-upkeep)/10);
    if(s.job)logistics(goods);
    int settle=std::min(s.arrears,data.budget);data.budget-=settle;s.arrears-=settle;
    s.last=data.budget;s.known=0;
}
}
