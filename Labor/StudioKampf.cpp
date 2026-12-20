#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    using namespace hub;
    if(!SDL_Init(0))return 1;
    home=std::filesystem::current_path();
    if(std::filesystem::exists(home/"Mods"/"MeinStudio.epmod"))return 2;
    mods::Pack oldPack,readback;
    if(!mods::parse(home/"Mods"/"Nachtschalter.epmod",oldPack))return 3;
    editor::fresh();
    auto& a=editor::project;
    a.author="Labor";a.decor=34;a.style.passiveId=47;
    a.chapters.push_back(a.chapters[0]);a.chapters[0].yes=2;a.chapters[0].no=2;a.chapters[1].rule=4;
    if(!editor::publish())return 4;
    if(!mods::parse(home/"Mods"/"MeinStudio.epmod",readback)||readback.chapters.size()!=2||
       readback.chapters[1].rule!=4||readback.decor!=34||readback.style.passiveId!=47)return 5;
    mods::scan();
    if(mods::packs.size()!=2)return 6;
    std::cout<<"Nachtschalter, Export, Reimport und Mod-Scan OK\n";
    SDL_Quit();
}
