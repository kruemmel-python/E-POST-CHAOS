#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
// Read namespaced, temporary copies only. Never write into the source directory.
int main(){
    namespace c=hub::campus;
    namespace b=c::board;
    namespace fs=std::filesystem;
    const char* dir=std::getenv("EPOST_CAMPUS_FIXTURE");
    if(!dir||fs::exists("Firma.txt")||fs::exists("Konzern160.bin"))return 3;
    for(auto name:{"Firma.txt","Konzern160.bin"})fs::copy_file(fs::path(dir)/name,name);
    saveFile=fs::current_path()/"Stempelpass.txt";
    hub::firm::load();c::resetDay();
    if(hub::firm::bad||b::protectedFile)return 4;
    auto& d=hub::firm::data;
    auto& e=c::economy::state;
    auto show=[&](){
        std::cout<<"Strategie "<<e.strategy<<" Schicht "<<d.staff<<" Bedarf "<<c::build160::staffNeed()
          <<" Besetzt "<<c::build160::placed<<" Verschleiss Produktion "<<c::build160::state.wear[0]
          <<" Wartung "<<e.autoFix<<" Tagesbudget "<<e.limit<<" Verbraucht "<<e.spent
          <<" Kosten je Takt "<<c::build160::expense()<<std::endl;
    };
    c::extraOpen(45);b::show();show();
    if(!e.strategy){b::action(6,0,1);std::cout<<"Manuell -> Gewinn in der Kopie"<<std::endl;}
    for(int j=0;j<30;j++)c::elapse();
    show();
    if(!SDL_Init(0))return 5;
    auto surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 6;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    b::selectPage(15);b::draw();flush();SDL_RenderPresent(r);
    if(!SDL_SavePNG(surface,"Campus-nachher.png"))return 7;
    bool ok=d.staff>=c::build160::staffNeed()&&c::build160::placed==c::build160::staffNeed()&&c::build160::expense()>0;
    c::save();hub::firm::load();c::resetDay();show();
    if(!ok||hub::firm::bad||b::protectedFile||c::build160::placed!=c::build160::staffNeed())return 8;
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();
}
