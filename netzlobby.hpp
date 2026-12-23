#pragma once
// The LAN view never sends probes. A saved name identifies an address, not a trusted TLS key.
int confirmKick=-1;
Uint64 confirmation=0;
bool confirmOpen=false;
void closeExtras(){
    autoMatch=false;closeFd(directory);pane=Pane::Connection;
    message.clear();confirmKick=-1;confirmOpen=false;
}
void extras(){
    if(pane!=Pane::Connection){closeExtras();return;}
    message.clear();confirmOpen=false;confirmKick=-1;
    if(inRoom()&&(large||myVoiceId()>=6)){openLeague();return;}
    if(inRoom()){pane=Pane::Roster;member=host()?1:0;return;}
    if(state!=Off||!init())return;
    pane=Pane::Directory;inBook=false;selected=0;
    found.clear();loadBook();directory=udp(false);
    if(directory==INVALID_SOCKET)message="UDP 47932 belegt. Favoriten und Direktbeitritt bleiben verfügbar.";
}
void directoryKey(SDL_Keycode k){
    auto& list=inBook?saved:found;
    if(k==SDLK_G){region=(region+1)%7;found.clear();selected=queryOffset=0;message="Region   /   "+zones[region];return;}
    if(k==SDLK_TAB||k==SDLK_RIGHT||k==SDLK_LEFT){
        inBook=!inBook;selected=0;message.clear();return;
    }
    if(k==SDLK_Z){watchOnly=!watchOnly;return;}
    if(!inBook&&(k==SDLK_8||k==SDLK_A||k==SDLK_W||k==SDLK_B)){
        if(k==SDLK_8)matchEight=!matchEight;
        if(k==SDLK_A)matchStage=!matchStage;
        if(k==SDLK_W)matchPhase=(matchPhase+1)%3;
        if(k==SDLK_B)friendsOnly=!friendsOnly;
        message.clear();matching(SDL_GetTicks());return;
    }
    if(k==SDLK_M&&!inBook){
        autoMatch=!autoMatch;message.clear();matching(SDL_GetTicks());return;
    }
    if(!inBook&&(k==SDLK_PLUS||k==SDLK_EQUALS||k==SDLK_MINUS||k==SDLK_R)){
        if(k==SDLK_R)strictMode=!strictMode;
        else groupSize=clamp(groupSize+(k==SDLK_MINUS?-1:1),1,8);
        message.clear();matching(SDL_GetTicks());return;
    }
    autoMatch=false;
    if(k==SDLK_K&&!inBook){
        string tag=clipboard();int pick=-1;
        for(int i=0;i<int(found.size());i++)if(found[i].tag==tag){
            if(pick>=0){message="Kurzcode doppelt. Adresse direkt auswählen.";return;}
            pick=i;
        }
        if(pick<0){message="Kurzcode aus der Zwischenablage nicht gefunden.";return;}
        selected=pick;message="Raum gefunden. Adresse prüfen und mit Enter bestätigen.";return;
    }
    if(list.empty())return;
    int count=int(list.size());
    selected=clamp(selected,0,count-1);
    if(k==SDLK_UP)selected=(selected+count-1)%count;
    if(k==SDLK_DOWN)selected=(selected+1)%count;
    string ip=list[selected].address;
    if(k==SDLK_F)bookmark(ip);
    if(k==SDLK_N)bookmark(ip,false,true);
    if(inBook&&k==SDLK_DELETE)bookmark(ip,true);
    if(k!=SDLK_RETURN&&k!=SDLK_KP_ENTER)return;
    if(!inBook&&list[selected].locked&&phrase.empty()){message="Unter D und P das kopierte Passwort einsetzen.";return;}
    address=ip;publicJoin=!inBook;expectedPin.clear();code.clear();
    closeExtras();focus=2;
    if(publicJoin){
        if(!join())publicJoin=false;
    }else message="Für diesen Favoriten den aktuellen Raumcode eingeben.";
}
void localReport(){
    if(saveFile.empty()){message="Lokales Profil nicht verfügbar";return;}
    if(!connected(member)||(!viewer&&member==myVoiceId())){message="Einen anderen verbundenen Platz wählen";return;}
    SYSTEMTIME stamp{};GetSystemTime(&stamp);
    auto file=saveFile.parent_path()/"Meldungen.txt";
    std::ofstream out(file,std::ios::app);
    out<<stamp.wYear<<'-'<<stamp.wMonth<<'-'<<stamp.wDay<<" UTC "<<stamp.wHour<<':'<<stamp.wMinute
       <<"  EPC14  "<<channelName(member)<<"  "<<roles[slot[member]].name<<"  "
       <<rules[opt.rule]<<"  "<<stages[opt.stage]<<"  Szene "<<scene<<"  Frame "<<frame<<'\n';
    out.close();
    message=out?"Meldung lokal in Meldungen.txt gespeichert. Zum Teilen selbst ergänzen.":"Meldung konnte nicht gespeichert werden.";
}
void manage(int target){
    for(auto& peer:peers)if(peer.id==target&&target>0){
        if(confirmKick!=target||confirmation!=peer.instance){confirmKick=target;confirmation=peer.instance;message="Noch einmal drücken, um diese IP für den Raum zu sperren.";return;}
        if(blocked.size()>=64){message="Sperrliste voll. Raum neu eröffnen.";return;}
        auto ip=peer.ip;
        blocked.push_back(ip);
        for(auto& x:peers)if(x.valid()&&x.ip==ip){x.session.clear();dropPeer(x);}
        confirmKick=-1;message="Alle Verbindungen dieser IP bis zum Schließen gesperrt.";return;
    }
    message="Der Platz ist nicht online.";
}
bool canPickInRoster(){
    return scene==Lobby&&inRoom()&&!viewer&&!large&&!gross::active()&&
        (host()||(state==Guest&&server.player()&&seat>0&&seat<4));
}
void rosterKey(SDL_Keycode k){
    bool voting=scene==Lobby&&!viewer&&!gross::active()&&myVoiceId()<4;
    int me=myVoiceId();
    if(k!=SDLK_P)confirmOpen=false;
    if(k!=SDLK_B&&k!=SDLK_7&&k!=SDLK_8)confirmKick=-1;
    if(k==SDLK_LEFT||k==SDLK_RIGHT){member=(member+(k==SDLK_LEFT?3:1))%4;return;}
    if(k==SDLK_M){localReport();return;}
    if(host()&&(k==SDLK_B||k==SDLK_7||k==SDLK_8)){manage(k==SDLK_B?member:k==SDLK_7?4:5);return;}
    if(viewer)return;
    if((k==SDLK_Z||k==SDLK_X)&&canPickInRoster()){
        int next=(slot[me]+castSize+(k==SDLK_Z?-1:1))%castSize;
        if(host())slot[0]=next;
        else{
            selectRole(next);
            members.prepared[me]=false;
        }
        return;
    }
    if(k==SDLK_UP||k==SDLK_DOWN){
        if(!connected(member)||member==me){message="Zum Regeln einen anderen verbundenen Platz wählen";return;}
        voice::players[member].adjust(k==SDLK_UP?10:-10);message.clear();return;
    }
    if(k==SDLK_S){mutePlayer(member);return;}
    if(k==SDLK_T){
        changeRoute(teamOnly?RoomVoice:TeamVoice);return;
    }
    if(!voting)return;
    if(k==SDLK_R||(!host()&&(k==SDLK_RETURN||k==SDLK_KP_ENTER))){
        if(host())requireReady=!requireReady;
        else if(!server.write(string("A")+char(!members.prepared[me]))){lostLink();return;}
        message.clear();return;
    }
    if(k==SDLK_TAB||k==SDLK_E||k==SDLK_Q){
        int next=(members.votes[me]+(k==SDLK_Q?arenaCount:1)+1)%(arenaCount+1)-1;
        if(!host()&&!server.write(string("M")+char(next+1))){lostLink();return;}
        members.votes[me]=next;message.clear();return;
    }
    if(host()&&(k==SDLK_RETURN||k==SDLK_KP_ENTER)){approveVote();return;}
    if(host()&&k==SDLK_P){
        if(!listed&&!confirmOpen){
            confirmOpen=true;message="Alle, die deinen Host erreichen, können ohne Code beitreten. P erneut zum Freigeben.";return;
        }
        confirmOpen=false;advertise();
        if(listed&&voice::automatic)voice::changeMode();
    }
}
void extrasKey(SDL_Keycode k){
    if(k==SDLK_ESCAPE||k==SDLK_F5||k==SDLK_L||k==SDLK_SPACE){closeExtras();return;}
    if(pane==Pane::League){leagueKey(k);return;}
    if(pane==Pane::Office){officeKey(k);return;}
    if(pane==Pane::Directory)directoryKey(k);
    else rosterKey(k);
}
void optionTile(int index,int total,int y,string text,bool on=false){
    float width=1120.f/total,x=80+index*width;
    stripe(x,y,width-14,41,on?gold:0x393e60,10);
    label(text,x+width/2,y+20,18,on?ink:milk,1,0,width-32);
}
void drawDirectory(){
    label("SERVERBROWSER     /     G   "+zones[region],640,105,39,milk);
    optionTile(0,3,155,"TAB    Räume   /   "+to_string(found.size()),!inBook);
    optionTile(1,3,155,"TAB    Freunde   /   "+to_string(saved.size()),inBook);
    optionTile(2,3,155,watchOnly?"Z    Zuschauen":"Z    Mitspielen",watchOnly);
    auto& list=inBook?saved:found;
    selected=clamp(selected,0,max(0,int(list.size())-1));
    if(list.empty()){
        label(inBook?"Noch keine Favoriten":"Suche nach offenen Räumen …",640,320,31,milk,1);
        label(inBook?"F speichert die aktuelle IP im Verbindungsmenü.":"Der Host schaltet seinen Raum im Online-Menü unter L und P frei.",640,374,20,pale,1);
    }
    for(int j=0;j<6;j++){
        int i=6*(selected/6)+j;if(i>=int(list.size()))break;
        auto& room=list[i];int y=217+j*54;
        box(83,y,1110,49,selected==i?gold:0x242944);
        C fg=selected==i?ink:milk;
        // Bookmarks are user input. For LAN entries localize only the metadata.
        string title=inBook||room.tag.empty()?room.label:string(room.outside?"":"LAN ")+room.tag+
            (room.regionId?" "+language::translate(zones[room.regionId]):"")+(room.big?" 8P":"")+
            (room.live?" "+language::translate("LIVE"):"")+(room.locked?" • PW":"");
        label(title,256,y+23,20,fg,1,0,290,false);
        label(room.address,542,y+23,20,fg,1,0,252,false);
        bool live=std::any_of(found.begin(),found.end(),[&](const Place& e){return e.address==room.address&&e.until>SDL_GetTicks();});
        label(inBook?(live?"Raum sichtbar   /   Code prüfen":"Kein aktiver Raumeintrag"):rules[room.rule]+"   /   "+stages[room.arena]+"   /   frei "+to_string(room.free),912,y+23,19,fg,1,0,510);
    }
    string filters=string("A   ")+(matchStage?stages[opt.stage]:"Alle Arenen")+"    /    8   "+(matchEight?"Nur Großkampf":"Alle Größen")+
        "    /    W   "+(matchPhase==1?"Lobby":matchPhase==2?"Laufende Partie":"Jede Phase")+"    /    B   "+(friendsOnly?"Nur Freunde":"Alle Hosts")+"    /    K   Kurzcode";
    label(message.empty()?(inBook?"N   Spitzname aus Zwischenablage    •    D   Passwort und Vermittlung":filters):message,640,568,19,gold,1,0,1100);
    optionTile(0,3,606,"F    Adresse speichern");
    optionTile(1,3,606,inBook?"Entf    Entfernen":"N    Mit Namen speichern");
    optionTile(2,3,606,inBook?"Enter    Adresse übernehmen":"Enter    Verbinden",true);
    label(inBook?"Anzeige meldet nur gelistete Räume an der Adresse   /   Fingerabdruck vergleichen":
        "M   Suche   /   + −   Plätze "+to_string(groupSize)+"   /   R   "+(strictMode?rules[opt.rule]:"Alle Modi")+"   /   Fingerabdruck vergleichen",640,685,18,pale,1,0,1100);
}
void drawRoster(){
    label(viewer?"TRIBÜNE":"RAUM & TEAM",640,106,46,milk);
    if(!viewer)label((host()||modernAuthority)?(language::english?"Input buffer 5 ticks":"Puffer 5 Schritte"):
        (language::english?"Legacy host / no confirmation":"Altmodus / ohne Bestätigung"),1015,108,17,pale,1,0,320);
    label(rules[opt.rule]+"   /   "+stages[opt.stage]+"       •       "+(listed?"OFFEN":"PRIVAT")+"       •       Tribüne   "+to_string(observerCount())+" / 24",640,156,20,gold,1,0,1100);
    for(int i=0;i<4;i++){
        bool here=connected(i),me=i==myVoiceId()&&!viewer;
        auto& voiceIn=voice::players[i];auto& r=roles[slot[i]];
        int x=83+280*i,y=185;
        if(member==i)box(x-4,y-4,274,282,gold);
        box(x,y,266,274,0x262b49);box(x+6,y+6,254,92,r.shade);
        actor(slot[i],x+126,y+98,.92f,1,0,0,0,false,true);
        stripe(x+6,y+6,78,32,ink,8);label(channelName(i),x+49,y+21,17,milk,1);
        label((badge[i].name.empty()?"":badge[i].name+"   /   ")+language::translate(r.name),x+133,y+117,21,milk,1,0,241,false);
        string status=!here?(!mode[i]?"Frei":mode[i]==3?"KI":"Lokal"):i==0?"Host":members.prepared[i]?"Bereit":"Wartet";
        if(badge[i].afk)status="AFK   /   KI";
        int ping=members.rtt[i];
        if(here&&i)status+=ping?"   •   "+to_string(ping)+" ms":"   •   …";
        label(status,x+133,y+153,18,ping>150?red:members.prepared[i]?0x45efcb:pale,1);
        label(!here||members.votes[i]<0?"—":stages[members.votes[i]],x+133,y+185,18,gold,1,0,245);
        bool talking=me?voice::sending():voiceIn.activeUntil>SDL_GetTicks();
        string audio=viewer||!here?"—":!voice::enabled?"Chat aus":me?(talking?"Du sendest":"Du"):voiceIn.silenced?"Stumm":
            string(talking?"Spricht   ":"Stimme   ")+to_string(voiceIn.gain)+" %";
        label(audio,x+133,y+223,18,talking?0x45efcb:milk,1);
        if(me&&canPickInRoster()){
            for(int offset:{8,214}){
                box(x+offset,y+42,44,44,ink);
                label(offset==8?"←":"→",x+offset+22,y+64,29,gold,1);
            }
            label("Z / X    "+language::translate("Figur wählen"),x+133,y+251,17,gold,1,0,248,false);
        }
        if(here&&!viewer&&!me){
            box(x+28,y+249,210,6,ink);
            if(!voiceIn.silenced)box(x+28,y+249,2.1f*voiceIn.gain,6,talking?0x45efcb:pale);
        }
    }
    label(message.empty()?(viewer?"D   Leitstelle für Tribünenchat und Kamera-Hilfe":"← →  Platz     ↑ ↓  Lautstärke     Q / E  Arena wählen     M  Lokal melden"):message,640,490,18,gold,1,0,1120);
    if(!viewer){
        if(scene==Lobby){
            optionTile(0,4,524,"Q    Arena −");optionTile(1,4,524,"Tab    Arena +");
            optionTile(2,4,524,host()?"R    Bereitpflicht":"R    Bereit",host()?requireReady:(myVoiceId()>=0&&myVoiceId()<4&&members.prepared[myVoiceId()]));
            optionTile(3,4,524,host()?"Enter    Wahl übernehmen":requireReady?"Bereitpflicht aktiv":"Freier Start",requireReady);
        }
        optionTile(0,5,577,"↓    Leiser");optionTile(1,5,577,"↑    Lauter");optionTile(2,5,577,"S    Stumm");
        optionTile(3,5,577,"T    "+routes[channel],teamOnly);optionTile(4,5,577,"M    Melden");
        if(host()){
            optionTile(0,4,630,scene==Lobby?(listed?"P    Privat schalten":"P    LAN freigeben"):"LAN nur in Lobby",confirmOpen);
            optionTile(1,4,630,"B    IP sperren",confirmKick==member);
            optionTile(2,4,630,"7    Tribüne 1 sperren",confirmKick==4);optionTile(3,4,630,"8    Tribüne 2 sperren",confirmKick==5);
        }else label("F5   Zurück    •    Teamkanal nur im Teamspiel    •    Nach Start oder Figurenwechsel erneut bereitmelden",640,654,18,pale,1);
    }else optionTile(0,1,577,"M    Lokal melden");
}
void extrasMouse(float x,float y){
    if(pane==Pane::League){leagueClick(x,y);return;}
    if(pane==Pane::Office){officeClick(x,y);return;}
    if(x<80||x>=1200)return;
    int col3=int((x-80)*3/1120),col4=int((x-80)/280),col5=int((x-80)/224);
    if(pane==Pane::Directory){
        if(y>=155&&y<196){if(col3==2)directoryKey(SDLK_Z);else if(inBook!=bool(col3))directoryKey(SDLK_TAB);}
        if(y>=217&&y<541){
            int i=6*(selected/6)+int((y-217)/54);
            if(i<int((inBook?saved:found).size()))selected=i;
        }
        if(y>=606&&y<647)directoryKey(col3==0?SDLK_F:col3==1?(inBook?SDLK_DELETE:SDLK_N):SDLK_RETURN);
    }else{
        if(y>=181&&y<465){
            int dx=int(x)-83-280*col4;
            if(canPickInRoster()&&col4==myVoiceId()&&y>=227&&y<271&&
               ((dx>=8&&dx<52)||(dx>=214&&dx<258))){
                rosterKey(dx<52?SDLK_Z:SDLK_X);return;
            }
            member=col4;confirmKick=-1;return;
        }
        if(y>=524&&y<565&&(!viewer&&(host()||col4!=3))){
            const SDL_Keycode pick[]={SDLK_Q,SDLK_TAB,SDLK_R,SDLK_RETURN};rosterKey(pick[col4]);
        }
        if(y>=577&&y<618){
            const SDL_Keycode audio[]={SDLK_DOWN,SDLK_UP,SDLK_S,SDLK_T,SDLK_M};rosterKey(viewer?SDLK_M:audio[col5]);
        }
        if(y>=630&&y<671&&host()){
            const SDL_Keycode control[]={SDLK_P,SDLK_B,SDLK_7,SDLK_8};rosterKey(control[col4]);
        }
    }
}
