#pragma once
#include "../KRVN/api/krvn.hpp"
namespace online::internet {
inline krvn::Context net;
inline bool active=false,relayOnly=true,ready=false,review=false,creating=false;
inline string broker,ticket;
inline bool showQR=false;
inline bool pairing(){return broker=="P2P";}
inline Uint64 since=0,corrections=0;
inline string env(const char* key){
    auto p=SDL_getenv(key);return p?p:"";
}
inline bool begin(bool host,const string& pin,const string& password){
    net.ca=env("EPOST_KRVN_CA");
    auto path=env("EPOST_KRVN_MODE");
    net.mode=pairing()?"pair":(path.empty()?"auto":path);
    since=SDL_GetTicks();ready=false;
    active=host?net.create(broker,"EPOST14",pin,pairing()?false:relayOnly,password):net.join(ticket,pairing()?false:relayOnly,password);
    review=false;
    return active;
}
inline void end(bool preserve){
    if(active)net.stop();
    showQR=active=ready=review=false;
    if(!preserve){ticket.clear();broker.clear();creating=false;}
}
inline bool inspect(const string& text){
    if(text.size()>4096)return false;
    auto parsed=net.parse(text);
    if(parsed.app!="EPOST14"||parsed.broker.empty()||parsed.pin.size()!=64||
       parsed.pin.find_first_not_of("0123456789ABCDEFabcdef")!=string::npos)return false;
    ticket=text;broker=parsed.broker;
    creating=false;review=true;
    relayOnly|=parsed.relayOnly;
    return true;
}
inline int readStream(void* id,char* buf,int n){
    return net.read(*static_cast<uint32_t*>(id),buf,n);
}
inline int writeStream(void* id,const char* buf,int n){
    return net.write(*static_cast<uint32_t*>(id),buf,n);
}
}
