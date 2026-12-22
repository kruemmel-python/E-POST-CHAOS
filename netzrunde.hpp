#pragma once
// Wire ids 4 and 5 stay reserved for the gallery. No extended slot indexes p[].
struct Position {int area=-1,x=0,y=0,role=0;Uint64 seen=0;};
constexpr int worldPlaces=endpointCount,worldRooms=106;
Position positions[worldPlaces];
int worldSlot(int id){
    if(id<0||id>=endpointCount)return -1;
    if(audience(id))return 8+galleryIndex(id);
    return indexOf(id);
}

Uint64 worldSent=0,worldReceived[worldPlaces]{},newMatchAt=0;
bool nightTour=false,openWorld=false,lateEntry=false,large=false;
int hostDriver=0,hostIndex=0;
int fleetTeam[8]{-1,-1,-1,-1,-1,-1,-1,-1};bool dedicated=false;
int fleetRole[8]{0,1,2,3,4,5,6,7};
bool fleetLive[8]{};
int playerIndex(){return host()?(hostDriver?hostDriver:hostIndex):state!=Guest||viewer?-1:indexOf(server.id);}
int visitorIndex(){return inRoom()&&viewer?worldSlot(server.id):playerIndex();}
bool campusMix(int from,int to,float& pan,float& attenuation,float& height,float& back,bool& hall){
    int i=worldSlot(from),j=worldSlot(to);
    if(i<0||j<0)return false;
    auto& a=positions[i];auto& b=positions[j];
    auto now=SDL_GetTicks();
    if(a.area<0||b.area<0||now-a.seen>1100||now-b.seen>1100)return false;
    if(a.area!=b.area){back=1;attenuation=.16f;return true;}
    float dx=float(a.x-b.x),dy=float(a.y-b.y);
    pan=clamp(dx/720,-.92f,.92f);height=clamp(-dy/430.f,-1.f,1.f);
    attenuation=clamp(1-std::hypot(dx,dy)/1280,.25f,1.f);
    hall=a.area==1||a.area==2||a.area==7||a.area==14||a.area==22;
    return true;
}
bool nearForWhisper(int speaker,int listener){
    if(audience(speaker)||audience(listener))return false;
    int i=worldSlot(speaker),j=worldSlot(listener);
    if(i<0||j<0||i>=8||j>=8)return false;
    if(gross::active())return std::hypot(gross::x(i)-gross::x(j),gross::y(i)-gross::y(j))<=260;
    if(scene==Round&&i<4&&j<4)return p[i].hp&&p[j].hp&&std::hypot(p[i].x-p[j].x,p[i].y-p[j].y)<=260;
    if(scene!=Lobby)return false;
    auto a=positions[i],b=positions[j];auto now=SDL_GetTicks();
    return a.area>=0&&a.area==b.area&&now-a.seen<1100&&now-b.seen<1100&&std::hypot(a.x-b.x,a.y-b.y)<=260;
}
void drawVisitors(int area){
    if(!inRoom())return;
    const auto now=SDL_GetTicks();
    for(int i=0;i<worldPlaces;i++){
        auto& q=positions[i];
        if(i==visitorIndex()||q.area!=area||now-q.seen>=1500)continue;
        actor(q.role,float(q.x),float(q.y),.92f,1,0,0,0);
        string tag=i<8?"P"+to_string(i+1):"Z"+to_string(i-7);
        label(tag,q.x,max(35,q.y-102),18,i<8?gold:0x45efcb);
    }
}
int networkId(int i){return host()&&i==hostIndex?0:wireId(i);}
bool atDesk(int id){return id>=0&&id<10&&!audience(id)&&(large&&state==Guest?fleetLive[indexOf(id)]:id==0?inRoom():id<4?connected(id):fleetLive[indexOf(id)]);}
Uint64 inputGrace(int id){return min(240,100+badge[id].jitter*2+members.rtt[id]/4);}
const string zones[]={"Alle","Europa","Nordamerika","Südamerika","Asien","Ozeanien","Afrika"};
int region=0;
struct Standing {string name;int games=0,wins=0,points=0;};
vector<Standing> leaders;
string season;
bool rankedServer=false;

bool receiveTable(const string& data){
    Reader in{data};in.byte();string name=in.text();
    if(name.empty()||name.size()>24||!validName(name))return false;
    vector<Standing> incoming(in.byte(8));
    int last=100000000;
    for(auto& row:incoming){
        row.name=in.text();row.games=in.number();row.wins=in.number();row.points=in.number();
        if(!publicName(row.name)||row.games<0||row.wins<0||row.wins>row.games||row.points<0||row.points>last)return false;
        last=row.points;
    }
    if(!in.done())return false;
    leaders=std::move(incoming);season=name;rankedServer=true;return true;
}
void resetSession(){
    large=nightTour=openWorld=lateEntry=rankedServer=dedicated=false;hostDriver=hostIndex=0;
    newMatchAt=worldSent=0;gross::stop();leaders.clear();season.clear();
    for(int i=0;i<8;i++){fleetRole[i]=i;fleetLive[i]=false;fleetTeam[i]=-1;}
    for(int i=0;i<worldPlaces;i++){positions[i]={};worldReceived[i]=0;}
}
Position readPosition(Reader& in){
    Position pt;pt.area=in.byte(worldRooms)-1;pt.x=in.word();pt.y=in.word();pt.role=in.byte(castSize-1);pt.seen=SDL_GetTicks();
    if(pt.x>=1280||pt.y>=720)in.ok=false;
    return pt;
}
void writePosition(Writer& out,const Position& pt){
    out.byte(pt.area+1);out.word(pt.x);out.word(pt.y);out.byte(pt.role);
}
void worldPosition(int area,int x,int y,int role){
    int i=visitorIndex();if(i<0||scene!=Lobby||gross::active())return;
    auto now=SDL_GetTicks();
    if(area>=0&&positions[i].area==area&&now-worldSent<60)return;
    if(area<0&&positions[i].area<0)return;
    worldSent=now;
    positions[i]={clamp(area,-1,worldRooms-1),clamp(x,0,1279),clamp(y,0,719),clamp(role,0,castSize-1),now};
    if(state==Guest){
        Writer w;w.byte('Z');writePosition(w,positions[i]);server.write(w.data);
    }
}
bool worldPacket(Link& link,const string& msg){
    int i=worldSlot(link.id);if(i<0||link.id<1)return false;
    Reader in{msg};in.byte();Position pt=readPosition(in);
    if(!in.done())return false;
    if(scene==Lobby&&!gross::active()&&(pt.area<0||pt.seen-worldReceived[i]>=32)){
        positions[i]=pt;worldReceived[i]=pt.seen;
    }
    return true;
}
bool receiveWorld(const string& msg){
    Reader in{msg};in.byte();Position next[worldPlaces];
    for(auto& pt:next)pt=readPosition(in);
    if(!in.done())return false;
    for(int i=0;i<worldPlaces;i++)if(i!=visitorIndex())positions[i]=next[i];
    return true;
}
void syncWorld(){
    if(!host()||gross::active()||scene!=Lobby)return;
    auto now=SDL_GetTicks();static Uint64 last=0;
    if(now-last<65)return;
    last=now;bool any=false;Writer out;out.byte('Z');
    for(auto& pt:positions){
        if(now-pt.seen>1100)pt.area=-1;
        any|=pt.area>=0;writePosition(out,pt);
    }
    static bool visible=false;
    if(any||visible)for(auto& x:peers)if(x.id>0&&x.output.empty())x.write(out.data);
    visible=any;
}
void syncFleet(){
    for(int i=0;i<4;i++)fleetRole[i]=slot[i];
    for(bool& value:fleetLive)value=false;
    fleetLive[hostIndex]=true;
    for(auto& x:peers)if(x.id>0&&!audience(x.id))fleetLive[indexOf(x.id)]=true;
}
string largeView(bool extended=true){
    Writer w;w.byte('J');w.byte(large);w.byte(gross::active());w.byte(hostIndex);w.byte(dedicated);w.byte(opt.rule);w.byte(opt.stage);w.byte(lateEntry);
    for(int i=0;i<8;i++){
        int id=networkId(i);
        w.byte(fleetLive[i]);w.byte(fleetRole[i]);w.byte(badge[id].afk);w.byte(fleetTeam[i]+1);
        if(i>=4){w.text(badge[id].name);w.byte(badge[id].group);w.word(members.rtt[id]);w.word(badge[id].jitter);}
    }
    if(gross::active())gross::write(w,extended,false);
    return w.data;
}
bool receiveLarge(const string& packet){
    Reader in{packet};in.byte();bool enabled=in.byte(1),active=in.byte(1);int lead=in.byte(7);
    bool isServer=in.byte(1);int ruleChoice=in.byte(RuleCount-1),map=in.byte(arenaCount-1);bool liveJoin=in.byte(1);
    int sides[8]{};
    if(active&&!enabled)return false;
    bool live[8]{},afk[8]{};int role[8]{},pings[4]{};Badge extra[4]{};
    for(int i=0;i<8;i++){
        live[i]=in.byte(1);role[i]=in.byte(castSize-1);afk[i]=in.byte(1);sides[i]=in.byte(2)-1;
        if(i>=4){
            auto& b=extra[i-4];b.name=in.text();b.group=in.byte(3);pings[i-4]=in.word();b.jitter=in.word();
            if(!b.name.empty()&&!publicName(b.name))return false;
        }
    }
    if(!in.ok)return false;
    if(active){
        auto old=gross::state;
        if(!gross::read(in)||!in.done()){gross::state=old;return false;}
    }else if(!in.done())return false;
    else gross::stop();
    large=enabled;hostIndex=lead;dedicated=isServer;opt.rule=ruleChoice;opt.stage=map;lateEntry=liveJoin;
    for(int i=0;i<8;i++){
        fleetRole[i]=role[i];fleetLive[i]=live[i];fleetTeam[i]=sides[i];if(i<4)slot[i]=role[i];int id=wireId(i);
        if(i>=4){badge[id]=extra[i-4];members.rtt[id]=pings[i-4];}
        badge[id].afk=afk[i];
    }
    return true;
}
void sendFleet(){
    const auto view=largeView(),legacy=largeView(false);
    for(auto& x:peers)if(x.id>0&&x.output.empty())x.write(x.combat&&!audience(x.id)?view:legacy);
}
void stopLarge(){
    if(host()){
        gross::stop();syncFleet();sendFleet();
        message="Großkampf beendet. 8 startet die nächste Runde.";
    }
    panel=true;pane=Pane::League;
}
void startLarge(){
    if(!host()||scene!=Lobby||gross::active())return;
    std::fill_n(gross::standInGuard,8,0);
    if(!large){large=true;if(!gross::supports(opt.rule))opt.rule=Classic;for(int j=0;j<4;j++)fleetTeam[j]=assignedSquad[j];syncFleet();message="Acht Plätze geöffnet. Gäste einladen, dann erneut 8 drücken.";return;}
    syncFleet();gross::begin(fleetRole,fleetLive,opt.rule,opt.stage,opt.lives,opt.seconds,fleetTeam);panel=false;newMatchAt=SDL_GetTicks();
    for(auto& x:peers)x.lastActivity=newMatchAt;
    sendFleet();
}
void runLarge(Keys local){
    const auto now=SDL_GetTicks();Keys actions[8]{};
    actions[hostIndex]=panel?Keys{}:local;
    if(panel)gross::cancel(hostIndex);
    syncFleet();
    if(humanAction(actions[hostIndex]))newMatchAt=now;
    badge[0].afk=afkEnabled&&now-newMatchAt>=idleTime;
    for(int i=0;i<8;i++)gross::human(i,fleetLive[i]&&!badge[networkId(i)].afk);
    for(auto& x:peers)if(x.id>0&&!audience(x.id)){
        int i=indexOf(x.id);if(now-x.lastControls>250+inputGrace(x.id))x.keys={};
        if(humanAction(x.keys)||!x.lastActivity)x.lastActivity=now;
        badge[x.id].afk=afkEnabled&&now-x.lastActivity>=idleTime;
        actions[i]=x.keys;x.keys.jump=x.keys.hit=x.keys.special=false;
    }
    if(!gross::winnerMask())gross::rememberTick(actions);
    sendFleet();
}
