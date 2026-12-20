#pragma once
// Only aggregate, completed local games. No text, device ids, recordings or raw controls.
namespace academy {
enum Stat {Games,Strikes,Smashes,Specials,Left,Right,Jumps,Guards,Rescues,Active,Pickup,End=Pickup+10};
using Counts=std::array<int,End>;
struct Standing {
    int played=0,wins=0,draws=0,kos=0,falls=0;
    int score()const{return 3*wins+draws;}
};
constexpr int perRound=castSize/2,total=castSize*(castSize-1)/2;
static_assert(castSize==100);
struct Memory {
    int wins=0,help=0,spam=0,coffee=0,fear=0,teams=0;
    int high=0,floor=0,aid=0,rescue=0,pressure=0,openings=0;
    int vsPunch=0,vsSkill=0,vsThrow=0,vsHeavy=0,counters=0;
};
struct Profile {
    bool enabled=false;
    Counts learned{};
    int played=0,roster=castSize;
    std::array<Memory,castSize> memory{};
    std::array<Standing,castSize> board{};
} data;
bool local=false,tracking=false,damaged=false,failed=false,competition=false;
void (*finishLeague)()=nullptr;
Counts pending{};
bool lastBlock[4]{};
std::array<Memory,4> session{};
int mostRecent[4]{},repeat[4]{},worst[4]{};
void helped(int who,int target){
    if(tracking&&who>=0&&target>=0){++session[who].help;++session[target].aid;}
}
void coffee(int who){
    if(!tracking)return;
    for(int j=0;j<4;j++)if(active(j)&&enemy(who,j)&&p[j].k==0&&abs(p[j].x-p[who].x)<220){
        ++session[who].coffee;break;
    }
}
std::pair<int,int> pairing(int serial){
    // Keep an old season's pairings intact through the last match.
    int n=data.roster,r=serial/(n/2),d=serial%(n/2);
    if(n==33)return {(r+d+1)%n,(r-d-1+n)%n};
    if(!d)return {r,n-1};
    return {(r+d)%(n-1),(r-d+n-1)%(n-1)};
}
int seasonGames(){return data.roster*(data.roster-1)/2;}
#ifndef EPC_DEDICATED
std::filesystem::path file(){return saveFile.parent_path()/"KI-Training.txt";}
void load(){
    data={};damaged=failed=tracking=competition=false;
    if(saveFile.empty())return;
    std::error_code ec;
    if(!std::filesystem::exists(file(),ec)&&!ec)return;
    damaged=true;
    if(std::filesystem::file_size(file(),ec)>32768||ec)return;
    std::ifstream in(file());
    string token;Profile temp;
    if(!(in>>token>>temp.enabled>>temp.played)||temp.played<0)return;
    if(token=="EPC_ACADEMY_1")temp.roster=33;
    else if((token!="EPC_ACADEMY_2"&&token!="EPC_ACADEMY_3"&&token!="EPC_ACADEMY_4"&&token!="EPC_ACADEMY_5")||!(in>>temp.roster)||
        (temp.roster!=33&&temp.roster!=48&&temp.roster!=64&&temp.roster!=80&&temp.roster!=castSize))return;
    if(temp.played>temp.roster*(temp.roster-1)/2)return;
    for(int& v:temp.learned)if(!(in>>v)||v<0||v>100000000)return;
    int recorded=0;
    for(int id=0;id<temp.roster;id++){
        auto& row=temp.board[id];
        if(!(in>>row.played>>row.wins>>row.draws>>row.kos>>row.falls))return;
        for(int v:{row.played,row.wins,row.draws,row.kos,row.falls})if(v<0||v>=temp.roster)return;
        if(row.wins+row.draws>row.played||row.kos>row.played||row.falls>row.played)return;
        recorded+=row.played;
    }
    const int memories=token=="EPC_ACADEMY_1"?0:token=="EPC_ACADEMY_2"?48:token=="EPC_ACADEMY_3"?64:token=="EPC_ACADEMY_4"?80:castSize;
    for(int id=0;id<memories;id++){
        auto& x=temp.memory[id];
        for(int* v:{&x.wins,&x.help,&x.spam,&x.coffee,&x.fear,&x.teams})
            if(!(in>>*v)||*v<0||*v>10000000)return;
        if(token=="EPC_ACADEMY_3"||token=="EPC_ACADEMY_4"||token=="EPC_ACADEMY_5")for(int* v:{&x.high,&x.floor,&x.aid,&x.rescue,&x.pressure,&x.openings,
                                                 &x.vsPunch,&x.vsSkill,&x.vsThrow,&x.vsHeavy,&x.counters})
            if(!(in>>*v)||*v<0||*v>10000000)return;
    }
    if(recorded!=2*temp.played||!(in>>token)||token!="END"||(in>>token)||!in.eof())return;
    data=temp;damaged=false;
}
bool save(){
    failed=true;
    if(saveFile.empty()||damaged)return false;
    auto tmp=file();tmp+=".tmp";
    std::ofstream out(tmp,std::ios::trunc);
    out<<"EPC_ACADEMY_5 "<<int(data.enabled)<<" "<<data.played<<" "<<data.roster<<"\n";
    for(int v:data.learned)out<<v<<" ";
    out<<"\n";
    for(int n=0;n<data.roster;n++){
        const auto& row=data.board[n];
        out<<row.played<<" "<<row.wins<<" "<<row.draws<<" "<<row.kos<<" "<<row.falls<<"\n";
    }
    for(const auto& x:data.memory)out<<x.wins<<" "<<x.help<<" "<<x.spam<<" "<<x.coffee<<" "<<x.fear<<" "<<x.teams
        <<" "<<x.high<<" "<<x.floor<<" "<<x.aid<<" "<<x.rescue<<" "<<x.pressure<<" "<<x.openings
        <<" "<<x.vsPunch<<" "<<x.vsSkill<<" "<<x.vsThrow<<" "<<x.vsHeavy<<" "<<x.counters<<"\n";
    out<<"END\n";out.close();
    if(!out||!MoveFileExW(tmp.c_str(),file().c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return false;
    failed=false;return true;
}
#else
bool save(){return false;}
#endif
bool human(int i){return i>=0&&p[i].mode>0&&p[i].mode!=3&&p[i].mode!=8;}
void observe(const desk::Event& e){
    if(!tracking)return;
    if(e.actor>=0&&e.target>=0&&e.effect==desk::Landed){
        auto& a=session[e.actor];auto& b=session[e.target];
        if(human(e.actor)&&p[e.target].mode==3){
            if(e.move==desk::Punch)++b.vsPunch;
            if(e.move==desk::Skill)++b.vsSkill;
            if(e.move==desk::Throw)++b.vsThrow;
            if(e.move==desk::Heavy)++b.vsHeavy;
            if(p[e.target].charge||p[e.target].attack)++b.openings;
            int until=desk::sheet.line[e.actor].reply[e.target];
            if(until>0&&until>=frame)++a.counters;
        }
        for(int j=0;j<4;j++)if(j!=e.actor&&active(j)&&!enemy(j,e.actor)&&p[j].credit&&p[j].last==e.target&&
            p[j].stun)helped(e.actor,j);
    }
    if(!human(e.actor))return;
    if(e.effect==desk::Jumped)++pending[Jumps];
    if(e.effect==desk::Start){
        int i=e.actor;
        if(e.move==desk::Punch||e.move==desk::Heavy||e.move==desk::Skill){
            repeat[i]=mostRecent[i]==int(e.move)?repeat[i]+1:1;
            mostRecent[i]=e.move;
            if(repeat[i]>=4)++session[i].spam;
        }
        switch(e.move){
            case desk::Punch:case desk::Throw:++pending[Strikes];break;
            case desk::Heavy:++pending[Smashes];break;
            case desk::Skill:case desk::Ultimate:++pending[Specials];break;
            case desk::Rescue:++pending[Rescues];++session[i].rescue;break;
            default:break;
        }
    }
}
void start(){
    pending={};session={};std::fill_n(lastBlock,4,false);
    std::fill_n(mostRecent,4,0);std::fill_n(repeat,4,0);std::fill_n(worst,4,0);
    tracking=local&&data.enabled&&!cpuShow&&!testBench&&!competition&&course::step<0&&
        rule!=Practice&&rule!=Sandbox&&!onlyBots()&&std::none_of(p,p+4,[](auto& f){return f.mode==8;});
    desk::learner=tracking?observe:nullptr;
}
void sample(){
    if(!tracking)return;
    if(!local){tracking=false;pending={};return;}
    for(int i=0;i<4;i++)if(human(i)&&active(i)){
        auto& f=p[i];++pending[Active];
        if(f.ground>0)++session[i].high;
        if(f.ground==0)++session[i].floor;
        for(int j=0;j<4;j++)if(active(j)&&enemy(i,j)&&abs(p[j].x-f.x)<97&&abs(p[j].y-f.y)<80){++session[i].pressure;break;}
        if(!f.stun&&abs(f.vx)>80)++pending[f.vx<0?Left:Right];
        if(f.guarding&&!lastBlock[i])++pending[Guards];
        lastBlock[i]=f.guarding;
        if(f.lastThreat>=0&&!f.stun&&f.revengeTime&&f.ground>=0&&abs(f.vx)>80&&
           (p[f.lastThreat].x-f.x)*f.vx<0&&abs(p[f.lastThreat].x-f.x)<230){
            if(worst[i]==0)++session[i].fear;
            worst[i]=80;
        }
        if(worst[i]>0)--worst[i];
    }
}
void finish(){
    if(competition){
        if(finishLeague)finishLeague();
        return;
    }
    if(!tracking||!local||!pending[Active])return;
    tracking=false;desk::learner=nullptr;
    pending[Games]=1;
    bool decay=data.learned[Games]>=128;
    for(int j=0;j<End;j++){
        int& n=data.learned[j];
        if(decay)n=n*7/8;
        n=min(100000000,n+pending[j]);
    }
    for(int i=0;i<4;i++)if(human(i)||p[i].mode==3){
        auto& m=data.memory[p[i].k];auto& r=session[i];
        r.wins=winner>=0&&!enemy(winner,i);
        for(int j=0;j<4;j++)if(i!=j&&p[j].mode&&!enemy(i,j)){r.teams=1;break;}
        auto accumulate=[&](int& n,int count){n=min(10000000,(decay?n*7/8:n)+count);};
        accumulate(m.vsPunch,r.vsPunch);accumulate(m.vsSkill,r.vsSkill);accumulate(m.vsHeavy,r.vsHeavy);
        accumulate(m.vsThrow,r.vsThrow);accumulate(m.openings,r.openings);
        if(!human(i))continue;
        accumulate(m.high,r.high);accumulate(m.floor,r.floor);accumulate(m.pressure,r.pressure);
        accumulate(m.aid,r.aid);accumulate(m.rescue,r.rescue);accumulate(m.counters,r.counters);
        accumulate(m.wins,r.wins);accumulate(m.help,r.help);accumulate(m.spam,r.spam);
        accumulate(m.coffee,r.coffee);accumulate(m.fear,r.fear);accumulate(m.teams,r.teams);
    }
    pending={};save();
}
bool adaptive(){
    return local&&data.enabled&&data.learned[Games]&&opt.difficulty>=7&&!competition&&!cpuShow&&rule!=Practice&&rule!=Sandbox;
}
bool favorite(int id){
    auto first=data.learned.begin()+Pickup;
    return adaptive()&&id>=0&&id<10&&data.learned[Pickup+id]>=2&&data.learned[Pickup+id]==*std::max_element(first,data.learned.end());
}
void predict(int i,int target,float dx,float dy,bool ledge,unsigned pick){
    if(!adaptive()||!human(target)||!active(target))return;
    auto& f=p[i];auto& a=f.ai;const auto& m=data.learned;
    if(f.attack||f.stun||f.roll||f.charge||f.cd||f.super==100||abs(dy)>122)return;
    int count=m[Strikes]+m[Smashes]+m[Specials];
    float gap=abs(dx);
    auto& history=data.memory[p[target].k];auto& own=data.memory[f.k];
    // Learned responses only fire when the corresponding vulnerability is visible.
    if(!ledge&&history.high>history.floor&&history.high>=75&&dy< -64&&gap<177&&f.jumps>0&&f.vy>=0){
        a={};a.jump=true;a.move=sign(dx);return;
    }
    if(!ledge&&history.counters>=3&&p[target].guarding&&gap<77&&f.ground>=0){
        a={};a.guard=a.hit=true;a.move=sign(dx);return;
    }
    if(!ledge&&own.vsThrow>=3&&gap<71&&f.ground>=0&&pick%3==0){
        a={};a.move=-sign(dx);a.jump=true;return;
    }
    if((own.vsSkill>=3||own.vsHeavy>=3)&&gap<161&&f.ground>=0&&f.block<56&&
       (p[target].charge>9||p[target].attack)&&pick%3==1){
        a={};a.guard=true;return;
    }
    if(!ledge&&own.vsPunch>=4&&history.pressure>250&&gap<94&&pick%5==1){
        a={};a.move=-sign(dx);a.guard=f.ground>=0&&f.block<45;return;
    }
    if(own.openings>=5&&a.heavy&&p[target].attack){a={};a.guard=f.ground>=0;return;}
    if(m[Guards]>=2&&4*m[Guards]>count&&gap<=57&&dx*f.face>=0&&f.ground>=0){
        a={};a.hit=a.guard=true;
    }else if(!ledge&&m[Rescues]>=2&&(p[target].x<205||p[target].x>1075)&&gap<197&&dy>15){
        a={};a.move=sign(dx);a.hit=gap<84;
    }else if(m[Jumps]>=3&&m[Jumps]*180LL>m[Active]&&gap<110&&dy< -20&&f.ground>=0){
        a={};a.jump=true;a.hit=dy> -82;
    }else if(count>=4&&m[Smashes]+m[Specials]>m[Strikes]&&gap<124&&f.ground>=0&&f.block<58&&pick%3==0){
        a={};a.guard=true;
    }else if(!ledge&&gap>116&&pick%3&&m[Left]+m[Right]>100){
        int axis=m[Left]>2*m[Right]?-1:m[Right]>2*m[Left]?1:0;
        if(axis&&p[target].vx*axis>0&&dx*axis<0){a.move=0;a.heavy=true;}
    }
}
}
