#pragma once
namespace stadt {
bool visible=false,follow=true,changed=false,damaged=false,paused=false;
int tab=0,place=0,peer=0,page=0,filter=0;
float scale=1,panX=0,panY=0;
int previousRoom[100]{};
bool travelled=false;
string status;
string tr(string de,string en){return language::english?en:de;}
struct Bond {int helps=0,rows=0,last=0,room=0;};
struct Event {int day,minute,type,id,a,b,room,value;};
#include "zeitung200.hpp"
struct Journal {
    zeitung::Ledger extras;
    Bond pairs[4950]{};
    int pending=-1,a=0,b=1,site=0,due=0;
    int first[100]{},rank[100]{},work[100]{},trained[100]{},paid[100]{};
    int best=0,previous=0,total=0;
    int successor[100]{},rested[100]{},wins[100]{},losses[100]{},contract[100]{};
    vector<Event> log;
};
Journal journal;
Bond& pairFor(int a,int b){
    if(a>b)std::swap(a,b);
    return journal.pairs[a*(199-a)/2+b-a-1];
}
bool enabled(){return !firm::testing&&!firm::bad&&!online::inRoom()&&!board::protectedFile&&!damaged;}
#include "stadtleben200.hpp"
int relation(int a,int b){
    if(a==b)return 0;
    auto& q=pairFor(a,b);return clamp(q.helps*2-q.rows*3,-16,16);
}
void log(int type,int id,int a,int b,int room,int value){
    auto& entries=journal.log;
    if(entries.size()>=1536)entries.erase(entries.begin(),entries.begin()+256);
    entries.push_back({data.elapsedDays,data.minutes,type,id,a,b,room,value});
    changed=dirty=true;
    if(visible&&panel==45&&follow&&tab==0){
        place=room;selection=a;peer=b;
    }
}
void meet(int a,int b,bool good){
    if(!enabled()||a==b||unsigned(a)>=100||unsigned(b)>=100)return;
    auto& q=pairFor(a,b);
    int& count=good?q.helps:q.rows;count=min(1000000,count+1);
    q.last=data.elapsedDays;q.room=employees[a].room;changed=true;
    if(count==1||count%10==0||(!good&&q.rows==q.helps))
        log(good?0:1,0,a,b,q.room,count);
}
void baseline(){
    journal={};
    for(int i=0;i<100;i++){
        journal.rank[i]=people::state.staff[i].rank;
        journal.work[i]=data.shifts[i];
    }
    journal.previous=data.output;
}
bool read(){
    auto file=saveFile.parent_path()/"Stadt170.txt";
    std::error_code ec;
    if(!std::filesystem::exists(file,ec))return !ec;
    if(std::filesystem::file_size(file,ec)>1500000||ec)return false;
    std::ifstream in(file);
    string magic;auto& j=journal;int n=0;
    if(!(in>>magic>>j.pending>>j.a>>j.b>>j.site>>j.due>>j.best>>j.previous>>j.total>>n)||(magic!="EPC_CITY_1"&&magic!="EPC_CITY_2"&&magic!="EPC_CITY_3"&&magic!="EPC_CITY_4")||
        j.pending< -1||j.pending>=100||unsigned(j.a)>=100||unsigned(j.b)>=100||j.a==j.b||unsigned(j.site)>=100||
        unsigned(j.due)>10000001||j.best<0||j.previous<0||j.total<0||unsigned(n)>1536)return false;
    for(int i=0;i<100;i++){
        if(!(in>>j.first[i]>>j.rank[i]>>j.work[i]>>j.trained[i]>>j.paid[i])||
           unsigned(j.rank[i])>10||j.work[i]<0||unsigned(j.first[i])>10000001||unsigned(j.trained[i])>10000001||unsigned(j.paid[i])>10000001)return false;
    }
    if(magic!="EPC_CITY_1")for(int i=0;i<100;i++){
        if(!(in>>j.successor[i]>>j.rested[i]>>j.wins[i]>>j.losses[i]>>j.contract[i])||
            unsigned(j.successor[i])>100||j.successor[i]==i+1||unsigned(j.rested[i])>10000001||
            unsigned(j.wins[i])>1000000||unsigned(j.losses[i])>1000000||unsigned(j.contract[i])>10000001)return false;
    }
    for(auto& q:j.pairs)
        if(!(in>>q.helps>>q.rows>>q.last>>q.room)||unsigned(q.helps)>1000000||unsigned(q.rows)>1000000||
           unsigned(q.last)>10000000||unsigned(q.room)>=100)return false;
    for(int i=0;i<n;i++){
        Event e{};
        if(!(in>>e.day>>e.minute>>e.type>>e.id>>e.a>>e.b>>e.room>>e.value)||unsigned(e.day)>10000000||
            unsigned(e.minute)>=1440||unsigned(e.type)>15||unsigned(e.id)>=100||unsigned(e.a)>=100||
            unsigned(e.b)>=100||unsigned(e.room)>=100||e.value<0)return false;
        j.log.push_back(e);
    }
    if((magic=="EPC_CITY_3"||magic=="EPC_CITY_4")&&!zeitung::read(in,j.extras,magic=="EPC_CITY_4"))return false;
    return !(in>>magic);
}
void reset(){
    if(firm::testing)return;
    visible=paused=changed=travelled=false;baseline();
    damaged=!read();
    if(damaged){baseline();note=tr("Chronik beschädigt • Original geschützt","Damaged journal • original protected");}
}
void persist(){
    if(!changed||!enabled()||saveFile.empty())return;
    auto f=saveFile.parent_path()/"Stadt170.txt",tmp=f;tmp+=".neu";
    auto& j=journal;
    std::ofstream out(tmp);
    out<<"EPC_CITY_4 "<<j.pending<<" "<<j.a<<" "<<j.b<<" "<<j.site<<" "<<j.due<<" "<<j.best<<" "<<j.previous<<" "<<j.total<<" "<<j.log.size()<<"\n";
    for(int i=0;i<100;i++)out<<j.first[i]<<" "<<j.rank[i]<<" "<<j.work[i]<<" "<<j.trained[i]<<" "<<j.paid[i]<<"\n";
    for(int i=0;i<100;i++)out<<j.successor[i]<<" "<<j.rested[i]<<" "<<j.wins[i]<<" "<<j.losses[i]<<" "<<j.contract[i]<<"\n";
    for(auto& q:j.pairs)out<<q.helps<<" "<<q.rows<<" "<<q.last<<" "<<q.room<<"\n";
    for(auto e:j.log)out<<e.day<<" "<<e.minute<<" "<<e.type<<" "<<e.id<<" "<<e.a<<" "<<e.b<<" "<<e.room<<" "<<e.value<<"\n";
    zeitung::write(out,j.extras);
    out.close();
    if(out&&MoveFileExW(tmp.c_str(),f.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))changed=false;
    else note=tr("Chronik nicht gespeichert","Journal could not be saved");
}
struct Crisis{const char* de;const char* en;int cost,stock,morale,repairs;};
constexpr Crisis issues[]={
    {"Kaffeeautomat fordert Lösegeld","Coffee machine wants ransom",145,30,3,0},
    {"Der Drucker hat Hunger","The printer is hungry",230,0,2,2},
    {"Ein Parkplatz, drei Direktoren","One parking space, three directors",315,0,6,0},
    {"Die Server brauchen Schwimmflügel","The servers need water wings",900,0,2,5},
    {"Die letzte Brezel ist verschollen","The last pretzel went missing",75,8,2,0},
    {"Personalrat will Sofas","Staff council wants sofas",540,0,8,0},
    {"Die Stechuhr streikt","Clock on strike",310,0,4,2},
    {"Eine E-Mail wurde zum Meeting","An email became a meeting",100,5,3,0},
    {"Großer Preis der Bürostühle","Office chair grand prix",225,0,4,1},
    {"Ein Azubi findet das Fax","Trainee discovers the fax",115,0,2,1},
    {"Die Klimaanlage macht Winter","Air conditioning brings winter",480,0,5,2},
    {"Tassen suchen Asyl","Mugs seek asylum",155,20,2,0},
    {"Roboter verlangt Urlaub","Robot requests leave",385,0,2,4},
    {"Der Aufzug hat Höhenangst","Lift afraid of heights",470,0,4,3},
    {"Ein Paket verfolgt den Boten","Parcel chases courier",215,0,3,2},
    {"Betriebsausflug im Stau","Company outing stuck in traffic",420,12,4,0},
    {"Die Kantine serviert Quellcode","Canteen serves source code",180,9,4,0},
    {"Der Vorstand ist verschwunden","Board goes missing",150,0,1,1},
    {"Der Scanner sieht Gespenster","Scanner sees ghosts",295,0,3,3},
    {"Der Feierabend wartet draußen","Closing time waits outside",365,15,5,0}
};
static_assert(std::size(issues)*5==100);
string issue(int id){
    auto& q=issues[id%20];
    const char* de[]={"Frühdienst","Großauftrag","Nachtdienst","Störung","Personalnot"};
    const char* en[]={"Early shift","Bulk order","Night shift","Outage","Staff shortage"};
    return tr(de[id/20],en[id/20])+" • "+tr(q.de,q.en);
}
int price(int id){return issues[id%20].cost*(id/20+2)/2;}
void decide(int choice){
    auto& j=journal;
    if(!enabled()||j.pending<0)return;
    int id=j.pending,a=j.a,b=j.b,level=id/20;
    auto q=issues[id%20];
    int bill=choice==0?price(id):0;
    if(data.budget<bill){status=tr("Budget reicht nicht","Insufficient funds");return;}
    if(bill)economy::post(4,-bill);
    int gain=choice==0?q.morale+level:choice==1?1:-2-level;
    data.morale=clamp(data.morale+gain,0,100);
    data.faults=clamp(data.faults+(choice==0?-q.repairs:choice==1?-min(q.repairs,1):1),0,100);
    data.stock=min(100,data.stock+(choice==0?q.stock:choice==1?q.stock/3:0));
    if(choice==1){
        employees[a].need=min(100,employees[a].need+8+level*4);
        auto& p=people::state.staff[a];p.skill=min(100,p.skill+1);
    }
    people::trust(people::state.staff[b],choice==2?-3:2);
    meet(a,b,choice!=2);
    leben::signal(b,choice==2?epclife::Dispute:epclife::Help,a,j.site);
    log(3+choice,id,a,b,j.site,bill);
    j.pending=-1;j.total=min(j.total,99999999)+1;
    status=tr("Entscheidung verbucht","Decision recorded");
}
void tick(){
    if(!enabled()||data.minutes%30)return;
    auto& j=journal;
    if(!data.minutes){
        if(j.pending>=0&&data.elapsedDays>=j.due){
            auto& m=leben::view.values[j.a];
            int before=data.budget;
            decide(economy::state.strategy&&economy::approve(price(j.pending))&&m.distress>.45?0:employees[j.a].need<85?1:2);
            economy::state.spent+=before-data.budget;
        }
        int output=max(0,data.output-j.previous);
        log(output>j.best?7:6,0,people::state.best<0?0:people::state.best,0,1,output);
        zeitung::daily(output);
        j.best=max(j.best,output);j.previous=data.output;
    }
    for(int i=0;i<100;i++){
        if(data.minutes==1110)zeitung::finish(i);
        auto& p=people::state.staff[i];
        if(!p.fired&&j.successor[i]){j.successor[i]=0;changed=true;}
        if(!data.minutes&&p.fired&&j.successor[i]){
            int pension=min(data.budget,2*data.salary+p.rank);
            if(pension){economy::post(2,-pension);p.cash=min(9999999,p.cash+pension);}
        }
        if(p.rank>j.rank[i])log(8,p.rank,i,i,employees[i].room,p.rank);
        if(!j.first[i]&&data.shifts[i]>j.work[i]){j.first[i]=data.elapsedDays+1;log(9,0,i,i,employees[i].room,data.shifts[i]);}
        j.rank[i]=p.rank;j.work[i]=data.shifts[i];
    }
    if(j.pending<0&&data.minutes==480){
        int id=data.elapsedDays%20;
        int level=data.faults>=3?3:data.staff<15?4:data.elapsedDays/20%5;
        j.pending=level*20+id;j.a=roster::shift[0];j.b=(j.a+1)%100;
        j.site=employees[j.a].room;j.due=data.elapsedDays+1;
        for(int i=1;i<100;i++)if(employees[(j.a+i)%100].room==j.site){j.b=(j.a+i)%100;break;}
        log(2,j.pending,j.a,j.b,j.site,0);
    }
}


string headline(Event e){
    string a=roles[e.a].name,b=roles[e.b].name,n=to_string(e.value);
    switch(e.type){
    case 0:return a+tr(" hilft "," helps ")+b+"  ×"+n;
    case 1:return a+tr(" streitet mit "," argues with ")+b+"  ×"+n;
    case 2:return issue(e.id);
    case 3:return issue(e.id)+tr("  /  bezahlt ","  /  paid ")+n+" €";
    case 4:return issue(e.id)+tr("  /  Team hilft","  /  team helps");
    case 5:return issue(e.id)+tr("  /  vertagt","  /  deferred");
    case 6:return n+tr(" Briefe im Tagesabschluss"," letters in daily total");
    case 7:return tr("Rekord! ","Record! ")+n+tr(" Briefe"," letters");
    case 8:return a+" → "+people::titles[min(e.id,10)];
    case 9:return a+tr(" stempelt erstmals ein"," clocks in");
    case 11:return a+tr(" geht in Rente. Nachfolge übernimmt "," retires. Successor is ")+b;
    case 12:return a+tr(" gewinnt das Rivalenduell gegen "," wins the rivalry against ")+b;
    case 13:return a+tr(" und "," and ")+b+tr(" teilen den Pokal"," share the trophy");
    case 14:return a+tr(" unterschreibt den Schichtvertrag"," signs shift contract");
    case 15:return a+tr(" macht Feierabend in "," clocks out in ")+names[e.room];
    default:return a+tr(" übernimmt Zusatzdienst"," works overtime");
    }
}
int cursor=0,confirmation=-1,appointment=-1;
bool leisure=false,inside=false;
float confirmUntil=0;
void zoom(float delta){scale=clamp(scale+delta*.14f,.7f,3.8f);}
void show(){
    if(!enabled()){note=tr("Nur mit intaktem lokalen Profil","Requires healthy local profile");return;}
    zeitung::track=false;zeitung::pending=-1;zeitung::edition=0;
    panel=45;visible=true;leisure=inside=false;confirmation=-1;tab=page=filter=0;selection=clamp(selection,0,99);
    peer=(selection+1)%100;place=employees[selection].room;
    panX=panY=0;scale=1;follow=true;paused=false;status.clear();
}
void career(int k,int a){
    auto& p=people::state.staff[a];auto& j=journal;
    if(!enabled()||p.fired||p.leave>data.elapsedDays||economy::poached(a)){status=tr("Heute nicht im Dienst","Off duty");return;}
    int stamp=data.elapsedDays+1;
    if(k==1&&j.paid[a]!=stamp&&employees[a].need<80&&data.budget>=data.salary){
        economy::post(2,-data.salary);p.cash=min(9999999,p.cash+data.salary);
        p.skill=min(100,p.skill+1);employees[a].need+=20;++data.shifts[a];
        j.paid[a]=stamp;log(10,0,a,a,employees[a].room,data.salary);
        leben::signal(a,epclife::Success,-1,employees[a].room);
    }else if(k==2&&j.trained[a]!=stamp&&p.cash>=120&&p.skill<100){
        p.cash-=120;p.skill=min(100,p.skill+5);j.trained[a]=stamp;people::remember(a,39);
    }else if(k==3&&p.rank<10&&p.skill>=(p.rank+1)*10&&p.trust>=50){
        ++p.rank;j.rank[a]=p.rank;people::remember(a,2,0,true);log(8,p.rank,a,a,employees[a].room,p.rank);
    }else if(k>=4&&k<=6){
        int item=k==4?3:k==5?5:2;
        if(p.cash<people::price[item]||(item!=2&&(p.property&(1<<item)))){status=tr("Guthaben oder Besitz prüfen","Check funds or ownership");return;}
        p.cash-=people::price[item];p.property|=1<<item;p.hobby=item;people::remember(a,30+item);
        if(k==6)p.leave=stamp;
        people::trust(p,2);
    }else{status=tr("Voraussetzungen oder Tageslimit prüfen","Check requirements or daily limit");return;}
    dirty=changed=true;status=tr("Personalakte aktualisiert","Staff file updated");
}
void setTab(int n){confirmation=-1;leisure=inside=false;zeitung::pending=-1;tab=(n+9)%9;page=filter=0;status.clear();}
int successor(int a){
    int best=-1,value=-1;
    for(int i=0;i<100;i++){
        auto& p=people::state.staff[i];
        if(i==a||p.fired||p.leave>data.elapsedDays||economy::poached(i))continue;
        int merit=2*p.skill+p.trust+p.rank*3+max(0,relation(a,i))+(p.mentor==a?60:0);
        if(merit>value){best=i;value=merit;}
    }
    return best;
}
void visit(int a,int site,bool drive=false){
    visible=paused=false;panel=36;start();actorId=a;room(site);car=drive;
    employees[a].room=site;employees[a].u=x;employees[a].v=y;
    data.workplaceId[a]=site+1;
    dirty=true;
}
void daily(int k,int a){
    if(!enabled())return;
    auto& p=people::state.staff[a];auto& j=journal;
    int stamp=data.elapsedDays+1;
    if(k==1||k==2){
        if(!(p.property&(k==1?8:32))){status=tr("Zuerst im Karrierebereich kaufen","Buy first under Career");return;}
        if(k==1&&j.rested[a]!=stamp){
            employees[a].need=max(0,employees[a].need-40);j.rested[a]=stamp;changed=true;
        }
        visit(a,k==1?61:8,k==2);return;
    }
    if(k==3){
        if(p.cash<30){status=tr("30 € nötig","Need €30");return;}
        p.cash-=30;p.hobby=1;people::trust(p,3);employees[a].need=max(0,employees[a].need-15);
        log(15,0,a,a,70,30);visit(a,70);return;
    }
    if(k==5&&p.leave>data.elapsedDays){visit(a,28);return;}
    if(p.fired||economy::poached(a)){status=tr("Kein aktiver Arbeitsvertrag","No active employment");return;}
    if(k==5){career(6,a);if(p.leave>data.elapsedDays)visit(a,28);return;}
    if(k==4){
        if(j.contract[a]==stamp){status=tr("Vertrag morgen wieder änderbar","Change again tomorrow");return;}
        p.shift=(p.shift+2)%4-1;j.contract[a]=stamp;
        people::remember(a,12);log(14,0,a,a,6,p.shift+1);
        status=tr("Schichtvertrag geändert","Shift updated");return;
    }
    if(k==6){
        int next=successor(a);
        if(p.rank<5||next<0){status=tr("Ab Teamleitung mit verfügbarer Nachfolge","Requires team lead and an available successor");return;}
        if(confirmation!=a||appointment!=next||t>confirmUntil){
            confirmation=a;appointment=next;confirmUntil=t+6;
            status=tr("Nachfolge   ","Successor   ")+roles[next].name+tr("   •   Binnen 6 s erneut bestätigen","   •   Confirm again within 6 s");return;
        }
        auto& heir=people::state.staff[next];
        heir.dept=p.dept;heir.shift=p.shift;heir.skill=min(100,heir.skill+5);
        people::trust(heir,8);p.fired=1;j.successor[a]=next+1;
        people::remember(next,11);log(11,0,a,next,6,0);
        confirmation=-1;selection=next;roster::plan(false);
        status=tr("Übergabe an ","Handed over to ")+roles[next].name;save();
    }
}
string finishDuel(int a,int b,int result){
    if(!enabled()||unsigned(a)>=100||unsigned(b)>=100||a==b)return {};
    if(result<0||result>1){log(13,0,a,b,pairFor(a,b).room,0);save();return tr("Unentschieden","Draw");}
    if(result==1)std::swap(a,b);
    auto& j=journal;
    j.wins[a]=min(1000000,j.wins[a]+1);j.losses[b]=min(1000000,j.losses[b]+1);
    log(12,0,a,b,pairFor(a,b).room,0);
    meet(a,b,true);
    people::trust(people::state.staff[a],1);
    save();return roles[a].name+tr(" gewinnt. Fairplay verbessert die Beziehung."," wins. Fair play builds trust.");
}
void rival(bool bots){
    if(!enabled()||peer==selection||relation(selection,peer)>=0){status=tr("Wähle eine Rivalität","Choose a rivalry");return;}
    int site=pairFor(selection,peer).room;
    save();broadcast::duel(45,selection,peer,bots,site,LivingArena);
}
namespace zeitung {bool input(SDL_Keycode,int,int);void focusPerson();}
void key(SDL_Keycode k){
    int h=(k==SDLK_RIGHT)-(k==SDLK_LEFT),v=(k==SDLK_DOWN)-(k==SDLK_UP);
    status.clear();
    if(k!=SDLK_6&&!(k==SDLK_RETURN&&cursor==5))confirmation=-1;
    if(tab==2&&k==SDLK_R){leisure=!leisure;cursor=0;return;}
    if(tab==1&&(k==SDLK_RETURN||k==SDLK_F)){rival(k==SDLK_F);return;}
    if(tab==0&&k==SDLK_I){inside=!inside;follow=false;return;}
    if(tab==0&&inside&&(k==SDLK_ESCAPE||k==SDLK_BACKSPACE)){inside=false;return;}
    if(tab==0&&inside&&k==SDLK_RETURN){visit(selection,place);interact();return;}
    if(k==SDLK_ESCAPE||k==SDLK_BACKSPACE){visible=paused=false;save();return;}
    if(k==SDLK_F6){speed=speed==1?10:speed==10?60:speed==60?100:1;return;}
    if(k==SDLK_TAB||k==SDLK_Q||k==SDLK_E){setTab(tab+(k==SDLK_Q?-1:1));return;}
    if(k==SDLK_P){paused=!paused;return;}
    if(k==SDLK_SPACE||(tab==0&&k==SDLK_RETURN)){
        visit(selection,k==SDLK_SPACE?employees[selection].room:place);return;
    }
    if(zeitung::input(k,h,v))return;
    if(!tab){
        if(h||v||k==SDLK_D)zeitung::track=false;
        if(k==SDLK_D)inside=false;
        if(k==SDLK_D){follow=!follow;panX=panY=0;if(!viewOptions.calm())scale=follow?1.7f:1.f;}
        if(k==SDLK_EQUALS||k==SDLK_KP_PLUS||k==SDLK_PLUS)zoom(1);
        if(k==SDLK_MINUS||k==SDLK_KP_MINUS)zoom(-1);
        if(h||v){
            follow=false;place=clamp(place/10+v,0,9)*10+clamp(place%10+h,0,9);
            panX=panY=0;
        }
        if(k==SDLK_A||k==SDLK_W||k==SDLK_S||k==SDLK_F){
            follow=false;panX=clamp(panX+36*((k==SDLK_A)-(k==SDLK_F)),-410.f,410.f);
            panY=clamp(panY+30*((k==SDLK_W)-(k==SDLK_S)),-190.f,190.f);
        }
    }
    if(tab==1&&v){do{peer=(peer+v+100)%100;}while(peer==selection);}
    if(tab==2&&v)cursor=(cursor+v+6)%6;
    if(tab==3||tab==4){
        page=clamp(page+v,0,256);
        if(h){filter=(filter+h+4)%4;page=0;}
    }else if(h&&tab){
        selection=(selection+h+100)%100;if(peer==selection)peer=(selection+1)%100;
    }
    if(k==SDLK_PAGEUP||k==SDLK_PAGEDOWN){
        selection=(selection+(k==SDLK_PAGEUP?99:1))%100;
        place=employees[selection].room;peer=(selection+1)%100;zeitung::track=true;
        follow=false;panX=panY=0;
    }
    if(tab==2&&k==SDLK_RETURN)(leisure?daily:career)(cursor+1,selection);
    if(k>=SDLK_1&&k<=SDLK_6){
        if(tab==2)(leisure?daily:career)(int(k-SDLK_1)+1,selection);
        if(tab==3&&k<=SDLK_3)decide(int(k-SDLK_1));
    }
}
float px(int i){return 435+panX+44*scale*((i%10-i/10)-(scale>1.1f?place%10-place/10:0));}
float py(int i){return 354+panY+21*scale*((i%10+i/10)-(scale>1.1f?place%10+place/10:9));}
float cityX[100]{},cityY[100]{};
void click(float u,float v,int b){
    if(v<75&&u>1040){key(SDLK_ESCAPE);return;}
    if(v>=78&&v<125){setTab(clamp(int(u/142),0,8));return;}
    if(v>=650){SDL_Keycode btn[]={SDLK_PAGEUP,SDLK_PAGEDOWN,SDLK_P,SDLK_F6,SDLK_SPACE,SDLK_TAB};key(btn[clamp(int(u/213),0,5)]);return;}
    if(!tab){
        if(v>590){key(SDLK_I);return;}
        if(inside&&u<880){if(u>=270&&u<=775&&v>=437&&v<=499)key(SDLK_RETURN);return;}
        if(u>=880){
            key(v<440?SDLK_D:v<510?(u<1070?SDLK_MINUS:SDLK_PLUS):SDLK_RETURN);return;
        }
        for(int i=0;i<100;i++){
            if(abs(cityX[i]-u)<6*scale&&abs(cityY[i]-6*scale-v)<9*scale){
                selection=i;zeitung::focusPerson();return;
            }
        }
        zeitung::track=false;
        float best=1e6f;int found=0;
        for(int i=0;i<100;i++){float cost=abs(px(i)-u)+2*abs(py(i)-v-9*scale);if(cost<best){best=cost;found=i;}}
        if(best<53*scale){follow=false;place=found;panX=panY=0;if(b==SDL_BUTTON_RIGHT)key(SDLK_RETURN);}
    }
    if(tab==6&&v>=179&&(v<554||(v<595&&u<640))){
        int n=v>=554?16:(u>=646?8:0)+int((v-179)/47);
        if(zeitung::chosen!=n)zeitung::pending=-1;
        zeitung::chosen=n;key(b==SDL_BUTTON_RIGHT?SDLK_X:SDLK_RETURN);return;
    }
    if(tab==7&&v>130)key(u<640?SDLK_LEFT:SDLK_RIGHT);
    if(tab==8&&v>130)key(SDLK_RETURN);
    if(tab==2&&u>=615&&v>=130&&v<184){key(SDLK_R);return;}
    if(tab==1&&v>590){key(u<640?SDLK_RETURN:SDLK_F);return;}
    if(tab==1&&u>=25&&u<825&&v>=145&&v<585){
        int k=int((v-145)/44)*10+int((u-25)/80);if(k!=selection)peer=k;
    }
    if(tab==2&&u>615&&v>=184&&v<544){cursor=int((v-184)/60);key(SDLK_RETURN);}
    if(tab==3&&v>=197&&v<256)decide(clamp(int(u/425),0,2));
    if((tab==3||tab==4)&&v>265)key(u<640?SDLK_UP:SDLK_DOWN);
}
constexpr C mint=0x63efd0,blue=0x203953,navy=0x162338;
void txt(string s,int u,int v,int size,C color,int width){label(s,u,v,size,color,1,0,width);}
void button(int x,int y,int w,int h,string title,bool on=false){
    box(x,y,w,h,on?gold:blue);txt(title,x+w/2,y+h/2,18,on?ink:milk,w-15);
}
string caption;
int mood(int i){
    if(employees[i].need>75)return -1;
    auto& m=leben::view.values[i];
    if(m.distress>.6||people::state.staff[i].trust<30)return -2;
    if(data.morale>72||m.initiative>.7)return 1;
    return 0;
}
#include "zeitungsbild200.hpp"
void city(){
    if(zeitung::track)place=employees[selection].room;
    bool night=data.minutes<360||data.minutes>=1200;
    box(0,125,880,466,night?0x11283a:0x295970);
    SDL_Rect clip{0,125,880,466},old{};bool restore=SDL_RenderClipEnabled(r);SDL_GetRenderClipRect(r,&old);SDL_SetRenderClipRect(r,&clip);
    if(scale<=1.1f){
        oval(82,181,28,28,night?milk:gold);
        if(night)oval(93,174,25,25,0x11283a);
        for(int i=0;i<34;i++){
            int y=332+abs(17-i)*10-i*41%62;
            box(i*26,y,25,595-y,night?0x162338:0x214559);
            for(int j=0;j<4;j++)box(i*26+6,y+9+12*j,10,5,night&&(i+j)%3==0?0xcaaa67:0x30546a);
        }
    }
    int pop[100]{};
    for(auto& e:employees)pop[e.room]++;
    constexpr C shades[]={0x508acc,0xce654f,0x68bb98,0x9166bf,0xce9052};
    for(int i=0;i<100;i++)build160::diamond(px(i),py(i),45*scale,0x314757);
    for(int i=0;i<100;i++){
        float x=px(i),y=py(i),z=scale;
        if(x< -140||x>1020||y<30||y>770)continue;
        float h=z*(9+i*7%16);
        build160::diamond(x,y,39*z,i==place?gold:data.weather==2?milk:night?0x235556:0x4d966e);
        oval(x+5*z,y+4*z,27*z,11*z,ink,96);
        build160::block(x,y,25*z,h,shades[(i/10+i)%5]);
        if(i%3==0){
            line(x-29*z,y,x-29*z,y-7*z,2*z,ink);
            oval(x-29*z,y-8*z,4*z,6*z,0x338a54);
        }
        if(i%7==0){
            line(x+13*z,y-h,x+13*z,y-h-10*z,2*z,ink);
            oval(x+13*z,y-h-10*z,2*z,2*z,red);
        }
        if(i==place){
            float top=y-h-14*z;
            build160::diamond(x,top,9*z,gold);
            line(x,y-h-5*z,x,top,2*z,gold);
        }
        for(int j=0;j<3;j++)box(x+(j*7+3)*z,y-h+(j*3+2)*z,4*z,5*z,night&&pop[i]?gold:ink);
        if(i<12&&build160::state.wear[i]>=90)txt("!",int(x),int(y-h-4),15,red,18);
        if(pop[i])txt(to_string(pop[i]),int(x),int(y-h),14,ink,40);
    }
    if(!viewOptions.calm())for(int j=0;j<7;j++){
        float u=fmod(t*.6f+j*1.72f,10.f);
        int start=(j*3%10)*10;float x=px(start)+(u-.53f)*44*scale,y=py(start)+(u+.45f)*21*scale;
        box(x,y,(j==0?21:11)*scale,6*scale,j?gold:red);box(x+scale,y-3*scale,6*scale,4*scale,milk);
    }
    int stack[100]{};
    for(int i=0;i<100;i++){
        int id=employees[i].room,n=stack[id]++;
        float x=px(id)+scale*(6*(n%6)-22),y=py(id)+scale*(9+3*(n/6));
        if(travelled&&!viewOptions.calm()&&previousRoom[i]!=id&&speed<60){
            float pending=1-clamp(worldAccumulator,0.f,1.f);
            x+=pending*(px(previousRoom[i])-px(id));
            y+=pending*(py(previousRoom[i])-py(id));
        }
        cityX[i]=x;cityY[i]=y;
        if(x<0||x>875||y<125||y>590)continue;
        float z=scale;
        if(travelled&&previousRoom[i]!=id&&(i==selection||i%12==1)){
            bool bus=zeitung::transit()&&abs(previousRoom[i]-id)>1;
            bool van=world.crew[i].task==DutyWork;
            C paint=bus?gold:van?red:0x42c8ee;int seats=bus?5:van?2:4;
            int width=seats*5+4;
            box(x-width*z,y-10*z,width*z,10*z,paint);
            for(int w=0;w<seats;++w)box(x-(width-2-5*w)*z,y-8*z,4*z,4*z,milk);
            for(float q:{3.f,float(width-3)})oval(x-q*z,y,2*z,2*z,ink);
        }
        if(i==selection||scale>1.6f)actor(i,x,y,.13f*scale,1,viewOptions.calm()?0:employees[i].moving*sin(t*12+i),0,0,false,false,false,0,0,mood(i));
        else oval(x,y,3,3,accents[i%4]);
        if((data.weather==1||data.weather==3)&&previousRoom[i]!=id&&(i==selection||z>1.6f)){
            line(x+3*z,y-5*z,x+3*z,y-17*z,z,ink);
            oval(x+3*z,y-16*z,8*z,3*z,accents[i%4]);
        }
    }
    if(data.weather&&!viewOptions.calm())for(int i=0;i<64;i++){
        float x=float(i*179%874),y=125+fmod(i*53+t*(data.weather==2?35:140),465.f);
        line(x,y,x-2,y+(data.weather==2?2:9),1,pale);
    }
    SDL_SetRenderClipRect(r,restore?&old:nullptr);
    box(884,131,384,461,navy);
    txt(names[place],1075,163,26,gold,350);
    txt(to_string(pop[place])+tr(" vor Ort"," on site"),1075,198,18,mint,350);
    if(zeitung::session(selection))zeitung::portrait(selection,959,309);
    else actor(selection,1070,306,.95f,1,0,0,0,false,false,false,0,0,mood(selection));
    broadcast::marathon::trophy(selection,1200,259);
    txt(roles[selection].name,1075,331,21,milk,358);
    txt(names[employees[selection].room],1075,361,18,pale,355);
    button(900,385,350,48,follow?tr("D   Regie aktiv","D   Auto camera"):tr("D   Regie starten","D   Start director"),follow);
    button(900,449,166,45,"−");button(1080,449,170,45,"+");
    button(900,510,350,62,tr("Enter   Gebäude betreten","Enter   Enter building"));
    if(inside){
        box(56,170,760,369,ink,248);box(61,175,750,63,blue);
        txt(names[place],433,205,27,gold,710);
        for(int i=0;i<5;i++){
            int u=89+i*142;box(u,260,116,88,blue);box(u+4,264,108,78,night?0x273b61:0x84bfd5);
            box(u+56,264,4,78,navy);box(u+4,309,108,3,navy);
        }
        box(61,349,750,185,0x29394d);
        for(int i=0;i<9;i++)line(89+i*81,350,68+i*91,534,2,navy);
        int n=0;
        for(int k=0;k<100&&n<7;k++)if(employees[k].room==place&&k!=selection){
            actor(k,112+n*95,409,.7f,1,0,0,0,false,false,false,0,0,mood(k));++n;
        }
        if(!n)txt(tr("Niemand da. Der Kaffee ist Zeuge.","Empty. The coffee saw everything."),430,381,18,milk,670);
        actor(selection,170,515,1,1,0,0,0,false,false,false,0,0,mood(selection));
        button(270,437,505,62,string("Enter   ")+tasks[place],true);
        caption=tr("I   Gebäudekarte schließen     •     Enter   Aktion vor Ort","I   Close room preview     •     Enter   Act on site");
    }else if(follow&&!journal.log.empty())caption="I   "+tr("Gebäudekarte","Room preview")+"   •   "+headline(journal.log.back());
    else caption=tr("Pfeile   Gebäude   •   A / F / W / S   Kamera   •   D   Regie   •   I   Gebäudekarte","Arrows   Building   •   A / F / W / S   Pan   •   D   Director   •   I   Room preview");
}


void network(){
    int a=selection;
    if(a==peer)peer=(a+1)%100;
    auto& p=people::state.staff[a];auto& q=people::state.staff[peer];
    auto color=[&](int i)->C{
        if(i==a)return gold;
        if(p.mentor==i||people::state.staff[i].mentor==a)return 0xffc33e;
        int n=relation(a,i);
        if(n<0)return red;
        if(n>=6)return mint;
        if(n)return accents[1];
        if(p.hobby>=0&&p.hobby==people::state.staff[i].hobby)return 0xc892ff;
        return pale;
    };
    for(int i=0;i<100;i++)if(i!=a&&color(i)!=pale)
        line(65+a%10*80,167+a/10*44,65+i%10*80,167+i/10*44,i==peer?5:1,color(i));
    for(int i=0;i<100;i++){
        int x=65+i%10*80,y=167+i/10*44;
        if(i==peer)oval(x,y,21,21,milk);
        oval(x,y,16,16,color(i));txt(to_string(i+1),x,y,15,ink,30);
    }
    auto& bond=pairFor(a,peer);
    int score=relation(a,peer);
    box(840,140,423,440,navy);
    actor(a,956,269,1,1,0,0,0);actor(peer,1149,269,1,-1,0,0,0);
    txt(roles[a].name+"  /  "+roles[peer].name,1051,302,19,gold,397);
    txt(p.mentor==peer||q.mentor==a?tr("Mentorat","Mentorship"):score<0?tr("Rivalität","Rivalry"):score>=6?tr("Freundschaft","Friendship"):score?tr("Zusammenarbeit","Cooperation"):p.hobby>=0&&p.hobby==q.hobby?tr("Gemeinsames Hobby","Shared hobby"):tr("Neutral","Neutral"),1051,342,22,color(peer),400);
    txt(tr("Hilfe   ","Help   ")+to_string(bond.helps)+tr("    Streit   ","    Conflict   ")+to_string(bond.rows),1051,388,20,milk,399);
    txt(tr("Einfluss auf Hilfsbereitschaft   ","Help modifier   ")+to_string(score),1051,430,18,mint,395);
    txt(bond.helps+bond.rows?tr("Zuletzt an Tag ","Last seen on day ")+to_string(bond.last+1)+"  •  "+names[bond.room]:tr("Keine Begegnung gespeichert","No encounters recorded"),1051,474,17,pale,390);
    txt(tr("Gold   Mentor     Lila   Hobby","Gold   Mentor     Purple   Hobby"),1051,517,17,milk,394);
    txt(tr("Rot   Streit     Grün   Freunde     Blau   Team","Red   Conflict     Green   Friends     Blue   Team"),1051,552,16,milk,401);
    caption=score<0?tr("Enter   Rivalenduell   /   F   KI-Duell   •   ↑ ↓   Rivalen wählen","Enter   Rival duel   /   F   CPU duel   •   ↑ ↓   Choose rival"):tr("← →   Person   •   ↑ ↓ oder Klick   Verbindung auswählen","← →   Employee   •   ↑ ↓ or click   Select connection");
}
void fileView(){
    int a=selection;auto& p=people::state.staff[a];
    box(18,143,565,435,navy);
    actor(a,300,297,1.3f,1,0,0,0,false,false,false,0,0,mood(a));
    txt(roles[a].name,300,327,25,gold,520);
    txt(p.fired?(journal.successor[a]?tr("Ruhestand","Retired"):tr("Extern","External")):people::titles[p.rank],300,367,24,milk,515);
    txt(tr("Konto   ","Account   ")+to_string(p.cash)+" €    •    "+tr("Lohn   ","Pay   ")+to_string(data.salary)+" €",300,414,21,mint,520);
    txt(tr("Vertrauen   ","Trust   ")+to_string(p.trust)+" / 50     "+tr("Können   ","Skill   ")+to_string(p.skill)+" / "+to_string(min(100,10*(p.rank+1))),300,453,19,milk,520);
    txt(tr("Wohnung   ","Flat   ")+(p.property&8?"✓":"–")+tr("     Auto   ","     Car   ")+(p.property&32?"✓":"–"),300,501,19,pale,513);
    txt(tr("Erschöpfung   ","Fatigue   ")+to_string(employees[a].need)+" %    "+(p.leave>data.elapsedDays?tr("Im Urlaub","On leave"):""),300,541,18,gold,525);
    string actions[]={tr("Zusatzdienst  •  Lohn und +1 Können","Extra shift  •  pay and +1 skill"),tr("Kurs  •  120 € für +5 Können","Class  •  €120 for +5 skill"),tr("Beförderung beantragen","Request promotion"),tr("Wohnung  •  3.000 €","Flat  •  €3,000"),tr("Auto  •  4.800 €","Vehicle  •  €4,800"),tr("Urlaub  •  450 €","Vacation  •  €450")};
    button(616,131,637,44,leisure?tr("R   Zur Karriere","R   Career"):tr("R   Alltag und Vertrag","R   Daily life and contract"));
    if(leisure){
        actions[0]=tr("Wohnung besuchen   •   Erholen","Go home   •   Rest");
        actions[1]=tr("Auto in der Tiefgarage starten","Drive from the garage");
        actions[2]=tr("Stadion   •   Sport für 30 €","Stadium   •   Sports for €30");
        actions[3]=tr("Schichtvertrag wechseln   /   Jetzt   ","Change shift   /   Current   ")+(p.shift<0?"Flex":two(p.shift*8)+":00");
        actions[4]=p.leave>data.elapsedDays?tr("Urlaubsinsel besuchen","Visit resort"):tr("Urlaub buchen   •   450 €","Book holiday   •   €450");
        actions[5]=p.fired&&journal.successor[a]?tr("Nachfolge   ","Successor   ")+roles[journal.successor[a]-1].name:tr("Ruhestand planen   •   ab Teamleitung","Retire   •   Team lead or higher");
    }
    for(int i=0;i<6;i++)button(616,184+60*i,637,54,to_string(i+1)+"   "+actions[i],cursor==i);
    caption=leisure?tr("R   Karriere    /    Rivalenduelle    •    Siege    ","R   Career    /    Rival duels    •    Wins    ")+to_string(journal.wins[a])+tr("   Niederlagen    ","   Losses    ")+to_string(journal.losses[a]):tr("← →   Person   •   ↑ ↓   Auswahl   •   Enter   Ausführen   •   Kurs und Zusatzdienst je einmal täglich","← →   Employee   •   ↑ ↓   Select   •   Enter   Apply   •   Class and extra shift once per day");
}
void newsView(){
    auto& j=journal;
    string ranges[]={tr("Alle","All"),tr("Tag","Day"),tr("Woche","Week"),tr("Jahr","Year")};
    int days[]={0,1,7,365};
    int y=tab==3?270:200;
    if(tab==3){
        if(j.pending>=0){
            txt(issue(j.pending)+"   /   "+names[j.site],640,162,22,gold,1200);
            button(21,198,394,54,tr("1   Soforthilfe   ","1   Fund   ")+to_string(price(j.pending))+" €");
            button(436,198,405,54,tr("2   Team   •   mehr Erschöpfung","2   Team   •   more fatigue"));
            button(861,198,395,54,tr("3   Vertagen   •   Moral sinkt","3   Defer   •   morale drops"));
        }else txt(tr("Der tägliche Postwahnsinn    •    Neue Entscheidung um 08:00 Uhr","The Daily Mailstorm    •    New decision at 08:00"),640,194,26,gold,1200);
    }else txt(tr("Tagesrekord   ","Daily record   ")+to_string(j.best)+tr(" Briefe    •    Entscheidungen   "," letters    •    Decisions   ")+to_string(j.total),640,161,22,gold,1100);
    int count=0,rows=tab==3?7:9;
    for(auto it=j.log.rbegin();it!=j.log.rend();++it){
        Event e=*it;if(days[filter]&&e.day<=data.elapsedDays-days[filter])continue;
        int row=count++-page*rows;
        if(row<0||row>=rows)continue;
        int v=y+row*43;
        box(21,v,1235,39,row%2?navy:blue);
        txt("T"+to_string(e.day+1)+"   "+two(e.minute/60)+":"+two(e.minute%60),135,v+19,17,pale,208);
        txt(headline(e),626,v+19,18,e.type==1?accents[0]:milk,760);
        txt(names[e.room],1128,v+19,17,mint,221);
    }
    int pages=max(1,(count+rows-1)/rows);
    if(page>=pages)page=pages-1;
    if(!count)txt(tr("Die Redaktion wartet auf die erste Meldung.","The newsroom awaits the first story."),640,413,19,pale,850);
    caption="← →   "+ranges[filter]+"    ↑ ↓   "+to_string(page+1)+" / "+to_string(pages)+tr("   •   Offene Entscheidung um Mitternacht automatisch","   •   Pending choice resolved at midnight");
}
void monitor(){
    auto& q=leben::view.values[selection];
    int active=0,contacts=0,rivals=0;
    for(auto& m:leben::view.values)active+=m.steps>0&&m.pulse>0;
    for(auto& b:journal.pairs){contacts+=(b.rows||b.helps);rivals+=b.rows*3>b.helps*2;}
    txt(roles[selection].name+"    •    "+names[employees[selection].room],640,165,25,gold,1160);
    string titles[]={"TATARUS",tr("Verbindungen","Contacts"),tr("Rivalitäten","Rivals"),tr("Puls","Pulse"),tr("Synapsen","Synapses"),tr("Episoden","Episodes"),tr("Initiative","Initiative"),tr("Belastung","Distress"),tr("Vorsicht","Caution"),tr("Budget","Budget"),tr("Briefe","Letters"),tr("Moral","Morale")};
    string values[]={to_string(active)+" / 100",to_string(contacts)+" / 4950",to_string(rivals),to_string(int(q.pulse)),to_string(q.synapses),to_string(q.episodes),to_string(int(q.initiative*100))+" %",to_string(int(q.distress*100))+" %",to_string(int(q.caution*100))+" %",to_string(data.budget)+" €",to_string(data.output),to_string(data.morale)+" %"};
    for(int i=0;i<12;i++){
        int x=38+402*(i%3),y=202+i/3*95;
        box(x,y,390,84,blue);txt(titles[i],x+195,y+23,18,pale,366);txt(values[i],x+195,y+56,25,mint,366);
    }
    caption=tr("← →   Organismus wechseln   •   Werte des letzten TATARUS-Abbilds","← →   Select organism   •   Last TATARUS snapshot");
}
void draw(){
    box(0,0,1280,720,ink);
    txt(tr("FIRMENSTADT","COMPANY TOWN"),201,39,31,gold,382);
    txt(timeText()+"   /   "+weatherNames[data.weather]+"   /   "+to_string(speed)+"×",690,39,21,milk,560);
    button(1050,13,215,53,tr("Esc   Zurück","Esc   Back"));
    string tabs[]={tr("Stadt","Town"),tr("Beziehungen","Relations"),tr("Karriere","Career"),tr("E-POST LIVE","E-POST LIVE"),tr("Chronik","History"),tr("Messwerte","Monitor"),"Investitionen","E-POST TIMES","Training"};
    for(int i=0;i<9;i++)button(4+i*142,78,137,47,tabs[i],i==tab);
    switch(tab){case 0:city();break;case 1:network();break;case 2:fileView();break;case 3:case 4:newsView();break;case 6:zeitung::investments();break;case 7:zeitung::newspaper();break;case 8:zeitung::coaching();break;default:monitor();}
    txt(status.empty()?caption:status,640,618,20,gold,1210);
    string footer[]={tr("‹   Person","‹   Staff"),tr("Person   ›","Staff   ›"),paused?tr("P   Weiter","P   Resume"):tr("P   Pause","P   Pause"),tr("F6   Tempo","F6   Speed"),tr("Leertaste   Spielen","Space   Play"),tr("Tab   Weiter","Tab   Next")};
    for(int i=0;i<6;i++)button(4+i*213,650,207,58,footer[i],i==2&&paused);
}
}
