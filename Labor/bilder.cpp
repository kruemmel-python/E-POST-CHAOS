#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    SDL_Init(0);
    for(int w:{800,1280,1920}){
        auto paper=SDL_CreateSurface(w,w*9/16,SDL_PIXELFORMAT_ARGB8888);
        r=SDL_CreateSoftwareRenderer(paper);
        if(!r)return 2;
        SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);SDL_SetRenderScale(r,w/1280.f,w/1280.f);
        tr={};scene=Lobby;opt={};cursor=0;page=0;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;t=.4f;
        auto snap=[&](string name){
            render();SDL_RenderPresent(r);
            if(!SDL_SavePNG(paper,(name+"-"+to_string(w)+".png").c_str()))exit(2);
        };
        snap("Schichtplan");openPage(2);snap("Werkstatt");openPage(0);
        opt.stage=5;mode[2]=mode[3]=3;begin();frame=256;ev=0;evTime=400;
        for(int i=0;i<4;i++){p[i].x=604+i*23;p[i].y=535-(i%2)*13;p[i].ground=0;}
        snap("Dichte");
        clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(paper);
    }
    SDL_Quit();
}
