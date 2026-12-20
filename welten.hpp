#pragma once
const C accents[]={gold,0x68efd7,0x50e4fb,0xff963d,0xff66bd,0xffcc76,0x84f78e,0x5becdc,0xfab977,0xffcb43,0x83cfff,0xff8292,0x72eeff,0xfb9863,0xffda49,0x9ef8b9,0x64ffbc,0xff6961,0xffce68,0xffbf43,0x68ffdc,0xf6c368,0xfa7ad9,0xc0fff3,0x73caff,0x91f58a,0xff994a,0x93f778,0xfb7d3c,0x68eafa,0x45dffc,0xff7849,0xffca64,0x45ed9b,0xdd98ff,0xf54565,0x6fffbe,0xcc69ff,0x59ddff,0xffc246,0xff744b,0x6eedff,0xf5c160,0xb6fe59,0xff679d,0x70ffe3,0xb7bdff,0xff8353,0xe898ee,0xffdb77,0x77edff,0xffbc66,0x70ffae,0xff6981,0xe8c585,0xab83ff,0xf96666,0x66f98f,0xb966f9,0xf9e266,0x66e8f9,0xf966be,0x95f966,0x666cf9,0xf98966,0x66f9b3,0xdc66f9,0xeef966,0x66c4f9,0xf9669b,0x72f966,0x8366f9,0xf9ad66,0x66f9d6,0xf966f4,0xcaf966,0x66a1f9,0xf96678,0x66f97e,0xa766f9,0xe85e5e,0x62e85e,0x5e67e8,0xe85e6b,0x6fe85e,0x5e74e8,0xe85e78,0x7de85e,0x5e81e8,0xe85e86,0x8ae85e,0x5e8ee8,0xe85e93,0x97e85e,0x5e9ce8,0xe85ea0,0xa4e85e,0x5ea9e8,0xe85ead,0xb2e85e};
const C skies[]={0x406281,0x357879,0x181743,0x974563,0x533556,0x653d70,0x183a50,0x305a77,0x77514c,0x513155,0x21214b,0x714467,0x2e4663,0x614153,0x313867,0x825c73,0x103044,0x322543,0x79424f,0x282e46,0x2d4551,0x525882,0x472659,0x21345a,0x102944,0x3e5a56,0x70435a,0x0d293e,0x503b63,0x435c91,0x0b3455,0x623648,0x514041,0x1d3c52,0x372446,0x124b45,0x102436,0x231538,0x144552,0x15334e,0x344163,0x295a86,0x433746,0x1d3940,0x433252,0x123044,0x191c40,0x572f45,0x472e5b,0x193864,0x123b57,0x191735,0x102e39,0x613658,0x563e42,0x26204b,0x214b51,0x212f51,0x302151,0x4c2151,0x512139,0x512521,0x514221,0x445121,0x275121,0x215137,0x214e51,0x213251,0x2d2151,0x492151,0x51213c,0x512221,0x513f21,0x475121,0x2a5121,0x215135,0x215151,0x213551,0x2a2151,0x472151,0x522222,0x245222,0x222552,0x522227,0x285222,0x222a52,0x52222b,0x2d5222,0x222e52,0x522230,0x315222,0x223352,0x522235,0x365222,0x223852,0x522239,0x3b5222,0x223c52,0x52223e,0x3f5222};
static_assert(std::size(skies)==arenaCount&&std::size(accents)==arenaCount);
void skyline(bool night){
    C light=night?0x84ceff:0xffc475;
    for(int j=0;j<20;j++)box(-20,25*j,1320,26,light,9*j);
    if(night)for(int j=0;j<74;j++)oval((j*373)%1280,(j*71)%257,1+j%2,1+j%2,milk,160);
    oval(927,184,121,121,light,48);oval(927,184,88,88,light);
    if(night)oval(959,162,69,69,skies[stage]);
    else for(int j=0;j<6;j++)box(829,195+j*13,198,2+j,0xf39777);
    for(int j=-1;j<24;j++){
        float x=j*59,y=243+97*sin(j*4.4f);
        box(x,y,58,452,night?0x272c62:0x684568);
        box(x+5,y-8,43,12,night?0x272c62:0x684568);
        for(int a=0;a<3;a++)for(int b=0;b<7;b++)
            if((a+j+b)%3)box(x+7+a*16,y+12+b*21,10,12,light,(a+b+j)%5==0?130:47);
    }
}
void drawBackdrop(){
    box(-24,-24,1330,800,skies[stage]);
    if(stage==2||stage==3||stage==5)skyline(stage==2);
}
void backdrop(){
    if(stage!=2&&stage!=3&&stage!=5){drawBackdrop();return;}
    flush();
    if(skylineStage!=stage){
        discardSkyline();
        // Keep 24 pixels of overscan so the camera can shake without exposing a border.
        auto target=SDL_GetRenderTarget(r);
        auto tex=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_TARGET,1328,768);
        if(!tex||!SDL_SetTextureBlendMode(tex,SDL_BLENDMODE_NONE)||!SDL_SetRenderTarget(r,tex)){
            if(tex)SDL_DestroyTexture(tex);
            drawBackdrop();return;
        }
        auto original=tr;tr={24,24};drawBackdrop();flush();tr=original;
        SDL_SetRenderTarget(r,target);
        skylineTexture=tex;skylineStage=stage;
    }
    SDL_FRect dst{tr.x-24,tr.y-24,1328,768};
    if(!SDL_RenderTexture(r,skylineTexture,nullptr,&dst)){discardSkyline();drawBackdrop();}
}
#include "kulissen.hpp"
void room(){
    C c=accents[stage];backdrop();
    if(stage>=7||(stage==6&&run.custom[0]))workplace(stage==6?clamp(run.custom[0]+6,7,arenaCount-1):stage);
    else if(stage==1){
        for(int j=0;j<17;j++)for(int a=0;a<7;a++)
            box(j*78,57+a*66,75,63,(j+a)%2?0x629796:0x588c91);
        box(0,429,1280,190,0x345868);box(0,420,1280,16,0xffbd73);
        for(int j=0;j<4;j++){
            float x=82+363*j;line(x,0,x,104,4,ink);
            oval(x,115,41,12,milk);poly(0x243849,{{x-13,81},{x+13,81},{x+50,114},{x-50,114}});
            poly(0xfffcd3,{{x-30,116},{x+30,116},{x+155,422},{x-155,422}},34);
        }
        for(int j=0;j<2;j++){
            float x=j?1001:32;
            box(x,214,247,202,ink);box(x+7,221,233,189,0x34525f);
            box(x+25,234,198,53,0x132d3d);
            label(j?"ENTKOFFEINIERT":"DOPPELT STARK",x+124,260,22,c);
            for(int i=0;i<4;i++)oval(x+50+i*49,305,10,10,i==int(t*2)%4?gold:0x678688);
            box(x+23,330,200,70,ink);box(x+110,330,26,19,0xa0becc);
            for(int i=0;i<3;i++)oval(x+122,352+std::fmod(t*63+i*13,33.f),3,5,0xc97940);
            box(x+96,369,53,26,milk);box(x+112,375,20,13,red);
        }
        disc(640,149,74,74,milk,6);
        for(int i=0;i<12;i++){float a=tau*i/12;line(640+61*cos(a),149+61*sin(a),640+68*cos(a),149+68*sin(a),4,ink);}
        line(640,149,601,149,6,ink);line(640,149,640,94,5,ink);
        line(640,149,640+54*cos(t),149+54*sin(t),2,red);oval(640,149,6,6,ink);
    }else if(stage==2||stage==5){
        for(int i=0;i<=6;i++){box(i*214-9,0,18,520,ink);box(i*214,0,4,520,0x444361);}
        box(-10,80,1300,11,ink);
        box(-10,416,1300,150,0x28213f);
        if(stage==2){
            for(int s:{0,1})for(int a=0;a<2;a++){
                float x=(s?1053:-5)+a*117;
                box(x,103,114,439,ink);box(x+4,107,105,430,0x363964);
                for(int j=0;j<12;j++){
                    box(x+8,118+j*34,97,30,0x171d3a);
                    for(int i=0;i<6;i++)box(x+14+i*10,127+j*34,4,10,0x363c64);
                    oval(x+89,133+j*34,5,5,(j+a+int(t*6))%4?c:red);
                }
            }
            for(int i=0;i<13;i++)box(242+i*66,std::fmod(t*80+i*47,360.f)+89,3,44,c,85);
        }else{
            for(int side:{0,1}){
                float x=side?1159:-14;box(x,82,141,452,0x482039);
                for(int i=0;i<4;i++)box(x+8+i*34,82,14,452,0x692848);
                box(x,343,145,16,gold);
            }
            stripe(462,105,352,55,ink);label("VORSTAND   •   18. ETAGE",642,132,22,c,1);
            for(int i=0;i<5;i++){float x=134+i*224;box(x,359,110,142,0x402c42);box(x+8,366,94,119,0x573449);}
        }
    }else if(stage==3){
        for(int j:{0,1}){
            float x=52+1120*j;
            box(x,80,33,420,ink);box(x+5,84,21,415,0xb45d3f);
            box(x-151,108,308,22,ink);box(x-151,111,308,11,0xd97542);
            for(int k=0;k<8;k++)line(x-141+k*35,105,x-106+k*35,69,6,ink);
            box(x-150,69,296,7,ink);
        }
        for(int j=0;j<7;j++){
            float x=202*j-40,y=385-(j%2)*37;
            box(x,y,198,133,ink);box(x+4,y+4,190,125,j%2?0x995344:0x465b73);
            for(int k=0;k<9;k++)box(x+12+k*21,y+12,9,108,ink,65);
            box(x+16,y+18,69,24,pale);box(x+22,y+24,56,4,ink);box(x+22,y+31,35,3,ink);
        }
        for(int j=0;j<19;j++){
            float x=std::fmod(t*(wind()?473:80)+j*187,1480.f)-100;
            if(wind()<0)x=1280-x;
            float y=83+std::fmod(j*123.f,397.f);
            line(x,y,x+56,y,2,milk);
        }
    }else if(stage==4){
        for(int j=0;j<5;j++){
            float x=56+j*292;box(x-54,0,108,446,0x322543);
            box(x-42,0,84,462,0xcfbcc0);
            for(int a=0;a<10;a++){float y=std::fmod(t*122+a*52,520.f)-45;
                box(x-34,y,67,6,0x866981);box(x-34,y+10,47,3,0xaf8b9b);
                for(int h=0;h<3;h++)box(x-34+h*22,y+20,17,14,h==0?0xc64a86:h==1?0x328eaa:0xe6a931);
            }
            for(int k=0;k<2;k++){
                float y=170+k*239;
                disc(x,y,76,76,0x83668f,8);disc(x,y,48,48,0x382746,5);
                for(int h=0;h<6;h++){
                    float a=t*2*(k?1:-1)+h*tau/6;oval(x+61*cos(a),y+61*sin(a),8,8,ink);
                }
                oval(x,y,19,19,c);
            }
        }
        box(-20,0,1320,580,ink,55);
    }else{
        for(int j=0;j<34;j++)box(j*40,0,2,580,0x34607a);
        for(int j=0;j<15;j++)box(0,j*40,1280,2,0x34607a);
        label("SONDERANFERTIGUNG",640,130,38,0x5391a0);
    }
    box(-18,523,1320,136,ink);
    for(int i=0;i<4;i++){
        if(rule==DeskGames&&i)continue;
        auto d=decks[i];float h=i?27:51;
        box(d.x-4,d.y-3,d.w+8,h+7,ink);box(d.x,d.y,d.w,h,0x37475d);
        box(d.x,d.y,d.w,10,c);box(d.x,d.y,d.w,3,milk);
        for(int j=0;j<d.w-31;j+=32)stripe(d.x+5+j,d.y+14,12,h-17,ink,9);
        if(!i)for(int k=0;k<21;k++)box(d.x+std::fmod(935+44*k+belt()*std::fmod(t*38,445.f),920.f),d.y,8,10,ink);
        if(i&&stage==1){box(d.x+9,d.y+28,7,28,ink);box(d.x+d.w-16,d.y+28,7,28,ink);
            for(int side:{0,1})disc(d.x+13+side*(d.w-26),d.y+52,7,7,pale);}
    }
}
void drawChief(){
    auto b=run.chief;float x=b.x,y=b.y;
    C c=b.phase?red:gold;
    for(int side:{-1,1})for(int j=0;j<3;j++){
        float a=t*3+j,X=x+side*(113+22*sin(a)),Y=y-96+j*77+13*cos(a);
        float elbow=x+side*(78+j*9);
        line(x,y,elbow,Y+24,20,ink);line(x,y,elbow,Y+24,11,0x687790);
        line(elbow,Y+24,X,Y,15,ink);disc(elbow,Y+24,10,10,c,4);
        disc(X,Y,20,18,c,4);box(X-13,Y+7,26,5,0xaa3e39);
    }
    box(x-69,y-112,138,169,ink);box(x-60,y-102,120,146,0x952844);
    actor(3,x,y+54,1.58f,1,0,0,0,b.flash>0);
    poly(ink,{{x-87,y},{x+87,y},{x+57,y+65},{x-57,y+65}});
    box(x-63,y+7,126,30,c);label("CHEF",x,y+21,24,ink);
    for(int j:{-1,1})disc(x+j*41,y+65,14,14,0x687790,4);
    if(b.flash)star(x,y-24,54,milk);
    if(b.cycle>=90){
        if(b.action==0){
            box(b.aim-91,68,182,465,red,72);
            box(b.aim-91,68,4,465,red);box(b.aim+87,68,4,465,red);
            poster("!",b.aim,180,69,red);
        }else if(b.action==1)for(int j=0;j<7;j++)poster("!",215+j*142,116,40,gold);
        else box(0,470,1280,60,red,95);
    }
}
void stageObjects(){
    if(rule==Chief)drawChief();
    if(rule==Targets){
        float x=run.tx,y=run.ty;
        disc(x,y,33,33,red,4);oval(x,y,25,25,milk);oval(x,y,20,20,red);envelope(x,y,28,gold);
    }
    for(auto c:run.coins){
        disc(c.x,c.y,18,19,gold,3);envelope(c.x,c.y,24);
    }
}
void scoreboard(){
    if(rule>=Cup)return;
    stripe(-12,0,253,41,ink);label(stages[stage],115,20,21,accents[stage],1,0,216);
    stripe(1050,0,253,41,ink);
    string status=scene==Replay?"REPLAY    /    ESC":onlyBots()?"KI  /  ESC   PAUSE":"ESC   PAUSE";
    if(online::client())status=online::watching()?"ZUSCHAUER   /   F5":"DU  •  P"+to_string(online::seat+1)+"   /   F5";
    label(status,1164,20,17,milk,1);
    string banner=opt.rule==Tour?to_string(chapter+1)+"/6   "+missions[chapter]:rules[rule];
    if(rule==Targets)banner+="    "+to_string(run.count)+" / 10";
    if(timed())banner+="    "+durationText(limit-frame);
    if(rule==Survival)banner+="    "+to_string(run.count)+" erledigt";
    if(rule==Practice)banner=string(run.dummy?"Dummy":"Gegner")+"   T   KI     I   Item     R   Reset";
    if(wind())banner+=wind()>0?"   WIND >>>":"   <<< WIND";
    if(rule==Chief){
        auto b=run.chief;
        const string alert[]={"STEMPEL!","AKTENREGEN!","SPRINGEN!"};
        banner=b.cycle>=90?alert[b.action]:b.phase?"CHEF IN RAGE":"PRODUKTIONSLEITER";
        banner+="    "+to_string(b.health)+" / "+to_string(b.maximum);
        box(373,40,534,16,ink);box(377,43,526.f*b.health/b.maximum,9,b.phase?red:gold);
    }
    stripe(365,0,540,42,ink);label(banner,640,20,20,gold,1,0,510);
}
