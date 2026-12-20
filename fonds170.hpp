#pragma once
namespace funds {
struct State {
    int owned=0,loan=0,team=0,grant=1,active=0,progress=0,patents=0,trials[6]{},failures=0;
    int pricing=0,licenses=0,ventures=0,offer=0,expiry=0,marketing[6]{},contracts=0,period=0;
    long long meetings=0;
} state;
bool valid(const State& s){
    for(auto n:s.trials)if(unsigned(n)>10000000)return false;
    for(auto n:s.marketing)if(unsigned(n)>14)return false;
    return unsigned(s.owned)<1024&&unsigned(s.loan)<=20000000&&unsigned(s.team)<100&&s.grant>=1&&s.grant<=10&&
        unsigned(s.active)<=6&&unsigned(s.progress)<=1000&&unsigned(s.patents)<64&&unsigned(s.failures)<=10000000&&
        unsigned(s.pricing)<=4&&unsigned(s.licenses)<64&&unsigned(s.ventures)<64&&unsigned(s.offer)<=6&&
        unsigned(s.expiry)<=7&&unsigned(s.contracts)<=10000000&&unsigned(s.period)<=3&&s.meetings>=0&&s.meetings<1000000000000000LL;
}
const char* tr(const char* de,const char* en){return language::english?en:de;}
constexpr int cost[]={15000,250000,450000,1500000,2000000,3500000,5000000,15000000,25000000,100000000};
constexpr const char* assets[]={"Barista-Automat","Kita Süd","Sortierstraße II","Windpark","KR-Labortrakt","Wohnquartier","Rechenzentrum","Luftfrachtterminal","Logistikkonzern","Orbitales Briefzentrum"};
constexpr const char* english[]={"Barista","Daycare","Sorting line II","Wind farm","KR lab wing","Housing","Data centre","Air freight","Logistics group","Orbital mail hub"};
const char* effect(int i){
    const char* de[]={"+2 Moral mit Kaffee","+3 Moral","+1 € je 5 Briefe","Erstattet Strom und Wasser","Doppeltes Versuchstempo","+2 Moral","+1 € je 3 Briefe","Exportbonus 1 € je Brief","2 € je Brief aus Filialen","5 € je Brief aus der Umlaufbahn"};
    const char* en[]={"+2 morale with coffee","+3 morale","+1 € per 5 letters","Refunds energy and water","Double lab speed","+2 morale","+1 € per 3 letters","1 € per exported letter","2 € per letter via branches","5 € per letter in orbit"};
    return tr(de[i],en[i]);
}
int maintenance(int i){return cost[i]/200000+1;}
int count(int page){return page==20?11:page==21?9:page==22?26:6;}
bool owns(int i){return economy::bit(state.owned,i);}
int periods[]={1,7,30,365};
int period(){return periods[state.period];}
int target(int i){return (i+1)*120;}
int outlay(){return state.grant*5000;}
int price(int i){return i<6?25000:i<12?140000:8000;}
struct Profile{
    const char* de;const char* en;
    int bid,quality,fee,morale,interval;
};
constexpr Profile strategy[]={
    {"Express","Express",105,19,8000,44,11},
    {"Kampfpreis","Discount",80,0,3500,26,19},
    {"Großaufträge","Bulk",95,10,7000,48,9},
    {"Stammkunden","Retention",115,24,9500,38,17},
    {"Automatisierung","Automation",90,8,13000,32,23},
    {"Arbeitsklima","Staff care",110,21,12000,58,8}
};
int bidPrice(int i){
    auto& c=economy::state.rival[i];
    return std::clamp(strategy[i].bid+(c.cash<40000?5:0)-(c.contracts<10?5:0),75,120);
}
void recruit(int i){
    auto& e=economy::state;
    auto& c=e.rival[i];auto& r=strategy[i];
    if(c.remaining||economy::bit(e.ally,i)||economy::bit(e.competition,i)||c.cash<r.fee+10000||
        data.staff<5||data.morale>=r.morale||(data.elapsedDays+i)%r.interval)return;
    int best=-1,score=-1000;
    for(int j=0;j<data.staff;j++){
        int k=(data.elapsedDays*13+j)%100;
        if(people::absent(k)||economy::poached(k))continue;
        int merit=int((i==5?leben::view.values[k].distress:leben::view.values[k].initiative)*100);
        if(k==state.team&&state.active&&i==4)merit+=80;
        if(merit>score){best=k;score=merit;}
    }
    if(best<0)return;
    c.cash-=r.fee;c.borrowed=best+1;
    c.remaining=8; // rivalDay, immediately following this step, consumes the signing day.
    report(roles[best].name+tr(" wechselt für sieben Tage zu "," signs for seven days with ")+economy::rivals[i]);
}
int tender(int offer){
    auto& e=economy::state;
    int winner=-1,score=offer?100+e.rep/3-10*(offer-1)+int(scramble(data.elapsedDays*31u+113)%25):-1;
    for(int i=0;i<6;i++){
        auto& c=e.rival[i];
        if(economy::bit(e.competition,i)||c.cash<12000||!c.workers)continue;
        int rating=158-bidPrice(i)+strategy[i].quality+std::min(12,c.branches)+int(scramble(data.elapsedDays*83u+i*271u)%25);
        c.cash-=1000;
        if(rating>score){score=rating;winner=i;}
    }
    if(winner>=0){
        auto& c=e.rival[winner];
        c.cash=std::min(100000000,c.cash+bidPrice(winner)*80);
        report(string(economy::rivals[winner])+tr(" gewinnt den Auftrag. Der Umschlag jubelt."," wins the tender. The envelope cheers."));
    }else if(offer){
        ++state.contracts;economy::post(8,4000+2500*offer);report(tr("Zuschlag! Auch der Auftrag war ausgeschrieben.","Tender won!"));
    }
    return winner;
}
string text(int page,int i,bool help){
    using economy::eur;
    auto& s=state;
    if(page==20){
        if(i==10)return help?tr("Links tilgen, rechts leihen • 1 Mio. € • Zins 0,05 % pro Tag","Left repay, right borrow • 1M € • 0.05% daily"):
            tr("Projektkredit    ","Project debt    ")+eur(s.loan)+" / 20 000 000 €";
        if(help)return string(effect(i))+"    •    "+tr("Betrieb ","Upkeep ")+eur(maintenance(i))+" / 30 min";
        return string(owns(i)?"✓   ":"")+tr(assets[i],english[i])+"    /    "+eur(cost[i]);
    }
    if(page==21){
        if(i==0)return help?tr("Wähle die Projektleitung. Abwesenheit pausiert das Experiment.","Choose a lead. Absence pauses the experiment."):tr("Leitung    ","Lead    ")+roles[s.team].name;
        if(i==1)return help?tr("Mehr Mittel steigern das Tempo und verringern das Ausfallrisiko.","More funding speeds research and reduces risk."):tr("Versuchsetat    ","Trial budget    ")+eur(outlay());
        if(i==8)return help?tr("Fehlversuche liefern Erfahrung für die nächste Runde.","Failed experiments improve the next attempt."):
            tr("Patente    ","Patents    ")+to_string(std::popcount(unsigned(s.patents)))+tr("    /    Fehlversuche   ","    /    Failures   ")+to_string(s.failures);
        int j=i-2;
        if(help)return string(economy::perks[j])+tr("   •   Versuche ","   •   Trials ")+to_string(s.trials[j]);
        return string(economy::research[j])+"    /    "+(economy::bit(s.patents,j)?tr("Patent erteilt","Patented"):s.active==j+1?to_string(s.progress*100/target(j))+" %":tr("Experiment starten","Run experiment"));
    }
    if(page==22){
        if(i>=20){
            int k=i-20;auto& r=strategy[k];auto& c=economy::state.rival[k];
            if(help)return tr("Abwerbung unter Moral ","Hiring below morale ")+to_string(r.morale)+
                tr(" %   •   Rechts einen Mitarbeiter für "," %   •   Right to hire for ")+eur(r.fee);
            return string(economy::rivals[k])+"    /    "+tr(r.de,r.en)+"    /    "+
                (economy::bit(economy::state.competition,k)?tr("Übernommen","Acquired"):!c.cash?tr("Insolvent","Bankrupt"):
                    tr("Gebot ","Bid ")+to_string(bidPrice(k))+" %   •   "+to_string(c.workers)+tr(" Kräfte"," staff"));
        }
        if(i==18)return help?tr("Günstiger gewinnt mehr Ausschreibungen. Höhere Preise erhöhen die Prämie.","Lower prices win more tenders. Higher prices raise the bonus."):
            tr("Preisstufe  ","Price tier  ")+to_string(80+s.pricing*10)+" %";
        if(i==19)return help?tr("Ein Gebot kostet 2.000 €. Zuschlag nach sieben Tagen.","A bid costs 2,000 €. Award after seven days."):
            tr("Ausschreibung   /   gewonnen ","Tenders   /   won ")+to_string(s.contracts)+"    •    "+(s.expiry?to_string(s.expiry)+tr(" Tage"," days"):tr("Bieten","Bid"));
        int k=i%6;
        if(help)return eur(price(i))+"    •    "+(i<6?tr("Ein Patent erforderlich. Tägliche Lizenzzahlung.","One patent required. Daily royalties."):i<12?tr("Gemeinsames Unternehmen mit Partner. Gewinnbeteiligung.","Joint venture with ally. Revenue share."):tr("14 Tage Kunden werben. Senkt die Nachfrage beim Rivalen.","Win customers for 14 days. Reduces rival demand."));
        return string(i<6?tr("Lizenz","Licence"):i<12?"Joint Venture":tr("Kundenwerbung","Campaign"))+"   /   "+economy::rivals[k]+"    "+(i>=12?to_string(s.marketing[k])+tr(" Tage"," days"):economy::bit(i<6?s.licenses:s.ventures,k)?"✓":"");
    }
    if(i==5)return tr("Jahresabschluss exportieren   /   Bilanz170.csv","Export annual accounts   /   Bilanz170.csv");
    if(help)return tr("Zeitraum wählen und bestätigen. Tageswerte inklusive heute.","Confirm a period. Daily totals including today.");
    if(i==4)return tr("Davon Sitzungen seit Beginn   ","Meetings since start   ")+eur(state.meetings);
    return to_string(periods[i])+tr(" Tage   /   Saldo   "," days   /   Net   ")+eur(economy::result(periods[i]));
}

void action(int p,int i,int d){
    auto& s=state;
    auto& e=economy::state;
    note=tr("Voraussetzung oder Budget fehlt.","Requirements or funds missing.");
    auto buy=[](int cost){if(data.budget<cost)return false;economy::post(9,-cost);return true;};
    if(p==20){
        if(i==10){
            int n=d*1000000;
            if(s.loan+n<0||s.loan+n>20000000||data.budget+n<0||data.budget+n>1000000000)return;
            s.loan+=n;data.budget+=n;
            if(e.last>=0)e.known+=n;
        }else{
            if(owns(i)||!buy(cost[i]))return;
            s.owned|=1<<i;
        }
    }else if(p==21){
        if(i<2&&s.active){note=tr("Versuch läuft.","Trial running.");return;}
        if(i==0)s.team=(s.team+100+d)%100;
        else if(i==1)s.grant=clamp(s.grant+d,1,10);
        else if(i<8){
            if(s.active||economy::bit(s.patents,i-2)||!buy(outlay()))return;
            s.active=i-1;s.progress=0;
        }
    }else if(p==22){
        if(i>=20){
            int k=i-20;auto& c=e.rival[k];
            if(d<0||economy::bit(e.competition,k)||economy::bit(e.ally,k)||!c.cash||data.staff>=100||c.workers<=4||
               !buy(strategy[k].fee))return;
            ++data.staff;--c.workers;
        }
        else if(i==18)s.pricing=clamp(s.pricing+d,0,4);
        else if(i==19){
            if(s.expiry||!buy(2000))return;
            s.offer=s.pricing+1;s.expiry=7;
        }else{
            int k=i%6;
            if(economy::bit(e.competition,k)||!e.rival[k].cash)return;
            if(i<6){
                if(!s.patents||economy::bit(s.licenses,k)||!buy(price(i)))return;
                s.licenses|=1<<k;
            }else if(i<12){
                if(!economy::bit(e.ally,k)||economy::bit(s.ventures,k)||!buy(price(i)))return;
                s.ventures|=1<<k;
            }else{
                if(s.marketing[k]||!buy(price(i)))return;
                s.marketing[k]=14;
            }
        }
    }else if(i<5)s.period=i==4?(s.period+4+d)%4:i;
    note=text(p,i,false);
    if(p!=23)report(note);
}
void tick(int goods){
    auto& s=state;
    auto& e=economy::state;
    int upkeep=0;
    for(int i=0;i<10;i++)if(owns(i))upkeep+=maintenance(i);
    if(upkeep)economy::post(4,-upkeep);
    if(owns(3))economy::post(3,(data.machines*3+data.staff)/(1+economy::tech(6)));
    int income=owns(2)*(goods/5)+owns(6)*(goods/3)+goods*(owns(7)+2*owns(8)+5*owns(9));
    if(income)economy::post(8,income);
    if(s.active&&!people::absent(s.team)&&!economy::poached(s.team)){
        int j=s.active-1;
        s.progress+=(s.grant+1+int(leben::view.values[s.team].initiative>.55))*(1+owns(4));
        if(s.progress>=target(j)){
            s.active=s.progress=0;
            int chance=std::min(100,58+4*s.grant+12*std::min(4,s.trials[j]));
            ++s.trials[j];
            bool pass=int(scramble(data.elapsedDays*73u+j*911u+s.trials[j]*11u+s.team)%100)<chance;
            if(pass){
                s.patents|=1<<j;
                if(!economy::tech(j)){
                    e.science|=1<<j;++e.discoveries;
                    if(e.project==j+1){e.project=0;e.hours=0;}
                }
            }else ++s.failures;
            note=string(economy::research[j])+tr(pass?" • Patent erteilt!":" • Rauch statt Resultat. Nächster Versuch +12 %.",pass?" • Patent awarded!":" • Smoke. Next trial +12%.");
            report(note);
        }
    }
    if(data.minutes)return;
    data.morale=std::min(100,data.morale+2*(data.stock>0)*owns(0)+3*owns(1)+2*owns(5));
    if(s.loan)economy::post(6,-s.loan/2000);
    int meetings=std::popcount(unsigned(s.ventures))*data.salary;
    if(meetings){s.meetings+=meetings;economy::post(2,-meetings);}
    for(int i=0;i<6;i++){
        auto& rival=e.rival[i];
        if(!rival.cash||economy::bit(e.competition,i)){
            s.licenses&=~(1<<i);s.ventures&=~(1<<i);s.marketing[i]=0;continue;
        }
        recruit(i);
        int sold=0;
        if(s.marketing[i]){
            --s.marketing[i];sold=std::min(6,rival.contracts);rival.contracts-=sold;
        }
        int value=economy::bit(s.licenses,i)*400*std::popcount(unsigned(s.patents))+
            economy::bit(s.ventures,i)*std::max(0,rival.net/4)+sold*(220+20*s.pricing);
        value=std::min(value,rival.cash/8);
        if(value){rival.cash-=value;economy::post(8,value);}
    }
    if(s.expiry&&!--s.expiry){
        tender(s.offer);s.offer=0;
    }else if(!s.expiry&&data.elapsedDays%7==0)tender(0);
}
}
