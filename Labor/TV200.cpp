#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
 SDL_Init(0);auto surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
 r=SDL_CreateSoftwareRenderer(surface);if(!r)return 2;
 SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);namespace m=hub::broadcast::marathon;
 std::ofstream out("Sendungen.tsv");
 saveFile=std::filesystem::current_path()/"Stempelpass.txt";
 portal::visible=false;portal::enabled=true;scene=Lobby;hub::panel=29;
 if(!m::selfTest())return 4;
 command(SDLK_M);command(SDLK_DOWN);command(SDLK_F6);
 int last=-1;unsigned long long steps=0;
 while(m::on&&steps++<17000000){
   if(m::st.pos!=last){
     last=m::st.pos;out<<last<<"\t"<<m::title(m::entry)<<"\t"<<hub::panel<<"\t"<<m::st.fault<<"\t"<<stage<<"\t"<<rule<<std::endl;
     render();SDL_RenderPresent(r);
   }
   t+=1.f/60;Keys keys[4]{};
   hub::previous();
   if(gross::active()){Keys party[8]{};gross::tick(party);}else tick(keys);
   if(last<5)studio::record();
   hub::finish();hub::broadcast::tick();wed::advance();m::advance();hub::update(1.f/60);
 }
 out<<"END\t"<<m::st.pos<<"\t"<<m::total()<<"\t"<<m::st.fault<<"\t"<<m::st.skip<<"\t"<<steps<<std::endl;
 render();SDL_RenderPresent(r);
 if(!m::tableOpen||!SDL_SavePNG(surface,"Team-WM.png"))return 8;
 auto top=m::standings(m::st,181);
 for(auto row:top)out<<"TEAM\t"<<row.id+1<<"\t"<<row.group<<"\t"<<row.wins<<"\t"<<row.score()<<std::endl;
 m::Watch watch{};
 for(int i=0;i<2;++i){p[i]={};p[i].mode=3;p[i].hp=2;}
 for(int j=0;j<900;++j){++frame;if(watch.stalled(0))return 9;}
 if(!watch.stalled(0))return 10;
 p[0].attack=5;
 if(watch.stalled(0))return 11;
 if(m::st.best[2]<=0||!studio::loadHighlight(m::screenPath(2)))return 6;
 for(auto& row:m::st.visits)if(std::count(row,row+100,1)!=100)return 7;
 return (m::st.pos==m::total()&&m::st.fault==0&&m::st.skip==0)?0:5;
}