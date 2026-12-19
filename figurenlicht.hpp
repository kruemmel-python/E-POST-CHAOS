#pragma once
#include "figureneffekte.hpp"
#include "figurencompiler.hpp"
bool tatarusBoot(){
    if(scene!=Round)return false;
    for(int i=0;i<4;i++)if(active(i)&&p[i].k==devId&&(p[i].move==6||p[i].move==technique::IDE)&&p[i].attack>24)return true;
    return false;
}
void newShot(const Missile& s){
    if(s.kind>=40){futureShot(s);return;}
    float x=s.x,y=s.y;
    C c=s.kind>=32?gold:roles[s.kind+1].color;
    if(s.kind>=20){extraShot(s,c);return;}
    line(x,y,x-s.vx*.052f,y-s.vy*.052f,7,c);
    switch(s.kind){
        case 10:
            disc(x,y,17,12,0x098ae8);oval(x+2,y-2,12,8,0x23e9ff);oval(x+6,y-5,6,3,milk);
            for(int j:{-1,1})oval(x-s.vx*.03f,y+11*j,6,4,milk);
            break;
        case 13:
            for(int j=-2;j<=2;j++){
                disc(x+8*j,y-j*j*1.6f,6,9,0xc84828,1);
                line(x+8*j-2,y-6-j*j*1.6f,x+8*j+1,y+1-j*j*1.6f,2,gold);
            }
            break;
        case 14:
            box(x-13,y-13,26,30,ink);box(x-11,y-11,22,25,milk);
            for(int j=0;j<3;j++)box(x-8,y+j*4,11+j*2,2,ink);
            disc(x+4,y-8,6,6,pale,1);break;
        case 16:
            disc(x,y,15,15,gold);disc(x,y,11,11,0xf6a318,1);
            line(x-7,y-3,x+6,y-3,3,milk);line(x-7,y+3,x+6,y+3,3,milk);
            line(x-5,y-7,x-5,y+7,2,milk);break;
        case 17:
            envelope(x,y,41,0xff85a0);disc(x,y,6,6,red);break;
        case 18:
            box(x-17,y-14,35,28,ink);box(x-15,y-12,31,24,0x174355);
            line(x+3,y-9,x-3,y+9,3,gold);
            for(int d:{-1,1})for(int e:{-1,1})line(x+13*d,y,x+8*d,y+5*e,3,milk);
            break;
        case 19:
            for(int d:{-1,1}){
                line(x,y,x+15*d,y-9,6,ink);line(x+6*d,y-10,x+26*d,y-10,4,c);
            }
            disc(x,y,11,12,c);disc(x,y,7,5,ink);oval(x+1,y,3,3,red);break;
        default:star(x,y,18,c,7);break;
    }
}
// All effects are derived from transmitted move id and phase. A spectator sees
// the same tell as a local player. Reduced motion skips the moving code field.
const string reactions[]={"Aus","GG!","Kaffee?","Alles klar!","404","FEIERABEND","Zzz …","Mahlzeit!"};
void emote(int k,float x,float y){
    auto id=wardrobe::looks[k].emote;
    if(!id)return;
    float half=clamp(16.f+reactions[id].size()*5.5f,38.f,86.f);
    box(x-half-2,y-17,2*half+4,34,ink);box(x-half,y-15,2*half,30,milk);
    poly(milk,{{x-13,y+13},{x+1,y+13},{x-11,y+25}});
    label(reactions[id],x,y,18,ink,1,0,2*half-6);
}
void friday(float x,float y,float phase){
    for(int j=0;j<13;j++){
        float a=j*tau/13;
        float fall=std::fmod(phase*50+j*29,93.f);
        box(x+sin(a)*67,y-44+fall,4,7,j%3?gold:0x5dffc0);
    }
}
void fighterPulse(int i){
    const auto& f=p[i];int move=f.move;
    actionLight(f,viewOptions.calm()?0:t);
    if(opt.modern)compilerLight(i,viewOptions.calm()?0:t);
    if(f.guarding&&f.block<41)emote(f.k,clamp(f.x+f.face*84,90.f,1190.f),max(38.f,f.y-113));
    if(wardrobe::looks[f.k].costume==7&&(f.attack||chaosActive(6)))
        friday(f.x,f.y-55,viewOptions.calm()?0:t);
    if(!f.attack)return;
    float x=f.x,y=f.y-48,phase=viewOptions.calm()?0:t;
    C c=roles[f.k].color;
    bool final=move==6;
    if(f.k==devId&&final){
        if(f.attack>24){
            if(!viewOptions.calm()){
                box(0,0,1280,575,0x020e1a,82);
                for(int n=0;n<27;n++){
                    float a=12+n*49,b=24+std::fmod(phase*113+83*n,470.f);
                    for(int j=0;j<5;j++){
                        box(a,b+j*9,3+((n*j)%7),4,c,79+j*29);
                        box(a+12,b+j*9,1+((n+3*j)%7),4,c,80+j*26);
                    }
                }
            }
            box(x-24,y-31,49,17,ink);line(x-21,y-20,x+21,y-25,5,0x42ffdf);
            float xx=clamp(x,140.f,1140.f);
            box(xx-116,y-123,232,33,ink);
            label("T A T A R U S",xx,y-107,21,0x36efda,1);
            box(xx-116,y-90,232*(42-f.attack)/18.f,5,0x36efda);
            return;
        }
        for(int j=0;j<3;j++)oval(x,y,152-9*j,82-9*j,0x36efda,36);
        for(int j=0;j<14;j++){
            float a=j*tau/14+phase;
            float u=x+152*cos(a),v=y+82*sin(a);
            line(u,v,u+22*sin(a),v-17*cos(a),5,c);
        }
        return;
    }
    if(f.k==devId&&move>=technique::Drag){
        if(move==technique::Drag){
            float a=x+f.face*195*sin((22-f.attack)*tau/42);
            line(x+32*f.face,y,a,y,6,ink);line(x+32*f.face,y,a,y,2,c);
            poly(milk,{{a-9,y-14},{a+11,y},{a+1,y+4},{a-4,y+11}});
        }else if(move==technique::Blue||move==technique::Manager){
            int d=move==technique::Blue?134:82;
            float a=move==technique::Blue?x:x+f.face*d;
            box(a-d,y-65,2*d,130,0x1e57e5,110);box(a-d,y-65,2*d,12,0x1e57e5);
            for(int n=0;n<3;n++)box(a-d+10,y-38+n*11,44+23*n,4,pale,170);
        }else if(move==technique::Undo){
            for(int j=0;j<8;j++){
                float a=j*tau/8-phase*8;
                line(x+67*cos(a),y+67*sin(a),x+76*cos(a),y+76*sin(a),5,c);
            }
        }
        return;
    }
    if(f.k<11||(move<16&&!final)||(final&&f.attack>24))return;
    if(f.k==19){
        for(int j=-2;j<=2;j++)line(x-f.face*23,y+j*14,x-f.face*(99-j*j*10),y+j*14,5,c);
        oval(x,y+47,67,6,c,153);
    }
    if(f.k==12||f.k==13||f.k==16){
        float width=f.k==12?(final?97+min(12,24-f.attack)*7:115):f.k==13?(final?255:135):(final?165:124);
        float height=f.k==12?90:63;
        oval(x,y,width,height,c,61);
        for(int j=0;j<11;j++){
            float a=j*tau/11+phase*6,u=x+width*cos(a),v=y+height*sin(a);
            if(f.k==12)box(u-4,v-7,8,14,milk);
            if(f.k==13){box(u-7,v-9,5,18,c);box(u+2,v-9,5,18,c);}
            if(f.k==16)line(u,v,x+width*cos(a+.35f),y+height*sin(a+.35f),5,red);
        }
    }
}
