#pragma once
namespace modi {
std::filesystem::path loaded;
bool loadError=false,writeError=false;
int earned(const Season& s){
    int sum=0;
    for(int count:s.medals)sum+=count;
    return sum;
}
bool unpack(std::istream& in,Season& s){
    string id;
    Season next;
    if(!(in>>id>>next.mission>>next.signatures>>next.wave)||(id!="EPOST_SCHICHT_1"&&id!="EPOST_SCHICHT_2"&&id!="EPOST_SCHICHT_3"&&id!="EPOST_SCHICHT_4"&&id!="EPOST_SCHICHT_5"&&id!="EPOST_SCHICHT_6"))return false;
    if(id!="EPOST_SCHICHT_1"){
        auto& q=next.second;
        if(!(in>>q.chapter>>q.votes>>q.tasks>>q.secrets>>q.precision>>next.lastStory)||next.lastStory<0||next.lastStory>(id=="EPOST_SCHICHT_6"?5:id=="EPOST_SCHICHT_5"?4:id=="EPOST_SCHICHT_4"?3:id=="EPOST_SCHICHT_3"?2:1))return false;
        if(q.chapter<0||q.chapter>15||q.precision<0||q.precision>10800)return false;
        for(int bits:{q.votes,q.tasks,q.secrets})if(bits<0||bits>=(1<<q.chapter))return false;
    }
    if(id=="EPOST_SCHICHT_3"||id=="EPOST_SCHICHT_4"||id=="EPOST_SCHICHT_5"||id=="EPOST_SCHICHT_6"){
        auto& q=next.third;
        if(!(in>>q.chapter>>q.votes>>q.tasks>>q.secrets>>next.seen))return false;
        if(q.chapter<0||q.chapter>25||next.seen<0||next.seen>255)return false;
        for(int bits:{q.votes,q.tasks,q.secrets})if(bits<0||bits>=(1<<q.chapter))return false;
        if(q.secrets&~q.tasks)return false;
    }
    if(id=="EPOST_SCHICHT_4"||id=="EPOST_SCHICHT_5"||id=="EPOST_SCHICHT_6"){
        auto& q=next.fourth;auto& m=next.map;auto& z=next.deep;
        if(!(in>>q.chapter>>q.votes>>q.tasks>>q.secrets>>next.endings4))return false;
        if(q.chapter<0||q.chapter>30||next.endings4<0||next.endings4>=4096)return false;
        for(int bits:{q.votes,q.tasks,q.secrets})if(bits<0||bits>=(1<<q.chapter))return false;
        if(q.secrets&~q.tasks)return false;
        if(!(in>>m.blue>>m.red>>m.rounds>>m.target>>z.room>>z.best))return false;
        if(m.blue<0||m.blue>511||m.red<0||m.red>511||(m.blue&m.red)||m.target<0||m.target>8)return false;
        if(m.rounds!=std::popcount(unsigned(m.blue|m.red))||z.room<1||z.room>9999||z.best<0||z.best>9999)return false;
        int n=0;
        for(int& v:z.bonus){if(!(in>>v)||v<0||v>9998)return false;n+=v;}
        if(n>z.room-1||n<z.room-2)return false;
    }
    if(id=="EPOST_SCHICHT_5"||id=="EPOST_SCHICHT_6"){
        auto& v=next.fifth;
        if(!(in>>v.chapter>>v.votes>>v.tasks>>next.endings5))return false;
        if(v.chapter<0||v.chapter>40||v.votes<0||v.votes>min(39,v.chapter)||v.tasks<0||v.tasks>min(39,v.chapter)||next.endings5<0||next.endings5>15)return false;
    }
    if(id=="EPOST_SCHICHT_6"){
        if(!(in>>next.endings6>>next.forked>>next.branch)||next.endings6<0||next.endings6>255||(next.branch&&!next.forked))return false;
        for(auto* r:{&next.sixth,&next.fork}){
            if(!(in>>r->chapter>>r->votes>>r->tasks))return false;
            if(r->chapter<0||r->chapter>60||r->votes<0||r->votes>min(59,r->chapter)||r->tasks<0||r->tasks>min(59,r->chapter))return false;
        }
    }
    if(next.mission<0||next.mission>10||next.signatures<0||next.signatures>next.mission||next.wave<1||next.wave>9999)return false;
    for(int& count:next.medals)if(!(in>>count)||count<0||count>9998)return false;
    if(earned(next)>next.wave-1||earned(next)<next.wave-2)return false;
    auto& b=next.cup;
    if(!(in>>b.size>>b.played>>b.stageId))return false;
    if(b.size!=0&&b.size!=4&&b.size!=8&&b.size!=16&&b.size!=32&&b.size!=64)return false;
    if(b.played<0||b.played>=max(1,b.size)||b.stageId<0||b.stageId>=arenaCount)return false;
    bool used[4]{};
    for(int i=0;i<b.size;i++){
        b.field[i]=i;
        if(!(in>>b.role[i]>>b.desk[i])||b.role[i]<0||b.role[i]>=castSize||b.desk[i]<-2||b.desk[i]>=4)return false;
        if(b.desk[i]>=0){
            if(used[b.desk[i]])return false;
            used[b.desk[i]]=true;
        }
    }
    for(int i=0;i<b.played;i++){
        int& winnerId=b.field[b.size+i];
        if(!(in>>winnerId)||(winnerId!=b.field[i*2]&&winnerId!=b.field[i*2+1]))return false;
    }
    in>>std::ws;
    if(!in.eof())return false;
    s=next;
    return true;
}
void pack(std::ostream& out,const Season& s){
    out<<"EPOST_SCHICHT_6\n"<<s.mission<<' '<<s.signatures<<' '<<s.wave<<'\n';
    auto& q=s.second;
    out<<q.chapter<<' '<<q.votes<<' '<<q.tasks<<' '<<q.secrets<<' '<<q.precision<<' '<<s.lastStory<<'\n';
    const auto& r=s.third;
    out<<r.chapter<<' '<<r.votes<<' '<<r.tasks<<' '<<r.secrets<<' '<<s.seen<<'\n';
    const auto& f=s.fourth;const auto& m=s.map;const auto& z=s.deep;
    out<<f.chapter<<' '<<f.votes<<' '<<f.tasks<<' '<<f.secrets<<' '<<s.endings4<<'\n';
    out<<m.blue<<' '<<m.red<<' '<<m.rounds<<' '<<m.target<<' '<<z.room<<' '<<z.best;
    for(int v:z.bonus)out<<' '<<v;
    out<<'\n';
    out<<s.fifth.chapter<<' '<<s.fifth.votes<<' '<<s.fifth.tasks<<' '<<s.endings5<<'\n';
    out<<s.endings6<<' '<<s.forked<<' '<<s.branch<<'\n';
    for(auto* r:{&s.sixth,&s.fork})out<<r->chapter<<' '<<r->votes<<' '<<r->tasks<<'\n';
    for(int count:s.medals)out<<count<<' ';
    const auto& b=s.cup;
    out<<'\n'<<b.size<<' '<<b.played<<' '<<b.stageId<<'\n';
    for(int i=0;i<b.size;i++)out<<b.role[i]<<' '<<b.desk[i]<<'\n';
    for(int i=0;i<b.played;i++)out<<b.field[b.size+i]<<' ';
    out<<'\n';
}
void flushSeason(){
    if(!career.dirty||loadError||loaded.empty())return;
    if(saveFile.empty()||saveFile.parent_path()/"Schichtfolge100.txt"!=loaded)return;
    auto tmp=loaded;tmp+=".tmp";
    writeError=true;
    std::ofstream out(tmp);
    if(!out)return;
    pack(out,career);out.close();
    if(out&&MoveFileExW(tmp.c_str(),loaded.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        writeError=false;career.dirty=false;
    }
}
void readSeason(){
    auto path=saveFile.empty()?std::filesystem::path{}:saveFile.parent_path()/"Schichtfolge100.txt";
    if(path==loaded)return;
    loaded=path;career=Season{};secondStory=thirdStory=fourthStory=fifthStory=sixthStory=false;writeError=loadError=false;
    if(path.empty())return;
    std::error_code ec;
    if(!std::filesystem::exists(path,ec)&&!ec)return;
    loadError=true;
    if(std::filesystem::file_size(path,ec)>4096||ec)return;
    std::ifstream in(path);
    if(in&&unpack(in,career)){loadError=false;secondStory=career.lastStory==1;thirdStory=career.lastStory==2;fourthStory=career.lastStory==3;fifthStory=career.lastStory==4;sixthStory=career.lastStory==5;}
}
}
