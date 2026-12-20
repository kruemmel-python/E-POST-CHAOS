#pragma once
// Declarative, bounded offline packages. No commands, file references or plugin code.
namespace mods {
struct Chapter {int rule,enemy,gravity,lives;string dialogue;int yes=0,no=0,goal=0,cut=0;};
struct Part {int type=0,x=550,y=333,w=142,group=0;};
struct Pack {
    vector<Part> parts;int version=3,dependency=130;
    string name,author,heroName,event,item;
    int hero=0,skin=0,weapon=0,decor=0,motion=0,hazard=0,pick=0,period=0,delivery=0,bpm=0;
    int lead[8]{},weather=0,lights=0,breakable=1,vehicle=0,persona=0;
    wardrobe::Look style;
    Layout layout=presets[0];
    vector<Chapter> chapters;
};
vector<Pack> packs;
int rejected=0,chapter=0,id=0;
bool parse(const fs::path& path,Pack& p){
    std::error_code ec;
    if(!fs::is_regular_file(path,ec)||fs::file_size(path,ec)>16384||ec||
       GetFileAttributesW(path.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)return false;
    std::ifstream in(path);string tag;
    auto word=[&](string key){return (in>>tag)&&tag==key;};
    auto number=[&](int& n,int a,int b){return (in>>n)&&n>=a&&n<=b;};
    auto title=[&](string& s,int length=40){return (in>>std::quoted(s))&&!s.empty()&&atelier::validText(s,length);};
    if(!(in>>tag)||(tag!="EPC_MOD_1"&&tag!="EPC_MOD_2"&&tag!="EPC_MOD_3"))return false;
    bool advanced=tag=="EPC_MOD_3",modern=advanced||tag=="EPC_MOD_2";p.version=advanced?3:modern?2:1;
    if(!title(p.name)||!title(p.author)||!word("FIGUR")||
       !number(p.hero,0,castSize-1)||!title(p.heroName,20)||!number(p.skin,0,advanced?39:modern?19:12)||!number(p.weapon,0,castSize))return false;
    if(!word("ARENA")||!number(p.decor,0,advanced?93:modern?34:22)||!number(p.motion,0,3)||!number(p.hazard,0,3))return false;
    for(int j=1;j<=3;j++){
        auto& pl=p.layout[j];int x,w,y;
        if(!number(x,135,1050)||!number(w,110,440)||!number(y,175,465))return false;
        pl={float(x),float(w),float(y)};
    }
    if(!usable(p.layout)||!word("CHAOS")||!number(p.pick,0,int(std::size(events))-1)||!number(p.period,6,60)||!title(p.event)||
       !word("PAKET")||!number(p.delivery,0,9)||!title(p.item)||!word("MUSIK")||!number(p.bpm,72,172))return false;
    for(int& v:p.lead)if(!number(v,0,36))return false;
    if(modern){
        if(!word("STUDIO")||!number(p.weather,0,3)||!number(p.lights,0,2)||!number(p.breakable,0,1)||!number(p.vehicle,0,2)||!number(p.persona,0,3))return false;
        auto& l=p.style;
        if(!number(l.head,0,4)||!number(l.hair,0,6)||!number(l.beard,0,3)||!number(l.body,0,3)||!number(l.skin,0,6)||!number(l.glasses,0,3)||
           !number(l.skillMode,0,3)||!number(l.finishMode,0,1)||!number(l.passiveId,-1,castSize-1)||!number(l.victory,0,4)||!number(l.voice,0,3))return false;
    }
    if(advanced){
        int count;
        if(!word("REGIE")||!number(p.dependency,130,150)||!number(p.style.personality,-1,9)||!number(count,0,97))return false;
        for(int j=0;j<count;j++){
            Part z;
            if(!word("TEIL")||!number(z.type,0,11)||!number(z.x,115,1100)||!number(z.y,161,533)||!number(z.w,42,326)||!number(z.group,0,3)||z.x+z.w>1165)return false;
            for(auto& q:p.parts)if((q.x==z.x&&q.y==z.y)||(z.type>=10&&q.type==z.type))return false;
            p.parts.push_back(z);
        }
    }
    while(in>>tag){
        if(tag=="ENDE"){
            for(auto& c:p.chapters)if(max(c.yes,c.no)>int(p.chapters.size()))return false;
            return !p.chapters.empty()&&!(in>>tag)&&in.eof();
        }
        Chapter c;
        if(tag!="RUNDE"||p.chapters.size()>=24||!number(c.rule,0,modern?4:3)||!number(c.enemy,0,castSize-1)||
           !number(c.gravity,0,2)||!number(c.lives,1,5)||!title(c.dialogue))return false;
        if(modern&&(!number(c.yes,0,24)||!number(c.no,0,24)||!number(c.goal,0,3)||!number(c.cut,0,3)||
            (c.yes&&c.yes<=int(p.chapters.size())+1)||(c.no&&c.no<=int(p.chapters.size())+1)))return false;
        p.chapters.push_back(c);
    }
    return false;
}
void scan(){
    packs.clear();rejected=0;
    const char* base=SDL_GetBasePath();
    auto primary=(base?fs::path(reinterpret_cast<const char8_t*>(base)):fs::current_path())/"Mods";
    int turn=0;
    for(auto path:{primary,home/"Mods"}){
        std::error_code ec;
        if(turn++&&fs::equivalent(primary,path,ec))continue;
        ec.clear();
        for(fs::directory_iterator it(path,ec),end;!ec&&it!=end&&packs.size()<32;it.increment(ec)){
            if(it->path().extension()!=".epmod")continue;
            Pack p;
            if(!parse(it->path(),p)){rejected++;continue;}
            if(std::none_of(packs.begin(),packs.end(),[&](const Pack& present){return p.name==present.name&&p.author==present.author;}))packs.push_back(p);else ++rejected;
        }
    }
    std::sort(packs.begin(),packs.end(),[](auto& a,auto& b){return a.name<b.name;});
}
Options saved;
Layout prior;
std::array<int,4> tools;
int choices[4],modes[4];
bool watch=false,showPrior=false;
wardrobe::Look look;
Pack& activePack(){return packs[id];}
#include "buehnenobjekte.hpp"
void play(){
    auto& a=activePack();auto& c=a.chapters[chapter];
    opt={};opt.stage=6;opt.rule=c.rule==4?Chief:c.rule;opt.difficulty=1+a.persona*3;opt.lives=c.lives;opt.seconds=60;opt.gravity=c.gravity;
    opt.music=saved.music;opt.expanded=true;opt.frequency=0;opt.eventPick=a.pick;
    workshop=a.layout;workshopTools={a.decor,a.motion,a.hazard,0};
    slot[0]=a.hero;slot[1]=c.enemy;slot[2]=(a.hero+1)%castSize;slot[3]=(c.enemy+1)%castSize;
    mode[0]=modes[0]==2?2:modes[0]>=4&&modes[0]<=7&&pads[modes[0]-4]?modes[0]:1;
    mode[1]=opt.rule==Chief?0:3;mode[2]=mode[3]=opt.rule==Teams?3:0;
    cpuShow=watch;begin();place();
    p[0].skillMode=a.style.skillMode;p[0].finishMode=a.style.finishMode;
    if(a.style.passiveId>=0)p[0].passiveId=a.style.passiveId;
    if(c.cut){storyText=c.dialogue;++storyTextSerial;}
    nextEvent=a.period*60+1;
}
void start(int which,bool bots){
    if(online::inRoom()||firm::modded||which<0||which>=int(packs.size()))return;
    id=which;chapter=0;watch=bots;showPrior=cpuShow;firm::modded=true;
    saved=opt;prior=workshop;tools=workshopTools;
    std::copy_n(mode,4,modes);std::copy_n(slot,4,choices);
    auto& a=activePack();look=wardrobe::looks[a.hero];
    auto& l=wardrobe::looks[a.hero];l=a.style;l.name=a.heroName;l.costume=a.skin;l.weapon=a.weapon;
    panel=0;portal::visible=false;play();
}
void stop(){
    if(!firm::modded)return;
    wardrobe::looks[activePack().hero]=look;
    opt=saved;workshop=prior;workshopTools=tools;
    std::copy_n(modes,4,mode);std::copy_n(choices,4,slot);
    studioFloor=nullptr;cpuShow=showPrior;firm::modded=false;scene=Lobby;panel=27;selection=id;
}
bool key(SDL_Keycode k){
    if(!firm::modded)return false;
    if(k==SDLK_F5)return true;
    if((scene==Pause&&(k==SDLK_Q||k==SDLK_BACKSPACE))||(scene==Result&&(k==SDLK_ESCAPE||k==SDLK_BACKSPACE))){stop();return true;}
    if(scene==Result&&k==SDLK_RETURN){
        auto& c=activePack().chapters[chapter];
        bool ok=winner>=0&&team(0)==team(winner);
        if(c.goal==1)ok=ok&&!run.stats[0].falls;
        if(c.goal==2)ok=ok&&run.stats[0].hits>=5;
        if(c.goal==3)ok=ok&&frame<=3600;
        int next=ok?c.yes:c.no;
        if(next)chapter=next-1;else if(ok||watch)++chapter;
        if(chapter==int(activePack().chapters.size()))stop();else play();
        return true;
    }
    return false;
}
void advance(){
    if(!firm::modded||scene!=Round)return;
    auto& a=activePack();
    affect();
    if(a.vehicle&&frame>0&&frame%20==0)shiftFX::zone(a.vehicle==1?shiftFX::hazardX():1280-shiftFX::hazardX(),535,70);
    if(a.breakable&&frame>0)for(int j=0;j<3;j++){
        if(run.props[j]){--run.props[j];continue;}
        for(int i=0;i<4;i++)if(active(i)&&p[i].attack&&abs(p[i].x-shiftFX::crateX(j))<76&&p[i].y>474){
            run.props[j]=440;shiftFX::broken(j,i);burst(shiftFX::crateX(j),501,gold,"BRUCH!",12);break;
        }
    }
    if(frame>0&&frame%(60*a.period)==0){
        drop={640,244,a.delivery,280};burst(640,244,gold,a.item,9);
        nextEvent=frame+1;
    }
}
void draw(){
    if(!firm::modded||scene!=Round)return;
    auto& a=activePack();
    renderParts();
    if(a.breakable)for(int j=0;j<3;j++)if(!run.props[j])parcel(shiftFX::crateX(j),506,26);
    if(a.vehicle){
        float x=a.vehicle==1?shiftFX::hazardX():1280-shiftFX::hazardX();
        box(x-58,468,113,51,gold);for(int d:{-1,1})disc(x+33*d,522,14,14,ink);
    }
    if(a.lights)box(0,83,1280,493,a.lights==1?ink:0xc07423,70);
    if(a.weather&&display::activeFX(display::Weather))for(int j=0;j<74;j++){
        float x=j*251%1280,y=91+fmod(j*52+t*167,461.f);
        if(a.weather==1)line(x,y,x-5,y+17,1,pale);else disc(x,y,3,3,a.weather==2?milk:gold);
    }
    auto& c=a.chapters[chapter];
    const string aim[]={"Gewinnen","Ohne Fall siegen","Sieg mit fünf Treffern","Sieg in 60 Sekunden"};
    if(c.cut&&frame<0){
        box(0,144,1280,302,ink,223);actor(c.cut==1?a.hero:c.enemy,c.cut==3?996:244,417,2.1f,c.cut==3?-1:1,0,0,0);
        label(c.dialogue,c.cut==3?471:755,254,31,gold,1,0,718);
        label(aim[c.goal],c.cut==3?471:755,332,22,milk,1);return;
    }
    label(aim[c.goal],640,571,18,milk,1);
    if(frame<90||evTime>200){
        stripe(271,86,738,56,ink);
        label(frame<90?to_string(chapter+1)+" / "+to_string(a.chapters.size())+"   "+a.chapters[chapter].dialogue:a.event,640,113,24,gold,1,0,695);
    }
}
}
