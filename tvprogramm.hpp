#pragma once
namespace online::tv {
void seedShift(){
    const auto& d=hub::firm::data;
    shift={};shift.budget=clamp(d.budget,0,100000000);shift.staff=clamp(d.staff,1,100);
    shift.morale=clamp(d.morale,0,100);shift.stock=clamp(d.stock,0,100);shift.machines=clamp(d.machines,1,100);
}
}
namespace hub::broadcast::marathon {
namespace fs=std::filesystem;
enum Series {Short,Full,All,Sport,Storyline,League,World,City,Personal,SeriesCount};
const char* titles[]={"Feierabendrunde","Komplettprogramm","Absolute Eskalation","Büro-Olympiade","Kampagnen","Bundesliga","Weltmeisterschaft","Firmenstadt","Mein Programm"};
enum Kind {Match,Campaign,Discipline,Season,CupGame,Exercise,Mini,Arcade,Week,Large};
struct Entry {Kind kind;int id,sub=0;};
constexpr int chapters[]={11,15,25,30,40,60,60};
static_assert(RuleCount==100&&castSize==100&&arenaCount==100);
constexpr int permutations=4950*RuleCount*arenaCount;
struct State {
    int pos=0,skip=0,fault=0,champ=-1,visits[3][100]{},points[100]{},tree[63]{};
    int list[16]{},count=0,best[3]{};
    wed::league::Season league;
    template<class F> void fields(F fn){
        fn(pos);fn(skip);fn(fault);fn(champ);fn(count);
        for(auto& n:list)fn(n);
        for(auto& n:best)fn(n);
        for(auto& row:visits)for(auto& n:row)fn(n);
        for(auto& n:points)fn(n);
        for(auto& n:tree)fn(n);
    }
} st;
int series=Short,custom=0;
bool menu=false,on=false,net=false,paused=false,trial=false;
int ticks=0,stale=0,previousFrame=-999,doneAt=-1,oldChapter=0,oldSport=-1;
bool storyFlags[7]{};
Entry entry{Match,0};
string status;
vector<Entry> jobs;
fs::path location(int id){return saveFile.parent_path()/("TV200-"+to_string(id)+".txt");}
vector<Entry> program(int id,const State& state){
    vector<Entry> out;
    if(id==Short)return {{Match,Classic},{Discipline,8},{Exercise,67},{Mini,3},{Campaign,6,4},{Exercise,74},{Match,Chief}};
    if(id==Personal){for(int i=0;i<state.count;i++)out.push_back({Match,state.list[i]});return out;}
    if(id==Full){
        for(int i=0;i<RuleCount;i++)out.push_back({Match,i});
        for(int i=1;i<6;i++)out.push_back({Match,Tour,i});
        for(int i=0;i<8;i++)out.push_back({Large,i});
    }
    if(id==Full||id==Sport){
        out.push_back({Match,Olympics});
        for(int i=0;i<12;i++)out.push_back({Discipline,i});
    }
    if(id==Full||id==Storyline)for(int i=0;i<7;i++)
        for(int j=0;j<chapters[i];j++)out.push_back({Campaign,i,j});
    if(id==Full||id==League)for(int i=0;i<37;i++)out.push_back({Season,i});
    if(id==Full||id==City){
        for(int i=0;i<10;i++)out.push_back({Mini,i});
        for(int i=0;i<3;i++)out.push_back({Arcade,i});
        for(int i=0;i<100;i++)out.push_back({Exercise,i});
        out.push_back({Week,0});
    }
    if(id==Full||id==World)for(int i=0;i<181;i++)out.push_back({CupGame,i});
    return out;
}
int total(){return series==All?permutations:int(jobs.size());}
Entry atIndex(int i){return series==All?Entry{Match,i%RuleCount}:jobs[i];}
std::pair<int,int> pairAt(int n){
    int i=0;while(n>=99-i)n-=99-i++;
    return {i,i+n+1};
}
bool read(State& v,int id,std::istream& f){
    int version=-1,type=-1;
    if(!(f>>version>>type)||version!=200||type!=id)return false;
    v.fields([&](int& n){f>>n;});
    if(!f||v.count<0||v.count>16||v.champ< -1||v.champ>=100||v.skip<0||v.fault<0||v.pos<0||
       v.pos>(id==All?permutations:int(program(id,v).size()))||v.skip>v.pos||v.fault>v.pos-v.skip)return false;
    for(auto& row:v.visits)for(int n:row)if(unsigned(n)>1)return false;
    for(int n:v.best)if(n<0)return false;
    for(int n:v.tree)if(unsigned(n)>=100)return false;
    for(int n:v.points)if(unsigned(n)>9)return false;
    for(int n:v.list)if(unsigned(n)>=RuleCount)return false;
    string extra;return v.league.read(f)&&!(f>>extra);
}
void write(State& v,int id,std::ostream& f){
    f<<200<<" "<<id<<" ";v.fields([&](int n){f<<n<<" ";});v.league.write(f);
}
bool saveProgress(){
    if(net||saveFile.empty())return true;
    auto path=location(series),tmp=path;tmp+=".tmp";
    std::ofstream out(tmp);write(st,series,out);out.close();
    if(out&&MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return true;
    status="Speichern fehlgeschlagen";return false;
}
bool locked=false;
void open(int id,bool reset=false){
    series=id;menu=true;status.clear();locked=false;
    if(!reset){
        st={};
        if(!saveFile.empty()){
            std::ifstream in(location(id));State next;
            if(in){if(read(next,id,in))st=next;else{status="Speichern fehlgeschlagen";locked=true;}}
        }
    }else{
        State next;
        if(id==Personal){next.count=st.count;std::copy_n(st.list,16,next.list);}
        st=next;
    }
    jobs=program(id,st);
}
string title(Entry e){
    switch(e.kind){
        case Match:return rules[e.id];
        case Campaign:return language::translate("Kampagne")+" "+to_string(e.id+1)+"   /   "+to_string(e.sub+1);
        case Discipline:return modi::sportNames[e.id];
        case Season:return language::translate("Bundesliga")+" "+to_string(e.id+1);
        case CupGame:return language::translate("Weltmeisterschaft")+" "+to_string(e.id+1);
        case Exercise:return campus::tasks[e.id];
        case Mini:return campus::games160::titles[e.id];
        case Arcade:return std::array<string,3>{"Pakete fangen","Toner ausweichen","Sortierband"}[e.id];
        case Week:return "Firmenstadt";
        case Large:return language::translate("Großkampf")+" / "+rules[gross::variants[e.id]];
    }
    return {};
}
// 25 groups of four. The group winners and seven strongest runners-up qualify.
std::pair<int,int> bracket(const State& v,int n){
    if(n<150){
        constexpr int fixtures[][2]={{0,1},{2,3},{0,2},{1,3},{0,3},{1,2}};
        int first=n/6*4;return {first+fixtures[n%6][0],first+fixtures[n%6][1]};
    }
    int base=(n-150)*2;return {v.tree[base],v.tree[base+1]};
}
void award(State& v,int n,int victor){
    auto [one,two]=bracket(v,n);
    if(n<150){
        v.points[one]+=victor==one?3:victor<0;
        v.points[two]+=victor==two?3:victor<0;
        if(n!=149)return;
        auto better=[&](int l,int r){return v.points[l]!=v.points[r]?v.points[l]>v.points[r]:l<r;};
        int second[25]{};
        for(int i=0;i<25;i++){
            int g[]={4*i,4*i+1,4*i+2,4*i+3};
            std::sort(g,g+4,better);v.tree[i]=g[0];second[i]=g[1];
        }
        std::sort(second,second+25,better);std::copy_n(second,7,v.tree+25);
    }else{
        v.tree[n-150+32]=victor;
        if(n==180)v.champ=victor;
    }
}
// Shared film codec, separate files. Never overwrite the five personal studio slots.
fs::path screenPath(int i){return saveFile.parent_path()/("TV200-"+to_string(series)+"-"+to_string(i)+".epcr");}
int clip=0,still=0,lastScore=0;
float lastX[2]{};
void archiveClip(){
    if(net||studio::tape.id!=desk::sheet.id||studio::tape.cuts.empty()||saveFile.empty())return;
    int score[]={studio::tape.combo,studio::tape.falls,run.stats[0].hits+run.stats[1].hits};
    for(int i=0;i<3;i++)if(score[i]>st.best[i]){
        auto original=std::move(studio::tape);
        int point=original.cuts.back(),lo=max(0,point-90),hi=min(int(original.frames.size()),point+58);
        studio::tape={};
        studio::tape.frames.assign(original.frames.begin()+lo,original.frames.begin()+hi);
        studio::tape.cuts.push_back(point-lo);
        if(studio::save(screenPath(i)))st.best[i]=score[i];
        studio::tape=std::move(original);
    }
}
int modeId=0;
struct TeamRank {
    int id=0,group=0,wins=0;
    int score()const{return group+3*wins;}
};
using Table=std::array<TeamRank,10>;
Table standings(const State& v,int finished){
    Table ranks{};
    for(int k=0;k<100;k++){
        auto& row=ranks[k%10];row.id=k%10;row.group+=v.points[k];
    }
    for(int i=0;i<clamp(finished-150,0,31);i++)++ranks[v.tree[32+i]%10].wins;
    std::sort(ranks.begin(),ranks.end(),[](const TeamRank& l,const TeamRank& r){
        if(l.score()!=r.score())return l.score()>r.score();
        if(l.wins!=r.wins)return l.wins>r.wins;
        return l.id<r.id;
    });
    return ranks;
}
int champion=-1,squad=-1;
fs::path lastProfile;
bool tableOpen=false;
int wmPlayed(){return clamp(st.pos-(total()-181),0,181);}
void remember(){
    auto ranks=standings(st,181);
    champion=st.champ;squad=ranks.front().id;lastProfile=saveFile;
    std::ofstream out(saveFile.parent_path()/"TV200-WM.txt",std::ios::app);
    out<<champion<<" "<<roles[champion].name<<"   /   Team "<<squad+1;
    for(auto row:ranks)out<<"   "<<row.id+1<<"="<<row.score();
    out<<"\n";
    auto file=saveFile.parent_path()/"TV200-Pokal.txt",tmp=file;tmp+=".tmp";
    std::ofstream cup(tmp);cup<<champion<<" "<<squad<<"\n";cup.close();
    if(!out||!cup||!MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
        status="Speichern fehlgeschlagen";
}
void trophy(int who,float x,float y){
    if(saveFile.empty())return;
    if(lastProfile!=saveFile){
        lastProfile=saveFile;champion=squad=-1;
        std::ifstream in(saveFile.parent_path()/"TV200-Pokal.txt");
        int a,b;
        if(in>>a>>b&&unsigned(a)<100&&unsigned(b)<10){champion=a;squad=b;}
    }
    if(who!=champion&&who%10!=squad)return;
    C tint=who==champion?gold:0x65efda;
    for(int d:{-1,1}){disc(x+15*d,y-6,9,10,tint);oval(x+15*d,y-6,5,6,ink);}
    box(x-4,y+2,8,17,tint);box(x-15,y+17,30,7,tint);disc(x,y-5,15,16,tint);
    box(x-17,y-21,34,5,milk);star(x,y-5,8,ink,5);
    label(who==champion?language::translate("Sieg"):language::translate("Team")+" "+to_string(squad+1),x,y+36,15,tint,1,0,93);
}
void scoreboard(){
    auto table=standings(st,wmPlayed());
    box(68,107,1145,481,ink);
    label(language::translate("Weltmeisterschaft")+"    /    "+to_string(wmPlayed())+" / 181",350,141,25,gold,1);
    label("Tab   /   "+language::translate("Zurück"),1028,141,20,pale,1);
    int champ=st.champ;
    actor(champ>=0?champ:table[0].id,271,369,1.71f,1,0,0,0,false,true);
    label(champ>=0?roles[champ].name:language::translate("Tabelle"),271,413,25,milk,1,0,355);
    label(language::translate("Team")+" "+to_string(table[0].id+1)+"   •   "+to_string(table[0].score())+" "+language::translate("Punkte"),271,464,23,gold,1);
    label("Team",588,188,19,pale,1);label("K. o.",935,188,19,pale,1);label("Punkte",1087,188,19,pale,1);
    for(int n=0;n<10;n++){
        auto row=table[n];float top=220+35*n;C color=n?milk:gold;
        box(484,top-14,646,30,n%2?0x253453:0x192940);
        label(to_string(n+1)+".",510,top,16,pale,1);
        label(to_string(row.id+1),586,top,19,color,1);
        box(650,top-5,215*row.score()/max(1,table[0].score()),10,n?0x54d8cb:gold);
        label(to_string(row.wins),935,top,19,color,1);
        label(to_string(row.score()),1087,top,19,color,1);
    }
}
// Probe actual input/actions separately from frame progress, so a moving clock
// cannot mask two dormant fighters. A respawn or stun is not an idle interval.
struct Watch {
    int idle[2]{},attacks[2]{},noContact=0,previous=-1;
    bool attacking[2]{},sampled[2]{};
    float px[2]{},py[2]{};
    std::array<int,6> progress[2]{};
    int previousTimer[4]{},previousPower[4]{},previousWall[4]{};
    bool stalled(int score){
        bool both=true,fortified=false;
        if(rule==Defense||rule==Zombie){
            // A successful installation consumes the build input immediately.
            // Count new barricades, repairs and actual shots, never a ticking cooldown.
            auto& field=run.shift.field;
            for(int j=0;j<4;j++){
                fortified|=field.marker[j]>previousWall[j]||field.power[j]>previousPower[j]||
                    (rule==Defense&&field.timer[j]>previousTimer[j]);
                previousWall[j]=field.marker[j];previousPower[j]=field.power[j];previousTimer[j]=field.timer[j];
            }
        }
        for(int i=0;i<2;++i){
            auto& f=p[i];bool combatant=f.mode&&f.hp>0&&!f.wait;
            both&=combatant;
            // Karts, paddles and autonomous vehicles integrate positions directly.
            // Throwing and rhythm disciplines can be played entirely at rest.
            auto& sport=run.shift.room;
            std::array<int,6> current{run.stats[i].points,run.stats[i].hits,run.stats[i].falls,
                rule==DeskGames?sport.cash[i]:0,rule==DeskGames?sport.tail[i]:0,rule==DeskGames?sport.tools[i]:0};
            bool displaced=abs(f.x-px[i])>4||abs(f.y-py[i])>4;
            bool activity=sampled[i]&&(displaced||current!=progress[i]);
            if(!sampled[i]||displaced){px[i]=f.x;py[i]=f.y;}
            sampled[i]=true;progress[i]=current;
            bool action=activity||(sampled[i]&&fortified)||f.attack||f.guarding||f.roll||f.held||f.stun||f.grapple>=0||f.charge||
                abs(f.vx)>12||abs(f.vy)>12||f.ai.special||f.ai.hit||f.ai.heavy||f.ai.jump;
            idle[i]=combatant&&!action?idle[i]+1:0;
            if(f.attack&&!attacking[i])++attacks[i];
            attacking[i]=f.attack>0;
        }
        if(!both||score!=previous){noContact=0;attacks[0]=attacks[1]=0;}
        else ++noContact;
        previous=score;
        return (idle[0]>900&&idle[1]>900)||
            (modeId==Clocked&&noContact>1200&&attacks[0]>=12&&attacks[1]>=12);
    }
} watch;

void launch(){
    if(st.pos>=total())return;
    if(!online::tv::allowed())return;
    entry=atIndex(st.pos);auto [kind,id,sub]=entry;
    watch={};tableOpen=false;
    on=true;menu=false;paused=false;doneAt=-1;played=false;ticks=stale=still=lastScore=0;previousFrame=-999;
    oldSport=modi::sportPick;oldChapter=chapter;
    int left=st.pos%100,right=(left+37)%100,venue=st.pos%100;
    if(kind==Large){
        bool humans[8]{};int seats[8];for(int i=0;i<8;i++)seats[i]=(id*8+i)%castSize;
        gross::begin(seats,humans,gross::variants[id],venue,3,60);panel=0;return;
    }
    if(kind==Mini||kind==Exercise||kind==Week||kind==Arcade){
        if(firm::testing||online::inRoom()){on=false;menu=true;return;}
        campus::control::openConsole(29);campus::control::keyboard(false);trial=true;
        panel=29;
        if(kind==Mini)campus::games160::start(id,true);
        if(kind==Arcade){panel=42;campus::arcadeMode=id;campus::until=t+1.44f;campus::points=0;campus::autoWalk=true;campus::column=id==1?(campus::lineId+1)%5:id==2?campus::lineId%3:campus::lineId;}
        if(kind==Exercise){
            panel=36;campus::room(id);campus::actorId=id;campus::world.errand=-1;campus::world.resultLine.clear();campus::interact(true);
            if(panel==42){campus::autoWalk=true;campus::until=t+1.44f;campus::column=campus::lineId%3;}
        }
        return;
    }
    modeId=id;
    if(series==All){
        auto pair=pairAt(st.pos/10000);left=pair.first;right=pair.second;
        venue=(st.pos/100+id)%100;
    }
    if(kind==Discipline){modeId=DeskGames;modi::sportPick=id;}
    else modi::sportPick=-1;
    if(kind==Campaign){
        modeId=Story;
        if(id==6){
            modeId=wed::missionRule(sub);right=wed::enemyId(sub);venue=wed::venueId(sub);
            if(modeId==DeskGames)modi::sportPick=sub/5;
        }
    }
    if(kind==Season){
        auto [one,two]=st.league.fixture();
        left=st.league.player(one);right=st.league.player(two);modeId=Clocked;
    }
    if(kind==CupGame){
        auto pair=bracket(st,id);left=pair.first;right=pair.second;modeId=Clocked;
    }
    if(left==right)left=(left+1)%100;
    if(net){
        if(series==World)online::tv::match=id;
        venue=(venue+max(0,online::tv::choice()-1))%arenaCount;
        online::tv::next((st.pos+1)%arenaCount);
    }
    keep(201);cpuShow=true;a=left;b=right;
    mode[0]=mode[1]=3;mode[2]=mode[3]=0;slot[0]=a;slot[1]=b;
    opt={};opt.stage=venue;opt.rule=modeId;opt.seconds=30;opt.difficulty=8;opt.music=saved.music;
    opt.expanded=opt.chaos=opt.hazards=true;chapter=modeId==Tour?sub:0;
    bool* flags[]={&modi::preview,&modi::secondStory,&modi::thirdStory,&modi::fourthStory,&modi::fifthStory,&modi::sixthStory,&modi::launchDay};
    for(int i=0;i<7;i++){storyFlags[i]=*flags[i];*flags[i]=kind==Campaign&&id==i&&i<6;}
    modi::prepare(false,true);modi::preview=true;
    if(kind==Campaign&&id<6){
        auto& d=modi::demo;
        int* field[]={&d.mission,&d.second.chapter,&d.third.chapter,&d.fourth.chapter,&d.fifth.chapter,&d.sixth.chapter};
        *field[id]=sub;modi::decision=sub%2;
    }
    begin();
    if(!net&&kind==Match&&p[0].mode&&p[1].mode)for(int i=0;i<2;++i)
        p[i].combatStyle=campus::stadt::zeitung::styleFor(p[i].k,p[1-i].k);
    if(kind==Campaign&&id==6)wed::prepare(sub);
}

void cleanup(){
    if(trial){
        campus::games160::running=false;
        campus::control::closeConsole();trial=false;
    }else if(entry.kind==Large)gross::stop();
    else if(returnTo==201){
        modi::restore();leave();
        bool* flags[]={&modi::preview,&modi::secondStory,&modi::thirdStory,&modi::fourthStory,&modi::fifthStory,&modi::sixthStory,&modi::launchDay};
        for(int i=0;i<7;i++)*flags[i]=storyFlags[i];
    }
    chapter=oldChapter;modi::sportPick=oldSport;on=false;paused=false;panel=29;scene=Lobby;menu=true;
}
void endHost(){
    if(net){online::tv::stop();panel=0;net=false;menu=false;}
}
void endEntry(int reason){
    if(reason==1)st.skip++;
    if(reason==2)st.fault++;
    if(reason||entry.kind==CupGame||entry.kind==Campaign){
        if(!saveFile.empty()&&!net){
            std::ofstream out(saveFile.parent_path()/"TV200.tsv",std::ios::app);
            out<<series<<'\t'<<st.pos<<'\t'<<entry.kind<<'\t'<<entry.id<<'\t'<<entry.sub<<'\t'<<reason<<'\t'<<ticks;
            if(returnTo==201)out<<'\t'<<roundKey<<'\t'<<stage<<'\t'<<frame<<'\t'<<winner<<'\t'<<p[0].k<<'\t'<<p[1].k<<'\t'<<run.stats[0].hits<<'\t'<<run.stats[1].hits;
            if(reason==2)out<<"\t"<<stale<<"\t"<<still<<"\t"<<watch.idle[0]<<"\t"<<watch.idle[1]<<"\t"<<watch.attacks[0]<<"\t"<<watch.attacks[1]<<"\t"<<watch.noContact;
            out<<"\n";
        }
    }
    if(!reason&&returnTo==201){
        archiveClip();
        st.visits[0][modeId]=1;st.visits[1][stage]=1;
        for(auto& actor:p)if(actor.mode&&unsigned(actor.k)<castSize)st.visits[2][actor.k]=1;
        if(entry.kind==Season)st.league.finish(winner,run.stats[0].hits-run.stats[1].hits);
        if(entry.kind==CupGame){
            int victor=winner==0?a:winner==1?b:-1;
            if(victor<0&&entry.id>=150)victor=run.stats[0].hits==run.stats[1].hits?min(a,b):run.stats[0].hits>run.stats[1].hits?a:b;
            award(st,entry.id,victor);
        }
        if(!net&&winner>=0&&winner<2&&p[0].mode&&p[1].mode&&p[0].k!=p[1].k)
            campus::stadt::zeitung::match(p[winner].k,p[1-winner].k);
    }
    bool broken=reason&&(entry.kind==CupGame||entry.kind==Season);
    cleanup();
    if(broken){
        // Later fixtures depend on this result. A skipped match cannot advance the bracket.
        st.skip-=reason==1;st.fault-=reason==2;status="Noch einmal?";endHost();return;
    }
    ++st.pos;
    if(net&&series==World&&st.pos==total()&&st.champ>=0){
        online::tv::champion=st.champ;
        auto& cycle=online::tv::cycle;cycle=cycle==99999999?1:cycle+1;
        st={};launch();return;
    }
    if(st.pos==total()&&st.champ>=0&&!saveFile.empty()){
        remember();tableOpen=true;
    }
    if(!saveProgress()||st.pos>=total()){endHost();return;}
    launch();
}
void advance(){
    online::tv::shiftTick();
    if(!on||paused)return;
    if(net&&!online::tv::allowed()){cleanup();endHost();return;}
    ++ticks;auto [kind,id,sub]=entry;
    if(doneAt>=0){if(ticks-doneAt>=140)endEntry(0);return;}
    if(kind==Mini){
        campus::games160::update();
        if(campus::games160::g.done)doneAt=ticks;
    }else if(kind==Week){
        for(int i=0;i<2;++i)campus::elapse();
        if(ticks==5040)doneAt=ticks;
    }else if(kind==Arcade){
        if(campus::points>=10)doneAt=ticks;
    }else if(kind==Exercise){
        if(ticks>=305){
            if(panel==36&&campus::world.resultLine.empty())endEntry(2);
            else endEntry(0);
        }
        return;
    }else if(kind==Large){
        if(!gross::active()){endEntry(2);return;}
        if(gross::winnerMask())doneAt=ticks;
    }else{
        if(scene==Round&&kind==Campaign&&id==6)wed::bossTick(sub);
        if(scene==Round&&modeId==Practice&&frame>=1200){
            endEntry(run.stats[0].hits+run.stats[1].hits?0:2);return;
        }
        if(scene==Round){
            stale=frame==previousFrame?stale+1:0;previousFrame=frame;
            int score=run.stats[0].hits+run.stats[1].hits+run.stats[0].falls+run.stats[1].falls+run.count;
            bool moving=false;
            for(int i=0;i<2;++i)if(p[i].mode&&abs(p[i].x-lastX[i])>4){moving=true;lastX[i]=p[i].x;}
            still=(moving||score!=lastScore)?0:still+1;lastScore=score;
            if(stale>600||still>3600||watch.stalled(score)){endEntry(2);return;}
        }
        if(scene==Result){
            report=winner>=0&&winner<4?roles[p[winner].k].name+"   /   "+language::translate("Sieg"):language::translate("Ergebnis");

            doneAt=ticks;
        }
    }
    if(ticks>max(60*300,limit+60*90)&&doneAt<0)endEntry(2);
}
bool resumeCup=false;
void host(){
    if(on||!online::tv::allowed())return;
    if(resumeCup&&online::tv::show==1&&series==World&&st.pos<181){
        resumeCup=false;net=true;launch();return;
    }
    resumeCup=false;
    series=online::tv::show==1?World:Full;st={};jobs=program(series,st);
    if(series==Full)jobs.resize(RuleCount);
    net=true;launch();
}
bool key(SDL_Keycode k){
    const bool back=k==SDLK_ESCAPE||k==SDLK_BACKSPACE;
    if(on){
        if(back){cleanup();endHost();}
        else if(k==SDLK_N)endEntry(1);
        else if(k==SDLK_SPACE&&!net&&returnTo==201&&(scene==Round||scene==Pause)){paused=!paused;scene=paused?Pause:Round;}
        else if(k==SDLK_RETURN&&doneAt>=0)endEntry(0);
        else if(k==SDLK_R&&scene==Result){startFilm();if(scene==Replay)doneAt=-1;}
        return true;
    }
    if(panel!=29)return false;
    if(!menu){if(k!=SDLK_M)return false;open(Short);return true;}
    if(tableOpen){
        if(k==SDLK_TAB||back||k==SDLK_M)tableOpen=false;
        return true;
    }
    if(k==SDLK_TAB&&(series==World||series==Full)){tableOpen=true;return true;}
    if(back||k==SDLK_M){menu=false;return true;}
    if(k==SDLK_H){
        for(int i=0;i<3;i++){
            int n=(clip+i)%3;
            if(st.best[n]&&studio::loadHighlight(screenPath(n))){
                clip=(n+1)%3;panel=13;menu=false;studio::playing=true;studio::supercut=false;studio::speed=1;return true;
            }
        }
        status="Keine Einträge";return true;
    }
    if(k==SDLK_DOWN||k==SDLK_UP)open((series+SeriesCount+(k==SDLK_DOWN?1:-1))%SeriesCount);
    if(series==Personal&&!locked){
        if(k==SDLK_LEFT||k==SDLK_RIGHT)custom=(custom+RuleCount+(k==SDLK_RIGHT?1:-1))%RuleCount;
        if((k==SDLK_SPACE&&st.count<16)||(k==SDLK_DELETE&&st.count)){
            if(k==SDLK_SPACE)st.list[st.count++]=custom;
            else st.count--;
            open(Personal,true);saveProgress();
        }
    }
    if(k==SDLK_F6){open(series,true);if(saveProgress())launch();}
    if(k==SDLK_RETURN&&!locked)launch();
    return true;
}
bool click(float u,float v){
    if(on)return true;
    if(!menu)return u>=410&&u<=880&&v>=562&&v<=604&&key(SDLK_M);
    if(tableOpen)return key(SDLK_TAB);
    if(u<570&&v>=122&&v<122+SeriesCount*49){open(int(v-122)/49);return true;}
    if(u>=570&&v>=502&&v<=580)key(u<906?SDLK_RETURN:SDLK_F6);
    return true;
}
void overlay(){
    if(!on)return;
    stripe(16,87,475,36,red);
    label("TV   "+to_string(st.pos+1)+" / "+to_string(total())+"    •    "+language::translate(title(entry)),251,105,19,milk,1,0,441);
    box(16,123,475*(st.pos+1.f)/total(),4,gold);
    if(scene==Result){
        stripe(150,613,980,76,ink);
        stripe(139,511,1002,46,ink);
        if(st.pos%3==0){
            label("TV    /    "+language::translate("Firmennews")+"    •    "+roles[p[0].k].name+"   "+to_string(run.stats[0].hits)+"   /   "+to_string(run.stats[1].hits)+"   "+roles[p[1].k].name,640,534,20,milk,1,0,938);
        }else{
            constexpr const char* ads[]={"KR Kaffee 9000 – Jetzt mit 300 % mehr Eskalation!","Drucker Leasing – Ein Papierstau pro Schicht garantiert.","Betriebsrat Premium – Weil auch Widerstand organisiert werden muss."};
            label(ads[st.pos/3%3],640,534,20,gold,1,0,938);
        }label(report,640,633,21,gold,1);
        if(st.pos+1<total())label(language::translate("Nächste Sendung")+"   /   "+language::translate(title(atIndex(st.pos+1))),640,667,20,milk,1);
        else label(titles[series],640,667,20,milk,1);
        if(entry.kind==CupGame&&entry.id==180)for(int i=0;i<16;i++)star(55+76*i,154+34*sin(i+t*6),11,gold);
    }else if(frame<0||frame%900<145){
        stripe(368,561,544,38,ink);
        label("Space   II    •    N   ›    •    ESC    ×",640,580,19,gold,1);
    }
}
bool draw(){
    if(on){
        if(entry.kind==Mini){campus::games160::draw();return true;}
        if(entry.kind==Week){
            auto& d=firm::data;
            label("Firmenstadt",640,174,42,gold,1);
            for(int i=0;i<100;i++){
                int count=0;for(auto& worker:campus::employees)count+=worker.room==i;
                int col=92+i%10*110,row=222+i/10*30;
                box(col,row,106,27,count?0x167974:0x273b57);label(to_string(i+1)+"    /    "+to_string(count),col+51,row+13,15,milk,1);
            }
            label(to_string(min(7,ticks/720+1))+" / 7     •     "+to_string(d.budget)+" €    •    "+language::translate("Moral")+" "+to_string(d.morale)+" %",640,555,23,milk,1);
            box(189,593,900*min(1.f,ticks/5040.f),7,gold);return true;
        }
    }
    if(!menu)return false;
    if(tableOpen){scoreboard();return true;}
    label("KI-Marathon",746,59,25,gold,1);
    for(int i=0;i<SeriesCount;++i){
        int top=122+i*49;stripe(70,top,462,44,series==i?gold:0x273b57);
        label(titles[i],300,top+22,21,series==i?ink:milk,1,0,432);
    }
    box(570,122,632,436,ink);
    label(titles[series],886,158,29,gold,1,0,590);
    label(to_string(st.pos-st.skip-st.fault)+" / "+to_string(total()),886,214,36,milk,1);
    box(620,248,530,7,0x35485a);
    if(total())box(620,248,530.f*st.pos/total(),7,gold);
    label(language::translate("Übersprungen")+" "+to_string(st.skip)+"    •    "+language::translate("Fehler")+" "+to_string(st.fault),886,285,18,pale,1);
    for(int i=0;i<3;i++){
        label(std::array<string,3>{"Spielmodi","Arenen","Figuren"}[i],686+200*i,330,18,pale,1);
        label(to_string(std::count(st.visits[i],st.visits[i]+100,1))+" / 100",686+200*i,361,22,milk,1);
    }
    if(series==Personal){
        label("‹   "+language::translate(rules[custom])+"   ›",886,410,20,gold,1,0,570);
        label("Space   +     •     Del   −     •     "+to_string(st.count)+" / 16",886,444,18,milk,1);
    }else if(st.pos<total())label(language::translate("Nächste Sendung")+"   •   "+language::translate(title(atIndex(st.pos))),886,423,21,gold,1,0,576);
    else if(st.champ>=0)label(language::translate("Ruhmeshalle")+"   /   "+roles[st.champ].name,886,423,22,gold,1,0,560);
    label("H    /    Highlights    •    "+to_string(st.best[0])+"    /    "+to_string(st.best[1])+"    /    "+to_string(st.best[2]),886,481,17,pale,1);
    stripe(594,505,288,48,gold);stripe(903,505,271,48,red);
    label("Enter   "+language::translate("Fortsetzen"),741,530,19,ink,1,0,270);
    label("F6   "+language::translate("Neustart"),1037,530,19,milk,1,0,249);
    string help="↑ ↓    •    ESC";
    if(series==World||series==Full)help+="    •    Tab   "+language::translate("Tabelle");
    label(status.empty()?help:status,640,620,19,gold,1);
    return true;
}
bool selfTest(){
    State v;auto all=program(Full,v);
    bool seen[100][100]{};
    for(int i=0;i<4950;i++){auto [l,r]=pairAt(i);if(l>=r||r>=100||seen[l][r])return false;seen[l][r]=true;}
    for(int i=0;i<100;i++)if(all[i].kind!=Match||all[i].id!=i)return false;
    for(int i=0;i<181;i++){
        auto [l,r]=bracket(v,i);if(l==r||l>=100||r>=100)return false;
        award(v,i,l);
    }
    auto table=standings(v,181);
    int sum=0;bool ranked[10]{};
    for(auto row:table){
        if(ranked[row.id])return false;
        ranked[row.id]=true;sum+=row.score();
    }
    if(sum!=181*3)return false;
    std::stringstream s;write(v,Full,s);State copy;
    if(!read(copy,Full,s)||copy.champ<0||copy.champ!=v.champ)return false;
    v.pos=-1;std::stringstream invalid;write(v,Full,invalid);
    return !read(copy,Full,invalid)&&program(Storyline,v).size()==241&&program(Sport,v).size()==13;
}
}
