#pragma once
namespace monitor170 {
int tab=0,item=0;
string noteLine;
string tr(string de,string en){return language::english?en:de;}
struct Snapshot {
    leben::Readings bio{};
    tech::Metrics sys{};
    std::array<double,6> finance{};
    int day=0,minute=0;
    Uint64 now=0;
    bool valid=false;
    std::array<std::array<int,6>,castSize> career{};
    std::array<int,castSize> task{},place{},target{};

};
Snapshot reference;
void reset(){shown=tech::diagnostics=false;reference={};tab=item=0;noteLine.clear();}
Snapshot take(){
    auto& e=economy::state;
    Snapshot snap{leben::view.values,tech::meter,{double(data.budget),double(e.debt),double(e.arrears),double(data.output),double(data.morale),double(data.stock)},
        data.elapsedDays,data.minutes,SDL_GetTicks(),ready()};
    for(int k=0;k<castSize;++k){
        snap.career[k]=stadt::zeitung::metrics(k);
        snap.task[k]=world.crew[k].task;snap.target[k]=world.crew[k].aim;
        snap.place[k]=employees[k].room;
    }
    return snap;
}
struct Metric {string name;double value;string unit;bool known=true;};
Metric read(const Snapshot& s,int page,int id,int person,int peer){
    auto& m=s.bio[person];auto& r=s.sys;
    if(page==0){
        Metric list[]={{tr("Schritte","Steps"),double(m.steps),""},{tr("Puls","Pulse"),double(m.pulse),""},{"O₂",100.*m.oxygen,"%"},
            {"Stress",100.*m.distress,"%"},{tr("Synapsen","Synapses"),double(m.synapses),""},{tr("Kontakte","Contacts"),double(m.interactions),""}};
        auto v=list[id];v.known=s.valid;return v;
    }
    if(page==1){
        auto& b=stadt::pairFor(person,peer);
        Metric list[]={{tr("Beziehung","Relationship"),double(stadt::relation(person,peer)),""},{tr("Hilfe","Help"),double(b.helps),""},
            {tr("Streit","Disputes"),double(b.rows),""},{tr("Letzter Tag","Last day"),double(b.last+1),"",bool(b.helps||b.rows)},
            {tr("Kontakte A","Contacts A"),double(m.interactions),"",s.valid},{tr("Kontakte B","Contacts B"),double(s.bio[peer].interactions),"",s.valid}};
        return list[id];
    }
    if(page==2){
        Metric list[]={{"FPS",double(r.fps),"",r.fps>=0},{"CPU",double(r.cpu),"%",r.cpu>=0},{"RAM",double(r.ram),"MiB",r.ram>=0},
            {tr("Laufzeit","Elapsed"),s.now/1000.,"s"},{tr("Tag","Day"),double(s.day+1),""},{tr("Firmenminute","Minute of day"),double(s.minute),""}};
        return list[id];
    }
    if(page==3){
        Metric list[]={{"RTT max",double(r.ping),"ms"},{"Jitter max",double(r.jitter),"ms"},
            {tr("Empfangen","Received"),r.rx/1024.,"KiB"},{tr("Gesendet","Sent"),r.tx/1024.,"KiB"},
            {tr("Audio verworfen","Audio dropped"),double(r.dropped),""},{tr("Zuschauer","Spectators"),double(r.viewers),""}};
        auto v=list[id];v.known=r.networkAt!=0;return v;
    }
    if(page==5){
        const char* labels[]={"Siege","Niederlagen","Selbstvertrauen","Frustration","Training","Rivale"};
        return {labels[id],double(s.career[person][id]),id==2||id==3?"%":"",s.valid};
    }
    string names170[]={tr("Budget","Cash"),tr("Schulden","Debt"),tr("Rückstand","Arrears"),tr("Sortiert","Sorted"),tr("Moral","Morale"),tr("Vorrat","Stock")};
    return {names170[id],s.finance[id],id<3?"€":id==4?"%":""};
}
string number170(double x){
    auto str=to_string(x);auto dot=str.find('.');
    if(dot!=string::npos)str.resize(dot+2);
    return str;
}
void save(){
    if(!ready()||saveFile.empty()){noteLine=tr("Keine Testkopie verfügbar","No test copy available");return;}
    auto dir=saveFile.parent_path();auto now=take();
    auto file=dir/("KR-Monitor-"+to_string(now.now)+".csv");
    if(std::filesystem::exists(file)||std::filesystem::exists(std::filesystem::path(file).replace_extension(".json"))){noteLine=tr("Datei existiert bereits","File already exists");return;}
    std::ofstream out(file);
    out<<"section,person,peer,metric,value,reference,delta\n";
    for(int page=0;page<6;page++)for(int a=0;a<(page<=1||page==5?castSize:1);a++)
    for(int b=page==1?a+1:0;b<(page==1?castSize:1);b++)for(int i=0;i<6;i++){
        auto value=read(now,page,i,a,b);auto old=read(reference,page,i,a,b);
        out<<page<<","<<(page<=1||page==5?a+1:0)<<","<<(page==1?b+1:0)<<","<<value.name<<",";
        if(value.known)out<<number170(value.value);
        out<<",";
        bool diff=reference.valid&&old.known&&(page!=1||i>=4);
        if(diff)out<<number170(old.value);
        out<<",";
        if(diff&&value.known)out<<number170(value.value-old.value);
        out<<"\n";
    }
    out.close();
    auto jsonFile=file;jsonFile.replace_extension(".json");
    std::ofstream js(jsonFile);
    auto write=[&](const Snapshot& snap){
        js<<"{\"day\":"<<snap.day<<",\"minute\":"<<snap.minute<<",\"finance\":[";
        for(int i=0;i<6;++i)js<<(i?",":"")<<snap.finance[i];
        js<<"],\"people\":[";
        for(int k=0;k<castSize;++k){
            const auto& m=snap.bio[k];const auto& a=snap.career[k];
            js<<(k?",":"")<<"{\"id\":"<<k+1<<",\"room\":"<<snap.place[k]+1
              <<",\"target\":"<<snap.target[k]+1<<",\"task\":"<<snap.task[k]
              <<",\"steps\":"<<m.steps<<",\"pulse\":"<<m.pulse<<",\"stress\":"<<m.distress
              <<",\"contacts\":"<<m.interactions<<",\"wins\":"<<a[0]<<",\"losses\":"<<a[1]
              <<",\"confidence\":"<<a[2]<<",\"frustration\":"<<a[3]<<",\"training\":"<<a[4]
              <<",\"rival\":"<<a[5]<<"}";
        }
        js<<"]}";
    };
    js.precision(17);
    js<<"{\"current\":";write(now);
    if(reference.valid){js<<",\"reference\":";write(reference);}
    js<<"}\n";js.close();
    noteLine=out&&js?file.filename().string():tr("Export fehlgeschlagen","Export failed");
    if(out&&js)logLine(noteLine);
}
void key(SDL_Keycode k,int h,int v){
    if(k==SDLK_F3||k==SDLK_ESCAPE){
        shown=tech::diagnostics=!shown;noteLine.clear();keyboard(!shown);
        if(who==rival)rival=(who+1)%castSize;
        return;
    }
    if(k==SDLK_TAB||k==SDLK_PAGEDOWN||k==SDLK_PAGEUP)tab=(tab+(k==SDLK_PAGEUP?5:1))%6;
    if(h&&tab>=2&&tab<5)tab=(tab+h+6)%6;
    else if(h&&(tab==0||tab==5)){who=(who+h+castSize)%castSize;leben::watched=who;if(who==rival)rival=(rival+1)%castSize;}
    else if(h&&tab==1){do{rival=(rival+h+castSize)%castSize;}while(who==rival);}
    if(v)item=(item+v+6)%6;
    if(k==SDLK_F5||k==SDLK_RETURN){
        if(!ready()){noteLine=tr("Testkopie noch nicht aktiv","Test copy not ready");return;}
        reference=take();noteLine=tr("Vergleichsbasis gesetzt","Reference captured");
    }
    if(k==SDLK_F6)save();
}
void click(float u,float v){
    if(v<75&&u>=1040){key(SDLK_ESCAPE,0,0);return;}
    if(u<40||u>=1240)return;
    if(v>=88&&v<143)tab=int((u-40)/200);
    if(v>=157&&v<219)key(0,u<640?-1:1,0);
    if(v>=234&&v<474)item=int((u-40)/400)+3*int((v-234)/120);
    if(v>=609&&v<670)key(u<640?SDLK_F5:SDLK_F6,0,0);
}
void draw(){
    auto now=take();
    auto text=[](string msg,int x,int y,int size,C color,int width){label(msg,x,y,size,color,1,0,width,!language::english);};
    box(0,0,1280,720,ink);
    text("KR   /   CONTROL CENTER 2.0",305,42,30,gold,506);
    text(now.valid?tr("TESTKOPIE","TEST COPY"):tr("KOPIE NICHT AKTIV","NO ACTIVE COPY"),798,43,20,now.valid?teal:orange,405);
    box(1040,15,200,52,0xab3746);text(tr("Esc   Zurück","Esc   Back"),1140,41,20,milk,175);
    string tabs[]={tr("Organismen","Organisms"),tr("Beziehungen","Relations"),tr("Ressourcen","Resources"),tr("Netzwerk","Network"),tr("Wirtschaft","Economy"),"Karriere"};
    for(int i=0;i<6;i++){
        box(40+i*200,88,192,55,tab==i?gold:slate);
        text(tabs[i],136+i*200,115,20,tab==i?ink:milk,184);
    }
    string context=tab==0||tab==5?to_string(who+1)+" / 100     "+roles[who].name:
        tab==1?roles[who].name+"    +    "+roles[rival].name:
        tab==2?tr("Spielprozess   •   CPU-Anteil an der Gesamtleistung","Game process   •   CPU share of system capacity"):
        tab==3?now.sys.networkAt?tr("Letzte Online-Messung vor ","Last online sample ")+to_string((now.now-now.sys.networkAt)/1000)+tr(" Sekunden"," seconds ago"):tr("Offline   •   Keine Online-Messung","Offline   •   No online samples"):
        tr("Firma   •   Tag ","Company   •   Day ")+to_string(now.day+1)+"     "+timeText();
    text("‹     "+context+"     ›",640,189,23,milk,1140);
    for(int i=0;i<6;i++){
        auto m=read(now,tab,i,who,rival);auto b=read(reference,tab,i,who,rival);
        int x=40+400*(i%3),y=234+120*(i/3);
        box(x,y,392,111,slate);if(i==item)box(x,y,392,4,gold);
        text(m.name,x+196,y+24,18,milk,354);
        text(m.known?number170(m.value)+" "+m.unit:"—",x+196,y+58,25,gold,355);
        if(reference.valid&&m.known&&b.known&&(tab!=1||i>=4))
            text("Δ  "+number170(m.value-b.value),x+196,y+91,16,teal,350);
    }
    auto m=read(now,tab,item,who,rival);
    string desc=tab==5?string(names[now.place[who]])+"    /    "+duty(who)+"    →    "+
        names[clamp(now.target[who],0,99)]+"    •    "+language::translate("Rivale")+"    "+
        (now.career[who][5]>0&&now.career[who][5]<=castSize?roles[now.career[who][5]-1].name:"—"):
        tab==0?string(names[employees[who].room])+"   •   "+duty(who):
        tab==1?tr("Firmengedächtnis nur lesbar   •   Hilfe +2, Streit −3. Kontakte sind je Person.","Read-only history   •   Help +2, dispute −3. Contact totals are per person."):
        tab==2?tr("750 ms Messfenster   •   RAM zeigt den Arbeitssatz des Spiels.","750 ms sampling   •   RAM shows the game working set."):
        tab==3?tr("Die Testkopie bleibt offline. Keine Adressen oder Gesprächsinhalte.","Test copy stays offline. No addresses or conversation content."):
        tr("Beträge in Euro   •   Tageswerte der laufenden Testkopie","Amounts in euros   •   Current test copy");
    text(desc,640,507,18,milk,1160);
    auto b=read(reference,tab,item,who,rival);
    text(m.name+"    /    "+(m.known?to_string(m.value):"—")+" "+m.unit+
        (reference.valid&&b.known&&(tab!=1||item>=4)?tr("    Basis ","    Reference ")+to_string(b.value):""),640,553,21,teal,1160);
    box(40,609,590,60,slate);box(640,609,600,60,slate);
    text(tr("F5   Stand merken","F5   Capture reference"),335,639,20,milk,555);
    text("F6   CSV + JSON",940,639,20,milk,560);
    text(noteLine.empty()?tr("Tab   Bereich     ← →   Wechsel     ↑ ↓   Messwert","Tab   Section     ← →   Change     ↑ ↓   Metric"):noteLine,640,697,17,gold,1190);
}
}
