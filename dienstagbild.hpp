#pragma once
void futureScene(int id){
    using namespace display;
    const C tint=accents[id];
    float clock=activeFX(Parallax)?t:0;
    skyline(id%2);
    box(0,0,1280,538,skies[id],142);
    for(int j=0;j<7;j++){
        float x=j*215-16;
        box(x,0,24,538,ink);box(x+18,0,4,538,tint,111);
        line(x,184,x+209,284,7,ink);
        box(x+24,373,192,9,ink);
    }
    box(0,473,1280,65,ink);box(0,478,1280,6,tint,111);
    if(id==80||id==94||id==99){
        for(int j=0;j<5;j++){
            float x=128+j*256,y=236+(j%2)*77;
            float radius=j==2?112.f:73.f;
            disc(x,y,radius,radius,ink);disc(x,y,radius-6,radius-6,tint,4);
            for(int k=0;k<12;k++)disc(x+sin(tau*k/12)*radius*.84f,y-cos(tau*k/12)*radius*.84f,4,4,milk);
            float a=clock*(id==94?-1:id==99?3:1)+j;
            line(x,y,x+radius*.67f*sin(a),y-radius*.67f*cos(a),6,gold);
            line(x,y,x+radius*.46f*sin(a*.3f),y-radius*.46f*cos(a*.3f),8,tint);
        }
        stripe(488,371,304,58,ink);label(id==80?"SCHICHTENDE":id==94?"RÜCKLAUF":"DIENSTAG",640,400,27,tint);
    }else if(id==81||id==85){
        for(int j=0;j<4;j++){
            float x=160+j*320;
            disc(x,238,123,54,ink);box(x-123,238,246,199,ink);
            box(x-110,245,220,172,0x697980);oval(x,239,110,41,id==81?0x7d3619:0xba582b);
            box(x-98,277,49,133,milk,74);
            if(id==85){line(x,255,x+71,113,14,milk);disc(x,255,37,19,ink);}
            else{disc(x+39,307,31,31,ink);line(x+39,307,x+25,286,4,gold);}
            if(activeFX(Shards))for(int k=0;k<6;k++)oval(x-72+27*k,219-std::fmod(k*41+clock*48,134.f),17,28,milk,55);
        }
    }else if(id==82||id==87||id==90||id==95){
        stripe(401,139,478,82,ink);label(id==82?"BETRIEBSRAT":id==87?"DIREKTION":id==90?"TARIFRUNDE":"SAMMELPLATZ",640,177,34,tint);
        for(int k=0;k<2;k++)for(int j=0;j<8;j++){
            float x=73+164*j,y=310+k*119;
            box(x-73,y,146,72,ink);box(x-68,y+6,136,9,tint);
            disc(x,y-38,25,25,ink);box(x-39,y-16,78,27,ink);
            line(x+27,y,x+57,y-43,5,tint);disc(x+57,y-43,8,7,gold);
            if(id==82)box(x-22,y+21,44,21,(j+k)%3?0x39b08f:red);
            if(id==95)box(x-36,y+23,72,18,milk);
        }
    }else if(id==88||id==89||id==98){
        for(int k=0;k<3;k++){
            float y=229+k*93;
            box(0,y,1280,85,ink);
            for(int j=0;j<18;j++){
                float x=j*78.f;
                if(id==88){
                    box(x,y+48,44,6,milk);
                    if(j%5==0){
                        x=std::fmod(x+clock*(160+k*87),1600.f)-162;
                        box(x,y+17,143,45,tint);box(x+18,y-5,78,38,tint);box(x+27,y,61,24,ink);
                        for(int dir:{30,115})disc(x+dir,y+64,17,17,ink);
                    }
                }else{
                    disc(x,y+34,22,22,(j+k)%2?tint:gold);box(x-26,y+54,52,22,0x344c6d);
                    if(id==98)line(x,y+61,x+23,y+27+17*sin(clock*4+j),7,tint);
                }
            }
        }
        stripe(457,117,366,64,ink);label(id==88?"AUSFAHRT":id==89?"HEIMSPIEL":"LIGA",640,149,32,gold);
    }else if(id==84||id==86||id==91||id==92){
        for(int j=0;j<6;j++)for(int k=0;k<3;k++){
            float x=107+212*j,y=197+116*k;
            box(x-95,y-58,190,115,ink);box(x-89,y-53,178,99,skies[id]);
            box(x-89,y+34,178,7,tint);
            if(id==84){
                box(x-57,y-24,114,52,milk);box(x-41,y-42,82,46,ink);box(x-35,y-38,70,30,milk);box(x-28,y+3,56,8,ink);
            }else if(id==91){
                disc(x,y-5,33,33,gold);disc(x,y-5,25,25,ink,3);star(x,y-5,18,ink,5,0);
            }else{
                parcel(x-32,y-1,57);
                if(id==92)parcel(x+33,y-8,43);
                else label(to_string(1951+j*11+k),x+38,y,16,tint);
            }
        }
    }else{
        for(int j=0;j<9;j++){
            float x=69+j*142;
            if(id==83||id==93){
                box(x-61,145,122,309,ink);
                for(int k=0;k<8;k++){
                    box(x-54,156+k*36,108,31,0x324764);
                    box(x-46,168+k*36,id==83?19+int(59*abs(sin(clock+j))):64,6,tint);
                    disc(x+37,171+k*36,5,5,(k+j+int(clock*3))%5?tint:red);
                }
            }else for(int k=0;k<4;k++){
                float y=137+k*99+31*sin(clock+j);
                line(x,y,x+142,y+31*cos(j),4,tint);
                if(k<3)line(x,y,x,y+99,3,tint);
                disc(x,y,24,24,ink);disc(x,y,17,17,tint,3);
                if(id==96)disc(x,y,9,9,gold);else star(x,y,13,gold,5,clock);
            }
        }
    }
}
void futureSignal(int n){
    C tint=accents[stage];float x=640,y=523;
    if(stage==80&&n>=171){
        float bob=640+351*sin((max(242,n)-242)*.047f);
        line(640,203,bob,482,6,gold);disc(bob,482,38,38,n<242?gold:red);
    }
    if(stage==88&&n>170){
        x=1270-(max(222,n)-222)*10;
        box(x-73,464,146,47,red);box(x-42,438,87,28,ink);
        for(int side:{-1,1})disc(x+44*side,507,16,16,ink);
    }
    if(stage==81||stage==83||stage==85||stage==87||stage==91||stage==95||stage==99){
        if(stage==83)x=321;
        if(stage==85)x=431;
        if(stage==87)x=845;
        if(stage==91||n>149){
            float h=stage==95||stage==99?414.f:stage==83?93.f:stage==85?145.f:stage==87?125.f:111.f;
            C c=stage==91?0x60efb3:n<210?gold:red;
            box(x-h,y-114,2*h,119,c,45);box(x-h,y,2*h,9,c);
        }
    }
    if(stage==93&&n<125)box(309,149,662,378,tint,49);
    if(stage==97)box(180,293,920,6,tint,147);
}
