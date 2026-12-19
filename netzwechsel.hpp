#pragma once
// The current host attests an opt-in successor's ephemeral certificate through
// each participant's existing TLS session. The private key never leaves its PC.
bool fingerprintOK(const string& s){return s.size()==64&&s.find_first_not_of("0123456789ABCDEF")==string::npos;}
string successorInfo(){
    Writer w;w.byte('H');nextHost=-1;
    if(successorEnabled)for(int id=1;id<=3;id++)for(auto& x:peers)if(x.id==id&&fingerprintOK(x.backupPin)){
        if(successorCode.empty()){
            ULONG n=0;if(BCryptGenRandom(nullptr,(PUCHAR)&n,sizeof(n),BCRYPT_USE_SYSTEM_PREFERRED_RNG))continue;
            successorCode=to_string(10000000+(n%90000000));
        }
        in_addr address{};address.s_addr=x.ip;
        char ip[INET_ADDRSTRLEN]{};
        if(!inet_ntop(AF_INET,&address,ip,sizeof(ip)))continue;
        nextHost=id;w.byte(id);w.text(ip);w.text(x.backupPin);w.text(successorCode);return w.data;
    }
    successorCode.clear();w.byte(0);return w.data;
}
bool receiveSuccessor(const string& packet){
    Reader in{packet};in.byte();int id=in.byte(3);
    if(!id){nextHost=-1;successorIP.clear();successorPin.clear();successorCode.clear();return in.done();}
    string ip=in.text(),pin=in.text(),key=in.text();
    if(!in.done()||!validAddress(ip)||!fingerprintOK(pin)||key.size()!=8||key.find_first_not_of("0123456789")!=string::npos)return false;
    nextHost=id;successorIP=ip;successorPin=pin;successorCode=key;return true;
}
bool queueTransfer(){
    if(state!=Guest||serverEnded||!successorEnabled||nextHost<1||successorIP.empty())return false;
    bool promote=nextHost==server.id;
    if(promote&&(!standby||successorPin!=standbyPin))return false;
    if(!promote&&successorIP.starts_with("127.")&&!address.starts_with("127."))return false;
    transfer={true,promote,viewer,successorIP,successorPin,successorCode,opt,slot[seat],0};
    return true;
}
void activateTransfer(){
    auto job=transfer;transfer={};
    if(job.promote){
        if(!startHost(job.ip.starts_with("127."),job.pin)){
            if(transport::changeRoom)transport::changeRoom(0);
            message="Hostwechsel fehlgeschlagen. Port prüfen.";panel=true;return;
        }
        code=job.key;opt=job.rules;mode[0]=1;slot[0]=job.role;
        for(int i=1;i<4;i++)mode[i]=3;
        panel=true;message="Hostwechsel erfolgreich. Im Schichtplan neu starten.";info(message);
    }else{
        address=job.ip;expectedPin=job.pin;watchOnly=job.watch;code=job.key;
        restoreRole=job.watch?-1:job.role;
        if(!join()){restoreRole=-1;message="Ersatzhost nicht erreichbar.";panel=true;}
    }
}
