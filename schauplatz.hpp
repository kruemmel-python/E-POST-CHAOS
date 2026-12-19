#pragma once
void terminal(int id){
    C c=accents[id];float z=viewOptions.calm()?0:t;
    if(id==29||id==39||id==40){
        skyline(id!=29);
        if(id==29){
            float x=fmod(z*161,2010.f)-380,y=240-95*sin(z*.5f);
            line(x-85,y-49,x-49,y,28,milk);oval(x,y,151,19,milk);line(x-98,y,x+87,y,6,c);
            poly(0xd0dbeb,{{x-13,y-8},{x-115,y-81},{x-64,y-81},{x+52,y-8}});
            for(int j=0;j<10;j++)disc(x-59+j*16,y-7,4,4,ink);
            for(int j=0;j<5;j++){box(j*310,287,8,220,ink);box(j*310-17,281,41,9,gold);}
        }
        if(id==39){
            for(int j=0;j<36;j++){float x=40*j;box(x,347+16*sin(z*2+j*.4f),41,244,0x236292);oval(x,343+16*sin(z*2+j*.4f),39,12,0x85e6ed);}
            for(int j=0;j<8;j++){float x=j*189-100+29*sin(z),y=404+8*sin(z+j);box(x,y,183,113,ink);box(x+6,y+6,171,101,j%2?0xa64e44:0x326086);
                for(int q=0;q<8;q++)box(x+17+q*19,y+13,5,85,ink,62);
                envelope(x+92,y+59,42,milk);}
        }
        if(id==40){
            for(int j=0;j<10;j++){float x=158*j-fmod(z*390,158.f);box(x,107,9,465,ink);line(x,160,x+66,132,7,ink);}
            box(28,255,1224,320,ink);box(37,267,1206,288,0xc17a2b);
            for(int j=0;j<9;j++){float x=58+j*132;box(x,283,117,129,0x24415c);if(j%2)actor(j,x+54,411,.72f,1,0,0,0);stripe(x,284,19,126,0x5a92a4);}
            for(int x:{220,1060}){disc(x,557,62,62,ink);disc(x,557,31,31,pale);line(x,557,x+23*cos(z*12),557+23*sin(z*12),8,ink);}
        }
    }
    if(id==30||id==36||id==38){
        for(int j=0;j<6;j++){
            float x=26+209*j;box(x,115,187,344,ink);box(x+7,122,173,330,0x152846);
            if(id==38){actor(33+j,x+83,370,1.43f,1,0,0,0);for(int k=0;k<8;k++)box(x+15+(k%4)*40,231+k*13,24,24,c,110);}
            if(id==30)for(int k=0;k<10;k++){box(x+12,135+k*31,161,22,0x304960);for(int n=0;n<6;n++)box(x+18+n*20,142+k*31,9,7,(j+k+n+int(z*4))%7?c:red);}
            if(id==36){
                const char* code[]={"KR IDE","> build","  slot(8)","  tick()","  [ OK ]","  return","  0 errors"};
                for(int k=0;k<7;k++)label(code[(k+j)%7],x+94,148+44*k,20,(int(z*3)+j)%7==k?gold:c,1);
            }
        }
        if(id==30)for(int j=0;j<28;j++){int r0=3+j%9;float y=566-fmod(z*76+j*41,554.f);oval(27+j*47+12*sin(z+j),y,r0,r0,0xb6efff,100);}
    }
    if(id==31||id==32){
        for(int j=0;j<6;j++){
            float x=14+j*210;box(x,87,12,449,ink);
            for(int n=0;n<3;n++){
                float y=196+122*n;box(x,y,211,12,ink);
                if(id==32){parcel(x+55,y-36,43);parcel(x+149,y-36,37);}
                else if(n==0){box(x+13,y-87,191,83,0xacc4d7);line(x+105,y-87,x+105,y,5,ink);}
                else{for(int k=0;k<4;k++)box(x+24+k*43,y-49,31,49,k%2?0x9c4845:0x45875a);box(x+24,y-55,164,9,milk);}
            }
        }
    }
    if(id==33||id==34){
        for(int j=0;j<6;j++){
            float x=114+j*210;
            box(x-83,123,166,183,0x304c67);box(x-78,128,156,173,0x608095);
            if(id==33){box(x-82,385,165,18,ink);line(x+55,386,x+82,263,13,ink);actor(11+j,x,383,.84f,1,sin(z*11),0,0);
                line(x-75,224,x+75,224,6,pale);for(int s:{-1,1})box(x+54*s-13,192,26,63,ink);}
            else{actor(13+j,x,375,1,1,0,0,0);box(x-84,225,164,46,ink);label(j<3?"PAUSE":"TURBO",x,248,20,j<3?gold:c,1);}
        }
        if(id==34){box(0,346,1280,56,0x724539);box(0,340,1280,9,0xc39660);}
    }
    if(id==35){
        for(int j=0;j<24;j++){
            float x=55*j;disc(x,108+30*sin(j*.8f),9,9,(j+int(z*2))%2?red:gold);
            if(j%4==0)for(int k=0;k<3;k++)poly(0x196357,{{x,145.f+77*k},{x-98,289.f+77*k},{x+98,289.f+77*k}});
        }
        disc(640,181,54,54,pale);for(int j=-3;j<=3;j++)for(int k=-3;k<=3;k++)if(j*j+k*k<12)box(635+14*j,176+14*k,11,11,(j+k+int(z*2))%2?c:milk);
    }
    if(id==37){
        for(int n=0;n<5;n++)for(int j=0;j<8;j++){
            float a=tau*j/8+z*.18f*(n%2?1:-1),b=a+tau/8,w=109+119*n;
            line(640+w*cos(a),288+w*sin(a)*.56f,640+w*cos(b),288+w*sin(b)*.56f,4,n%2?c:0x6459bd);
        }
        label("T A T A R U S",640,285,32,milk,1);
    }
    box(0,83,1280,467,ink,54);
}
void signal(int cycle){
    using namespace shiftFX;
    if(stage==29&&cycle<220)for(int j=0;j<12;j++)line(103+j*97,384,145+j*97,281,3,pale);
    if(stage==30){box(0,tide(),1280,621-tide(),0x29bdea,89);box(0,tide(),1280,4,milk);}
    if(stage==31){int x=310+330*(cycle/90%3);box(x-88,523,176,12,red);if(cycle%90>47)oval(x,520,87,48,red,118);}
    if(stage==33)for(int j=0;j<9;j++)label(j<4?">>":"<<",240+j*100,554,19,gold);
    if(stage==34)label(vote()?"TURBO  >":"<  PAUSE",640,143,24,gold,1);
    if(stage==35&&cycle%120<104){int x=crateX(cycle/120);box(x-32,472,64,59,red);box(x-7,468,14,65,gold);box(x-36,486,72,9,gold);}
    if(stage==37)label(cycle<180?"↑ 0.3 G":"↓ 1.4 G",640,123,22,gold);
    if(stage==38)box(hazardX()-45,86,90,456,0x64ffec,92);
    if(stage==40&&cycle>=239&&cycle<310)label("HALT AUF WUNSCH   /   BLOCK!",640,180,28,gold);
}