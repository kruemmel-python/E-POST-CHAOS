#pragma once
#include "montagbild.hpp"
#include "dienstagbild.hpp"
void nightScene(int id){
    if(id>=80){futureScene(id);return;}
    if(id>=56){mondayScene(id);return;}
    using namespace display;
    const C c=accents[id];float z=activeFX(Parallax)?t:0;
    float phase=.5f+.5f*cos(z*.062f+id);
    bool snow=id==49||id==46,outer=id==41||id==49||id==50||id==51||id==53;
    if(outer){
        skyline(id!=41);
        box(0,0,1280,538,0x141438,int(128*phase));
        oval(963,125,48,48,0xffdb9c,175);
    }
    if(id==41){
        box(0,349,1280,189,0x334160);
        for(int i=0;i<14;i++)box(i*100,414,71,7,milk);
        for(int j=0;j<2;j++){
            float x=210+824*j;
            box(x,221,59,124,ink);stripe(x-39,166,135,60,ink);
            for(int i=0;i<4;i++)box(x-30+31*i,177,25,30,c);
        }
        float x=230+580*sin(z*.17f);
        poly(milk,{{x,249},{x+371,249},{x+446,281},{x+65,295},{x-32,163},{x+21,163}});
        poly(gold,{{x+213,271},{x+63,375},{x+99,375},{x+305,274}});
        for(int i=1;i<13;i++)box(x+27*i,260,14,10,ink);
        oval(x+154,310,47,19,ink);oval(x+162,309,39,12,red);
    }else if(id==42||id==43||id==47){
        for(int j=0;j<9;j++){
            float x=j*160;
            line(x,120,x+164,392,16,ink);line(x,392,x+164,120,14,ink);
            float h=id==47?256+58*sin(j+z):309;
            box(x-40,h,123,238,ink);stripe(x-31,h+13,105,227,0x334153);
            for(int i=0;i<5;i++)box(x-19,h+23+37*i,81,12,id==47?red:c,136);
            if(id==42){line(x,0,x,165,5,ink);star(x,173,54,0x956041,12,z*.7f);disc(x,173,30,30,ink);}
            if(id==43)parcel(std::fmod(z*120+x,1380.f)-52,282,45);
            if(id==47&&activeFX(Shards))for(int k=0;k<4;k++)oval(x+11*k,474-std::fmod(j*53+k*34+z*104,294.f),3,8,gold);
        }
        if(id==43)for(int x:{178,1102}){oval(x,456,92,111,ink);oval(x,450,69,87,c,69);}
        if(id==47)for(int j=0;j<12;j++)oval(j*119,528,117,38+14*sin(z+j),red);
    }else if(id==44||id==48||id==54){
        for(int j=0;j<6;j++){
            float x=12+j*213;box(x,143,194,372,ink);box(x+8,151,178,353,skies[id]);
            if(id==44)for(int i=0;i<4;i++){
                for(int k=0;k<6;k++)box(x+14+k*28,177+i*85,21,54-9*((j+k)%3),accents[1+(k*i+j)%11]);
                box(x,232+i*85,193,12,pale);
            }else if(id==48){
                float y=278+124*cos(z+j*2);box(x+14,y,163,124,0x9b6b5b);
                line(x+95,y,x+95,y+124,4,ink);label(to_string(110+j),x+95,y+32,21,gold);
                oval(x+83,y+75,5,5,gold);
            }else{
                box(x+19,365,155,119,ink);label(to_string(1980+8*j),x+95,398,21,c);
                actor((j*7+1)%castSize,x+94,364,1.3f,1,0,frame%360>222,0);
                poly(c,{{x+99,143},{x+15,355},{x+184,355}},54);
            }
        }
    }else if(id==45||id==52||id==55){
        if(id==45)for(int j=0;j<3;j++){
            int x=52+405*j;stripe(x,169,357,234,ink);
            label(j==1?"KR COMPILER IDE":j==0?"TATARUS":"BUILD 130",x+171,193,23,c,1);
            for(int k=0;k<12;k++)box(x+23+16*(k%3),220+k*13,57+(k*31+j*19+int(z*13))%190,5,k%4?c:gold,171);
            box(x+162,404,35,77,ink);
        }else for(int j=1;j<=7;j++){
            float w=j*76,a=z*.22f+j*.14f;
            for(int k=0;k<8;k++){
                float b=a+tau*k/8,d=b+tau/8;
                line(640+w*cos(b),313+.41f*w*sin(b),640+w*cos(d),313+.41f*w*sin(d),3,j%2?c:0x575276);
            }
            if(id==52)for(int i=0;i<4;i++)label(to_string((i+j+int(z))%2),j*155,150+87*i,27,c);
        }
        if(id==55)star(640,313,84,milk,6,z);
    }else if(id==46){
        for(int j=0;j<80;j++)box(j*331%1280,j*83%513,3,3,milk);
        oval(940,216,139,139,0x4c94d3);oval(918,193,127,114,0x66afba);
        for(int j=0;j<10;j++)oval(148*j,513,173,79+59*cos(j),0x6e719e);
        line(311,143,311,443,9,milk);stripe(315,148,174,93,gold);envelope(402,198,66,ink);
    }else if(id==49){
        for(int j=0;j<6;j++){
            float x=115+j*212;
            box(x-85,323,170,213,0x784138);
            poly(j%2?red:0x238076,{{x-110,334},{x,226},{x+110,334}});
            line(x-110,334,x,226,11,milk);line(x,226,x+110,334,11,milk);
            for(int i=0;i<8;i++)oval(x-82+23*i,345,6,6,gold);
            star(x,215,19,gold,5);
        }
    }else if(id==50){
        for(int j=0;j<6;j++){
            int x=j*236-22;box(x,307,216,143,ink);
            for(int k=0;k<12;k++)box(x+8+17*k,313,13,129,j%2?0xa64e44:0x326086);
        }
        line(133,121,133,436,30,gold);line(89,121,680,121,22,gold);
        line(592,121,592,221,5,ink);parcel(592,242,73);
    }else if(id==51){
        for(int j=0;j<8;j++){box(73+166*j,129,16,384,ink);stripe(52+166*j,131,62,18,milk);}
        stripe(474,127,331,100,ink);label("23:59    ICE   404",640,176,32,c,1);
        for(int j:{0,1})line(0,423+j*54,1280,423+j*54,12,pale);
    }else{
        float h=317;
        for(int j=1;j<34;j++){
            float y=302+144*sin(j*.39f);
            line(j*40,y,j*40,551,6,ink);line(j*40-40,h,j*40,y,12,c);
            if(j==(int(z*7)%33)+1)parcel(j*40,y-28,43);
            h=y;
        }
    }
    if(activeFX(Glow)){
        float x=650+501*sin(z*.42f);
        poly(c,{{x-30,77},{x+30,77},{x+179,536},{x-198,536}},28);
    }
    if((outer||snow)&&activeFX(Weather))for(int j=0;j<74;j++){
        float x=std::fmod(j*83+z*45,1290.f),y=std::fmod(j*47+z*(snow?72:365),532.f);
        if(snow)oval(x,y,3,3,milk);else box(x,y,2,12,c,100);
    }
    if(snow)for(int i=0;i<14;i++)oval(176+71*i,534,48,3+min(9.f,z*.2f),milk);
    box(0,82,1280,450,ink,70);
}
void nightSignal(int n){
    if(stage>=80){futureSignal(n);return;}
    if(stage>=56){mondaySignal(n);return;}
    using namespace shiftFX;
    if(stage==41&&n>135&&n<305)for(int i=0;i<6;i++)label(">>>",196+i*176,450,29,n>184?milk:gold);
    if(stage==42&&frame%480>235&&frame%480<320)label("!",640,decks[3].y-44,32,red);
    if(stage==44){
        float x=wagonX(n);
        stripe(x-48,469,95,45,ink);stripe(x-43,473,85,36,gold);
        for(int j:{-32,32})disc(x+j,523,12,12,ink);
        line(x-40,473,x-61,446,6,red);
    }
    if(stage==47&&n>188)for(int j=0;j<3;j++)if(!run.props[j])oval(crateX(j),530,61,9,gold);
    if(stage==49&&n%120<33)star(crateX(n/120),257,64-n%120,gold,11);
    if(stage==50){box(0,waterline(),1280,600-waterline(),0x29bdea,109);box(0,waterline(),1280,4,milk);}
    if(stage==51&&n>157){
        if(n<234)label("<<<    EXPRESS",1025,401,25,gold);
        else{float x=expressX(n);stripe(x-125,433,249,95,milk);stripe(x-122,491,245,17,red);
            for(int j=0;j<5;j++)box(x-100+43*j,446,29,33,ink);}
    }
    if(stage==54&&n>200&&n<=283)box(414,283,452,250,red,72);
}
