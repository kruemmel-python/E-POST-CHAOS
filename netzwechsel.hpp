#pragma once
// Only the volunteer receives the recovery tickets of other participants. They
// are independent of credentials used by the current room and expire on use.
struct Standby {
    int seat=0,hidden=0,mask=0,left=0,right=1,challenge=0;
    bool running=false,big=false,enabled=false;
    string token,image,reclaim;bool published=false;
    Claim slots[endpointCount]{};
    modi::Bracket cup{};
    Options options{};
    int group[endpointCount]{},squad[4]{};
} backup,migrating;
Uint64 waitForGuests=0;
bool specialCup=false;
bool fingerprintOK(const string& s){return s.size()==64&&s.find_first_not_of("0123456789ABCDEF")==string::npos;}
void chooseStandby(){
    nextHost=-1;
    if(successorEnabled)for(int id=1;id<=9;id++)for(auto& x:peers)if(x.id==id&&!audience(id)&&fingerprintOK(x.backupPin)){
        if(successorCode.empty()){
            ULONG n=0;if(BCryptGenRandom(nullptr,(PUCHAR)&n,sizeof(n),BCRYPT_USE_SYSTEM_PREFERRED_RNG))continue;
            successorCode=to_string(10000000+(n%90000000));
        }
        nextHost=id;return;
    }
    successorCode.clear();
}
string successorInfo(Link& recipient){
    Writer w;w.byte('H');chooseStandby();
    if(nextHost>=1)for(auto& x:peers)if(x.id==nextHost){
        in_addr source{};source.s_addr=x.ip;
        char ip[INET_ADDRSTRLEN]{};
        if(!inet_ntop(AF_INET,&source,ip,sizeof(ip)))break;
        w.byte(nextHost);w.text(internet::v2?"KRVN":ip);w.text(x.backupPin);w.text(internet::v2?internet::roomCode:successorCode);
        w.data+=recipient.future;
        if(nextHost==recipient.id){
            if(internet::v2){w.text(internet::claim);w.byte(internet::net.listed);}
            w.byte(opt.lives);w.word(opt.seconds);w.byte(opt.difficulty);w.byte(opt.gravity);w.byte(opt.frequency);w.byte(opt.chaos);
            w.byte(clamp(run.shift.hidden,0,3));w.byte(run.shift.activeSeats&15);
            for(auto i:run.shift.seats)w.byte(clamp(i,0,3));
            w.word(clamp(run.target,0,65535));
            for(auto& peer:peers)if(peer.id>0&&peer.id!=nextHost&&peer.future.size()==16){
                w.byte(peer.id);w.data+=peer.future;w.byte(peer.channel);
            }
            w.byte(0);
        }
        return w.data;
    }
    w.byte(0);return w.data;
}
string ticketBytes(Reader& in){
    if(in.data.size()-in.off<16){in.ok=false;return {};}
    auto value=in.data.substr(in.off,16);in.off+=16;return value;
}
bool receiveSuccessor(const string& packet){
    Reader in{packet};in.byte();int id=in.byte(9);
    if(internet::active&&!internet::v2&&id)return false;
    if(!id){backup=Standby{};nextHost=-1;successorIP.clear();successorPin.clear();successorCode.clear();return in.done();}
    string ip=in.text(),pin=in.text(),key=in.text();
    if(audience(id)||!fingerprintOK(pin))return false;
    if(internet::v2){
        if(ip!="KRVN"||key!=internet::roomCode)return false;
    }else if(!validAddress(ip)||key.size()!=8||key.find_first_not_of("0123456789")!=string::npos)return false;
    Standby fresh{};
    fresh.token=ticketBytes(in);
    if(id==server.id){
        if(internet::v2){
            fresh.reclaim=in.text();fresh.published=in.byte(1);
            if(fresh.reclaim.size()!=43||fresh.reclaim.find_first_not_of("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz-_")!=string::npos)return false;
        }
        auto& o=fresh.options;
        o.lives=in.byte(9);o.seconds=in.word();o.difficulty=in.byte(14);o.gravity=in.byte(4);o.frequency=in.byte(4);o.chaos=in.byte(1);
        if(o.seconds>10800)return false;
        fresh.hidden=in.byte(3);fresh.mask=in.byte(15);fresh.left=in.byte(3);fresh.right=in.byte(3);
        fresh.challenge=in.word();
        for(int i=in.byte(endpointCount-1);i;i=in.byte(endpointCount-1)){
            auto& c=fresh.slots[i];
            if(i==id||!c.key.empty())return false;
            c.key=ticketBytes(in);c.path=in.byte(AudienceVoice);
        }
    }
    if(!in.done())return false;
    backup=std::move(fresh);nextHost=id;successorIP=ip;successorPin=pin;successorCode=key;return true;
}
bool queueTransfer(){
    if(state!=Guest||serverEnded||!successorEnabled||nextHost<1||successorIP.empty())return false;
    bool promote=nextHost==server.id;
    if(promote&&(!standby||successorPin!=standbyPin))return false;
    if(!promote&&successorIP.starts_with("127.")&&!address.starts_with("127."))return false;
    transfer={true,promote,viewer,successorIP,successorPin,successorCode,opt,extended(server.id)?fleetRole[playerIndex()]:slot[seat],0};
    migrating=backup;migrating.seat=nextHost;migrating.big=gross::active();migrating.enabled=large;
    migrating.running=migrating.big||scene==Round||scene==Pause;
    if(promote){
        migrating.cup=bracket;
        for(int i=0;i<endpointCount;i++)migrating.group[i]=badge[i].group;
        std::copy_n(assignedSquad,4,migrating.squad);
        if(migrating.running||large)migrating.image=large?largeView():makeView();
    }
    return true;
}
bool restoreMatch(const Standby& b){
    if(b.enabled){
        if(!receiveLarge(b.image))return false;
        hostIndex=indexOf(b.seat);
        for(int i=1;i<4;i++){slot[i]=fleetRole[i];mode[i]=3;}
        slot[0]=fleetRole[0];mode[0]=1;newMatchAt=SDL_GetTicks();
    }else{
        if(b.seat<1||b.seat>=4||!receiveView(b.image)||(scene!=Round&&scene!=Pause))return false;
        if(rule==Cup){
            if(!b.cup.size||b.cup.complete()||b.left==b.right)return false;
            modi::preview=true;specialCup=true;modi::demo.cup=b.cup;modi::demo.cup.stageId=stage;
        }
        hostDriver=b.seat;
        run.shift.activeSeats=b.mask;run.shift.seats[0]=b.left;run.shift.seats[1]=b.right;
        run.shift.hidden=b.hidden;run.target=b.challenge;
        opt.difficulty=b.options.difficulty;opt.lives=max(1,b.options.lives);opt.seconds=max(30,b.options.seconds);
        opt.gravity=b.options.gravity;opt.frequency=b.options.frequency;opt.chaos=b.options.chaos;
        cpuShow=false;
        for(int i=0;i<4;i++){
            int next=i==hostDriver?1:3;
            if(mode[i])mode[i]=next;
            if(p[i].mode)p[i].mode=next;
        }
    }
    std::copy_n(b.squad,4,assignedSquad);
    badge[0].group=b.group[b.seat];auto now=SDL_GetTicks();
    for(int i=1;i<endpointCount;i++)if(i!=b.seat&&!b.slots[i].key.empty()){
        auto& c=claims[i];c=b.slots[i];c.until=now+20000;c.mode=3;c.group=b.group[i];c.round=desk::sheet.id;
        c.role=audience(i)?0:i<4?slot[i]:fleetRole[indexOf(i)];
    }
    if(b.running){
        standInFor(0);
        for(int i=1;i<10;i++)if(i!=b.seat&&!b.slots[i].key.empty())standInFor(i);
        waitForGuests=now+3500;
    }
    return true;
}
void activateTransfer(){
    auto job=transfer;transfer={};auto saved=migrating;migrating=Standby{};
    bool recover=saved.running||saved.enabled;
    if(job.promote){
        if(internet::v2){
            loadAlias();internet::net.title=alias;internet::net.listed=saved.published;
            internet::net.game=job.rules.rule;internet::net.spectate=true;
            internet::claim=saved.reclaim;
        }
        if(!startHost(job.ip.starts_with("127."),job.pin,internet::v2)){
            if(transport::changeRoom)transport::changeRoom(0);
            message="Hostwechsel fehlgeschlagen. Port prüfen.";panel=true;return;
        }
        code=internet::v2?"KRVN":job.key;opt=job.rules;mode[0]=1;slot[0]=job.role;
        for(int i=1;i<4;i++)mode[i]=3;
        if(recover&&!restoreMatch(saved)){
            scene=Lobby;leave("Letzter Kampfstand ungültig. Raum geschlossen.");panel=true;return;
        }
        panel=!saved.running;message=saved.running?"Kampf wiederhergestellt. Auf Gäste warten …":"Hostwechsel erfolgreich. Schichtplan geöffnet.";info(message);
    }else{
        address=job.ip;expectedPin=job.pin;watchOnly=job.watch;code=job.key;
        restoreRole=job.watch||recover?-1:job.role;
        if(recover){resumeKey=saved.token;reconnects=1;}
        if(!join(recover,internet::v2)){restoreRole=-1;message="Ersatzhost nicht erreichbar.";panel=true;}
    }
}

void cleanupTransfer(bool preserve){
    if(specialCup){modi::preview=false;specialCup=false;}
    if(hostDriver){mode[0]=1;mode[hostDriver]=3;hostDriver=0;}
    waitForGuests=0;backup=Standby{};if(!preserve)migrating=Standby{};
}
