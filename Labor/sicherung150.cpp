// Only writes to a new scratch profile. Needs the real TATARUS library next to the executable.
#include <set>
#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    namespace fs=std::filesystem;
    using namespace hub;
    if(!SDL_Init(0))return 1;
    auto root=fs::current_path()/"Archivprobe";
    if(!fs::create_directory(root))return 2;
    saveFile=root/"Stempelpass.txt";
    portal::enabled=true;
    archive::reload(root);
    card.name="Archivtest";
    card.pic=99;
    saveBook();
    if(!hub::save()||!firm::store())return 3;
    campus::record(99,10,-1,99);
    campus::save();
    campus::club.credits=761;
    campus::saveClub();
    if(!archive::sound()||archive::files(root)<384)return 4;
    auto ready=[](){
        for(int i=0;i<900;i++){
            SDL_Delay(100);
            std::lock_guard lock(leben::guard);
            if(leben::out.state>=0&&leben::out.values[0].steps>0)return true;
        }
        return false;
    };
    leben::open(root);
    if(!ready()){leben::close();return 5;}
    leben::close();
    leben::open(root);
    if(!ready()){leben::close();return 6;}
    auto folder=root/"Export";
    bool saved=archive::snapshot(folder);
    bool running=leben::service.joinable();
    leben::close();
    archive::Population expected,prior,actual;
    if(!saved||!running||!archive::inspect(folder,expected,true)||expected.mask!=3)return 7;
    std::cout<<"100 Mitarbeiter in zwei Generationen exportiert und entpackt, Dienst neu gestartet."<<std::endl;
    campus::club.credits=112;campus::saveClub();campus::record(99,10,-1,1);campus::save();
    if(!archive::inspect(root,prior,true)||prior.mask!=3)return 8;
    auto file=folder/"TATARUS-150"/"1"/"99.epc";
    auto data=speicher::read(file);
    data[8]^=0x40;speicher::write(file,data);
    if(archive::restore(folder)||campus::club.credits!=112||!archive::inspect(root,actual,false)||actual!=prior)return 9;
    data[8]^=0x40;speicher::write(file,data);
    auto marker=folder/"TATARUS-150"/"0"/"ready";
    fs::rename(marker,folder/"Marker");
    if(archive::restore(folder)||campus::club.credits!=112)return 10;
    fs::rename(folder/"Marker",marker);
    HANDLE lock=CreateFileW((root/"TATARUS-150"/"spiel.lock").c_str(),GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(lock==INVALID_HANDLE_VALUE)return 11;
    bool accepted=archive::restore(folder);CloseHandle(lock);
    if(accepted||campus::club.credits!=112)return 12;
    HANDLE denied=CreateFileW((root/"Sport.txt").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(denied==INVALID_HANDLE_VALUE)return 17;
    accepted=archive::restore(folder);CloseHandle(denied);
    if(accepted||campus::club.credits!=112||campus::diary[99].size()!=2||
       !archive::inspect(root,actual,false)||actual!=prior)return 18;
    std::cout<<"Gesperrte Sportakte beim Einspielen rollt Biografie und Profil zurueck."<<std::endl;
    std::cout<<"Manipuliertes Archiv, fehlendes ready und konkurrierender Prozess abgewiesen."<<std::endl;
    if(!archive::restore(folder)||campus::club.credits!=761||campus::diary[99].size()!=1)return 13;
    if(!archive::inspect(root,actual,true)||actual!=expected)return 14;
    if(!archive::inspect(root/"VorImport",actual,true)||actual!=prior)return 15;
    leben::open(root);
    bool active=ready();
    {std::lock_guard lock(leben::guard);active=active&&leben::out.state==1;}
    leben::close();
    if(!active)return 16;
    std::cout<<"Sport, Biografie und beide Generationen importiert. VorImport und echter TATARUS-Neustart OK."<<std::endl;
    SDL_Quit();
}
