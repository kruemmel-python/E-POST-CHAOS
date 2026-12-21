#pragma once
int leagueSelection=0;
bool tableOpen=false,stands=false;int watchSelection=0;
string clipboard();
void manage(int target);
void openLeague(){
    pane=Pane::League;message.clear();tableOpen=stands=false;
    leagueSelection=max(0,playerIndex());
}
void fieldJoin(bool night=false){
    if(!inRoom()||visitorIndex()<0||scene!=Lobby||gross::active()){message="Rundgang im Schichtplan für P1–8 und Zuschauer 1–24.";return;}
    nightTour=night;openWorld=true;panel=false;pane=Pane::Connection;
}
bool directLeague(SDL_Keycode k){
    if(k==SDLK_W||k==SDLK_9){fieldJoin(k==SDLK_9);return true;}
    if(k==SDLK_8||k==SDLK_0){
        if(!host()||scene!=Lobby){message="Großkampf im Schichtplan beim Host öffnen.";return true;}
        if(k==SDLK_8){
            if(gross::active())stopLarge();
            else {pane=Pane::League;tableOpen=false;startLarge();}
        }else{
            for(auto& peer:peers)if(extended(peer.id)){message="Erst die Plätze P5 bis P8 freigeben.";return true;}
            if(gross::active())stopLarge();
            large=false;hostIndex=0;sendFleet();message="Vier Plätze aktiv";
        }
        return true;
    }
    if(k==SDLK_J&&host()){
        lateEntry=!lateEntry;message=lateEntry?"Beitritt auf freie KI-Plätze im Kampf erlaubt":"Nachrücken aus";return true;
    }
    return false;
}
void leagueKey(SDL_Keycode k){
    if(directLeague(k))return;
    if(k==SDLK_Y){
        auto& mic=voice::subtitles::mic;
        mic.forget();mic.controls=true;mic.enabled=!mic.enabled;
        message=mic.enabled?"Gesendet im Chat   •   Post bereit, warten, leiser, lauter, stumm oder Untertitel":"Sprachbefehle aus";
        return;
    }
    if(k==SDLK_X){
        auto& sub=voice::subtitles::track;
        sub.forget();sub.enabled=!sub.enabled;
        message=sub.enabled?"Lokale Live-Untertitel an   •   Windows-Diktat kann Wörter verwechseln":"Live-Untertitel aus";
        return;
    }
    if(k>=SDLK_1&&k<=SDLK_4){
        int n=int(k-SDLK_1);
        message=localSound(jingle(n))?"Nur lokal   •   "+deskSounds[n]:"Bitte Ausgabegerät und Durchsagenlautstärke prüfen";return;
    }
    if(k==SDLK_U){tableOpen=false;stands=!stands;message.clear();return;}
    if(stands){
        if(k==SDLK_UP||k==SDLK_DOWN||k==SDLK_LEFT||k==SDLK_RIGHT){
            watchSelection=(watchSelection+(k==SDLK_UP?23:k==SDLK_DOWN?1:k==SDLK_LEFT?16:8))%24;return;
        }
        int id=gallery(watchSelection);
        if(k==SDLK_B&&host()){manage(id);return;}
        if(id==myVoiceId()||badge[id].name.empty())return;
        auto& ch=voice::players[id];
        if(k==SDLK_S)ch.mute();
        if(k==SDLK_PLUS||k==SDLK_EQUALS||k==SDLK_MINUS)ch.adjust(k==SDLK_MINUS?-10:10);
        return;
    }
    if(k==SDLK_TAB){tableOpen=!tableOpen;message.clear();return;}
    if(k==SDLK_H&&!inRoom()){region=(region+1)%7;message="Region   /   "+zones[region];return;}
    if(k==SDLK_H&&host()){region=(region+1)%7;message="Angezeigte Serverregion   /   "+zones[region];return;}
    if(tableOpen){
        if(!rankedServer||scene!=Lobby||viewer){message="Saisonprofil nur auf einem Ranglistenserver im Schichtplan verfügbar.";return;}
        if(k==SDLK_I||k==SDLK_K){
            string token;
            if(k==SDLK_I){
                unsigned char random[16]{};
                if(BCryptGenRandom(nullptr,random,16,BCRYPT_USE_SYSTEM_PREFERRED_RNG)!=0){message="Profilcode fehlt.";return;}
                const char* hex="0123456789abcdef";
                for(auto n:random){token+=hex[n>>4];token+=hex[n&15];}
                if(!SDL_SetClipboardText(token.c_str())){message="Zwischenablage nicht verfügbar.";return;}
            }else token=clipboard();
            if(token.size()!=32||token.find_first_not_of("0123456789abcdef")!=string::npos){message="Privaten Saisoncode in die Zwischenablage kopieren.";return;}
            if(!server.write("I"+token)){lostLink();return;}
            message="Anmeldung läuft.";return;
        }
        return;
    }
    if(k==SDLK_LEFT||k==SDLK_RIGHT||k==SDLK_UP||k==SDLK_DOWN){
        leagueSelection=(leagueSelection+(k==SDLK_LEFT||k==SDLK_UP?7:1))%8;message.clear();return;
    }
    int id=networkId(leagueSelection);
    if(k==SDLK_R&&host()&&large&&!gross::active()){
        opt.rule=gross::nextKind(opt.rule);message=rules[opt.rule];return;
    }
    if(k==SDLK_T&&host()&&large&&!gross::active()){
        if(opt.rule==DeveloperWar){message="P1 spielt Ralf gegen P2 bis P8.";return;}
        auto& n=fleetTeam[leagueSelection];n=(n+2)%3-1;message=n<0?"Automatische Teamwahl":n?"Team B":"Team A";return;
    }
    if(k==SDLK_A&&large&&state==Guest&&!viewer&&!gross::active()){
        if(!server.write(string("A")+char(1)))lostLink();else message="Bereit für die nächste Partie";return;
    }
    if(k==SDLK_G&&host()){badge[id].group=(badge[id].group+1)%4;message="Gruppe geändert";return;}
    if(k==SDLK_B&&host()){manage(id);return;}
    if(k==SDLK_S||k==SDLK_PLUS||k==SDLK_EQUALS||k==SDLK_MINUS){
        if(id==myVoiceId()||!atDesk(id)){message="Anderen verbundenen Platz wählen";return;}
        auto& ch=voice::players[id];if(k==SDLK_S)ch.mute();else ch.adjust(k==SDLK_MINUS?-10:10);
        return;
    }
    if((k==SDLK_Q||k==SDLK_E)&&inRoom()&&!viewer&&scene==Lobby&&!gross::active()){
        int i=playerIndex();int hero=((i<4?slot[i]:fleetRole[i])+(k==SDLK_Q?castSize-1:1))%castSize;
        if(host())slot[0]=hero;else selectRole(hero);
        return;
    }
    if(k==SDLK_F&&host()){
        if(!radioClip.empty()){radioClip.clear();message="Wiedergabe gestoppt";return;}
        if(!voice::enabled||channel!=RadioVoice){message="Erst unter D und C den Firmenfunk wählen und Chat einschalten.";return;}
        radioClip=loadClip(clipIndex);
        if(radioClip.empty()){message="Erst im Studio mit T und F3 eine Durchsage speichern.";return;}
        radioFrame=0;radioNext=SDL_GetTicks();
        message="Eigene Durchsage im Raum   •   F zum Stoppen";return;
    }
}
void leagueButton(int j,string name){
    int x=54+235*j;
    stripe(x,136,224,43,0x353b5d,10);label(name,x+112,157,17,milk,1,0,210);
}
void drawLeague(){
    if(!stands&&tableOpen)label(language::translate("SAISON")+"    /    "+(season.empty()?language::translate("LOKAL"):season),640,103,34,milk,1,0,1150,false);
    else label(stands?"TRIBÜNE    /    "+to_string(observerCount())+" VON 24":"SPIELNETZ    /    "+string(large?"ACHT PLÄTZE":"VIER PLÄTZE"),640,103,34,milk,1);
    leagueButton(0,gross::active()?"8   Ende":large?"8   Starten":"8   Großkampf");
    leagueButton(1,"W   Welt    /    9   Campus");leagueButton(2,lateEntry?"J   Nachrücken an":"J   Nachrücken aus");
    leagueButton(3,"H   "+zones[region]);leagueButton(4,tableOpen?"Tab   Spieler":"Tab   Rangliste");
    if(stands){
        for(int j=0;j<24;j++){
            int y=198+45*(j%8),x=70+380*(j/8),id=gallery(j);
            bool selected=watchSelection==j;C fg=selected?ink:milk;
            box(x,y,374,41,selected?gold:0x2d3354);
            label("Z"+to_string(j+1),x+29,y+20,17,fg,1);
            auto& v=voice::players[id];
            label(badge[id].name.empty()?"Frei":badge[id].name,x+168,y+20,17,fg,1,0,210,badge[id].name.empty());
            if(!badge[id].name.empty())label(id==myVoiceId()?"Du":v.silenced?"Stumm":to_string(v.gain)+" %",x+324,y+20,17,fg,1);
        }
        label("Pfeile   Platz    •    S   Stumm    •    + −   Pegel    •    B   IP sperren    •    U   Zurück",640,591,17,pale,1);
    }else if(tableOpen){
        if(leaders.empty()){
            label(rankedServer?"Noch keine gewerteten Partien":"Rangliste nicht aktiv",640,301,31,gold,1);
            label("Die Saisonwertung gehört zum jeweiligen dedizierten Server.",640,355,20,pale,1);
        }
        for(int j=0;j<int(leaders.size());j++){
            auto& row=leaders[j];int y=199+45*j;box(70,y,1140,41,0x2d3354);
            label(to_string(j+1)+"    "+row.name,290,y+20,19,milk,1,0,415,false);
            label(to_string(row.games)+" Spiele      "+to_string(row.wins)+" Siege",715,y+20,18,pale,1);
            label(to_string(row.points)+" Pkt.",1080,y+20,21,gold,1);
        }
        label("I   Neuer Code in Zwischenablage    /    K   Privaten Code einsetzen    /    Nur auf vertrauten Servern",640,591,17,pale,1);
    }else{
        for(int j=0;j<8;j++){
            int y=198+45*j,id=networkId(j);bool selected=leagueSelection==j;
            bool available=atDesk(id)&&(j<4||large);
            auto& b=badge[id];auto& v=voice::players[id];
            C fg=selected?ink:milk;
            box(70,y,1140,41,selected?gold:0x2d3354);
            label("P"+to_string(j+1)+(large&&opt.rule==DeveloperWar?(j?" B":" A"):large&&fleetTeam[j]>=0?(fleetTeam[j]?" B":" A"):""),119,y+20,19,fg,1);
            label(available?(b.name.empty()?"Verbunden":b.name):j>=4&&!large?"—":"Frei / KI",293,y+20,18,fg,1,0,224,!available||b.name.empty());
            label(j<4||large?roles[large&&opt.rule==DeveloperWar&&!j?devId:j<4?slot[j]:fleetRole[j]].name:"",548,y+20,18,fg,1,0,260);
            if(!available)continue;
            label(b.group?"Gruppe "+to_string(b.group):"Offen",762,y+20,17,fg,1);
            label(b.afk?"KI aktiv":to_string(members.rtt[id])+" ms",910,y+20,17,fg,1);
            label(id==myVoiceId()?"Du":v.silenced?"Stumm":to_string(v.gain)+" %",1098,y+20,17,fg,1);
        }
        if(large){
            bool en=language::english;
            label((host()||modernAuthority)?
                (en?"Buffer 5  •  Block 42, break 30 + release  •  Block + attack throws  •  Special costs 50, otherwise punch":
                    "Puffer 5  •  Block 42, Bruch 30 + loslassen  •  Block + Angriff wirft  •  Spezial kostet 50, sonst Schlag"):
                (en?"Basic network view  •  Special costs 50, otherwise punch":"Einfache Netzansicht  •  Spezial kostet 50, sonst Schlag"),640,568,16,gold,1,0,1150);
        }
        label("↑ ↓   Platz     /     Q E   Figur     /     G   Gruppe     /     S   Stumm     /     + −   Pegel     /     B   IP sperren     /     0   Vier Plätze",640,591,17,pale,1,0,1160);
    }
    label(message.empty()?(tableOpen?"Sieg 3 Punkte    •    Remis 1 Punkt    •    Nur aktive Saisonprofile zählen":"1–4   Soundboard lokal   •   X   Untertitel   •   Y   Sprachbefehle   •   F   Firmenfunk   /   "+clipLabels[clipIndex]):message,640,637,19,gold,1,0,1140);
    label(large&&!stands&&!tableOpen?"R   "+string(rules[opt.rule])+"    •    T   Team    •    A   Bereit    •    U   Tribüne    •    D   Leitstelle":"U   Tribüne    •    D   Leitstelle    •    Esc   Zurück",640,686,17,milk,1,0,1150);
}
void leagueClick(float x,float y){
    if(x>=54&&x<1229&&y>=136&&y<180){
        const SDL_Keycode choices[]={SDLK_8,SDLK_W,SDLK_J,SDLK_H,SDLK_TAB};
        leagueKey(x>=406&&x<524?SDLK_9:choices[int(x-54)/235]);return;
    }
    if(x>=70&&x<1210&&y>=198&&y<558){if(stands)watchSelection=int(y-198)/45+8*(int(x-70)/380);else leagueSelection=int(y-198)/45;}
}
