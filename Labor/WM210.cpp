#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    using namespace online;
    namespace m=hub::broadcast::marathon;
    SDL_Init(0);
    saveFile=std::filesystem::current_path()/"Stempelpass.txt";
    const bool broadcaster=internet::env("EPOST_WM_AUTO")=="1";
    std::ofstream out(broadcaster?"TVHost.txt":"TVGuest.txt");
    if(broadcaster)station::begin();
    else{
        publicRooms::hubAddress=internet::env("EPOST_KRVN_BROKER");
        watchOnly=true;publicRooms::refresh();
        while(publicRooms::pending){publicRooms::pump();SDL_Delay(12);}
        if(publicRooms::rows.size()!=1){out<<"LIST "<<message<<std::endl;return 12;}
        auto row=publicRooms::rows[0];
        if(row.title!="TV-WM"||!row.relayOnly||!row.spectate||row.locked)return 13;
        publicRooms::enter(row.code,true);
    }
    int prior=0,visits=0;string last;
    auto start=SDL_GetTicks();
    for(;SDL_GetTicks()-start<55000;SDL_Delay(5)){
        online::poll();station::tick();
        if(state==Off&&!broadcaster){out<<"OFF "<<message<<std::endl;return 14;}
        if(internet::ready&&tv::running&&tv::show==1&&scene==Round){
            if(!broadcaster&&viewer&&frame>40){
                out<<"WATCH "<<tv::cycle<<" "<<tv::match<<" "<<frame<<std::endl;
                if(++visits>125){leave();return 0;}
            }
            if(broadcaster&&last!=internet::roomCode){
                out<<"READY "<<tv::cycle<<" "<<tv::match<<" "<<frame<<std::endl;
                if(tv::match<prior)return 16;
                last=internet::roomCode;
                if(++visits==2){leave();return 0;}
            }
            if(broadcaster)prior=tv::match;
        }
        Keys local[4]{},other{};
        t+=1.f/60;online::advance(local,other);m::advance();
    }
    out<<"timeout "<<message<<std::endl;
    return 17;
}
