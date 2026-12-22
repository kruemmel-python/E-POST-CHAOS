#pragma once
enum VoicePath {RoomVoice,TeamVoice,GroupVoice,AudienceVoice,RadioVoice,WhisperVoice};
int channel=RoomVoice;
bool audienceEnabled=false,afkEnabled=true,successorEnabled=false;
bool standby=false,serverEnded=false;
string phrase,shortCode,registry,alias;
string standbyPin,successorPin,successorIP,successorCode;
int nextHost=-1;
bool publishOutside=false;
struct Badge {
    string name;
    int group=0,jitter=0;
    bool afk=false,online=false;
} badge[endpointCount];
int rosterGame=0;
modi::Bracket bracket;
Uint64 localActivity[4]{};
int profileBadge=0;
bool passValid(const string& s){
    return s.size()>=4&&s.size()<=48&&s.find_first_of("|\r\n\t")==string::npos&&!s.starts_with("EPOST");
}
bool publicName(const string& name){
    return !name.empty()&&name.size()<=24&&validName(name)&&!name.starts_with("EPOST")&&
        name.find('|')==string::npos&&name.find_first_not_of("0123456789")!=string::npos;
}
void loadAlias(){
    if(!alias.empty())return;
    if(!saveFile.empty()){
        std::ifstream in(saveFile.parent_path()/"Onlineprofil.txt");
        std::getline(in,alias);if(!publicName(alias))alias.clear();
    }
    if(alias.empty())alias="Kollege";
}
int viewMode=0;
float lookX=640,lookY=360,zoom=1.5f;
bool hasCamera(){return state==Guest&&(gross::active()?viewer:scene==Round&&(viewer||solo(opt.rule)||(opt.rule==Cup&&seat>0&&p[seat].mode!=remote)));}
bool cameraActive(){return hasCamera()&&viewMode&&!panel&&!settings::visible;}
SDL_FRect camera(){
    if(!cameraActive())return {0,0,1280,720};
    float x=lookX,y=lookY;
    if(viewMode>1&&gross::active()){x=float(gross::x(viewMode-2));y=float(gross::y(viewMode-2));}
    else if(viewMode>1&&viewMode<=5){x=p[viewMode-2].x;y=p[viewMode-2].y-58;}
    float w=1280/zoom,h=720/zoom;
    return {clamp(x-w*.5f,0.f,1280-w),clamp(y-h*.5f,0.f,720-h),w,h};
}
bool cameraKey(SDL_Keycode k){
    if(!hasCamera())return false;
    if(k==SDLK_TAB){viewMode=(viewMode+1)%(gross::active()?10:6);info(!viewMode?"Übersicht":viewMode==1?"Freie Kamera   •   Pfeile & Bild ↑ ↓":"Kamera   P"+to_string(viewMode-1));return true;}
    if(!viewMode)return false;
    if(k==SDLK_PAGEUP||k==SDLK_PAGEDOWN){zoom=clamp(zoom+(k==SDLK_PAGEUP?.2f:-.2f),1.2f,3.f);return true;}
    if(k==SDLK_LEFT||k==SDLK_RIGHT||k==SDLK_UP||k==SDLK_DOWN){
        viewMode=1;lookX=clamp(lookX+70*((k==SDLK_RIGHT)-(k==SDLK_LEFT)),0.f,1280.f);
        lookY=clamp(lookY+55*((k==SDLK_DOWN)-(k==SDLK_UP)),0.f,720.f);return true;
    }
    return false;
}
bool bothSides(){
    bool active[2]{};
    for(int i=0;i<4;i++)if(lineup(i))active[assignedSquad[i]>=0?assignedSquad[i]:i%2]=true;
    return active[0]&&active[1];
}
const string announcements[]={"Schichtbeginn in der Halle!","Bitte die Pakete sichern!","Auf die eigene Gruppe achten!","Ein letzter Einsatz vor Feierabend!"};
int bulletin=0;
string radioText;
Uint64 radioUntil=0;
void announcementRadio(int which){
    radioText="FIRMENFUNK   /   "+announcements[which];radioUntil=SDL_GetTicks()+3000;
    radio::add(announcements[which],3,180);tone(720,910,.14f);
}
bool watching(){
    return viewer||(!gross::active()&&solo(opt.rule))||(scene!=Lobby&&seat>=1&&p[seat].mode!=remote&&!badge[seat].afk);
}
bool audienceOn(){return audienceEnabled&&channel==AudienceVoice;}
bool inTeamGame(){if(gross::active())return gross::sided();return scene!=Lobby&&(rule==Teams||modi::sides(rule));}
int pathFor(int id){
    if(id==0)return teamOnly?TeamVoice:channel;
    for(auto& peer:peers)if(peer.id==id)return peer.useTeam?TeamVoice:peer.channel;
    return RoomVoice;
}
int observerCount();
bool nearForWhisper(int speaker,int listener);
bool campusMix(int from,int to,float& pan,float& attenuation,float& height,float& back,bool& hall);
bool canTalk(){
    if(viewer)return audienceOn();
    if(tv::running&&host())return audienceOn()&&observerCount()>0;
    if(teamOnly||channel==TeamVoice)return inTeamGame();
    if(channel==GroupVoice)return inRoom()&&badge[myVoiceId()].group>0;
    if(channel==RadioVoice)return host();
    if(channel==WhisperVoice)return inRoom()&&!viewer;
    return host()?people()>observerCount():state==Guest;
}
bool audible(int from,int to){
    int a=pathFor(from),b=pathFor(to);
    if(tv::running&&((from==0&&audience(to))||(to==0&&audience(from))))return audienceEnabled&&a==AudienceVoice&&b==AudienceVoice;
    if(audience(from)||audience(to))return audienceEnabled&&audience(from)&&audience(to)&&a==AudienceVoice&&b==AudienceVoice;
    if(from==0&&a==RadioVoice)return true;
    if(a==WhisperVoice)return (b==RoomVoice||b==WhisperVoice)&&nearForWhisper(from,to);
    if(a==GroupVoice||b==GroupVoice)
        return a==GroupVoice&&b==GroupVoice&&badge[from].group&&badge[from].group==badge[to].group;
    if(a==TeamVoice||b==TeamVoice){
        if(gross::active())return gross::sided()&&gross::state.team[indexOf(from)]==gross::state.team[indexOf(to)];
        return from<4&&to<4&&inTeamGame()&&team(from)==team(to);
    }
    return true;
}
void listenTo(int id,const char* data){
    int me=myVoiceId();
    float pan=0,gain=1,height=0,back=0;
    if(voice::mixer.spatial&&gross::active()&&me>=0&&!audience(me)&&!audience(id)){
        float dx=float(gross::x(indexOf(id))-gross::x(indexOf(me)));
        float dy=float(gross::y(indexOf(id))-gross::y(indexOf(me)));
        height=clamp(-dy/430.f,-1.f,1.f);back=clamp(-dx*gross::state.seats[indexOf(me)].face/500.f,0.f,1.f);
        pan=clamp(dx/720,-.92f,.92f);gain=clamp(1-std::hypot(dx,dy)/1450,.35f,1.f);
    }else if(voice::mixer.spatial&&scene==Round&&id<4&&me>=0&&me<4&&p[me].mode&&p[id].mode){
        float dx=p[id].x-p[me].x,dy=p[id].y-p[me].y;
        height=clamp(-dy/430.f,-1.f,1.f);back=clamp(-dx*p[me].face/500.f,0.f,1.f);
        pan=clamp(dx/720,-.92f,.92f);gain=clamp(1-std::hypot(dx,dy)/1450,.35f,1.f);
    }
    bool hall=false;
    if(voice::mixer.spatial&&scene==Lobby&&!gross::active())campusMix(id,me,pan,gain,height,back,hall);
    voice::play(id,data,pan,gain,height,back,hall);
}
void clearOffice(){
    for(auto& b:badge)b={};
    std::fill_n(assignedSquad,4,-1);std::fill_n(localActivity,4,0);
    audienceEnabled=successorEnabled=standby=serverEnded=publishOutside=false;
    afkEnabled=true;nextHost=-1;channel=RoomVoice;viewMode=0;zoom=1.5f;lookX=640;lookY=360;
    phrase.clear();shortCode.clear();standbyPin.clear();successorPin.clear();successorIP.clear();successorCode.clear();
    bracket={};rosterGame=0;
}
string details(){
    Writer w;w.byte('D');w.byte(audienceEnabled);w.byte(afkEnabled);w.byte(successorEnabled);w.byte(!phrase.empty());
    w.text(shortCode);
    for(int i=0;i<endpointCount;i++){
        auto& b=badge[i];w.text(b.name);w.byte(b.group);w.byte(b.afk);w.word(b.jitter);
        if(i<4)w.byte(assignedSquad[i]+1);
    }
    auto& cup=modi::file().cup;
    bool active=opt.rule==Cup&&cup.size>=4&&cup.size<=64;
    w.byte(active?cup.size:0);
    if(active){
        w.byte(cup.played);
        for(int i=0;i<cup.size;i++){w.byte(cup.role[i]);w.byte(cup.desk[i]+2);}
        for(int i=0;i<cup.size+cup.played;i++)w.byte(cup.field[i]);
    }
    return w.data;
}
bool passwordProtected=false;
bool receiveDetails(const string& data){
    Reader in{data};in.byte();int aud=in.byte(1),bot=in.byte(1),swap=in.byte(1),lock=in.byte(1);
    string tag=in.text();if(tag.size()>6)return false;
    Badge tmp[endpointCount]{};int sides[4]{};
    for(int i=0;i<endpointCount;i++){
        auto& b=tmp[i];b.name=in.text();b.group=in.byte(3);b.afk=in.byte(1);b.jitter=in.word();
        if(!b.name.empty()&&!publicName(b.name))return false;
        if(i<4)sides[i]=in.byte(2)-1;
    }
    modi::Bracket cup;cup.size=in.byte(64);
    if(cup.size){
        if(cup.size!=4&&cup.size!=8&&cup.size!=16&&cup.size!=32&&cup.size!=64)return false;
        cup.played=in.byte(cup.size-1);
        for(int i=0;i<cup.size;i++){cup.role[i]=in.byte(castSize-1);cup.desk[i]=in.byte(5)-2;}
        for(int i=0;i<cup.size+cup.played;i++)cup.field[i]=in.byte(cup.size-1);
    }
    if(!in.done())return false;
    std::copy_n(tmp,endpointCount,badge);std::copy_n(sides,4,assignedSquad);
    audienceEnabled=aud;afkEnabled=bot;successorEnabled=swap;passwordProtected=lock;shortCode=tag;bracket=cup;
    if(!aud&&viewer&&channel==AudienceVoice){channel=RoomVoice;voice::stop();for(auto& x:voice::players)x.close();}
    return true;
}
void notePing(int id,int ms){
    int prior=members.rtt[id];
    if(prior)badge[id].jitter=(badge[id].jitter*3+abs(ms-prior))/4;
    members.rtt[id]=ms;
}
bool humanAction(Keys k){return k.move||k.guard||k.heavy||k.hit||k.special||k.jump;}
constexpr Uint64 idleTime=45000;
void inactivity(int id,Keys input,Uint64& activity,bool playable,Uint64 now=SDL_GetTicks()){
    if(scene!=Round||!playable||humanAction(input)||!activity||!afkEnabled)activity=now;
    bool idle=now-activity>=idleTime;
    auto& f=p[id];
    if(badge[id].afk&&!idle&&f.mode==3&&playable)f.mode=mode[id];
    if(idle&&f.mode==mode[id])f.mode=3;
    badge[id].afk=idle;
}

struct Transfer {
    bool pending=false,promote=false,watch=false;
    string ip,pin,key;
    Options rules;
    int role=0;
    Uint64 due=0;
} transfer;
int restoreRole=-1;
