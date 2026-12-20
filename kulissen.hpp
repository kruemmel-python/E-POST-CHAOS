#pragma once
#include "betriebshof.hpp"
#include "schauplatz.hpp"
#include "nachtbild.hpp"
void workplace(int id){
    C c=accents[id];
    box(-25,-24,1330,590,skies[id]);
    for(int j=0;j<12;j++)box(-22,j*46,1330,46,c,j*5);
    if(id>=41)nightScene(id);else if(id>=29)terminal(id);else if(id>=19)industrial(id);
    if(id==10||id==9||id==18)skyline(id==10);
    if(id==16){
        for(int j=0;j<12;j++){
            float a=t*.3f+j*tau/12,b=a+tau/12;
            line(640+212*cos(a),277+174*sin(a),640+212*cos(b),277+174*sin(b),5,c);
            line(640+212*cos(a),277+174*sin(a),640-104*cos(a),277+94*sin(a),1,c);
            oval(640+212*cos(a),277+174*sin(a),7,7,milk);
        }
        disc(640,277,76,76,ink);poster("τ",640,272,81,c);
    }
    for(int j=0;j<6;j++){
        float x=j*224-25;
        if(id==7||id==11||id==15){
            box(x,115,208,295,ink);box(x+9,124,190,277,c,107);
            if(id==11){
                for(int k=0;k<8;k++){box(x+15,134+33*k,180,29,0x414563);box(x+75,142+k*33,57,9,milk);}
            }else{
                box(x+100,115,8,212,ink);box(x+15,282,173,110,ink);
                box(x+22,290,159,93,0x275474);for(int k=0;k<5;k++)box(x+34,304+k*11,46+(k+j)%4*20,5,c);
                box(x+90,389,21,54,ink);box(x-5,428,228,27,id==15?0x9f4d45:ink);
                if(id==15){disc(x+58,231,20,20,0x497331);box(x+42,238,32,28,red);}
            }
        }
        if(id==8){
            for(int k=0;k<6;k++)box(x,103+k*66,216,60,ink,32);
            line(x+95,0,x+95,150,4,ink);disc(x+95,154,50,16,gold);
            box(x,348,215,100,ink);disc(x+100,345,82,39,milk);
            for(int k=0;k<6;k++)oval(x+50+k*20,342+12*sin(k*2.f),18,13,k%2?0x4ca75c:0xed8337);
        }
        if(id==9){
            box(x,401,204,62,j%2?0xc25255:0xd9a255);box(x+25,344,114,65,ink);box(x+34,352,94,47,c);
            for(int k:{37,165})disc(x+k,463,24,24,ink);
        }
        if(id==10)for(int k=0;k<16;k++){
            float y=std::fmod(t*510+(j*19+k*39),607.f)-43;
            line(x+k*14,y,x+k*14-14,y+35,2,c);
        }
        if(id==12||id==17){
            box(x,0,208,530,ink);box(x+10,0,188,531,skies[id]);
            for(int k=0;k<13;k++){
                float y=id==12?std::fmod(t*170+k*48,624.f)-60:k*45;
                box(x+17,y,171,38,ink);
                for(int h=0;h<5;h++)box(x+30+29*h,y+9,18,8,id==12?c:(k+h+j+int(t*4))%6?0x485773:red);
            }
        }
        if(id==13){
            for(int k=0;k<3;k++){
                box(x,191+130*k,224,29,ink);
                parcel(x+std::fmod(t*97,224.f),157+130*k,31);
                disc(x+85,206+130*k,11,11,c);
            }
        }
        if(id==14){
            float y=100+52*sin(j*.7f);
            line(x,y,x+224,100+52*sin((j+1)*.7f),5,ink);
            disc(x+5,y,16,19,j%2?gold:red);
            for(int k=0;k<3;k++)poly(0x197165,{{x+105,172.f+k*73},{x+15,343.f+k*73},{x+195,343.f+k*73}});
            star(x+105,172,26,gold);
        }
        if(id==18){
            box(x,0,37,506,ink);box(x+6,0,18,504,c);
            box(x,397,224,121,0x502542);star(x+107,430,23,gold);
        }
    }
    box(-24,-24,1328,562,ink,71);
    stripe(416,91,448,45,ink);label(stages[id],640,113,22,c,1,0,401);
}
void floorWarnings(){
    using namespace shiftFX;
    if(frame<0)return;
    const int cycle=frame%360;machines();
    if(stage>=41&&live())nightSignal(cycle);
    if(ev>=150&&evTime>0&&evTime<=450){
        int q=(ev-150)/5,v=ev%5;
        bool global=q==1||q==4||q==9||q==10||q==11||q==14||q==16||q==19||q==29||q==31||
            q==35||q==36||q==44||q==47||q==49||q==63||q==72||q==74||q==75||q==78||q==85||q==87;
        if(!global){
            float width=93+13*v,x=232+204*v;
            if(q==61)x=640;
            if(q==73)x=942;
            if(q==89){x=(248+v*51)*.5f;width=x;}
            if(q==64||q==68||q==79||q==81){
                int j=q==64||q==79?3:std::array<int,5>{1,3,2,1,2}[v];
                x=decks[j].x+decks[j].w*.5f;width=decks[j].w*.5f;
            }
            bool useful=q==54||q==55||q==59||q==65||q==66||q==68||q==71||q==76||q==79||q==80||q==83||q==89||q==7||q==17||q==22||q==23||q==24||q==33||q==38||q==39||q==41;
            C c=evTime>330?gold:useful?0x55dfaf:red;
            if(q==37){
                box(0,166,x,368,0x68ddea,42);box(x,166,1280-x,368,0x55dfaf,42);
                box(x,166,3,368,gold);
            }else{
                box(x-width,166,width*2,368,c,43);box(x-width,528,width*2,6,c,172);
            }
        }
    }
    auto warn=[](float x,float range){
        box(x-range,531,range*2,9,red);
        for(int j=-1;j<2;j++)label("!",x+j*range*.72f,506,28,int(t*5)%2?gold:milk);
    };
    if(live()){
        if(stage>=7)for(int j=0;j<3;j++)damagedProp(j);
        if(stage==8){oval(470,529,135,6,0xd78c33);if(cycle>=208&&cycle<300)warn(830,140);}
        if(stage==10&&cycle>=203&&cycle<305){
            warn(bolt(),68);if(cycle>=292)for(int j=0;j<10;j++)line(bolt()+(j%2)*37,j*53,bolt()+((j+1)%2)*37,(j+1)*53,6,milk);
        }
        if((stage==17||(stage==6&&run.custom[2]==3))&&cycle>=194&&cycle<290){warn(347,145);warn(934,145);}
        if((stage==14||stage==18)&&frame%240>=178)warn(640,450);
    }
    if(chaosActive(43))warn(hazardX(),106);
    if(chaosActive(61))warn(1280-hazardX(),92);
    if(chaosActive(71))box(90,364,1100,8,red,176);
    if(chaosActive(29))warn(640,123);
    if(chaosActive(10)||(live()&&(stage==7||stage==9||stage==15||(stage==6&&run.custom[2]==1)))){
        float x=hazardX();
        if(stage==15){
            line(x+22,507,x+57,466,8,ink);oval(x,506,44,21,ink);oval(x-34,485,25,24,ink);
            for(int d:{-1,1}){
                float a=x-34+d*12;
                poly(ink,{{a-10,471},{a+d*10,450},{a+11,474}});oval(a,481,4,5,gold);
            }
        }else{
            for(int d:{-1,1})disc(x+d*41,523,12,12,pale);
            box(x-58,488,116,29,red);box(x+23,455,30,44,red);label("«",x-18,499,31,milk);
        }
    }
}
