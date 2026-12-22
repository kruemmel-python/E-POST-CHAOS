#pragma once
// Included in online. Room codes stay in memory, only names are saved.
namespace publicRooms {
bool guide=false;
bool visible=false,pending=false,quick=false,stars=false;
int cursor=0;
Uint64 queryTime=0,duration=0;
krvn::Context request;
vector<krvn::Room> rows;
vector<string> names;
string hubAddress;
int rating(){
    // Estimate from completed local fights, with a neutral prior for beginners.
    const auto& d=academy::data;
    int victories=0;
    for(const auto& row:d.memory)victories+=min(row.wins,1000000);
    int played=clamp(d.learned[academy::Games],0,10000000);
    return 500+int(1000LL*(min(played,victories)+6)/(played+12));
}
bool follows(const string& s){return std::find(names.begin(),names.end(),s)!=names.end();}
void follow(const string& s){
    if(!publicName(s)||saveFile.empty())return;
    if(follows(s)){std::erase(names,s);message="Favorit entfernt";}
    else {if(names.size()==128)names.erase(names.begin());names.push_back(s);message="Favorit gespeichert";}
    std::ofstream out(saveFile.parent_path()/"KRVN-Favoriten.txt");
    for(auto& n:names)out<<n<<'\n';
    out.close();if(!out)message="Name nur für diese Sitzung aktiv.";
}
void cancel(){
    if(pending)request.stop();
    pending=false;quick=false;
}
void close(){guide=false;cancel();visible=false;rows.clear();cursor=0;message.clear();}
void refresh(bool match=false){
    cancel();duration=0;cursor=0;rows.clear();
    if(hubAddress.empty()){message="Zuerst eine Brokeradresse mit Port kopieren.";return;}
    request.ca=internet::env("EPOST_KRVN_CA");
    queryTime=SDL_GetTicks();
    pending=request.browse(hubAddress,"EPOST14","",rating());
    quick=match;
    message=pending?"Bitte warten …":"KRVN nicht verfügbar. Broker und Zertifikat prüfen.";
}
void open(){
    loadAlias();names.clear();
    if(!saveFile.empty()){
        std::ifstream in(saveFile.parent_path()/"KRVN-Favoriten.txt");
        string n;
        for(int i=0;i<128&&getline(in,n);i++)if(publicName(n)&&!follows(n))names.push_back(n);
    }
    internet::relayOnly=true;stars=false;visible=true;
    hubAddress=vermittlung::aktuell();refresh();
}
bool prepare(){
    if(hubAddress.empty()){message="Zuerst eine Brokeradresse mit Port kopieren.";return false;}
    close();internet::clearRoom();internet::v2=true;internet::broker=hubAddress;
    internet::net.rating=rating();internet::net.game=opt.rule;
    internet::net.region=to_string(region);internet::net.spectate=true;
    return true;
}
void enter(string key,bool relay){
    if(!internet::shortValid(key)){message="Ungültige Einladung oder falsche Version.";return;}
    if(!prepare())return;
    internet::roomCode=key;
    internet::relayOnly|=relay||watchOnly;
    expectedPin.clear();
    if(!join(false,true))internet::end(false);
}
void create(bool publish){
    if(!prepare())return;
    internet::net.title=alias;internet::net.listed=publish;
    if(!startHost(false,"",true))internet::end(false);
}
bool available(const krvn::Room& r){
    return (!stars||follows(r.title))&&r.players<r.limit&&(watchOnly?r.spectate:!r.spectatorOnly);
}
void pump(){
    if(!pending)return;
    auto e=request.poll();
    duration=SDL_GetTicks()-queryTime;
    if(e.type==krvn::LISTED){
        rows=request.rooms();
        std::erase_if(rows,[](const auto& r){
            return !publicName(r.title)||!internet::shortValid(r.code)||unsigned(r.game)>=std::size(rules)||!available(r);
        });
        pending=false;request.stop();
        message=rows.empty()?"Keine passenden Räume":"";
        if(quick){
            quick=false;
            for(const auto& r:rows)if(!r.locked){phrase.clear();enter(r.code,r.relayOnly);return;}
            message="Keine passenden Räume";
        }
    }else if(e.type==krvn::ERROR_EVENT||e.type==krvn::STOPPED||duration>=15000){
        cancel();message="KRVN nicht verfügbar. Broker und Zertifikat prüfen.";
    }
}
void key(SDL_Keycode k){
    if(k==SDLK_F1){guide=!guide;return;}
    if(guide){guide=false;return;}
    if(k==SDLK_ESCAPE||k==SDLK_F5){close();return;}
    if(k==SDLK_TAB){vermittlung::waehle(1);hubAddress=vermittlung::aktuell();refresh();return;}
    if(k==SDLK_B){
        if(!vermittlung::merken(clipboard())){message="Zuerst eine Brokeradresse mit Port kopieren.";return;}
        hubAddress=vermittlung::aktuell();refresh();return;
    }
    if(k==SDLK_R&&!watchOnly){internet::relayOnly=!internet::relayOnly;return;}
    if(k==SDLK_Z){watchOnly=!watchOnly;internet::relayOnly=true;refresh();return;}
    if(k==SDLK_N){stars=!stars;refresh();return;}
    if(k==SDLK_F6||k==SDLK_Q){refresh(k==SDLK_Q);return;}
    if(k==SDLK_H||k==SDLK_K){create(k==SDLK_H);return;}
    if(k==SDLK_V){
        auto raw=clipboard();
        for(char& c:raw)if(c>='a'&&c<='z')c-=32;
        enter(raw,false);return;
    }
    if(k==SDLK_D){close();office();return;}
    if(rows.empty())return;
    int count=int(rows.size());
    if(k==SDLK_UP||k==SDLK_DOWN)cursor=(cursor+(k==SDLK_UP?count-1:1))%count;
    auto r=rows[cursor];
    if(k==SDLK_F){follow(r.title);if(stars)refresh();return;}
    if(k==SDLK_RETURN||k==SDLK_KP_ENTER){
        if(!r.locked)phrase.clear();
        else if(phrase.empty()){message="Passwort vor dem Beitritt einstellen.";return;}
        enter(r.code,r.relayOnly);
    }
}
const SDL_Keycode buttons[]={SDLK_Q,SDLK_H,SDLK_K,SDLK_V,SDLK_F6,SDLK_F,SDLK_N,SDLK_Z,SDLK_R,SDLK_B,SDLK_TAB};
void click(float x,float y){
    if(guide||(x>=840&&x<1195&&y>=81&&y<137)){key(SDLK_F1);return;}
    if(y>=148&&y<632&&x>=830&&x<1220){key(buttons[int((y-148)/44)]);return;}
    if(x>=60&&x<801&&y>=205&&y<541){
        int n=(cursor/7)*7+int((y-205)/48);
        if(n<int(rows.size())){cursor=n;key(SDLK_RETURN);}
    }
    if(y>=28&&y<74&&x>=550&&x<778)key(SDLK_D);
}
void draw(){
    if(guide){
        box(56,85,1165,543,0x263957);
        label("KRVN 2.0    /    "+krText("Hilfe"),640,123,33,gold,1,0,1050,false);
        const char* left[]={"B","Tab","F6","Q","↑ ↓   Enter","Z","F","N"};
        const char* title[]={"Vermittler speichern","Vermittler wechseln","Aktualisieren","Schnellspiel","Raum wählen","Zuschauen","Favoriten","Freunden folgen"};
        const char* right[]={"D → N","D → P","H","K","C","V","7","8"};
        const char* second[]={"Raumname","Passwort","Raum veröffentlichen","Privater Kurzcode","Kurzcode kopieren","Kurzcode einfügen","Dauer-WM","Gemeinsame Firma"};
        for(int i=0;i<8;i++){
            int y=176+i*47;
            for(int j=0;j<2;j++){
                int x=74+j*571;
                stripe(x,y-20,550,40,i%2?0x303451:ink,8);
                label(j?right[i]:left[i],x+75,y,20,gold,1,0,134);
                label(j?second[i]:title[i],x+344,y,22,milk,1,0,377);
            }
        }
        label("R    /    "+krText("Nur mit Zustimmung direkt verbinden. Die Gegenstelle sieht dann deine IP."),640,559,19,gold,1,0,1090,false);
        label("F1    /    "+krText("Zurück"),640,600,21,milk,1,0,1080,false);
        return;
    }
    pump();if(!visible)return;
    stripe(845,91,345,42,0x303451,9);
    label("F1    /    "+krText("Hilfe"),1017,112,20,milk,1,0,323,false);
    label(stars?"Räume meiner Freunde":"Öffentliche Räume",430,112,38,gold,1,0,740);
    box(56,148,742,395,0x303451);
    label(hubAddress.empty()?krText("Adresse und Port"):hubAddress,273,175,20,milk,1,0,399,false);
    label(krText("Spielstärke")+"  "+to_string(rating())+"   /   "+to_string(duration)+" ms",637,175,18,gold,1,0,300,false);
    for(int i=cursor/7*7;i<int(rows.size())&&i<cursor/7*7+7;i++){
        auto& r=rows[i];int y=205+48*(i%7);
        C fg=cursor==i?ink:milk;
        stripe(72,y,705,42,cursor==i?gold:ink,9);
        label((follows(r.title)?"★ ":"")+r.title,195,y+21,19,fg,1,0,221,false);
        label(rules[r.game],427,y+21,18,fg,1,0,226);
        label((r.locked?"*  ":"")+to_string(r.players)+"/"+to_string(r.limit)+"   "+to_string(r.rating)+"   "+(r.relayOnly?"Relay":"P2P"),663,y+21,17,fg,1,0,215,false);
    }
    if(rows.empty())label(message,428,372,22,milk,1,0,685);
    string keys[]={"Q","H","K","V","F6","F","N","Z","R","B","Tab"};
    string actions[]={"Schnellspiel","Raum veröffentlichen","Privater Kurzcode","Kurzcode einfügen","Aktualisieren","Favoriten",stars?"Alle Räume":"Freunden folgen",watchOnly?"Zuschauen":"Mitspielen",internet::relayOnly?"Nur Relay":"P2P","Vermittler speichern","Vermittler wechseln"};
    for(int i=0;i<11;i++){
        int y=148+i*44;
        stripe(835,y,372,39,i==0?red:0x303451,9);
        label(keys[i],881,y+19,18,i==0?milk:gold,1);
        label(actions[i],1055,y+19,18,milk,1,0,271);
    }
    label(rows.empty()?alias:to_string(cursor+1)+" / "+to_string(rows.size())+"     ↑ ↓    Enter     "+alias,428,571,19,gold,1,0,716,false);
    label(message.empty()||rows.empty()?"Namen sind nicht verifiziert.":message,428,608,18,pale,1,0,724);
    label(internet::relayOnly?"Der Broker sieht deine IP-Adresse.":"Nur mit Zustimmung direkt verbinden. Die Gegenstelle sieht dann deine IP.",640,658,19,gold,1,0,1150);
    label("D → N   "+krText("Raumname")+"      *    D → P   "+krText("Passwort")+"      B   "+krText("Adresse und Port"),640,690,17,pale,1,0,1130,false);
}
}
