// Run in an isolated copy of the output folder from Labor/TV200.cpp.
// Reads TV200-1.txt and TV200-1-*.epcr, writes a silent AVI clip.
#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    SDL_Init(0);
    auto surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 2;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    namespace m=hub::broadcast::marathon;
    saveFile=std::filesystem::current_path()/"Stempelpass.txt";
    portal::visible=false;portal::enabled=true;scene=Lobby;hub::panel=29;
    command(SDLK_M);command(SDLK_DOWN);
    if(m::locked||!m::menu||m::series!=m::Full||m::st.best[0]<=0)return 3;
    command(SDLK_H);
    if(hub::panel!=13||!studio::playing||!studio::highlight||studio::length()<3)return 4;
    for(int i=0;i<1200&&studio::playing;++i)studio::update(1.f/60);
    if(studio::index!=studio::length()-1)return 5;
    command(SDLK_V);
    if(studio::index!=0||studio::remaining!=studio::length())return 6;
    render();SDL_RenderPresent(r);
    command(SDLK_ESCAPE);
    if(studio::remaining||std::filesystem::exists(studio::clip.file)||hub::panel!=13)return 7;
    command(SDLK_V);
    for(int i=0;i<240&&studio::remaining;++i){render();SDL_RenderPresent(r);}
    if(studio::clip.failed||studio::remaining||studio::clip.total!=studio::length())return 8;
    std::cout<<"frames="<<studio::length()<<" file="<<studio::clip.file<<std::endl;
    studio::reset();clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();
    return 0;
}
