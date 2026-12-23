#pragma once
// Render actual live room data to the same software surface used in testGame.
// Never capture the invitation or the fingerprint pane.
bool roomPicture(const char* path){
    if(online::pane==online::Pane::Connection||r)return false;
    auto surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    if(!surface)return false;
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r){SDL_DestroySurface(surface);return false;}
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    online::draw();flush();SDL_RenderPresent(r);
    bool saved=SDL_SavePNG(surface,path);
    clearText();SDL_DestroyRenderer(r);r=nullptr;SDL_DestroySurface(surface);
    return saved;
}
// Four separate instances use the normal TLS transport and a loopback-only host.
// The host waits for all three clients to confirm every transition before moving on.
int roomProof(const string& job,std::ostream& out){
    using namespace online;
    const bool master=job=="Raumhost",guest=job=="Spieler";
    auto signal=[&](string name){return std::filesystem::exists(name+".tmp");};
    auto mark=[&](string name){std::ofstream(name+".tmp")<<"OK";};
    auto seen=[&](int i){return job+to_string(i);};
    string pin;
    if(master){
        mode[0]=1;mode[1]=0;mode[2]=2;mode[3]=3;
        if(!startHost(true))return 41;
        Link intruder;
        if(hostMessage(intruder,"EPOST14-*")||intruder.id!=-1)return 42;
        blocked.push_back(intruder.ip);
        if(hostMessage(intruder,"EPOST14-"+code)||intruder.id!=-1)return 78;
        blocked.clear();
        intruder.id=4;
        if(hostMessage(intruder,"K1")||hostMessage(intruder,"M1")||hostMessage(intruder,"A1"))return 43;
        if(receiveRoster(online::roster()+"x"))return 44;
        audienceEnabled=true;requireReady=true;listed=true;advertised=UINT64_MAX; // loopback only, no broadcasts
        std::ofstream("Raum8.tmp")<<invitation();
    }else{
        string s;std::ifstream("Raum8.tmp")>>s;
        if(!parseInvite(s))return 45;
        if(guest){
            pin=expectedPin;
            if(!init())return 73;
            auto advert=announcement();
            directoryEntry("127.0.0.1",advert.data(),6,SDL_GetTicks());
            if(!found.empty())return 46;
            message.clear();pane=Pane::Directory;directory=udp(false,true);
            sockaddr_in dest{};int size=sizeof(dest);
            if(getsockname(directory,(sockaddr*)&dest,&size))return 71;
            std::ofstream("Empfang.tmp")<<ntohs(dest.sin_port);
            for(int j=0;j<2000&&found.empty();j++){receiveListings();SDL_Delay(2);}
            if(found.size()!=1||found.front().address!="127.0.0.1"||found.front().free!=2)return 47;
            if(!roomPicture("Serverbrowser.png"))return 74;
            saveFile="Raumprofil.txt";
            directoryKey(SDLK_F);saved.clear();loadBook();
            if(saved.size()!=1||saved.front().address!="127.0.0.1")return 48;
            inBook=true;directoryKey(SDLK_DELETE);loadBook();
            if(!saved.empty())return 49;
            saveFile.clear();inBook=false;
            directoryKey(SDLK_RETURN);
            if(!publicJoin||!code.empty()||!expectedPin.empty()||state!=Connecting)return 50;
        }else{
            watchOnly=true;
            if(!join())return 51;
        }
    }
    bool checked=false,detached=false,resumed=false,sent=false,audienceOK=false;
    Uint64 lastTalk=0;
    int running=-1;
    auto start=SDL_GetTicks();
    while(SDL_GetTicks()-start<30000){
        online::poll();
        Keys local[4]{};
        if(master){
            if(running<0){
                if(!sent&&signal("Empfang")){
                    int target=0;
                    if(std::ifstream("Empfang.tmp")>>target){
                        if(target<1024||target>65535)return 80;
                        SOCKET source=udp(true,true);
                        sent=announceTo(source,INADDR_LOOPBACK,(unsigned short)target);closeFd(source);
                        if(!sent)return 72;
                    }
                }
                if(!checked&&people()==3&&observerCount()==2){
                    if(startAllowed()||!panel||pane!=Pane::Roster)return 52;
                    closeExtras();panel=false;checked=true;mark("Bereit");
                }
                if(checked&&signal("TribuneA-Ton")&&signal("TribuneB-Ton")&&members.prepared[1]&&members.votes[1]==arenaCount-1&&members.rtt[1]){
                    if(slot[1]!=castSize-1||!startAllowed()||!listed)return 53;
                    online::show();online::mouse(210,638); // First tile, before F7 / TV
                    if(pane!=Pane::Roster)return 75;
                    int previous=slot[0];
                    online::mouse(320,249);
                    if(slot[0]!=(previous+1)%castSize||slot[1]!=castSize-1)return 110;
                    online::key(SDLK_Z);
                    if(slot[0]!=previous)return 111;
                    online::mouse(980,540);if(opt.stage!=arenaCount-1)return 54;
                    if(!roomPicture("Raum.png"))return 76;
                    extrasKey(SDLK_ESCAPE);online::key(SDLK_ESCAPE);if(panel)return 77;
                    out<<"Zwei Zuschauer, lokaler P3, Bereitpflicht, Wahl, Ping "<<members.rtt[1]<<" ms OK"<<std::endl;
                    opt.chaos=false;opt.hazards=false;opt.expanded=true;opt.frequency=0;opt.rule=Classic;
                    startMatch();
                    if(scene!=Round||p[1].mode!=remote||p[2].mode!=2)return 55;
                    Uint64 lastAction=10;
                    inactivity(1,{},lastAction,true,10+idleTime-1);if(p[1].mode!=remote)return 103;
                    inactivity(1,{},lastAction,true,10+idleTime);if(p[1].mode!=3||!badge[1].afk)return 104;
                    Keys resumedKeys{};resumedKeys.move=1;
                    inactivity(1,resumedKeys,lastAction,true,11+idleTime);if(p[1].mode!=remote||badge[1].afk)return 105;
                    out<<"AFK-Grenze 45 Sekunden, Rueckkehr und Tribuenenchat OK"<<std::endl;
                    running=0;
                }
            }else{
                if(running==0){
                    if(mode[1]==3&&p[1].mode==3&&!claims[1].key.empty())detached=true;
                    if(detached&&mode[1]==remote&&p[1].mode==remote&&claims[1].key.empty()&&!resumed){
                        resumed=true;out<<"KI-Ersatz, erneute TLS-Verbindung und gleicher Platz OK"<<std::endl;
                    }
                }
                auto n=to_string(running);
                if(resumed&&signal("Spieler"+n)&&signal("TribuneA"+n)&&signal("TribuneB"+n)){
                    if(++running==RuleCount){
                        out<<RuleCount<<" Modi auf Gast und beiden Tribuenen OK"<<std::endl;
                        mark("Fertig");
                        return 0;
                    }
                    scene=Lobby;opt.stage=running%arenaCount;opt.rule=running;
                    chapter=0;cpuShow=running==Cup;
                    if(running==Mole)modi::secret=1;
                    begin();
                    if(running==Teams){
                        teamOnly=true;
                        if(audible(0,1)||!audible(0,2)||audible(1,0))return 56;
                        teamOnly=false;
                    }
                }
            }
        }else if(state==Guest){
            if(viewer==guest)return 57;
            if(viewer&&audienceEnabled&&scene==Lobby){
                if(!audienceOn())officeKey(SDLK_C);
                if(SDL_GetTicks()-lastTalk>24){
                    lastTalk=SDL_GetTicks();
                    sendAudio(voice::encode(voice::Frame{}));
                }
                if(!audienceOK&&voice::players[server.id==4?5:4].output){
                    mark(job+"-Ton");audienceOK=true;
                }
            }
            if(guest&&!sent&&signal("Bereit")){
                if(seat!=1)return 58;
                selectRole(0);extras();
                online::mouse(390,249);
                if(slot[seat]!=castSize-1)return 112;
                online::key(SDLK_X);
                if(slot[seat]!=0)return 113;
                online::key(SDLK_Z);
                extrasKey(SDLK_Q);extrasKey(SDLK_R);
                extrasKey(SDLK_DOWN);
                if(voice::players[0].gain!=90)return 59;
                extrasKey(SDLK_S);
                if(!voice::players[0].silenced)return 60;
                extrasKey(SDLK_S);
                saveFile="Raumprofil.txt";extrasKey(SDLK_M);saveFile.clear();
                string record;std::ifstream report("Meldungen.txt");std::getline(report,record);
                if(record.find("HOST")==string::npos||record.find(address)!=string::npos||record.find(pin)!=string::npos)return 79;
                closeExtras();sent=true;
                out<<"UDP-Loopback, LAN-Auswahl, Favorit, Rollenwechsel, Lautstaerke, Stumm und lokale Meldung OK"<<std::endl;
            }
            if(scene==Round&&opt.rule>running){
                if(guest&&!detached){
                    if(opt.rule!=Classic)return 61;
                    server.reset();lostLink();detached=true;
                    if(!retryAt)return 62;
                    continue;
                }
                if(viewer&&(!watching()||seat!=0))return 63;
                if(viewer&&opt.rule==Classic){
                    if(!cameraKey(SDLK_TAB)||!cameraKey(SDLK_RIGHT)||!cameraActive()||camera().w>=1280)return 106;
                    viewMode=0;
                }
                if(guest&&(seat!=1||slot[seat]!=castSize-1))return 64;
                if(opt.rule==Classic&&(opt.stage!=arenaCount-1||opt.hazards||!opt.expanded))return 65;
                if(opt.rule==Cup&&(!watching()||!onlyBots()))return 66;
                if(opt.rule==Mole&&run.shift.hidden!=(guest?1:4))return 67;
                running=opt.rule;
                out<<"Spielbild "<<running<<" "<<rules[running]<<" OK"<<std::endl;
                mark(seen(running));
                if(running==RuleCount-1)return 0;
            }
        }else if(state==Connecting&&!comparePin.empty()){
            if(!guest||pin!=comparePin)return 68;
            verified=true;
        }else if(state==Off&&!retryAt){out<<message<<std::endl;return 69;}
        if(state==Guest||master)advance(local,{});
        SDL_Delay(4);
    }
    out<<"Zeitlimit bei "<<running<<"  "<<message<<std::endl;return 70;
}
