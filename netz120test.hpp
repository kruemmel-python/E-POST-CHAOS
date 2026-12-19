#pragma once
// Run a complete room with distinct game processes. The last entrant replaces a
// live bot. Once all peers have the backup ticket, lose TCP without sending !.
int groupProof(const string& job,std::ostream& out){
    using namespace online;
    const bool big=job.starts_with("Acht"),owner=job.back()=='0';
    int count=big?8:4,watch=big?16:0;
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
