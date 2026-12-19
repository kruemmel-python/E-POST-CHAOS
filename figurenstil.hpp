#pragma once
// Local coordinates are relative to the hand, hat or torso.
void profession(int k,float u,float v){
    C c=roles[k].color;
    switch(k){
    case 33:
        line(1,2,u*35,v*35,4,ink);line(1,2,u*35,v*35,2,pale);
        line(0,0,u*23,v*23,14,ink);line(0,0,u*23,v*23,10,milk);
        line(u*4,v*4,u*17,v*17,6,0x199fc7);
        line(-7*v,7*u,7*v,-7*u,4,ink);
        for(int j:{7,12,17})line(j*u,j*v,j*u+4*v,j*v-4*u,2,ink);
        disc(u*39,v*39+sin(t*5)*3,2,3,c);break;
    case 34:
        box(-8,-18,23,34,ink);box(-6,-16,19,30,0x515663);box(-4,-14,15,7,0xb7ffc1);
        for(int j=0;j<12;j++)box(-4+j%3*5,-4+j/3*4,4,3,j>9?red:milk);
        for(int j=0;j<4;j++)box(9-j*3,-13,1,5,ink);
        break;
    case 35:
        line(0,0,9,-14,12,ink);line(0,0,9,-14,8,0x323441);
        box(0,-24,24,17,ink);box(2,-22,19,12,gold);box(14,-20,9,7,red);
        for(int j:{-1,1})line(23,-17,41,-17+j*4,2,red);
        line(37,-25,37,-9,2,0xf8eb9d);break;
    case 36:
        line(0,9,3,-34,5,ink);disc(3,-34,4,4,gold);
        for(int j=0;j<9;j++){
            float y=-32+2*sin(t*9-j*.68f);
            box(2+j*4,y,4.2f,20,c);box(2+j*4,y+2,4,3,milk);
        }
        star(18,-21,8,gold,5,t);break;
    case 37:
        for(int j=0;j<4;j++){
            float a=j*tau/4+t*4,dx=18*cos(a),dy=18*sin(a);
            line(0,0,dx,dy,8,ink);line(0,0,dx,dy,4,pale);disc(dx,dy,5,5,milk,2);oval(dx,dy,2,2,ink);
        }
        disc(0,0,5,5,gold);break;
    case 38:
        for(int j=0;j<18;j++){
            float a=j*tau/36;
            line(15*cos(a),-6-15*sin(a),15*cos(a+.2f),-6-15*sin(a+.2f),5,ink);
        }
        for(int d:{-1,1})disc(14*d,-4,5,9,c,2);
        line(14,-3,6,9,3,ink);disc(6,9,4,3,gold);break;
    case 39:
        line(-4,6,32*u,32*v,6,ink);line(0,0,30*u,30*v,4,pale);
        line(0,0,u*16,v*16,12,ink);line(0,0,u*15,v*15,8,red);
        disc(u*31,v*31,4,3,0xffbd36);
        star(32*u,32*v,5+2*sin(t*13),gold,5,t);break;
    case 40:
        line(0,0,18*u,18*v,14,ink);line(0,0,18*u,18*v,10,0x655f80);
        disc(19*u,19*v,10,9,ink);disc(20*u,20*v,8,7,gold);
        for(int n=-1;n<=1;n++)line(20*u,20*v,44*u+n*12*v,44*v-n*12*u,3,0xfff9ad);
        break;
    case 41:
        box(-7,-17,27,34,ink);box(-5,-15,23,29,0x75132f);box(-3,10,22,4,milk);
        line(0,-14,0,8,2,gold);line(5,-9,15,-9,2,gold);line(10,-10,10,5,2,gold);
        for(int j:{-1,1})disc(10+j*5,-4,4,2,gold);
        break;
    case 42:
        box(-10,-17,33,27,ink);box(-8,-15,29,21,0x30374c);
        for(int j=0;j<5;j++)disc(-4+5*j,-11,2,2,j%2?red:0x50e8da);
        line(-5,3,16,-7,3,0x79eaff);line(5,2,26,-18,4,ink);line(5,1,25,-17,2,milk);break;
    case 43:
        box(-10,-16,32,31,ink);box(-8,-14,28,27,milk);box(-8,-14,28,6,0x368543);
        for(int j=0;j<12;j++)box(-7+j%3*9,-7+j/3*5,8,4,j==8?red:0x7be6ab);
        break;
    case 44:
        line(-8,11,15,-5,15,ink);line(-8,11,15,-5,10,red);
        box(9,-15,12,16,ink);box(11,-13,9,12,pale);
        for(int n=0;n<3;n++)disc(23+6*n,-10-n*2+sin(t*9+n)*3,4,3,0x67deff,1);
        break;
    case 45:
        for(int d=-1;d<=1;d++){
            box(d*8-7,-15+abs(d)*5,16,24,ink);box(d*8-5,-13+abs(d)*5,12,20,d?milk:c);
        }
        star(0,-6,6,gold,5,t);break;
    case 46:
        box(-3,-16,15,12,ink);box(0,-13,9,6,gold);box(-12,-9,34,24,ink);
        box(-10,-7,30,19,0x8c4c30);box(-10,-7,30,6,0xc17b4b);box(2,-5,6,7,gold);break;
    case 47:
        box(-13,-17,34,29,ink);box(-11,-15,30,25,milk);box(-11,-15,30,6,0xa544df);
        disc(4,0,8,8,red);for(int d:{-1,1})line(4+4*d,-4,4-4*d,4,3,milk);
        box(14,4,10,3,0x44f599);break;
    }
}
void uniform(int k,C c){
    int group=k-33;
    if(k==33||k==39||k==44){
        box(-13,-45,27,18,k==33?milk:ink);
        box(-12,-40,26,4,k==33?red:gold);box(-1,-45,5,15,k==33?red:gold);
    }else if(k==35||k==37||k==40){
        for(int d:{-1,1})line(d*8,-30,d*12,-46,5,gold);
        box(-14,-38,29,4,milk);
    }else if(k==47){
        for(int j=0;j<5;j++)box(-14+j*6,-42,4,6+(j*4+int(t*8))%10,j%2?milk:c);
    }else{
        poly(milk,{{-13,-47},{10,-47},{2,-30}});
        poly(group%2?0x2d325e:red,{{-3,-47},{4,-47},{7,-32},{2,-29}});
        if(group%3==0)disc(-8,-34,4,4,c,1);
    }
}
void headgear(int k,C hair,C skin,C c){
    float drift=sin(t*5+k)*2.1f;
    switch(k){
    case 33:
        disc(0,-87,23,10,milk);box(-23,-88,46,6,pale);
        line(3,-96,3,-83,5,red);line(-3,-90,10,-90,5,red);
        disc(-20,-66,5,8,ink);line(-19,-62,-13,-50,3,ink);disc(-13,-50,5,5,pale);break;
    case 34:
        for(int j=0;j<5;j++)disc(-20+j*9,-86,9,10,hair);
        disc(-15,-97,11,11,hair);box(-20,-92,12,4,gold);disc(-21,-58,4,4,milk);break;
    case 35:
        oval(0,-88,23,10,c);box(-23,-88,53,6,ink);box(-20,-87,48,3,gold);
        for(int j=-1;j<2;j++)line(2+j*7,-58,5+j*7,-49+drift,6,hair);
        break;
    case 36:case 38:case 45:
        for(int j=0;j<6;j++)disc(-23+drift*j*.5f,-85+6*j,9,10,hair);
        oval(0,-87,23,9,hair);
        if(k==36){star(14,-89,9,milk,5);disc(-21,-57,5,6,gold);}
        if(k==38){
            box(-23,-87,46,5,c);disc(-22,-70,8,10,ink);disc(-22,-70,5,7,c);
            line(-22,-64,-8,-57,4,ink);disc(-8,-57,4,3,gold);
        }
        if(k==45){disc(-8,-97,13,9,hair);box(-15,-93,17,4,red);disc(-20,-57,4,4,milk);}
        break;
    case 37:
        disc(-1,-88,24,12,ink);box(-25,-88,52,5,c);
        oval(3,-56,16,6,hair);oval(3,-56,10,2,milk);star(-1,-92,7,gold,6);break;
    case 39:
        for(int n=0;n<6;n++)poly(hair,{{n*7.f-22,-81},{n*8.f-24,-103.f+abs(n-3)*3},{n*7.f-14,-83}});
        box(-23,-84,44,4,c);disc(0,-86,5,6,ink);disc(12,-86,5,6,ink);break;
    case 40:
        disc(0,-88,24,13,0x303554);box(-23,-86,47,5,ink);star(4,-92,7,gold,5);
        for(int j=-1;j<2;j++)line(5,-60,5+11*j,-55+drift,5,hair);
        break;
    case 41:
        for(int j=0;j<7;j++)disc(-21+j*6,-87-abs(j-4)*.7f,7,7,hair);
        line(-18,-92,-3,-88,3,milk);disc(-22,-62,4,6,gold);break;
    case 42:
        for(int j=0;j<4;j++)disc(-14+j*8,-92+j*1.7f,10,9,c,1);
        oval(-9,-87,18,6,hair);box(-18,-86,35,5,ink);break;
    case 43:
        oval(-8,-85,17,10,hair);oval(12,-86,13,11,hair);
        for(int n=0;n<4;n++){disc(21,-84+n*6,7,8,hair);}line(11,-93,20,-89,2,milk);
        break;
    case 44:
        disc(-2,-88,24,17,red);box(-29,-88,57,7,ink);box(-25,-87,51,4,gold);
        line(0,-102,0,-88,5,gold);disc(1,-93,6,6,milk);break;
    case 46:
        disc(0,-87,22,11,hair);oval(3,-88,17,8,skin);
        line(-13,-92,13,-91,3,hair);line(-15,-89,12,-88,2,pale);break;
    case 47:
        for(int d:{-1,1}){
            line(d*13,-83,d*21,-102+drift,5,ink);disc(d*21,-102+drift,5,5,c);
            disc(d*22,-67,6,11,0x7138a2);
        }
        for(int n=0;n<4;n++)box(-20+n*10,-91-(n%2)*6,11,11,0x9647c5);
        box(-20,-84,44,5,0xff5395);break;
    }
}
