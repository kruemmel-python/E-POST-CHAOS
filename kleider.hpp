#pragma once
// Local appearances only. Simulation and network data only use the original role id.
namespace wardrobe {
bool hacker=false;
struct Look {
    int costume=0,head=0,hair=0,beard=0,glasses=0,body=0,skin=0,weapon=0,voice=0,victory=0,emote=0;
    string name,line;
    int skillMode=0,finishMode=0,passiveId=-1,personality=-1;
};
std::array<Look,castSize> looks{};
const string& nameFor(int k){return looks[k].name.empty()?roles[k].name:looks[k].name;}
const string& lineFor(int k){return looks[k].line.empty()?roles[k].quote:looks[k].line;}
#ifndef EPC_DEDICATED
constexpr C tones[]={0xffc694,0xf5a473,0xb86f46,0x793f2c,0x4e2c29,0x73c0bf};
constexpr C hues[]={0x281e28,0x6a391e,0xec992f,0xdb5634,0xcacdd1,0x7d37aa};
constexpr C wardrobeColors[]={ink,0x33344b,0x754133,0x27e4d4,0xffd24b,0xb481f5,0xeaf0ff,0xff7965,0xf5aa24,0xce2558,0x6cb6ff,0x65e39b,0x27fb62,0x39beac,0xe3874d,0xce64f9,0x6a91de,0xd95176,0x858691,0xecd097,0x68d2c8,0xf88822,0xab9add,0xc52750,0x76ce54,
    0x2744d9,0x48de8b,0xcd4048,0xb5e7f2,0xf79d49,
    0x5d1c77,0xaceb55,0xeb4516,0x32eac4,0xffd392,0x455bff,0x96462d,0xc1ebed,0xabc826,0x612ae1};
void color(Role& role,const Look& l){
    if(!l.costume)return;
    role.color=wardrobeColors[l.costume];
    role.shade=(role.color&0xfefefe)>>1;
}
#include "figurenstil.hpp"
void prop(int k,float x,float y,float a){
    auto before=tr;
    tr.x+=tr.s*tr.d*x;tr.y+=tr.s*y;
    float u=sin(a),v=-cos(a),X=u*27,Y=v*27;
    if(k>=33){profession(k,u,v);tr=before;return;}
    switch(k){
    case 11:
        line(-8*u,-8*v,X,Y,12,ink);line(-6*u,-6*v,X,Y,7,red);
        for(int i:{-1,1}){
            line(X+i*u*7,Y+i*v*7,X+i*u*7-13*v,Y+i*v*7+13*u,11,ink);
            line(X+i*u*7,Y+i*v*7,X+i*u*7-12*v,Y+i*v*7+12*u,7,pale);
        }
        disc(X,Y,6,6,gold);break;
    case 12:
        for(int j=-2;j<=2;j++)box(j*5,-13,3,18+sin(t*16+j)*3,milk);
        box(-15,-24,32,19,ink);box(-13,-22,28,12,0x536178);
        box(-8,-33,17,14,milk);box(-5,-28,12,3,ink);
        for(int j=-2;j<=2;j++)box(j*5,-13,3,2,pale);
        disc(11,-17,2,2,0xa9ee45,1);break;
    case 13:
        box(-11,-26,27,34,ink);box(-9,-24,23,29,0x992f30);
        box(-6,-1,20,5,milk);box(-7,-22,2,20,0xdd4c46);
        for(int d:{-1,1}){oval(4,-14+d*3,5,4,gold);oval(4,-14+d*3,2,1.5,ink);}
        break;
    case 14:
        line(0,0,X,Y,9,ink);line(0,0,X,Y,4,0x9e5221);
        disc(X,Y,15,12,0x334164,3);oval(X,Y,11,9,0x606b87);
        oval(X+1,Y-1,8,7,milk);oval(X+2,Y-2,4,4,gold);break;
    case 15:
        box(-15,-21,31,26,ink);box(-13,-19,27,21,pale);box(-15,-18,31,5,ink);
        box(-9,-14,18,8+sin(t*9)*5,milk);box(-8,-24,17,5,0x45b2ed);
        box(8,-5,4,4,0x389954);break;
    case 16:
        for(int d:{0,1}){
            disc(9*d,-4-20*d,10,10,red);disc(9*d,-4-20*d,4,4,milk,1);
        }
        for(int d=0;d<6;d++){
            line(10+d*3,-23+d*3,13+d*3,-20+d*3,8,d%2?red:milk);
        }
        break;
    case 17:
        box(-13,-26,27,34,ink);box(-11,-24,23,30,0x556889);box(-8,-22,17,7,0xc7dd8f);
        for(int j=0;j<3;j++)for(int m=0;m<4;m++)box(-9+m*5,-12+j*5,4,4,m==3?red:milk);
        break;
    case 18:
        box(-15,-27,33,35,ink);box(-13,-25,19,5,gold);box(-11,-22,26,24,milk);
        box(-13,-18,29,24,0xf67147);disc(2,-7,7,7,milk,1);
        line(-2,-11,6,-3,3,red);line(6,-11,-2,-3,3,red);break;
    case 19:
        line(2,7,-10,-32,7,ink);line(2,7,-10,-32,3,pale);
        line(2,7,25,7,6,ink);parcel(10,-6,9);disc(2,7,7,7,pale);disc(2,7,3,3,ink);break;
    case 20:
        box(-12,-27,29,35,ink);box(-10,-25,25,28,0x203275);
        for(int j=0;j<4;j++)box(-7,-21+j*6,12+sin(t*6+j)*6,3,0x50e4fb);
        disc(3,5,2,1,milk,1);break;
        case 21:
            box(-13,-26,30,35,ink);box(-11,-22,26,29,milk);box(-11,-23,26,6,red);
            for(int j:{-6,9})line(j,-28,j,-19,4,pale);
            for(int n=0;n<9;n++)box(-8+n%3*7,-13+n/3*6,5,4,n==5?red:0x688098);
            break;
        case 22:{
            float ex=44*u,ey=44*v;
            line(0,0,ex,ey,12,ink);
            for(int j=0;j<7;j++)line(ex*j/7,ey*j/7,ex*(j+1)/7,ey*(j+1)/7,8,j%2?milk:red);
            disc(0,0,8,7,gold,2);break;
        }
        case 23:
            for(int d:{-1,1}){
                line(-8*d,5,7*d,-14,8,ink);line(-8*d,5,7*d,-14,5,red);
                line(7*d,-14,4*d,-25,4,pale);
            }
            star(2,-28,6+sin(t*12)*2,gold,6,t*3);break;
        case 24:
            line(-7,0,7,-14,8,ink);line(-7,0,7,-14,4,0xc46b4a);
            disc(9,-17,13,13,0x597c8e);oval(9,-17,9,9,0xc4eafe);line(4,-17,8,-14,3,0x148b65);line(8,-14,14,-21,3,0x148b65);break;
        case 25:
            disc(1,-11,11,14,red);box(-10,-13,22,18,ink);box(-8,-15,18,18,red);
            box(-8,-10,17,8,milk);line(0,-29,0,-22,5,ink);line(-9,-25,16,-30,4,ink);
            line(-8,-24,-14,-13,4,ink);line(-14,-13,-10,0,6,ink);break;
        case 26:
            disc(6,-10,17,17,0x404251);disc(6,-10,11,11,0x859bac);disc(6,-10,6,6,ink);
            for(int j=0;j<5;j++)oval(6+cos(a+j*tau/5)*8,-10+sin(a+j*tau/5)*8,2,2,ink);
            break;
        case 27:
            disc(6,-8,15,12,0xe5a235);oval(5,-10,10,7,gold);disc(5,-21,4,4,pale,1);
            box(-12,-5,36,8,ink);box(-10,-3,32,3,pale);line(6,-16,11,-14,3,milk);break;
        case 28:
            poly(ink,{{-13,1},{4,-32},{18,1}});poly(0xff762a,{{-10,0},{4,-28},{15,0}});
            box(-2,-15,11,4,milk);box(-7,-6,20,4,milk);box(-15,0,34,6,ink);break;
        case 29:
            box(-12,-27,30,34,ink);box(-10,-25,26,30,0x5bc2dd);
            for(int j=0;j<4;j++)box(-8,-21+j*6,22,4,j%2?gold:milk);
            line(-8,-19,8,-5,3,red);line(10,-19,-8,-5,3,red);break;
        case 30:
            for(int d:{-1,1})line(d*9,-11,d*14,-31,4,ink);
            box(-14,-14,33,19,ink);box(-11,-12,27,9,0x426788);
            for(int j=0;j<4;j++)box(-9+j*6,-8,4,3,j==int(t*4)%4?gold:0x45ffb3);
            break;
        case 31:
            line(0,3,-4,-38,8,ink);line(0,3,-4,-38,4,0xa46e3b);
            disc(-4,-38,10,10,0xbe8d53);oval(-4,-38,6,6,ink);line(1,1,1,8,7,ink);break;
        case 32:
            box(-13,-19,32,23,ink);box(-11,-17,28,18,0x173b4a);
            for(int j=0;j<3;j++)box(-8+j*9,-9+sin(t*6+j)*2,4,4,0x5efae0);
            poly(ink,{{-10,3},{-4,9},{1,3}});break;
    }
    tr=before;
}
void suit(int k,const Look& l,C c){
    if(k>=33)uniform(k,c);
    else if(k>=21&&k!=32){
        if(k==23||k==25||k==26||k==28){
            for(int d:{-1,1})line(d*10,-46,d*7,-26,5,milk);
            box(-15,-36,31,4,gold);
        }else if(k==30){
            poly(ink,{{-7,-41},{10,-45},{4,-33}});
            line(-7,-31,10,-31,3,milk);
        }else if(k==31){
            for(int j=-1;j<2;j++){box(j*9-1,-44,3,17,0x8c5343);box(-12,-38+6*j,25,2,0x8c5343);}
        }else{
            poly(milk,{{-12,-48},{11,-48},{3,-28}});line(0,-47,3,-35,4,k==22?ink:gold);
        }
    }else if(k>=11){
        if(k==16||k==20||k==19||k==11){
            for(int j:{-1,1})line(5*j,-29,12*j,-42,5,k==20?0x24fce8:gold);
            box(-14,-35,28,3,milk);
        }else if(k==14||k==15){
            poly(milk,{{-8,-46},{10,-46},{13,-28},{-11,-28}});
            box(-4,-39,9,5,c);
        }else{
            poly(milk,{{-10,-50},{12,-50},{1,-33}});line(1,-46,3,-33,5,k==17?0x682763:red);
        }
    }
    if(l.body==4)for(int d:{-1,1}){
        line(17*d,-46,10*d,-24,7,ink);line(17*d,-46,10*d,-24,4,pale);
        disc(16*d,-42,5,5,c,1);disc(11*d,-26,4,4,gold,1);
    }
    if(l.body==5)for(int d:{-1,1}){
        box(10*d-6,-37,12,11,ink);box(10*d-5,-36,10,5,0xa56c44);disc(10*d,-32,2,2,gold,1);
    }
    if(l.body==1){disc(-14,-36,8,12,c);disc(14,-36,8,12,c);}
    if(l.body==2){disc(4,-31,20,12,c);box(-11,-26,29,4,ink);}
    if(l.body==3){for(int j:{-1,1})disc(15*j,-45,10,7,0x7f9dbe);}
    switch(l.costume){
    case 20:
        for(int d:{-1,1}){disc(14*d,-33,6,13,0x296574,2);line(7*d,-45,10*d,-25,4,gold);}
        disc(0,-38,7,7,pale);line(0,-37,4*sin(t*3),-41,2,ink);break;
    case 21:
        for(int j=0;j<12;j++)box(-12+j%6*4,-42+j/6*5,4,5,(j+j/6)%2?ink:milk);
        line(-12,-27,12,-27,3,red);break;
    case 22:
        for(int j:{-1,1}){disc(14*j,-42,7,7,milk);line(8*j,-32,7*j,-45,3,ink);}
        box(-8,-44,17,14,ink);box(-5,-41,10,5,0x5bddff);box(-4,-34,3,2,red);break;
    case 23:
        poly(ink,{{-13,-45},{0,-26},{14,-46}});poly(milk,{{-7,-44},{0,-31},{7,-44}});
        for(int j:{-1,1})disc(5*j,-43,5,4,red,1);
        star(10,-36,5,gold,5,t);break;
    case 24:
        for(int d:{-1,1}){line(8*d,-44,9*d,-27,4,0x4c3f28);box(d*8-4,-35,8,7,gold);}
        line(-12,-27,13,-27,3,ink);break;
    case 13:
        box(-13,-45,27,17,milk);line(-5,-44,1,-29,3,ink);
        for(int j:{0,1,2})disc(5,-40+j*4,1,1,0x337b8d);
        break;
    case 14:
        for(int j=-1;j<2;j++)line(-11,-37+j*4,10,-39+j*4,3,0x90472c);
        disc(0,-38,7,7,gold,2);break;
    case 15:
        for(int n=0;n<6;n++)star(-10+n*4,-36+5*sin(n+t),4,milk,4,t+n);
        break;
    case 16:
        for(int n=0;n<5;n++)poly(n%2?milk:pale,{{-15.f+6*n,-42},{-12.f+6*n,-29.f-n%2*4},{-9.f+6*n,-42}});
        break;
    case 17:
        for(int j=-1;j<2;j++)line(-12+j*4,-45,3+j*4,-28,3,ink);
        star(8,-38,7,gold,5);break;
    case 18:
        box(-13,-45,27,17,ink);for(int j=0;j<3;j++)box(-10+8*j,-41,6,9,j==1?red:milk);
        for(int d:{-1,1})disc(16*d,-42,7,7,pale,2);
        break;
    case 19:
        poly(milk,{{-12,-48},{0,-26},{14,-48},{-2,-38}});
        line(-16,-42,-23,-34+sin(t*6)*4,4,c);line(-23,-34+sin(t*6)*4,-27,-25,4,c);break;
    case 1:
        for(int j:{-1,1})line(j*7,-44,j*5,-28,4,0x58fed9);
        for(int j=0;j<3;j++)box(-4,-41+j*4,8,2,j?gold:milk);
        break;
    case 2:
        for(int i=-2;i<=2;i++)disc(i*6,-34,5,5,i%2?0xc9976b:0x9b6244,1);
        line(-15,-27,15,-46,4,0x4f2e26);disc(1,-35,4,4,gold,1);
        break;
    case 3:
        for(int j=0;j<3;j++){line(-14+j*3,-29,2+j*3,-41,2,ink);oval(2+j*3,-41,2,2,milk);}
        break;
    case 4:
        star(1,-35,12,milk,5,t);disc(1,-35,4,4,gold,1);break;
    case 5:
        for(int d:{-1,1}){disc(13*d,-5,11,5,0xe7d5ff);disc(16*d,-11,5,4,0xffa4c6,1);}
        break;
    case 6:
        poly(ink,{{-10,-44},{12,-44},{5,-24}});
        line(-4,-40,4,-35,3,gold);line(4,-35,-4,-30,3,gold);break;
    case 7:
        for(int j:{-1,1}){
            poly(milk,{{j*14.f,-48},{j*10.f,-40},{0,-46}});
            disc(j*9,-34,5,5,0xf5eb50,1);oval(j*9,-34,1.8f,1.8f,red);
        }
        line(-12,-27,13,-27,4,0x33eac8);break;
    case 8:
        for(int d:{-1,1}){line(0,-28,d*13,-47,5,ink);line(0,-28,d*13,-47,2,0x49fffe);}
        break;
    case 9:
        poly(red,{{-12,-44},{13,-44},{0,-26}});star(0,-38,10,milk,5);break;
    case 10:
        for(int j=-2;j<3;j++)disc(j*6,-42,6,5,milk,1);
        line(-12,-37,13,-37,4,red);break;
    case 11:
        disc(0,-34,10,9,0x175c88,2);disc(0,-34,6,5,0x60f9ff,1);break;
    case 12:
        box(-14,-46,28,21,0x10201e);
        for(int j=0;j<5;j++)box(-10+5*j,-41,2,6+(j*7+int(t*8))%10,0x27fb62);
        break;
    }
}
void hat(int k,const Look& l,C hair,C skin,C c){
    if(k>=33&&!l.head)headgear(k,hair,skin,c);
    if(k>=11&&!l.head){
        switch(k){
        case 11:
            oval(2,-56,16,6,hair);disc(-2,-84,22,12,0x356f9e);box(-23,-88,54,8,ink);
            box(-23,-86,53,4,c);disc(9,-91,6,6,gold);break;
        case 12:
            for(int j=0;j<4;j++)disc(-15+j*9,-85,8,10,hair,1.5);
            disc(-21,-97,11,11,hair);disc(-21,-97,5,5,c);
            break;
        case 13:
            oval(1,-88,22,11,hair);oval(2,-87,17,9,skin);
            for(int j:{-1,1})line(7,-59,7+j*11,-55,5,hair);
            break;
        case 14:
            for(int j=-1;j<=1;j++)disc(j*14,-96+abs(j)*4,13,12,milk);
            box(-21,-94,44,14,milk);box(-21,-84,44,5,red);
            disc(-22,-59,3,3,gold,1);break;
        case 15:
            for(int j=0;j<5;j++)poly(hair,{{-25.f+j*8,-81},{-18.f+j*8,-101.f+abs(j-3)*3},{-10.f+j*8,-82}});
            disc(-17,-76,4,5,0x74edff,1);break;
        case 16:
            poly(ink,{{-23,-80},{-29,-93},{3,-104},{25,-94},{19,-80}});
            box(-20,-88,52,6,c);disc(5,-93,6,6,gold);disc(-21,-67,6,9,ink);break;
        case 17:
            disc(-3,-86,23,10,hair);line(-8,-81,14,-93,5,milk);
            disc(-22,-85,4,9,c);break;
        case 18:
            for(int j=0;j<5;j++)disc(-16+9*j,-86+abs(j-1),9,10,hair,1.4);
            for(int j=0;j<4;j++)disc(-21,-79+j*7,8,9,hair,1);
            disc(-20,-60,4,6,gold,1);break;
        case 19:
            disc(-1,-86,23,12,red);box(-24,-88,58,8,ink);box(-22,-86,54,4,c);
            box(-7,-95,16,8,milk);line(-8,-58,17,-58,5,hair);break;
        case 20:
            disc(-2,-84,24,13,0x394765);line(7,-95,7,-105,4,ink);
            disc(7,-105,4,4,c);disc(-21,-68,7,10,c);break;
        case 21:
            for(int d:{-1,1})disc(21*d,-71,6,20,hair,2);
            disc(0,-86,23,9,hair);disc(-5,-98,10,9,hair,2);
            line(-12,-95,6,-93,4,red);line(-6,-105,3,-90,2,gold);break;
        case 22:
            disc(-2,-87,23,11,0x344c6d);
            box(-23,-88,54,8,ink);box(-22,-86,51,4,c);star(1,-92,6,gold,5);
            for(int d:{-1,1})line(7,-59,7+d*11,-55,5,hair);
            break;
        case 23:
            disc(-2,-86,24,14,gold);box(-25,-88,54,7,0xf89625);
            box(-5,-99,12,17,ink);disc(1,-92,6,6,0xfffc8c,1);oval(1,-92,2,3,milk);
            disc(-21,-68,7,9,0xe36a32);break;
        case 24:
            for(int j=0;j<5;j++)disc(-20+j*9,-86,8,8,hair,1.4f);
            disc(-24,-85,8,15,hair);line(-22,-82,8,-93,4,c);disc(-18,-92,5,4,milk,1);
            disc(-23,-57,4,4,c,1);break;
        case 25:
            disc(-1,-87,24,14,red);box(-26,-86,56,7,ink);box(-24,-85,52,4,gold);
            poly(milk,{{-5,-97},{9,-97},{7,-87},{1,-84},{-5,-87}});
            line(1,-95,1,-89,2,red);line(-2,-92,4,-92,2,red);break;
        case 26:
            disc(-2,-86,21,11,0x5f5863);box(-30,-87,51,7,ink);box(-28,-85,47,3,gold);
            for(int j=0;j<7;j++)oval(-10+j*5,-52+abs(j-3),1,1,ink);
            break;
        case 27:
            for(int d:{-1,1})disc(21*d,-75,8,18,hair);
            disc(-3,-86,23,10,hair);line(-20,-79,-7,-96,4,milk);
            disc(-20,-70,8,10,0x692b90);line(-20,-66,-12,-56,3,ink);disc(-9,-56,5,3,pale);break;
        case 28:
            disc(0,-86,24,15,0x9fe039);box(-27,-88,55,8,ink);box(-25,-86,52,4,c);
            for(int d:{-1,1})line(7*d,-97,7*d,-88,4,milk);
            break;
        case 29:
            for(int j=0;j<4;j++)disc(-17+j*11,-88,9,9,hair,1);
            disc(-21,-78,9,15,hair);disc(-21,-61,4,5,gold,1);
            for(int n=0;n<3;n++)line(-11+n*4,-83,9+n*3,-95,2,c);
            break;
        case 30:
            disc(0,-89,22,10,0x17224a);box(-23,-90,46,9,c);
            disc(-19,-76,7,9,0x455791);box(-24,-79,9,5,0x9bffd7);
            for(int j=0;j<3;j++)line(-8+j*7,-87,-5+j*7,-94,3,milk);
            break;
        case 31:
            for(int d:{-1,1}){disc(d*19,-78,7,10,hair);disc(d*18,-82,6,6,pale,1);}
            oval(2,-85,17,11,skin);line(-9,-83,12,-83,1,0xc68056);
            oval(8,-57,13,4,hair);break;
        }
    }
    if(l.costume==13){disc(1,-90,8,7,pale,1);oval(2,-90,5,4,0x6eedff);}
    if(l.costume==14){for(int j:{-1,1})disc(12*j,-87,9,8,0x995329,2);}
    if(l.costume==15){star(14,-95,8,milk,4,t);star(-14,-100,5,gold,4,-t);}
    if(l.costume==16)for(int j=-2;j<3;j++)poly(0xadeaff,{{-6.f+j*9,-83},{j*10.f,-108.f+abs(j)*9},{5.f+j*9,-83}});
    if(l.costume==17)for(int n=-1;n<=1;n++)poly(0xfa3d85,{{-8.f+n*8,-82},{n*11.f,-110.f+abs(n)*6},{5.f+n*8,-83}});
    if(l.costume==18)for(int d:{-1,1})disc(d*22,-67,6,9,0xabbccc,2);
    if(l.costume==20){
        line(-23,-62,-27,-102,6,ink);line(-26,-98,-26,-108,4,gold);
        for(int j=0;j<3;j++)oval(-29+j*4+sin(t*4+j)*3,-110-std::fmod(t*11+j*5,17.f),3,3,0x9fe5fa);
    }
    if(l.costume==21){
        disc(1,-88,24,14,c);box(-23,-88,48,7,ink);line(-7,-100,-2,-88,4,milk);line(2,-100,7,-88,4,milk);
    }
    if(l.costume==22){
        for(int d:{-1,1})disc(23*d,-70,6,13,milk);
        line(-24,-79,-16,-98,7,milk);line(-16,-98,16,-98,7,milk);line(16,-98,24,-79,7,milk);
    }
    if(l.costume==23){
        box(-22,-88,45,6,ink);box(-15,-109,30,22,ink);box(-15,-96,30,5,red);star(4,-94,6,gold,6,t);
    }
    if(l.costume==24){
        disc(-1,-89,20,11,0x4b7535);line(-27,-84,26,-88,7,0x294e26);
        line(-14,-91,-15,-106,3,gold);oval(-11,-103,5,7,c);
    }
    if(l.costume==25){
        line(-25,-85,24,-88,6,ink);
        for(int j=-2;j<=2;j++)line(j*9,-86,j*9+sin(t*4+j)*5,-94-abs(j)*4,3,c);
    }
    if(l.costume==26){
        for(int j=-2;j<3;j++){
            float x=j*10+sin(t*2+j)*3,y=-106+abs(j)*8;
            line(j*8,-84,x,y,3,0x386935);disc(x,y,7,5,c,1);oval(x-2,y-2,2,1,milk);
        }
    }
    if(l.costume==27){disc(0,-89,24,13,red);line(-24,-88,23,-84,5,gold);star(9,-91,7,milk,5,t*.4f);}
    if(l.costume==28){box(-26,-90,51,9,ink);box(-24,-88,47,5,c);for(int j:{-1,1})disc(23*j,-73,7,13,0x55bef5,2);}
    if(l.costume==29){
        disc(0,-90,22,13,0x644338,2);box(-25,-90,50,9,c);
        for(int j:{-1,1}){disc(j*10,-90,9,8,ink);disc(j*10,-90,6,5,gold);}
    }
    if(l.costume==30){
        disc(0,-88,23,13,0x251739,2);star(-1,-93,8,milk,6);disc(1,-94,6,6,c,1);
    }
    if(l.costume==31){
        box(-24,-92,48,9,ink);
        for(int j:{-1,1}){disc(13*j,-88,9,8,c,2);line(13*j,-100,20*j,-109,4,c);disc(20*j,-110,4,4,milk);}
    }
    if(l.costume==32){
        poly(ink,{{-22,-83},{-9,-108},{9,-108},{23,-83}});
        for(int j:{-1,0,1})line(j*7,-105,16*j,-86,4,j?red:gold);
    }
    if(l.costume==33)for(int j=0;j<4;j++)oval(0,-87-j*5,28-j*5,2,c,204-j*30);
    if(l.costume==34){
        disc(1,-87,23,15,0xe7be78);disc(2,-86,33,5,0xf6d797);line(-19,-93,22,-93,5,0x6a4621);
    }
    if(l.costume==35){
        line(0,-87,0,-110,4,ink);disc(0,-111,5,5,red);
        for(int j:{-1,1}){box(26*j-5,-99,11,24,c);box(26*j-4,-90,9,3,milk);}
    }
    if(l.costume==36){
        disc(0,-88,21,15,0x764d34);line(-25,-84,26,-87,8,0x673521);line(-17,-91,18,-92,4,gold);
    }
    if(l.costume==37){
        disc(1,-88,23,15,milk);box(-24,-90,48,6,red);line(0,-99,0,-83,5,red);
    }
    if(l.costume==38){
        disc(-4,-88,25,14,c);box(-30,-87,56,4,ink);
        for(int j:{-1,0,1})line(j*10,-97,j*10+4,-89,4,ink);
    }
    if(l.costume==39)for(int n=0;n<12;n++){
        float a=t*3+n*tau/12;star(31*cos(a),-95+8*sin(a),4,n%2?c:gold,4,a);
    }
    if(l.costume==19)poly(milk,{{-21,-82},{-2,-105},{22,-82}});
    if(l.head){
        disc(1,-70,24,22,skin);oval(3,-83,9,3,0xffddb4,180);
        if(l.head==2)for(int j=0;j<5;j++)disc(-16+j*8,-89+abs(j-2)*2,9,8,hair,1);
        if(l.head==3)for(int j=0;j<4;j++)poly(hair,{{-19.f+j*7,-81},{-24.f+j*7,-100.f+j*2},{-7.f+j*7,-85}});
        if(l.head==5){disc(-8,-88,20,10,hair);disc(-13,-100,11,10,hair);line(-22,-94,-5,-92,3,c);}
        if(l.head==6)for(int j=-2;j<3;j++)disc(j*6,-94+abs(j)*4,6,13,hair,1);
        if(l.head==7){disc(-3,-90,23,11,hair);line(-12,-99,-6,-84,2,skin);oval(17,-84,7,6,hair);}
        if(l.head==4){disc(-8,-88,20,10,hair);disc(-24,-83,12,12,hair);disc(-32,-76,7,9,hair);}
    }
    if(l.costume==2){
        disc(-1,-86,22,10,0x77809b);box(-23,-86,45,5,gold);
        for(int d:{-1,1})poly(milk,{{d*14.f,-90},{d*33.f,-103},{d*24.f,-83}});
    }
    if(l.costume==4)for(int j=-1;j<=1;j++)poly(gold,{{j*11.f-7,-89},{j*14.f,-106},{j*11.f+7,-89}});
    if(l.costume==8){line(-23,-80,21,-84,6,0x49fffe);disc(-23,-82,6,7,0xb33ce8);}
    if(l.costume==9){disc(0,-88,21,10,red);star(0,-91,7,milk,5);}
    if(l.costume==10){disc(-2,-92,22,10,0x5577be);disc(-6,-102,6,6,milk);box(-24,-88,47,7,milk);}
    if(l.costume==11){oval(1,-100,24,5,0x7afaff);oval(1,-100,18,2,0x155796);}
    if(l.costume==12){
        poly(ink,{{-23,-79},{-28,-100},{0,-106},{24,-98},{24,-80},{-2,-89}});
        line(-24,-80,-4,-89,3,0x27fb62);line(-4,-89,24,-80,3,0x27fb62);
    }
    if(l.costume==5){disc(-3,-89,22,8,0xb481f5);disc(-25,-99,6,6,milk);}
}
void extras(int k,const Look& l,C c){
    if(l.beard){
        C hair=l.hair?hues[l.hair-1]:0x613a27;
        if(l.beard==4)poly(hair,{{0,-50},{12,-50},{7,-34}});
        if(l.beard==5)for(int d:{-1,1})for(int j=0;j<7;j++){
            float x=5+d*(7+sin(t*3+j)*2);disc(x,-51+j*5,5,5,j==5?gold:hair,1);
        }
        if(l.beard==2||l.beard==3){
            for(int j=-2;j<=2;j++){
                float bottom=-36+abs(j)*3+(l.beard==3?(19+sin(t*4+j)*2):0);
                line(j*8,-57,j*6,bottom,9,hair);
                line(j*8,-54,j*6,bottom,2,0xb79f8c);
            }
        }
        for(int j:{-1,1})line(7,-59,7+j*10,-55,5,hair);
    }
    int glasses=l.glasses?l.glasses-1:(k==12||k==17||k==21||k==24||k==29||k==31||k==34||k==41||k==43||k==46||k==65||k==75||k==79?1:k==16||k==26?2:k==20||k==23||k==28?3:0);
    if(l.glasses==5){
        disc(14,-70,10,10,gold,1);disc(14,-70,7,7,pale,1);oval(16,-69,3,4,ink);
        for(int j=0;j<7;j++)oval(23+sin(j*.8f)*2,-68+j*4,1,1,gold);
    }else if(glasses){
        for(int j:{0,1}){
            float x=-4+j*19;
            if(glasses==1){box(x-9,-76,18,14,ink,96);line(x-9,-76,x+9,-76,3,ink);line(x-9,-62,x+9,-62,2,ink);}
            else{disc(x,-68,10,7,glasses==2?ink:0x305b83);line(x-5,-70,x+3,-70,2,glasses==2?milk:c);}
        }
        line(-18,-73,25,-73,2,ink);
    }
}
#endif
}

namespace talent {
int temper(int k){
    constexpr int base[]={4,1,7,5,3,0,4,5,6,8,9,7,1,5,4,8,2,9,2,0,9,3,2,0,1,7,0,5,1,3,3,6,8,7,9,4,6,0,5,4,2,1,8,9,7,5,6,8,
        9,2,0,3,7,1,5,6,8,0,3,7,0,4,9,5,
    0,9,8,7,2,3,1,6,0,5,7,9,3,4,5,8,
    4,8,2,6,9,3,7,5,4,0,9,6,5,2,1,7,3,8,4,5};
    static_assert(std::size(base)==castSize);
    auto n=wardrobe::looks[k].personality;
    return n>=0&&n<10?n:base[k];
}
}
