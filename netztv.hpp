#pragma once
// TV uses the normal authoritative S frames (including Replay). Only the ballot
// and reactions need a second, low-rate message over the same secure stream.
namespace tv {
struct Ballot {
    int arena=0,tip=0;
    Uint64 last=0;
} seats[endpointCount];
struct Status {
    int epoch=0,base=0,votes[3]{},tips[2]{},cheers=0;
    bool betting=false;
} stats;
int serial=0,localTip=0,localVote=0;
bool priorAudience=false;
Uint64 updateAt=0;
bool allowed(){return !inRoom()||(host()&&running);}
void forget(int id){if(audience(id))seats[id]={};}
int choice(){
    if(!running||!host())return 0;
    int counts[3]{};
    for(auto& seat:seats)if(seat.arena)++counts[seat.arena-1];
    if(!counts[0]&&!counts[1]&&!counts[2])return 0;
    return int(std::max_element(counts,counts+3)-counts)+1;
}
void next(int arena){
    if(!host()||!running)return;
    std::fill_n(seats,endpointCount,Ballot{});
    serial=serial>=99999999?1:serial+1;
    stats={};stats.epoch=serial;stats.base=clamp(arena,0,arenaCount-1);
    updateAt=0;
}
void stop(){
    if(!running)return;
    if(host()){
        for(auto& peer:peers)if(audience(peer.id))peer.write("t");
        audienceEnabled=priorAudience;
    }
    if(channel==AudienceVoice){
        channel=RoomVoice;voice::stop();
        if(viewer&&state==Guest)server.write(string("T")+char(RoomVoice));
    }
    running=false;stats={};localTip=localVote=0;
    std::fill_n(seats,endpointCount,Ballot{});
}
void open(){
    if(!host()||scene!=Lobby||large||gross::active()||running||people()!=observerCount()||hostDriver){
        info("TV   /   "+language::translate("Zuschauen")+"   •   Z");return;
    }
    panel=false;priorAudience=audienceEnabled;audienceEnabled=true;
    running=true;next(0);
    hub::broadcast::marathon::host();
    if(scene==Lobby){stop();panel=true;}
}
bool betting(){return scene==Round&&frame<limit/2;}
bool request(int id,const string& body){
    if(!audience(id)||body.size()!=6||body[0]!='t')return false;
    Reader r{body};r.byte();int round=r.number(),action=r.byte(6,1);
    if(!r.done())return false;
    // Ignore in-flight clicks after a change of match or while leaving TV.
    if(!running||round!=stats.epoch)return true;
    auto& seat=seats[id];
    if(action<=3)seat.arena=action;
    else if(action<=5){if(betting())seat.tip=action-3;}
    else{
        auto now=SDL_GetTicks()+1;
        if(!seat.last||now-seat.last>=800){seat.last=now;stats.cheers=min(65535,stats.cheers+1);}
    }
    return true;
}
string packet(){
    std::fill_n(stats.votes,3,0);std::fill_n(stats.tips,2,0);
    for(auto& seat:seats){
        if(seat.arena)++stats.votes[seat.arena-1];
        if(seat.tip)++stats.tips[seat.tip-1];
    }
    stats.betting=betting();
    Writer w;w.byte('t');w.number(stats.epoch);w.byte(stats.base);w.byte(stats.betting);
    for(int n:stats.votes)w.byte(n);
    for(int n:stats.tips)w.byte(n);
    w.word(stats.cheers);return w.data;
}
bool receive(const string& body){
    if(body=="t"){stop();return true;}
    Reader r{body};Status value{};
    if(r.byte()!='t')return false;
    value.epoch=r.number();value.base=r.byte(arenaCount-1);value.betting=r.byte(1);
    for(auto& v:value.votes)v=r.byte(24);
    for(auto& v:value.tips)v=r.byte(24);
    value.cheers=r.word();
    if(!r.done()||value.epoch<=0||value.votes[0]+value.votes[1]+value.votes[2]>24||value.tips[0]+value.tips[1]>24)return false;
    if(stats.epoch!=value.epoch)localTip=localVote=0;
    running=true;stats=value;return true;
}
void sync(){
    if(!running||!host())return;
    auto now=SDL_GetTicks();if(now<updateAt)return;
    updateAt=now+200;
    auto msg=packet();
    for(auto& p:peers)if(audience(p.id)&&p.output.empty())p.write(msg);
}
bool key(SDL_Keycode k){
    if(!running||panel||settings::visible)return false;
    if(k==SDLK_F9&&audienceOn()){voice::toggle();return true;}
    if(k==SDLK_C){
        if(!audienceEnabled)return true;
        voice::stop();channel=audienceOn()?RoomVoice:AudienceVoice;teamOnly=false;
        if(viewer)server.write(string("T")+char(channel));
        return true;
    }
    if(!viewer)return false;
    int action=k>=SDLK_7&&k<=SDLK_9?int(k-SDLK_7)+1:k==SDLK_1?4:k==SDLK_2?5:k==SDLK_J?6:0;
    if(!action)return false;
    if(action<=3)localVote=action;
    if((action==4||action==5)&&stats.betting&&betting())localTip=action-3;
    Writer w;w.byte('t');w.number(stats.epoch);w.byte(action);server.write(w.data);return true;
}
void draw(){
    if(!running||panel)return;
    if(viewer){
        box(80,94,300,32,ink,205);
        label("TV   /   "+language::translate(scene==Replay?"Wiederholung":"KI-Marathon"),230,110,17,gold,1,0,285,false);
    }
    box(78,133,1124,34,ink,215);
    for(int i=0;i<3;i++){
        string text=to_string(i+7)+"   "+language::translate(stages[(stats.base+i)%arenaCount])+"  ("+to_string(stats.votes[i])+")";
        label(text,187+i*210,150,15,localVote==i+1?0x63ffe4:gold,1,0,200,false);
    }
    string tip="1 / 2   "+language::translate("Tipp")+"  "+to_string(stats.tips[0])+" : "+to_string(stats.tips[1]);
    if(localTip)tip+="  P"+to_string(localTip);
    const C tint=scene==Result&&localTip&&winner>=0?(winner==localTip-1?0x63ffe4:red):(stats.betting?milk:pale);
    label(tip,806,150,15,tint,1,0,167,false);
    label("J  "+language::translate("Jubel")+" +"+to_string(stats.cheers),950,150,15,gold,1,0,95,false);
    label("C   "+language::translate("Tribüne")+"   "+language::translate(audienceOn()?"Ein":"Aus"),1090,150,15,audienceOn()?gold:milk,1,0,195,false);
}
bool selfTest(){
    if(inRoom()||running)return false;
    auto previous=stats;
    running=true;stats={};stats.epoch=42;stats.base=arenaCount-1;
    auto send=[](int id,int n,int round=42){
        Writer w;w.byte('t');w.number(round);w.byte(n);return request(id,w.data);
    };
    bool ok=send(4,1)&&send(4,3)&&send(5,3)&&send(10,1,41)&&send(5,6)&&send(5,6);
    auto msg=packet();
    ok=ok&&stats.votes[0]==0&&stats.votes[2]==2&&stats.cheers==1&&receive(msg)&&
        !receive(msg+"x")&&!receive(msg.substr(0,6))&&!send(2,1)&&!send(4,7);
    forget(4);packet();ok=ok&&stats.votes[2]==1;
    std::fill_n(seats,endpointCount,Ballot{});running=false;stats=previous;
    return ok;
}
}
