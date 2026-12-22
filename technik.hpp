#pragma once
namespace campus {void resetDay();}
namespace tech {
bool telemetry=false;
struct Metrics {
    int fps=-1,ram=-1,cpu=-1;
    Uint64 networkAt=0,rx=0,tx=0,dropped=0;
    int ping=0,jitter=0,viewers=0;
} meter;
bool diagnostics=false;
void monitorFrame(){
    if(!telemetry&&!diagnostics&&!online::inRoom())return;
    static Uint64 since=0,used=0;static int frames=0;
    int& fps=meter.fps;int& ram=meter.ram;
    Uint64 now=SDL_GetTicks();frames++;
    if(online::inRoom()&&(!meter.networkAt||now>=meter.networkAt+500)){
        meter.networkAt=now;meter.ping=meter.jitter=0;meter.viewers=online::viewers;
        meter.rx=meter.tx=meter.dropped=0;
        auto sample=[](const online::Link& x){
            meter.rx+=x.received;meter.tx+=x.sent;meter.dropped+=x.audioLost;
        };
        if(online::host()){for(auto& x:online::peers)if(x.id>=0)sample(x);}
        else sample(online::server);
        for(int i=0;i<online::endpointCount;i++){
            meter.ping=max(meter.ping,online::members.rtt[i]);
            meter.jitter=max(meter.jitter,int(online::badge[i].jitter));
        }
    }
    if(!since||now>since+3000){since=now;frames=0;used=0;meter.cpu=-1;fps=-1;}
    if(now>=since+750){
        FILETIME created{},exited{},kernel{},user{};
        if(GetProcessTimes(GetCurrentProcess(),&created,&exited,&kernel,&user)){
            auto ticks=[](FILETIME f){return (Uint64(f.dwHighDateTime)<<32)+f.dwLowDateTime;};
            Uint64 count=ticks(user)+ticks(kernel);
            DWORD cores=GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
            if(used&&cores&&count>=used)meter.cpu=clamp(int(100.0*(count-used)/(10000.0*(now-since)*cores)+.5),0,100);
            used=count;
        }
        fps=int(1000*frames/max<Uint64>(1,now-since));since=now;frames=0;
        struct Counters {DWORD cb,faults;SIZE_T peakWorking,working,peakPaged,paged,peakNonPaged,nonPaged,pageFile,peakPageFile;};
        using Query=BOOL(WINAPI*)(HANDLE,Counters*,DWORD);
        Query query=nullptr;auto addr=GetProcAddress(GetModuleHandleW(L"kernel32.dll"),"K32GetProcessMemoryInfo");
        static_assert(sizeof(query)==sizeof(addr));std::memcpy(&query,&addr,sizeof(addr));
        Counters result{};result.cb=sizeof(result);
        if(query&&query(GetCurrentProcess(),&result,sizeof(result)))ram=int(result.working/1048576);
    }
    if(!telemetry)return;
    int ms=0;for(int n:online::members.rtt)ms=max(ms,n);
    box(405,5,470,29,ink,214);
    label(to_string(fps)+" FPS    /    "+to_string(ram)+" MiB    /    "+(online::inRoom()?to_string(ms)+" ms RTT max.":"Offline"),640,20,16,milk,1,0,452);flush();
}
int monitor=0,cap=0,color=0,tab=0,confirm=-1;
bool rumble=true,updates=false;
constexpr int limits[]={0,30,60,90,120,144,165,240};
SDL_Thread* thread=nullptr;
SDL_AtomicInt status{};
void log(const string& error){
    if(!home.empty())std::ofstream(home/"Fehler.log",std::ios::app)<<SDL_GetTicks()<<" ms  "<<error<<"\n";
}
int SDLCALL check(void*){
    int result=-1;
    auto module=GetModuleHandleW(L"EPostTLS.dll");
    int (*latest)()=nullptr;
    if(module&&transport::bindFunction(module,latest,"epcVersionCheck"))result=latest();
    SDL_SetAtomicInt(&status,result);return result;
}
void stop(){if(thread){SDL_WaitThread(thread,nullptr);thread=nullptr;}}
void poll(){
    if(!updates||SDL_GetAtomicInt(&status)==1)return;
    stop();SDL_SetAtomicInt(&status,1);
    if(transport::load())thread=SDL_CreateThread(check,"EPC-Release",nullptr);
    if(!thread)SDL_SetAtomicInt(&status,-1);
}
int outputs(){int n=0;auto ids=SDL_GetDisplays(&n);SDL_free(ids);return max(1,n);}
void displayAt(int idx){
    int n=0;auto ids=SDL_GetDisplays(&n);
    if(ids&&win&&n>0){
        monitor=clamp(idx,0,n-1);
        auto pos=SDL_WINDOWPOS_CENTERED_DISPLAY(ids[monitor]);
        if(full)SDL_SetWindowFullscreen(win,false);
        SDL_SetWindowPosition(win,pos,pos);
        if(full)SDL_SetWindowFullscreen(win,true);
    }
    SDL_free(ids);
}
int localeFromTag(string tag,bool regionalFallback){
    auto key=[](string s){
        for(char& c:s)if(c>='A'&&c<='Z')c+='a'-'A';else if(c=='_')c='-';
        return s;
    };
    tag=key(tag);
    for(int i=0;i<20;i++)if(tag==key(language::localeCodes[i]))return i;
    if(regionalFallback){
        auto base=tag.substr(0,tag.find('-'));
        for(int i=0;i<20;i++)if(key(language::localeCodes[i]).starts_with(base+"-"))return i;
    }
    return -1;
}
int windowsLanguage(){
    wchar_t tag[LOCALE_NAME_MAX_LENGTH]{};
    auto resolve=[&](){
        string code;
        for(auto c:tag){if(!c)break;code+=char(c);}
        return localeFromTag(code,true);
    };
    if(LCIDToLocaleName(MAKELCID(GetUserDefaultUILanguage(),SORT_DEFAULT),tag,LOCALE_NAME_MAX_LENGTH,0)){
        int id=resolve();if(id>=0)return id;
    }
    if(GetUserDefaultLocaleName(tag,LOCALE_NAME_MAX_LENGTH)){int id=resolve();if(id>=0)return id;}
    return 0;
}
void write(){
    if(home.empty())return;
    std::ofstream out(home/"Technik.txt");
    out<<"TECH_1 "<<monitor<<' '<<cap<<' '<<color<<' '<<rumble<<' '<<updates<<' '<<language::english;
    for(bool v:display::on)out<<' '<<v;
    out<<" LANG "<<language::localeCodes[language::localeIndex()];
    out.close();if(out)preferencesBackup::remember(home/"Technik.txt");
}
void apply(){
    palette();
    if(color){
        constexpr C sets[][4]={{0xe58a33,0x68ceff,0xd78be1,0xffe569},{0x5599ff,0xffcb53,0x5dd8c8,0xeb83c0},{0x6bb2cd,0xff6680,0xf6e66c,0x89e2aa}};
        std::copy_n(sets[color-1],4,tags);
    }
}
void init(bool retry=true){
    if(home.empty())return;
    auto marker=home/"Lauf.txt";std::ifstream previous(marker);string token;
    if(retry&&previous>>token&&token=="EPC110")std::ofstream(home/"Absturz.log",std::ios::app)<<"2.1.0   Letzter Lauf ohne regulären Abschluss\n";
    previous.close();std::ofstream(marker)<<"EPC110";
    std::ifstream in(home/"Technik.txt");string key;bool flags[display::Total]{};
    bool english=false;
    bool ok=bool(in>>key>>monitor>>cap>>color>>rumble>>updates>>english)&&key=="TECH_1";
    for(bool& value:flags)if(!(in>>value))ok=false;
    int locale=english?1:0;
    string markerKey,tag;
    if(in>>markerKey){
        if(markerKey!="LANG"||!(in>>tag)||(locale=localeFromTag(tag,false))<0)ok=false;
    }
    if(!ok||cap<0||cap>=int(std::size(limits))||color<0||color>3||monitor<0){
        in.close();if(retry&&preferencesBackup::recover(home/"Technik.txt")){init(false);return;}
        monitor=cap=color=0;rumble=true;updates=false;locale=windowsLanguage();
    }else std::copy_n(flags,display::Total,display::on);
    if(!language::setLocale(locale)){
        language::setLocale(0);
        note="Sprachdatei fehlt oder ist beschädigt";
    }
    if(monitor)displayAt(monitor);
    apply();poll();
}
const string effects[]={"Schatten","Lichtschein","Spiegelungen","Wetter","Hintergrundbewegung","Publikum","Kamerazoom","Kampfeinzug","Siegerehrung","Splitter","Treffer & Zeitlupe"};
const string fields[]={"Monitor","FPS-Limit mit VSync","Farbprofil","Vibration","Sprache","GitHub beim Start prüfen","Release-Seite öffnen"};
const string backup[]={"Profil und TATARUS exportieren","Komplettsicherung importieren","Sicherung 1 laden","Sicherung 2 laden","Sicherung 3 laden","Profilordner öffnen","Jetzt sichern"};
void change(int d,bool accept){
    int i=selection;
    if(tab==2){
        if(!accept)return;
        auto dir=saveFile.parent_path();
        if(i==5){auto path=dir.generic_u8string();SDL_OpenURL(("file:///"+string(path.begin(),path.end())).c_str());return;}
        if(confirm!=i){confirm=i;note="Noch einmal Enter bestätigt das Überschreiben";return;}
        confirm=-1;campus::save();flushBook();modi::flushSeason();
        if(i==0||i==6){if(!immutable)save();if(!corrupt)saveBook();firm::store();}
        bool ok=i==0?archive::snapshot(dir/"Export"):i==6?archive::snapshot(dir/"Sicherung"/"1"):
            archive::restore(i==1?dir/"Export":dir/"Sicherung"/to_string(i-1));
        if(ok&&i>=1&&i<=4){campus::resetDay();campus::loadClub();}
        note=ok?"Profilaktion erfolgreich":"Abbruch   /   Dateien, Version oder Schreibrechte prüfen";
        if(!ok)log("Profilaktion "+to_string(i)+" fehlgeschlagen");
        return;
    }
    if(tab==1)display::on[i]=!display::on[i];
    else{
        if(i==0)displayAt((monitor+d+outputs())%outputs());
        if(i==1)cap=(cap+d+8)%8;
        if(i==2){color=(color+d+4)%4;contrast=false;apply();preferences();}
        if(i==3)rumble=!rumble;
        if(i==4){
            int current=language::localeIndex();
            for(int step=1;step<=20;step++){
                if(language::setLocale((current+20+(d<0?-step:step))%20))break;
                note="Sprachdatei fehlt oder ist beschädigt";
            }
        }
        if(i==5){updates=!updates;if(updates)poll();}
        if(i==6&&accept)SDL_OpenURL("https://github.com/kruemmel-python/E-POST-CHAOS/releases/latest");
    }
    write();
}
void draw(){
    const string tabs[]={"Ausgabe","Grafikeffekte","Sicherungen"};
    const string colors[]={"Standard","Protanopie","Deuteranopie","Tritanopie"};
    for(int j=0;j<3;j++){
        stripe(85+j*371,109,365,45,tab==j?gold:0x36466a);
        label(tabs[j],268+j*371,131,21,tab==j?ink:milk,1);
    }
    auto yes=[](bool b){return b?"An":"Aus";};
    string values[]={to_string(monitor+1)+" / "+to_string(outputs()),cap?to_string(limits[cap]):"Monitor",colors[color],yes(rumble),language::localeNames[language::localeIndex()],yes(updates),"GitHub"};
    for(int j=0;j<(tab==1?11:7);j++){
        float y=171+39*j;bool on=j==selection;
        stripe(87,y,707,35,on?gold:0x2d395b);
        label(tab==2?backup[j]:tab?effects[j]:fields[j],302,y+17,18,on?ink:milk,1,0,397);
        label(tab==2?"›":tab?yes(display::on[j]):values[j],649,y+17,18,on?ink:gold,1,0,232,tab||j!=4);
    }
    int result=SDL_GetAtomicInt(&status);
    if(tab==0&&selection==4){
        int id=language::localeIndex();
        label(to_string(id+1)+" / 20",1000,202,23,gold,1,0,355,false);
        for(int j=-2;j<=2;j++){
            int lang=(20+id+j)%20;
            if(!j)stripe(822,335,370,44,gold);
            label(language::localeNames[lang],1007,357+55*j,22,j?pale:ink,1,0,344,false);
        }
        label(language::localeCodes[id],1007,534,20,gold,1,0,348,false);
    }else if(tab==0){
        for(int j=0;j<4;j++){disc(875+j*86,244,28,28,tags[j]);label(to_string(j+1),875+j*86,244,19,ink);}
        label("Simulation   60 Hz",1010,341,26,milk,1);
        label(!updates?"Updateprüfung aus":result==1?"GitHub wird geprüft":result==3?"Update verfügbar":result==2?"Keine neuere Version":"Keine Verbindung",1010,411,21,gold,1,0,362);
        label("Nur Versionsabfrage",1010,455,18,pale,1);
        label("Strg + F9    FPS, RAM und Netz",1010,524,19,gold,1);
    }else{
        envelope(1015,302,129,gold);
        label(tab==1?"Bewegungsreduktion hat Vorrang":"Export im Profilordner",1012,420,21,milk,1,0,373);
        if(tab==1)label("1   Sparsam     2   Normal     3   Alle",1012,513,18,gold,1,0,356);
        label(tab==1?"Optionen gelten sofort":"Vor Import wird gesichert",1012,466,18,pale,1);
    }
    label("Tab   Bereich     /     ↑ ↓   Auswahl     /     ← →   Wert     /     Enter   Ausführen",640,627,20,pale,1);
}
}
