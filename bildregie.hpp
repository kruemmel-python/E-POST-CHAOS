#pragma once
SDL_Texture *pixel=nullptr,*focus=nullptr,*ghost=nullptr;
bool history=false;
void discard(){
    studio::reset();
    for(auto ptr:{&pixel,&focus,&ghost}){if(*ptr)SDL_DestroyTexture(*ptr);*ptr=nullptr;}
    history=false;
}
void shutdown(){
    campus::control::closeConsole();leben::close();campus::save();tech::stop();mods::stop();
    if(portal::enabled){preferences();modi::flushSeason();if(!home.empty())std::ofstream(home/"Lauf.txt")<<"OK";}
    studio::clip.close(true);discard();
}
void update(float delta){campus::update(delta);if(editor::preview&&!firm::modded){panel=32;selection=0;editor::preview=false;}firm::approach(delta);if(panel==13)studio::update(delta);}
Point before[4]={{0,0},{0,0},{0,0},{0,0}};
int prevId=-1,prevFrame=0;
void previous(){
    prevId=desk::sheet.id;prevFrame=frame;
    for(int i=0;i<4;i++)before[i]={p[i].x,p[i].y};
}
int wings=0;
void resize(){
    int w,h;if(!SDL_GetRenderOutputSize(r,&w,&h)||h<=0)return;
    wings=clamp(int(360.*w/h)-640,0,1200);
    if(wings<86)wings=0;
    SDL_SetRenderLogicalPresentation(r,1280+wings*2,720,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_Rect center{wings,0,1280,720};
    SDL_SetRenderViewport(r,&center);
}
void extras(){
    if(!wings)return;
    SDL_SetRenderViewport(r,nullptr);
    for(int j:{0,1}){
        float x=j?wings+1280:0;
        box(x,0,wings,720,0x14162b);
        for(int i=0;i<16;i++)box(x,i*45,wings,41,0x1e2645);
        box(x+(j?0:wings-5),0,5,720,gold);
        if(wings<131)continue;
        float mid=x+wings*.5f;
        if(scene==Round||scene==Pause||scene==Result){
            for(int i=0;i<2;i++){
                int id=i*2+j;float y=180+350*i;
                if(!p[id].mode)continue;
                actor(p[id].k,mid,y+18,1,j?-1:1,0,0,0,p[id].hp==0);
                label("P"+to_string(id+1),mid,y-119,25,tags[id],1);
                label(to_string(run.stats[id].kos)+" K. o.",mid,y+53,19,milk,1);
                label(to_string(run.stats[id].hits)+" Treffer",mid,y+84,16,pale,1);
            }
        }else{
            envelope(mid,281,73,j?gold:milk);
            label(j?"1.5.3":"E-POST",mid,366,24,gold);
            label(j?ranks[rank()]:"CHAOS",mid,399,19,milk,1,0,wings-28);
        }
    }
    flush();SDL_Rect center{wings,0,1280,720};SDL_SetRenderViewport(r,&center);
}
void renderFrame(float alpha){
    if(!portal::enabled){render();return;}
    bool live=scene==Round&&!viewOptions.calm()&&!online::panel&&!modi::visible;
    bool tv=live&&broadcast::live()&&frame>0;
    bool zoom=live&&dynamic&&display::activeFX(display::Zoom)&&((shake>0&&desk::sheet.peak)||cinema::peak()||tv);
    bool trail=live&&(motion||cinema::peak());
    bool spectator=online::cameraActive();
    bool raster=portal::retro||(live&&evTime>0&&ev==84);
    bool fx=(trail||zoom||raster||spectator)&&panel!=13;
    bool tween=blend&&scene==Round&&prevId==desk::sheet.id&&prevFrame==frame-1&&!online::client();
    Point after[4]={{0,0},{0,0},{0,0},{0,0}};
    for(int i=0;i<4;i++){
        auto& f=p[i];after[i]={f.x,f.y};
        if(tween&&abs(f.x-before[i].x)<45&&abs(f.y-before[i].y)<45){
            f.x=before[i].x+(f.x-before[i].x)*alpha;f.y=before[i].y+(f.y-before[i].y)*alpha;
        }
    }
    auto target=[](SDL_Texture*& tex,int w,int h){
        if(!tex)tex=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_TARGET,w,h);
        return tex!=nullptr;
    };
    if(fx&&target(focus,1280,720)&&SDL_SetRenderTarget(r,focus)){
        render();SDL_SetRenderTarget(r,nullptr);
        SDL_SetRenderDrawColor(r,13,16,32,255);SDL_RenderClear(r);
        SDL_FRect dst{0,0,1280,720};
        SDL_RenderTexture(r,focus,nullptr,&dst);
        if(spectator){auto src=online::camera();SDL_RenderTexture(r,focus,&src,&dst);}
        else if(zoom){
            float left=1280,right=0;
            for(int i=0;i<4;i++)if(active(i)){left=min(left,p[i].x);right=max(right,p[i].x);}
            float z=(tv?.6f+.35f*sin(frame*.017f):cinema::peak()?1.f:min(1.f,shake*.12f))*clamp((1140-right+left)/250.f,0.f,1.f);
            SDL_FRect src{clamp((left+right)*.05f,0.f,128.f)*z,85+27*z,1280-128*z,512-45*z},space{0,85,1280,512};
            SDL_RenderTexture(r,focus,&src,&space);
        }
        if(trail&&target(ghost,1280,720)){
            if(history){
                SDL_SetTextureBlendMode(ghost,SDL_BLENDMODE_BLEND);SDL_SetTextureAlphaMod(ghost,42);
                SDL_FRect field{0,80,1280,534};SDL_RenderTexture(r,ghost,&field,&field);
            }
            if(SDL_SetRenderTarget(r,ghost)){SDL_RenderTexture(r,focus,nullptr,&dst);history=true;SDL_SetRenderTarget(r,nullptr);}
        }else history=false;
        if(raster&&target(pixel,480,270)&&SDL_SetRenderTarget(r,pixel)){
            SDL_SetTextureScaleMode(pixel,SDL_SCALEMODE_NEAREST);SDL_RenderTexture(r,focus,nullptr,nullptr);
            SDL_SetRenderTarget(r,nullptr);SDL_RenderTexture(r,pixel,nullptr,&dst);
        }
    }else{render();history=false;}
    extras();tech::monitorFrame();
    for(int i=0;i<4;i++){p[i].x=after[i].x;p[i].y=after[i].y;}
}
