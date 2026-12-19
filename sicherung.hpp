#pragma once
namespace archive {
const char* parts[]={"Stempelpass.txt","Ausweis.txt","Schichtfolge100.txt","Stempelpass.txt.Figuren","Firma.txt","KI-Training.txt","Favoriten.txt"};
bool sound(){return !(corrupt||immutable||firm::bad||academy::damaged||atelier::damaged||modi::loadError);}
void reload(fs::path path){
    saveFile=path/parts[0];book={};records={};progress={};selectedPlan=0;plans={};workshop=presets[0];workshopTools={};
    readBook();read();firm::load();atelier::load();modi::loaded.clear();modi::readSeason();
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
        if(!fs::is_regular_file(name,ec)||fs::file_size(name,ec)>131072||ec||(GetFileAttributesW(name.c_str())&FILE_ATTRIBUTE_REPARSE_POINT))return -1;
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
bool snapshot(fs::path target,bool force=false){
    if(saveFile.empty()||(!force&&!sound())||firm::modded)return false;
    auto root=saveFile.parent_path();int mask=files(root);
    if(mask<=0)return false;
    std::error_code ec;fs::create_directories(target,ec);
    if(ec||!regular(target)||files(target)<0)return false;
    auto manifest=target/"Stand.txt";
    if(fs::exists(manifest,ec)&&!DeleteFileW(manifest.c_str()))return false;
    if(!copySet(root,target,mask))return false;
    for(int i=0;i<int(std::size(parts));i++)if(!(mask&(1<<i))&&fs::exists(target/parts[i],ec)&&!DeleteFileW((target/parts[i]).c_str()))return false;
    std::ofstream out(manifest);out<<"EPC_BACKUP_2 "<<mask<<" "<<digest(target,mask);out.close();return bool(out);
}
bool restore(fs::path source){
    auto root=saveFile.parent_path();
    if(saveFile.empty()||firm::modded||!regular(source))return false;
    std::error_code ec;auto file=source/"Stand.txt";
    if(fs::file_size(file,ec)>64||ec)return false;
    std::ifstream in(file);int mask=0;string tag;
    if(!(in>>tag>>mask)||(tag!="EPC_BACKUP_1"&&tag!="EPC_BACKUP_2")||mask<=0||mask!=files(source))return false;
    if(tag=="EPC_BACKUP_2"){unsigned hash;if(!(in>>hash)||!hash||hash!=digest(source,mask))return false;}
    if(in>>tag)return false;
    flushBook();modi::flushSeason();
    reload(source);bool valid=sound();reload(root);
    int prior=files(root);auto rollback=root/"VorImport";
    if(!valid||prior<0||(prior&&!snapshot(rollback,true)))return false;
    auto replace=[&](fs::path from,int selected){
        if(!copySet(from,root,selected))return false;
        for(int i=0;i<int(std::size(parts));i++)if(!(selected&(1<<i))&&fs::exists(root/parts[i],ec)&&!DeleteFileW((root/parts[i]).c_str()))return false;
        reload(root);return files(root)==selected&&sound();
    };
    if(replace(source,mask)){studio::tape={};studio::loaded=false;return true;}
    replace(rollback,prior);reload(root);return false;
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
    if(regular(oldest)){
        for(auto name:parts)fs::remove(oldest/name,ec);
        fs::remove(oldest/"Stand.txt",ec);fs::remove(oldest,ec);
    }
    for(int i=3;i>0;i--){
        auto from=path/(i==1?"Neu":to_string(i-1));
        if(regular(from))fs::rename(from,path/to_string(i),ec);
    }
}
}
