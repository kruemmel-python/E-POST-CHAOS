#pragma once
#include <psapi.h>
#include "produkttest.hpp"
#include "kursprobe.hpp"
#include "navigationstest.hpp"
// Headless integration check with actual SDL rendering and fixed-step matches.
int testGame(){
    SDL_Init(0);
    std::ofstream out("Testbericht.txt");
    auto surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 2;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    int errors=0;
    auto check=[&](bool ok,string name){out<<(ok?"OK  ":"FEHLER  ")<<name<<std::endl;if(!ok)errors++;};
    {
        using namespace vermittlung;
        check(gueltig("[::1]:47935")&&gueltig("127.0.0.1:47935")&&gueltig("server.example:443"),"KRVN 2 DNS IPv4 IPv6");
        for(string invalid:{"[::]:443","0.0.0.0:5000","[ff02::1]:123","*:3","bad..example:77","x:65536","x:0","a\nb:443","https://foo:443","foo:443?auth","KRVN1.xyz","x:01:443"})
            check(!gueltig(invalid),"KRVN 2 Adresse ablehnen "+std::to_string(invalid.size()));
        Verzeichnis d;
        d.file=std::filesystem::current_path()/"Vermittler-Test210.txt";
        check(d.prefer("a.example:123")&&d.prefer("[::1]:443")&&d.prefer("[::1]:443")&&!d.prefer("a.example:0"),"KRVN 2 Auswahlliste speichern");
        Verzeichnis e;e.read(d.file);
        check(e.hosts==vector<string>{"[::1]:443","a.example:123"},"KRVN 2 Prioritaet und Deduplizierung");
        for(int i=1;i<=30;++i)e.add("x.example:"+std::to_string(i));
        check(e.hosts.size()==16,"KRVN 2 Verzeichnis begrenzt");
    }
    auto snap=[&](const char* path){render();SDL_RenderPresent(r);check(SDL_SavePNG(surface,path),path);};
    snap("Schichtplan.png");
    {
        auto saved=vermittlung::directory();
        vermittlung::directory()={};
        auto name=online::alias;
        auto initial=language::localeIndex();
        command(SDLK_F5);check(online::panel,"F5 Netzwerk");
        command(SDLK_P);
        check(online::publicRooms::visible&&online::internet::relayOnly,"Raumverzeichnis standardmaessig privat");
        command(SDLK_Q);
        check(!online::publicRooms::pending&&!online::message.empty()&&online::state==online::Off,"Fehlender Vermittler erklaert");
        for(int i=0;i<20;++i){
            bool ok=language::setLocale(i);
            check(ok&&(i==0||language::translate("Öffentliche Räume")!="Öffentliche Räume"),string("Verzeichnis ")+language::localeCodes[i]);
            if(i==0)snap("Raumsuche210.png");
            else if(i==19)snap("Raumsuche210-AR.png");
            else {render();SDL_RenderPresent(r);}
        }
        language::setLocale(initial);
        command(SDLK_F1);check(online::publicRooms::guide,"F1 Vermittlerhilfe");snap("Onlinehilfe210.png");
        command(SDLK_ESCAPE);check(!online::publicRooms::guide&&online::publicRooms::visible,"Hilfe verlassen");
        command(SDLK_R);check(!online::internet::relayOnly,"Direktverbindung freiwillig");
        command(SDLK_Z);command(SDLK_R);
        check(online::watchOnly&&online::internet::relayOnly,"Zuschauer bleiben im Relay");
        command(SDLK_Z);command(SDLK_ESCAPE);
        check(!online::publicRooms::visible&&online::panel,"Raumliste schliessen");
        command(SDLK_ESCAPE);check(!online::panel,"Online verlassen");
        online::alias=name;vermittlung::directory()=saved;
    }
    click(104,156,SDL_BUTTON_LEFT);check(biography,"Klick auf Info");snap("Info.png");
    click(640,629,SDL_BUTTON_LEFT);check(biography&&research,"Klick auf Forschung");snap("Forschung.png");
    command(SDLK_LEFT);check(biography&&!research,"Zurueck zum Developer");
    click(250,629,SDL_BUTTON_LEFT);check(!biography&&scene==Lobby,"Zurueck aus Info");
    command(SDLK_F7);check(biography,"Info mit F7");command(SDLK_ESCAPE);
    check(!biography&&scene==Lobby,"Info mit Esc verlassen");
    command(SDLK_F1);snap("Spielhilfe.png");command(SDLK_ESCAPE);
    command(SDLK_RETURN);check(scene==Round,"Start");
    Keys keys[4]{};
    {
        studio::Sequence captured;
        for(int i=0;i<162;i++){
            tick(keys);
            if(frame>=0&&!(frame&1))captured.frames.push_back(online::makeView(-1,true));
        }
        check(studio::exportProof(std::move(captured)),"Mediathek AVI ab erstem Bild und Abbruch");
    }
    command(SDLK_ESCAPE);int saved=frame;tick(keys);check(scene==Pause&&frame==saved,"Pause");
    command(SDLK_RETURN);
    keys[0].jump=true;tick(keys);tick(keys);keys[0]={};
    check(p[0].jumps==0&&p[0].y<510,"Doppelsprung");
    check(knockback(100,100,100)>knockback(30,100,100),"Stress");
    begin();frame=1;
    p[0].x=632;p[0].y=292;p[0].ground=3;
    movePlayer(0,{0,true,false,false,true});
    check(p[0].y>292 && p[0].ground==-1,"Plattform verlassen");
    p[0].x=111;p[0].y=576;p[0].cd=9;
    movePlayer(0,{0,false,false,true});
    check(p[0].vy<0 && p[0].vx>0 && !p[0].rescue,"Rettung am Rand");
    begin();p[1].x=p[0].x+54;
    movePlayer(1,{0,false,false,false,true});
    hit(1,1,16,92);check(p[1].stress==0&&p[1].block>0,"Block");
    p[1].guarding=false;
    movePlayer(0,{0,false,true});
    for(int k=0;k<8;k++)movePlayer(0,{});
    check(p[1].stress==12 && p[1].vx>0,"Ein Treffer pro Angriff");
    begin();frame=1;p[0].x=-100;tick(keys);
    check(p[0].hp==2 && p[0].wait,"Leben verloren");
    for(int k=0;k<88;k++)tick(keys);
    check(active(0)&&p[0].inv>0&&p[0].stress==0,"Wiedereinstieg");
    for(int k=0;k<4;k++){
        begin();p[0].k=k;p[1].x=p[0].x+59;
        movePlayer(0,{0,false,false,true});
        check(p[0].move==k+2,"Spezial "+roles[k].name);
    }
    for(int j=0;j<10;j++){begin();drop.id=j;collect(0);check(drop.id==-1,"Gegenstand "+to_string(j));}
    for(int j=0;j<4;j++){begin();ev=j;eventStart();check(living()==2,"Ereignis "+to_string(j));}
    for(int i=0;i<4;i++)mode[i]=3;
    begin();frame=61;t=1.2f;drop={640,257,7,320};
    p[0].stress=42;p[1].stress=88;p[2].stress=107;p[3].stress=23;
    p[2].x=491;p[2].y=409;p[3].x=788;p[3].y=409;
    snap("Kuvertierhalle.png");
    for(int n=0;n<12;n++){
        mode[2]=n%3>0?3:0;mode[3]=n%3==2?3:0;
        for(int i=0;i<4;i++)slot[i]=(i+n)%4;
        begin();
        for(int k=0;k<60*240&&scene==Round;k++){
            tick(keys);
            if(n==2&&k==421){t=k*dt;snap("Gefecht.png");}
        }
        check(scene==Result,"Runde "+to_string(n+1)+" nach "+to_string(frame/60)+" s");
        if(n==2)snap("Feierabend.png");
    }
    command(SDLK_R);check(scene==Replay,"Replay aktiv");
    int last=frame;
    for(int k=0;k<1100&&scene==Replay;k++)tick(keys);
    check(scene==Result && frame==last,"Replay kehrt zum Ergebnis zurueck");
    command(SDLK_ESCAPE);
    for(int i=0;i<4;i++){slot[i]=i+4;mode[i]=3;}
    snap("Neuzugaenge.png");
    command(SDLK_F2);command(SDLK_RIGHT);check(opt.rule==Clocked,"Spieleinstellungen");
    opt.stage=2;opt.rule=Collect;snap("Regeln.png");
    command(SDLK_F3);command(SDLK_RIGHT);command(SDLK_E);
    check(workshop[1].x==315&&workshop[1].w==247,"Plattform verschoben und verbreitert");
    snap("Werkstatt.png");command(SDLK_RETURN);until=0;
    check(page==0&&opt.stage==6,"Werkstatt aktiviert");
    opt={};mode[0]=1;mode[2]=mode[3]=0;
    for(int k=4;k<castSize;k++){
        slot[0]=k;begin();
        movePlayer(0,{0,false,false,true});
        check(p[0].move==k+(k>=64?70:k>=48?54:k>=33?31:k>=21?11:k>=11?5:3),"Spezial "+roles[k].name);
    }
    begin();p[1].x=p[0].x+66;
    for(int i=0;i<32;i++)movePlayer(0,{0,false,false,false,false,true});
    for(int i=0;i<6;i++)movePlayer(0,{});
    check(p[1].stress>19,"Ladeschlag");
    begin();p[1].x=p[0].x+49;p[1].guarding=true;
    movePlayer(0,{0,false,true,false,true});
    check(p[1].vx<0&&p[1].stress>0,"Wurf durch Block");
    begin();p[0].super=100;movePlayer(0,{0,false,false,true});
    check(!p[0].super&&p[0].move==6,"Finale");
    const char* shotsByStage[]={"Halle.png","Pause.png","Server.png","Rampe.png","Drucksaal.png","Chef.png","Eigenbau.png"};
    for(int j=0;j<7;j++){
        opt.rule=j==5?Chief:j==2?Collect:Classic;opt.stage=j;
        slot[0]=j+3;slot[1]=(j+5)%10;begin();frame=61;
        for(int i=0;i<102;i++)tick(keys);
        snap(shotsByStage[j]);
        check(scene==Round&&p[0].hp>0,"Arena "+stages[j]);
    }
    opt.rule=Practice;begin();frame=2;
    command(SDLK_T);check(!run.dummy,"Training Gegner an");command(SDLK_I);
    check(run.stats[0].goods==1,"Training Gegenstand");
    command(SDLK_R);check(run.dummy&&frame<0,"Training Reset");
    opt.rule=Teams;mode[2]=3;mode[3]=3;begin();hit(2,1,25,100,false,0);
    check(p[2].stress==0,"Teamschutz");
    p[1].hp=p[3].hp=0;evaluate();check(scene==Result&&team(winner)==0,"Teamsieg");
    mode[2]=mode[3]=0;
    opt.rule=Clocked;begin();hit(1,1,12,100,false,0);radio::clear();fall(1);
    check(!radio::take().text.empty(),"Durchsage bei fruehem K. o.");
    check(run.stats[0].points==1&&run.stats[1].points==-1&&p[1].hp,"Zeitvertrag Wertung");
    frame=limit;evaluate();check(scene==Result&&winner==0,"Zeitlimit");
    opt.rule=Collect;begin();run.stats[1].points=7;fall(1);
    check(run.stats[1].points==3,"Porto halbiert");
    opt.rule=Survival;begin();int rival=p[1].k;fall(1);spawn(1,false);
    check(run.count==1&&p[1].k!=rival,"Verstaerkung");
    opt.rule=Tour;startMatch();
    for(int j=0;j<6;j++){
        check(chapter==j&&scene==Round,"Karriere "+to_string(j+1));
        if(rule==Targets){
            for(int i=0;i<10;i++){int mask=0;objectiveHit(0,run.tx,run.ty,50,45,11,mask);}
        }else if(rule==Chief){
            int hp=run.chief.health;int mask=0;objectiveHit(0,640,411,45,50,hp,mask);
        }else for(int i=1;i<4;i++)p[i].hp=0;
        frame=600;evaluate();check(scene==Result&&run.passed,"Karriere Ziel "+to_string(j+1));
        if(j<5)command(SDLK_RETURN);
    }
    check(records.cups==1&&records.chiefs==1,"Erfolge");
    saveFile="Testprofil.txt";saveBook();records={};workshop=presets[0];readBook();
    check(records.cups==1&&workshop[1].w==247,"Profil und Werkstatt wieder geladen");saveFile.clear();
    command(SDLK_ESCAPE);command(SDLK_F4);snap("Pass.png");command(SDLK_RETURN);
    for(int i=0;i<4;i++)mode[i]=3;
    for(int j=0;j<14;j++){
        opt={};opt.stage=j%7;opt.rule=j==13?Chief:j%4;opt.seconds=30;
        opt.gravity=j%3;opt.difficulty=j%3;
        for(int i=0;i<4;i++)slot[i]=(j+i)%castSize;
        begin();
        for(int k=0;k<14400&&scene==Round;k++)tick(keys);
        check(scene==Result,"Simulation "+rules[opt.rule]+" / "+stages[stage]+" "+to_string(frame/60)+"s");
    }
    scene=Lobby;opt={};page=0;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;
    command(SDLK_F5);snap("Online.png");command(SDLK_ESCAPE);
    command(SDLK_F5);command(SDLK_B);
    for(char c:string("127.0.0.1"))command(c);
    command(SDLK_RETURN);
    for(char c:string("12345678"))command(c);
    check(online::address=="127.0.0.1"&&online::code=="12345678","Online-Formular");
    command(SDLK_ESCAPE);online::address.clear();online::code.clear();
    int roundsBefore=records.rounds;
    for(int id=0;id<RuleCount;id++){
        scene=Lobby;opt.rule=id;opt.seconds=30;opt.stage=id%6;
        slot[0]=id;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;
        command(SDLK_F6);
        check(scene==Round&&onlyBots()&&p[0].mode==3,"F6 "+rules[id]);
        for(int i=0;i<60*200&&scene==Round;i++) {
            tick(keys);
            if(id==Practice&&frame>=1200)break;
        }
        bool ok=scene==Result;
        if(id==Practice)ok=scene==Round&&!run.dummy&&run.stats[0].hits+run.stats[1].hits>0;
        if(id==Targets)ok=ok&&run.count==10;
        check(ok,"KI-Simulation "+rules[id]+" "+to_string(frame/60)+"s");
        if(id==Tour){
            for(int i=0;i<250&&scene==Result;i++)tick(keys);
            check(scene==Round&&onlyBots(),"Automatischer Karrierewechsel");
        }
        scene=Lobby;mode[0]=3;command(SDLK_RETURN);
        check(scene==Round&&onlyBots(),"Enter ohne Menschen "+rules[id]);
    }
    check(roundsBefore==records.rounds,"Kein Stempel bei KI-Partien");
    for(int id=0;id<RuleCount;id++){
        scene=Lobby;opt.rule=id;std::fill_n(mode,4,0);
        command(SDLK_F6);
        check(scene==Round&&onlyBots()&&living()>=(solo(id)||id==Chief?1:2),"Leere Plaetze F6 "+rules[id]);
    }
    scene=Lobby;opt={};mode[0]=1;mode[1]=3;slot[0]=4;slot[1]=5;until=0;
    command(SDLK_RETURN);
    check(scene==Round&&!onlyBots()&&p[0].mode==1,"Lokale Steuerung nach KI-Schicht");
    frame=120;
    auto packet=online::makeView();
    check(!online::receiveView(packet.substr(0,packet.size()-1)),"Unvollstaendiges Spielbild verworfen");
    auto wrong=packet;wrong[7]=char(240);
    check(!online::receiveView(wrong),"Ungueltige Figur verworfen");
    check(online::receiveView(packet)&&slot[0]==4&&p[0].k==4,"Spielbild empfangen");
    scene=Lobby;opt={};mode[0]=1;mode[1]=3;slot[0]=0;slot[1]=1;slot[2]=2;slot[3]=3;
    snap("Schichtplan.png");
    cursor=0;
    for(int k=0;k<castSize;k++){
        if(k&&k%11==0){
            click(970,580,SDL_BUTTON_LEFT);
            check(slot[0]/11==k/11,"Naechste Figurenseite");
        }
        click(360+(k%11)*56,580,SDL_BUTTON_LEFT);
        check(slot[0]==k,"Figurenwahl "+roles[k].name);
    }
    click(970,580,SDL_BUTTON_LEFT);check(slot[0]/11==0,"Umlauf zur ersten Figurenseite");
    click(310,580,SDL_BUTTON_LEFT);check(slot[0]/11==heroGallery::pages-1,"Zurueck zur letzten Figurenseite");
    click(970,580,SDL_BUTTON_LEFT);
    click(360+(devId%11)*56,580,SDL_BUTTON_LEFT);check(slot[0]==devId,"Ralf im Schichtplan");snap("Ralf.png");
    mode[1]=2;opt.stage=2;startMatch();frame=45;p[0].x=640;p[1].x=930;
    p[0].inv=p[1].inv=0;keys[0]={0,false,false,true};tick(keys);keys[0]={};
    check(shots.size()==2&&shots.front().vx<0&&shots.back().vx>0,"Doppelklick in beide Richtungen");
    for(int j=0;j<15;j++)tick(keys);
    snap("Doppelklick.png");auto mousePacket=online::makeView();
    for(int j=0;j<35;j++)tick(keys);
    check(p[1].stress>0&&shots.empty(),"Maustreffer und Rueckkehr");
    check(online::receiveView(mousePacket)&&p[0].k==devId&&shots.size()==2&&shots.front().owner==0&&shots.back().kind==9,"Ralf im Online-Spielbild");
    begin();frame=45;p[0].super=100;movePlayer(0,{0,false,false,true});
    check(p[0].super==0&&p[0].move==6&&shots.size()==2&&shots.back().vx>1000,"Ralf Finale TATARUS");
    scene=Lobby;page=0;until=0;
    bindings::file="Testtasten.txt";
    click(1118,596,SDL_BUTTON_LEFT);check(bindings::visible,"Tastenmenue per Klick");
    click(502,284,SDL_BUTTON_LEFT);bindings::key(SDLK_SPACE,SDL_SCANCODE_SPACE);
    check(bindings::draft[2]==SDL_SCANCODE_SPACE,"Sprung neu zuweisen");
    click(770,330,SDL_BUTTON_LEFT);bindings::key(SDLK_F,SDL_SCANCODE_F);
    check(bindings::draft[10]==SDL_SCANCODE_F&&bindings::draft[3]==SDL_SCANCODE_K,"Doppelte Tasten zwischen Spielern tauschen");
    click(1040,376,SDL_BUTTON_LEFT);bindings::assign(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,true);
    check(bindings::draft[17]==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,"Gamepad Spezial neu belegt");
    click(500,513,SDL_BUTTON_LEFT);bindings::key(SDLK_X,SDL_SCANCODE_X);
    check(bindings::draft[14]==SDL_SCANCODE_X,"Sprechtaste neu belegt");
    click(505,329,SDL_BUTTON_LEFT);bindings::key(SDLK_F1,SDL_SCANCODE_F1);
    check(bindings::waiting&&bindings::draft[3]==SDL_SCANCODE_K,"Reservierte Taste abgewiesen");
    command(SDLK_ESCAPE);snap("Tasten.png");
    click(1015,650,SDL_BUTTON_LEFT);bindings::current=bindings::standard;bindings::load();
    bool pressed[SDL_SCANCODE_COUNT]{};pressed[SDL_SCANCODE_SPACE]=pressed[SDL_SCANCODE_F]=true;
    check(!bindings::visible&&bindings::keyboard(0,pressed).jump&&!bindings::keyboard(0,pressed).hit&&bindings::keyboard(1,pressed).hit
        &&bindings::current[17]==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,"Tasten gespeichert, geladen und im Kampf ausgewertet");
    SDL_VirtualJoystickDesc desc{};SDL_INIT_INTERFACE(&desc);
    desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    SDL_InitSubSystem(SDL_INIT_GAMEPAD);
    auto virtualId=SDL_AttachVirtualJoystick(&desc);
    pads[0]=SDL_OpenGamepad(virtualId);
    if(pads[0]){
        auto stick=SDL_GetGamepadJoystick(pads[0]);
        SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,true);
        SDL_UpdateGamepads();
        check(readControls(4).special&&!readControls(4).hit,"Virtuelles Gamepad loest neu belegtes Spezial aus");
        SDL_CloseGamepad(pads[0]);pads[0]=nullptr;
    }else check(false,"Virtuelles SDL Gamepad");
    if(virtualId)SDL_DetachVirtualJoystick(virtualId);
    command(SDLK_F12);command(SDLK_DELETE);command(SDLK_ESCAPE);
    check(bindings::current[2]==SDL_SCANCODE_SPACE,"Abbrechen behaelt alte Tasten");
    command(SDLK_F12);command(SDLK_DELETE);command(SDLK_F2);
    check(bindings::current==bindings::standard,"Tasten auf Standard");
    command(SDLK_F12);snap("Tasten-Standard.png");command(SDLK_ESCAPE);
    std::ofstream(bindings::file)<<"EPOST_KEYS_1 400000 1";bindings::load();bindings::file.clear();
    check(bindings::current==bindings::standard,"Defektes Tastenprofil ignoriert");
    scene=Round;until=0;
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
    bool dummy=SDL_InitSubSystem(SDL_INIT_AUDIO)&&SDL_GetCurrentAudioDriver()&&string(SDL_GetCurrentAudioDriver())=="dummy";
    check(dummy,"Virtuelles Headset ohne Hardwarezugriff");
    if(dummy){
        int frames=0;auto collectFrame=[&](const string& b){if(b.size()==voice::samples+1&&b[0]=='V')++frames;};
        voice::capture(false,true,true,collectFrame);
        voice::capture(true,true,true,collectFrame);
        check(!voice::microphone,"Kein Senden beim Beitritt mit gehaltener Taste");
        voice::capture(true,true,false,collectFrame);
        for(int i=0;i<60&&!frames;i++){voice::capture(true,true,true,collectFrame);SDL_Delay(5);}
        check(voice::microphone&&frames,"Sprechtaste und Aufnahme virtueller Audiodaten");
        voice::capture(true,true,false,collectFrame);
        check(!voice::microphone,"Loslassen schliesst Mikrofon");
        voice::capture(true,true,true,collectFrame);
        voice::capture(true,false,true,collectFrame);voice::capture(true,true,true,collectFrame);
        check(!voice::microphone&&!voice::armed,"Fokusverlust stoppt Senden bis zum neuen Tastendruck");
        int worst=0;
        for(int i=-32768;i<=32767;++i)worst=max(worst,abs(i-voice::expandSample(voice::compressSample(i))));
        check(worst<=644,"Sprachcodec ueber den gesamten 16-Bit-Bereich");
        online::state=online::Guest;online::seat=1;mode[1]=mode[2]=mode[3]=online::remote;
        string msg=voice::encode(voice::Frame{});
        check(!online::clientMessage(msg)&&!online::clientMessage(msg+char(4))&&!online::clientMessage(msg+char(1)),"Fehlende, fremde und eigene Absender abgewiesen");
        check(online::clientMessage(msg+char(2))&&voice::players[2].output,"P3 auf virtuellem Headset");
        command(SDLK_F5);click(732,489,SDL_BUTTON_LEFT);online::clientMessage(msg+char(2));
        check(voice::players[2].silenced&&!voice::players[2].output,"Einzelne Stimme per Mausklick stumm");
        online::clientMessage(msg+char(0));command(SDLK_F10);
        check(voice::players[0].output&&voice::volume==100,"Andere Stimme und separate Lautstaerke");
        snap("Sprachchat.png");command(SDLK_ESCAPE);snap("Sprachchat-Kampf.png");
        command(SDLK_F9);online::clientMessage(msg+char(0));
        check(!voice::enabled&&!voice::players[0].output,"F9 beendet Sprachwiedergabe");
        command(SDLK_F9);voice::capture(true,true,false,collectFrame);voice::capture(true,true,true,collectFrame);
        command(SDLK_F9);check(!voice::microphone&&!voice::armed,"F9 schliesst Mikrofon beim Sprechen");
        command(SDLK_F9);voice::capture(true,true,false,collectFrame);voice::capture(true,true,true,collectFrame);
        command(SDLK_F5);click(350,444,SDL_BUTTON_LEFT);frames=0;
        for(int j=0;j<14;j++){voice::capture(true,true,false,collectFrame);SDL_Delay(6);}
        check(voice::automatic&&voice::microphone&&!voice::sending()&&!frames,"Auto hoert lokal ohne Senden bei Stille");
        auto inject=[&](const voice::Frame& f){voice::gate.process(f,voice::sensitivity,[&](auto& a){collectFrame(voice::encode(a));});};
        voice::Frame signal{};
        for(int i=0;i<voice::samples;i++)signal[i]=Sint16(1500*sin(tau*100*i/voice::rate));
        for(int j=0;j<12;j++)inject(signal);
        check(!frames,"Gleichmaessiges Brummen wird nicht gesendet");
        signal={};signal[58]=30000;inject(signal);inject(voice::Frame{});
        check(!frames,"Einzelner Klick bleibt stumm");
        for(int i=0;i<voice::samples;i++)signal[i]=Sint16(1900*sin(tau*150*i/voice::rate)+1250*sin(tau*450*i/voice::rate));
        inject(signal);inject(signal);
        check(voice::sending()&&frames==6,"Automatischer Sprachbeginn mit Vorlauf");
        snap("Sprachautomatik.png");
        for(int j=0;j<12;j++)inject(voice::Frame{});
        check(voice::sending(),"Kurze Sprechpause ueberbrueckt");
        for(int j=0;j<12;j++)inject(voice::Frame{});
        check(!voice::sending()&&frames==24,"Automatisches Ende nach 360 ms");
        click(698,443,SDL_BUTTON_LEFT);check(voice::sensitivity==2,"Empfindlichkeit per Klick");
        voice::SpeechGate sensitive,strict;
        for(auto& value:signal)value/=10;
        check(sensitive.detects(signal,2)&&!strict.detects(signal,0),"Leise Stimme nur bei erhoehter Empfindlichkeit");
        snap("Automatik-Bereit.png");
        voice::capture(true,false,false,collectFrame);
        check(!voice::microphone&&!voice::gate.count,"Automatik stoppt bei Fokusverlust");
        voice::capture(true,true,false,collectFrame);command(SDLK_F9);
        check(!voice::microphone&&!voice::enabled,"F9 beendet Automatik sofort");
        command(SDLK_F9);voice::capture(true,true,false,collectFrame);
        command(SDLK_ESCAPE);online::leave();check(!voice::automatic&&!voice::microphone&&!voice::players[2].silenced,"Raum verlassen gibt Sprachgeraete frei");
        settings::file="Testoptionen.txt";
        scene=Lobby;page=0;until=0;
        click(1160,42,SDL_BUTTON_LEFT);
        check(settings::visible&&!settings::preview::active()&&!voice::microphone,"Einstellungen per Klick ohne Aufnahme");
        snap("Einstellungen.png");
        click(358,180,SDL_BUTTON_LEFT);check(settings::choice>=0,"Auswahlliste fuer Headset");
        command(SDLK_DOWN);command(SDLK_RETURN);
        click(363,263,SDL_BUTTON_LEFT);snap("Mikrofone.png");command(SDLK_DOWN);command(SDLK_RETURN);
        check(!settings::draft.in.name.empty()&&!settings::draft.out.name.empty(),"Virtuelle Ein- und Ausgabe ausgewaehlt");
        click(405,343,SDL_BUTTON_LEFT);click(380,421,SDL_BUTTON_LEFT);
        click(380,506,SDL_BUTTON_LEFT);
        auto selected=settings::draft;
        click(963,419,SDL_BUTTON_LEFT);
        check(settings::preview::recording&&!voice::microphone,"Lokaler Mikrofontest hat separaten Aufnahmestrom");
        frames=0;voice::automatic=true;
        voice::capture(true,true,false,collectFrame);voice::play(2,msg.data()+1);
        check(!voice::microphone&&!voice::players[2].output&&!frames,"Raum-Audio im Test getrennt");
        SDL_Delay(80);settings::preview::update(true);
        check(settings::preview::elapsed>0&&settings::preview::clip.empty(),"Leere Aufnahme erzeugt keine Hoerprobe");
        for(int i=0;i<voice::samples;i++)signal[i]=Sint16(3300*sin(tau*150*i/voice::rate)+1200*sin(tau*450*i/voice::rate));
        for(int j=0;j<90;j++)settings::preview::consume(signal);
        check(settings::preview::detector.talking()&&!settings::preview::clip.empty(),"Sprachaktivierung und Pegel im Test");
        snap("Mikrofontest.png");
        command(SDLK_T);command(SDLK_P);
        check(!settings::preview::recording&&settings::preview::playing,"Lokale Hoerprobe ohne gleichzeitige Aufnahme");
        settings::preview::update(false);
        check(!settings::preview::active()&&settings::preview::clip.empty(),"Fokusverlust entfernt Hoerprobe");
        command(SDLK_K);check(settings::preview::playing,"Testtoene auf gewaehlter Ausgabe");
        command(SDLK_K);command(SDLK_T);settings::preview::elapsed=settings::preview::limit;
        settings::preview::update(true);
        check(!settings::preview::active(),"Test endet nach sechs Sekunden");
        command(SDLK_TAB);snap("Spieloptionen.png");command(SDLK_TAB);
        click(1080,655,SDL_BUTTON_LEFT);
        check(!settings::visible&&settings::mic==selected.in&&voice::automatic&&sound&&music,"Audioauswahl angewendet");
        settings::setValues({});settings::loadProfile();
        check(settings::mic==selected.in&&settings::headset==selected.out&&!voice::automatic&&
          voice::volume==selected.volume&&voice::sensitivity==selected.sensitivity,"Profil laedt Geraete und Pegel ohne Autoaufnahme");
        command(SDLK_O);command(SDLK_T);
        // Simulate removal by giving the cached entry an obsolete id.
        auto index=settings::input.index(settings::draft.in);
        if(index>0)settings::input.entries[index].id=0;
        settings::refresh();
        check(index>0&&!settings::preview::active()&&settings::input.resolve(settings::mic),"Geraetewechsel beendet Test und aktualisiert Zuordnung");
        settings::draft.in={"Nicht vorhandenes Testmikrofon"};
        command(SDLK_T);check(!settings::preview::recording,"Kein Wechsel auf fremdes Mikrofon");
        command(SDLK_F2);check(settings::visible,"Fehlendes Geraet abgewiesen");
        command(SDLK_ESCAPE);check(settings::mic==selected.in,"Abbruch behaelt gespeicherte Auswahl");
        online::show();command(SDLK_O);check(settings::visible,"Optionen aus Online-Menue");
        command(SDLK_ESCAPE);command(SDLK_ESCAPE);
        if(sound)SDL_DestroyAudioStream(sound);
        if(music)SDL_DestroyAudioStream(music);
        sound=music=nullptr;
    }
    productTests(check,snap);
    scene=Lobby;page=0;online::leave();opt={};mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;cpuShow=false;book={};
    finder::verify(check,snap);
    command(SDLK_F9);check(course::step==0&&rule==Practice,"Erster Arbeitstag");
    snap("Arbeitstag.png");command(SDLK_TAB);command(SDLK_ESCAPE);command(SDLK_Q);
    check(scene==Lobby&&course::step<0&&opt.rule==Classic,"Kurs abgebrochen, Regeln erhalten");
    {
        int savedStation=book.station;
        portal::tab=portal::pick=0;portal::enter();snap("Tutorial-Menue.png");
        command(SDLK_DOWN);command(SDLK_RETURN);
        check(!portal::visible&&scene==Lobby,"Schnellspiel auf Platz zwei");
        portal::enter();portal::point(196,250,true);snap("Tutorial-Wahl.png");
        command(SDLK_RIGHT);command(mapped(SDL_GAMEPAD_BUTTON_NORTH));
        check(bindings::visible&&bindings::col==1,"Tutorial oeffnet Tastatur 2");
        command(SDLK_RETURN);bindings::key(SDLK_Z,SDL_SCANCODE_Z);
        command(mapped(SDL_GAMEPAD_BUTTON_EAST));
        check(!bindings::visible&&portal::device==2&&bindings::current==bindings::standard,"Tutorial Entwurf verwerfen");
        click(461,359,SDL_BUTTON_LEFT);
        command(SDLK_RIGHT);command(SDLK_DOWN);command(SDLK_DOWN);command(mapped(SDL_GAMEPAD_BUTTON_SOUTH));
        bindings::assign(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,true);
        command(mapped(SDL_GAMEPAD_BUTTON_START));
        check(!bindings::visible&&portal::device==2&&actionName(4,2)=="LB","Tutorial Pad speichern");
        command(SDLK_F12);command(SDLK_RETURN);bindings::key(SDLK_Z,SDL_SCANCODE_Z);command(SDLK_F2);
        check(portal::device==2&&bindings::current[7]==SDL_SCANCODE_Z,"Tutorial Tasten speichern");
        command(mapped(SDL_GAMEPAD_BUTTON_WEST));command(SDLK_LEFT);command(SDLK_RETURN);
        check(portal::testing&&portal::device==2&&scene==Lobby,"Tutorial Test ohne Menueaktionen");
        snap("Tutorial-Test.png");command(mapped(SDL_GAMEPAD_BUTTON_BACK));
        command(SDLK_F12);command(SDLK_DELETE);command(SDLK_F2);
        check(!portal::testing&&bindings::current==bindings::standard,"Tutorial zurueck und Standard");
        command(SDLK_RETURN);
        check(course::intro()&&mode[0]==2&&actionName(2,2)=="Oben","Tutorial Tastatur 2");
        command(SDLK_ESCAPE);command(SDLK_Q);
        check(mode[0]==1&&!course::intro()&&scene==Lobby,"Tutorial Abbruch");
        portal::enter();command(SDLK_RETURN);command(SDLK_RETURN);
        snap("Tutorial-Start.png");
        auto controls=bindings::current;
        bindings::current[0]=SDL_SCANCODE_Z;
        check(actionName(1,0)==bindings::caption(0)&&actionName(4,3)==bindings::caption(16),"Tutorial eigene Tasten und Pad");
        Keys input[4]{};
        for(int i=0;i<course::lessons-1;++i){
            int station=course::step;
            Keys prev{};
            for(int j=0;j<390&&!course::delay;++j){
                Keys raw{};
                int f=frame+1;
                if(f>0)switch(station){
                    case 8:raw.move=-1;break;
                    case 9:raw.move=1;break;
                    case 10:case 11:raw.jump=f==2||f==20;break;
                    case 2:raw.hit=f==5;break;
                    case 12:raw.heavy=f<32;break;
                    case 3:raw.guard=f>=20;break;
                    case 13:raw.guard=true;raw.move=1;break;
                    case 4:raw.guard=true;raw.hit=f==10;break;
                    case 6:raw.special=f==3||f==70;break;
                    case 5:raw.special=f==1;raw.move=1;break;
                }
                input[0]=griffe::read(0,raw,prev);prev=raw;tick(input);
            }
            check(course::lesson==i&&course::passed&&course::delay,"Tutorial "+course::title[station]);
            if(!course::passed)break;
            while(course::delay)tick(input);
        }
        check(course::step==7&&rule==Classic&&p[0].hp==1&&p[1].hp==1,"Tutorial Abschlusskampf");
        bindings::current=controls;
        command(SDLK_TAB);
        if(course::step>=0)course::stop();
        check(scene==Lobby&&book.station==savedStation&&opt.rule==Classic,"Tutorial Fortschritt getrennt");
    }
    kursprobe(check);
    {
        auto path=saveFile;auto last=course::history;int prior=book.station;
        auto destination=course::destination;auto written=course::written;
        std::filesystem::create_directories("KursTest");
        saveFile="KursTest/Stempelpass.txt";course::loadStatus();course::history={};
        portal::tab=portal::pick=0;portal::enter();command(SDLK_RETURN);command(SDLK_F6);
        check(course::lesson==12&&course::advanced(),"Aufbaukurs Start");
        command(SDLK_TAB);command(SDLK_R);command(SDLK_ESCAPE);command(SDLK_Q);
        course::flushStatus();course::history={};course::loadStatus();
        check(course::history.last==13&&course::history.result[12]==1&&!course::history.result[13],"Kurs Lernstand und Ueberspringen");
        portal::enter();command(SDLK_RETURN);command(SDLK_F4);
        check(course::lesson==13&&course::step==15,"Kurs Fortsetzen nach Neuladen");
        command(SDLK_ESCAPE);command(SDLK_Q);
        portal::enter();command(SDLK_RETURN);command(SDLK_F5);snap("Kursauswahl.png");command(SDLK_DOWN);command(SDLK_RETURN);
        check(course::lesson==14&&course::step==16&&book.station==prior,"Kurs Station direkt");
        command(SDLK_ESCAPE);command(SDLK_Q);
        saveFile=path;course::history=last;course::destination=destination;course::written=written;
    }
    command(SDLK_F4);command(SDLK_SPACE);check(personnel::opened,"Personalakte");
    snap("Akte.png");command(SDLK_ESCAPE);command(SDLK_ESCAPE);
    command(SDLK_O);command(SDLK_TAB);command(SDLK_TAB);snap("Effekte.png");command(SDLK_ESCAPE);
    command(SDLK_F1);check(help,"Einweisung");command(SDLK_ESCAPE);
    rng.seed(43);command(SDLK_F6);
    for(int n=0;n<25000&&scene==Round;n++)tick(keys);
    check(scene==Result,"Schnellpartie bis Ergebnis");
    command(SDLK_TAB);snap("Abrechnung.png");command(SDLK_RETURN);
    check(scene==Round&&frame==-150,"Sofortige Revanche");
    scene=Lobby;page=0;mode[0]=1;mode[1]=2;mode[2]=4;mode[3]=5;cpuShow=false;begin();frame=450;
    p[0].hp=p[1].hp=0;p[0].wait=p[1].wait=70;
    Keys reactions[4]{};reactions[0].hit=true;reactions[1].move=-1;online::advance(reactions,{});
    check(council::panel.who==0&&council::panel.votes[1]==6,"Zwei ausgeschiedene Tastaturen");
    snap("Betriebsrat.png");
    shots={{200,300,120,0,0,38,8},{650,200,40,0,3,44,1},{417,320,100,0,0,38,9}};
    check(online::pairedMice(0),"Doppelklick bei gleichzeitiger Rundmail");
    shots.back().owner=3;check(!online::pairedMice(0),"Eine fremde Maus ersetzt keine eigene");
    shots.clear();
    auto stale=online::makeView();stale[1]=6;
    check(!online::receiveView(stale),"Protokoll 6 abgelehnt");
    online::Link guestProbe;guestProbe.id=2;p[2].mode=online::remote;
    online::Writer probe;probe.byte('B');probe.number(desk::sheet.id);probe.number(1);probe.byte(7);
    check(online::hostMessage(guestProbe,probe.data)&&!council::panel.votes[2],"Aktiver Gast darf nicht abstimmen");
    p[2].hp=0;
    check(online::hostMessage(guestProbe,probe.data)&&council::panel.votes[2]==1,"Ausgeschiedener Gast");
    frame+=30;check(online::hostMessage(guestProbe,probe.data)&&council::panel.votes[2]==1,"Doppelte Stimme verworfen");
    check(!online::hostMessage(guestProbe,probe.data.substr(0,8)),"Unvollständige Stimme abgelehnt");
    command(SDLK_ESCAPE);command(SDLK_Q);command(SDLK_ESCAPE);check(quit,"Geordnetes Beenden");
    {
        int heroes[8]={0,1,2,3,4,5,80,89};
        bool humans[8];std::fill_n(humans,8,true);
        auto prefs=viewOptions;int scale=typeScale;bool contrast=hub::contrast;
        hub::contrast=true;hub::palette();typeScale=3;viewOptions.value[2]=1;
        gross::begin(heroes,humans);
        Keys party[8]{};
        for(int i=0;i<8;i++)party[i].guard=true;
        for(int j=0;j<89+42;j++)gross::tick(party);
        check(std::all_of(std::begin(gross::state.seats),std::end(gross::state.seats),
              [](const auto& a){return a.shield==42;}),"Grosskampf Grenze an allen acht Plaetzen");
        snap("Grosskampf-Schild.png");
        gross::tick(party);
        check(!gross::state.seats[0].shield&&gross::state.seats[0].broken==29,"Grosskampf Bruch");
        gross::state.seats[2].x=gross::state.seats[1].x;gross::state.seats[2].y=gross::state.seats[1].y;
        online::Writer before,after;gross::write(before);
        snap("Grosskampf-Bruch.png");gross::write(after);
        check(before.data==after.data,"Grosskampf Anzeige veraendert keinen Kampfzustand");
        gross::stop();viewOptions=prefs;typeScale=scale;hub::contrast=contrast;hub::palette();
    }
    {
        auto profileBefore=saveFile,keysBefore=bindings::file;
        auto settingsBefore=viewOptions;int scale=typeScale;bool contrast=hub::contrast;
        auto dir=std::filesystem::current_path()/"Kampfhilfe-Test";
        std::filesystem::create_directories(dir);
        saveFile=dir/"Stempelpass.txt";bindings::file=dir/"Tasten.txt";
        combatBuffer=5;combatHints=true;bindings::practiceInfo=false;
        bindings::open();bindings::key(SDLK_F4);bindings::key(SDLK_F5);bindings::key(SDLK_F6);
        check(bindings::save(),"Kampfhilfen speichern");
        combatBuffer=0;combatHints=true;bindings::practiceInfo=false;bindings::loadCombat();
        check(combatBuffer==6&&!combatHints&&bindings::practiceInfo,"Kampfhilfen Profil laden");
        bindings::open();bindings::key(SDLK_F4);bindings::key(SDLK_ESCAPE);
        check(combatBuffer==6,"Pufferentwurf verworfen");
        bindings::open();bindings::key(SDLK_DELETE);check(bindings::save()&&combatBuffer==5,"Puffer Standard");
        saveFile=profileBefore;bindings::file=keysBefore;
        scene=Lobby;opt={};opt.stage=5;mode[0]=1;mode[1]=2;mode[2]=mode[3]=0;cpuShow=false;begin();frame=70;
        p[0].cd=2;Keys cmd[4]{};cmd[0].hit=true;tick(cmd);
        check(p[0].intent.remaining==5,"Aktionsfenster offen");
        command(SDLK_ESCAPE);command(SDLK_ESCAPE);cmd[0]={};tick(cmd);
        check(!p[0].intent.kind&&!p[0].attack,"Pause verwirft gepufferten Angriff");
        p[0].block=81;p[0].guarding=true;p[0].parry=15;p[1].inv=12;
        auto stable=online::makeView(-1,true);
        snap("Kampfhilfe.png");check(stable==online::makeView(-1,true),"Kampf-HUD nur lesend");
        p[0].fatigue=47;auto net=online::makeView(-1,true),old=online::makeView();
        check(online::receiveView(net)&&p[0].fatigue==47,"Schildtimer neu");
        check(online::receiveView(old)&&!p[0].fatigue,"Schildtimer Altformat");
        check(!online::receiveView(net.substr(0,net.size()-1)),"Unvollstaendiger Schildtimer");
        check(online::loadReplayView(net)&&p[0].fatigue==47,"Replay mit Schildtimer");
        hub::contrast=true;hub::palette();typeScale=3;viewOptions.value[2]=1;
        mode[2]=4;mode[3]=5;begin();frame=100;
        for(int i=0;i<4;i++){p[i].x=640;p[i].y=535;p[i].inv=i==3?0:i==2?1:i==1?12:13;}
        p[0].fatigue=47;p[0].block=90;p[0].stun=32;p[1].roll=12;
        p[2].guarding=true;p[2].block=83;p[3].parry=12;
        language::english=true;snap("Kampf-Vier.png");language::english=false;
        combatHints=false;snap("Kampf-Kompakt.png");combatHints=true;
        viewOptions=settingsBefore;typeScale=scale;hub::contrast=contrast;hub::palette();
    }
    {
        scene=Lobby;online::leave();hub::panel=0;portal::enabled=true;portal::enter();finder::shown=false;
        auto previous=saveFile;
        saveFile=std::filesystem::current_path()/"Mittwoch-Probe"/"Test.txt";
        wed::load();
        command(SDLK_N);
        check(hub::panel==wed::pageID&&wed::view==wed::Home,"Mittwoch im Hauptmenue");
        snap("Mittwoch.png");
        command(SDLK_X);check(hub::campus::background,"Firma im Hintergrund einschalten");
        command(SDLK_X);check(!hub::campus::background,"Firma im Hintergrund anhalten");
        command(SDLK_DOWN);command(SDLK_RETURN);
        check(wed::view==wed::Story7,"Kampagne VII Auswahl");
        command(SDLK_ESCAPE);command(SDLK_UP);command(SDLK_UP);command(SDLK_RETURN);
        check(wed::view==wed::Radio,"Jukebox ueber Menueumbruch");
        command(SDLK_ESCAPE);command(SDLK_ESCAPE);
        check(portal::visible&&!hub::panel,"Mittwoch verlassen");
        command(mapped(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER));
        check(hub::panel==wed::pageID,"Mittwoch per Controller");
        command(SDLK_DOWN);command(SDLK_DOWN);command(SDLK_RETURN);
        check(wed::view==wed::League,"Bundesliga Auswahl");
        command(SDLK_ESCAPE);command(SDLK_ESCAPE);
        saveFile=previous;
    }
    {
        namespace tour=hub::campus;
        namespace office=hub::firm;
        auto& d=office::data;
        hub::panel=36;portal::visible=false;office::testing=true;
        tour::world.errand=-1;tour::autoWalk=false;tour::map=false;
        tour::room(29);d.minutes=368;d.cash=200;
        office::key(SDLK_RETURN);
        check(d.cash==200&&tour::world.resultLine.find("05:59")!=string::npos,"Tresor um 06:08 mit Oeffnungszeit");
        snap("Tresor-Tag.png");
        d.minutes=359;
        office::click(640,611,SDL_BUTTON_LEFT);
        check(d.cash==250&&d.minutes==361&&tour::world.resultLine.find("+50")!=string::npos,"Tresor Klick um 05:59 einmal 50 Euro");
        snap("Tresor-Nacht.png");
        office::key(SDLK_KP_ENTER);
        check(d.cash==250&&tour::world.resultLine.find("00:00")!=string::npos,"Tresor keine doppelte Auszahlung");
        d.minutes=360;office::key(SDLK_RETURN);
        check(d.cash==250&&tour::world.resultTime>0,"Tresor Grenze 06:00");
        bool visible=true;
        for(int j=0;j<100;++j){
            hub::panel=36;tour::room(j);tour::world.resultLine.clear();
            office::key(SDLK_RETURN);
            if(hub::panel==36&&(tour::world.resultTime<=0||tour::world.resultLine.empty()))visible=false;
        }
        check(visible,"100 Stationen in Testkopie mit Ergebnis oder Bereichswechsel");
        for(int j:{67,74,63,64,73,79,92}){
            hub::panel=36;tour::room(j);tour::x=j==74?1140:340;tour::y=480;
            tour::actorId=j==74?32:0;
            office::key(SDLK_RETURN);
            check(tour::setting::exercise::active(j),"Stationsbewegung "+to_string(j));
            for(int n:{0,1,2}){
                tour::world.resultTime=4.5f-2.2f*n;
                snap(("Station-"+to_string(j)+"-"+to_string(n)+".png").c_str());
            }
            tour::tick(.12f);
            check(!tour::setting::exercise::active(j),"Stationsende "+to_string(j));
        }
    }
    {
        namespace tv=hub::broadcast::marathon;
        namespace ca=hub::campus;
        namespace mon=ca::control::monitor170;
        check(tv::selfTest(),"TV Spielplan Paarungen WM und Wiederaufnahme");
        check(online::tv::selfTest(),"TV Raum Stimmen Reaktionen und Paketgrenzen");
        check(ca::stadt::zeitung::test(),"Firmenstadt Gedächtnis und Archiv");
        auto oldSave=saveFile;saveFile.clear();
        hub::firm::testing=false;scene=Lobby;hub::panel=0;
        portal::enter();command(SDLK_4);
        check(tv::menu&&hub::panel==29,"TV Start Taste 4");
        tv::key(SDLK_ESCAPE);hub::panel=0;portal::enter();portal::point(1150,600,true);
        check(tv::menu&&hub::panel==29,"TV Marathonmenü per Klick");snap("TV200.png");
        tv::key(SDLK_F6);check(tv::on&&cpuShow,"TV KI-Start");
        if(tv::on){
            tv::key(SDLK_SPACE);int before=tv::ticks;tv::advance();
            check(tv::paused&&before==tv::ticks,"TV Pause");
            tv::key(SDLK_SPACE);
            Keys neutral[4]{};
            for(int i=0;i<18000&&tv::on&&tv::st.pos==0;i++){
                tick(neutral);hub::broadcast::tick();tv::advance();
            }
            check(tv::st.pos==1&&!tv::st.fault&&!tv::st.skip,"TV echter Kampf bis zum Wechsel");
            if(tv::on)tv::key(SDLK_ESCAPE);
        }
        check(!tv::on,"TV Ende");
        tv::menu=false;
        auto work=std::filesystem::current_path()/"Monitor200";
        std::filesystem::create_directories(work);
        saveFile=work/"Stempelpass.txt";
        leben::open(work);
        for(int i=0;i<600&&!leben::view.values[79].steps;++i){SDL_Delay(20);ca::senses(.02f);}
        hub::open(56);
        for(int i=0;i<1500&&!ca::control::ready();++i){SDL_Delay(20);hub::update(.02f);}
        check(ca::control::ready(),"Monitor Testkopie bereit");
        mon::shown=true;mon::tab=5;mon::item=0;
        mon::key(SDLK_F5,0,0);
        mon::key(SDLK_F6,0,0);
        check(mon::reference.valid&&mon::noteLine.ends_with(".csv")&&std::filesystem::exists(work/mon::noteLine)&&std::filesystem::exists(std::filesystem::path(work/mon::noteLine).replace_extension(".json")),"Monitor CSV und JSON geschrieben");
        auto sample=mon::take();
        bool valid=true;
        for(int i=0;i<castSize;++i)for(int j=0;j<6;++j)
            valid&=mon::read(sample,5,j,i,0).value==ca::stadt::zeitung::metrics(i)[j];
        check(valid,"Monitor 600 Karrierewerte");snap("Karriere200.png");
        ca::control::closeConsole();leben::close();saveFile=oldSave;
    }
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();
    return errors?3:0;
}
