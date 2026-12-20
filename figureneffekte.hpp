#pragma once
void extraShot(const Missile& s,C c){
    float x=s.x,y=s.y;
    float phase=viewOptions.calm()?0:t;
    switch(s.kind){
    case 20:
        box(x-14,y-14,28,30,ink);box(x-12,y-12,24,26,milk);box(x-12,y-12,24,6,red);
        for(int j:{-6,6})line(x+j,y-16,x+j,y-11,4,pale);
        for(int n=0;n<6;n++)box(x-9+n%3*7,y-3+n/3*8,5,5,n==2?red:0x457289);
        break;
    case 23:
        envelope(x,y,38,milk);
        for(int j:{-1,1})line(x+6,y+j*6,x-5,y,4,red);
        break;
    case 24:
        for(int j=0;j<4;j++)disc(x+10*cos(j*1.6f+phase),y+9*sin(j*1.6f+phase),9,8,j%2?milk:pale,1);
        break;
    case 25:
        disc(x,y,19,19,0x44475a);disc(x,y,12,12,pale);disc(x,y,5,5,ink);
        for(int n=0;n<4;n++)oval(x+8*cos(phase*11+n*tau/4),y+8*sin(phase*11+n*tau/4),2,2,ink);
        break;
    case 26:
        disc(x,y,13,16,c);disc(x,y-15,11,11,0xf5c591);oval(x,y-19,10,5,ink);
        for(int n:{-1,1})line(x+5*n,y+8,x+9*n,y+17+n*4*sin(phase*22),5,ink);
        box(x-8,y-5,15,8,milk);break;
    case 27:tool(28,x,y+12,0);break;
    case 29:
        for(int j=-1;j<=1;j++){
            box(x-14+j*3,y+j*10-5,28,9,ink);box(x-12+j*3,y+j*10-3,24,5,j==0?milk:c);
        }
        break;
    case 31:
        disc(x,y,17,17,0x162d46);line(x-4,y-8,x+5,y-8,4,c);line(x+5,y-8,x+5,y-2,4,c);
        line(x+5,y-2,x,y+1,4,c);oval(x,y+8,2,2,c);break;
    case 32:
        box(x-22,y-15,44,31,ink);box(x-20,y-13,40,27,milk);box(x-20,y-13,40,7,0x4d83de);
        box(x+11,y-13,9,7,red);
        for(int n:{-1,1})line(x-6,y+4-5*n,x+6,y+4+5*n,3,red);
        break;
    case 33:{
        int d=9+(68-clamp(s.life,0,68))/2;
        oval(x,y,d,d,0x76fff4,154);oval(x,y,d-3,d-3,0x126e90,154);
        oval(x-d*.48f,y-d*.38f,d*.18f,d*.2f,milk);
        for(int n=-1;n<=1;n++)box(x+d*.36f*n,y,d*.19f,d*.33f,0x86fff9);
        break;
    }
    case 34:{
        float d=sign(s.vx);
        poly(ink,{{x+d*20,y-18},{x-d*16,y-6},{x-d*7,y+6},{x+d*3,y+19}});
        poly(milk,{{x+d*14,y-13},{x-d*11,y-5},{x+d*2,y+11}});break;
    }
    case 35:
        for(int n=0;n<6;n++){
            float a=n*tau/6+phase;
            float xx=x+22*cos(a),yy=y+13*sin(a);
            line(x,y,xx,yy,2,0x61ff7b);disc(xx,yy,5,5,0x6fff98,1);
        }
        disc(x,y,7,7,milk);break;
    case 36:
        for(int d:{-1,1})for(int a:{-1,1})line(x+11*d,y,x+4*d,y+8*a,4,gold);
        break;
    case 37:
        if(s.vy==0)pcMouse(x,y,gold,false);
        else if(s.vy>0){line(x-2,y-9,x-2,y+10,6,milk);line(x-8,y-6,x-2,y-10,5,milk);}
        else{disc(x,y,10,15,gold);oval(x,y,5,9,ink);}
        break;
    case 39:parcel(x,y,13);star(x+11,y-11,9,gold,6,phase*4);break;
    default:star(x,y,16,c,6,phase);break;
    }
}
void researchLight(const Fighter& f,float phase){
    float x=f.x,y=f.y-48;
    if(f.shieldTime){
        float xx=f.fieldX,yy=f.fieldY;
        box(xx-5,yy-113,10,226,0xf49546,140);
        for(int n=0;n<8;n++){
            float b=yy+105-std::fmod(phase*77+n*27,210.f);
            poly(n%2?red:gold,{{xx-8,b},{xx+8,b},{xx-4,b-26}});
        }
    }
    if(f.debugTime){
        oval(x,y,226,149,0x448df9,43);
        for(int n=0;n<14;n++){
            float a=n*tau/14+phase;
            line(x+226*cos(a),y+149*sin(a),x+226*cos(a+.19f),y+149*sin(a+.19f),3,0x7dbcf7);
        }
    }
    if(f.move==technique::Beard&&f.attack){
        float reach=min(1.f,min((21-f.attack)*.2f,f.attack*.095f))*166;
        for(int s:{-1,0,1}){
            float a=x,b=y-8.f+s*6;
            for(int j=1;j<=15;j++){
                float u=j/15.f,h=x+u*reach*f.face,k=y+s*7+sin(11*u+phase*12+s)*8;
                line(a,b,h,k,7-4*u,0x603825);
                line(a,b-2,h,k-2,3-u,s?0xbca99a:0xebaf62);
                a=h;b=k;
            }
        }
    }
    if(f.form){
        C c=technique::tint[f.form];
        oval(x,y+43,51,9,c,110);
        box(x-35,y+53,70,4,ink);box(x-35,y+53,70*f.formTime/900.f,3,c);
        if(f.form==1){
            for(int d:{-1,1})pcMouse(x+d*(47+6*cos(phase*3)),y-24+d*28*sin(phase*5),c,false);
            star(x,y+19,13,c,6,phase);
        }
        if(f.form==2){
            oval(x,y,58,65,c,66);
            for(int j=0;j<8;j++){
                float a=j*tau/8+phase;
                line(x+58*cos(a),y+65*sin(a),x+58*cos(a+.6f),y+65*sin(a+.6f),4,c);
            }
        }
        if(f.form==3)for(int j=0;j<5;j++)disc(x+44*cos(j*1.26f+phase),y+39*sin(j*1.26f+phase),4,4,c,1);
        if(f.form==4)for(int j=0;j<16;j++){
            float a=j*tau/16+phase;
            line(x+202*cos(a),y+86*sin(a),x+197*cos(a+.1f),y+89*sin(a+.1f),4,c);
        }
        if(f.form==6)for(int j=0;j<4;j++){
            float a=phase*5+j*tau/4;
            float px=x+49*cos(a),py=y+21*sin(a);
            box(px-7,py-7,14,14,ink);box(px-5,py-5,10,10,c);box(px-2,py-2,4,4,milk);
        }
        if(f.form==7){
            float px=x+f.face*31,py=y-30+sin(phase*6)*4;
            line(x,y+21,x+f.face*51,y+5,7,ink);line(x+f.face*51,y+5,px,py,6,pale);
            disc(px,py,13,9,c,2);disc(px+f.face*5,py,5,5,red,2);
        }
        if(f.form==8)for(int d:{-1,1}){
            line(x+d*63,y,x+d*47,y-19,4,c);line(x+d*63,y,x+d*47,y+19,4,c);
        }
        if(f.form==5){
            for(int d:{-1,1}){
                line(x,y+16,x+d*41,y+24,7,ink);line(x,y+16,x+d*41,y+24,3,gold);
                line(x+d*41,y+24,x+d*52,y-4,6,ink);pcMouse(x+d*53,y-10,gold,false);
                disc(x+d*41,y+24,5,5,gold);
            }
        }
    }
    if(f.ideTime){
        float left=x<640?710.f:34.f;
        box(left,53,536,167,ink,229);box(left,53,536,31,0xb47c2c);
        label("KR-IDE    /    Kompiliere Feierabend ...",left+263,68,19,milk,1);
        const string log[]={"[OK] Überstunden deaktiviert","[OK] Geschäftsführung entfernt",
                            "[OK] Kaffeereserven erhöht","[WARNUNG] Rita konnte nicht beendet werden!"};
        for(int j=0;j<4;j++)if(240-f.ideTime>=j*9)label(log[j],left+266,103+j*30,18,j==3?gold:0x79f7b7,1,0,516);
        if(f.move==technique::IDE){
            box(x-34,y+28,68,19,ink);
            for(int n=0;n<22;n++)box(x-31+n%11*6,y+31+n/11*7,5,5,n==int(phase*46)%22?gold:milk);
            if(f.attack<=24)oval(x,y,243,125,gold,59);
        }
    }
}
void actionLight(const Fighter& f,float phase){
    float x=f.x,y=f.y-48;C c=roles[f.k].color;int move=f.move;
    if(f.stress>=110&&!f.stun){
        float v=std::fmod(phase*1.6f,1.f);
        oval(x-31*f.face,y-41+26*v,3,5,pale,int(238*(1-v)));
        oval(x+14*f.face,y-8,3+v*2,2,ink);
    }
    if(f.k==devId)researchLight(f,phase);
    if(f.k==32&&f.attack&&move==43){
        const string memo[]={"LAMINIERT DEN KAFFEE!","DRUCKT DIE CLOUD AUS!","WLAN BITTE FALTEN!","TEAMMEETING IM FAX!"};
        float a=clamp(x,127.f,1153.f);
        box(a-123,y-121,246,29,ink);
        label(memo[(frame/90+4)%4],a,y-106,15,c,1,0,230);
    }
    if(!f.attack)return;
    if(move==technique::Grip)for(int j:{-1,1})line(x+21*f.face,y+18*j,x+54*f.face,y+4*j,5,c);
    if(move==technique::Side||move==technique::AirFront||move==24)
        for(int j:{-1,0,1})line(x-32*f.face,y+11*j,x-79*f.face,y+11*j,3,c);
    if(move==technique::Dive||move==technique::AirDown||move==technique::AirUp||move==technique::Upper){
        for(int d:{-1,1})for(int j=0;j<3;j++)
            line(x+d*41,y+f.stance*(35-j*20),x+d*25,y+f.stance*(55-j*20),4,c);
    }
    if(move==technique::Riposte)star(x+65*f.face,y,24,gold,7,phase);
    if(move==technique::Held&&f.attack<18)oval(x,y,93+f.strength*1.65f,94,c,50);
    if(move==technique::Pair){
        if(f.attack>24)star(x,y-75,23,gold,8,phase*5);
        else oval(x,y,246,123,gold,60);
    }
    if(f.k>=21&&(move==33||move==34||move==40||move==42||(move==6&&f.attack<=24))){
        int w=move==33?138:move==34?128:move==40?164:move==42?154:180;
        oval(x,y,w,71,c,49);
        for(int j=0;j<10;j++){
            float a=j*tau/10+phase*6,u=x+w*cos(a),v=y+68*sin(a);
            if(f.k==23)star(u,v,10,gold,5,a);
            else line(u,v,x+w*cos(a+.29f),y+68*sin(a+.29f),4,c);
        }
    }
}
