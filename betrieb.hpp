#pragma once
// Included in hub. Only committed human rounds feed the long-term statistics.
namespace firm {
int side=0;
constexpr int size=castSize*4;
bool& modded=customSession;bool bad=false;
struct Ledger {
    int day=0,week=0,month=0,mask=0,weekMask=0,badges=0,hacker=0;
    int seconds=0,attempt=0,success=0,damage=0,combo=0,best=0,longest=0,invoice=0;
    int history=0,deskStyle=0,trim=0,paint=0,sparks=0,simDay=1,hour=0,stock=8,faults=0,morale=65,dirt=0;
    int count[size]{},tasks[8]{},clock[castSize]{},duels[castSize]{},loss[castSize]{},wins[castSize]{},
        heat[12*6]{},trend[20]{},bonds[castSize]{},paper[8]{},previous[8]{};
    template<class F> void visit(F f){
        for(int* v:{&day,&week,&month,&mask,&weekMask,&badges,&hacker,&seconds,&attempt,&success,&damage,&combo,&best,&longest,&invoice,&history,
             &deskStyle,&trim,&paint,&sparks,&simDay,&hour,&stock,&faults,&morale,&dirt})f(*v);
        for(auto& n:count)f(n);
        for(int j=0;j<castSize;j++)for(auto a:{clock,duels,loss,wins,bonds})f(a[j]);
        for(int j=0;j<8;j++)for(auto a:{tasks,paper,previous})f(a[j]);
        for(auto& n:heat)f(n);
        for(auto& n:trend)f(n);
    }
} data;
int copies(int k){int n=0;for(int j=0;j<4;j++)n+=data.count[k*4+j]>0;return n;}
int duplicate(){int n=0;for(int v:data.count)n+=max(0,v-1);return n;}
fs::path location(){return saveFile.parent_path()/"Firma.txt";}
bool store(){
    if(saveFile.empty()||bad||modded)return false;
    auto path=location(),tmp=path;tmp+=".tmp";
    std::ofstream out(tmp);out<<"EPC_FIRMA_1\n";data.visit([&](int& n){out<<n<<" ";});out<<"END\n";out.close();
    if(!out)return false;
    std::error_code ec;
    if(fs::is_regular_file(path,ec)&&!CopyFileW(path.c_str(),(path.wstring()+L".bak").c_str(),FALSE))return false;
    return MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
bool decode(fs::path path,Ledger& value){
    std::error_code ec;if(fs::file_size(path,ec)>32768||ec)return false;
    std::ifstream in(path);string tag;
    if(!(in>>tag)||tag!="EPC_FIRMA_1")return false;
    Ledger d;bool good=true;
    d.visit([&](int& n){if(!(in>>n)||n<0||n>1500000000)good=false;});
    if(!good||!(in>>tag)||tag!="END"||in>>tag||d.trim>4||d.paint>4||d.deskStyle>4||d.sparks>4||
       d.hour>7||d.stock>100||d.morale>100||d.faults>100||d.dirt>100||d.hacker>1||d.success>d.attempt)return false;
    for(int j=0;j<8;j++)if(d.paper[j]>7||d.previous[j]>7)return false;
    for(int j:d.bonds)if(j>20)return false;
    for(int j:d.count)if(j>1000000)return false;
    value=d;return true;
}
void load(){
    data={};std::error_code ec;bad=fs::exists(location(),ec)&&!decode(location(),data);
    wardrobe::hacker=data.hacker!=0;
}
string season;
void calendar(SYSTEMTIME now){
    int day=now.wYear*10000+now.wMonth*100+now.wDay;
    FILETIME ft{};SystemTimeToFileTime(&now,&ft);
    int week=int(((uint64_t(ft.dwHighDateTime)<<32)|ft.dwLowDateTime)/6048000000000ULL);
    if(data.day!=day){data.day=day;data.mask=0;std::fill_n(data.tasks,4,0);}
    if(data.week!=week){data.week=week;data.weekMask=0;std::fill_n(data.tasks+4,4,0);}
    if(data.month!=day/100){data.month=day/100;data.badges=0;}
    int y=now.wYear,a=y%19,b=y/100,c=y%100,h=(19*a+b-b/4-(b-(b+8)/25+1)/3+15)%30;
    int l=(32+2*(b%4)+2*(c/4)-h-c%4)%7,n=h+l-7*((a+11*h+22*l)/451)+114;
    season=now.wMonth==12?"Weihnachtspost":now.wMonth==10&&now.wDay>=25?"Geisterschicht":
        now.wMonth==4&&now.wDay==1?"April, April!":(now.wMonth==n/31&&now.wDay==n%31+1)?"Osterpost":"";
}
void date(){SYSTEMTIME now;GetLocalTime(&now);calendar(now);}
const int needs[]={20,5,3,1,1,1,10,1};
const string jobs[]={"20 Kaffee trinken","Fünf Schichten gewinnen","Chat-Bert dreimal besiegen","In unter 60 Sekunden siegen",
    "Mit Ralf ohne Spezial siegen","Ohne normalen Schlag siegen","Zehn verschiedene Arenen besuchen","300 % Stress überleben"};
struct Session {
    int id=-1,attacks=0,hits=0,stress=0,chain=0,basic=0,heat[72]{};
    std::unordered_map<unsigned,bool> used;
} current[4];
int pulse[4]{},vibrate[4]{};
void audit(const desk::Event& e){
    if(e.round!=desk::sheet.id||(e.effect!=desk::Start&&e.effect!=desk::Landed))return;
    int i=e.actor;
    if(e.effect==desk::Landed&&e.target>=0&&e.target<4){pulse[e.target]=e.tick;vibrate[e.target]=max(1,e.damage);}
    if(i<0||i>3||e.tick<0)return;
    auto& a=current[i];
    if(a.id!=e.round){a={};a.id=e.round;}
    if(e.effect==desk::Start&&e.serial){
        a.basic+=e.move==desk::Punch;
        if(e.move!=desk::Rescue&&e.move!=desk::Object){a.used[e.serial]=false;a.attacks++;}
    }
    if(e.effect!=desk::Landed||e.target<0||e.target>3)return;
    auto it=a.used.find(e.serial);
    if(it!=a.used.end()&&!it->second){a.hits++;it->second=true;}
    a.stress+=e.damage;a.chain=max(a.chain,p[i].combo>0?p[i].chain+1:1);
    auto& f=p[e.target];
    ++a.heat[clamp(int(f.x*12/1280),0,11)+12*clamp(int(f.y/106),0,5)];
}
string drawCard(unsigned seed){
    unsigned v=scramble(seed+173);
    int id=int(v%castSize)*4+(v%100<5?3:v%100<18?2:v%100<45?1:0);
    data.count[id]++;
    return "Karte  /  "+roles[id/4].name+"   "+to_string(id%4+1)+" von 4";
}
bool trade(int id){
    if(id<0||id>=size||data.count[id]||duplicate()<3+id%4)return false;
    int fee=3+id%4;
    for(int& v:data.count)while(v>1&&fee){v--;fee--;}
    data.count[id]=1;return true;
}
void award(int i,bool won,std::deque<string>& queue){
    if(bad||modded)return;
    date();auto& d=data;int k=p[i].k,seconds=(max(0,frame)+59)/60;
    d.clock[k]+=seconds;d.seconds+=seconds;d.longest=max(d.longest,seconds);
    if(won&&(!d.best||d.best>seconds))d.best=seconds;
    d.invoice=min(1400000000,d.invoice+shiftFX::damage);
    d.trend[d.history++%20]=won?2:winner<0?1:0;
    auto& a=current[i];bool tracked=a.id==desk::sheet.id;
    if(tracked){
        d.attempt+=a.attacks;d.success+=a.hits;d.damage+=a.stress;d.combo=max(d.combo,a.chain);
        for(int j=0;j<72;j++)d.heat[j]+=a.heat[j];
    }
    bool bert=false;
    for(int j=0;j<4;j++)if(p[j].mode&&enemy(i,j)){
        int rival=p[j].k;d.duels[rival]++;d.wins[rival]+=won;
        d.loss[rival]+=winner>=0&&team(j)==team(winner);
        bert|=rival==castSize-1&&won;
    }
    d.tasks[0]+=coffeeCups[i];d.tasks[1]+=won;d.tasks[2]+=bert;d.tasks[3]+=won&&frame<3600;
    d.tasks[4]+=won&&k==devId&&!skillsUsed[i];d.tasks[5]+=won&&(!tracked||!a.basic);
    d.tasks[6]|=1<<stage;d.tasks[7]+=maximumStress[i]>=300&&p[i].hp>0;
    for(int j=0;j<8;j++){
        int& mask=j<4?d.mask:d.weekMask;
        int n=j==6?std::popcount(unsigned(d.tasks[j])):d.tasks[j];
        if(!(mask&(1<<j))&&n>=needs[j]){
            mask|=1<<j;card.a[XP]+=j<4?80:200;queue.push_back(jobs[j]+"   ✓");
            queue.push_back(drawCard(roundKey+j+7));
        }
    }
    if(!season.empty()&&!d.badges&&won){d.badges=1;d.count[4*k+3]++;queue.push_back(season+"   /   Goldkarte!");}
    queue.push_back(drawCard(roundKey+card.a[Games]));
    if(card.a[Coffee]>=100&&card.a[Coffee]-coffeeCups[i]<100)queue.push_back("Kaffeegott in der Kantine freigeschaltet");
    if(!store())queue.push_back("Firmenakte konnte nicht gesichert werden");
}
}
