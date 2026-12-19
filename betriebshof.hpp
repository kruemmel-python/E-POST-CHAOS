#pragma once
namespace display {
enum Setting {Shadows,Glow,Reflections,Weather,Parallax,Crowd,Zoom,Spotlight,Victory,Shards,Feedback,Total};
bool on[Total]={true,true,true,true,true,true,true,true,true,true,true};
bool activeFX(int option){return on[option]&&(!viewOptions.calm()||option==Shadows||option==Reflections);}
}
void industrial(int id){
    using namespace display;
    const C c=accents[id];
    float clock=activeFX(Parallax)?t:0;
    if(id==21||id==23||id==26||id==28){
        oval(940,195,81,81,id==23?milk:c,157);
        for(int layer:{0,1})for(int j=0;j<21;j++){
            float x=std::fmod(j*73+1533-std::fmod(clock*(id==28?80:8)*(layer+1),1533.f),1533.f)-119;
            float y=211+layer*82+56*sin(j*12.23f);
            box(x,y,72,418,layer?0x343451:0x493959);
            for(int k=0;k<4;k++)box(x+7,y+11+k*25,48,7,c,72);
        }
    }
    for(int j=0;j<6;j++){
        float x=j*222-15;
        if(id==19){
            box(x,0,42,510,ink);stripe(x+4,307,28,150,gold,5);
            for(int k=0;k<4;k++)line(x,355+k*29,x+35,329+k*29,10,ink);
            box(x+46,411,173,66,j%2?red:0x628fcc);
            box(x+79,365,110,57,ink);box(x+87,372,89,37,0x699cc7);
            for(int k:{74,181})disc(x+k,478,20,20,ink);
            label("P "+to_string(j+1),x+118,208,38,milk);
        }
        if(id==20){
            for(int k=0;k<3;k++){
                float y=140+k*131;
                box(x,y+81,225,12,ink);
                for(int l=0;l<=2;l++)parcel(x+43+69*l,y+55,29);
                box(x,y,9,142,ink);
            }
        }
        if(id==21||id==23){
            if(id==23){box(x+8,323,214,177,0x723e46);box(x+31,369,163,53,0xffcf78);}
            float drift=id==21?9*sin(t*2):0;
            line(x+107,249,x+107,511,8,ink);
            poly(j%2?0xa33052:0xde7958,{{x+7,332},{x+107+drift,232},{x+218,332}});
            poly(milk,{{x+52,332},{x+107+drift,232},{x+158,332}},180);
            if(id==23)box(x+7,327,211,12,milk);
        }
        if(id==22){
            line(x,60,x+81,123,7,ink);
            disc(x+85,138,33,33,j%2?gold:0x82eaf6);
            if(activeFX(Glow))poly(j%2?gold:c,{{x+80,144},{x-115+100*sin(t+j),511},{x+161+100*sin(t+j),511}},50);
            for(int u=0;u<8;u++)box(x+u*26,434,21,-40-55*sin(t*4+u),c,110);
        }
        if(id==24||id==25){
            box(x,55,216,466,ink);box(x+8,67,199,462,skies[id]);
            for(int k=0;k<9;k++){
                float y=87+48*k;
                box(x+12,y,189,42,ink);
                if(id==24)for(int m=0;m<7;m++)box(x+23+m*24,y+9,13,16,(j+k+m+int(t*4))%6?0x293d54:c);
                else{box(x+24,y+5,162,28,0x6a846f);box(x+72,y+14,60,8,gold);}
            }
        }
        if(id==26&&j%2==0){
            box(x+50,30,11,490,gold);box(x+128,30,10,490,gold);box(x+20,97,491,12,gold);
            for(int k=0;k<6;k++)line(x+58,45+k*76,x+130,119+k*76,5,gold);
        }
        if(id==27){
            float a=clock*.65f+j*tau/6;
            float nx=640+371*cos(a),ny=311+180*sin(a);
            line(nx,ny,640,307,8,c);
            disc(nx,ny,34,34,ink);oval(nx,ny,21,21,c);
            if(!j){disc(640,307,90,90,ink);disc(640,307,57,57,c);}
        }
        if(id==28){
            float x1=std::fmod(x+1460-clock*425+7000*1460,1460.f)-110;
            box(x1,69,12,387,ink);box(0,141,1280,4,ink);box(x,419,240,92,0xb14942);box(x+23,437,164,45,ink);
        }
    }
    box(-18,10,1320,509,ink,96);
    if(activeFX(Weather)&&(id==23||id==21||id==26||id==22))for(int j=0;j<66;j++){
        float x=std::fmod(j*179+t*(id==21?170:36),1300.f),y=std::fmod(j*53+t*(id==23?49:255),490.f);
        if(id==23)oval(x,y,3,3,milk,157);
        else line(x,y,x+(id==21?26:6),y+(id==21?4:14),2,id==22?c:milk);
    }
}
void damagedProp(int j){
    using namespace shiftFX;
    float x=crateX(j),y=529;
    int id=property(j),timer=run.props[j];
    if(stage<19){if(!timer)parcel(x,506,26);return;}
    if(timer){
        if(display::activeFX(display::Shards))for(int k=0;k<6;k++)stripe(x-30+k*10,y-k%2*4,7,6,k%2?milk:pale);
        if(timer<132){actor(1,x+37,y,.53f,-1,0,1,0);box(x-24,y-25,48-timer*.35f,4,gold);}
        if(id==7)box(x-124,90,248,430,ink,85);
        return;
    }
    C c=accents[stage];box(x-20,y-5,40,5,ink);
    if(id==0||id==7||id==5){
        box(x-4,y-32,8,31,ink);box(x-29,y-54,58,39,ink);box(x-25,y-50,50,31,id==7?gold:0x6ce1fd);
        line(x-21,y-23,x-3,y-46,3,milk);line(x-6,y-23,x+10,y-45,2,milk);
        if(id==7&&display::activeFX(display::Glow))oval(x,y-35,65,56,gold,47);
    }else if(id==3||id==6){
        box(x-40,y-35,79,22,c);box(x+1,y-59,id==3?15:31,26,ink);
        for(int d:{-1,1})disc(x+d*21,y-7,8,8,ink);
    }else{
        box(x-23,y-62,46,61,ink);box(x-18,y-57,36,51,id==8?red:0x8192bc);
        for(int k=0;k<3;k++)box(x-11,y-49+k*15,22,6,id==2?gold:ink);
        if(id==8)box(x-4,y-48,8,24,milk);
    }
}
void signal(int);
void machines(){
    if(evTime>0){
        if(ev==88)box(0,80,1280,502,ink,172);
        if(ev==89)box(0,489,1280,102,0x894627,159);
        if(ev==130)box(620,72,40,504,gold,90);
        if(ev==146)for(int x:{450,830})parcel(x,501,43);
        if(ev==82)for(auto& f:p)if(f.hp)box(1280-f.x-34,110,68,49,0x2698d0);
    }
    using namespace shiftFX;
    if(!live()||frame<0)return;
    const int cycle=frame%360;
    if(stage>=29)signal(cycle);
    if(stage==19){
        float x=hazardX();
        box(x-95,440,13,92,ink);box(x-90,451,196,16,milk);
        for(int k=0;k<6;k++)stripe(x-81+k*31,451,14,16,red);
    }
    if(stage==26){line(640,0,ballX(),ballY(),7,ink);disc(ballX(),ballY(),58,58,ink);disc(ballX(),ballY(),44,44,0x556580);stripe(ballX()-30,ballY()-7,55,15,gold);}
    if(stage==24&&cycle>220)box(410,485,460,40,red,140);
    if(stage==27&&cycle>212)for(int i=0;i<8;i++)label("↑",228+i*116,485,43,accents[stage]);
    if(stage==28&&cycle>212){box(0,149,1280,55,ink);label("TUNNEL   /   ↓",640,176,28,gold);}
}
