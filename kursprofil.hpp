#pragma once
namespace course {
constexpr const char* ids[]={"left","right","jump","double","punch","charge","block","roll","throw","special","rescue","duel",
 "perfect","riposte","evade","rollcut","direction","airchain","escape","reflect","break","assist","pair","exam"};
static_assert(std::size(ids)==total);
History written;
std::filesystem::path destination;
bool readStatus(const std::filesystem::path& file){
    std::ifstream in(file);
    string tag,id;History data;
    auto find=[](const string& code){
        for(int i=0;i<total;++i)if(ids[i]==code)return i;
        return -1;
    };
    if(!(in>>tag>>id)||tag!="EPC_COURSE_1"||(data.last=find(id))<0)return false;
    bool seen[total]{};
    for(int count=0;count<total;++count){
        int value,index;
        if(!(in>>id>>value)||(index=find(id))<0||seen[index]||value<0||value>2)return false;
        seen[index]=true;data.result[index]=value;
    }
    if(in>>tag)return false;
    history=data;return true;
}
void loadStatus(){
    destination.clear();history=written={};
    if(saveFile.empty())return;
    destination=saveFile.parent_path()/"Kampftutorial.txt";
    if(!readStatus(destination)&&preferencesBackup::recover(destination))readStatus(destination);
    written=history;
}
void flushStatus(){
    if(destination.empty()||written==history)return;
    auto temp=destination;temp+=".tmp";
    std::ofstream out(temp);
    out<<"EPC_COURSE_1 "<<ids[history.last]<<"\n";
    for(int i=0;i<total;++i)out<<ids[i]<<" "<<history.result[i]<<"\n";
    out.close();
    if(out&&MoveFileExW(temp.c_str(),destination.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        written=history;preferencesBackup::remember(destination);
    }else{
        destination.clear();
        info(language::english?"Course progress could not be saved":"Lernstand konnte nicht gespeichert werden");
    }
}
}
