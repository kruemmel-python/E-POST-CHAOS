#pragma once
namespace zeitung {
Ledger& book(){return journal.extras;}
std::array<int,6> metrics(int k){
    auto& p=book().staff[clamp(k,0,99)];
    return {p.won,p.lost,p.confidence,p.frustration,p.sessions,p.rival};
}
int opponent(const Ledger& z,int k,bool fear){
    int best=-1,margin=0;
    for(int i=0;i<100;i++){
        int score=(z.victories[k][i]-z.victories[i][k])*(fear?-1:1);
        if(score>margin){best=i;margin=score;}
    }
    return best;
}
int tactic(const Ledger& z,int k,int other){
    auto& p=z.staff[k];
    if(z.victories[other][k]-z.victories[k][other]>=2||p.frustration>=55||p.focus==7)return 2;
    if(z.victories[k][other]-z.victories[other][k]>=2||p.confidence>=65||p.focus==2)return 1;
    return 0;
}
int styleFor(int k,int other){
    if(!enabled()||unsigned(k)>=100||unsigned(other)>=100||k==other)return 0;
    return tactic(book(),k,other);
}
void match(int winner,int loser){
    if(!enabled()||unsigned(winner)>=100||unsigned(loser)>=100||winner==loser)return;
    score(book(),winner,loser);
    changed=dirty=true;
}
bool owns(int i){return (book().holdings&(1<<i))!=0;}
bool transit(){return enabled()&&owns(4);}
int stockPrice(int i){return 500+economy::state.rival[i].cash/100+economy::state.price[i]/20;}
int priceOf(int i){return i==16?300000:i<10?cost[i]:stockPrice(i-10);}
int chosen=0,pending=-1,edition=0;
bool track=false;
bool transact(int i,bool sell,bool automatic){
    if(unsigned(i)>=17)return false;
    auto& z=book();
    int price=priceOf(i);
    if(sell){
        if(i==16?!z.homes:i<10?!owns(i):!z.shares[i-10])return false;
        int refund=i==16?240000:i<10?price/2:price*9/10;
        if(data.budget>1000000000-refund)return false;
        economy::post(8,refund);
        if(i==16)--z.homes;else if(i<10)z.holdings&=~(1<<i);else --z.shares[i-10];
    }else{
        if(z.freeze||data.budget<price||(automatic&&!economy::approve(price))||
            (i==16?z.homes>=10:i<10?owns(i):z.shares[i-10]>=10||economy::bit(economy::state.competition,i-10)))return false;
        economy::post(8,-price);
        if(i==16)++z.homes;else if(i<10)z.holdings|=1<<i;else ++z.shares[i-10];
        if(automatic)economy::state.spent+=price;
    }
    changed=dirty=true;
    return true;
}
bool trade(int i,bool sell,bool automatic=false){
    return enabled()&&transact(i,sell,automatic);
}
int preference(const Profile& p,int id,double strain,double initiative){
    if(strain>.42||p.frustration>=70)return 8;
    if(p.fear>=30)return 7;
    if(p.confidence<42)return 2;
    if(p.sessions&&initiative<.6)return p.focus;
    return (id+p.sessions+int(initiative*8))%9;
}
bool session(int i){
    return enabled()&&data.minutes/60==18&&employees[i].room==sites[book().staff[i].focus]&&world.crew[i].task==DutyRest&&
        !people::absent(i)&&!(panel==36&&i==actorId);
}
int target(int i){
    if(!enabled()||data.minutes/60!=18||people::absent(i))return -1;
    auto& p=book().staff[i];
    if(data.minutes==1080||world.crew[i].task!=DutyRest){
        auto& m=leben::view.values[i];
        p.focus=preference(p,i,world.crew[i].strain,m.initiative);
        changed=dirty=true;
    }
    return sites[p.focus];
}
void finish(int i){
    auto& p=book().staff[i];auto& person=people::state.staff[i];
    if(!session(i)||p.day==data.elapsedDays+1)return;
    p.day=data.elapsedDays+1;p.sessions=min(10000001,p.sessions+1);
    p.frustration=max(0,p.frustration-(p.focus==8?20:5));p.fear=max(0,p.fear-4);
    p.confidence=min(100,p.confidence+2);employees[i].need=max(0,employees[i].need-(p.focus==8?55:15));
    p.ambition=clamp(int(50*leben::view.values[i].initiative)+p.confidence/2,0,100);
    person.skill=min(100,person.skill+1+int(owns(3))+int(p.ambition>=80&&p.sessions%3==0));
    if(p.focus==5)data.dirt=max(0,data.dirt-1);
    if(p.focus==6)data.output=min(1000000000,data.output+1);
    leben::signal(i,epclife::Success,-1,employees[i].room);
    changed=dirty=true;
}
void daily(int output){
    auto& z=book();auto& s=economy::state;
    if(z.issues&&z.paper[0].day==data.elapsedDays)return;
    int event=int(scramble(unsigned(data.elapsedDays)*137u)%9);
    int star=people::state.best<0?0:people::state.best;
    for(int i=0;i<100;i++){
        auto& p=z.staff[i];
        p.frustration=max(0,p.frustration-2);
        p.friendId=data.friends[i];
        if(p.sessions>z.staff[star].sessions)star=i;
    }
    switch(event){
        case 0:data.morale=min(100,data.morale+3);break;
        case 1:economy::post(1,-min(47,data.budget));break;
        case 2:data.morale=max(0,data.morale-2);break;
        case 3:case 7:data.faults=min(100,data.faults+1);break;
        case 4:data.experiments=min(1000000,data.experiments+1);break;
        case 5:people::state.staff[star].trust=min(100,people::state.staff[star].trust+2);break;
        case 6:data.stock=max(0,data.stock-3);break;
        case 8:people::state.staff[star].skill=min(100,people::state.staff[star].skill+1);break;
    }
    if(owns(0))data.stock=min(100,data.stock+20);
    data.morale=min(100,data.morale+2*owns(1)+2*owns(2)+owns(6));
    if(owns(5))data.experiments=min(1000000,data.experiments+3);
    int income=(owns(6)?5000:0)+(owns(7)&&z.champ?15000:0)+owns(8)*40000;
    for(int i=0;i<6;i++)income+=z.shares[i]*clamp(s.rival[i].net/100,0,5000);
    // A block provides ten beds. Only tenants who can afford the rent pay.
    int beds=z.homes*10;
    for(int i=0;i<100&&beds;i++){
        auto& tenant=people::state.staff[(i+data.elapsedDays)%100];
        if((tenant.property&8)||tenant.cash<20||tenant.fired)continue;
        tenant.cash-=10;tenant.trust=min(100,tenant.trust+1);income+=10;--beds;
    }
    if(income)economy::post(8,income);
    if(!data.budget&&s.arrears)z.freeze=3;
    if(z.freeze){
        if(s.strategy&&s.arrears)for(int i=16;i>=0;i--)if(trade(i,true))break;
        int pay=min(data.budget/2,s.arrears);s.arrears-=pay;economy::post(6,-pay);
        if(!s.arrears)z.freeze=0;
    }else if(s.strategy){
        if(s.autoBuild)for(int i=0;i<17;++i)if(trade((i+data.elapsedDays)%17,false,true))break;
        for(int i=0;i<6;i++){
            int buy=economy::quote(i);
            if(!s.autoBuild||economy::bit(s.competition,i)||(!z.shares[i]&&s.rival[i].cash)||!economy::approve(buy))continue;
            economy::act(7,i,1);
            if(economy::bit(s.competition,i))s.spent+=buy;
            break;
        }
        // Negotiate one affordable premium per day. Actual payment stays on payroll.
        for(int i=0;i<100;++i){
            auto& worker=people::state.staff[(i+data.elapsedDays)%100];
            if(worker.request!=14||worker.fired||worker.bonus>=10||!economy::approve(24))continue;
            ++worker.bonus;worker.request=0;worker.trust=min(100,worker.trust+5);break;
        }
    }
    for(int i=13;i>0;--i)z.paper[i]=z.paper[i-1];
    z.paper[0]={data.elapsedDays,data.weather,output,data.budget,star,people::state.staff[star].skill,z.champ,z.other,event,income};
    z.champ=z.other=0;z.issues=min(10000001,z.issues+1);
    changed=dirty=true;
}
bool testFinance(){
    // Exercise the real finance ledger without touching files or running a shift.
    auto stored=std::make_unique<Ledger>(book());
    auto oldEconomy=std::make_unique<economy::State>(economy::state);
    bool savedChange=changed,savedDirty=dirty;int funds=data.budget;
    book()=Ledger{};economy::state=economy::State{};data.budget=400000000;
    auto& e=economy::state;
    bool ok=!transact(9,false,true)&&!transact(16,true,false)&&!transact(17,false,false);
    for(int i=0;i<10;i++){
        int starting=data.budget;
        ok&=transact(i,false,false)&&owns(i)&&!transact(i,false,false)&&data.budget==starting-cost[i];
    }
    ok&=transact(16,false,false)&&book().homes==1&&transact(16,true,false)&&!book().homes;
    for(int n=0;n<10;n++)ok&=transact(11,false,false);
    ok&=!transact(11,false,false)&&transact(11,true,false)&&book().shares[1]==9;
    book().freeze=1;
    ok&=!transact(16,false,false)&&transact(9,true,false);
    book().freeze=0;e.limit=e.approval=110000000;
    ok&=transact(9,false,true)&&e.spent==cost[9]&&economy::valid(e);
    book()=*stored;economy::state=*oldEconomy;data.budget=funds;changed=savedChange;dirty=savedDirty;
    return ok;
}
bool test(){
    Ledger z;
    for(int i=0;i<5;i++)score(z,2,7);
    if(opponent(z,2,false)!=7||opponent(z,7,true)!=2||tactic(z,7,2)!=2||tactic(z,2,7)!=1)return false;
    if(z.staff[2].won!=5||z.staff[7].lost!=5||preference(z.staff[7],7,.1,.4)!=7||preference(z.staff[7],7,.7,.4)!=8)return false;
    std::stringstream buf;write(buf,z);Ledger restored;
    if(!read(buf,restored)||restored.staff[7].fear!=50||restored.staff[7].rival!=3||restored.victories[2][7]!=5)return false;
    score(restored,7,2);
    std::stringstream invalid("1024 0 0 0 0");
    return !read(invalid,z)&&restored.staff[7].fear==30&&testFinance();
}
}
