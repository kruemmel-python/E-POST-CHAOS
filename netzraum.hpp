#pragma once
// Included inside online. Discovery is passive. Only a host that opts in sends LAN adverts.
// Endpoints and optional local nicknames are the only fields persisted in the address book.
SOCKET beacon=INVALID_SOCKET,directory=INVALID_SOCKET;
constexpr int listingPort=47932;
struct Place {string address,label;int arena=0,rule=0,free=0;Uint64 until=0;string tag{};bool locked=false;};
constexpr int publicPort=47934;
Uint64 nextQuery=0;
int queryOffset=0;
vector<Place> found,saved;
Uint64 advertised=0;
int selected=0,member=1;
bool inBook=false;
bool validAddress(const string& ip){
    in_addr value{};
    return inet_pton(AF_INET,ip.c_str(),&value)==1&&value.s_addr!=INADDR_ANY&&value.s_addr!=INADDR_BROADCAST;
}
void loadBook(){
    if(saveFile.empty())return;
    saved.clear();
    auto file=saveFile.parent_path()/"Kontakte.txt";
    std::error_code ec;
    if(std::filesystem::file_size(file,ec)>4096||ec)return;
    std::ifstream in(file);
    string ip,name;
    while(saved.size()<20&&in>>ip>>std::quoted(name))
        if(validAddress(ip)&&validName(name))saved.push_back({ip,name});
}
bool saveContacts(){
    if(saveFile.empty())return true;
    auto file=saveFile.parent_path()/"Kontakte.txt",tmp=file;tmp+=".tmp";
    std::ofstream out(tmp);
    for(const auto& item:saved)out<<item.address<<' '<<std::quoted(item.label)<<'\n';
    out.close();
    return bool(out)&&MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
void bookmark(const string& ip,bool remove=false,bool rename=false){
    string target=ip;
    loadBook();
    if(!validAddress(target)){message="Zuerst eine IPv4-Adresse wählen";return;}
    auto it=std::find_if(saved.begin(),saved.end(),[&](const Place& e){return e.address==target;});
    if(remove){
        if(it==saved.end())return;
        saved.erase(it);selected=0;
    }else{
        if(it==saved.end()){
            if(saved.size()>=20){message="20 Favoriten gespeichert. Erst einen Eintrag entfernen.";return;}
            saved.push_back({target,"Favorit "+to_string(saved.size()+1)});it=saved.end()-1;
        }
        if(rename){
            char* text=SDL_GetClipboardText();
            string name=text?text:"";SDL_free(text);
            if(name.empty()||!validName(name)||name.starts_with("EPOST")||name.find('|')!=string::npos||
               (name.size()==8&&name.find_first_not_of("0123456789")==string::npos)){
                message="Kurzen Spitznamen in die Zwischenablage kopieren";return;
            }
            it->label=name;
        }
    }
    message=saveContacts()?(remove?"Eintrag entfernt":"Adresse gespeichert. Code und Einladung bleiben privat."):"Speichern fehlgeschlagen";
}
SOCKET udp(bool sendOnly,bool loopback=false){
    SOCKET s=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
    if(s==INVALID_SOCKET)return s;
    u_long on=1;int yes=1;
    sockaddr_in local{};local.sin_family=AF_INET;local.sin_port=htons(loopback?0:listingPort);local.sin_addr.s_addr=htonl(loopback?INADDR_LOOPBACK:INADDR_ANY);
    if(ioctlsocket(s,FIONBIO,&on)||
       setsockopt(s,SOL_SOCKET,sendOnly?SO_BROADCAST:SO_REUSEADDR,(char*)&yes,sizeof(yes))||
       (!sendOnly&&bind(s,(sockaddr*)&local,sizeof(local))))closeFd(s);
    return s;
}
void advertise(){
    closeFd(beacon);
    if(!listed)beacon=udp(true);
    listed=beacon!=INVALID_SOCKET;advertised=0;publishOutside=false;
    message=listed?"Im LAN gelistet. Beitritt ohne Code.":"Privat. Nur per Einladung oder Code.";
}
string announcement(){
    int available=0;for(int i=1;i<4;i++)available+=!mode[i]||mode[i]==3;
    string data="EPC9";data+=char(opt.rule);data+=char(opt.stage);data+=char(available);data+=shortCode;data+=char(!phrase.empty());
    return data;
}
bool announceTo(SOCKET source,ULONG ip,unsigned short targetPort){
    sockaddr_in target{};target.sin_family=AF_INET;target.sin_port=htons(targetPort);
    target.sin_addr.s_addr=htonl(ip);
    auto data=announcement();
    return sendto(source,data.data(),int(data.size()),0,(sockaddr*)&target,sizeof(target))==int(data.size());
}
void sendListing(){
    auto now=SDL_GetTicks();
    if(!listed||scene!=Lobby||now<advertised)return;
    advertised=now+1200;
    if(publishOutside&&validAddress(registry)){
        in_addr ip{};inet_pton(AF_INET,registry.c_str(),&ip);
        if(!announceTo(beacon,ntohl(ip.s_addr),publicPort))message="Vermittlung nicht erreichbar";
    }
    if(!announceTo(beacon,INADDR_BROADCAST,listingPort))
        message="LAN-Anzeige nicht möglich. Netzwerk prüfen.";
}
void directoryEntry(const string& ip,const char* packet,int count,Uint64 now,bool outside=false){
    if(count!=13||std::memcmp(packet,"EPC9",4)||!validAddress(ip))return;
    string tag(packet+7,5);
    if(tag.find_first_not_of("0123456789")!=string::npos||(unsigned char)packet[12]>1)return;
    int kind=(unsigned char)packet[4],map=(unsigned char)packet[5],open=(unsigned char)packet[6];
    if(kind>=RuleCount||map>=int(std::size(stages))||open>3)return;
    Place place{ip,string(outside?"Server   ":"LAN   ")+tag+(packet[12]?"   •   Passwort":""),map,kind,open,now+(outside?8500:4200),tag,packet[12]!=0};
    for(auto& q:found)if(q.address==ip){q=place;return;}
    if(found.size()<32)found.push_back(place);
}
void receiveListings(){
    if(pane!=Pane::Directory||directory==INVALID_SOCKET)return;
    Uint64 now=SDL_GetTicks();
    std::erase_if(found,[&](const Place& p){return p.until<=now;});
    if(!inBook&&now>=nextQuery&&validAddress(registry)){
        nextQuery=now+180;
        sockaddr_in dst{};dst.sin_family=AF_INET;dst.sin_port=htons(publicPort);
        inet_pton(AF_INET,registry.c_str(),&dst.sin_addr);
        char query[32]={'Q','9',char(queryOffset)};
        queryOffset=(queryOffset+1)%32;
        sendto(directory,query,sizeof(query),0,(sockaddr*)&dst,sizeof(dst));
    }
    for(int j=0;j<12;j++){
        sockaddr_in from{};int size=sizeof(from);
        char packet[48]{},ip[INET_ADDRSTRLEN]{};
        int n=recvfrom(directory,packet,sizeof(packet),0,(sockaddr*)&from,&size);
        if(n==SOCKET_ERROR)break;
        if(!inet_ntop(AF_INET,&from.sin_addr,ip,sizeof(ip)))continue;
        if(n==17&&registry==ip&&ntohs(from.sin_port)==publicPort){
            in_addr target{};std::memcpy(&target,packet,4);
            if(inet_ntop(AF_INET,&target,ip,sizeof(ip)))directoryEntry(ip,packet+4,n-4,now,true);
        }else directoryEntry(ip,packet,n,now);
    }
}
int observerCount(){
    if(!host())return viewers;
    int n=0;for(auto& x:peers)if(x.id>=4)n++;return n;
}
bool startAllowed(){
    if(!requireReady||solo(opt.rule))return true;
    for(auto& x:peers)if(x.player()&&!members.prepared[x.id]){
        panel=true;pane=Pane::Roster;message="P"+to_string(x.id+1)+" ist noch nicht bereit";return false;
    }
    return true;
}
void approveVote(){
    if(!host()||scene!=Lobby)return;
    int tally[arenaCount]{},best=0,pick=-1;
    for(int i=0;i<4;i++)if(connected(i)&&members.votes[i]>=0&&members.votes[i]<arenaCount)++tally[members.votes[i]];
    for(int i=0;i<arenaCount;i++){
        if(tally[i]>best){best=tally[i];pick=i;}
        else if(tally[i]==best)pick=-1;
    }
    if(!best||pick<0){message=best?"Gleichstand. Stimme ändern.":"Noch keine Stimmen";return;}
    opt.stage=pick;message="Gewählt  •  "+stages[pick];
}
string roster(){
    Writer w;w.byte('L');w.byte(listed);w.byte(requireReady);w.byte(observerCount());
    for(int i=0;i<4;i++){
        w.byte(members.prepared[i]);w.byte(members.votes[i]+1);w.word(members.rtt[i]);
    }
    return w.data;
}
bool receiveRoster(const string& packet){
    Reader in{packet};in.byte();int visible=in.byte(1),lock=in.byte(1),n=in.byte(2);Members temp;
    for(int i=0;i<4;i++){
        temp.prepared[i]=in.byte(1);temp.votes[i]=in.byte(arenaCount)-1;temp.rtt[i]=in.word();
    }
    if(!in.done())return false;
    members=temp;viewers=n;requireReady=lock;listed=visible;
    return true;
}
bool sessionAck(Link& x){
    x.session.resize(16);
    if(BCryptGenRandom(nullptr,(PUCHAR)x.session.data(),16,BCRYPT_USE_SYSTEM_PREFERRED_RNG)!=0)return false;
    return x.write("P"+to_string(x.id)+x.session);
}
bool admit(Link& x,const string& body){
    auto now=SDL_GetTicks();
    while(!denied.empty()&&now-denied.front()>30000)denied.pop_front();
    if(std::find(blocked.begin(),blocked.end(),x.ip)!=blocked.end())return false;
    if(body.size()==17&&body[0]=='R'){
        for(int i=4;i<6;i++)if(claims[i].until>now&&claims[i].key==body.substr(1)){
            x.id=i;claims[i]={};return sessionAck(x);
        }
        for(int i=1;i<4;i++){
            auto& c=claims[i];
            if(c.until<=now||c.key!=body.substr(1)||c.round!=desk::sheet.id||scene==Lobby||
               mode[i]!=3||p[i].mode!=3||slot[i]!=c.role)continue;
            x.id=i;x.oldMode=c.mode;x.channel=c.path;x.useTeam=c.path==TeamVoice;
            badge[i].group=c.group;c={};
            mode[i]=remote;p[i].mode=remote;
            if(playback>=0)finalFrame.actors[i].mode=remote;
            return sessionAck(x);
        }
        return false;
    }
    if(denied.size()>=5)return false;
    bool watch=body.starts_with("WATCH9-");
    if(!watch&&scene!=Lobby)return false;
    string suffix=phrase.empty()?"":"|"+phrase;
    if((!watch&&!body.starts_with("EPOST9-"))||(body.substr(7)!=code+suffix&&(!listed||body.substr(7)!="*"+suffix))){
        denied.push_back(now);return false;
    }
    if(watch){
        for(int i:{4,5}){
            bool taken=false;
            for(auto& peer:peers)taken|=peer.id==i;
            if(!taken&&claims[i].until<=now){claims[i]={};x.id=i;return sessionAck(x);}
        }
    }else for(int i=1;i<4;i++)if(mode[i]==0||mode[i]==3){
        x.oldMode=mode[i];x.id=i;mode[i]=remote;claims[i]={};
        info("Gast auf P"+to_string(i+1)+" verbunden");
        return sessionAck(x);
    }
    return false;
}
bool quality(Link& x){
    auto now=SDL_GetTicks();
    if(!x.player()||!x.output.empty())return true;
    if(now-x.lastPing>=1200){
        x.lastPing=now;x.pingSeq=x.pingSeq%255+1;x.awaiting=true;
        return x.write(string("Q")+char(x.pingSeq));
    }
    return true;
}
