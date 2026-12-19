#pragma once
// Additional objects exist only for the lifetime of an offline custom match.
int brokenUntil[97]{},gateUntil[4]{};
bool switches[4]{};
int simulationTick=0;
const string objects[]={"Plattform","Aufzug","Schiebetür","Stapler","Wasser","Lava","Leuchte","Bruchglas","Auslöser","Schalter","Gegner","Boss"};
float posX(const Part& z,int when){
    return z.x+(z.type==3?87*sin(when*.029):z.type==0&&z.group?38*cos(when*.033):0);
}
float posY(const Part& z,int when){return z.y+(z.type==1?71*sin(when*.025f):0);}
void extraFloor(int i,float prev){
    auto& f=p[i];if(f.phasing||f.vy<0)return;
    const auto& a=activePack();int k=0;
    for(const auto& z:a.parts){
        int index=k++;
        if((z.type!=0&&z.type!=1&&z.type!=3&&z.type!=7)||brokenUntil[index]>frame)continue;
        float x=posX(z,frame),y=posY(z,frame),last=posY(z,frame-1);
        if(f.x<x-6||f.x>x+z.w+6||prev>last+1||f.y<min(y,last))continue;
        f.y=y;f.vy=0;f.ground=0;f.jumps=f.buff==3?3:2;f.rescue=true;
        f.x+=x-posX(z,frame-1);
        if(z.type==7&&f.attack){brokenUntil[index]=frame+220;burst(f.x,y,gold,"KLIRR!",16);}
    }
}
void place(){
    studioFloor=extraFloor;simulationTick=-200;
    std::fill_n(brokenUntil,97,-201);std::fill_n(gateUntil,4,-201);std::fill_n(switches,4,false);
    for(const auto& z:activePack().parts){
        if(z.type==10&&p[1].mode){p[1].x=z.x;p[1].y=z.y;p[1].ground=-1;}
        if(z.type==11&&rule==Chief){run.chief.x=z.x;run.chief.y=z.y;run.chief.aim=z.x;}
    }
}
void affect(){
    if(frame<=simulationTick||frame<=0)return;
    simulationTick=frame;
    for(const auto& z:activePack().parts){
        if(z.type<2||z.type>=10)continue;
        float x=posX(z,frame),y=posY(z,frame);
        for(int i=0;i<4;i++)if(active(i)){
            auto& f=p[i];if(f.x<x||f.x>x+z.w||f.y<y-16||f.y>y+103)continue;
            switch(z.type){
                case 2:if(!switches[z.group]){f.x=f.x<x+z.w/2?x-1:x+z.w+1;f.vx=0;}break;
                case 3:if(frame%29==0)hit(i,sign(cos(frame*.029f)),10,67,true);break;
                case 4:f.vx*=.79f;f.vy=min(f.vy,69.f);break;
                case 5:if(frame%28==0)hit(i,f.face,12,105,true);break;
                case 8:if(gateUntil[z.group]<frame){
                    gateUntil[z.group]=frame+225;drop={x+z.w*.5f,y-57,activePack().delivery,222};burst(x,y,gold,"EXPRESS",8);
                }break;
                case 9:if(f.attack&&gateUntil[z.group]<frame){gateUntil[z.group]=frame+32;switches[z.group]=!switches[z.group];}break;
            }
        }
    }
}
C color(int id){
    const C colors[]={0xe5ecf1,0x6dc8f6,0xff7171,0xfab933,0x2e9ee9,0xff5836,0xffdf62,0x61fcff,0xd990ff,0x65ef96,0xf887a9,0xef544e};
    return colors[id];
}
void renderParts(){
    int k=0;
    for(const auto& z:activePack().parts){
        if(brokenUntil[k++]>frame||z.type>=10)continue;
        float x=posX(z,frame),y=posY(z,frame);C c=color(z.type);
        if(z.type==2&&switches[z.group]){line(x,y,x+z.w,y,4,0x50e28a);continue;}
        if(z.type==6){if(display::activeFX(display::Glow))oval(x+z.w/2,y,z.w,92,c,79);continue;}
        if(z.type==4||z.type==5)box(x,y,z.w,99,c,127);
        if(z.type==2)stripe(x,y,z.w,94,c);
        if(z.type==3)for(int j:{16,z.w-16})disc(x+j,y+35,14,14,ink);
        stripe(x,y,z.w,17,c);
        if(z.type==8||z.type==9||z.type==2)label(to_string(z.group+1),x+z.w/2,y+9,15,ink);
    }
}
