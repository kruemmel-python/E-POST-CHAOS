#pragma once
void factoryUnit(int type,float x,float y,bool hurt){
    float a=viewOptions.calm()?0:t;
    const C paints[]={0xde8b5e,0x71baff,0xd193ed,0xe1bb54,0x71ebb4,0x7d9dff,0xff6958,0xf6af45};
    C c=hurt?milk:paints[type-7];
    oval(x,y+64,51,9,ink,96);
    if(type==11||type==12||type==13){
        bool reactor=type==11;
        for(int i=0;i<8;i++){
            float phase=(type==13?-a:a)+tau*i/8.f;
            float dx=cos(phase),dy=sin(phase);
            line(x+42*dx,y+42*dy,x+72*dx,y+72*dy,6,ink);
            disc(x+72*dx,y+72*dy,7,7,c,2);
        }
        disc(x,y,52,52,c,4);disc(x,y,42,42,ink);
        if(reactor){
            star(x,y,38,c,7,a);disc(x,y,17,17,gold,3);oval(x,y,10,10,milk);
        }else{
            for(int j:{-1,1})line(x+j*8,y-7,x+j*25,y-18,6,c);
            label(type==12?"K.R.":"300%",x,y+15,19,milk);
            if(type==13){
                poly(gold,{{x-29,y-43},{x-34,y-74},{x-12,y-56},{x,y-83},{x+12,y-56},{x+34,y-74},{x+29,y-43}});
                star(x,y-59,8,red,4,a);
            }
        }
        return;
    }
    if(type==8){
        for(int dir:{-1,1}){
            float dx=x+dir*56;
            line(x,y,dx,y-44,10,ink);
            line(dx,y-42,dx,y-60,6,c);
            oval(dx,y-59,31,5,ink);
            oval(dx,y-60,29*abs(cos(21*a)),3,milk);
            line(x+dir*32,y+4,x+dir*19,y+40,5,c);
        }
        parcel(x,y+41,25);
    }else if(type==7){
        box(x-35,y-72,70,62,ink);box(x-30,y-68,60,61,milk);
        for(int i=0;i<5;i++)box(x-20,y-61+7*i,40-i*3,3,ink);
        for(int dir:{-1,1}){
            box(x+dir*53-9,y-7,18,55,ink);box(x+dir*53-6,y-4,12,43,c);
            disc(x+dir*53,y+47,12,8,gold);
        }
    }else{
        box(x-42,y-64,84,108,ink);box(x-34,y-58,68,93,c);
        for(int dir:{-1,1}){
            line(x+dir*19,y+33,x+dir*39,y+55,8,ink);
            disc(x+dir*39,y+56,10,10,c);
            disc(x+dir*54,y+10,9,15,red);
        }
        if(type==9){envelope(x+51,y-17,39);label("HR",x,y-46,18,ink);}
        if(type==10)for(int j:{-1,1}){disc(x+j*50,y-35,15,15,gold);label("€",x+j*50,y-35,18,ink);}
        if(type==14)box(x-44,y-54,88,10,red);
    }
    box(x-47,y-32,94,63,ink);box(x-42,y-28,84,55,c);
    box(x-34,y-19,68,23,ink);
    for(int dir:{-1,1})line(x+dir*8,y-4,x+dir*22,y-14,6,hurt?milk:red);
    if(type==7){
        box(x-31,y+12,62,10,ink);box(x-24,y+17,48,30,milk);
        for(int j=0;j<3;j++)box(x-15,y+22+j*6,28,2,ink);
    }else label(type==8?"XL":type==9?"−1":type==10?"0 €":"CHEF",x,y+16,16,ink);
}
void rebelBoss(int type,float x,float y,bool hurt){
    auto& d=run.shift;auto& w=d.field;
    float a=viewOptions.calm()?0:t;
    constexpr C paints[]={0xffbe52,0xdacdb9,0xc17a52,0x9567e7,0x64bec2,0x8add66,0x68b9fb,0xff5577};
    C c=hurt?milk:paints[type-15];
    oval(x,y+64,53,9,ink,96);
    if(type==22){
        actor(devId,x,y+58,1.27f,x<640?1:-1,0,run.chief.cycle>=70,0,hurt);
        for(int j=0;j<6;j++)box(x-51+14*sin(a*22+j),y-51+19*j,72.f+17*cos(j*2.f),4,j%2?0x4af0df:red,180);
        for(int dir:{-1,1}){
            float dx=x+70*dir,dy=y+24*sin(a*5+dir);
            line(x+dir*27,y,dx,dy,4,red);disc(dx,dy,11,16,ink);line(dx,dy-12,dx,dy-4,2,c);
        }
        return;
    }
    if(type==20){
        int count=d.boss==20&&scene==Round?clamp(w.value,1,8):3;
        for(int j=0;j<count;j++){
            float phase=(j-.5f*(count-1))*.42f,dx=x+98*sin(phase),dy=y-91*cos(phase)+sin(a*4+j)*7;
            line(x,y,dx,dy,14,ink);line(x,y,dx,dy,9,c);
            disc(dx,dy,15,16,ink);disc(dx,dy,12,13,c);line(dx-7,dy,dx+7,dy,5,ink);
            disc(dx+4,dy,3,3,red);
        }
    }else if(type==18){
        for(int dir:{-1,1}){
            float edge=x+dir*92,h=y-66+23*sin(5*a);
            poly(ink,{{x,y},{edge,h},{edge,y+9},{edge-dir*28,y-8},{x+dir*53,y+39}});
            line(x,y,edge,h,7,c);
        }
    }else if(type==15){
        poly(gold,{{x-33,y-29},{x-45,y-76},{x-16,y-56},{x,y-88},{x+16,y-56},{x+45,y-76},{x+33,y-29}});
        disc(x,y-57,6,6,red);
        if(scene==Round&&reflecting())for(int j=0;j<20;j++)disc(x+74*cos(a+j*tau/20),y+79*sin(a+j*tau/20),6,6,0x79ecfd);
    }else if(type==17){
        for(int j=0;j<4;j++){
            box(x-37+4*j,y-73+j*9,70,65,ink);box(x-33+4*j,y-69+j*9,62,60,milk);
            box(x-26+4*j,y-66+j*9,42,3,red);
        }
    }else if(type==19){
        box(x-44,y-54,88,61,ink);box(x-60,y-38,120,14,c);
        disc(x+57,y-18,20,20,gold,6);line(x+68,y-3,x+81,y+19,8,gold);
    }
    if(type==16){
        box(x-66,y-46,132,91,ink);envelope(x,y,123);
        if(d.boss==16&&run.chief.cycle>=70)line(x-52,y+34,x+52,y+34,8,red);
    }else{
        box(x-43,y-38,86,86,ink);box(x-39,y-34,78,78,c);
        for(int dir:{-1,1}){line(x+dir*23,y+36,x+dir*36,y+56,13,ink);disc(x+dir*36,y+56,12,7,c);}
    }
    box(x-33,y-24,66,23,ink);
    for(int dir:{-1,1})line(x+dir*7,y-8,x+dir*21,y-17,6,hurt?milk:red);
    if(type==21)label(to_string(d.boss==21&&scene==Round?w.value:99)+" %",x,y+20,19,ink);
    else if(type==20)star(x,y+20,16,red,8,a);
    else label(type==15?"RET":type==16?"9000":type==17?"AKTE":type==18?"██":"€",x,y+17,18,ink);
}
