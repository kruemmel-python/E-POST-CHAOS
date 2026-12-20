#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
#include <iostream>
#include <cassert>
#ifdef NDEBUG
#error Assertions required
#endif
int main(){
    namespace ca=hub::campus;
    saveFile=std::filesystem::current_path()/"Stempelpass.txt";
    if(std::filesystem::exists("Sport.txt"))return 3;
    portal::enabled=true;hub::init();portal::visible=false;
    hub::open(53);
    command(SDLK_G);ca::loadClub();assert(ca::club.training[0]==1);
    command(SDLK_TAB);command(SDLK_T);ca::loadClub();
    assert(ca::club.team[0]==ca::candidate&&ca::club.training[0]==0);
    command(SDLK_G);ca::loadClub();assert(ca::club.training[0]==1);
    int titles=0;
    for(int id:{3,4,6}){
        int pts=0,start=ca::club.season;
        for(int i=0;i<13&&ca::discipline!=id;i++)command(SDLK_RIGHT);
        assert(ca::discipline==id);
        for(int j=1;j<=12;j++){
            command(SDLK_F6);assert(scene==Round&&rule==DeskGames&&cpuShow);
            Keys keys[4]{};
            for(int t=0;t<5000&&scene==Round;t++)tick(keys);
            assert(scene==Result&&modi::sportId()==id);
            pts+=winner==0?3:winner<0?1:0;
            if(j==12&&pts>=24)++titles;
            hub::broadcast::tick();hub::broadcast::tick();
            ca::loadClub();assert(!ca::sportBad&&ca::club.games==j%12&&ca::club.season==start+(j==12));
            assert(ca::club.points==(j==12?0:pts)&&ca::club.champions==titles);
            std::cout<<id<<" "<<j<<" "<<winner<<" "<<pts<<" "<<titles<<std::endl;
            command(SDLK_RETURN);assert(hub::panel==53);
        }
    }
}
