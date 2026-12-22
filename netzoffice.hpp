#pragma once
const string routes[]={"Raum","Team","Gruppe","Tribüne","Firmenfunk","Flüstern"};
bool confirmList=false;
int officeRow=0;
string clipboard(){
    char* text=SDL_GetClipboardText();string content=text?text:"";SDL_free(text);
    return content;
}
void changeRoute(int path){
    if(!inRoom())return;
    if(path==GroupVoice&&!badge[myVoiceId()].group){message="Zuerst eine Gruppe durch den Host zuweisen lassen.";return;}
    if(path==AudienceVoice&&!audienceEnabled){message="Der Host hat den Tribünenchat noch nicht freigegeben.";return;}
    if(viewer&&path!=AudienceVoice)path=RoomVoice;
    voice::stop();for(auto& x:voice::players)x.close();
    channel=path;teamOnly=path==TeamVoice;
    if(!host()&&!server.write(string("T")+char(path))){lostLink();return;}
    message=viewer&&!audienceOn()?"Tribünenchat aus":routes[channel]+"   /   "+(canTalk()?"Kanal bereit":"Kanal pausiert");
}
void voiceCommands(bool listening){
    using namespace voice::subtitles;
    if(!mic.enabled)return;
    if(!listening||!voice::enabled||settings::visible){mic.forget();return;}
    mic.pump();
    if(!mic.enabled){info("Lokale Windows-Spracherkennung nicht verfügbar");return;}
    if(mic.who<0)return;
    auto cmd=parse(mic.text);mic.who=-1;mic.text.clear();
    if(SDL_GetTicks()>=mic.until)return;
    switch(cmd){
    case Instruction::Ready:case Instruction::Wait:
        if(state==Guest&&scene==Lobby&&!viewer&&!gross::active()){
            bool yes=cmd==Instruction::Ready;
            if(!server.write(string("A")+char(yes)))lostLink();
            else info(yes?"Bereit":"Noch nicht bereit");
        }
        break;
    case Instruction::Louder:case Instruction::Quieter:
        voice::volume=clamp(voice::volume+(cmd==Instruction::Louder?10:-10),0,100);
        for(auto& ch:voice::players)ch.adjust(0);
        info("Stimmen   "+to_string(voice::volume)+" %");break;
    case Instruction::Mute:voice::toggle();info("Sprachchat aus   •   F9 schaltet ihn ein");break;
    case Instruction::Titles:
        track.forget();track.enabled=!track.enabled;
        info(track.enabled?"Untertitel an":"Untertitel aus");break;
    default:break;
    }
}
void liveText(){
    auto& sub=voice::subtitles::track;
    if(SDL_GetTicks()>=sub.until||sub.text.empty())return;
    string name=sub.who>=0?badge[sub.who].name:"";
    string line=name.empty()?sub.text:name+"    /    "+sub.text;
    stripe(135,554,1010,38,ink,8);
    // Both nickname and Windows transcript are literal user input.
    label(line,640,572,19,milk,1,0,975,false);
}
void speechHUD(){
    if(!inRoom()||panel||settings::visible||scene!=Round)return;
    auto now=SDL_GetTicks();
    liveText();
    if(now<radioUntil){
        stripe(320,86,640,34,ink,8);label(radioText,640,102,17,gold,1,0,586);
    }
    if(!voice::mixer.bubbles||!voice::enabled)return;
    for(int i=0;i<4;i++)if(connected(i)&&p[i].mode&&p[i].hp&&!p[i].wait){
        bool active=myVoiceId()==i?(canTalk()&&voice::sending()):voice::players[i].activeUntil>now;
        if(!active)continue;
        float x=clamp(p[i].x,88.f,1190.f),y=clamp(p[i].y-138,134.f,552.f);
        box(x-72,y-16,144,31,ink);
        poly(ink,{{x-9,y+13},{x+10,y+13},{x,y+23}});
        for(int j=0;j<4;j++){
            float h=6+10*std::abs(std::sin(t*12+j*1.6f));
            box(x-62+j*5,y-h/2,3,h,0x45efcb);
        }
        label(badge[i].name.empty()?channelName(i):badge[i].name,x+12,y,15,milk,1,0,100,false);
    }
}
void office(){
    if(state!=Off&&!inRoom())return;
    if(!init())return;
    closeFd(directory);pane=Pane::Office;loadAlias();message.clear();
    confirmList=false;officeRow=0;member=host()?0:viewer?0:max(0,seat);
}
void officeKey(SDL_Keycode k){
    if(k==SDLK_V){openLeague();return;}
    if(directLeague(k))return;
    const SDL_Keycode choices[]={SDLK_N,SDLK_P,SDLK_R,SDLK_U,SDLK_G,SDLK_T,SDLK_C,SDLK_A,SDLK_Y,SDLK_X,SDLK_F,SDLK_B};
    if(k==SDLK_UP||k==SDLK_DOWN){officeRow=(officeRow+(k==SDLK_UP?11:1))%12;confirmList=false;return;}
    if(k==SDLK_RETURN||k==SDLK_KP_ENTER)k=choices[officeRow];
    if(k==SDLK_TAB||k==SDLK_LEFT||k==SDLK_RIGHT){member=(member+(k==SDLK_LEFT?3:1))%4;confirmList=false;return;}
    if(k!=SDLK_U)confirmList=false;
    message.clear();
    if(internet::active&&((k==SDLK_Y&&!internet::v2)||k==SDLK_P||k==SDLK_U)){message="Privater Internetraum";return;}
    if(k==SDLK_N){
        auto name=clipboard();
        if(!publicName(name)){message="Kurzen Namen kopieren, höchstens 24 UTF-8-Bytes.";return;}
        alias=name;
        if(!saveFile.empty()){
            std::ofstream out(saveFile.parent_path()/"Onlineprofil.txt");out<<alias<<'\n';out.close();
            if(!out)message="Name nur für diese Sitzung aktiv.";
        }
        if(host())badge[0].name=alias;
        if(state==Guest&&!server.write("U"+alias))lostLink();
        return;
    }
    if(k==SDLK_P){
        if(state==Guest){message="Passwort vor dem Beitritt einstellen.";return;}
        if(!phrase.empty()){phrase.clear();message="Passwort entfernt.";return;}
        auto pwd=clipboard();
        if(!passValid(pwd)){message="Passwort mit 4 bis 48 Bytes ohne | in die Zwischenablage kopieren.";return;}
        phrase=pwd;message="Passwort gesetzt. Zwischenablage löschen und getrennt teilen.";return;
    }
    if(k==SDLK_R){
        if(!registry.empty()){registry.clear();publishOutside=false;message="Externe Suche aus";return;}
        auto ip=clipboard();
        if(!validAddress(ip)){message="IPv4 der eigenen Vermittlung kopieren.";return;}
        registry=ip;queryOffset=0;message="Browser fragt diesen Server beim Öffnen ab.";return;
    }
    if(k==SDLK_C&&inRoom()){
        if(viewer)changeRoute(audienceOn()?RoomVoice:AudienceVoice);
        else{
            int path=channel==GroupVoice?(host()?RadioVoice:WhisperVoice):channel==RadioVoice?WhisperVoice:channel==WhisperVoice?RoomVoice:channel+1;
            if(path==GroupVoice&&!badge[myVoiceId()].group)path=host()?RadioVoice:WhisperVoice;
            changeRoute(path);
        }
        return;
    }
    if(k==SDLK_Y&&state==Guest&&!viewer){
        if(!successorEnabled&&!standby){message="Der Host muss den Wechsel zuerst freigeben.";return;}
        char pin[65]{};
        if(!standby&&!transport::reserveRoom(pin)){message="TLS-Reserve nicht verfügbar.";return;}
        standby=!standby;standbyPin=pin;
        if(!standby)transport::changeRoom(0);
        if(!server.write("Y"+standbyPin)){lostLink();return;}
        message=standby?(internet::v2?"Bereit":"Ersatzhost bereit. Deine IP wird im Raum geteilt."):"Reserve aufgehoben";return;
    }
    if(viewer&&(k==SDLK_S||k==SDLK_MINUS||k==SDLK_PLUS||k==SDLK_EQUALS)){
        auto& ch=voice::players[server.id==4?5:4];
        if(k==SDLK_S)ch.mute();else ch.adjust(k==SDLK_MINUS?-10:10);
        message=ch.silenced?"Tribüne stumm":"Tribüne   "+to_string(ch.gain)+" %";return;
    }
    if(!host()){message="Diese Funktion steuert der Host.";return;}
    if(k==SDLK_U){
        if(publishOutside){publishOutside=false;message="Eintrag läuft in wenigen Sekunden ab.";return;}
        if(!listed||registry.empty()){message="Zuerst LAN unter L und P freigeben und über R die Vermittlung einstellen.";return;}
        if(!confirmList){confirmList=true;message="Erneut U drücken, um IP und Raumdaten öffentlich zu listen.";return;}
        confirmList=false;publishOutside=true;advertised=0;message="Öffentliche Anzeige aktiv";return;
    }
    if(k==SDLK_G){
        auto& id=badge[member].group;id=(id+1)%4;message="Nur Mitglieder derselben Gruppe hören den Gruppenkanal.";return;
    }
    if(k==SDLK_T){
        if(scene!=Lobby){message="Teams nur im Schichtplan ändern";return;}
        int& side=assignedSquad[member];side=side==1?-1:side+1;
        for(int i=1;i<4;i++)members.prepared[i]=false;
        return;
    }
    if(k==SDLK_Y){
        successorEnabled=!successorEnabled;successorCode.clear();nextHost=-1;
        if(!successorEnabled)for(auto& x:peers)x.backupPin.clear();
        message=successorEnabled?(internet::v2?"KRVN   /   Y":"Ersatzhost muss mit Y zustimmen. Nur für direkte Verbindungen."):"Hostwechsel aus";return;
    }
    if(k==SDLK_A){audienceEnabled=!audienceEnabled;return;}
    if(k==SDLK_X){afkEnabled=!afkEnabled;return;}
    if(k==SDLK_F){
        for(auto& x:peers)if(x.id>0)x.write(string("F")+char(bulletin));
        announcementRadio(bulletin);message=announcements[bulletin];bulletin=(bulletin+1)%4;return;
    }
    if(k==SDLK_B&&scene==Lobby){
        opt.rule=Cup;message="Im Schichtplan Enter drücken und den Turnierbaum konfigurieren.";return;
    }
}
void drawOffice(){
    label("LEITSTELLE",640,107,48,milk);
    string status=host()?"Host":viewer?"Tribüne":state==Guest?"Gast":"Offline";
    string connection=shortCode.empty()?language::translate("Direktverbindung"):language::translate("Kurzcode")+"  "+shortCode;
    label(language::translate(status)+"   /   "+connection+"     •     "+language::translate("← →   Platz für Gruppe und Team wählen"),640,154,18,pale,1,0,1170,false);
    auto on=[](bool value){return string(value?"An":"Aus");};
    int me=myVoiceId();
    auto& card=badge[member];
    const string names[]={"N   Profilname","P   Passwort","R   Vermittlung","U   Öffentlich listen","G   Gruppe","T   Festes Team","C   Sprachkanal","A   Tribünenchat","Y   Hostwechsel","X   AFK-Hilfe","F   Firmenfunk","B   Online-Pokal"};
    string swap=host()?on(successorEnabled):standby?"Bereit":successorEnabled?(internet::v2?"KRVN":"IP freigeben"):"Aus";
    const string values[]={alias,on(state==Guest?passwordProtected:!phrase.empty()),registry.empty()?"Lokal":registry,on(publishOutside),
        card.group?to_string(card.group):"Keine",assignedSquad[member]<0?"Auto":assignedSquad[member]?"B":"A",viewer&&!audienceOn()?"Stumm":routes[channel],on(audienceEnabled),swap,on(afkEnabled),"Ansage "+to_string(bulletin+1),opt.rule==Cup?"Aktiv":"Wählen"};
    for(int i=0;i<12;i++){
        int x=65+583*(i/6),y=186+48*(i%6);bool selected=officeRow==i;
        box(x,y,566,43,selected?gold:0x303655);
        label(names[i],x+144,y+21,19,selected?ink:milk,1,0,270);
        bool literal=i==0||(i==2&&!registry.empty())||(i==4&&card.group)||(i==5&&assignedSquad[member]>=0);
        label(values[i],x+423,y+21,18,selected?ink:0x45efcb,1,0,254,!literal);
    }
    for(int j=0;j<4;j++){
        int x=65+291*j;bool chosen=j==member;
        stripe(x,491,276,51,chosen?gold:0x252948);
        string name=badge[j].name.empty()?language::translate(mode[j]==3?"KI":mode[j]?"Lokal":"Frei"):badge[j].name;
        label(channelName(j)+"   "+name,x+142,515,18,chosen?ink:milk,1,0,246,false);
    }
    Uint64 in=0,out=0;int lost=0,peak=0;
    auto traffic=[&](Link& x){in+=x.received;out+=x.sent;lost+=x.audioLost;peak=max(peak,int(x.peakQueue));};
    if(host()){for(auto& x:peers)if(x.id==member)traffic(x);}else traffic(server);
    int target=state==Guest&&!viewer?me:member;
    string report="Ping "+to_string(members.rtt[target])+" ms   •   Schwankung "+to_string(badge[target].jitter)+" ms   •   ↓ "+to_string(in/1024)+" KiB   ↑ "+to_string(out/1024)+" KiB   •   Warteschlange max. "+to_string(peak)+" B   •   Audiopakete ausgelassen "+to_string(lost);
    label(report,640,574,17,milk,1,0,1150);
    auto& cup=host()?modi::file().cup:bracket;
    string tip=viewer?"Tab im Kampf   Kamera wechseln   •   Pfeile & Bild ↑ ↓   Bewegen und zoomen   •   S / − / +   Stimme":
        "N, P und R aus Zwischenablage   •   Erneutes P oder R löscht   •   Esc zurück";
    if(opt.rule==Cup&&cup.size)tip="Turnier   "+to_string(cup.size)+" Plätze   /   "+to_string(cup.played)+" von "+to_string(cup.size-1)+" Duellen gewertet";
    label(message.empty()?tip:message,640,621,18,gold,1,0,1150);
    stripe(68,650,1144,48,0x353b5d,10);
    label("V   SPIELNETZ & SAISON    /    8   Großkampf    /    W   Firmenwelt    /    Y   IP als Ersatzhost teilen    /    Esc   Zurück",640,673,18,milk,1,0,1110);
}
void officeClick(float x,float y){
    if(y>=650&&y<698&&x>=68&&x<1212){openLeague();return;}
    if(y>=186&&y<474&&x>=65&&x<1214){officeRow=(x>=648?6:0)+int((y-186)/48);officeKey(SDLK_RETURN);}
    if(y>=491&&y<543&&x>=65&&x<1229)member=int((x-65)/291);
}

void largeHUD(){
    if(!gross::active()||!inRoom()||panel||settings::visible)return;
    const auto now=SDL_GetTicks();
    liveText();
    if(waitForGuests>now){stripe(280,76,720,40,ink,12);label("Kampf wiederhergestellt    •    Gäste verbinden sich",640,95,20,gold,1);}
    if(voice::enabled&&voice::mixer.bubbles)for(int j=0;j<8;j++){
        int id=networkId(j);
        if(!fleetLive[j]||!(id==myVoiceId()?voice::sending():voice::players[id].activeUntil>now))continue;
        float x=clamp(float(gross::x(j)),70.f,1210.f),y=clamp(float(gross::y(j))-92,90.f,548.f);
        box(x-58,y-12,116,24,ink);label(")))   "+badge[id].name,x,y,15,0x45efcb,1,0,105,false);
    }
}
