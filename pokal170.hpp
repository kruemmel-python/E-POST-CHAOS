#pragma once
namespace wed {
string tx(string,string);
bool store();
namespace league {
struct Club {
    int captain=0,sub=0,points=0,wins=0,draws=0,margin=0,injury=0,contract=8,cash=35,stadium=1,fans=1,sponsor=0;
    template<class F> void visit(F f){
        for(int* v:{&captain,&sub,&points,&wins,&draws,&margin,&injury,&contract,&cash,&stadium,&fans,&sponsor})f(*v);
    }
};
const char* clubs[]={"Briefgewitter","AC Porto","FC Fristlos","Sportfreunde Stau","Lok Locher","SV Büroschlaf",
    "Torpedo Toner","Blau-Weiß Fax","Dynamo Drucker","Real Retour","SC Kaffeepause","Union Überzeit"};
struct Season {
    int year=1,game=0,sport=0,champ=-1,cup=-1;
    int order[12]{},knockout[8]{};
    Club team[12]{};
    string news;
    Season(){for(int i=0;i<12;i++){order[i]=i;team[i].captain=i;team[i].sub=i+12;}}
    int player(int id)const{auto& c=team[id];return c.injury||!c.contract?c.sub:c.captain;}
    template<class F> void visit(F f){
        for(int* v:{&year,&game,&sport,&champ,&cup})f(*v);
        for(auto& i:order)f(i);
        for(auto& i:knockout)f(i);
        for(auto& c:team)c.visit(f);
    }
    void write(std::ostream& out){visit([&](int& i){out<<i<<" ";});out<<"\n";}
    bool read(std::istream& in){
        bool good=true;
        visit([&](int& i){if(!(in>>i)||i < -100000||i>10000000)good=false;});
        if(!good||year<1||unsigned(game)>36||unsigned(sport)>12||champ< -1||champ>=12||cup< -1||cup>=12)return false;
        bool seen[12]{},staff[castSize]{};
        for(int i:order){if(unsigned(i)>=12||seen[i])return false;seen[i]=true;}
        for(int i:knockout)if(unsigned(i)>=12)return false;
        for(auto& c:team){
            if(unsigned(c.injury)>2||unsigned(c.contract)>20||unsigned(c.cash)>1000000||unsigned(c.stadium)>10||
                c.stadium<1||unsigned(c.sponsor)>2||unsigned(c.fans)>10000||unsigned(c.points)>15||unsigned(c.wins)>5||unsigned(c.draws)>5)return false;
            for(int i:{c.captain,c.sub}){if(unsigned(i)>=castSize||staff[i])return false;staff[i]=true;}
        }
        return true;
    }
    std::pair<int,int> fixture(int offset=0)const{
        int n=game+offset;
        if(n>=30){int j=n==36?0:n>=34?(n-34)*2:(n-30)*2;return {knockout[j],knockout[j+1]};}
        int base=(n%6)/3*6,j=n%3,r=n/6;
        int a=order[base+(j?(r+j)%5:5)],b=order[base+(r+5-j)%5];
        if((r+j)%2)std::swap(a,b);
        return {a,b};
    }
    std::array<int,6> table(int division)const{
        std::array<int,6> ids{};std::copy_n(order+6*division,6,ids.begin());
        std::stable_sort(ids.begin(),ids.end(),[&](int a,int b){
            return team[a].points!=team[b].points?team[a].points>team[b].points:team[a].margin>team[b].margin;
        });return ids;
    }
    void finish(int win,int diff){
        auto [a,b]=fixture();bool draw=win<0&&game<30;
        int victor=win==0?a:win==1?b:diff?diff>0?a:b:min(a,b);
        for(int i:{a,b}){
            auto& c=team[i];bool won=i==victor&&!draw;
            if(game<30){c.points+=draw?1:won?3:0;c.wins+=won;c.draws+=draw;c.margin+=i==a?diff:-diff;}
            c.cash=min(1000000,c.cash+1+c.stadium+c.fans/10+(c.sponsor==1?3:c.sponsor==2&&won?7:0));
            c.fans=clamp(c.fans+(won?3:draw?1:-1),0,10000);
            if(c.injury)--c.injury;
            else if(c.contract){--c.contract;if(!won&&abs(diff)>=10)c.injury=2;}
            if(!c.contract&&c.cash>=9){c.cash-=9;c.contract=8;}
        }
        news=draw?tx("Unentschieden","Draw"):string(clubs[victor])+tx(" gewinnt"," wins");
        if(game>=30)knockout[game==36?0:game>=34?game-34:game-30]=victor;
        if(++game==30){
            for(int j:{0,1}){
                auto t=table(j);std::copy(t.begin(),t.end(),order+6*j);
                for(int i=0;i<4;i++)knockout[2*i+j]=t[j?3-i:i];
            }
            champ=order[0];
        }
        if(game==37){
            cup=victor;std::swap(order[5],order[6]);++year;game=0;
            for(auto& c:team)c.points=c.wins=c.draws=c.margin=0;
            news=tx("Meister  ","Champions  ")+clubs[champ]+"   /   "+tx("Pokal  ","Cup  ")+clubs[cup];
        }
    }
    string manage(int id,int action,int recruit){
        Club& c=team[id];
        int cost[]={12,9,20+3*c.stadium,0,6};
        if(c.cash<cost[action])return tx("Vereinskasse zu klein","Insufficient funds");
        if(action==0){
            for(auto& v:team)if(recruit==v.captain||recruit==v.sub)return tx("Bereits unter Vertrag","Already signed");
            c.sub=c.captain;c.captain=recruit;c.contract=8;c.injury=0;
        }else if(action==1){
            if(c.contract>12)return tx("Vertrag läuft noch","Contract still active");
            c.contract+=8;
        }else if(action==2){
            if(c.stadium==10)return tx("Ausgebaut","Fully upgraded");
            ++c.stadium;
        }else if(action==3)c.sponsor=(c.sponsor+1)%3;
        else c.fans=min(10000,c.fans+5);
        c.cash-=cost[action];return tx("Verein aktualisiert","Club updated");
    }
};
// Independent simulations run in child processes. Each emits one bounded
// timeline on its own pipe. A cancelled matchday commits no partial points.
struct Timeline {
    int scores[61][2]{},winner=-2,diff=0;
};
constexpr wchar_t flag[]=L" --epc-fixture ";
bool workerMode(){return wcsstr(GetCommandLineW(),flag)!=nullptr;}
int worker(){
    HANDLE output=GetStdHandle(STD_OUTPUT_HANDLE);
    if(GetFileType(output)!=FILE_TYPE_PIPE)return 10;
    std::wistringstream args(wcsstr(GetCommandLineW(),flag)+std::size(flag)-1);
    int left,right,event,map;unsigned seed;
    if(!(args>>left>>right>>event>>map>>seed)||unsigned(left)>=castSize||unsigned(right)>=castSize||
       unsigned(event)>12||unsigned(map)>=arenaCount||left==right)return 11;
    rng.seed(seed);slot[0]=left;slot[1]=right;mode[0]=mode[1]=3;mode[2]=mode[3]=0;cpuShow=true;
    opt={};opt.difficulty=6;opt.rule=event?DeskGames:Clocked;opt.seconds=30;opt.stage=map;
    opt.hazards=opt.chaos=opt.expanded=true;modi::sportPick=event-1;
    begin();
    Timeline log;
    for(int i=1;i<=60;i++){
        for(int steps=0;scene==Round&&frame<30*i&&steps<5000;steps++){Keys keys[4]{};tick(keys);}
        for(int j:{0,1})log.scores[i][j]=event?run.shift.room.cash[j]:run.stats[j].kos-run.stats[j].falls;
    }
    for(int i=0;i<6000&&scene==Round;i++){Keys keys[4]{};tick(keys);}
    if(scene!=Result)return 12;
    log.winner=winner;log.diff=run.stats[0].hits-run.stats[1].hits;
    DWORD size=0;
    return WriteFile(output,&log,sizeof(log),&size,nullptr)&&size==sizeof(log)?0:13;
}
struct Match {
    HANDLE process=nullptr,pipe=nullptr;
    Timeline timeline;
    void close(){
        if(process)CloseHandle(process);
        if(pipe)CloseHandle(pipe);
        process=pipe=nullptr;
    }
    ~Match(){close();}
    bool spawn(int a,int b,int sport,int venue,unsigned seed){
        wchar_t exe[32768]{};auto n=GetModuleFileNameW(nullptr,exe,std::size(exe));
        if(!n||n>=std::size(exe))return false;
        std::wstring cmd=L"\""+std::wstring(exe)+L"\""+flag+std::to_wstring(a)+L" "+std::to_wstring(b)+L" "+
            std::to_wstring(sport)+L" "+std::to_wstring(venue)+L" "+std::to_wstring(seed);
        HANDLE output=nullptr;
        SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};
        if(!CreatePipe(&pipe,&output,&sa,4096))return false;
        SetHandleInformation(pipe,HANDLE_FLAG_INHERIT,0);
        STARTUPINFOW st{};st.cb=sizeof(st);st.dwFlags=STARTF_USESTDHANDLES|STARTF_USESHOWWINDOW;
        st.wShowWindow=SW_HIDE;st.hStdOutput=output;
        PROCESS_INFORMATION pi{};
        bool ok=CreateProcessW(exe,cmd.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,nullptr,&st,&pi);
        CloseHandle(output);
        if(!ok)return false;
        CloseHandle(pi.hThread);process=pi.hProcess;return true;
    }
    int poll(){
        if(!process)return 1;
        DWORD status=0;
        if(!GetExitCodeProcess(process,&status))return -1;
        if(status==STILL_ACTIVE)return 0;
        DWORD size=0,bytes=0;
        if(status||!PeekNamedPipe(pipe,nullptr,0,nullptr,&bytes,nullptr)||bytes!=sizeof(timeline)||
           !ReadFile(pipe,&timeline,sizeof(timeline),&size,nullptr)||size!=sizeof(timeline)||
           timeline.winner < -1||timeline.winner>1)return -1;
        close();return 1;
    }
};
Match matches[6];
bool live=false,follow=true;
int focus=0,clock=0,goals[6][2]{};
Uint64 started=0;
void cancel(){live=false;for(auto& m:matches)m.close();}
bool start(Season& s){
    cancel();
    if(s.game>=30||s.game%6)return false;
    clock=focus=0;started=SDL_GetTicks();
    for(int i=0;i<6;i++){
        goals[i][0]=goals[i][1]=0;
        auto [a,b]=s.fixture(i);
        if(!matches[i].spawn(s.player(a),s.player(b),s.sport,((s.game+i)*17+s.year*13)%arenaCount,
            170007u*unsigned(s.year)+s.game+i)){cancel();return false;}
    }
    live=true;return true;
}
bool step(Season& s){
    if(!live||s.game>=30||s.game%6){cancel();return false;}
    if(clock==0)for(auto& m:matches){
        int result=m.poll();
        if(result<0||SDL_GetTicks()-started>30000){cancel();return false;}
        if(!result)return true;
    }
    if(++clock%15)return true;
    for(int i=0;i<6;i++)for(int j:{0,1}){
        int score=matches[i].timeline.scores[clock/15][j];
        if(follow&&goals[i][j]!=score)focus=i;
        goals[i][j]=score;
    }
    if(clock==900){
        auto backup=s;
        for(auto& m:matches)s.finish(m.timeline.winner,m.timeline.diff);
        cancel();if(!store()){s=backup;return false;}
    }
    return true;
}
}
}
