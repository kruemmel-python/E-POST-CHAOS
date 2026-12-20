#pragma once
#include <iomanip>
#include <sstream>
struct Plan {string name;Layout platforms=presets[0];std::array<int,4> tools{};};
struct Checkpoint {int next=0,hero=0;Options rules;};
std::array<Plan,5> plans;
Checkpoint progress;
int selectedPlan=0;
bool customSession=false;
bool corrupt=false,bookDirty=false;
struct Personnel {
    int station=0;
    std::array<int,castSize> earned{},wear{};
} book;
const string badgeId[]={"stempel","technik","meister"};
void flushBook();

bool usable(const Layout& l){
    if(l[0].x!=172||l[0].y!=535||l[0].w!=936)return false;
    bool connected[]={true,false,false,false};
    for(int i=1;i<4;i++){
        auto a=l[i];
        if(!(a.x>=120&&a.x+a.w<=1160&&a.w>=120&&a.w<=360&&a.y>=205&&a.y<=462))return false;
        for(int j=1;j<i;j++){
            auto b=l[j];
            if(abs(a.y-b.y)<62&&a.x<b.x+b.w+4&&a.x+a.w+4>b.x)return false;
        }
    }
    // With high gravity two jumps clear about 248 pixels. Require a shorter route.
    for(int pass=0;pass<3;pass++)for(int i=0;i<4;i++)if(connected[i])
        for(int j=1;j<4;j++)if(l[i].y-l[j].y<=226&&l[i].x-l[j].x-l[j].w<130&&
            l[j].x-l[i].x-l[i].w<130)connected[j]=true;
    return connected[1]&&connected[2]&&connected[3];
}
bool toolsOK(std::array<int,4> a){
    return std::all_of(a.begin(),a.end(),[](int v){return v>=0;})&&a[0]<=93&&a[1]<=3&&a[2]<=3&&a[3]<=149;
}
#ifndef EPC_DEDICATED
void saveBook(){
    if(saveFile.empty())return;
    saveFailed=true;
    if(corrupt)return;
    auto tmp=saveFile;tmp+=".tmp";
    std::ofstream out(tmp,std::ios::trunc);
    if(!out)return;
    auto a=records;auto& o=progress.rules;
    out<<std::setprecision(9)<<"EPOST_BOOK_9\n";
    out<<a.rounds<<" "<<a.kos<<" "<<a.chiefs<<" "<<a.targetTime<<" "<<a.wave<<" "<<a.cups<<" "<<a.stamps<<" "<<a.heroes<<" "<<a.arenas<<" "<<a.heroesHigh<<" "<<a.arenasHigh<<"\n";
    out<<progress.next<<" "<<progress.hero<<" "<<o.difficulty<<" "<<o.frequency<<" "<<o.gravity<<" "<<o.chaos<<" "<<o.hardTour<<" "<<selectedPlan<<"\n";
    auto emit=[&](const Layout& l){for(auto d:l)out<<d.x<<" "<<d.w<<" "<<d.y<<"\n";};
    emit(workshop);
    for(auto& q:plans){out<<std::quoted(q.name)<<"\n";emit(q.platforms);}
    out<<"KURS "<<book.station<<"\n";
    for(int k=0;k<castSize;k++)for(int j=0;j<3;j++)
        out<<std::quoted(roles[k].name+"."+badgeId[j])<<" "<<((book.earned[k]>>j)&1)<<" "<<((book.wear[k]>>j)&1)<<"\n";
    out<<"TOOLS";
    for(int v:workshopTools)out<<" "<<v;
    for(auto& q:plans)for(int v:q.tools)out<<" "<<v;
    out<<"\nEND\n";out.close();
    std::error_code ec;
    if(out&&std::filesystem::is_regular_file(saveFile,ec)){
        auto bak=saveFile;bak+=".bak";
        if(!CopyFileW(saveFile.c_str(),bak.c_str(),FALSE))return;
    }
    if(out&&MoveFileExW(tmp.c_str(),saveFile.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))saveFailed=false;
}
void flushBook(){if(bookDirty){bookDirty=false;saveBook();}}
bool validName(const string& s){
    return s.size()<=40&&s.find_first_of("\n\r\t")==string::npos&&
        (s.empty()||MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s.data(),int(s.size()),nullptr,0)>0);
}
void readBook(){
    std::error_code ec;
    corrupt=saveFailed=false;
    if(!std::filesystem::exists(saveFile,ec)&&!ec)return;
    corrupt=saveFailed=true;
    if(std::filesystem::file_size(saveFile,ec)>16384||ec)return;
    std::ifstream in(saveFile);
    bool legacy=in.peek()!='E';
    string header;
    if(!legacy&&(!(in>>header)||(header!="EPOST_BOOK_2"&&header!="EPOST_BOOK_3"&&header!="EPOST_BOOK_4"&&header!="EPOST_BOOK_5"&&header!="EPOST_BOOK_6"&&header!="EPOST_BOOK_7"&&header!="EPOST_BOOK_8"&&header!="EPOST_BOOK_9")))return;
    const bool v3=header=="EPOST_BOOK_3";
    bool v4=header=="EPOST_BOOK_4";bool v5=header=="EPOST_BOOK_5";bool v6=header=="EPOST_BOOK_6";bool v7=header=="EPOST_BOOK_7",v8=header=="EPOST_BOOK_8";bool v9=header=="EPOST_BOOK_9";bool modern=v9||v8||v3||v4||v5||v6||header=="EPOST_BOOK_7";
    Personnel dossier;
    Records a;Checkpoint cp;int index=0;
    std::array<Plan,5> slots;
    if(!(in>>a.rounds>>a.kos>>a.chiefs>>a.targetTime>>a.wave>>a.cups>>a.stamps>>a.heroes>>a.arenas))return;
    for(int v:{a.rounds,a.kos,a.chiefs,a.targetTime,a.wave,a.cups,a.stamps})if(v<0||v>1000000000)return;
    if(v8||v9){
        if(!(in>>a.heroesHigh>>a.arenasHigh)||a.heroesHigh>=(1ULL<<(v8?16:36))||a.arenasHigh>=(1ULL<<(v8?16:36)))return;
    }else if((!v7&&a.heroes>>48)||a.arenas>>56)return;
    auto& o=cp.rules;o.rule=Tour;
    if(!legacy){
        if(!(in>>cp.next>>cp.hero>>o.difficulty>>o.frequency>>o.gravity>>o.chaos>>o.hardTour>>index))return;
        if(cp.next<0||cp.next>6||cp.hero<0||cp.hero>=castSize||index<0||index>=5)return;
        if(o.difficulty<0||o.difficulty>(v9?19:15))return;
        for(int v:{o.frequency,o.gravity})if(v<0||v>2)return;
    }
    auto load=[&](Layout& l){for(auto& d:l)if(!(in>>d.x>>d.w>>d.y))return false;return true;};
    Layout current;std::array<int,4> tools{};
    if(!load(current))return;
    if(legacy){
        current[0]=presets[0][0];slots[0]={"Meine Bühne",current};
    }else{
        for(auto& q:slots)if(!(in>>std::quoted(q.name))||!validName(q.name)||!load(q.platforms))return;
        if(modern){
            if(!(in>>header>>dossier.station)||header!="KURS"||dossier.station<0||dossier.station>8)return;
            for(int k=0;k<(v3?11:v4?21:v5?33:v6?48:v7?64:v8?80:castSize);k++)for(int j=0;j<3;j++){
                int earned,worn;
                if(!(in>>std::quoted(header)>>earned>>worn)||header!=roles[k].name+"."+badgeId[j]||
                   worn<0||earned<worn||earned>1)return;
                dossier.earned[k]|=earned<<j;dossier.wear[k]|=worn<<j;
            }
        }
        if(!(in>>header))return;
        if(header=="TOOLS"){
            auto readTools=[&](auto& a){for(int& v:a)if(!(in>>v))return false;return toolsOK(a);};
            if(!readTools(tools))return;
            for(auto& q:slots)if(!readTools(q.tools))return;
            if(!(in>>header))return;
        }
        if(header!="END")return;
    }
    if(in>>header)return;
    for(auto& q:slots)for(auto d:q.platforms)
        if(!(d.x>=120&&d.x+d.w<=1160&&d.w>=120&&d.w<=936&&d.y>=205&&d.y<=535))return;
    if(!legacy&&!usable(current))return;
    workshop=usable(current)?current:presets[0];plans=slots;selectedPlan=index;
    workshopTools=tools;book=dossier;records=a;progress=cp;corrupt=saveFailed=false;
}

#endif
