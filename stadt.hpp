#pragma once
void find(int);
int speed=1;
bool dance=false,holiday=false,beard=false,zeroG=false;
struct Mark {int day,time,kind,peer,place;};
struct Plan {int hour=-1,target=0;string message;};
std::array<Plan,castSize> cityPlan;
std::array<vector<Mark>,castSize> diary;
bool writing=false,diaryBad=false;
void record(int k,int what,int other,int where){
    if(online::inRoom()||unsigned(k)>=castSize||unsigned(where)>=200||diaryBad||firm::bad)return;
    auto& list=diary[k];
    if(list.size()==64)list.erase(list.begin());
    list.push_back({data.elapsedDays,data.minutes,what,other,where});writing=true;
}
void saveDiary(){
    if(firm::testing||!writing||diaryBad||firm::bad||saveFile.empty())return;
    auto file=saveFile.parent_path()/"Biografie.txt",tmp=file;tmp+=".neu";
    std::ofstream f(tmp);f<<"EPC_LIFE_1\n";
    for(int k=0;k<castSize;++k){
        auto& p=cityPlan[k];f<<p.hour<<" "<<p.target<<" "<<std::quoted(p.message)<<" "<<diary[k].size()<<"\n";
        for(auto m:diary[k])f<<m.day<<" "<<m.time<<" "<<m.kind<<" "<<m.peer<<" "<<m.place<<"\n";
    }
    f.close();if(f&&MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))writing=false;
    else note="Biografie konnte nicht gespeichert werden";
}
bool readDiary(const std::filesystem::path& file){
    std::error_code ec;if(!std::filesystem::exists(file,ec))return !ec;
    if(std::filesystem::file_size(file,ec)>524288||ec)return false;
    std::ifstream f(file);string token;if(!(f>>token)||token!="EPC_LIFE_1")return false;
    for(int k=0;k<castSize;++k){
        auto& p=cityPlan[k];int n;
        if(!(f>>p.hour>>p.target>>std::quoted(p.message)>>n)||p.hour< -1||p.hour>=24||unsigned(p.target)>=100||p.message.size()>100||unsigned(n)>64)return false;
        while(n--){
            Mark m{};
            if(!(f>>m.day>>m.time>>m.kind>>m.peer>>m.place)||unsigned(m.day)>10000000||unsigned(m.time)>=1440||unsigned(m.kind)>10||m.peer< -1||m.peer>=castSize||unsigned(m.place)>=200)return false;
            diary[k].push_back(m);
        }
    }
    return !(f>>token);
}
void loadDiary(){
    writing=false;cityPlan={};diary={};diaryBad=!readDiary(saveFile.parent_path()/"Biografie.txt");
    if(diaryBad){cityPlan={};diary={};note="Biografie beschädigt • Original geschützt";}
}
void cityAction(int j){
    int i=j-40,k=actorId;
    find(102+i);data.cityUses[j]=min(999999,data.cityUses[j]+1);
    note=tasks[j];record(k,10,-1,j);
    if(!data.cityTarget)data.cityTarget=41+(i+17)%60;
    if(j==46||j==43||j==69){data.vehicle=1+(i%3);car=true;}
    if(j==61)data.house=(data.house+1)%6;
    if(j==55||j==76)data.injury[k]=0;
    if(j==51||j==52||j==59)data.stock=min(100,data.stock+15);
    if(j==62||j==66||j==75)employees[k].need=0;
    if(j==57||j==78)actorId=(k+1)%castSize;
    if(j==48||j==65||j==82||j==85||j==91||j==98)data.faults=max(0,data.faults-1);
    if(j==47||j==63||j==74||j==79)data.dirt=0;
    if(j==53||j==77)leben::signal((k+1)%castSize,epclife::Praise,k,j);
    if(j==94&&data.minutes<360&&data.cityUses[j]==1)data.cash=min(999999,data.cash+75);
    if(j==58&&data.stock>0){--data.stock;data.cash=min(999999,data.cash+2);}
    if(j<50||j==60||j==87)data.output=min(1000000000,data.output+1+i%7);
    else if(j>=80&&j<90){++data.experiments;leben::signal(k,epclife::Success,-1,j);}
    else if(j>=70&&j<80){pose=(pose+1)%3;leben::signal(k,epclife::Praise,-1,j);}
    else data.morale=min(100,data.morale+1+i%5);
    int h=data.minutes/60;
    bool goals[]={j==99&&h<6,j==41&&data.weather==1,j==45&&!data.loans,j==46&&data.weather==2,j==47&&car,j==51&&data.stock==100,j==53,j==54&&h<5,j==59&&data.elapsedDays/7%4==1,j==60&&data.friends[k],j==62&&h<9,j==63&&h==5,j==64,j==66,j==72&&data.weather==2,j==79&&data.cityUses[j]>=5,j==80&&h>=20,j==81&&h<6,j==86&&data.weather==3,j==92,j==94&&h<6,j==96&&data.cityUses[j]>=3,j==97&&h>=20};
    for(int a=0;a<23;++a)if(goals[a])find(222+a);
}
