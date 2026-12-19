#pragma once
#include <cstring>
#include "tls.hpp"
#include "netzbild.hpp"
#include "sprache.hpp"
namespace online {
constexpr unsigned short port=47931;
constexpr size_t maxBody=12288;
enum Status {Off,Hosting,Connecting,Joining,Guest};
Status state=Off;
bool ready=false,panel=false;
int focus=0;
string address,code,message,localIPs;
string roomPin,expectedPin,comparePin;
bool verified=false;
bool viewer=false,watchOnly=false,publicJoin=false,listed=false,teamOnly=false,requireReady=false;
int viewers=0;
enum class Pane {Connection,Directory,Roster};
Pane pane=Pane::Connection;
struct Members {
    bool prepared[4]{};
    int votes[4]{-1,-1,-1,-1};
    int rtt[4]{};
} members;
struct Claim {string key; Uint64 until=0; int round=0,mode=0,role=0;};
Claim claims[4];
string resumeKey;
int reconnects=0;
uint64_t retryAt=0;
vector<ULONG> blocked;
int chosenIP=0;
vector<string> addresses;
std::deque<Uint64> denied;
string invitation(bool relay=false){
    if((!relay&&addresses.empty())||roomPin.empty())return {};
    return "EPOST8|"+(relay?string("127.0.0.1"):addresses[chosenIP])+"|47931|"+code+"|"+roomPin;
}
bool parseInvite(string value){
    std::replace(value.begin(),value.end(),'|',' ');
    std::istringstream input(value);string v,ip,target,number,pin,tail;in_addr test{};
    if(!(input>>v>>ip>>target>>number>>pin)||input>>tail||v!="EPOST8"||target!="47931"||
       inet_pton(AF_INET,ip.c_str(),&test)!=1||number.size()!=8||number.find_first_not_of("0123456789")!=string::npos||
       pin.size()!=64||pin.find_first_not_of("0123456789ABCDEF")!=string::npos)return false;
    publicJoin=false;address=ip;code=number;expectedPin=pin;focus=3;message="Ziel prüfen und mit Enter verbinden";return true;
}
SOCKET listener=INVALID_SOCKET;
uint64_t lastUpdate=0;
Options localOptions;
int localModes[4],localSlots[4];
bool client(){return state>=Connecting;}
bool host(){return state==Hosting;}
bool watching(){return viewer||opt.rule==Cup||solo(opt.rule)||(scene!=Lobby&&seat>=1&&p[seat].mode!=remote);}
void closeFd(SOCKET& s){if(s!=INVALID_SOCKET){closesocket(s);s=INVALID_SOCKET;}}
bool configureSocket(SOCKET s){
    u_long nonblocking=1;int yes=1;
    return s!=INVALID_SOCKET&&ioctlsocket(s,FIONBIO,&nonblocking)==0&&
        setsockopt(s,IPPROTO_TCP,TCP_NODELAY,(char*)&yes,sizeof(yes))==0;
}
Uint64 nextLink=0;
struct Link {
    Uint64 instance=0;
    SOCKET s=INVALID_SOCKET;
    int id=-1,oldMode=0;
    bool player()const{return id>0&&id<4;}
    bool useTeam=false;
    string session;
    ULONG ip=0;
    Uint64 lastPing=0,lastRoster=0;
    int pingSeq=0;
    bool awaiting=false;
    uint64_t heard=0,lastControls=0,voiceWindow=0;
    int voiceCount=0;
    string input,output;
    void* tls=nullptr;
    int writing=0;
    bool secure=false;
    size_t peakQueue=0;int audioLost=0;
    bool attach(bool serving){
        tls=transport::makeLink(s,serving,serving?nullptr:expectedPin.c_str());return tls!=nullptr;
    }
    int negotiate(){
        if(!tls)return -1;
        if(secure)return 1;
        if(!comparePin.empty()&&!verified&&!host())return 0;
        char actual[65]{};
        int n=transport::handshake(tls,actual,!host()&&verified);
        if(n==-2&&!host()){comparePin=actual;message="Fingerabdruck unabhängig vergleichen. J bestätigt die Übereinstimmung.";return 0;}
        if(n>0){secure=true;heard=SDL_GetTicks();}
        return n;
    }
    Keys keys;
    bool valid()const{return s!=INVALID_SOCKET;}
    void reset(){if(tls)transport::releaseLink(tls);closeFd(s);*this=Link{};}
    void assign(SOCKET fd){reset();instance=++nextLink;s=fd;heard=SDL_GetTicks();}
    bool sendPending(){
        if(output.empty())return true;
        if(!secure)return false;
        if(!writing)writing=int(output.size());
        peakQueue=max(peakQueue,output.size());
        int n=transport::push(tls,output.data(),writing);
        if(n<0)return false;
        if(n){output.erase(0,n);writing=0;}
        return true;
    }
    bool write(const string& body){
        if(!secure||body.empty()||body.size()>maxBody||output.size()>32768)return false;
        output+=char(body.size()&255);output+=char(body.size()>>8);output+=body;
        return sendPending();
    }
    template<class Receive>bool read(Receive receive){
        if(!secure){
            int n=negotiate();
            if(n<=0)return n==0&&SDL_GetTicks()-heard<60000;
        }
        if(writing){if(!sendPending())return false;if(writing)return SDL_GetTicks()-heard<10000;}
        char buffer[8192];
        for(int i=0;i<6;i++){
            int n=transport::pull(tls,buffer,sizeof(buffer));
            if(n<0)return false;
            if(!n)break;
            input.append(buffer,n);
            while(input.size()>=2){
                size_t len=(unsigned char)input[0]+256u*(unsigned char)input[1];
                if(len==0||len>maxBody)return false;
                if(input.size()<len+2)break;
                if(!receive(input.substr(2,len)))return false;
                heard=SDL_GetTicks();input.erase(0,len+2);
            }
        }
        return SDL_GetTicks()-heard<(id<0?6500u:10000u)&&sendPending();
    }
};
Link peers[6],server;
int people(){int n=0;for(auto& x:peers)if(x.id>0)n++;return n;}
bool inRoom(){return host()||state==Guest;}
int myVoiceId(){return host()?0:seat;}
bool connected(int i){return inRoom()&&i>=0&&i<4&&(i==0||mode[i]==remote);}
#include "netzraum.hpp"
void broadcastAudio(int from,const string& body){
    // Only the host assigns a sender. No echo and no backlog behind game traffic.
    string packet=body+char(from);
    for(auto& peer:peers)if(peer.player()&&peer.id!=from&&audible(from,peer.id)){
        if(peer.output.empty())peer.write(packet);else peer.audioLost++;
    }
}
void sendAudio(const string& body){
    if(settings::visible||viewer||(teamOnly&&!inTeamGame()))return;
    if(host())broadcastAudio(0,body);
    else if(state==Guest){if(server.output.empty())server.write(body);else server.audioLost++;}
}
void dropPeer(Link& x){
    if(x.player()){
        if(!x.session.empty()&&scene!=Lobby&&p[x.id].mode==remote&&mode[x.id]==remote){
            claims[x.id]={x.session,SDL_GetTicks()+12000,desk::sheet.id,x.oldMode,slot[x.id]};
        }
        members.prepared[x.id]=false;members.votes[x.id]=-1;members.rtt[x.id]=0;
        int i=x.id;
        voice::players[i].reset();
        if(scene!=Result&&scene!=Replay){
            council::panel.votes[i]=0;
            if(council::panel.who==i)council::panel.who=-1;
        }
        mode[i]=x.oldMode;
        if(p[i].mode==remote){
            p[i].mode=3;
            // Keep the seat alive through respawn until the next round.
            if(scene==Round||scene==Pause)mode[i]=3;
        }
        if(playback>=0&&finalFrame.actors[i].mode==remote)finalFrame.actors[i].mode=3;
        info("P"+to_string(i+1)+" getrennt");
    }
    x.reset();
}
void leave(string reason=""){
    if(state==Guest&&server.valid()&&server.secure)server.write("X");
    voice::reset();
    if(client()){
        opt=localOptions;std::copy_n(localModes,4,mode);std::copy_n(localSlots,4,slot);
        scene=Lobby;page=0;cursor=0;playback=-1;autoNext=0;help=false;cpuShow=false;
        film.clear();fx.clear();shots.clear();
    }
    closeFd(listener);server.reset();for(auto& x:peers)dropPeer(x);
    if(transport::endRoom)transport::endRoom();
    roomPin.clear();expectedPin.clear();comparePin.clear();verified=false;addresses.clear();chosenIP=0;denied.clear();
    closeFd(beacon);closeFd(directory);listed=false;publicJoin=false;watchOnly=viewer=false;
    teamOnly=requireReady=false;viewers=0;members={};blocked.clear();resumeKey.clear();
    reconnects=0;retryAt=0;pane=Pane::Connection;
    for(auto& c:claims)c={};
    state=Off;seat=-1;code.clear();message=reason;focus=0;lastUpdate=0;
}
bool init(){
    if(!ready){WSADATA wsa{};ready=WSAStartup(MAKEWORD(2,2),&wsa)==0;}
    if(!ready)message="Netzwerk konnte nicht gestartet werden.";
    return ready;
}
void shutdownNet(){leave();if(ready)WSACleanup();ready=false;}
string interfaces(){
    INTERFACE_INFO cards[32]{};DWORD len=0;string names;
    if(WSAIoctl(listener,SIO_GET_INTERFACE_LIST,nullptr,0,cards,sizeof(cards),&len,nullptr,nullptr)==0){
        for(size_t i=0;i<len/sizeof(cards[0]);i++){
            auto& c=cards[i];if(!(c.iiFlags&IFF_UP)||(c.iiFlags&IFF_LOOPBACK))continue;
            char s[INET_ADDRSTRLEN]{};
            if(inet_ntop(AF_INET,&c.iiAddress.AddressIn.sin_addr,s,sizeof(s))){
                if(!names.empty())names+="   /   ";
                names+=s;addresses.push_back(s);
            }
        }
    }
    return names.empty()?"IPv4 des Host-PCs verwenden":names;
}
bool startHost(bool loopback=false){
    if(state!=Off||scene!=Lobby||!init())return false;
    sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(port);
    a.sin_addr.s_addr=htonl(loopback?INADDR_LOOPBACK:INADDR_ANY);
    listener=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    int yes=1;
    if(!configureSocket(listener)||setsockopt(listener,SOL_SOCKET,SO_EXCLUSIVEADDRUSE,(char*)&yes,sizeof(yes))||
       bind(listener,(sockaddr*)&a,sizeof(a))||listen(listener,6)){
        closeFd(listener);message="TCP 47931 nicht verfügbar. Läuft schon ein Host?";return false;
    }
    ULONG r=0;
    if(BCryptGenRandom(nullptr,(PUCHAR)&r,sizeof(r),BCRYPT_USE_SYSTEM_PREFERRED_RNG)!=0){
        closeFd(listener);message="Raumcode konnte nicht erzeugt werden.";return false;
    }
    char digest[65]{};
    if(!transport::load()||!transport::newRoom(1,digest)){closeFd(listener);message="TLS fehlt oder Zertifikat konnte nicht erstellt werden.";return false;}
    roomPin=digest;addresses.clear();chosenIP=0;if(loopback)addresses.push_back("127.0.0.1");
    members={};members.prepared[0]=true;
    code=to_string(10000000+(r%90000000));state=Hosting;localIPs=loopback?"127.0.0.1":interfaces();
    message="Raum geöffnet. Teile IPv4 und Code mit deinen Gästen.";return true;
}
bool join(bool again=false){
    if(state!=Off||scene!=Lobby||!init())return false;
    sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(port);
    if(inet_pton(AF_INET,address.c_str(),&a.sin_addr)!=1||(!publicJoin&&(code.size()!=8||code.find_first_not_of("0123456789")!=string::npos))){
        message="IPv4 und achtstelligen Raumcode prüfen.";return false;
    }
    if(!transport::load()||!transport::newRoom(0,nullptr)){message="TLS konnte nicht gestartet werden.";return false;}
    if(!again){resumeKey.clear();reconnects=0;}
    closeFd(directory);pane=Pane::Connection;
    comparePin.clear();verified=false;
    localOptions=opt;std::copy_n(mode,4,localModes);std::copy_n(slot,4,localSlots);
    server.assign(socket(AF_INET,SOCK_STREAM,IPPROTO_TCP));
    if(!configureSocket(server.s)||(connect(server.s,(sockaddr*)&a,sizeof(a))&&WSAGetLastError()!=WSAEWOULDBLOCK)){
        server.reset();message="Keine Verbindung zum Host.";return false;
    }
    state=Connecting;message="Verbinde mit "+address+" …";return true;
}
bool hostMessage(Link& x,const string& body){
    if(x.id<0)return admit(x,body);
    if(body=="X"){x.session.clear();return false;}
    if(x.id>=4)return body=="W";
    if(body.size()==2){
        int value=(unsigned char)body[1];
        if(body[0]=='Q'){
            if(value==x.pingSeq&&x.awaiting){members.rtt[x.id]=int(clamp<Uint64>(SDL_GetTicks()-x.lastPing,1,65535));x.awaiting=false;}
            return true;
        }
        if(body[0]=='T'&&value<=1){x.useTeam=value;return true;}
        if(body[0]=='A'&&value<=1){if(scene==Lobby)members.prepared[x.id]=value;return true;}
        if(body[0]=='M'&&value<=19){if(scene==Lobby)members.votes[x.id]=value-1;return true;}
    }
    if(body.size()==1+voice::samples&&body[0]=='V'){
        auto now=SDL_GetTicks();
        if(now-x.voiceWindow>=1000){x.voiceWindow=now;x.voiceCount=0;}
        if(++x.voiceCount<=60){
            broadcastAudio(x.id,body);
            if(audible(x.id,0))voice::play(x.id,body.data()+1);
        }
        return true;
    }
    if(body.size()==10&&body[0]=='B'){
        Reader msg{body};msg.byte();int round=msg.number(),id=msg.number(),what=msg.byte(7,1);
        if(!msg.done()||round<=0||id<=0)return false;
        if(p[x.id].mode==remote)council::accept(x.id,round,id,what);
        return true;
    }
    if(body.size()!=2)return false;
    unsigned arg=(unsigned char)body[1];
    if(body[0]=='C'&&arg<castSize){
        if(scene==Lobby){slot[x.id]=arg;members.prepared[x.id]=false;}
        return true;
    }
    if(body[0]!='K'||arg>127||(arg&3)==3)return false;
    x.lastControls=SDL_GetTicks();
    Keys k=unpack(arg);
    if(scene==Round&&p[x.id].mode==remote){
        k.hit|=x.keys.hit;k.jump|=x.keys.jump;k.special|=x.keys.special;x.keys=k;
    }else x.keys={};
    return true;
}
bool clientMessage(const string& body){
    if(state==Joining){
        if(body.size()!=18||body[0]!='P'||body[1]<'1'||body[1]>'5')return false;
        server.id=body[1]-'0';viewer=server.id>3;seat=viewer?0:server.id;
        resumeKey=body.substr(2);reconnects=0;retryAt=0;cursor=seat;state=Guest;panel=false;page=0;
        if(teamOnly&&!viewer&&!server.write(string("T")+char(1)))return false;
        message="";info(viewer?"Zuschauerplatz":"Du bist P"+to_string(seat+1));return true;
    }
    if(state!=Guest)return false;
    if(body.size()==2&&body[0]=='Q')return !viewer&&server.write(body);
    if(!body.empty()&&body[0]=='L')return receiveRoster(body);
    if(body.size()==2+voice::samples&&body[0]=='V'){
        int id=(unsigned char)body.back();
        if(viewer||id>=4||id==seat)return false;
        voice::play(id,body.data()+1);return true;
    }
    if(!receiveView(body))return false;
    for(int i=1;i<4;i++)if(!connected(i))voice::players[i].reset();
    return true;
}
// Reconnect only with a pinned host and an opaque credential issued over this room's TLS session.
void lostLink(){
    bool retry=state==Guest||reconnects>0;
    string credential=resumeKey,identity=expectedPin,privateCode=code;
    bool open=publicJoin,restricted=teamOnly;
    int count=reconnects;
    retry=retry&&!viewer&&count<3&&identity.size()==64&&credential.size()==16&&
          (scene!=Lobby||count>0)&&!solo(opt.rule)&&opt.rule!=Cup;
    server.reset();
    leave(state==Guest?"Verbindung beendet.":"Code, Version oder freie Plätze prüfen.");panel=true;
    if(retry){
        resumeKey=credential;expectedPin=identity;code=privateCode;publicJoin=open;teamOnly=restricted;
        reconnects=count+1;retryAt=SDL_GetTicks()+350*reconnects;
        message="Verbindung unterbrochen. Neuer Versuch "+to_string(reconnects)+" / 3    •    Esc abbrechen";
    }
}
void poll(){
    if(retryAt){
        if(SDL_GetTicks()<retryAt)return;
        retryAt=0;
        if(!join(true)){leave("Wiederverbindung fehlgeschlagen.");panel=true;return;}
    }
    receiveListings();
    if(host()){
        sendListing();
        if(scene==Lobby)for(auto& c:claims)c={};
        else for(int i=1;i<4;i++)members.prepared[i]=false;
        for(int i=0;i<4;i++){
            sockaddr_in source{};int length=sizeof(source);
            SOCKET s=accept(listener,(sockaddr*)&source,&length);if(s==INVALID_SOCKET)break;
            auto x=std::find_if(std::begin(peers),std::end(peers),[](auto& a){return !a.valid();});
            if(x==std::end(peers)||!configureSocket(s))closeFd(s);
            else {x->assign(s);x->ip=source.sin_addr.s_addr;if(!x->attach(true))x->reset();}
        }
        for(auto& x:peers)if(x.valid()){
            if(!x.read([&](const auto& b){return hostMessage(x,b);})||!quality(x)){dropPeer(x);continue;}
            if(x.id>0&&x.output.empty()&&SDL_GetTicks()-x.lastRoster>=350){
                x.lastRoster=SDL_GetTicks();if(!x.write(roster()))dropPeer(x);
            }
        }
    }else if(client()){
        if(state==Connecting){
            if(!server.tls){
            WSAPOLLFD fd{server.s,POLLWRNORM,0};
            int n=WSAPoll(&fd,1,0);
            if(n==0&&SDL_GetTicks()-server.heard<6500)return;
            int err=0,len=sizeof(err);
            if(n<1||!(fd.revents&POLLWRNORM)||getsockopt(server.s,SOL_SOCKET,SO_ERROR,(char*)&err,&len)||err||
               !server.attach(false)){
                if(reconnects)lostLink();else{leave("Host nicht erreichbar. Adresse und Port prüfen.");panel=true;}
                return;
            }
            }
            int n=server.negotiate();
            if(n<0||SDL_GetTicks()-server.heard>59000){
                leave("TLS oder Hostidentität ungültig. Version und Einladung prüfen.");panel=true;return;
            }
            if(!n)return;
            if(verified&&!comparePin.empty())expectedPin=comparePin;
            const string credentials=reconnects?"R"+resumeKey:string(watchOnly?"WATCH8-":"EPOST8-")+(publicJoin?"*":code);
            if(!server.write(credentials)){lostLink();return;}
            comparePin.clear();state=Joining;
        }
        if(!server.read(clientMessage)){
            lostLink();
        }
    }
}
void selectRole(int id){
    if(state==Guest&&!viewer&&scene==Lobby&&id>=0&&id<castSize){
        slot[seat]=id;server.write(string("C")+char(id));
    }
}
void advance(Keys* keys,Keys guestInput){
    static int sequence=0;
    static int held[4]{};
    for(int i=0;i<4;i++){
        bool visitor=state==Guest&&!viewer&&i==seat;
        if((client()&&!visitor)||(!client()&&p[i].mode==remote))continue;
        Keys k=visitor?guestInput:keys[i];
        int what=council::select(k);
        if(council::eligible(i)){
            if(visitor)guestInput={};else keys[i]={};
            if(what&&held[i]!=what&&viewOptions.value[9]&&!panel){
                int id=++sequence;
                if(visitor){
                    Writer w;w.byte('B');w.number(desk::sheet.id);w.number(id);w.byte(what);
                    if(!server.write(w.data)){lostLink();return;}
                }else council::accept(i,desk::sheet.id,id,what);
            }
        }
        held[i]=what;
    }
    if(client()){
        if(state==Guest){
            if(panel||scene!=Round||watching())guestInput={};
            if(!server.write(viewer?"W":string("K")+char(pack(guestInput))))lostLink();
        }
        return;
    }
    if(host()&&panel)std::fill_n(keys,4,Keys{});
    if(host())for(auto& x:peers)if(x.player()){
        if(SDL_GetTicks()-x.lastControls>350||scene!=Round)x.keys={};
        keys[x.id]=x.keys;
        x.keys.hit=x.keys.jump=x.keys.special=false;
    }
    tick(keys);
    if(host()&&people()){
        uint64_t now=SDL_GetTicks();
        if(scene!=Round&&scene!=Replay&&now-lastUpdate<75)return;
        lastUpdate=now;
        bool hidden=scene!=Lobby&&rule==Mole;
        string packet=hidden?string{}:makeView();
        for(auto& x:peers)if(x.id>0&&x.output.empty()){
            if(hidden)packet=makeView(x.id);
            if(!x.write(packet))dropPeer(x);
        }
    }
}
}
