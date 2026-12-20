#pragma once
namespace campus {
void save();
void loadDiary();
void loadClub();
extern bool diaryBad,sportBad;
}
namespace archive {
const char* parts[]={"Stempelpass.txt","Ausweis.txt","Schichtfolge100.txt","Stempelpass.txt.Figuren","Firma.txt","KI-Training.txt","Favoriten.txt","Biografie.txt","Sport.txt","Konzern160.bin","Spielzentrale.txt","Kampfhilfe.txt","Kampftutorial.txt","Stadt170.txt","Mittwoch.txt"};
bool sound(){return !(corrupt||immutable||firm::bad||academy::damaged||atelier::damaged||modi::loadError);}
void reload(fs::path path){
    saveFile=path/parts[0];book={};records={};progress={};selectedPlan=0;plans={};workshop=presets[0];workshopTools={};
    readBook();finder::load(path);bindings::loadCombat();course::loadStatus();read();firm::load();atelier::load();modi::loaded.clear();modi::readSeason();campus::loadDiary();campus::loadClub();
}
bool regular(const fs::path& dir){
    std::error_code ec;
    return fs::is_directory(dir,ec)&&!(GetFileAttributesW(dir.c_str())&FILE_ATTRIBUTE_REPARSE_POINT);
}
int files(const fs::path& path){
    if(!regular(path))return -1;
    int mask=0;std::error_code ec;
    for(int i=0;i<int(std::size(parts));i++){
        auto name=path/parts[i];
        if(!fs::exists(name,ec)){if(ec)return -1;continue;}
        if(!fs::is_regular_file(name,ec)||fs::file_size(name,ec)>(i==9?2097152u:i==7?524288u:i==8?4096u:131072u)||ec||(GetFileAttributesW(name.c_str())&FILE_ATTRIBUTE_REPARSE_POINT))return -1;
        mask|=1<<i;
    }
    return mask;
}
bool copySet(fs::path source,fs::path target,int mask){
    for(int i=0;i<int(std::size(parts));i++)if(mask&(1<<i)){
        auto file=target/parts[i];auto tmp=file;tmp+=".einlesen";
        if(!CopyFileW((source/parts[i]).c_str(),tmp.c_str(),TRUE))return false;
        if(!MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){DeleteFileW(tmp.c_str());return false;}
    }
    return true;
}
unsigned digest(const fs::path& dir,int mask){
    unsigned hash=2166136261u;
    for(int i=0;i<int(std::size(parts));i++)if(mask&(1<<i)){
        std::ifstream in(dir/parts[i],std::ios::binary);
        hash=(hash^unsigned(i))*16777619u;
        char c;while(in.get(c))hash=(hash^static_cast<unsigned char>(c))*16777619u;
        if(!in.eof())return 0;
    }
    return hash;
}
// Pausing joins the writer and flushes pending signals before any file is copied.
// A nested import backup sees a stopped service, so only the outer guard resumes it.
struct PauseLife {
    bool active=leben::service.joinable();
    PauseLife(){if(active)leben::close();}
    ~PauseLife(){if(active)leben::open(saveFile.parent_path());}
};
const char* population="TATARUS-150";
struct LifeLock {
    HANDLE handle=INVALID_HANDLE_VALUE;
    bool acquire(const fs::path& dir){
        std::error_code ec;
        if(!regular(dir)&&!fs::create_directory(dir,ec))return false;
        handle=CreateFileW((dir/"spiel.lock").c_str(),GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
        return handle!=INVALID_HANDLE_VALUE;
    }
    ~LifeLock(){if(handle!=INVALID_HANDLE_VALUE)CloseHandle(handle);}
};
string fileName(int i){return i==castSize?"ready":to_string(i)+".epc";}
bool plain(const fs::path& path,uint64_t limit){
    std::error_code ec;
    return fs::is_regular_file(path,ec)&&!ec&&fs::file_size(path,ec)<=limit&&!ec&&
        !(GetFileAttributesW(path.c_str())&FILE_ATTRIBUTE_REPARSE_POINT);
}
struct Population {
    int mask=0;
    unsigned hash=2166136261u;
    bool operator==(const Population&)const=default;
};
bool inspect(const fs::path& root,Population& state,bool verify){
    auto path=root/population;
    std::error_code ec;
    state={};
    if(!fs::exists(path,ec))return !ec;
    if(!regular(path))return false;
    try{
        for(int i:{0,1}){
            auto dir=path/to_string(i);
            if(!fs::exists(dir,ec)){if(ec)return false;continue;}
            if(!regular(dir))return false;
            if(!fs::exists(dir/"ready",ec)){if(ec)return false;continue;}
            if(!plain(dir/"ready",64))return false;
            std::ifstream in(dir/"ready");int size=0;uint64_t age=0;string extra;
            if(!(in>>size>>age)||size!=castSize||!age||(in>>extra))return false;
            state.mask|=1<<i;
            for(int j=0;j<=castSize;j++){
                auto file=dir/fileName(j);
                if(!plain(file,134217728))return false;
                auto data=speicher::read(file);
                state.hash=(state.hash^unsigned(128*i+j))*16777619u;
                state.hash=(state.hash^speicher::digest(data))*16777619u;
                if(!verify||j==castSize)continue;
                size_t at=0;if(speicher::get(data,at)!=0x35435045)return false;
                auto count=speicher::get(data,at),hash=speicher::get(data,at);
                data.erase(data.begin(),data.begin()+at);
                auto content=speicher::Cabinet{}.convert(data,false,count);
                if(speicher::digest(content)!=hash)return false;
                at=0;
                for(size_t n=0;n<std::size(speicher::names);n++){
                    auto len=speicher::get(content,at);
                    if(!len||at+len>content.size())return false;
                    at+=len;
                }
                if(at!=content.size())return false;
            }
        }
        return true;
    }catch(...){return false;}
}
void eraseGeneration(const fs::path& dir){
    if(!regular(dir))return;
    std::error_code ec;
    for(int j=0;j<=castSize;j++)fs::remove(dir/fileName(j),ec);
    fs::remove(dir,ec);
}
void eraseBackup(const fs::path& path){
    if(!regular(path))return;
    std::error_code ec;
    if(regular(path/population)){
        for(int i:{0,1})eraseGeneration(path/population/to_string(i));
        fs::remove(path/population,ec);
    }
    for(auto name:parts)fs::remove(path/name,ec);
    fs::remove(path/"Stand.txt",ec);fs::remove(path,ec);
}
fs::path scratch(const fs::path& target){
    static unsigned serial=0;
    return target.parent_path()/(".profil-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64())+"-"+to_string(++serial));
}
bool copyPopulation(const fs::path& source,const fs::path& target,int selected){
    std::error_code ec;
    for(int i:{0,1})if(selected&(1<<i)){
        auto dir=target/population/to_string(i);
        if(!fs::create_directories(dir,ec)||ec)return false;
        // The ready marker is always copied last.
        for(int j=0;j<=castSize;j++){
            auto file=fileName(j);
            if(!CopyFileW((source/population/to_string(i)/file).c_str(),(dir/file).c_str(),TRUE))return false;
        }
    }
    return true;
}
bool move(const fs::path& from,const fs::path& to){
    return MoveFileExW(from.c_str(),to.c_str(),MOVEFILE_WRITE_THROUGH)!=0;
}
bool snapshot(fs::path target,bool force=false){
    if(saveFile.empty()||(!force&&!sound())||firm::modded)return false;
    PauseLife paused;
    auto root=saveFile.parent_path();int mask=files(root);
    if(mask<0)return false;
    Population state,copy;
    LifeLock lock;
    if(!force&&regular(root/population)&&!lock.acquire(root/population))return false;
    if(!inspect(root,state,false)||(!mask&&!state.mask))return false;
    std::error_code ec;fs::create_directories(target.parent_path(),ec);
    if(ec||!regular(target.parent_path()))return false;
    bool existing=fs::exists(target,ec);
    if(ec||(existing&&(!regular(target)||files(target)<0)))return false;
    auto stage=scratch(target),old=scratch(target);
    if(!fs::create_directory(stage,ec))return false;
    auto cleanup=[&](){eraseBackup(stage);return false;};
    if(!copySet(root,stage,mask)||!copyPopulation(root,stage,state.mask)||
        !inspect(stage,copy,!force)||copy!=state)return cleanup();
    unsigned hash=digest(stage,mask);
    if(!hash||digest(root,mask)!=hash)return cleanup();
    std::ofstream out(stage/"Stand.txt");
    out<<"EPC_BACKUP_3 "<<mask<<" "<<hash<<" "<<state.mask<<" "<<state.hash;
    out.close();
    if(!out||(existing&&!move(target,old)))return cleanup();
    if(!move(stage,target)){
        if(existing)move(old,target);
        return cleanup();
    }
    if(existing)eraseBackup(old);
    return true;
}
bool restore(fs::path source){
    auto root=saveFile.parent_path();
    if(saveFile.empty()||firm::modded||!regular(source))return false;
    std::error_code ec;auto file=source/"Stand.txt";
    if(!plain(file,128))return false;
    std::ifstream in(file);int mask=0;string tag;
    if(!(in>>tag>>mask)||(tag!="EPC_BACKUP_1"&&tag!="EPC_BACKUP_2"&&tag!="EPC_BACKUP_3")||
       mask<0||mask!=files(source))return false;
    bool complete=tag=="EPC_BACKUP_3";
    unsigned hash=digest(source,mask);
    if(tag!="EPC_BACKUP_1"){unsigned expected;if(!(in>>expected)||!expected||expected!=hash)return false;}
    Population wanted;
    if(complete){
        Population expected;
        if(!(in>>expected.mask>>expected.hash)||!inspect(source,wanted,true)||wanted!=expected)return false;
    }else if(mask>=128)return false;
    if((!mask&&!wanted.mask)||(in>>tag))return false;
    in.close();
    PauseLife paused;
    LifeLock lock;
    if((complete||regular(root/population))&&!lock.acquire(root/population))return false;
    flushBook();modi::flushSeason();
    reload(source);bool valid=sound()&&!campus::diaryBad&&!campus::sportBad;reload(root);
    int prior=files(root);auto rollback=root/"VorImport";
    Population original;
    if(!valid||prior<0||!inspect(root,original,false)||
       ((prior||original.mask)&&!snapshot(rollback,true)))return false;
    // Stage both generations before touching the live directory. Never replace
    // a locked profile. Older backup formats carry no life, sports or diary data.
    auto stage=scratch(root/"Import"),live=root/population;
    if(!fs::create_directory(stage,ec))return false;
    auto cleanup=[&](){eraseBackup(stage);return false;};
    if(!copySet(source,stage,mask)||digest(stage,mask)!=hash||!copyPopulation(source,stage,wanted.mask))return cleanup();
    Population check;
    if(!inspect(stage,check,false)||check!=wanted)return cleanup();
    int selected=complete?mask:mask|(prior&~127);
    auto replace=[&](const fs::path& from,int copied,int keep){
        if(!copySet(from,root,copied))return false;
        for(int i=0;i<int(std::size(parts));i++)if(!(keep&(1<<i))&&fs::exists(root/parts[i],ec)&&!DeleteFileW((root/parts[i]).c_str()))return false;
        return files(root)==keep&&digest(from,copied)==digest(root,copied);
    };
    fs::path old[2]{scratch(live/"0"),scratch(live/"1")};
    bool moved[2]{},installed[2]{};
    bool ok=replace(stage,mask,selected);
    if(complete)for(int i:{0,1})if(ok){
        auto path=live/to_string(i);
        if(fs::exists(path,ec))ok=moved[i]=move(path,old[i]);
        if(ok&&(wanted.mask&(1<<i)))ok=installed[i]=move(stage/population/to_string(i),path);
    }
    reload(root);
    if(ok&&sound()&&!campus::diaryBad&&!campus::sportBad&&(!complete||(inspect(root,check,false)&&check==wanted))){
        for(int i:{0,1})if(moved[i])eraseGeneration(old[i]);
        eraseBackup(stage);studio::tape={};studio::loaded=false;return true;
    }
    for(int i:{0,1}){
        auto path=live/to_string(i);
        if(installed[i])eraseGeneration(path);
        if(moved[i])move(old[i],path);
    }
    replace(rollback,prior,prior);reload(root);return cleanup();
}
void automatic(){
    auto root=saveFile.parent_path();
    if(!sound()){
        for(int i=1;i<=3;i++)if(restore(root/"Sicherung"/to_string(i))){note="Profil aus Sicherung wiederhergestellt";return;}
        return;
    }
    if(files(root)<=0)return;
    std::error_code ec;auto path=root/"Sicherung";
    fs::create_directories(path,ec);
    if(ec||!regular(path))return;
    if(!snapshot(path/"Neu"))return;
    // Rotate only the files we wrote. Never recursively remove a user directory.
    auto oldest=path/"3";
    eraseBackup(oldest);
    for(int i=3;i>0;i--){
        auto from=path/(i==1?"Neu":to_string(i-1));
        if(regular(from))fs::rename(from,path/to_string(i),ec);
    }
}
}
