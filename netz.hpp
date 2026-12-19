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
int chosenIP=0;
vector<string> addresses;
std::deque<Uint64> denied;
string invitation(){
    if(addresses.empty()||roomPin.empty())return {};
    return "EPOST7|"+addresses[chosenIP]+"|47931|"+code+"|"+roomPin;
}
bool parseInvite(string value){
    std::replace(value.begin(),value.end(),'|',' ');
    std::istringstream input(value);string v,ip,target,number,pin,tail;in_addr test{};
    if(!(input>>v>>ip>>target>>number>>pin)||input>>tail||v!="EPOST7"||target!="47931"||
       inet_pton(AF_INET,ip.c_str(),&test)!=1||number.size()!=8||number.find_first_not_of("0123456789")!=string::npos||
       pin.size()!=64||pin.find_first_not_of("0123456789ABCDEF")!=string::npos)return false;
    address=ip;code=number;expectedPin=pin;focus=3;message="Ziel prüfen und mit Enter verbinden";return true;
}
SOCKET listener=INVALID_SOCKET;
uint64_t lastUpdate=0;
Options localOptions;
int localModes[4],localSlots[4];
bool client(){return state>=Connecting;}
bool host(){return state==Hosting;}
bool watching(){return solo(opt.rule)||(scene!=Lobby&&seat>=1&&p[seat].mode!=remote);}
void closeFd(SOCKET& s){if(s!=INVALID_SOCKET){closesocket(s);s=INVALID_SOCKET;}}
bool configureSocket(SOCKET s){
    u_long nonblocking=1;int yes=1;
    return s!=INVALID_SOCKET&&ioctlsocket(s,FIONBIO,&nonblocking)==0&&
        setsockopt(s,IPPROTO_TCP,TCP_NODELAY,(char*)&yes,sizeof(yes))==0;
}
struct Link {
    SOCKET s=INVALID_SOCKET;
    int id=-1,oldMode=0;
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
    void assign(SOCKET fd){reset();s=fd;heard=SDL_GetTicks();}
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
bool connected(int i){return inRoom()&&(i==0||mode[i]==remote);}
void broadcastAudio(int from,const string& body){
    // Only the host assigns a sender. No echo and no backlog behind game traffic.
    string packet=body+char(from);
    for(auto& peer:peers)if(peer.id>0&&peer.id!=from){
        if(peer.output.empty())peer.write(packet);else peer.audioLost++;
    }
}
void sendAudio(const string& body){
    if(settings::visible)return;
    if(host())broadcastAudio(0,body);
    else if(state==Guest){if(server.output.empty())server.write(body);else server.audioLost++;}
}
void dropPeer(Link& x){
    if(x.id>0){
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
    voice::reset();
    if(client()){
        opt=localOptions;std::copy_n(localModes,4,mode);std::copy_n(localSlots,4,slot);
        scene=Lobby;page=0;cursor=0;playback=-1;autoNext=0;help=false;cpuShow=false;
        film.clear();fx.clear();shots.clear();
    }
    closeFd(listener);server.reset();for(auto& x:peers)dropPeer(x);
    if(transport::endRoom)transport::endRoom();
    roomPin.clear();expectedPin.clear();comparePin.clear();verified=false;addresses.clear();chosenIP=0;denied.clear();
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
    code=to_string(10000000+(r%90000000));state=Hosting;localIPs=loopback?"127.0.0.1":interfaces();
    message="Raum geöffnet. Teile IPv4 und Code mit deinen Gästen.";return true;
}
bool join(){
    if(state!=Off||scene!=Lobby||!init())return false;
    sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(port);
    if(inet_pton(AF_INET,address.c_str(),&a.sin_addr)!=1||code.size()!=8||code.find_first_not_of("0123456789")!=string::npos){
        message="IPv4 und achtstelligen Raumcode prüfen.";return false;
    }
    if(!transport::load()||!transport::newRoom(0,nullptr)){message="TLS konnte nicht gestartet werden.";return false;}
    comparePin.clear();verified=false;
    localOptions=opt;std::copy_n(mode,4,localModes);std::copy_n(slot,4,localSlots);
    server.assign(socket(AF_INET,SOCK_STREAM,IPPROTO_TCP));
    if(!configureSocket(server.s)||(connect(server.s,(sockaddr*)&a,sizeof(a))&&WSAGetLastError()!=WSAEWOULDBLOCK)){
        server.reset();message="Keine Verbindung zum Host.";return false;
    }
    state=Connecting;message="Verbinde mit "+address+" …";return true;
}
bool hostMessage(Link& x,const string& body){
    if(x.id<0){
        auto now=SDL_GetTicks();
        while(!denied.empty()&&now-denied.front()>30000)denied.pop_front();
        if(denied.size()>=5||scene!=Lobby)return false;
        if(body!="EPOST7-"+code){denied.push_back(now);return false;}
        for(int i=1;i<4;i++)if(mode[i]==0||mode[i]==3){
            x.oldMode=mode[i];x.id=i;mode[i]=remote;
            info("Gast auf P"+to_string(i+1)+" verbunden");
            return x.write("P"+to_string(i));
        }
        return false;
    }
    if(body.size()==1+voice::samples&&body[0]=='V'){
        auto now=SDL_GetTicks();
        if(now-x.voiceWindow>=1000){x.voiceWindow=now;x.voiceCount=0;}
        if(++x.voiceCount<=60){
            broadcastAudio(x.id,body);
            voice::play(x.id,body.data()+1);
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
        if(scene==Lobby)slot[x.id]=arg;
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
        if(body.size()!=2||body[0]!='P'||body[1]<'1'||body[1]>'3')return false;
        seat=server.id=body[1]-'0';cursor=seat;state=Guest;panel=false;page=0;
        message="";info("Du bist P"+to_string(seat+1));return true;
    }
    if(state!=Guest)return false;
    if(body.size()==2+voice::samples&&body[0]=='V'){
        int id=(unsigned char)body.back();
        if(id>=4||id==seat)return false;
        voice::play(id,body.data()+1);return true;
    }
    if(!receiveView(body))return false;
    for(int i=1;i<4;i++)if(!connected(i))voice::players[i].reset();
    return true;
}
void poll(){
    if(host()){
        for(int i=0;i<4;i++){
            SOCKET s=accept(listener,nullptr,nullptr);if(s==INVALID_SOCKET)break;
            auto x=std::find_if(std::begin(peers),std::end(peers),[](auto& a){return !a.valid();});
            if(x==std::end(peers)||scene!=Lobby||!configureSocket(s))closeFd(s);else {x->assign(s);if(!x->attach(true))x->reset();}
        }
        for(auto& x:peers)if(x.valid()&&!x.read([&](const auto& b){return hostMessage(x,b);}))dropPeer(x);
    }else if(client()){
        if(state==Connecting){
            if(!server.tls){
            WSAPOLLFD fd{server.s,POLLWRNORM,0};
            int n=WSAPoll(&fd,1,0);
            if(n==0&&SDL_GetTicks()-server.heard<6500)return;
            int err=0,len=sizeof(err);
            if(n<1||!(fd.revents&POLLWRNORM)||getsockopt(server.s,SOL_SOCKET,SO_ERROR,(char*)&err,&len)||err||
               !server.attach(false)){
                leave("Host nicht erreichbar. Adresse und Port prüfen.");panel=true;return;
            }
            }
            int n=server.negotiate();
            if(n<0||SDL_GetTicks()-server.heard>59000){
                leave("TLS oder Hostidentität ungültig. Version und Einladung prüfen.");panel=true;return;
            }
            if(!n)return;
            if(!server.write("EPOST7-"+code)){leave("TLS-Verbindung beendet.");panel=true;return;}
            comparePin.clear();state=Joining;
        }
        if(!server.read(clientMessage)){
            leave(state==Guest?"Verbindung beendet.":"Code, Version oder freie Plätze prüfen.");panel=true;
        }
    }
}
void selectRole(int id){
    if(state==Guest&&scene==Lobby&&id>=0&&id<castSize){
        slot[seat]=id;server.write(string("C")+char(id));
    }
}
void advance(Keys* keys,Keys guestInput){
    static int sequence=0;
    static int held[4]{};
    for(int i=0;i<4;i++){
        bool visitor=client()&&i==seat;
        if((client()&&!visitor)||(!client()&&p[i].mode==remote))continue;
        Keys k=visitor?guestInput:keys[i];
        int what=council::select(k);
        if(council::eligible(i)){
            if(visitor)guestInput={};else keys[i]={};
            if(what&&held[i]!=what&&viewOptions.value[9]&&!panel){
                int id=++sequence;
                if(visitor){
                    Writer w;w.byte('B');w.number(desk::sheet.id);w.number(id);w.byte(what);
                    if(!server.write(w.data)){leave("Host getrennt.");panel=true;return;}
                }else council::accept(i,desk::sheet.id,id,what);
            }
        }
        held[i]=what;
    }
    if(client()){
        if(state==Guest){
            if(panel||scene!=Round||watching())guestInput={};
            if(!server.write(string("K")+char(pack(guestInput)))){leave("Host getrennt.");panel=true;}
        }
        return;
    }
    if(host())for(auto& x:peers)if(x.id>0){
        if(SDL_GetTicks()-x.lastControls>350||scene!=Round)x.keys={};
        keys[x.id]=x.keys;
        x.keys.hit=x.keys.jump=x.keys.special=false;
    }
    tick(keys);
    if(host()&&people()){
        uint64_t now=SDL_GetTicks();
        if(scene!=Round&&scene!=Replay&&now-lastUpdate<75)return;
        lastUpdate=now;
        auto packet=makeView();
        for(auto& x:peers)if(x.id>0&&x.output.empty()&&!x.write(packet))dropPeer(x);
    }
}
}
