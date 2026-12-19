#pragma once
namespace settings {
struct Config {
    Endpoint out,in;
    int sensitivity=1,volume=75;
    bool automatic=false,chat=true,game=true,music=true,speechOn=true,fullscreen=false;
    Presentation extra{};
    voice::Mixer studio;
};
Config draft;
std::filesystem::path file;
int tab=0,row=0,choice=-1;
bool inSession=false;
string message;
Config live(){
    return {headset,mic,voice::sensitivity,voice::volume,voice::automatic,voice::enabled,
            !muted,opt.music,speech,full,viewOptions,voice::mixer};
}
bool writeProfile(const Config& x){
    if(file.empty())return true;
    auto tmp=file;tmp+=".tmp";
    std::ofstream out(tmp);
    // Auto activation is an explicit choice per room, never a startup default.
    out<<"EPOST_AUDIO_3\n"<<std::quoted(x.out.name)<<" "<<x.out.ordinal<<"\n"
       <<std::quoted(x.in.name)<<" "<<x.in.ordinal<<"\n"<<x.sensitivity<<" "<<x.volume
       <<" "<<x.chat<<" "<<x.game<<" "<<x.music<<" "<<x.speechOn<<" "<<x.fullscreen<<"\n";
    for(int v:x.extra.value)out<<v<<" ";
    const auto& f=x.studio;
    out<<f.denoise<<" "<<f.echo<<" "<<f.level<<" "<<f.spatial<<" "<<f.bubbles<<" "<<f.effect<<" "<<f.noise<<"\n";
    out.close();
    if(!out||!MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING))return false;
    preferencesBackup::remember(file);return true;
}
void saveProfile(){if(!writeProfile(live()))info("Einstellungen konnten nicht gespeichert werden.");}
void setValues(const Config& x){
    headset=x.out;mic=x.in;voice::sensitivity=x.sensitivity;voice::volume=x.volume;
    voice::mixer=x.studio;voice::automatic=x.automatic;voice::enabled=x.chat;
    viewOptions=x.extra;muted=!x.game;opt.music=x.music;speech=x.speechOn;full=x.fullscreen;
}
bool decodeProfile(){
    std::error_code ec;
    if(file.empty()||std::filesystem::file_size(file,ec)>8192||ec)return false;
    std::ifstream in(file);string stamp;Config x;
    if(!(in>>stamp>>std::quoted(x.out.name)>>x.out.ordinal>>std::quoted(x.in.name)>>x.in.ordinal
         >>x.sensitivity>>x.volume>>x.chat>>x.game>>x.music>>x.speechOn>>x.fullscreen))return false;
    if(stamp=="EPOST_AUDIO_2"||stamp=="EPOST_AUDIO_3"){
        for(int i=0;i<10;i++){
            int& v=x.extra.value[i];if(!(in>>v)||v<0||v>limitsView[i])return false;
        }
    }else if(stamp!="EPOST_AUDIO_1")return false;
    if(stamp=="EPOST_AUDIO_3"){
        auto& f=x.studio;
        if(!(in>>f.denoise>>f.echo>>f.level>>f.spatial>>f.bubbles>>f.effect>>f.noise)||f.effect<0||f.effect>4||f.noise<0||f.noise>2000)return false;
    }
    if(x.volume<25||x.volume>100||x.volume%25||
       x.sensitivity<0||x.sensitivity>2||x.in.ordinal<0||x.out.ordinal<0)return false;
    if(in>>stamp)return false;
    setValues(x);return true;
}
void loadProfile(){if(!decodeProfile()&&!file.empty()&&preferencesBackup::recover(file))decodeProfile();}
namespace preview {
SDL_AudioStream *recording=nullptr,*playing=nullptr;
voice::SpeechGate detector;
voice::Calibration ambient;
voice::Processor processor;
bool calibrating=false;
constexpr int limit=300; // 6 seconds at 50 frames per second.
vector<voice::Frame> clip;
int elapsed=0;
Uint64 start=0,last=0,playEnd=0;
bool active(){return recording||playing;}
void stop(bool clear=false){
    if(recording)SDL_DestroyAudioStream(recording);
    if(playing)SDL_DestroyAudioStream(playing);
    recording=playing=nullptr;detector={};processor={};calibrating=false;
    if(clear){clip.clear();elapsed=0;}
}
void finish(){
    stop();
    message=clip.empty()?"Keine Sprache erkannt. Prüfe Mikrofon und Empfindlichkeit.":"Probe fertig. Mit P hörst du den erkannten Teil.";
}
void record(){
    if(recording){finish();return;}
    stop(true);
    auto id=input.resolve(draft.in);
    if(id)recording=SDL_OpenAudioDeviceStream(id,&voice::format,nullptr,nullptr);
    if(!recording||!SDL_ResumeAudioStreamDevice(recording)){
        stop();message="Mikrofon nicht verfügbar. Prüfe Auswahl und Windows-Freigabe.";return;
    }
    start=last=SDL_GetTicks();message="Sprich jetzt. Nur erkannte Abschnitte kommen in die Hörprobe.";
}
void calibrate(){
    stop(true);record();
    if(recording){calibrating=true;ambient={};message="Zwei Sekunden ruhig bleiben. Gemessen wird nur der Hintergrundpegel.";}
}
void consume(voice::Frame pcm){
    if(calibrating){
        ++elapsed;
        if(ambient.push(pcm,draft.studio,draft.sensitivity)){
            stop(true);message="Pegel gemessen. Empfindlichkeit angepasst. F2 speichert.";
        }
        return;
    }
    processor.clean(pcm,draft.studio,false);
    detector.process(pcm,draft.sensitivity,[](const voice::Frame& f){
        if(clip.size()<limit)clip.push_back(processor.colour(f,draft.studio));
    });
    ++elapsed;
}
void listen(bool tone){
    if(playing){stop();message.clear();return;}
    if(recording)finish();
    if(!tone&&clip.empty()){message="Starte zuerst einen Sprachtest und sprich ins Mikrofon.";return;}
    auto id=output.resolve(draft.out);
    if(id)playing=SDL_OpenAudioDeviceStream(id,&voice::format,nullptr,nullptr);
    auto fail=[](){stop();message="Ausgabe nicht verfügbar. Wähle ein anderes Gerät.";};
    if(!playing||!SDL_SetAudioStreamGain(playing,draft.volume*.01f)){fail();return;}
    int n=tone?32:int(clip.size());
    voice::Frame data{};
    for(int j=0;j<n;j++){
        for(int i=0;i<voice::samples;i++){
            if(tone){
                int pos=j*voice::samples+i;
                float envelope=sin(tau*.5f*(pos%(16*voice::samples))/(16*voice::samples));
                data[i]=Sint16(4600*envelope*sin(tau*(j<16?440:660)*pos/voice::rate));
            }else data[i]=voice::expandSample(voice::compressSample(clip[j][i]));
        }
        if(!SDL_PutAudioStreamData(playing,data.data(),voice::bytes)){fail();return;}
    }
    if(!SDL_FlushAudioStream(playing)||!SDL_ResumeAudioStreamDevice(playing)){fail();return;}
    playEnd=SDL_GetTicks()+n*20+250;
    message=tone?"Zwei Testtöne auf der gewählten Ausgabe.":"Hörprobe mit derselben Tonkodierung wie im Spiel.";
}
void update(bool focused){
    if(!active())return;
    if(!focused){stop(true);message="Lokaler Test wegen Fensterwechsel beendet.";return;}
    auto now=SDL_GetTicks();
    if(playing){
        if(now>=playEnd){stop();message.clear();}
        return;
    }
    int available=SDL_GetAudioStreamAvailable(recording);
    if(available<0||now-last>1800){stop(true);message="Kein Signal. Prüfe das Mikrofon.";return;}
    voice::Frame pcm{};
    while(recording&&elapsed<limit&&available>=voice::bytes){
        if(SDL_GetAudioStreamData(recording,pcm.data(),voice::bytes)!=voice::bytes){
            stop(true);message="Mikrofon getrennt oder nicht verfügbar.";return;
        }
        consume(pcm);last=now;available-=voice::bytes;
    }
    if(recording&&(now-start>=6000||elapsed>=limit))finish();
}
}
void refresh(){
    auto oldIn=input.resolve(mic),oldOut=output.resolve(headset);
    auto testIn=input.resolve(draft.in),testOut=output.resolve(draft.out);
    input.refresh();output.refresh();
    if(oldIn!=input.resolve(mic))voice::stop();
    if(oldOut!=output.resolve(headset)){
        for(auto& c:voice::players)c.close();
        reopenGameAudio();
    }
    if(visible){
        choice=-1;
        if(testIn!=input.resolve(draft.in)||testOut!=output.resolve(draft.out)){
            preview::stop(true);message="Geräteliste geändert. Prüfe die Auswahl.";
        }
    }
}
void open(){
    voice::stop();for(auto& channel:voice::players)channel.close();
    preview::stop(true);draft=live();message.clear();tab=row=0;choice=-1;
    inSession=online::inRoom();visible=true;refresh();
}
void close(){
    preview::stop(true);visible=false;choice=-1;voice::errorUntil=0;
}
void apply(){
    preview::stop(true);
    if(!output.resolve(draft.out)||!input.resolve(draft.in)){
        message="Gerät fehlt. Wähle einen verfügbaren Eintrag oder Windows-Standard.";return;
    }
    if(draft.fullscreen!=full&&win&&!SDL_SetWindowFullscreen(win,draft.fullscreen)){
        message="Der Bildschirmmodus konnte nicht geändert werden.";return;
    }
    if(!writeProfile(draft)){
        if(win&&draft.fullscreen!=full)SDL_SetWindowFullscreen(win,full);
        message="Speichern fehlgeschlagen. Prüfe den Profilordner.";return;
    }
    bool changed=draft.out!=headset;
    if(inSession&&!online::inRoom())draft.automatic=false;
    setValues(draft);close();
    if(changed)reopenGameAudio();
    info(file.empty()?"Optionen für diese Sitzung übernommen":"Einstellungen gespeichert");
}
DeviceList& devices(){return row==0?output:input;}
Endpoint& selection(){return row==0?draft.out:draft.in;}
void choose(int i){
    if(i<0||i>=int(devices().entries.size()))return;
    preview::stop(row==1);
    if(row==1&&selection()!=devices().entries[i].key)draft.studio.noise=0;
    selection()=devices().entries[i].key;choice=-1;message.clear();
}
void change(int dir){
    message.clear();
    if(tab==3){
        auto& f=draft.studio;
        bool* switches[]={&f.denoise,&f.echo,&f.level,&f.spatial,&f.bubbles};
        if(row<5)*switches[row]=!*switches[row];
        else if(row==5)f.effect=(f.effect+(dir<0?4:1))%5;
        else if(row==6)preview::calibrate();
        else if(row==7)preview::record();
        else if(row==8)preview::listen(false);
        return;
    }
    if(tab==2){
        int n=limitsView[row]+1;auto& v=draft.extra.value[row];v=(v+n+(dir?dir:1))%n;return;
    }
    if(tab==1){
        bool* values[]={&draft.game,&draft.music,&draft.speechOn,&draft.fullscreen,&draft.chat};
        if(row<5)*values[row]=!*values[row];
        return;
    }
    if(row<2){
        if(!dir){
            preview::stop();choice=max(0,devices().index(selection()));
        }else{
            int n=int(devices().entries.size());
            choose((max(0,devices().index(selection()))+n+dir)%n);
        }
    }else if(row==2)draft.automatic=!draft.automatic;
    else if(row==3)draft.sensitivity=(draft.sensitivity+3+(dir?dir:1))%3;
    else if(row==4)draft.volume=25*(1+(draft.volume/25+3+(dir?dir:1))%4);
    else if(row==5)preview::record();
    else if(row==6)preview::listen(false);
    else if(row==7)preview::listen(true);
}
void switchTab(int n){
    if(tab==n)return;
    preview::stop();row=0;tab=n;choice=-1;message.clear();
}
bool clipKey(SDL_Keycode k){
    auto& i=online::clipIndex;
    auto& confirm=online::confirmClip;
    if(k!=SDLK_DELETE&&k!=SDLK_F3)confirm=-1;
    if(k>=SDLK_1&&k<=SDLK_4){i=int(k-SDLK_1);message.clear();return true;}
    if(k==SDLK_F3){
        if(preview::recording)preview::finish();
        if(preview::clip.empty()){message="Erst mit T eine Sprachprobe aufnehmen.";return true;}
        if(online::clipExists(i)&&confirm!=i){confirm=i;message="Erneut F3 zum Überschreiben der bestehenden Durchsage.";return true;}
        confirm=-1;
        message=online::saveClip(i,preview::clip)?"Durchsage lokal gespeichert. Sie bleibt auch nach Esc erhalten.":"Durchsage konnte nicht gespeichert werden.";return true;
    }
    if(k!=SDLK_DELETE&&k!=SDLK_H&&k!=SDLK_V)return false;
    if(!online::clipExists(i)){message="Für diesen Auslöser liegt keine Aufnahme vor.";return true;}
    if(k==SDLK_H){preview::stop(true);preview::clip=online::loadClip(i);preview::listen(false);return true;}
    std::error_code ec;
    bool off=online::clipExists(i,true);
    if(k==SDLK_DELETE){
        if(confirm!=i+4){confirm=i+4;message="Erneut Entf drücken, um die gespeicherte Durchsage zu löschen.";return true;}
        confirm=-1;
        if(!std::filesystem::remove(online::clipFile(i),ec)){message="Löschen fehlgeschlagen.";return true;}
        if(off)std::filesystem::remove(online::clipFile(i,true),ec);
        message="Lokale Durchsage gelöscht.";return true;
    }
    if(off)std::filesystem::remove(online::clipFile(i,true),ec);
    else {std::ofstream flag(online::clipFile(i,true));if(!flag){message="Umschalten fehlgeschlagen.";return true;}}
    message.clear();return true;
}
void key(SDL_Keycode k){
    if(tab==3&&clipKey(k))return;
    if(k==SDLK_F9){
        preview::stop(true);
        if(voice::enabled)voice::toggle();
        draft.chat=false;message="Sprachchat und Mikrofontest ausgeschaltet.";return;
    }
    if(choice>=0){
        int n=int(devices().entries.size());
        if(k==SDLK_UP)choice=(choice+n-1)%n;
        if(k==SDLK_DOWN)choice=(choice+1)%n;
        if(k==SDLK_ESCAPE)choice=-1;
        if(k==SDLK_RETURN||k==SDLK_KP_ENTER)choose(choice);
        return;
    }
    int n=tab==3?9:tab==2?10:tab?5:8;
    if(k==SDLK_ESCAPE)close();
    else if(k==SDLK_TAB)switchTab((tab+1)%4);
    else if(k==SDLK_UP||k==SDLK_DOWN)row=(row+n+(k==SDLK_UP?-1:1))%n;
    else if((row<5||tab>=2)&&(k==SDLK_LEFT||k==SDLK_RIGHT))change(k==SDLK_LEFT?-1:1);
    else if(k==SDLK_RETURN||k==SDLK_KP_ENTER)change(0);
    else if(k==SDLK_F2)apply();
    else if(k==SDLK_F5){refresh();message="Geräteliste aktualisiert.";}
    else if(k==SDLK_A&&(tab==3||tab==0))preview::calibrate();
    else if((!tab||tab==3)&&k==SDLK_T)preview::record();
    else if((!tab||tab==3)&&k==SDLK_P)preview::listen(false);
    else if(!tab&&k==SDLK_K)preview::listen(true);
}
int firstItem(){return clamp(choice-3,0,max(0,int(devices().entries.size())-7));}
void click(float x,float y){
    if(choice>=0){
        if(x>=190&&x<1090&&y>=190&&y<554)choose(firstItem()+int((y-190)/52));
        else choice=-1;
        return;
    }
    if(y>=36&&y<96&&x>=586&&x<1226){switchTab(int((x-586)/160));return;}
    if(tab==3&&y>=125&&y<548&&x>=80&&x<1190){row=int((y-125)/47);change(x<640?-1:1);return;}
    if(tab==2&&y>=125&&y<555&&x>=80&&x<1190){row=int((y-125)/43);change(x<640?-1:1);return;}
    if(tab<2&&x>=54&&x<680&&y>=144&&y<554){
        row=int((y-144)/82);change(x<117?-1:x>=616?1:0);return;
    }
    if(tab==0&&x>=728&&x<=1203){
        if(y>=391&&y<=453){row=5;change(0);return;}
        if(y>=466&&y<=522){row=x<967?6:7;change(0);return;}
    }
    if(y>=622&&y<=687){
        if(x>=54&&x<374)close();
        if(x>=458&&x<823)key(SDLK_F5);
        if(x>=906&&x<1226)apply();
    }
}
constexpr C mint=0x44efd2,slate=0x303552;
void button(float x,float y,float w,float h,const string& text,C bg,C fg){
    stripe(x,y,w-9,h,bg,9);label(text,x+w/2,y+h/2-1,20,fg,1,0,w-28);
}
void drawPreview(){
    using namespace preview;
    bool talking=recording&&detector.talking();
    C accent=talking?mint:recording?gold:pale;
    label("SPRACHTEST",839,184,32,milk);
    button(1039,164,159,38,"NUR LOKAL",mint,ink);
    label(calibrating?"Bitte ruhig bleiben":recording?"Sprich ganz normal ins Mikrofon.":"A   Kalibrieren     •     Tab   Zum Studio",964,235,19,milk,1,0,454);
    for(int i=0;i<24;i++){
        int h=12+i;
        box(741+i*18.7f,307-h,14,h,i<detector.level?accent:0x505675);
    }
    label(talking?"SPRACHE ERKANNT":recording?"HÖRT ZU":playing?"WIEDERGABE":!clip.empty()?"PROBE BEREIT":"MIKROFON AUS",893,340,20,accent,1,0,315);
    label(to_string(elapsed/50)+","+to_string((elapsed%50)/5)+" / 6 s",1124,340,18,pale,1);
    box(740,365,442,5,0x535b80);box(740,365,442*elapsed/limit,5,accent);
    button(730,394,471,57,recording?"T    Test beenden":"T    Sprachtest starten",recording?red:row==5?gold:mint,ink);
    button(730,468,230,51,playing?"P   Stopp":"P   Anhören",row==6?gold:ink,row==6?ink:milk);
    button(969,468,232,51,playing?"K   Stopp":"K   Testton",row==7?gold:ink,row==7?ink:milk);
}
void draw(){
    box(0,0,1280,720,ink);
    for(int j=0;j<20;j++)stripe(-280+103*j,0,47,720,0x1c2039,260);
    stripe(-24,30,566,74,gold,18);
    label("EINSTELLUNGEN",266,66,50,ink);
    for(int i=0;i<4;++i)button(586+160*i,42,153,53,i==3?"STUDIO":i==2?"EFFEKTE":i?"SPIEL":"HEADSET",tab==i?gold:slate,tab==i?ink:milk);
    if(tab==3){
        const auto& m=draft.studio;
        bool switches[]={m.denoise,m.echo,m.level,m.spatial,m.bubbles};
        const string names[]={"Hintergrundgeräusche reduzieren","Echo der Stimmen reduzieren","Automatische Mikrofonlautstärke","3D-Stimmen über Kopfhörer","Sprechblasen über den Figuren","Stimme","A    Automatisch kalibrieren","T    Lokale Sprachprobe","P    Probe anhören"};
        const string filters[]={"Normal","Roboter","Helium","Riese","Bürofon"};
        for(int j=0;j<9;j++){
            int y=125+j*47;
            string desc=j<5?(switches[j]?"An":"Aus"):j==5?filters[m.effect]:j==6?(preview::calibrating?to_string(preview::elapsed)+" %":"Ruhepegel "+to_string(m.noise)):
                j==7?(preview::recording?"Aufnahme läuft":"Starten"):preview::playing?"Stopp":"Abspielen";
            box(80,y,1110,43,row==j?gold:slate);
            label(names[j],411,y+21,20,row==j?ink:milk,1);
            label(desc,920,y+21,20,row==j?ink:milk,1);
        }
    }else if(tab==2){
        const string names[]={"Untertitel","Bürowitze","Bewegung reduzieren","Erschütterung","Volle Partikel","Blitze","Effektlautstärke","Musiklautstärke","Durchsagenlautstärke","Betriebsrat"};
        for(int j=0;j<10;j++){
            int v=draft.extra.value[j],y=125+j*43;
            string desc=limitsView[j]==10?to_string(10*v)+" %":!v?"Aus":j==1?(v==1?"Alle 8 s":"Alle 16 s"):"An";
            box(80,y,1110,39,row==j?gold:slate);
            label(names[j],407,y+19,21,row==j?ink:milk,1);
            label("‹   "+desc+"   ›",922,y+19,21,row==j?ink:milk,1);
        }
    }else{
    const string titles[][5]={{"Headset  /  Ausgabe","Mikrofon  /  Eingabe","Sprachmodus","Empfindlichkeit","Stimmenlautstärke"},
        {"Spielton","Musik","Windows-Durchsagen","Vollbild","Sprachchat"}};
    const string levels[]={"Niedrig","Mittel","Hoch"};
    bool states[]={draft.game,draft.music,draft.speechOn,draft.fullscreen,draft.chat};
    for(int j=0;j<5;j++){
        float y=144+j*82;
        string value;
        bool missing=false;
        if(tab)value=states[j]?"An":"Aus";
        else if(j<2){
            auto& endpoint=j?draft.in:draft.out;
            missing=!(j?input:output).resolve(endpoint);
            value=(missing?"Fehlt • ":"")+endpoint.title();
        }else if(j==2)value=draft.automatic?"Automatik":("Sprechtaste   /   "+bindings::ptt());
        else if(j==3)value=levels[draft.sensitivity];
        else value=to_string(draft.volume)+" %";
        box(55,y,624,74,j==row?0x424970:slate);
        if(j==row)box(55,y,6,74,gold);
        label(titles[tab][j],367,y+19,16,j==row?gold:pale,1);
        label(value,367,y+48,22,missing?0xff8578:milk,1,0,490);
        for(int d:{-1,1}){
            float x=366+273*d;
            line(x-d*4,y+29,x+d*4,y+37,3,gold);
            line(x+d*4,y+37,x-d*4,y+45,3,gold);
        }
    }
    box(706,144,520,402,slate);
    if(!tab)drawPreview();
    else{
        label("SPIEL & TON",966,193,35,gold);
        const string tips[]={"Musik und Effekte folgen dem Headset.","Durchsagen nutzen die Windows-Ausgabe.","M   Spielton     /     V   Durchsagen","F11   Vollbild     /     F9   Sprachchat","F12   Tasten im Schichtplan ändern"};
        for(int i=0;i<5;i++)label(tips[i],966,263+52*i,20,i<2?milk:mint,1,0,474);
    }
    }
    string tip=tab?"TAB   Bereich wechseln     /     Pfeiltasten   Ändern     /     F2   Speichern":
        draft.automatic?"Automatik für diesen oder den nächsten Raum. Der Test bleibt lokal.":"Der Test prüft die Sprachaktivierung. Niemand im Raum hört mit.";
    if(!draft.chat&&!tab)tip="Sprachchat ist aus. Du kannst dein Mikrofon trotzdem lokal testen.";
    if(online::inRoom()&&scene==Round&&message.empty())tip="Online-Runde läuft. Der Sprachchat pausiert während der Einstellungen.";
    if(tab==3){
        int i=online::clipIndex;
        string status=!online::clipExists(i)?"leer":online::clipExists(i,true)?"aus":"aktiv";
        label("Eigene Durchsagen    /    1 – 4    "+to_string(i+1)+"   "+online::clipLabels[i]+"   •   "+status,640,561,18,mint,1);
        tip="T   Aufnehmen    /    F3   Lokal sichern    /    H   Anhören    /    V   An oder aus    /    Entf   Löschen";
    }
    label(message.empty()?tip:message,640,tab==3?597:585,20,message.empty()?pale:gold,1,0,1150);
    button(54,626,320,58,"ESC    Abbrechen",slate,milk);
    button(457,626,366,58,"F5    Geräte aktualisieren",slate,milk);
    button(906,626,320,58,"F2    Speichern",gold,ink);
    if(choice<0)return;
    box(0,0,1280,720,ink,205);box(158,95,964,530,slate);
    label(row?"MIKROFON WÄHLEN":"AUSGABE WÄHLEN",640,142,36,gold);
    auto& entries=devices().entries;
    for(int i=firstItem();i<min(int(entries.size()),firstItem()+7);i++){
        int y=190+52*(i-firstItem());
        button(190,y,900,47,entries[i].key.title(),i==choice?mint:ink,i==choice?ink:milk);
    }
    label(to_string(choice+1)+" / "+to_string(entries.size())+"      ↑ ↓   Auswahl     /     ENTER   Übernehmen     /     ESC   Zurück",640,587,19,pale,1);
}
}
