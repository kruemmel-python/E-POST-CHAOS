#pragma once
// Declarative, bounded offline packages. No commands, file references or plugin code.
namespace mods {
struct Chapter {int rule,enemy,gravity,lives;string dialogue;};
struct Pack {
    string name,author,heroName,event,item;
    int hero=0,skin=0,weapon=0,decor=0,motion=0,hazard=0,pick=0,period=0,delivery=0,bpm=0;
    int lead[8]{};
    Layout layout=presets[0];
    vector<Chapter> chapters;
};
vector<Pack> packs;
int rejected=0,chapter=0,id=0;
bool parse(const fs::path& path,Pack& p){
    std::error_code ec;
    if(!fs::is_regular_file(path,ec)||fs::file_size(path,ec)>8192||ec||
       GetFileAttributesW(path.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)return false;
    std::ifstream in(path);string tag;
    auto word=[&](string key){return (in>>tag)&&tag==key;};
    auto number=[&](int& n,int a,int b){return (in>>n)&&n>=a&&n<=b;};
    auto title=[&](string& s,int length=40){return (in>>std::quoted(s))&&!s.empty()&&atelier::validText(s,length);};
    if(!word("EPC_MOD_1")||!title(p.name)||!title(p.author)||!word("FIGUR")||
       !number(p.hero,0,castSize-1)||!title(p.heroName,20)||!number(p.skin,0,12)||!number(p.weapon,0,castSize))return false;
    if(!word("ARENA")||!number(p.decor,0,22)||!number(p.motion,0,3)||!number(p.hazard,0,3))return false;
    for(int j=1;j<=3;j++){
        auto& pl=p.layout[j];int x,w,y;
        if(!number(x,135,1050)||!number(w,110,440)||!number(y,175,465))return false;
        pl={float(x),float(w),float(y)};
    }
    if(!usable(p.layout)||!word("CHAOS")||!number(p.pick,0,int(std::size(events))-1)||!number(p.period,6,60)||!title(p.event)||
       !word("PAKET")||!number(p.delivery,0,9)||!title(p.item)||!word("MUSIK")||!number(p.bpm,72,172))return false;
    for(int& v:p.lead)if(!number(v,0,36))return false;
    while(in>>tag){
        if(tag=="ENDE")return !p.chapters.empty()&&!(in>>tag)&&in.eof();
        Chapter c;
        if(tag!="RUNDE"||p.chapters.size()>=24||!number(c.rule,0,3)||!number(c.enemy,0,castSize-1)||
           !number(c.gravity,0,2)||!number(c.lives,1,5)||!title(c.dialogue))return false;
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
            if(std::none_of(packs.begin(),packs.end(),[&](const Pack& present){return p.name==present.name&&p.author==present.author;}))packs.push_back(p);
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
void play(){
    auto& a=activePack();auto& c=a.chapters[chapter];
    opt={};opt.stage=6;opt.rule=c.rule;opt.lives=c.lives;opt.seconds=60;opt.gravity=c.gravity;
    opt.music=saved.music;opt.expanded=true;opt.frequency=0;opt.eventPick=a.pick;
    workshop=a.layout;workshopTools={a.decor,a.motion,a.hazard,0};
    slot[0]=a.hero;slot[1]=c.enemy;slot[2]=(a.hero+1)%castSize;slot[3]=(c.enemy+1)%castSize;
    mode[0]=modes[0]==2?2:modes[0]>=4&&modes[0]<=7&&pads[modes[0]-4]?modes[0]:1;
    mode[1]=3;mode[2]=mode[3]=opt.rule==Teams?3:0;
    cpuShow=watch;begin();nextEvent=a.period*60+1;
}
void start(int which,bool bots){
    if(online::inRoom()||firm::modded||which<0||which>=int(packs.size()))return;
    id=which;chapter=0;watch=bots;showPrior=cpuShow;firm::modded=true;
    saved=opt;prior=workshop;tools=workshopTools;
    std::copy_n(mode,4,modes);std::copy_n(slot,4,choices);
    auto& a=activePack();look=wardrobe::looks[a.hero];
    auto& l=wardrobe::looks[a.hero];l.name=a.heroName;l.costume=a.skin;l.weapon=a.weapon;
    panel=0;portal::visible=false;play();
}
void stop(){
    if(!firm::modded)return;
    wardrobe::looks[activePack().hero]=look;
    opt=saved;workshop=prior;workshopTools=tools;
    std::copy_n(modes,4,mode);std::copy_n(choices,4,slot);
    cpuShow=showPrior;firm::modded=false;scene=Lobby;panel=27;selection=id;
}
bool key(SDL_Keycode k){
    if(!firm::modded)return false;
    if(k==SDLK_F5)return true;
    if((scene==Pause&&(k==SDLK_Q||k==SDLK_BACKSPACE))||(scene==Result&&(k==SDLK_ESCAPE||k==SDLK_BACKSPACE))){stop();return true;}
    if(scene==Result&&k==SDLK_RETURN){
        if((watch||(winner>=0&&team(0)==team(winner)))&&++chapter==int(activePack().chapters.size()))stop();else play();
        return true;
    }
    return false;
}
void advance(){
    if(!firm::modded||scene!=Round)return;
    auto& a=activePack();
    if(frame>0&&frame%(60*a.period)==0){
        drop={640,244,a.delivery,280};burst(640,244,gold,a.item,9);
        nextEvent=frame+1;
    }
}
void draw(){
    if(!firm::modded||scene!=Round)return;
    auto& a=activePack();
    if(frame<90||evTime>200){
        stripe(271,86,738,56,ink);
        label(frame<90?to_string(chapter+1)+" / "+to_string(a.chapters.size())+"   "+a.chapters[chapter].dialogue:a.event,640,113,24,gold,1,0,695);
    }
}
}
