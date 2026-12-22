#pragma once
namespace online {
string channelName(int i){return extended(i)?"P"+to_string(indexOf(i)+1):audience(i)?"T"+to_string(galleryIndex(i)+1):i?"P"+to_string(i+1):"HOST";}
#include "netzliga.hpp"
#include "netzoffice.hpp"
bool voiceActive(){
    auto now=SDL_GetTicks();
    if(voice::microphone||now<voice::errorUntil)return true;
    for(auto& channel:voice::players)if(now<channel.activeUntil)return true;
    return false;
}
void voiceBar(float x,float y,float width){
    if(viewer&&!audienceOn())return;
    auto now=SDL_GetTicks();
    bool sending=voice::sending();
    string names;
    for(int i=0;i<endpointCount;i++)if(voice::players[i].activeUntil>now)names+="   "+channelName(i);
    string text=!canTalk()?routes[channel]+"   /   pausiert":!voice::enabled?"F9   SPRACHCHAT AUS":sending?routes[channel]+"   /   DU SENDEST"+names:
        now<voice::errorUntil?voice::failure:!names.empty()?"SPRACHE"+names:
        host()&&!people()?"Warte auf Gäste":voice::automatic?(voice::microphone?"AUTO   /   Mikrofon bereit":"AUTO   /   pausiert"):
        bindings::ptt()+" halten   /   Sprechen";
    C color=sending?0x45ffcf:!names.empty()?gold:pale;
    stripe(x-width/2-5,y-17,width,34,ink,10);
    for(int j=0;j<5;++j){
        float h=4+(j==2?13:j%2?7:0);
        box(x-width/2+12+j*4,y-h/2,2,h,color);
    }
    label(text,x+13,y,17,color,1,0,width-55);
}
void mutePlayer(int i){
    if(inRoom()&&i!=myVoiceId()&&connected(i))voice::players[i].mute();
}
void roomAudio(){
    box(149,369,982,165,0x242944);
    voiceBar(359,399,376);
    stripe(568,380,258,37,voice::enabled?0x45efcb:red);
    label(voice::enabled?"F9   Sprachchat AN":"F9   Sprachchat AUS",702,398,19,ink,1);
    stripe(842,380,259,37,ink);
    label("F10   Stimmen   "+to_string(voice::volume)+" %",976,398,19,gold,1);
    stripe(172,426,363,34,voice::automatic?gold:ink);
    label(voice::automatic?"5   Mikrofon   /   AUTOMATIK":"5   Mikrofon   /   SPRECHTASTE",358,442,17,voice::automatic?ink:gold,1);
    const string levels[]={"niedrig","mittel","hoch"};
    stripe(548,426,335,34,ink);
    label("6   Empfindlichkeit   /   "+levels[voice::sensitivity],720,442,17,voice::automatic?gold:pale,1);
    if(voice::automatic&&voice::enabled){
        for(int i=0;i<24;i++)box(904+i*8,434,6,16,i<voice::gate.level?(voice::sending()?0x45efcb:gold):0x434966);
    }else label("Platz anklicken = stumm",1007,443,15,pale,1);
    label(voice::automatic?"Auto prüft lokal auf Sprache. Grün = Senden.   •   Platz anklicken zum Stummschalten.":"Mit 5 freihändig sprechen.   •   Klicke auf einen Platz, um die Stimme stummzuschalten.",640,523,16,pale,1);
    for(int i=0;i<4;i++){
        bool local=i==myVoiceId(),present=connected(i);
        auto& ch=voice::players[i];
        bool active=local?voice::sending():SDL_GetTicks()<ch.activeUntil;
        string status=!present?"frei":!voice::enabled?"aus":local?(active?"sendet":"du"):ch.silenced?"stumm":active?"spricht":"an";
        C color=!present?0x45496a:active?0x45efcb:ink;
        float x=173+i*235;
        stripe(x,468,216,42,color,8);
        label(channelName(i)+"   /   "+status,x+112,488,19,active?ink:present?milk:pale,1);
    }
}
#include "netzlobby.hpp"
void show(){
    if(!client()&&!host()&&scene!=Lobby)return;
    closeExtras();
    if(page)openPage(0);
    focus=0;message.clear();panel=true;
}
void activate(){
    if(state!=Off){
        if(focus==0&&state!=Connecting&&state!=Joining)panel=false;
        else {leave("Verbindung beendet.");panel=false;info("Offline");}
        return;
    }
    if(focus==0){startHost();return;}
    if(focus==1){focus=2;return;}
    join();
}
string krText(const string& s){return language::translate(s);}
string connectionLabel(const Link& x){
    auto s=internet::net.stats(x.peerId);
    return (x.id<0?"TLS":("P"+to_string(x.id+1)))+string("   ")+s.path+"   "+to_string(s.rtt)+" ms";
}
bool krKey(SDL_Keycode k){
    using namespace internet;
    if(state==Off&&!review&&k==SDLK_P){
        broker="P2P";creating=review=true;ticket.clear();message.clear();return true;
    }
    if(active&&pairing()&&(host()||state==Connecting)){
        if(k==SDLK_Q||(showQR&&k==SDLK_ESCAPE)){showQR=!showQR;return true;}
        if(host()&&k==SDLK_V&&(SDL_GetModState()&SDL_KMOD_CTRL)){
            char* text=SDL_GetClipboardText();
            bool accepted=text&&net.answer(text);
            SDL_free(text);showQR=false;
            info(accepted?"Antwort angenommen. UDP-Verbindung wird geprüft.":"Antwort ungültig, abgelaufen oder bereits verwendet.");
            return true;
        }
    }
    if(active&&(host()||(pairing()&&state==Connecting))&&(k==SDLK_C||k==SDLK_K)){
        auto value=net.invite();
        if(value.empty())info("Verbindung wird aufgebaut …");
        else if(SDL_SetClipboardText(value.c_str()))info(host()?"Einladung kopiert":"Antwort kopiert");
        return true;
    }
    if(active&&k==SDLK_F)return true;
    if(state!=Off)return false;
    bool paste=k==SDLK_V&&(SDL_GetModState()&SDL_KMOD_CTRL);
    if(k==SDLK_I||paste){
        char* text=SDL_GetClipboardText();string raw=text?text:"";SDL_free(text);
        if(k==SDLK_I){
            if(raw.size()>260||raw.find(':')==string::npos||raw.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-.:[]")!=string::npos){
                message="Brokeradresse mit Port kopieren und I drücken.";return true;
            }
            broker=raw;creating=review=true;ticket.clear();message.clear();return true;
        }
        if(raw.starts_with("KRVN")||raw.starts_with("EPOSTV")){
            if(!inspect(raw)){end(false);message="Ungültige Einladung oder falsche Version.";}
            else message.clear();
            return true;
        }
    }
    if(!review)return false;
    if(k==SDLK_R){
        if(!pairing()&&(creating||!net.parse(ticket).relayOnly))relayOnly=!relayOnly;
    }else if(k==SDLK_Z&&!creating)watchOnly=!watchOnly;
    else if(k==SDLK_ESCAPE||k==SDLK_F5)end(false);
    else if(k==SDLK_RETURN||k==SDLK_KP_ENTER){
        if(creating)startHost(false,"",true);
        else join(false,true);
    }
    return true;
}
void key(SDL_Keycode k){
    if(retryAt||transfer.due){if(k==SDLK_ESCAPE||k==SDLK_F5){leave();panel=false;}return;}
    if(k==SDLK_V&&(SDL_GetModState()&SDL_KMOD_CTRL)&&pane!=Pane::Connection)return;
    if(pane==Pane::Connection&&krKey(k))return;
    if(k==SDLK_D){if(pane==Pane::Office)closeExtras();else office();return;}
    if(pane!=Pane::Connection){extrasKey(k);return;}
    if(k==SDLK_SPACE||k==SDLK_L){extras();return;}
    if(k==SDLK_Z&&state==Off){watchOnly=!watchOnly;return;}
    if(k==SDLK_F&&(state==Off||state==Guest)){bookmark(address);if(state==Guest)info(message);return;}
    if(host()&&k==SDLK_K){
        SDL_SetClipboardText(invitation(true).c_str());info("Relay-Einladung für lokale Gast-Brücke kopiert");return;
    }
    if(host()&&k==SDLK_C&&!addresses.empty()){
        SDL_SetClipboardText(invitation().c_str());info("Einladung kopiert");return;
    }
    if(host()&&k==SDLK_RIGHT&&!addresses.empty()){chosenIP=(chosenIP+1)%addresses.size();return;}
    if(state==Connecting&&!comparePin.empty()&&k==SDLK_J){verified=true;return;}
    if(state==Off&&k==SDLK_V&&(SDL_GetModState()&SDL_KMOD_CTRL)){
        char* text=SDL_GetClipboardText();string v=text?text:"";SDL_free(text);
        if(v.starts_with("EPOST")){
            if(!parseInvite(v)){message="Ungültige Einladung oder falsche Version.";expectedPin.clear();}
            return;
        }
    }
    if(inRoom()&&(!viewer||audienceOn())&&k==SDLK_5){voice::changeMode();return;}
    if(inRoom()&&(!viewer||audienceOn())&&k==SDLK_6){voice::sensitivity=(voice::sensitivity+1)%3;return;}
    if(inRoom()&&k>=SDLK_1&&k<=SDLK_4){mutePlayer(k-SDLK_1);return;}
    if(k==SDLK_ESCAPE||k==SDLK_F5){
        if(state==Connecting||state==Joining)leave();
        panel=false;return;
    }
    int rows=state==Off?4:2;
    if(k==SDLK_TAB||k==SDLK_DOWN)focus=(focus+1)%rows;
    if(k==SDLK_UP)focus=(focus+rows-1)%rows;
    if(k==SDLK_RETURN||k==SDLK_KP_ENTER){activate();return;}
    if(state!=Off)return;
    if(k==SDLK_H){startHost();return;}
    if(k==SDLK_B){publicJoin=false;expectedPin.clear();focus=1;return;}
    if(focus!=1&&focus!=2)return;
    expectedPin.clear();publicJoin=false;
    string& field=focus==1?address:code;
    if(k==SDLK_BACKSPACE&&!field.empty())field.pop_back();
    if(k==SDLK_DELETE)field.clear();
    auto add=[&](char c){
        if(field.size()<(focus==1?15:8)&&((c>='0'&&c<='9')||(focus==1&&c=='.')))field+=c;
    };
    if(k==SDLK_V&&(SDL_GetModState()&SDL_KMOD_CTRL)){
        char* s=SDL_GetClipboardText();
        if(s){field.clear();for(int i=0;s[i]&&i<32;i++)add(s[i]);SDL_free(s);}
    }
    if(k>=SDLK_0&&k<=SDLK_9)add(char(k));
    if(k>=SDLK_KP_1&&k<=SDLK_KP_9)add(char('1'+k-SDLK_KP_1));
    if(k==SDLK_KP_0)add('0');
    if(k==SDLK_PERIOD||k==SDLK_KP_PERIOD||k==SDLK_COMMA)add('.');
}
void mouse(float x,float y){
    if(y<95&&x>1030){key(SDLK_ESCAPE);return;}
    if(retryAt||transfer.due)return;
    if(internet::review){
        if(y>=360&&y<420)key(SDLK_R);
        if(y>=420&&y<461)key(SDLK_Z);
        if(y>=465&&y<532)key(SDLK_RETURN);
        return;
    }
    if(pane==Pane::Connection&&state==Off&&x>118&&x<576&&y>=433&&y<475){key(SDLK_P);return;}
    if(pane==Pane::Connection&&state==Off&&x>118&&x<576&&y>=368&&y<432){key(SDLK_I);return;}
    if(internet::active&&(host()||(internet::pairing()&&state==Connecting))&&pane==Pane::Connection&&y>=171&&y<265){key(SDLK_C);return;}
    if(x>=545&&x<790&&y>=28&&y<=72){key(SDLK_D);return;}
    if(pane!=Pane::Connection){extrasMouse(x,y);return;}
    if(y>=620&&y<661&&x>=80&&x<1200){
        if(state==Off)key(x<453?SDLK_L:x<827?SDLK_Z:SDLK_F);
        else if(inRoom())key(host()||x<640?SDLK_L:SDLK_F);
        return;
    }
    if(host()&&y>=171&&y<265){key(x>791?SDLK_RIGHT:x>570?SDLK_K:SDLK_C);return;}
    if(inRoom()){
        if(!viewer&&y>=380&&y<=417){
            if(x>=568&&x<=836)voice::toggle();
            if(x>=842&&x<=1111)voice::cycleVolume();
        }
        if(y>=426&&y<=460){
            if(x>=172&&x<=545)key(SDLK_5);
            if(x>=548&&x<=893)key(SDLK_6);
        }
        if(!viewer&&y>=468&&y<=510&&x>=173&&x<1113)mutePlayer(int((x-173)/235));
        if(y>=552&&y<=606&&x>=226&&x<1050){focus=x>640;activate();}
        return;
    }
    if(state!=Off){if(y>471&&y<553){focus=x>640;activate();}return;}
    if(x<619&&x>124&&y>=270&&y<364){focus=0;activate();}
    if(x>639&&x<1147){
        if(y>=233&&y<318)focus=1;
        if(y>=330&&y<411)focus=2;
        if(y>=427&&y<502){focus=3;activate();}
    }
}
void draw(){
    box(0,0,1280,720,ink);
    for(int j=0;j<20;j++)stripe(-280+103*j,0,47,720,0x1c2039,260);
    stripe(31,28,234,44,gold);label("E-POST   /   ONLINE",151,49,20,ink,1);
    stripe(798,28,229,44,0x353b5d);label("O   Einstellungen",918,49,19,milk,1);
    label("ESC   Zurück",1146,52,19,milk,1);
    stripe(550,28,226,44,pane==Pane::Office?gold:0x353b5d);
    label("D   Leitstelle",668,49,19,pane==Pane::Office?ink:milk,1);
    if(pane==Pane::League){drawLeague();return;}
    if(pane==Pane::Office){drawOffice();return;}
    if(pane==Pane::Directory){drawDirectory();return;}
    if(pane==Pane::Roster){drawRoster();return;}
    if(internet::review){
        label(internet::creating?"Internetraum erstellen":"Raum beitreten",640,123,46,gold,1,0,1000);
        box(110,178,1060,380,0x303451);
        if(internet::pairing()){
            label("P2P   /   Direkte UDP-Verbindung",640,214,25,gold,1);
            label("Beide Seiten sehen IP-Adressen. Codes nur privat mit vertrauten Personen teilen.",640,273,20,milk,1,0,970);
            label(internet::creating?"Pro Gast eine Einladung senden und die Antwort mit Strg + V einfügen.":"Nach dem Beitritt den Antwortcode mit C kopieren und dem Host schicken.",640,329,19,pale,1,0,970);
            label("Ohne erreichbaren UDP-Pfad ist ein separater Relay-Raum nötig.",640,384,18,pale,1);
        }else{
        label("Broker prüfen und mit Enter bestätigen",640,214,24,milk,1,0,970);
        label(internet::broker,640,259,30,gold,1,0,964,false);
        label("Der Broker sieht deine IP-Adresse.",640,307,18,pale,1,0,975);
        label("Bei Direktverbindungen sehen Host und Gast ihre IP-Adressen.",640,335,19,pale,1,0,975);
        stripe(338,364,598,47,ink);
        label("R   "+krText("Nur Relay")+"   /   "+krText(internet::relayOnly?"Ein":"Aus"),640,387,23,gold,1,0,577,false);
        }
        if(!internet::creating)label("Z   "+krText(watchOnly?"Zuschauen":"Mitspielen"),640,440,20,milk,1,0,740,false);
        stripe(338,469,598,58,red);
        label("ENTER   "+krText(internet::creating?"Internetraum erstellen":"Raum beitreten"),640,497,23,milk,1,0,560,false);
        label(message,640,590,19,gold,1,0,1080);return;
    }
    label(host()?(listed?"DEIN RAUM   /   OFFEN":"DEIN RAUM"):state==Guest?"VERBUNDEN":"ONLINE-SCHICHT",640,99,59,milk);
    if(state==Off){
        box(91,171,518,358,0x303451);box(643,171,544,358,0x303451);
        label("Raum eröffnen",350,222,31,gold,1);
        stripe(152,285,387,61,focus==0?gold:0x444966);
        label("H   Auf diesem PC hosten",350,314,22,focus==0?ink:milk,1);
        stripe(152,369,387,58,0x444966);
        label("I   "+krText("Internetraum erstellen"),350,397,21,milk,1,0,364,false);
        label("P   P2P ohne Broker",350,451,21,gold,1);
        label("Strg + V   Einladung einfügen",350,497,18,pale,1);
        label("B   Beitreten",915,209,27,gold,1);
        for(int i=1;i<=2;i++){
            int y=248+(i-1)*90;
            box(682,y,466,60,focus==i?gold:0x505675);
            box(685,y+3,460,54,ink);
            label(i==1?"IPv4":"Code",746,y+29,20,pale,1);
            string s=i==1?address:code;
            if(focus==i&&int(t*2)%2)s+="_";
            label(s.empty()?(i==1?"Adresse des Hosts":"8 Ziffern"):s,959,y+29,23,s.empty()?pale:milk,1,0,290,s.empty());
        }
        stripe(705,432,412,60,focus==3?gold:red);label("VERBINDEN",916,461,24,focus==3?ink:milk,1);
    }else{
        box(149,171,982,368,0x303451);
        if(internet::active){
            if(internet::pairing()){
                if(!host()&&state!=Connecting)internet::showQR=false;
                if(internet::showQR){
                    const auto bits=internet::net.qr();
                    if(bits.size()==57*57){
                        box(445,164,390,390,0xFFFFFF);
                        for(int y=0;y<57;++y)for(int x=0;x<57;++x)
                            if(bits[y*57+x]=='1')box(469+x*6,188+y*6,6,6,0x000000);
                        label("Q   Schließen    /    C   Code kopieren",640,582,19,gold,1);
                        return;
                    }
                    internet::showQR=false;
                }
                label(host()?"C   Einladung kopieren    /    Q   QR-Code    /    Strg + V   Antwort":state==Connecting?"C   Antwort kopieren    /    Q   QR-Code":"P2P   /   Direktverbindung",640,198,22,gold,1,0,944);
            }else label(host()?"C   "+krText("Einladung kopieren"):krText("Privater Internetraum"),640,198,23,gold,1,0,906,false);
            label(internet::pairing()?(host()?"P2P   /   Jede Einladung gilt für einen Gast.":state==Connecting?"P2P   /   Antwort an den Host senden.":"UDP"):internet::broker,640,243,21,pale,1,0,917,false);
            if(!internet::ready||(!host()&&!server.secure))label("Verbindung wird aufgebaut …",640,304,23,milk,1);
            else if(host()){
                vector<string> links;
                for(auto& peer:peers)if(peer.valid())links.push_back(connectionLabel(peer));
                if(links.empty())label(internet::net.parse(internet::net.invite()).code,640,305,28,gold,1,0,820,false);
                else{
                    int pageCount=(int(links.size())+5)/6,first=int(SDL_GetTicks()/4000%pageCount)*6;
                    for(int i=first;i<first+6&&i<int(links.size());i++)
                        label(links[i],415+450*((i-first)%2),284+31*((i-first)/2),18,milk,1,0,416,false);
                }
            }else label(connectionLabel(server),640,305,22,gold,1,0,917,false);
        }else{
        label(host()?"C   Einladung kopieren    /    K   Relay-Einladung    /    →   Adresse wechseln":address,640,197,20,pale,1,0,1160,host());
        label(host()?(addresses.empty()?localIPs:addresses[chosenIP]):viewer?"TRIBÜNE":state==Guest?"DEIN PLATZ   P"+to_string(playerIndex()+1):"Verbindung wird aufgebaut …",640,235,30,milk,1,0,916,!host()||addresses.empty());
        if(host()){
            stripe(388,267,493,50,ink);label(language::translate("CODE")+"    "+code,641,291,32,gold,1,0,465,false);
            label(roomPin,640,343,17,milk,1,0,939,false);
        }else if(state==Connecting&&!comparePin.empty()){
            label("SHA-256   /   Host über einen zweiten Kanal fragen",640,303,22,gold,1);
            label(comparePin,640,365,19,milk,1,0,943,false);
            label("Nur bei identischer Anzeige J drücken. Esc bricht ab.",640,420,19,gold,1);
        }else if(state==Guest){
            label(watching()?"Du schaust zu":"Du spielst mit Tastatur 1 oder Pad 1",640,286,23,gold,1);
            label(viewer?"Tab im Kampf   /   Kamera wechseln   •   D   /   Tribünenchat":"Im Schichtplan mit ↑ und ↓ deine Figur wählen. Der Host startet.",640,337,18,milk,1);
        }
        }
        if(inRoom()&&!viewer)roomAudio();
        if(viewer){
            label(audienceOn()?"Tribünenchat aktiv   /   5   Automatik   •   F9   Stumm":"D und C   /   Tribünenchat einschalten, wenn freigegeben",640,409,20,pale,1);
            voiceBar(640,478,510);
        }
        int row=inRoom()?552:476;
        for(int i=0;i<2;i++){
            stripe(226+i*426,row,391,54,focus==i?gold:ink);
            label(state==Connecting||state==Joining?"Abbrechen":i?(host()?"Raum schließen":"Verlassen"):"Zurück zum Spiel",428+i*426,row+26,21,focus==i?ink:milk,1);
        }
    }
    if(!inRoom())label(message.empty()?"↑ ↓   Auswahl     ENTER   Bestätigen     ENTF   Feld leeren":message,640,580,21,gold,1,0,1100);
    if(state==Off&&!retryAt){
        optionTile(0,3,620,"L    LAN & Freunde");
        optionTile(1,3,620,watchOnly?"Z    Zuschauen":"Z    Mitspielen",watchOnly);
        optionTile(2,3,620,"F    Adresse speichern");
    }else if(inRoom()){
        optionTile(0,host()?1:2,620,"L    Raum, Team & Abstimmung",true);
        if(!host()&&!internet::active)optionTile(1,2,620,"F    Adresse speichern");
    }
    bool feedback=inRoom()&&t<until&&!notice.empty();
    if(internet::active&&!feedback){label(!internet::pairing()&&internet::relayOnly?"Nur Relay":"Bei Direktverbindungen sehen Host und Gast ihre IP-Adressen.",640,687,17,pale,1,0,1100);return;}
    label(feedback?notice:"TLS 1.3   /   TCP 47931   •   D   Profil, Passwort und Vermittlung   •   Einladung privat teilen",640,687,17,feedback?gold:pale,1,0,1100);
}
}
