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
