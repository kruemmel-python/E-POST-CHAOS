#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    namespace tv=online::tv;
    namespace m=hub::broadcast::marathon;
    SDL_Init(0);
    auto surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);if(!r)return 2;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    portal::visible=false;portal::enabled=true;scene=Lobby;hub::panel=0;
    online::state=online::Hosting;
    tv::open(2);
    if(!tv::running||tv::show!=2)return 3;
    tv::key(SDLK_8);
    tv::draw();
    SDL_RenderPresent(r);
    SDL_SavePNG(surface,"Firma210.png");
    int before=tv::shift.staff;
    tv::deadline=0;m::advance();
    if(tv::shift.round!=2||tv::shift.staff!=min(100,before+3)||tv::shift.output<=0)return 4;
    auto msg=tv::packet();
    if(!tv::receive(msg)||tv::receive(msg+"x")||tv::receive(msg.substr(0,msg.size()-1)))return 5;
    tv::stop();tv::open(1);
    if(!tv::running||tv::show!=1||m::total()!=181)return 6;
    int games=0;unsigned steps=0;
    while(m::on&&tv::cycle==1&&steps++<1100000){
        if(tv::match!=m::st.pos||m::st.pos>games)return 7;
        if(tv::match==games){
            ++games;
            if(!tv::receive(tv::packet()))return 8;
            if(games==1){render();SDL_RenderPresent(r);SDL_SavePNG(surface,"WM210.png");}
        }
        t+=1.f/60;Keys keys[4]{};
        hub::previous();tick(keys);hub::finish();hub::broadcast::tick();wed::advance();m::advance();
    }
    std::cout<<"Games "<<games<<" champion "<<tv::champion<<" cycle "<<tv::cycle<<" steps "<<steps<<std::endl;
    if(games!=181||tv::cycle!=2||tv::champion<0||m::st.pos!=0||!m::on)return 9;
    m::key(SDLK_ESCAPE);
    return tv::running?10:0;
}
