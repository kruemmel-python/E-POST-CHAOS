#pragma once
#include <cstring>
#include "tls.hpp"
#include "krvn_adapter/session.hpp"
#include "netzbild.hpp"
#include "sprache.hpp"
#include "gross.hpp"
#include "netzrollback.hpp"
#include "sprachclips.hpp"
namespace online {
constexpr unsigned short port=47931;
constexpr size_t maxBody=16384;
enum Status {Off,Hosting,Connecting,Joining,Guest};
Status state=Off;
bool ready=false,panel=false;
int focus=0;
string address,code,message,localIPs;
string roomPin,expectedPin,comparePin;
bool verified=false;
bool viewer=false,watchOnly=false,publicJoin=false,listed=false,teamOnly=false,requireReady=false;
int viewers=0;
enum class Pane {Connection,Directory,Roster,Office,League};
Pane pane=Pane::Connection;
struct Members {
    bool prepared[4]{};
    int votes[4]{-1,-1,-1,-1};
    int rtt[endpointCount]{};
} members;
struct Claim {string key; Uint64 until=0; int round=0,mode=0,role=0,group=0,path=0;};
Claim claims[endpointCount];
string resumeKey;
bool modernAuthority=false;
int reconnects=0;
uint64_t retryAt=0;
vector<ULONG> blocked;
int chosenIP=0;
vector<string> addresses;
std::deque<Uint64> denied;
string invitation(bool relay=false){
    if((!relay&&addresses.empty())||roomPin.empty())return {};
    return "EPOST14|"+(relay?string("127.0.0.1"):addresses[chosenIP])+"|47931|"+code+"|"+roomPin;
}
bool parseInvite(string value){
    std::replace(value.begin(),value.end(),'|',' ');
    std::istringstream input(value);string v,ip,target,number,pin,tail;in_addr test{};
    if(!(input>>v>>ip>>target>>number>>pin)||input>>tail||v!="EPOST14"||target!="47931"||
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
bool watching();
void closeFd(SOCKET& s){if(s!=INVALID_SOCKET){closesocket(s);s=INVALID_SOCKET;}}
bool configureSocket(SOCKET s){
    u_long nonblocking=1;int yes=1;
    return s!=INVALID_SOCKET&&ioctlsocket(s,FIONBIO,&nonblocking)==0&&
        setsockopt(s,IPPROTO_TCP,TCP_NODELAY,(char*)&yes,sizeof(yes))==0;
}
Uint64 nextLink=0;
#include "krvn_adapter/voice.hpp"
struct Link {
    KrvnVoiceChannel speech;
    Uint64 instance=0;
    SOCKET s=INVALID_SOCKET;
    int id=-1,oldMode=0;
    bool player()const{return id>0&&id<4;}
    bool useTeam=false,combat=false;
    string session,future;
    ULONG ip=0;
    Uint64 lastPing=0,lastRoster=0;
    int pingSeq=0;
    bool awaiting=false;
    uint64_t heard=0,lastControls=0,voiceWindow=0;
    int voiceCount=0;
    Uint64 lastActivity=0,sent=0,received=0;
    string backupPin;
    int channel=0;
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
    unsigned latest=1;
    uint32_t peerId=0;
    bool valid()const{return s!=INVALID_SOCKET||peerId;}
    bool useStream(uint32_t peer,bool serving){
        reset();instance=++nextLink;peerId=peer;ip=peer;heard=SDL_GetTicks();
        if(!peer||!transport::makeStream)return false;
        tls=transport::makeStream(&peerId,internet::readStream,internet::writeStream,serving,serving?nullptr:expectedPin.c_str());
        return tls!=nullptr;
    }
    void reset(){if(tls)transport::releaseLink(tls);if(peerId)internet::net.disconnect(peerId);closeFd(s);*this=Link{};}
    void assign(SOCKET fd){reset();instance=++nextLink;s=fd;heard=SDL_GetTicks();}
    bool sendPending(){
        if(output.empty())return true;
        if(!secure)return false;
        if(!writing)writing=int(output.size());
        peakQueue=max(peakQueue,output.size());
        int n=transport::push(tls,output.data(),writing);
        if(n<0)return false;
        if(n){sent+=n;output.erase(0,n);writing=0;}
        return true;
    }
    bool write(const string& body){
        if(!secure||body.empty()||body.size()>maxBody||output.size()>32768)return false;
        output+=char(body.size()&255);output+=char(body.size()>>8);output+=body;
        return sendPending();
    }
    bool speak(const string& body){
        if(speech.enabled){
            if(!speech.tcp)return speech.sendFrame(peerId,tls,body);
            if(!output.empty())return false;
            string stamped(5,'v');
            speech.put(reinterpret_cast<unsigned char*>(stamped.data()+1),SDL_GetTicks(),4);
            return write(stamped+body);
        }
        return output.empty()&&write(body);
    }
    bool supportsVoice(){
        if(!peerId||!transport::voicePacket)return false;
        auto path=internet::net.stats(peerId).path;
        speech.tcp=path=="tcp";return speech.tcp||path=="direct"||path=="relay";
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
            received+=n;input.append(buffer,n);
            while(input.size()>=2){
                size_t len=(unsigned char)input[0]+256u*(unsigned char)input[1];
                if(len==0||len>maxBody)return false;
                if(input.size()<len+2)break;
                if(speech.enabled&&speech.tcp&&input[2]=='v'){
                    if(len!=size_t(5+voice::samples+(host()?1:2))||input[7]!='V')return false;
                    auto stamp=speech.get(reinterpret_cast<unsigned char*>(input.data()+3),4);
                    if(!speech.late(SDL_GetTicks(),stamp)&&!receive(input.substr(7,len-5)))return false;
                }else if(!receive(input.substr(2,len)))return false;
                heard=SDL_GetTicks();input.erase(0,len+2);
            }
        }
        if(!speech.pump(peerId,tls,host(),receive))return false;
        return SDL_GetTicks()-heard<(id<0?6500u:10000u)&&sendPending();
    }
};
Link peers[endpointCount],server;
int people(){int n=0;for(auto& x:peers)if(x.id>0)n++;return n;}
bool inRoom(){return host()||state==Guest;}
bool audience(int i){return i==4||i==5||(i>=10&&i<endpointCount);}
bool extended(int i){return i>=6&&i<=9;}
int gallery(int pos){return pos<2?pos+4:pos+8;}
int galleryIndex(int id){return id<6?id-4:id-8;}
int wireId(int index){return index>=4?index+2:index;}
int indexOf(int id){return id>=6?id-2:id;}
int myVoiceId(){return host()?0:viewer||server.id>=6?server.id:seat;}
bool connected(int i){return inRoom()&&i>=0&&i<4&&(i==0||mode[i]==remote);}
namespace tv { bool running=false; }
#include "netzteam.hpp"
#include "netzrunde.hpp"
#include "netzraum.hpp"
#include "weltrang.hpp"
#include "netztv.hpp"
void broadcastAudio(int from,const string& body){
    // Only the host assigns a sender. No echo and no backlog behind game traffic.
    string packet=body+char(from);
    for(auto& peer:peers)if(peer.id>0&&peer.id!=from&&audible(from,peer.id)){
        if(!peer.speak(packet))peer.audioLost++;
    }
}
void sendAudio(const string& body){
    if(settings::visible||!radioClip.empty()||!canTalk())return;
    if(host())broadcastAudio(0,body);
    else if(state==Guest){if(!server.speak(body))server.audioLost++;}
}
void standInFor(int id){
    if(!internet::v2||!talent::standIn||audience(id)||id<0||id>=10)return;
    int i=indexOf(id);
    if(gross::active()){
        auto traits=talent::standIn(gross::state.seats[i].k);
        gross::standInGuard[i]=clamp(int(9*(traits.caution-traits.initiative)),-9,9);
    }else if(i<4&&(scene==Round||scene==Pause)){
        talent::reserve[i]={p[i].k,desk::sheet.id,talent::standIn(p[i].k)};
        rollback::valid=0;
    }
}
void dropPeer(Link& x){
    if(x.id>0){
        int i=x.id;
        tv::forget(i);
        standInFor(i);
        if(!x.session.empty()&&(scene!=Lobby||i>=4||large||internet::v2))
            claims[i]={x.session,SDL_GetTicks()+20000,desk::sheet.id,x.oldMode,i<4?slot[i]:extended(i)?fleetRole[indexOf(i)]:0,badge[i].group,x.channel};
        if(x.player()&&badge[i].afk&&mode[i]==remote&&p[i].mode==3)p[i].mode=remote;
        if(nextHost==i)successorCode.clear();
        if(int place=worldSlot(i);place>=0){positions[place]={};worldReceived[place]=0;}
        badge[i]={};members.rtt[i]=0;voice::players[i].reset();
    }
    if(x.player()){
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
void cleanupTransfer(bool);
void leave(string reason="",bool preserve=false){
    tv::stop();
    rememberQuality();cleanupTransfer(preserve);clearClip();
    if(host())for(auto& peer:peers)if(peer.id>0)peer.write("!");
    if(!preserve){
        transfer={};restoreRole=-1;
        if(transport::changeRoom)transport::changeRoom(0);
    }
    if(state==Guest&&server.valid()&&server.secure)server.write("X");
    voice::reset();
    if(client()){
        opt=localOptions;std::copy_n(localModes,4,mode);std::copy_n(localSlots,4,slot);
        scene=Lobby;page=0;cursor=0;playback=-1;autoNext=0;help=false;cpuShow=false;
        film.clear();fx.clear();shots.clear();
    }
    closeFd(listener);server.reset();for(auto& x:peers)dropPeer(x);
    for(auto& bot:talent::reserve)bot={};
    std::fill_n(gross::standInGuard,8,0);
    internet::end(preserve);
    if(transport::endRoom)transport::endRoom();
    clearOffice();resetSession();
    roomPin.clear();expectedPin.clear();comparePin.clear();verified=false;addresses.clear();chosenIP=0;denied.clear();
    closeFd(beacon);closeFd(directory);listed=false;publicJoin=false;watchOnly=viewer=false;
    teamOnly=requireReady=false;viewers=0;members={};blocked.clear();resumeKey.clear();
    reconnects=0;retryAt=0;pane=Pane::Connection;
    for(auto& c:claims)c={};
    combatAuthority=modernAuthority=false;state=Off;seat=-1;code.clear();message=reason;focus=0;lastUpdate=0;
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
bool startHost(bool loopback=false,string promotedPin="",bool virtualRoom=false){
    if(state!=Off||scene!=Lobby||!init())return false;
    if(!virtualRoom){
    sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(port);
    a.sin_addr.s_addr=htonl(loopback?INADDR_LOOPBACK:INADDR_ANY);
    listener=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    int yes=1;
    if(!configureSocket(listener)||setsockopt(listener,SOL_SOCKET,SO_EXCLUSIVEADDRUSE,(char*)&yes,sizeof(yes))||
       bind(listener,(sockaddr*)&a,sizeof(a))||listen(listener,32)){
        closeFd(listener);message="TCP 47931 nicht verfügbar. Läuft schon ein Host?";return false;
    }
    }
    ULONG r=0;
    if(BCryptGenRandom(nullptr,(PUCHAR)&r,sizeof(r),BCRYPT_USE_SYSTEM_PREFERRED_RNG)!=0){
        closeFd(listener);message="Raumcode konnte nicht erzeugt werden.";return false;
    }
    char digest[65]{};
    if(!transport::load()||!(promotedPin.empty()?transport::newRoom(1,digest):transport::changeRoom(1))){closeFd(listener);message="TLS fehlt oder Zertifikat konnte nicht erstellt werden.";return false;}
    roomPin=promotedPin.empty()?string(digest):promotedPin;addresses.clear();chosenIP=0;if(loopback)addresses.push_back("127.0.0.1");
    members={};members.prepared[0]=true;loadAlias();badge[0].name=alias;
    ULONG publicNumber=0;
    if(BCryptGenRandom(nullptr,(PUCHAR)&publicNumber,sizeof(publicNumber),BCRYPT_USE_SYSTEM_PREFERRED_RNG)){
        closeFd(listener);message="Kurzcode fehlt";return false;
    }
    shortCode=to_string(10000+publicNumber%90000);
    if(virtualRoom){
        if(!transport::makeStream||!internet::begin(true,roomPin,phrase)){
            leave("KRVN nicht verfügbar. Broker und Zertifikat prüfen.");return false;
        }
        code="KRVN";combatAuthority=true;state=Hosting;successorEnabled=internet::v2;
        closeFd(directory);listed=publicJoin=publishOutside=false;
        message="Verbindung wird aufgebaut …";return true;
    }
    code=to_string(10000000+(r%90000000));combatAuthority=true;state=Hosting;localIPs=loopback?"127.0.0.1":interfaces();
    message="Raum geöffnet. Teile IPv4 und Code mit deinen Gästen.";return true;
}
bool join(bool again=false,bool virtualRoom=false){
    if(state!=Off||scene!=Lobby||!init())return false;
    sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(port);
    if(virtualRoom){
        if(internet::v2){
            if(!internet::shortValid(internet::roomCode)||internet::broker.empty())return false;
            address=internet::broker;code="KRVN";publicJoin=false;
        }else{
        auto parsed=internet::net.parse(internet::ticket);
        if(parsed.pin.size()!=64||parsed.app!="EPOST14")return false;
        expectedPin=parsed.pin;
        for(auto& c:expectedPin)if(c>='a'&&c<='f')c-=32;
        address=parsed.broker;code="KRVN";publicJoin=false;
        }
    }else if(inet_pton(AF_INET,address.c_str(),&a.sin_addr)!=1||(!publicJoin&&(code.size()!=8||code.find_first_not_of("0123456789")!=string::npos))){
        message="IPv4 und achtstelligen Raumcode prüfen.";return false;
    }
    if(!transport::load()||!transport::newRoom(0,nullptr)){message="TLS konnte nicht gestartet werden.";return false;}
    if(!again){resumeKey.clear();reconnects=0;}
    closeFd(directory);pane=Pane::Connection;
    comparePin.clear();verified=false;
    localOptions=opt;std::copy_n(mode,4,localModes);std::copy_n(slot,4,localSlots);
    if(virtualRoom){
        if(!transport::makeStream||!internet::begin(false,expectedPin,phrase)){
            leave("KRVN nicht verfügbar. Broker und Zertifikat prüfen.",again);return false;
        }
        server.heard=SDL_GetTicks();state=Connecting;message="Verbindung wird aufgebaut …";return true;
    }
    server.assign(socket(AF_INET,SOCK_STREAM,IPPROTO_TCP));
    if(!configureSocket(server.s)||(connect(server.s,(sockaddr*)&a,sizeof(a))&&WSAGetLastError()!=WSAEWOULDBLOCK)){
        server.reset();message="Keine Verbindung zum Host.";return false;
    }
    state=Connecting;message="Verbinde mit "+address+" …";return true;
}
#include "netzwechsel.hpp"
bool hostMessage(Link& x,const string& body){
    if(x.id<0)return admit(x,body);
    if(body.empty())return false;
    if(body=="KRVN-VOICE-1"&&x.supportsVoice()&&!x.speech.enabled){
        x.speech.enabled=true;return x.write(body);
    }
    if(body[0]=='Z')return worldPacket(x,body);
    if(body=="X"){x.session.clear();return false;}
    if(body.size()>1&&body[0]=='U'){
        auto nick=body.substr(1);if(!publicName(nick))return false;
        badge[x.id].name=nick;return true;
    }
    if(body.size()==2&&body[0]=='T'){
        int route=(unsigned char)body[1];
        if((route>AudienceVoice&&route!=WhisperVoice)||(!audience(x.id)&&route==AudienceVoice)||(audience(x.id)&&route!=RoomVoice&&route!=AudienceVoice))return false;
        x.channel=route;x.useTeam=route==TeamVoice;return true;
    }
    if(!audience(x.id)&&!body.empty()&&body[0]=='Y'){
        if(internet::active&&!internet::v2)return false;
        auto pin=body.substr(1);
        if(!pin.empty()&&!fingerprintOK(pin))return false;
        x.backupPin=pin;return true;
    }
    if(body.size()==1+voice::samples&&body[0]=='V'){
        auto now=SDL_GetTicks();
        if(now-x.voiceWindow>=1000){x.voiceWindow=now;x.voiceCount=0;}
        if(++x.voiceCount<=60){
            broadcastAudio(x.id,body);
            if(audible(x.id,0))listenTo(x.id,body.data()+1);
        }
        return true;
    }
    if(audience(x.id))return body=="W"||tv::request(x.id,body);
    if(body.size()==2){
        int value=(unsigned char)body[1];
        if(body[0]=='q'&&value==8&&x.combat){
            x.keys={};x.latest=1;
            if(gross::active())gross::cancel(indexOf(x.id));
            else if(x.player()){edge::cancel(x.id);rollback::valid=0;}
            return true;
        }
        if(body[0]=='Q'){
            if(!value){x.combat=true;return x.write(body);}
            if(value==x.pingSeq&&x.awaiting){notePing(x.id,int(clamp<Uint64>(SDL_GetTicks()-x.lastPing,1,65535)));x.awaiting=false;}
            return true;
        }
        if(x.id>=6&&(body[0]=='A'||body[0]=='M'))return true;
        if(body[0]=='A'&&value<=1){if(scene==Lobby)members.prepared[x.id]=value;return true;}
        if(body[0]=='M'&&value<=arenaCount){if(scene==Lobby)members.votes[x.id]=value-1;return true;}
    }
    if(x.player()&&body.size()==10&&body[0]=='B'){
        Reader msg{body};msg.byte();int round=msg.number(),id=msg.number(),what=msg.byte(7,1);
        if(!msg.done()||round<=0||id<=0)return false;
        if(p[x.id].mode==remote)council::accept(x.id,round,id,what);
        return true;
    }
    bool stamped=(body.size()==4||body.size()==8)&&body[0]=='K';
    if(body.size()!=2&&!stamped)return false;
    unsigned arg=(unsigned char)body[1];
    if(body[0]=='C'&&arg<castSize){
        if(scene==Lobby&&!gross::active()){
            if(x.player()){slot[x.id]=arg;members.prepared[x.id]=false;}
            else if(large)fleetRole[indexOf(x.id)]=arg;
        }
        return true;
    }
    if(body[0]!='K'||arg>127||(arg&3)==3)return false;
    x.lastControls=SDL_GetTicks();
    Keys k=unpack(arg);x.latest=arg;
    if(stamped){
        int target=(unsigned char)body[2]+256*(unsigned char)body[3];
        bool corrected=false;
        if(body.size()==4){
            if(!gross::active())return true;
            corrected=gross::rewindAction(indexOf(x.id),target,k);
        }else{
            Reader r{body};r.off=4;int round=r.number();
            if(gross::active()||!x.player()||round!=desk::sheet.id)return true;
            corrected=rollback::change(x.id,target,round,k);
            if(corrected&&x.peerId)++internet::corrections;
        }
        if(corrected){
            k.jump=k.hit=k.special=false;x.lastActivity=x.lastControls;
        }
    }
    if(gross::active()){
        if(gross::pulse(k)||!gross::pulse(x.keys))x.keys=k;
    }else if(x.player()&&scene==Round&&(p[x.id].mode==remote||badge[x.id].afk)){
        k.hit|=x.keys.hit;k.jump|=x.keys.jump;k.special|=x.keys.special;x.keys=k;
    }else x.keys={};
    return true;
}
bool clientMessage(const string& body){
    if(state==Joining){
        if(body.size()!=18||body[0]!='P'||body[1]<'0'||body[1]>='0'+endpointCount)return false;
        server.id=body[1]-'0';viewer=audience(server.id);seat=server.player()?server.id:0;
        resumeKey=body.substr(2);reconnects=0;retryAt=0;cursor=seat;state=Guest;panel=false;page=0;
        transfer={};migrating=Standby{};if(transport::changeRoom)transport::changeRoom(0);
        if(server.supportsVoice()&&!server.write("KRVN-VOICE-1"))return false;
        loadAlias();if(!server.write("U"+alias))return false;
        modernAuthority=false;
        // Quality probes use 1..255. A new player requests capability 0 once.
        // Legacy authorities ignore this reserved pong and never echo it.
        if(!viewer&&!server.write(string("Q\0",2)))return false;
        if(restoreRole>=0&&!viewer&&!server.write(string("C")+char(restoreRole)))return false;
        restoreRole=-1;
        if(channel!=RoomVoice&&!server.write(string("T")+char(channel)))return false;
        message="";info(viewer?"Zuschauerplatz":"Du bist P"+to_string(playerIndex()+1));return true;
    }
    if(state!=Guest)return false;
    if(body=="KRVN-VOICE-1"&&server.supportsVoice()&&!server.speech.enabled){
        server.speech.enabled=true;return true;
    }
    if(body=="!"){serverEnded=true;return false;}
    if(body.empty())return false;
    if(body[0]=='t')return viewer&&tv::receive(body);
    if(body[0]=='D')return receiveDetails(body);
    if(body[0]=='J')return receiveLarge(body);
    if(body[0]=='Z')return receiveWorld(body);
    if(body[0]=='O'){if(!receiveTable(body))return false;world::record();return true;}
    if(body.size()==2&&body[0]=='i'&&rankedServer&&(body[1]=='0'||body[1]=='1')){
        message=body[1]=='1'?"Saisonprofil aktiv. Privaten Code aufbewahren.":"Saisoncode bereits belegt oder ungültig.";return true;
    }
    if(body[0]=='H')return receiveSuccessor(body);
    if(body.size()==2&&body[0]=='F'&&(unsigned char)body[1]<4){
        announcementRadio((unsigned char)body[1]);return true;
    }
    if(body.size()==2&&body[0]=='Q'){
        if(!body[1]&&!viewer){modernAuthority=true;return true;}
        return !viewer&&server.write(body);
    }
    if(!body.empty()&&body[0]=='L')return receiveRoster(body);
    if(body.size()==2+voice::samples&&body[0]=='V'){
        int id=(unsigned char)body.back();
        if(id>=endpointCount||id==myVoiceId()||(viewer!=audience(id)&&!(viewer&&tv::running&&id==0)))return false;
        if(!viewer||audienceOn())listenTo(id,body.data()+1);
        return true;
    }
    if(!receiveView(body))return false;
    for(int i=1;i<4;i++)if(!connected(i)&&!large)voice::players[i].reset();
    return true;
}
// Reconnect only with a pinned host and an opaque credential issued over this room's TLS session.
void lostLink(){
    bool retry=state==Guest||reconnects>0;
    string credential=resumeKey,identity=expectedPin,privateCode=code;
    string savedPassword=internet::active?phrase:string{};
    bool open=publicJoin,restricted=teamOnly,wasViewer=viewer||watchOnly;
    int count=reconnects,path=channel;
    if(state==Guest&&(!internet::active||internet::v2))queueTransfer();
    bool switchable=transfer.pending&&!serverEnded;
    int attempts=switchable?2:5;
    retry=retry&&!serverEnded&&count<attempts&&identity.size()==64&&credential.size()==16&&
          (scene!=Lobby||large||count>0||switchable||wasViewer||internet::v2);
    server.reset();
    leave(state==Guest?"Verbindung beendet.":"Code, Version oder freie Plätze prüfen.",retry||switchable);panel=true;
    if(retry){
        if(internet::v2||!internet::ticket.empty())phrase=savedPassword;
        resumeKey=credential;expectedPin=identity;code=privateCode;publicJoin=open;teamOnly=restricted;
        channel=path;watchOnly=wasViewer;
        reconnects=count+1;
        Uint64 backoff=350*reconnects;
        if(internet::v2||!internet::ticket.empty()){
            ULONG noise=0;
            BCryptGenRandom(nullptr,(PUCHAR)&noise,sizeof noise,BCRYPT_USE_SYSTEM_PREFERRED_RNG);
            backoff=(250u<<count)+noise%251;
        }
        retryAt=SDL_GetTicks()+backoff;
        message="Verbindung unterbrochen. Neuer Versuch "+to_string(reconnects)+" / "+to_string(attempts)+"    •    Esc abbrechen";
    }else if(switchable){
        if(internet::v2)phrase=savedPassword;
        transfer.due=SDL_GetTicks()+(transfer.promote?200:1800);
        message="Host ausgefallen. Ersatzhost wird vorbereitet. Esc bricht ab.";
    }
}
void poll(){
    voice::subtitles::track.pump();
    if(!radioClip.empty()){
        if(!host()||!voice::enabled||settings::visible||channel!=RadioVoice)radioClip.clear();
        else if(SDL_GetTicks()>=radioNext){
            radioNext=SDL_GetTicks()+20;broadcastAudio(0,voice::encode(radioClip[radioFrame++]));
            if(radioFrame==radioClip.size())radioClip.clear();
        }
    }
    if(transfer.due){if(SDL_GetTicks()>=transfer.due)activateTransfer();return;}
    if(retryAt){
        if(SDL_GetTicks()<retryAt)return;
        retryAt=0;
        if(!join(true,internet::v2||!internet::ticket.empty())){lostLink();return;}
    }
    if(internet::active){
        for(int i=0;i<64;i++){
            auto event=internet::net.poll();
            if(event.type==krvn::NONE)break;
            if(event.type==krvn::READY){
                if(internet::v2){
                    auto inv=internet::net.parse(internet::net.invite());
                    for(auto& c:inv.pin)if(c>='a'&&c<='f')c-=32;
                    if(!fingerprintOK(inv.pin)||!internet::shortValid(inv.code)||inv.app!="EPOST14"||
                        (host()?inv.pin!=roomPin:(inv.code!=internet::roomCode||(!expectedPin.empty()&&inv.pin!=expectedPin)))){
                        if(reconnects)lostLink();else leave("TLS oder Hostidentität ungültig. Version und Einladung prüfen.");
                        panel=true;return;
                    }
                    if(host())internet::claim=internet::net.migrationKey();
                    else expectedPin=inv.pin;
                    internet::roomCode=inv.code;
                }
                internet::ready=true;
            }
            if(event.type==krvn::CONNECTED&&event.peer){
                if(host()){
                    auto x=std::find_if(std::begin(peers),std::end(peers),[](auto& a){return !a.valid();});
                    if(x==std::end(peers))internet::net.disconnect(event.peer);
                    else if(!x->useStream(event.peer,true))x->reset();
                }else if(state==Connecting&&!server.valid()){
                    if(!server.useStream(event.peer,false)){leave("TLS konnte nicht gestartet werden.");panel=true;return;}
                }else internet::net.disconnect(event.peer);
            }
            if(event.type==krvn::CLOSED||(event.type==krvn::ERROR_EVENT&&event.peer&&host())){
                if(host()){
                    for(auto& x:peers)if(event.peer&&x.peerId==event.peer)dropPeer(x);
                }else if(event.peer==server.peerId){lostLink();return;}
            }
            if(event.type==krvn::STOPPED||(event.type==krvn::ERROR_EVENT&&(!event.peer||!host()))){
                if(client()&&(state==Guest||reconnects))lostLink();
                else{leave("KRVN nicht verfügbar. Broker und Zertifikat prüfen.");panel=true;}
                return;
            }
        }
        if((!internet::ready||(state==Connecting&&!server.valid()))&&SDL_GetTicks()-internet::since>20000){
            if(reconnects)lostLink();else leave("Host nicht erreichbar. Adresse und Port prüfen.");panel=true;return;
        }
        if(!internet::ready||(state==Connecting&&!server.valid()))return;
    }else receiveListings();
    if(host()){
        if(internet::v2&&internet::net.listed){
            // Publish playing availability, independently of remaining spectator places.
            static int announced=-1;
            static Uint64 sent=0;
            bool free=false;
            auto now=SDL_GetTicks();
            if(!tv::running&&((scene==Lobby&&!gross::active())||(lateEntry&&(gross::active()||
               (scene==Round&&!solo(opt.rule)&&opt.rule!=Cup))))){
                for(int j=1;j<(large?8:4);j++){
                    int id=wireId(j);
                    if(claims[id].until>now||j==hostIndex||(!large&&mode[j]!=0&&mode[j]!=3))continue;
                    if(gross::active()&&(!gross::state.seats[j].hp||gross::winnerMask()))continue;
                    if(!large&&scene!=Lobby&&(p[j].mode!=3||!p[j].hp))continue;
                    if(std::none_of(std::begin(peers),std::end(peers),[&](auto& x){return x.id==id;})){free=true;break;}
                }
            }
            int change=int(opt.rule)*2+int(!free);
            if((announced!=change||sent<internet::since)&&now-sent>=500&&internet::net.update(opt.rule,!free)){
                sent=now;announced=change;
            }
        }
        sendListing();syncWorld();
        if(scene==Lobby&&!large){if(!internet::v2)for(int i=1;i<4;i++)claims[i]={};}
        else for(int i=1;i<4;i++)members.prepared[i]=false;
        for(int i=0;!internet::active&&i<12;i++){
            sockaddr_in source{};int length=sizeof(source);
            SOCKET s=accept(listener,(sockaddr*)&source,&length);if(s==INVALID_SOCKET)break;
            auto x=std::find_if(std::begin(peers),std::end(peers),[](auto& a){return !a.valid();});
            if(x==std::end(peers)||!configureSocket(s))closeFd(s);
            else {x->assign(s);x->ip=source.sin_addr.s_addr;if(!x->attach(true))x->reset();}
        }
        for(auto& x:peers)if(x.valid()){
            if(!x.read([&](const auto& b){return hostMessage(x,b);})||!quality(x)){dropPeer(x);continue;}
            if(x.id>0&&x.output.empty()&&SDL_GetTicks()-x.lastRoster>=350){
                x.lastRoster=SDL_GetTicks();if(!x.write(roster())||!x.write(details())||!x.write(successorInfo(x))||(large&&!gross::active()&&!x.write(largeView())))dropPeer(x);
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
                if(reconnects&&transfer.pending){lostLink();return;}
                leave("TLS oder Hostidentität ungültig. Version und Einladung prüfen.");panel=true;return;
            }
            if(!n)return;
            if(verified&&!comparePin.empty())expectedPin=comparePin;
            const string credentials=reconnects?"R"+resumeKey:string(watchOnly?"WATCH14-":"EPOST14-")+(publicJoin?"*":code)+(phrase.empty()?"":"|"+phrase);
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
        if(server.player())slot[seat]=id;
        server.write(string("C")+char(id));
    }
}
void cancelRemoteInput(){
    if(state==Guest&&modernAuthority&&!viewer&&!server.write(string("q")+char(8)))lostLink();
}
void advance(Keys* keys,Keys guestInput){
    static bool wasPanel=false;
    if(panel&&!wasPanel)cancelRemoteInput();
    wasPanel=panel;
    if(host()&&waitForGuests&&SDL_GetTicks()<waitForGuests){
        if(gross::active())sendFleet();
        else for(auto& peer:peers)if(peer.id>0&&peer.output.empty())peer.write(makeView(peer.id,peer.combat));
        return;
    }
    if(host()&&scene==Lobby&&hostDriver){
        mode[0]=1;mode[hostDriver]=3;hostDriver=0;
        if(specialCup){modi::preview=false;specialCup=false;}
    }
    if(gross::active()&&host()){runLarge(guestInput);return;}
    if(state==Guest&&(gross::active()||extended(server.id))){
        if(panel||!gross::active())guestInput={};
        string input=viewer?"W":string("K")+char(pack(guestInput));
        static unsigned lastMass=1;
        if(!viewer&&gross::active()&&pack(guestInput)!=lastMass){
            int target=gross::state.clock+1;
            input+=char(target&255);input+=char(target>>8);
        }
        lastMass=pack(guestInput);
        if(!server.write(input))lostLink();
        return;
    }
    if(host()&&hostDriver&&scene!=Lobby){keys[hostDriver]=guestInput;keys[0]={};}
    if(host()&&large)syncFleet();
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
            Writer packet;packet.byte(viewer?'W':'K');
            static unsigned last=1;
            if(!viewer){
                unsigned bits=pack(guestInput);packet.byte(bits);
                if(last!=bits&&rollback::supported()&&frame<65535){
                    packet.word(frame+1);packet.number(desk::sheet.id);
                }
                last=bits;
            }
            if(!server.write(packet.data))lostLink();
        }
        return;
    }
    if(host()&&panel){
        std::fill_n(keys,4,Keys{});
        for(int i=0;i<4;i++)if(mode[i]!=remote)edge::cancel(i);
    }
    if(host())for(int i=0;i<4;i++)if(mode[i]!=remote){
        bool activePlayer=mode[i]&&mode[i]!=3&&!cpuShow&&(p[i].mode==mode[i]||badge[i].afk);
        inactivity(i,keys[i],localActivity[i],activePlayer);
    }
    if(host())for(auto& x:peers)if(x.player()){
        if(SDL_GetTicks()-x.lastControls>250+inputGrace(x.id)||scene!=Round)x.keys={};
        inactivity(x.id,x.keys,x.lastActivity,p[x.id].mode==remote||badge[x.id].afk);
        auto& f=p[x.id];
        keys[x.id]=bridgeHold(x.keys,SDL_GetTicks()-x.lastControls<inputGrace(x.id)?x.latest:1,f.held,f.grip);
        x.keys.hit=x.keys.jump=x.keys.special=false;
    }
    if(host()&&people())rollback::step(keys);else tick(keys);
    if(host()&&people()){
        tv::sync();
        uint64_t now=SDL_GetTicks();
        if(scene!=Round&&scene!=Replay&&now-lastUpdate<75)return;
        lastUpdate=now;
        bool hidden=scene!=Lobby&&modi::hiddenRole(rule);
        string packet=hidden?string{}:makeView();
        for(auto& x:peers)if(x.id>0&&x.output.empty()){
            if(hidden||x.combat){
                if(!x.write(makeView(x.id,x.combat)))dropPeer(x);
            }else if(!x.write(packet))dropPeer(x);
        }
    }
}
}
