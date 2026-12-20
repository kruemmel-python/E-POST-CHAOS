#pragma once
void senses(float);
#include "fonds170.hpp"
namespace board {
constexpr const char* tabs[]={"Finanzen","Investieren","Aufträge","Fuhrpark","Forschung","Standorte","Autonomie","Konkurrenz","Kaffee","Personal","Privatleben","Betriebsrat","Nachrichten","Erfolge","Bauverwaltung","Campus","Szenarien","Mini-Spiele","Lagebericht","Teamleitung","Zukunftsfonds","KR Research Labs","Weltmarkt","Jahresbericht"};
constexpr const char* modes[]={"Vom Praktikanten zum Vorstand","Der Firmenmogul","Der Sanierer","Beliebtester Chef","100 Tage Chaos","TATARUS übernimmt","Schlechtester Chef","Konzernkrieg","Freies Wirtschaftsspiel","Gemeinsame Geschäftsführung","Urlaubsinsel"};
constexpr const char* missions[]={"Befördere deinen Schützling bis Rang 10.","Besitze 5 Standorte und 5 Millionen Euro.","Tilge 100.000 € neue Schulden und spare 50.000 € an.","Halte 30 Tage lang 95 % Moral bei positiver Kasse.","Überstehe 100 Tage täglicher Pannen ohne Zahlungsstau.","Beobachte 30 Tage mit Strategie TATARUS.","Überlebe 7 Tage mit weniger als 30 % Moral und Gewinn.","Übernimm alle sechs Konkurrenten.","Links verringert und rechts erhöht die Kasse um 100.000 €.","Online/Vorstand.py starten. Ziel sind 20 gemeinsame Beschlüsse.","365 Tage Autonomie. Am Ende entscheidet der Vorstand über deinen Urlaub."};
constexpr const char* games[]={"Bewerbungsgespräch","Finanzamt-Finale","Kaffee-Katastrophe","Serverraum-Inferno","Gabelstapler-Wahnsinn","Meeting-Survival","Inventur-Insanity","Tarif-Terror","Büro-Umbau","Vorstand gegen Belegschaft"};
struct Progress {
    int mode=-1,days=0,streak=0,champion=0,done=0,remote=0,base=0;
    int leader[4]={36,1,3,devId},allowance[4]={5000,5000,5000,5000},spent[4]{},delegated[4]{};
    int votes=0;
} progress;
bool mapView=false,open=false,protectedFile=false;
int tab=18,row=0,confirm=-1,priorSpeed=1;
float saveAt=0,nextSync=0;
struct Snapshot {
    economy::State money;
    people::State staff;
    build160::State land;
    Progress game;
    funds::State future{};
};
static_assert(std::is_trivially_copyable_v<Snapshot>);
unsigned checksum(const Snapshot& s,size_t length=sizeof(Snapshot)){
    unsigned hash=2166136261u;
    auto bytes=reinterpret_cast<const unsigned char*>(&s);
    for(size_t j=0;j<length;j++)hash=(hash^bytes[j])*16777619u;
    return hash;
}
bool valid(const Snapshot& s){
    if(!funds::valid(s.future)||!economy::valid(s.money)||!people::valid(s.staff))return false;
    for(int i=0;i<12;i++)if(unsigned(s.land.level[i])>unsigned(build160::lots[i].cap)||unsigned(s.land.wear[i])>100)return false;
    const auto& g=s.game;
    for(int k:g.leader)if(unsigned(k)>=100)return false;
    for(int k:g.allowance)if(unsigned(k)>100000)return false;
    for(int k:g.spent)if(unsigned(k)>100000)return false;
    return g.mode>=-1&&g.mode<11&&unsigned(g.champion)<100&&unsigned(g.days)<10000001&&unsigned(g.streak)<10000001&&unsigned(g.remote)<=1000000000;
}
fs::path location(){return saveFile.parent_path()/"Konzern160.bin";}
bool readState(fs::path p,Snapshot& s){
    std::ifstream in(p,std::ios::binary);
    unsigned tag=0,sum=0;
    if(!in.read(reinterpret_cast<char*>(&tag),4)||(tag!=0x16000001u&&tag!=0x17000001u))return false;
    size_t length=tag==0x16000001u?offsetof(Snapshot,future):sizeof s;
    s.future={};
    return in.read(reinterpret_cast<char*>(&sum),4)&&in.read(reinterpret_cast<char*>(&s),length)
        &&in.peek()==EOF&&sum==checksum(s,length)&&valid(s);
}
bool persist(){
    if(protectedFile||firm::bad||firm::modded||saveFile.empty()||firm::testing)return false;
    auto p=location(),tmp=p;tmp+=".tmp";
    Snapshot snap{economy::state,people::state,build160::state,progress,funds::state};
    if(!valid(snap))return false;
    unsigned tag=0x17000001u,sum=checksum(snap);
    std::ofstream out(tmp,std::ios::binary);
    out.write(reinterpret_cast<char*>(&tag),4).write(reinterpret_cast<char*>(&sum),4).write(reinterpret_cast<char*>(&snap),sizeof snap);out.close();
    if(!out)return false;
    std::error_code ec;
    if(fs::exists(p,ec)&&!CopyFileW(p.c_str(),(p.wstring()+L".bak").c_str(),FALSE))return false;
    return MoveFileExW(tmp.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
void close(){
    if(open)speed=priorSpeed;
    games160::running=false;open=false;confirm=-1;
}
void load(){
    close();protectedFile=false;saveAt=0;
    Snapshot s{};
    auto path=location();std::error_code ec;
    if(!saveFile.empty()&&fs::exists(path,ec)){
        if(!readState(path,s)){
            s=Snapshot{};protectedFile=true;
            note="Konzernakte beschädigt. Bitte Sicherung wiederherstellen.";
        }
    }else if(!firm::testing&&!firm::bad&&!saveFile.empty()&&fs::exists(firm::location(),ec)){
        auto bak=firm::location();bak+=".vor160";
        if(!fs::exists(bak,ec)&&!CopyFileW(firm::location().c_str(),bak.c_str(),TRUE)){
            protectedFile=true;note="Sicherung vor der Übernahme fehlgeschlagen";
        }
    }
    economy::state=s.money;people::state=s.staff;build160::state=s.land;progress=s.game;funds::state=s.future;
}
void show(){
    if(online::inRoom()||firm::testing||protectedFile){note="Lokales, intaktes Firmenprofil erforderlich";return;}
    priorSpeed=speed;open=true;tab=18;row=0;confirm=-1;nextSync=0;
}
void delegate(){
    auto& p=progress;
    for(int i=0;i<4;i++){
        int k=p.leader[i];
        if(!p.delegated[i]||people::absent(k))continue;
        int cost=0;
        if(!i&&data.faults)cost=450;
        if(i==1&&data.stock<=20)cost=250;
        if(i==2&&data.morale<50&&data.breaks<6)cost=500;
        if(i==3&&data.science<10)cost=1250;
        if(!cost||p.spent[i]+cost>p.allowance[i]||data.budget-cost<economy::state.reserve)continue;
        if(leben::view.values[k].distress>.8&&data.minutes%180)continue;
        p.spent[i]+=cost;data.budget-=cost;
        if(i==0)data.faults=0;
        if(i==1)data.stock+=25;
        if(i==2)++data.breaks;
        if(i==3)++data.science;
        report(roles[k].name+" bewilligt "+to_string(cost)+" € für die Abteilung.");
    }
}
void tick(int goods){
    auto& p=progress;
    if(!data.minutes)for(int& n:p.spent)n=0;
    delegate();
    people::tick(goods);
    if(!data.minutes)roster::plan();
    build160::tick(goods,roster::service);
    funds::tick(goods);
    economy::tick(goods,true);
    if(p.mode<0||data.minutes||p.done&(1<<p.mode))return;
    ++p.days;
    bool ok=false;
    switch(p.mode){
    case 0:ok=people::state.staff[p.champion].rank>=9;break;
    case 1:ok=std::popcount(unsigned(economy::state.sites))>=5&&data.budget>=5000000;break;
    case 2:ok=!economy::state.debt&&!economy::state.arrears&&data.budget>=50000;break;
    case 3:p.streak=data.morale>=95&&data.budget?p.streak+1:0;ok=p.streak>=30;break;
    case 4:data.faults=min(100,data.faults+1+int(scramble(data.elapsedDays)%3));p.streak=economy::state.arrears?0:p.streak+1;ok=p.streak>=100;break;
    case 5:p.streak=economy::state.strategy==7?p.streak+1:0;ok=p.streak>=30;break;
    case 6:p.streak=data.morale<30&&data.budget>p.base?p.streak+1:0;p.base=data.budget;ok=p.streak>=7;break;
    case 7:ok=economy::state.taken>=6;break;
    case 9:ok=p.remote>=20;break;
    case 10:
        if(p.days>=365){ok=true;p.votes=data.budget>p.base&&data.morale>=65?1:2;}
        break;
    }
    if(ok){p.done|=1<<p.mode;report(string("Ziel erreicht! ")+modes[p.mode]);announcements.push_back(modes[p.mode]);}
}
int count(int page){
    if(page==24)return 2;
    if(page>=20)return funds::count(page);
    if(page<=8)return economy::count(page);
    if(page<=13)return people::count(page);
    if(page<=15)return build160::count(14);
    return page==16?11:page==17?10:page==18?8:12;
}
string text(int page,int i,bool help=false){
    auto& p=progress;
    if(page==24)return i?"Betriebssport • 1.500 € für 8 Moral":"Aufwärmrunde • 500 € für 3 Moral";
    if(page>=20)return funds::text(page,i,help);
    if(page==6&&help&&i==0)return "Aktiv • Campus stellt für 350 € je Stelle ein und verteilt die Schicht. Manuell stoppt dies.";
    if(page==6&&help&&i==5)return "Wartung • Störungen, Fahrzeuge und Campusgebäude ab 90 % Verschleiß.";
    if(page<=8)return help?economy::detail(page,i):economy::line(page,i);
    if(page==9&&i==5&&!help){
        int code=roster::roomCode[people::state.selected];
        if(code)return string("Campus   /   ")+names[code-1]+"   •   automatisch";
    }
    if(page<=13)return help?people::detail(page,i):people::line(page,i);
    if(page<=15)return help?build160::detail(14,i):build160::line(14,i);
    if(page==16){
        if(help)return missions[i];
        return string(p.mode==i?"AKTIV    ":"")+modes[i]+((p.done>>i)&1?"   /   Erreicht":"");
    }
    if(page==17)return help?"Enter   Selbst spielen      /      F6   Delegieren":games[i];
    if(page==19){
        int j=i/3;
        const char* teams[]={"IT","Logistik","Personal","Forschung"};
        const char* rolesHelp[]={"Repariert Störungen.","Kauft Kaffee ein.","Schafft zusätzliche Pausen.","Steigert die Forschung."};
        if(help)return string(rolesHelp[j])+"   Tagesausgaben "+to_string(p.spent[j])+" €";
        return string(teams[j])+"    /    "+(i%3==0?roles[p.leader[j]].name:i%3==1?"Tageslimit "+to_string(p.allowance[j])+" €":p.delegated[j]?"Delegiert":"Manuell");
    }
    const auto& m=moraleReport;
    if(i==0)return p.mode<0?"Szenario wählen":string(modes[p.mode])+"   Tag "+to_string(p.days)+"   Serie "+to_string(p.streak);
    if(help&&i==0&&p.mode>=0)return missions[p.mode];
    if(i==1)return "Moral   "+to_string(data.morale)+" %   /   Ziel "+(m.target<0?string("ausstehend"):to_string(m.target)+" %");
    if(i==2)return "Kaffee   "+to_string(data.stock)+"   /   Vorratseffekt "+(data.stock?"0":"−22");
    if(i==3)return "Lohneffekt   "+to_string(2*(data.salary-15))+"   /   Pauseneffekt "+to_string(5*(data.breaks-2));
    if(i==4)return "Ausfälle   "+to_string(data.faults)+"   /   Erschöpft "+to_string(m.exhausted);
    if(i==5)return "Automatik   "+string(economy::plans[economy::state.strategy]);
    if(i==6)return economy::line(0,8);
    return p.votes==1?"Urlaub verlängert. Torsten hat deine Mäuse verkauft.":p.votes==2?"Bitte sofort zurückkommen. Der Drucker hat Prokura.":"Vorstand   /   "+to_string(p.remote)+" gemeinsame Beschlüsse";
}

void selectPage(int page){
    mapView=false;tab=(page+24)%24;row=0;confirm=-1;note.clear();
}
void action(int page,int i,int d){
    if(i<0||i>=count(page)||protectedFile)return;
    const int oldLevel=page==14||page==15?build160::state.level[i]:0;
    if(page==23&&i==5){
        if(saveFile.empty()||firm::testing||online::inRoom())return;
        auto path=saveFile.parent_path()/"Bilanz170.csv",tmp=path;tmp+=".tmp";
        std::ofstream out(tmp);
        out<<"Tag;Saldo_EUR\n";
        auto& ledger=economy::state;
        for(int j=min(364,ledger.days);j>=0;j--)
            out<<ledger.days-j<<";"<<ledger.year[(ledger.days+365-j)%365]<<"\n";
        out.close();
        note=out&&MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)?
            funds::tr("Bilanz170.csv im Profilordner","Bilanz170.csv in profile folder"):funds::tr("Export fehlgeschlagen","Export failed");
        return;
    }
    if(page==24){
        int cost=i?1500:500;
        if(data.budget<cost||data.morale>=100)return;
        economy::post(9,-cost);data.morale=min(100,data.morale+(i?8:3));note=text(page,i);report(note);
    }
    else if(page>=20)funds::action(page,i,d);
    else if(page<=8)economy::act(page,i,d);
    else if(page<=13)people::act(page,i,d);
    else if(page<=15)build160::act(14,i,d);
    else if(page==16){
        auto& p=progress;
        if(i==8&&p.mode==8){data.budget=clamp(data.budget+d*100000,0,1000000000);}
        else{
            if(confirm!=i){confirm=i;note="Erneut bestätigen. Das Szenario verändert die laufende Firma.";return;}
            confirm=-1;
            if(i==2&&economy::state.debt>400000){note="Erst Kredit zurückzahlen.";return;}
            p.mode=i;p.champion=people::state.selected;p.days=p.streak=p.remote=p.votes=0;p.base=data.budget;
            p.done&=~(1<<i);
            if(i==2)economy::state.debt+=100000;
            if(i==4)economy::state.strategy=6;
            if(i==5||i==10)economy::state.strategy=7;
            if(i==7)economy::state.strategy=4;
            if(i==9)nextSync=0;
            note=missions[i];
        }
    }else if(page==17){games160::start(i,d<0);return;}
    else if(page==18){
        constexpr int links[]={16,11,8,9,14,6,0,12};
        selectPage(links[i]);return;
    }else{
        int j=i/3;auto& p=progress;
        if(i%3==0)p.leader[j]=(p.leader[j]+100+d)%100;
        if(i%3==1)p.allowance[j]=clamp(p.allowance[j]+d*500,0,100000);
        if(i%3==2)p.delegated[j]=!p.delegated[j];
    }
    if(page==6||page==9||page==14||page==15||page==16||(page==22&&i>=20)){
        bool expansion=(page==14||page==15)&&build160::state.level[i]>oldLevel;
        roster::plan(expansion);
        if(expansion)roster::service();
    }
    dirty=true;
}
void update(){
    if(games160::running){games160::update();return;}
    if(progress.mode!=9||nextSync>t||saveFile.empty()||firm::testing||online::inRoom())return;
    nextSync=t+.5f;
    auto root=saveFile.parent_path(),request=root/"Auftrag160.txt",path=root/"Vorstand.txt",tmp=root/"Vorstand.tmp";
    std::ifstream in(request);
    if(in){
        int page=0,i=0,d=0;string extra;
        bool legal=(in>>page>>i>>d)&&!(in>>extra)&&((page>=0&&page<=11&&page!=6)||(page>=20&&page<=22)||page==24)&&i>=0&&i<count(page)&&(d==1||d==-1);
        in.close();
        std::error_code ec;
        auto at=fs::last_write_time(request,ec);
        if(legal&&!ec&&DeleteFileW(request.c_str())&&fs::file_time_type::clock::now()-at<std::chrono::seconds(20)){
            auto prior=economy::state;auto hr=people::state;auto future=funds::state;int balance=data.budget,coffee=data.stock,spirit=data.morale;
            action(page,i,d);
            if(std::memcmp(&future,&funds::state,sizeof future)||data.budget!=balance||data.stock!=coffee||data.morale!=spirit||std::memcmp(&prior,&economy::state,sizeof prior)||std::memcmp(&hr,&people::state,sizeof hr))
                progress.remote=min(1000000000,progress.remote+1);
        }
    }
    std::ofstream out(tmp);
    out<<timeText()<<" / "<<data.budget<<" € / Moral "<<data.morale<<" % / Beschlüsse "<<progress.remote<<" / "<<note<<"\n";
    for(int p=0;p<25;p++)if(p<14||p>=20)for(int j=0;j<count(p);j++)out<<p<<"|"<<j<<"|"<<text(p,j)<<"\n";
    out.close();if(out)MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING);
    std::ofstream stats(root/"Kennzahlen170.tmp");
    stats<<data.elapsedDays<<" "<<data.minutes<<" "<<data.budget<<" "<<data.morale<<" "<<data.output<<" "<<progress.remote;
    stats.close();
    if(stats)MoveFileExW((root/"Kennzahlen170.tmp").c_str(),(root/"Kennzahlen170.txt").c_str(),MOVEFILE_REPLACE_EXISTING);
}
int dedicated(){
    wchar_t path[32768]{};
    auto n=GetEnvironmentVariableW(L"EPOST_BOARD_DIR",path,32768);
    if(!n||n>=32768)return 70;
    fs::path root(path);
    std::error_code ec;
    if(!root.is_absolute()||root!=fs::current_path(ec)||ec||root.filename()!=L"Vorstand170")return 71;
    std::ifstream config(root/"Dienst170.txt");
    int rate=0;string tag;
    if(!(config>>tag>>rate)||tag!="EPC170"||rate<1||rate>250)return 72;
    config.close();
    HANDLE lock=CreateFileW((root/"Lauf.lock").c_str(),GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(lock==INVALID_HANDLE_VALUE)return 73;
    if(!SDL_Init(0)){CloseHandle(lock);return 74;}
    saveFile=root/"Stempelpass.txt";home=root;firm::load();resetDay();
    if(firm::bad||protectedFile){CloseHandle(lock);SDL_Quit();return 75;}
    leben::open(root);
    panel=44;show();progress.mode=9;speed=rate;
    float checkpoint=0;
    while(!fs::exists(root/"Stopp170.txt",ec)&&!ec){
        t+=.1f;senses(.1f);
        if(t>=checkpoint){checkpoint=t+30;leben::commit();}
        SDL_Delay(100);
    }
    save();leben::close();CloseHandle(lock);SDL_Quit();
    return dirty?76:0;
}
void key(SDL_Keycode k,int h,int v){
    if(games160::running){games160::key(k,h,v);return;}
    if(k==SDLK_B){close();return;}
    if(k==SDLK_TAB||k==SDLK_Q||k==SDLK_E){selectPage(tab+(k==SDLK_Q?-1:1));return;}
    if(k==SDLK_F6&&tab!=17){speed=speed==1?10:speed==10?60:speed==60?100:speed==100?250:speed==250?1000:1;return;}
    if(k==SDLK_SPACE&&tab==5){mapView=!mapView;return;}
    if(k==SDLK_SPACE){speed=speed?0:(priorSpeed?priorSpeed:1);return;}
    if(v){row=(row+v+count(tab))%count(tab);confirm=-1;}
    if(k==SDLK_RETURN||h||(tab==17&&k==SDLK_F6))action(tab,row,k==SDLK_F6?-1:h?h:1);
}
int startRow(){return clamp(row-4,0,max(0,count(tab)-9));}
void click(float x,float y,int button){
    if(games160::running){games160::click(x,y,button);return;}
    if(y>=606&&y<650){
        if(x<278)selectPage(tab-1);
        else if(x>1030)selectPage(tab+1);
        else if(x<523)key(SDLK_SPACE,0,0);
        else if(x<768)key(SDLK_F6,0,0);
        else key(SDLK_RETURN,0,0);
        return;
    }
    if(y<90){if(x<290)selectPage(18);else if(x<625)selectPage(0);else if(x<880)selectPage(11);else selectPage(8);return;}
    if(tab==5&&mapView){int i=build160::worldHit(int(x),int(y));if(i>=0){row=i;mapView=false;}return;}
    if(tab==15){
        int i=build160::hit(int(x),int(y));if(i>=0){row=i;tab=14;}return;
    }
    if(x>=30&&x<408&&y>=105&&y<561){selectPage(int((y-105)/38)+(x>=219?12:0));return;}
    if(x>=420&&y>=135&&y<540){
        int i=startRow()+int((y-135)/45);
        if(i<count(tab)){
            if(row!=i){confirm=-1;row=i;}
            else action(tab,row,button==SDL_BUTTON_RIGHT?-1:1);
        }
    }
}
void draw(){
    constexpr C mint=0x65efcc,navy=0x1d334c,dim=0x192239;
    box(0,0,1280,720,0x10162a);
    stripe(27,24,252,57,gold);label(tabs[tab],154,52,24,0x12182b,1,0,225);
    label(to_string(data.budget)+" €",458,50,27,mint,1,0,298);
    label("Moral   "+to_string(data.morale)+" %",733,50,20,data.morale<40?red:milk,1);
    label("Kaffee   "+to_string(data.stock),943,50,19,data.stock?milk:red,1);
    stripe(1050,27,178,50,red);label("ESC   Zurück",1139,52,19,milk,1);
    if(games160::running){games160::draw();return;}
    if(tab==5&&mapView)build160::worldMap(row);
    else if(tab==15)build160::draw(row);
    else{
        for(int i=0;i<24;i++){
            int u=31+(i/12)*189,v=105+(i%12)*38;
            box(u,v,182,34,i==tab?gold:i>=20?0x23615d:navy);
            const char* en[]={"Future fund","KR Research Labs","World market","Annual report"};
            label(i>=20&&language::english?en[i-20]:tabs[i],u+91,v+17,17,i==tab?0x10162a:milk,1,0,165);
        }
        int first=startRow();
        label(timeText()+"    /    "+to_string(speed)+"×",637,111,17,mint,1);
        label(to_string(row+1)+"   von   "+to_string(count(tab)),1140,111,17,pale,1);
        for(int i=first;i<min(count(tab),first+9);i++){
            int v=135+45*(i-first);
            box(425,v,810,41,i==row?0x256065:i%2?navy:dim);
            if(i==row)box(425,v,6,41,gold);
            label(text(tab,i),830,v+20,19,i==row?gold:milk,1,0,778);
        }
        if(tab==18||tab==0){
            long long scale=1;
            for(int i=0;i<30;i++)scale=std::max(scale,std::abs(economy::state.year[(economy::state.days+365-i)%365]));
            for(int i=0;i<30;i++){
                auto z=economy::state.year[(economy::state.days+365-29+i)%365];
                int h=int(16*z/scale);box(43+i*11,587-max(0,h),8,max(1,std::abs(h)),z<0?red:mint);
            }
        }
        if(tab==23){
            auto& e=economy::state;
            int n=funds::period(),width=max(1,730/n);
            long long largest=1;
            for(int j=0;j<n;j++)largest=std::max(largest,std::abs(e.year[(e.days+365-j)%365]));
            box(450,451,755,2,pale);
            for(int j=0;j<n;j++){
                long long value=e.year[(e.days+366-n+j)%365];
                int h=int(value*53/ largest);
                if(value)box(462+j*width,451-max(0,h),max(1,width-1),max(1,std::abs(h)),value<0?red:mint);
            }
            label(to_string(n)+funds::tr(" Tage • je Balken ein Tag"," days • one day per bar"),820,527,18,mint,1);
        }
        label(text(tab,row,true),835,568,17,mint,1,0,802);
    }
    const string buttons[]={"‹   Zurück",tab==5?"Weltkarte":"Pause",tab==17?"F6   KI":"F6   Tempo","Enter   Aktion","Weiter   ›"};
    for(int i=0;i<5;i++){stripe(33+i*245,609,230,39,navy);label(buttons[i],148+i*245,628,17,gold,1);}
    label(!note.empty()?note:tab==15?text(14,row):"Q / E   Bereich     •     ↑ ↓   Auswahl     •     ← →   Ändern     •     Enter   Bestätigen",640,683,19,milk,1,0,1200);
}
}
