#pragma once
// Run a complete room with distinct game processes. The last entrant replaces a
// live bot. Once all peers have the backup ticket, lose TCP without sending !.
int campusProof(std::ostream& out){
    using namespace online;
    if(!startHost(true))return 170;
    hub::firm::data.roomId=12;
    int visits=hub::firm::data.visited2;
    for(int cause=0;cause<4;cause++){
        openLeague();leagueKey(SDLK_9);syncTour();
        if(hub::panel!=36||hub::firm::data.roomId!=12)return 171;
        hub::campus::room(99);
        if(hub::firm::data.roomId!=99||hub::firm::data.visited2!=visits)return 172;
        worldPosition(105,456,321,99);
        if(positions[0].area!=105)return 173;
        if(cause==0)hub::key(SDLK_ESCAPE);
        if(cause==1){startLarge();startLarge();if(!gross::active())return 174;}
        if(cause==3)leave();
        syncTour(cause==2);
        if(hub::panel||visitPanel||hub::firm::data.roomId!=12)return 175;
        if(cause==1)stopLarge();
    }
    out<<"Lokaler Raum nach Esc, Grosskampf, Spielende und Trennung erhalten."<<std::endl;
    opt.rule=DeveloperWar;opt.stage=79;watchOnly=false;strictMode=true;groupSize=3;
    auto now=SDL_GetTicks();
    found={{"127.0.0.1","A",79,Teams,4,now+1000},{"127.0.0.2","B",79,DeveloperWar,2,now+1000},
           {"127.0.0.3","C",79,DeveloperWar,4,now+1000}};
    found[2].locked=true;autoMatch=true;matching(now);
    if(!autoMatch)return 176;
    found[2].locked=false;matching(now);
    if(autoMatch||selected!=2)return 177;
    found[2].until=now;if(seekMatch(now)!=-1)return 178;
    strictMode=false;groupSize=1;matchEight=true;
    found[1].big=true;
    if(seekMatch(now)!=1)return 186;
    matchEight=false;matchStage=true;found[1].arena=98;
    if(seekMatch(now)!=0)return 187;
    matchStage=false;matchPhase=2;found[0].live=true;
    if(seekMatch(now)!=0)return 188;
    matchPhase=0;friendsOnly=true;saved={{found[0].address,"Test"}};
    if(seekMatch(now)!=0)return 189;
    friendsOnly=false;saved.clear();found[1].arena=79;found[0].live=false;found[0].rule=DeveloperWar;
    recent={{found[1].address,480,100,now},{found[0].address,18,4,now}};
    if(seekMatch(now)!=0||latency(found[0].address,now+900001)>=0)return 190;
    recent.clear();
    out<<"Groesse, Arena, Live-Phase, Freunde und Ablauf der Verbindungswerte OK"<<std::endl;
    out<<"Laufende Suche, Gruppengroesse, Modus, Kennwort und Ablauf geprueft."<<std::endl;
    return 0;
}
int groupProof(const string& job,std::ostream& out){
    using namespace online;
    const bool big=job.starts_with("Acht"),owner=job.back()=='0';
    int count=big?8:4,watch=big?24:0;
    auto seen=[&](string phase){
        for(int j=0;j<watch;j++)if(!std::filesystem::exists("Rang"+phase+to_string(gallery(j))+".tmp"))return false;
        return true;
    };
    string tag=big?"Acht":"Vier";
    auto file=[&](string key){return tag+key+".tmp";};
    auto mark=[&](string key){std::ofstream(file(key))<<"OK";};
    auto all=[&](string name,int first){
        for(int j=first;j<count;j++)if(!std::filesystem::exists(file(name+to_string(j))))return false;
        return true;
    };
    if(owner){
        if(!startHost(true))return 141;
        for(int i=1;i<4;i++)mode[i]=3;
        mode[0]=1;opt.rule=Classic;opt.chaos=false;opt.stage=arenaCount-1;opt.modern=true;
        successorEnabled=true;lateEntry=true;
        if(big)startLarge();
        std::ofstream(file("Start"))<<invitation();
    }else{
        string s;std::ifstream(file("Start"))>>s;
        if(!parseInvite(s)||address!="127.0.0.1"||!join())return 142;
    }
    int original=-1,phase=0;
    bool kept=false,prepared=false,signaled=false,confirmed=false;
    auto started=SDL_GetTicks();Uint64 stable=0;
    while(SDL_GetTicks()-started<43000){
        online::poll();auto now=SDL_GetTicks();
        bool running=big?gross::active():scene==Round;
        int progress=big?gross::state.clock:frame;
        if(state==Guest||host()){
            int me=playerIndex();
            if(original<0)original=me;
            if(me!=original||me<0||me>=count){
                out<<"Platz bei Uebergang von "<<original<<" zu "<<me<<" / state="<<state<<" hostDriver="<<hostDriver<<std::endl;
                return 143;
            }
            if(!running&&!kept){
                worldPosition(4,40+me*33,212,me+1);
                if(state==Guest&&me==1&&successorEnabled&&!standby)officeKey(SDLK_Y);
                if(state==Guest&&!prepared){selectRole(castSize-1-me);prepared=true;}
            }
            if(owner){
                if(!phase&&people()==count-2+watch&&nextHost==1){
                    bool positioned=true;
                    for(int i=1;i<count-1;i++)
                        if(positions[i].area!=4||positions[i].x!=40+i*33||positions[i].role!=i+1)positioned=false;
                    if(big)for(int i=8;i<32;i++)
                        if(positions[i].area!=105||positions[i].x!=40+i*33||positions[i].role!=99)positioned=false;
                    if(positioned){
                        out<<count<<"er Raum, Weltpositionen und TLS-Freiwilliger OK"<<std::endl;
                        if(big){openLeague();if(!roomPicture("Spielnetz.png"))return 144;startLarge();}
                        else {cpuShow=false;begin();}
                        phase=1;
                    }
                }
                if(phase==1&&progress>20){mark("Eintritt");phase=2;}
                if(phase==2&&people()==count-1+watch&&all("Anwesend",1)&&seen("Vor")){
                    if(!stable)stable=now;
                    if(now-stable>=750){
                        out<<"Alle "<<count<<" Plaetze aktiv, "<<watch<<" Zuschauer, Eintritt bei laufender Partie, TCP-Abriss bei Tick "<<progress<<std::endl;
                        closeFd(listener);for(auto& x:peers)x.reset();
                        return 0;
                    }
                }
            }else if(!kept&&running&&nextHost==1&&progress>30){
                bool live=true;
                for(int i=1;i<count;i++)if(big?!gross::state.seats[i].human:p[i].mode!=remote)live=false;
                if(live&&!signaled){
                    mark("Anwesend"+to_string(me));signaled=true;
                    out<<"P"<<me+1<<" aktiv vor Wechsel bei "<<progress<<std::endl;
                }
            }else if(kept&&running&&progress>30){
                if(host()){
                    if(me!=1||!signaled)return 145;
                    if(people()==count-2+watch&&all("Zurueck",2)&&seen("Nach")){
                        if(now<waitForGuests+200){Keys k[4]{};advance(k,{});SDL_Delay(3);continue;}
                        if(big){
                            if(gross::state.seats[0].human||!gross::state.seats[1].human)return 146;
                        }else if(p[0].mode!=3||p[1].mode!=1)return 147;
                        mark("Fertig");
                        out<<count<<"er Raum aus laufendem Kampf fortgesetzt, alte Gaeste wiederhergestellt, Ex-Host KI bei Tick "<<progress<<std::endl;
                        SDL_Delay(250);return 0;
                    }
                }else{
                    if(!server.secure||expectedPin.empty()||me==1||!signaled)return 148;
                    if(!confirmed){mark("Zurueck"+to_string(me));confirmed=true;}
                    if(std::filesystem::exists(file("Fertig"))){
                        out<<"P"<<me+1<<" sicher wieder auf eigenem Platz bei Tick "<<progress<<std::endl;return 0;
                    }
                }
            }
            Keys local[4]{},action{};
            if(running){action.guard=progress%80<35;action.hit=progress%34==4;}
            advance(local,action);
        }else if(retryAt||transfer.pending||reconnects)kept=true;
        else if(state==Off){out<<"Getrennt: "<<message<<std::endl;return 149;}
        SDL_Delay(7);
    }
    out<<"Zeitablauf state="<<state<<" P="<<original<<" phase="<<phase<<" live="<<people()<<" next="<<nextHost<<" frame="<<frame<<" gross="<<gross::state.clock<<" "<<message<<std::endl;
    return 150;
}

int galleryProof(std::ostream& out){
    using namespace online;
    string s;std::ifstream("AchtStart.tmp")>>s;
    if(!parseInvite(s)||address!="127.0.0.1")return 151;
    watchOnly=true;
    if(!join())return 152;
    int original=-1;bool kept=false,before=false,after=false;
    auto start=SDL_GetTicks();
    while(SDL_GetTicks()-start<43000){
        online::poll();
        if(state==Guest){
            if(original<0)original=server.id;
            if(!viewer||playerIndex()!=-1||!audience(server.id)||server.id!=original||!server.secure)return 153;
            if(!gross::active()&&!kept&&visitorIndex()>=8)worldPosition(105,40+visitorIndex()*33,212,99);
            if(gross::active()&&gross::state.clock>30){
                if(!before&&nextHost==1&&!kept){
                    std::ofstream("RangVor"+to_string(original)+".tmp")<<gross::state.clock;before=true;
                }
                if(kept&&before&&!after){
                    std::ofstream("RangNach"+to_string(original)+".tmp")<<gross::state.clock;after=true;
                }
                if(after&&std::filesystem::exists("AchtFertig.tmp")){
                    out<<"Zuschauer "<<galleryIndex(original)+1<<" mit TLS auf der Tribuene vor und nach Hostwechsel"<<std::endl;
                    return 0;
                }
            }
            Keys local[4]{};advance(local,{});
        }else if(retryAt||transfer.pending||reconnects)kept=true;
        else if(state==Off){out<<"Getrennt: "<<message<<std::endl;return 154;}
        SDL_Delay(7);
    }
    out<<"Zeitablauf Z "<<original<<" vorher "<<before<<" nachher "<<after<<" "<<message<<std::endl;return 155;
}
