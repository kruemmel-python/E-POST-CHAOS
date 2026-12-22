#pragma once
namespace exercise {
bool active(int room){
    return world.animationRoom==room && world.resultTime>0 && !map && !online::inRoom();
}
constexpr C cyan=0x5be7f3,green=0x64e49a,wood=0xb2673c;
void pigeon(float u,float v,int facing,float step,float peck,C coat){
    auto old=tr;
    tr.x+=tr.s*tr.d*u;tr.y+=tr.s*v;tr.d*=facing;
    oval(0,0,17,4,ink,96);
    for(int s:{-1,1}){
        float a=s*(4+step*3),b=min(0.f,s*step*3);
        line(s*4,-9,a,b,2,0xff9451);line(a,b,a+4,b,2,0xff9451);
    }
    float h=-12-abs(step)*2;
    poly(ink,{{-9,h-4},{-24,h-7},{-20,h},{-6,h+4}});
    disc(0,h,15,9,coat,2);
    oval(-3,h-1,10,5,0x697897);
    for(int i:{-9,-5})line(i,h-5,i-2,h,2,ink);
    float a=10+step*2+peck*8,b=h-10+peck*16;
    line(8,h,a,b,13,ink);line(8,h,a,b,10,0x378986);
    disc(a,b,7,7,0x465575,1);
    poly(0xffaf52,{{a+5,b},{a+13-peck*4,b+2+peck*5},{a+5,b+4}});
    oval(a+2,b-2,2,2,milk);oval(a+3,b-2,1,1,ink);
    tr=old;
}
void feed(float u){
    // Grain leaves the open hand at 20% of each throw.
    float flight=clamp((u-.20f)/.38f,0.f,1.f);
    for(int i=0;i<12;++i){
        float dest=89+(i*29)%82;
        float px=52+(dest-52)*flight;
        float py=-53+(52+i%4*4)*flight-(110+i*4)*flight*(1-flight);
        if(u>=.20f&&u<.79f+i*.017f)disc(px,py,3,2,i%2?gold:milk,1);
    }
    for(int i=0;i<3;i++){
        float f=std::fmod(u+1-i*.05f,1.f);
        float walk=.5f-.5f*cos(tau*f);
        float nod=clamp((walk-.52f)*3,0.f,1.f)*(.5f+.5f*cos(8*tau*f));
        int dir=i==1?-1:1;
        pigeon(56+68*i+dir*27*walk,-4+i*10,dir,sin(6*tau*f),nod,i==1?0xe2dfd3:0x9caec9);
    }
}
void render(int j,int actorId,float x,float y,float size,float duration,float elapsed){
    float phase=actorCalm()?.29f:elapsed/duration;
    float u=std::fmod(phase*(duration<3?1:3),1.f);
    float angle=tau*u,s=sin(angle),c=cos(angle),reach=(1-c)*.5f;
    float move=0,hop=0,gait=0;
    int dir=x>1020?-1:1;
    Point hand{31+13*reach,-36-9*s};
    switch(j){
        case 67:{
            float cast=clamp(min(u/.2f,(.48f-u)/.28f),0.f,1.f);
            hand={21+31*cast,-29-24*cast};break;
        }
        case 63:case 74:case 47:
            move=28*reach;gait=sin(2*angle);hand={24+20*reach,-36+9*reach};break;
        case 15:case 77:case 78:hand={29,-32-54*reach};break;
        case 70:case 46:move=52*reach;gait=sin(4*angle);break;
        case 72:hop=47*reach;gait=s;break;
        case 73:gait=-sin(angle);break;
        case 75:hand={32+15*s,-38-26*c};break;
        case 62:case 24:case 28:case 4:case 7:hand={24,-28-4*s};break;
        case 79:case 29:hand={47+9*c,-39+10*s};break;
        case 89:case 5:case 6:case 57:case 84:hand={44+9*s,-32+3*cos(angle*4)};break;
        case 92:case 96:hand={32+12*s,-44-22*c};break;
    }
    auto old=tr;
    auto local=[&]{tr={old.x+x,old.y+y,size,float(dir)};};
    local();
    if(j==74){
        oval(63,5,113,16,0x629fce);
        oval(63,2,111,15,0xc0eaff);
        float blade=53+72*reach;
        float polished=phase>=1.f/3?125:blade;
        for(int i=0;i<17;i++){
            float a=7+i*9,b=i%3*5-5;
            if(a>polished)line(a,b,a+6,b+4,2,0x70afdc);
            else line(a,b,a+7,b,2,milk);
        }
        star(blade-12,7,4+2*s,milk,4);
    }
    tr=old;
    actor(actorId,x+dir*move*size,y-hop*size,size,dir,gait,.12f,0,false,false,false,0,0,0,&hand);
    local();
    float a=hand.x+move,b=hand.y-hop;
    auto rod=[&](float X,float Y,C color){
        line(a,b,X,Y,6,ink);line(a,b,X,Y,3,color);
    };
    auto paper=[](float X,float Y,C color){
        box(X-15,Y-10,30,20,ink);box(X-13,Y-8,26,16,color);
        for(int i=-4;i<=4;i+=4)box(X-9,Y+i,i==4?10:17,2,0x65819a);
    };
    auto parcel=[](float X,float Y){
        box(X-17,Y-14,34,28,ink);box(X-15,Y-12,30,24,0xe68c47);
        box(X-3,Y-12,6,24,0xffcf86);box(X+4,Y,9,7,milk);
    };
    auto wheel=[](float X,float Y,float radius,float rot){
        disc(X,Y,radius,radius,0x374460,3);
        for(int i=0;i<4;i++)line(X,Y,X+cos(rot+i*tau/4)*radius,Y+sin(rot+i*tau/4)*radius,2,pale);
        disc(X,Y,4,4,gold,1);
    };
    switch(j){
        case 67:
            feed(u);
            if(u<.2f||u>.65f)for(int i=0;i<4;i++)oval(a+i*2,b-5-i%2*3,2,2,gold);
            break;
        case 63:case 74:case 47:{
            float X=53+72*reach,Y=j==47?-24+13*s:2;
            if(j==47){
                box(65,-45,72,41,red);box(78,-61,42,23,cyan);
                for(int i=0;i<8;i++)oval(73+i*8,-23+15*sin(angle+i),6,6,milk,184);
            }
            rod(X,Y,wood);
            box(X-8,Y-8,16,16,ink);box(X-6,Y-6,12,12,j==63?gold:cyan);
            if(j==63)for(int i=-3;i<=3;i++)line(X+i*2,Y,X+i*3,Y+9,2,wood);
            else box(X-8,Y+3,16,3,milk);
            for(int i=0;i<6;i++)oval(X+10+i*2,Y-abs(sin(angle*3+i))*10,2,2,j==63?wood:milk);
            break;
        }
        case 64:case 39:case 53:{
            for(int i=0;i<3;i++){
                float X=73+20*i,Y=-15-i*6-4*reach;
                line(X,1,X,Y,4,green);oval(X-6,Y+7,7,3,green);
                for(int m=0;m<5;m++)oval(X+6*cos(tau*m/5),Y+6*sin(tau*m/5),4,4,i==1?red:milk);
                oval(X,Y,4,4,gold);
            }
            if(j==64){
                box(a,b-8,20,20,cyan);line(a+17,b+3,a+32,b-7,5,cyan);
                for(int i=0;i<10;i++){float q=std::fmod(4*u+i*.1f,1.f);oval(a+32+22*q,b-7+35*q*q,2,3,cyan);}
            }else {rod(a+15,b-16,green);disc(a+15,b-16,8,8,red);}
            break;
        }
        case 70:case 72:case 77:
            rod(a+8,b-30,milk);
            if(j==77)poly(red,{{a+8,b-30},{a+42,b-30+s*7},{a+33,b-14+s*7},{a+5,b-14}});
            else if(j==72){line(66,0,66,-44,4,milk);line(66,-44,96,-44,5,red);}
            break;
        case 71:
            for(int i=0;i<4;i++){
                float X=62+i*19,Y=-9-(i==0?reach*27:0);
                disc(X,Y,8,11,milk);disc(X,Y-14,5,7,milk);box(X-5,Y-10,10,4,red);
            }
            rod(62,-20-reach*27,pale);break;
        case 73:{
            box(156,-62,5,65,milk);box(126,-62,35,5,milk);line(126,-60,126,0,4,milk);
            float q=clamp((u-.25f)*2,0.f,1.f),X=26+113*q,Y=-11-33*sin(q*2.7f);
            disc(X,Y,12,12,milk);disc(X+4*c,Y+4*s,5,5,ink);break;
        }
        case 75:
            oval(15,-9,73,20,0x29bdea,215);
            for(int i=-4;i<=6;i++)oval(i*12,-20+4*sin(angle+i),9,4,milk,191);
            for(int i=0;i<5;i++)oval(a+7*i,b-21*abs(sin(angle+i)),3,3,cyan);
            break;
        case 15:
            rod(a+30,b,pale);
            for(int i:{7,25})disc(a+i,b,6,15,0x526581);
            break;
        case 79:
            box(55,-12,34,12,wood);box(69,-28,6,18,gold);
            for(int d:{-1,1})disc(72+d*16,-42,10,10,gold);
            disc(72,-43,17,19,gold);box(53,-61,38,5,milk);
            oval(a+6,b,10,8,cyan);star(81,-57,5+3*s,milk,4);break;
        case 29:
            box(48,-69,76,71,ink);box(52,-65,68,61,0x617795);
            wheel(66,-39,14,angle);box(103,-48,5,24,pale);break;
        case 68:
            for(int i=0;i<4;i++)oval(68+i*10,-34,8,13+7*sin(angle*3+i),i%2?red:gold);
            line(65,-28,62,0,5,ink);line(98,-28,102,0,5,ink);
            box(55,-32,55,12,ink);rod(74,-33,pale);break;
        case 46:
            for(int i:{-28,71})wheel(move+i,-17,17,reach*5);
            line(move-28,-17,move+19,-17,5,red);line(move+19,-17,a,b,5,red);rod(move+71,-17,red);break;
        case 48:case 49:case 69:
            line(84,0,84,-20,8,ink);rod(84,-20,j==69?wood:red);
            if(j==49)line(84,-20,151,-20-58*reach,7,milk);
            if(j==69){oval(119,-9+3*s,43,12,wood);oval(122,-5+3*s,48,4,cyan);}
            break;
        case 62:case 24:case 28:case 4:case 7:
            oval(a,b,13,9,milk);
            for(int i=0;i<3;i++){
                float q=std::fmod(u+i/3.f,1.f),X=46+q*23,Y=-60-40*q;
                if(j==62||j==28){line(X,Y,X+9,Y,2,milk);line(X+9,Y,X,Y+9,2,milk);line(X,Y+9,X+9,Y+9,2,milk);}
                else oval(X,Y,7*q,7*q,cyan,155);
            }
            break;
        case 2:case 20:case 22:case 51:case 52:case 59:case 90:
            oval(a+16,b+3,23,6,milk);
            if(j==52){
                for(int d:{-1,1}){disc(a+16+d*6,b-6,9,9,wood);oval(a+16+d*6,b-6,4,4,ink);}
            }else if(j==59){poly(wood,{{a+7,b-9},{a+25,b-9},{a+16,b+8}});disc(a+16,b-13,11,11,0xff9cae);}
            else{
                box(a+6,b-15,20,17,red);oval(a+16,b-15,10,3,wood);
                for(int i=0;i<3;i++)oval(a+16+4*sin(angle+i),b-22-i*6,3,4,milk,160);
            }
            break;
        case 55:case 76:
            box(a,b-14,32,28,milk);box(a+13,b-10,6,20,red);box(a+6,b-3,20,6,red);
            oval(a+43,b,10,10,pale);oval(a+43,b,4,4,ink);break;
        case 3:case 57:case 78:
            box(a+5,b-10,28,34,red);box(a-2,b-10,42,12,red);
            box(a+14,b-10,10,6,milk);star(a+20,b+8,7,gold,5);break;
        case 23:
            disc(114,-47,30,30,red);disc(114,-47,19,19,milk);disc(114,-47,8,8,red);
            line(a+65*u,b,a+12+65*u,b-3,4,gold);break;
        case 61:case 21:case 66:
            box(46+23*reach,-52,65,56,ink);box(49+23*reach,-49,59,50,wood);
            for(int i=0;i<3;i++){box(52+23*reach,-46+i*16,53,13,0xe29d54);box(76+23*reach,-42+i*16,6,4,gold);}
            break;
        case 1:case 16:case 37:case 40:case 42:case 44:case 45:case 58:case 60:
            box(45,-18,111,10,ink);
            for(int i=0;i<8;i++)wheel(52+i*14,-14,5,angle);
            if(j==60||j==44)paper(a+96*u,b+10*u,milk);else parcel(a+94*u,b+9*u);
            break;
        case 8:case 36:case 41:case 43:
            box(55,-34,86,24,red);box(73,-53,43,19,cyan);
            for(int i:{74,121})wheel(i,-10,10,angle);
            rod(a+18,b-3,gold);disc(a+18,b-3,6,6,gold);break;
        case 10:case 12:case 25:case 32:case 33:case 35:case 83:case 87:case 93:
            box(50,-77,73,53,ink);box(55,-72,63,42,0x114465);
            for(int i=0;i<5;i++)box(61,-67+i*7,30+17*sin(angle+i),3,i==2?gold:green);
            box(42,-25,92,7,pale);rod(55+21*reach,-26,milk);break;
        case 17:case 18:case 34:case 65:case 82:case 84:case 85:case 86:case 88:case 98:
            box(53,-62,61,64,ink);box(58,-57,51,54,0x455b7a);
            wheel(76,-35,16,angle);disc(99,-50,5,5,c>0?green:red);
            rod(70,-33,pale);star(70,-33,3+4*abs(s),gold,5);
            if(j==85)for(int i=0;i<3;i++){float q=angle+i*tau/3;line(102,-82,102+29*cos(q),-82+29*sin(q),6,milk);}
            break;
        case 11:case 13:case 14:
            if(j==14){parcel(a+16,b);box(a,b-3,31,6,red);box(a+13,b-13,6,26,red);}
            else{box(a,b-17,14,30,milk);box(a+2,b,10,11,green);oval(a+7,b-19-9*reach,3,3,green);}
            break;
        case 26:case 50:case 94:case 97:
            for(int i=0;i<5;i++)disc(74,-4-i*5,14,4,gold,1);
            disc(a+9+22*u,b-16*sin(angle),9,9,gold);break;
        case 31:case 81:case 91:case 95:{
            float X=a+39,Y=b-14*s;
            rod(X,Y,ink);line(a,b,X,Y,11,pale);
            if(j!=81)poly(gold,{{X,Y-5},{170,Y-22},{170,Y+22},{X,Y+5}},96);
            else star(141,-78,6+3*c,milk,4);
            break;
        }
        case 92:case 96:
            if(j==92)rod(a+28,b-19,milk);
            else{disc(a,b,14,19,wood);rod(a+52,b-24,wood);}
            for(int i=0;i<3;i++){
                float X=87+i*21,Y=-44-14*sin(angle+i);
                oval(X,Y,6,4,gold);line(X+5,Y,X+5,Y-19,3,gold);line(X+5,Y-19,X+13,Y-15,3,gold);
            }
            break;
        case 19:case 38:case 54:case 56:case 80:
            paper(a,b,milk);paper(a+28,b-2,0xffedb5);line(a+14,b-11,a+14,b+10,3,wood);break;
        case 0:case 5:case 6:case 27:case 89:case 99:
            paper(65,-29,milk);rod(a+14,b+4,red);box(53,-24,18*reach,2,red);break;
    }
    tr=old;
}
void draw(int j){render(j,actorId,x,y,1.12f,world.resultDuration,world.resultDuration-world.resultTime);}
}
