#pragma once
// Included in hub. Only committed human rounds feed the long-term statistics.
namespace firm {
int side=0;
constexpr int size=1500;
int baseCard(int k){return k<48?4*k:k<64?300+4*(k-48):k<80?500+4*(k-64):800+4*(k-80);}
int specialCard(int k){return k<48?192+2*k:k<64?364+2*(k-48):k<80?564+2*(k-64):880+2*(k-80);}
int subject(int id){return id<192?id/4:id<288?(id-192)/2:id<300?id-259:id<364?48+(id-300)/4:id<396?48+(id-364)/2:id<411?id-396:id<500?(id-411)%64:id<564?64+(id-500)/4:id<596?64+(id-564)/2:id<620?id-541:id<800?(id-620)%80:id<880?80+(id-800)/4:id<920?80+(id-880)/2:id<940?id-840:(id-940)%castSize;}
int venueCard(int id){return id<300&&id>=288?id-259:id>=396&&id<411?id-355:id>=596&&id<620?id-540:id>=920&&id<940?id-840:-1;}
string subjectTitle(int id){return venueCard(id)>=0?stages[venueCard(id)]:roles[subject(id)].name+(id<411||(id>=500&&id<596)||(id>=800&&id<920)?"":id<475?" • Nachtakte":id<500?" • Legende":id<700?" • Montagsakte":id<780?" • Duodruck":id<800?" • Forschung":id<1040?" • Stadtleben":id<1140?" • Zeitreisende":id<1240?" • Sport":id<1340?" • Lebenslauf":id<1440?" • Parallelwelt":" • Sendestudio");}
bool& modded=customSession;bool bad=false,testing=false;
struct Ledger {
    int day=0,week=0,month=0,mask=0,weekMask=0,badges=0,hacker=0;
    int seconds=0,attempt=0,success=0,damage=0,combo=0,best=0,longest=0,invoice=0;
    int history=0,deskStyle=0,trim=0,paint=0,sparks=0,simDay=1,hour=0,stock=8,faults=0,morale=65,dirt=0;
    int high=0,seasonNo=1,match=0,cups[8]{},champions[12]{},trophies[12]{},votes=0,tips=0;
    int order[castSize]{},points[castSize]{},balance[castSize]{},experience[castSize]{},prestige[castSize]{},exam[castSize]{},skills[castSize][3]{};
    int division=8,goalHero=0,monthlyGoals=0;
    int roomId=0,minutes=1319,tree=0,visited=0,packages=0,jumps=0,streak=0,merges=0;
    int meetings[castSize]{},favors[castSize]{},disputes[castSize]{},memories[castSize]{},injury[castSize]{};
    int eggs[250]{},arcade[3]{},headlines[12]{},transfer=0,scorer=0,flop=0,roundsTV=0;
    int high2=0,visited2=0,budget=18000,staff=20,salary=15,breaks=2,coffeePrice=1,machines=3,kitchen=1,science=0,output=0,repairs=0,accidents=0;
    int weather=0,elapsedDays=0,vehicle=0,house=0,cash=0,loans=0,experiments=0;
    int workplaceId[castSize]{},need[castSize]{};
    int high3=0,visitedCity[3]{},cityDay[castSize]{},cityUses[100]{},cityTarget=0;
    int temperament[castSize][12]{},shifts[castSize]{},friends[castSize]{},enemies[castSize]{};
    int furniture[6]{},errands=0,press=0,lab=0;
    Ledger(){for(int j=0;j<castSize;j++)order[j]=j;}
    int count[size]{},tasks[8]{},clock[castSize]{},duels[castSize]{},loss[castSize]{},wins[castSize]{},
        heat[12*6]{},trend[20]{},bonds[castSize]{},paper[8]{},previous[8]{};
    template<class F> void visit(F f,bool legacy=false,bool prev=false,bool v3=false,bool v4=false){
        for(int* v:{&day,&week,&month,&mask,&weekMask,&badges,&hacker,&seconds,&attempt,&success,&damage,&combo,&best,&longest,&invoice,&history,
             &deskStyle,&trim,&paint,&sparks,&simDay,&hour,&stock,&faults,&morale,&dirt})f(*v);
        for(int j=0;j<(legacy?132:prev?300:v3?500:v4?800:size);j++)f(count[j]);
        for(int j=0;j<(legacy?33:prev?48:v3?64:v4?80:castSize);j++)for(auto a:{clock,duels,loss,wins,bonds})f(a[j]);
        for(int j=0;j<8;j++)for(auto a:{tasks,paper,previous})f(a[j]);
        for(auto& n:heat)f(n);
        for(auto& n:trend)f(n);
        if(legacy)return;
        for(int* v:{&high,&seasonNo,&match,&votes,&tips,&errands,&press,&lab})f(*v);
        for(int j=0;j<(prev?48:v3?64:v4?80:castSize);j++){
            for(auto a:{order,points,balance,experience,prestige,exam})f(a[j]);
            for(auto& n:skills[j])f(n);
        }
        for(auto& n:cups)f(n);
        for(auto& n:champions)f(n);
        for(auto& n:trophies)f(n);
        for(auto& n:furniture)f(n);
        if(prev){division=match?6:8;return;}
        for(auto ptr:{&division,&roomId,&minutes,&tree,&visited,&packages,&jumps,&streak,&merges,&transfer,&scorer,&flop,&roundsTV,&goalHero,&monthlyGoals})f(*ptr);
        for(int j=0;j<(v3?64:v4?80:castSize);j++)for(auto a:{meetings,favors,disputes,memories,injury})f(a[j]);
        for(int j=0;j<(v3?52:v4?102:250);j++)f(eggs[j]);
        for(int& n:arcade)f(n);
        for(int& n:headlines){f(n);if(v3||v4){int old=v3?64:80;n=(n>=0&&n<old*old)?n/old*castSize+n%old:-1;}}
        if(v3)return;
        for(auto ptr:{&high2,&visited2,&budget,&staff,&salary,&breaks,&coffeePrice,&machines,&kitchen,&science,&output,&repairs,&accidents,&weather,&elapsedDays,&vehicle,&house,&cash,&loans,&experiments})f(*ptr);
        for(int j=0;j<(v4?80:castSize);j++){
            for(int i=0;i<(v4?10:12);i++)f(temperament[j][i]);
            f(shifts[j]);f(friends[j]);f(enemies[j]);f(workplaceId[j]);f(need[j]);
        }
        if(v4)return;
        f(high3);f(cityTarget);for(int& n:visitedCity)f(n);
        for(int& n:cityUses)f(n);
        for(int& n:cityDay)f(n);
    }
} data;
int copies(int k){int n=0;for(int j=0;j<4;j++)n+=data.count[baseCard(k)+j]>0;return n;}
int duplicate(){int n=0;for(int v:data.count)n+=max(0,v-1);return n;}
fs::path location(){return saveFile.parent_path()/"Firma.txt";}
bool store(){
    if(testing)return false;
    if(saveFile.empty()||bad||modded)return false;
    auto path=location(),tmp=path;tmp+=".tmp";
    std::ofstream out(tmp);out<<"EPC_FIRMA_5\n";data.visit([&](int& n){out<<n<<" ";});out<<"END\n";out.close();
    if(!out)return false;
    std::error_code ec;
    if(fs::is_regular_file(path,ec)&&!CopyFileW(path.c_str(),(path.wstring()+L".bak").c_str(),FALSE))return false;
    return MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
bool decode(fs::path path,Ledger& value){
    std::error_code ec;if(fs::file_size(path,ec)>131072||ec)return false;
    std::ifstream in(path);string tag;
    if(!(in>>tag)||(tag!="EPC_FIRMA_1"&&tag!="EPC_FIRMA_2"&&tag!="EPC_FIRMA_3"&&tag!="EPC_FIRMA_4"&&tag!="EPC_FIRMA_5"))return false;
    Ledger d;bool good=true;
    d.visit([&](int& n){if(!(in>>n)||n<0||n>1500000000)good=false;},tag=="EPC_FIRMA_1",tag=="EPC_FIRMA_2",tag=="EPC_FIRMA_3",tag=="EPC_FIRMA_4");
    if(!good||!(in>>tag)||tag!="END"||in>>tag||d.trim>4||d.paint>4||d.deskStyle>4||d.sparks>4||
       d.hour>7||d.stock>100||d.morale>100||d.faults>100||d.dirt>100||d.hacker>1||d.success>d.attempt)return false;
    for(int j=0;j<8;j++)if(d.paper[j]>7||d.previous[j]>7)return false;
    for(int j:d.bonds)if(j>20)return false;
    for(int j:d.count)if(j>1000000)return false;
    if(!d.seasonNo||(d.division!=6&&d.division!=8)||d.match>=(d.division==6?127:231)||d.seasonNo>1000000||d.tips>d.votes||d.lab>1)return false;
    bool seen[castSize]{};
    for(int k:d.order){if(k>=castSize||seen[k])return false;seen[k]=true;}
    for(auto a:{d.champions,d.trophies,d.cups})for(int j=0;j<(a==d.cups?8:12);j++)if(a[j]>=castSize)return false;
    for(int n:d.furniture)if(n>5)return false;
    for(int k=0;k<castSize;k++){
        if(d.exam[k]>1||d.experience[k]>14900||d.points[k]>21||d.balance[k]>100000)return false;
        int spent=0;for(int n:d.skills[k]){if(n>10)return false;spent+=n;}
        if(spent>d.experience[k]/300)return false;
    }
    if(d.elapsedDays>10000000||d.cityTarget>100||d.roomId>=100||d.visited2>=(1<<20)||d.weather>3||d.staff>100||d.salary>40||d.breaks>6||d.coffeePrice>9||d.vehicle>3||d.machines>20||d.kitchen>10||d.science>10||d.minutes>=1440||d.tree>=2048||d.visited>=(1<<20)||d.scorer>=castSize||d.goalHero>=castSize||d.flop>=castSize)return false;
    for(int v:d.visitedCity)if(v>=(1<<20))return false;
    for(int k:d.memories)if(k>100)return false;
    for(int k:d.headlines)if(k<0||k>=castSize*castSize)return false;
    for(int j=0;j<castSize;j++){
        if(d.workplaceId[j]>100||d.need[j]>100||d.friends[j]>castSize||d.enemies[j]>castSize)return false;
        for(int v:d.temperament[j])if(v>100)return false;
    }
    for(int k:d.eggs)if(k>1)return false;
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
    if(data.week!=week){data.week=week;data.high=data.high2=data.high3=0;data.weekMask=0;std::fill_n(data.tasks+4,4,0);}
    if(data.month!=day/100){data.month=day/100;data.badges=0;data.monthlyGoals=0;}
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
    if(e.round!=desk::sheet.id||(e.effect!=desk::Start&&e.effect!=desk::Landed&&e.effect!=desk::Jumped))return;
    int i=e.actor;
    if(e.effect==desk::Landed&&e.target>=0&&e.target<4){pulse[e.target]=e.tick;vibrate[e.target]=max(1,e.damage);}
    if(i<0||i>3||e.tick<0)return;
    auto& a=current[i];
    if(a.id!=e.round){a={};a.id=e.round;}
    if(e.effect==desk::Jumped&&p[i].mode!=3&&!modded&&!cpuShow&&course::step<0)data.jumps++;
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
    int id=v%3==0?int(scramble(v)%size):baseCard(int(scramble(v)%castSize))+(v%100<5?3:v%100<18?2:v%100<45?1:0);
    data.count[id]++;
    return "Karte  /  "+subjectTitle(id)+"   #"+to_string(id+1);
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
    if(rule==Football&&run.stats[i].points>d.monthlyGoals){
        d.monthlyGoals=run.stats[i].points;d.goalHero=k;
        queue.push_back("Tor des Monats   /   "+roles[k].name+"   /   "+to_string(d.monthlyGoals));
    }
    int xp=35+12*run.stats[i].kos+50*won;
    int before=d.experience[k]/100;
    d.experience[k]=min(14900,d.experience[k]+xp);
    if(before<d.experience[k]/100)queue.push_back(roles[k].name+"   /   Level "+to_string(1+d.experience[k]/100));
    d.streak=won?0:d.streak+(winner>=0);
    d.packages+=run.stats[i].goods;
    if(coffeeCups[i]>=42)d.eggs[4]=1;
    if(d.streak>=5)queue.push_back("Chat-Bert   /   Die Niederlagenserie liegt im statistischen Soll.");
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
        bert|=rival==32&&won;
    }
    d.tasks[0]+=coffeeCups[i];d.tasks[1]+=won;d.tasks[2]+=bert;d.tasks[3]+=won&&frame<3600;
    d.tasks[4]+=won&&k==devId&&!skillsUsed[i];d.tasks[5]+=won&&(!tracked||!a.basic);
    (stage<30?d.tasks[6]:stage<60?d.high:stage<90?d.high2:d.high3)|=1<<(stage%30);d.tasks[7]+=maximumStress[i]>=300&&p[i].hp>0;
    for(int j=0;j<8;j++){
        int& mask=j<4?d.mask:d.weekMask;
        int n=j==6?std::popcount(unsigned(d.tasks[j]))+std::popcount(unsigned(d.high))+std::popcount(unsigned(d.high2))+std::popcount(unsigned(d.high3)):d.tasks[j];
        if(!(mask&(1<<j))&&n>=needs[j]){
            mask|=1<<j;card.a[XP]+=j<4?80:200;queue.push_back(jobs[j]+"   ✓");
            queue.push_back(drawCard(roundKey+j+7));
        }
    }
    if(!season.empty()&&!d.badges&&won){d.badges=1;d.count[baseCard(k)+3]++;queue.push_back(season+"   /   Goldkarte!");}
    queue.push_back(drawCard(roundKey+card.a[Games]));
    if(card.a[Coffee]>=100&&card.a[Coffee]-coffeeCups[i]<100)queue.push_back("Kaffeegott in der Kantine freigeschaltet");
    if(!store())queue.push_back("Firmenakte konnte nicht gesichert werden");
}
}
