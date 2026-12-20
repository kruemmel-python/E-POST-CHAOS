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
    case 48:
        line(-3,6,27*u,27*v,6,ink);line(0,0,27*u,27*v,3,gold);
        poly(c,{{u*34,v*34},{u*22-9*v,v*22+9*u},{u*17,v*17},{u*22+9*v,v*22-9*u}});
        for(int d:{-1,1})box(27*u+v*d*10-2,27*v-u*d*10-2,5,5,milk);
        break;
    case 49:
        poly(ink,{{-12,-19},{5,-24},{21,-19},{19,3},{5,14},{-10,3}});
        poly(c,{{-9,-17},{5,-20},{18,-17},{16,2},{5,10},{-7,1}});
        disc(5,-9,6,8,gold,2);box(-2,-9,15,12,ink);disc(5,-5,2,2,milk,1);break;
    case 50:
        disc(3,-9,15,15,pale);disc(3,-9,11,11,ink);
        for(int n=0;n<6;n++){
            float a=t*7+n*tau/6;line(3,-9,3+9*cos(a),-9+9*sin(a),3,c);
        }
        disc(3,-9,4,4,milk);line(4,4,20,4,8,pale);box(17,-2,6,12,ink);break;
    case 51:
        line(0,8,2,-30,6,ink);for(int j=-1;j<2;j++)disc(4+j*9,-24-5*(j==0)+sin(t*4)*2,10,9,milk,2);
        poly(gold,{{0,-18},{10,-18},{4,-8},{10,-8},{0,5},{3,-6},{-3,-6}});break;
    case 52:
        box(-13,-18,34,26,ink);box(-11,-15,30,20,0x50687c);
        for(int j:{-4,12}){disc(j,-7,7,7,milk,1);disc(j,-7,3,3,ink,1);line(j,-7,j+5*sin(t*4),-7+5*cos(t*4),2,c);}
        line(-4,1,13,1,3,gold);break;
    case 53:
        line(-7,1,32*u,32*v,7,ink);line(-7,1,32*u,32*v,4,pale);
        for(int j:{7,21}){line(j*u,j*v,j*u-14*v,j*v+14*u,4,c);line(j*u,j*v,j*u+7*v,j*v-7*u,4,ink);}
        break;
    case 54:
        box(-11,-17,30,22,ink);box(-9,-15,26,17,c);box(-7,-12,22,5,ink);
        poly(milk,{{-5,-10},{13,-10},{19,10},{1,10}});for(int j=0;j<3;j++)line(2+j,-6+j*4,11+j,-6+j*4,2,ink);break;
    case 55:
        for(int d:{-1,1}){
            disc(0,d*7,6,6,c,2);oval(0,d*7,3,3,ink);
            line(6,-d*3,26,d*(6+3*sin(t*8)),4,milk);
        }
        disc(10,0,3,3,gold,1);break;
    case 56:
        for(int n:{0,1}){
            float a=n*7+sin(t*4)*3;box(a-12,a-23,24,24,ink);box(a-10,a-21,20,20,n?c:milk);
            line(a-9,a-20,a+9,a-3,3,n?milk:c);
        }
        break;
    case 57:
        line(-8,0,u*25,v*25,12,ink);line(-5,0,u*24,v*24,7,c);disc(u*25,v*25,5,5,milk,1);
        line(u*26,v*26,u*42,v*42,2,red);star(u*42,v*42,5,gold,4,t*3);break;
    case 58:
        for(int j:{-8,5,16})line(j,-6,j,-29+(j==5?-5:0),4,ink);
        box(-12,-10,34,19,ink);box(-10,-8,30,10,0x33527e);
        for(int j=0;j<5;j++)oval(-6+5*j,-2,1.7f,1.7f,(int(t*4)+j)%3?gold:0x42dbb4);
        break;
    case 59:
        for(int d:{-1,1})disc(5+d*10,-19,7,5,c);
        disc(5,-6,15,15,milk);line(5,-6,5,-16,3,ink);line(5,-6,5+8*cos(t*4),-6+8*sin(t*4),2,red);break;
    case 60:
        box(-5,-28,19,15,milk);box(-13,-17,34,20,ink);box(-11,-14,30,13,c);line(-8,-9,16,-9,4,ink);
        for(int j=0;j<7;j++)line(-8+j*4,1,-7+j*4+sin(t*5+j)*3,8+(j%3)*3,2,pale);
        break;
    case 61:
        line(0,3,0,-13,10,ink);line(0,3,0,-13,6,red);
        for(int d:{-1,1}){line(0,-12,d*9,-19,5,gold);line(d*9,-19,d*5,-29,5,ink);}
        star(0,-25,6,milk,4,t*7);break;
    case 62:
        disc(15,-7,8,8,0xfc7041,1);box(-10,-18,24,27,ink);box(-8,-16,20,21,milk);
        line(-4,-6,8,-6,3,red);for(int j:{0,1})line(-3+j*8,-18,sin(t*4)*4+j*8,-33,3,pale);
        break;
    case 64:
        line(-2,5,-12,-29,7,ink);line(-3,4,-12,-28,3,gold);
        line(-21,-29,-3,-29,6,ink);line(-21,-29,-3,-29,2,c);
        for(int j:{0,1}){line(0,5+j*7,33,1+j*7,6,ink);line(0,5+j*7,33,1+j*7,3,c);disc(22,4+j*7,4,4,ink);}
        break;
    case 65:
        box(-11,-28,24,39,ink);box(-9,-26,20,35,milk);box(-7,-23,16,6,c);
        for(int j=0;j<4;j++)box(-6,-14+j*4,11+j%2*4,2,ink);
        disc(5,5,8,7,gold,2);line(2,5,8,5,2,ink);break;
    case 66:
        for(int j=0;j<4;j++)disc(j*3,-10-j*3,13,13,j%2?c:ink,3);
        line(13,-20,31,-13,4,c);box(28,-18,11,8,pale);box(32,-19,8,3,gold);break;
    case 67:
        box(-11,-18,22,32,ink);box(-8,-16,16,28,red);box(-8,-7,16,10,milk);
        line(0,-17,0,-28,6,ink);line(0,-28,24,-33,6,ink);
        poly(c,{{18,-35},{18,-28},{36,-26},{32,-43}});disc(-6,-23,5,5,gold,1);
        break;
    case 68:
        disc(-3,-8,14,14,gold,3);disc(-3,-8,9,9,ink);
        for(int j:{-1,1}){line(2,-13,17+j*6,-37,6,gold);line(17+j*6,-37,22+j*6,-34,5,gold);}
        break;
    case 69:
        line(0,8,7,-24,12,ink);box(1,-29,28,19,ink);box(3,-27,24,12,c);
        box(21,-26,9,10,red);line(29,-21,56,-23+sin(t*12)*7,2,red);break;
    case 70:
        line(-5*u,-5*v,u*37,v*37,13,ink);line(0,0,u*27,v*27,9,c);
        line(u*12,v*12,u*23,v*23,8,milk);line(u*36,v*36,u*44,v*44,6,ink);break;
    case 71:
        box(-12,-27,31,40,ink);box(-10,-25,27,36,red);box(-8,-23,21,30,milk);
        box(-6,-20,17,4,ink);line(4,-13,4,-4,4,red);disc(4,1,2,2,red);break;
    case 72:
        box(-10,-23,26,34,ink);box(-8,-21,22,30,gold);
        for(int j=0;j<4;j++)for(int n=0;n<3;n++)disc(-3+n*6,-16+j*6,2,2,n+j==3?red:ink);
        break;
    case 73:
        disc(0,-17,12,11,red,2);box(-5,-11,11,16,ink);box(-18,1,37,11,ink);box(-15,3,31,4,c);break;
    case 74:
        line(1,2,1,-29,6,ink);disc(1,-30,18,18,c,2);disc(6,-33,14,14,ink);
        star(10,-32,7,gold,5,t*.6f);break;
    case 75:
        box(-16,-28,34,39,ink);box(-14,-26,30,35,milk);box(-14,-26,30,8,c);
        for(int j=0;j<4;j++)line(-11+j*8,-18,-11+j*8,6,1,ink);
        for(int j=0;j<4;j++)line(-11,-18+j*8,13,-18+j*8,1,ink);
        box(-3,-10,8,8,0x33b96b);break;
    case 76:
        disc(0,-15,14,14,pale,2);disc(0,-15,7,7,ink);box(10,-15,6,27,milk);box(-13,-3,25,11,ink);
        for(int j=0;j<4;j++)line(14,11,20+j*4,10+sin(t*7+j)*5,3,milk);
        break;
    case 77:
        box(-12,-17,28,21,ink);box(-10,-15,24,16,c);line(0,0,23,4,6,pale);
        for(int j:{0,1,2}){line(-9-j*4,-22-j*5,6,-24-j*5,2,c);disc(13,-24-j*5,2,2,milk);}
        break;
    case 78:
        line(0,9,1,-16,9,ink);poly(milk,{{-5,-21},{27,-34},{27,0},{-5,-9}});
        box(21,-34,7,36,red);box(-10,-22,13,15,c);break;
    case 79:
        box(-6,-36,12,22,pale);box(-4,-32,8,17,c);disc(0,-9,16,16,c,2);
        for(int j=0;j<5;j++)box(j*6-13,-15+sin(t*5+j)*5,5,5,j%2?ink:milk);
        box(-9,-36,18,4,ink);break;
    case 80:
        line(0,0,18*u,18*v,9,ink);line(0,0,18*u,18*v,4,gold);
        disc(u*29,v*29,13,13,0x68cfea,3);oval(u*29-4,v*29-5,4,2,milk);break;
    case 81:
        disc(3,-12,16,16,gold,2);disc(3,-12,12,12,milk,1);
        line(3,-12,3+9*sin(t*4),-12-9*cos(t*4),2,red);line(3,-12,-4,-10,3,ink);
        for(int d:{-1,1})disc(3+d*12,-27,6,4,red,2);
        break;
    case 82:
        disc(0,-14,16,16,milk,2);disc(0,-14,8,8,0x70462c,2);
        box(10,-16,9,28,milk);line(13,-15,14,1,3,red);
        line(14,1,9,-4,3,red);line(14,1,18,-4,3,red);break;
    case 83:
        disc(8,-16,18,18,gold,3);disc(8,-16,12,12,0xdb7e28,1);disc(8,-16,5,5,gold,1);
        line(-5,5,15,-18,4,ink);disc(15,-18,6,6,red,1);break;
    case 84:
        box(-8,-16,16,9,ink);box(-5,-14,10,7,milk);box(-18,-10,36,23,ink);
        box(-16,-8,32,19,red);box(-16,-3,32,4,ink);box(-4,-5,8,9,gold);break;
    case 85:
        for(int n=0;n<3;n++){
            box(-13,-28+n*11,29,12,ink);box(-11,-26+n*11,25,8,0x546783);
            disc(-7,-22+n*11,2,2,sin(t*6+n)>0?gold:0x61ffa3,1);
        }
        box(-1,-18,20,12,milk);for(int d:{-1,1})line(9,-10,9+d*10,-18,2,c);
        break;
    case 86:
        line(1,7,5,-14,10,ink);poly(red,{{-5,-19},{29,-34},{29,0},{-5,-9}});
        line(26,-32,26,-2,6,gold);for(int d:{-1,0,1})line(33,-17+7*d,41,-17+11*d,3,c);
        break;
    case 87:
        box(-10,-5,21,9,ink);line(0,0,4,-18,6,pale);disc(4,-20,17,11,ink,2);
        disc(7,-20,9,9,0x506ef4);disc(8,-21,5,5,ink);oval(10,-23,2,2,milk);
        disc(-7,-20,2,2,red);break;
    case 88:
        line(-5*u,-5*v,32*u,32*v,7,ink);line(0,0,31*u,31*v,4,pale);
        disc(35*u,35*v,12,10,pale,2);oval(35*u,35*v-3,10,4,0xba5128);
        oval(35*u-2,35*v-4,4,2,gold);break;
    case 89:
        for(int n=0;n<3;n++){
            float y=3-12*n,x=-11+sin(t*3)*n*3;
            box(x,y,25,13,ink);box(x+2,y+2,21,9,0xb46a32);box(x+10,y+2,5,9,gold);
        }
        break;
    case 90:
        disc(0,-17,11,13,pale,2);disc(0,-17,6,9,ink);
        box(-15,-16,30,24,ink);box(-13,-14,26,20,gold);disc(0,-7,4,4,ink);box(-2,-7,4,10,ink);break;
    case 91:
        line(0,0,35*u,35*v,11,ink);line(0,0,35*u,35*v,8,milk);
        line(0,0,(25+7*sin(t*6))*u,(25+7*sin(t*6))*v,3,red);disc(0,0,7,7,red);
        for(int n=0;n<4;n++)line(5,1,7+n*5,4+n*4,2,pale);
        break;
    case 92:
        line(-5,5,12,-27,10,ink);line(-5,5,12,-27,6,red);
        for(int n=0;n<2;n++)disc(-2+n*17,6-n*32,10,8,red,2);
        for(int n=0;n<6;n++)disc(-6-n*4,10+sin(t*3+n)*3,3,3,ink,1);
        break;
    case 93:
        line(0,6,0,-29,6,ink);box(-18,-33,41,20,ink);box(-16,-31,37,16,gold);
        line(-10,-23,14,-23,4,ink);for(int d:{-1,1})line(14,-23,7,-23+6*d,3,ink);
        break;
    case 94:
        box(-13,-31,26,39,ink);box(-11,-28,22,33,c);disc(0,-17,9,9,milk,1);
        line(0,-17,1,-23,2,ink);line(0,-17,6,-13,2,ink);box(-9,-5,18,4,ink);
        box(-7,-3,14,13+4*sin(t*4),milk);break;
    case 95:
        box(-14,-28,32,37,ink);box(-11,-25,26,31,0xb17548);
        for(int n=0;n<4;n++){
            line(-11,-21+n*7,15,-21+n*7,2,milk);
            for(int j=0;j<3;j++)disc(-6+j*6+4*sin(n+t*3),-21+n*7,3,3,n%2?red:gold,1);
        }
        break;
    case 96:
        box(-14,-19,34,22,ink);box(-12,-17,30,18,pale);disc(12,-8,10,10,0x6399d9,3);
        disc(15,-10,4,4,milk);for(int j=0;j<4;j++)box(-10+3*j,-13,2,9,ink);
        break;
    case 97:
        line(0,8,2,-44,5,ink);
        for(int n=0;n<11;n++){
            float y=-42+3*sin(t*6+n*.49f);box(3+n*3,y,4,21,red);box(3+n*3,y+10,4,4,milk);
        }
        break;
    case 98:
        line(0,6,2,-42,5,ink);disc(2,-28,24,12,gold,2);
        for(int n:{-1,0,1})disc(2+16*n,-22,8,6,n?red:milk,1);
        line(2,-39,-9,-24,2,milk);line(2,-39,13,-24,2,milk);break;
    case 99:
        disc(3,-12,17,17,ink,3);disc(3,-12,13,13,c,1);disc(3,-12,9,9,ink,1);
        box(-1,-28,8,14,ink);line(3,-29,3,-12,4,milk);break;
    case 63:
        line(-2,10,5,-39,6,ink);box(-15,-41,45,24,ink);box(-12,-38,39,18,milk);
        for(int j=-1;j<2;j++)line(j*10+8,-35,j*10+5,-23,5,red);
        break;
    }
}
void uniform(int k,C c){
    int group=k-33;
    if(k>=48){
        // Sleeves and lanyards sway independently of the face and tool.
        float flutter=sin(t*5+.41f*k)*3;
        if(k==48||k==53||k==55||k==58||k==63||k==81||k==85||k==90||k==94||k==96){
            poly(milk,{{-13,-47},{12,-47},{2,-30}});
            poly(k==63?red:ink,{{-3,-45},{5,-46},{4+flutter,-27},{flutter,-24}});
        }else if(k==49||k==50||k==52||k==60||k==61||k==84||k==89||k==93||k==99){
            box(-14,-43,28,16,ink);box(-13,-39,26,3,c);box(-13,-31,26,2,milk);
            for(int d:{-1,1})line(10*d,-46,6*d,-26,4,k==50||k==61?gold:pale);
        }else{
            for(int d:{-1,1})line(10*d,-47,flutter,-33,3,milk);
            box(flutter-6,-37,13,10,ink);box(flutter-4,-35,9,5,c);
        }
        return;
    }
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
    case 48:
        disc(-5,-90,26,11,0x322954);line(-21,-85,22,-90,5,c);disc(-11,-101,3,3,gold);break;
    case 49:
        for(int j=-2;j<=2;j++)disc(j*10,-86-3*(2-abs(j)),9,9,hair);
        box(-24,-83,46,5,ink);disc(-19,-72,8,11,c);line(-20,-70,-7,-57,3,ink);break;
    case 50:
        disc(-3,-90,23,11,c);box(-25,-89,57,6,ink);box(15,-89,20,4,gold);
        for(int j=-2;j<3;j++)line(4+j*7,-57,6+j*6,-46+drift+abs(j)*2,5,hair);
        break;
    case 51:
        for(int j=-2;j<=2;j++)disc(j*10,-88-(2-abs(j))*5+drift,10,11,hair,2);
        for(int d:{-1,1})disc(d*21,-59+drift,5,6,c);
        break;
    case 52:
        oval(0,-85,15,9,skin);for(int d:{-1,1})disc(d*20,-78+drift,7,11,hair,1);
        oval(8,-59,13,3,hair);break;
    case 53:
        disc(-11,-98,11,10,hair);line(-19,-91,12,-82,4,c);oval(7,-87,17,7,hair);break;
    case 54:
        for(int j=0;j<5;j++)poly(hair,{{-20.f+8*j,-82},{-14.f+8*j+drift,-100.f+j*2},{-7.f+8*j,-83}});
        disc(21,-73,6,9,ink);line(22,-71,25,-61,3,c);disc(23,-59,4,4,ink,1);break;
    case 55:
        for(int j:{0,1,2})disc(-21-j*3+drift,-84+j*12,9,10,hair,1);
        poly(hair,{{-19,-92},{18,-88},{16,-76}});disc(-13,-90,4,4,gold,1);break;
    case 56:
        oval(1,-87,23,12,hair);box(-25,-81,51,13,ink);box(-23,-80,47,10,c);line(-17,-78,2,-78,3,milk);break;
    case 57:
        for(int j=0;j<4;j++)disc(-7+j*6,-90+drift,10,10,hair,1);
        disc(-20,-73,6,10,ink);line(-19,-76,24,-80,3,red);break;
    case 58:
        disc(-3,-89,23,10,ink);box(-25,-89,47,6,c);
        for(int d:{-1,1}){line(d*14,-89,d*18+drift,-103,3,ink);disc(d*18+drift,-103,4,4,gold,1);}
        break;
    case 59:
        oval(-5,-87,21,10,hair);disc(-16,-99+drift,9,9,hair);box(-19,-94,32,5,c);star(-14,-89,6,milk,5,t);break;
    case 60:
        for(int j=-2;j<3;j++){line(j*9,-83,7+j*9+drift,-97+abs(j)*3,8,hair);line(4+j*7,-58,7+j*6,-49+abs(j),4,hair);}
        break;
    case 61:
        disc(-1,-87,25,15,gold);box(-26,-88,54,6,ink);box(-24,-87,51,3,c);
        line(0,-102,0,-90,4,milk);for(int d:{-1,1})oval(5+d*6,-60+drift*.5f,8,3,hair);
        break;
    case 62:
        for(int d:{-1,1}){disc(16*d,-89,12,10,hair);disc(24*d+drift,-82,10,11,hair);disc(21*d,-86,4,4,c);}
        line(-17,-86,14,-81,6,hair);break;
    case 80:case 87:case 96:
        for(int d:{-1,1})disc(d*20,-79,6,13,hair,2);
        if(k==80){line(-23,-75,7,-73,3,ink);disc(13,-71,9,9,pale,2);oval(15,-70,3,4,ink);}
        if(k==87){disc(-21,-71,9,12,ink);line(-21,-66,-8,-57,3,c);disc(-7,-57,5,4,c);}
        if(k==96){line(9,-91,-20,-87,5,hair);oval(7,-58,11,3,hair);}
        break;
    case 81:case 90:case 95:case 97:
        for(int j=-2;j<=2;j++)disc(j*9,-88+abs(j)*3,9,10,hair);
        disc(-17,-95,11,11,hair,2);box(-24,-95,14,4,c);
        if(k==81)disc(-21,-61,4,6,gold);
        if(k==90){disc(-25,-80,10,14,hair);box(-31,-85,12,5,gold);}
        if(k==95)line(3,-86,23,-100,4,gold);
        if(k==97)line(-23,-91,21,-85,6,red);
        break;
    case 82:case 84:case 89:case 93:
        disc(-1,-86,23,14,k==93?gold:c,2);box(-25,-88,54,8,ink);box(-23,-86,49,4,milk);
        if(k==82){box(-12,-98,21,10,milk);line(-7,-94,4,-94,3,red);}
        if(k==84){disc(4,-96,8,8,gold,2);oval(7,-97,3,3,milk);}
        if(k==89)for(int j=-2;j<=2;j++)oval(5+j*5,-57,5,4+abs(j),hair);
        if(k==93)for(int d:{-1,1})line(9*d,-99,9*d,-87,4,red);
        break;
    case 83:case 86:case 92:case 98:
        disc(-19,-76,11,18,hair);disc(-27+drift,-66,10,12,hair);disc(0,-88,22,10,hair);
        if(k==83){disc(-9,-91,7,7,milk);disc(-9,-91,3,3,red);}
        if(k==86){disc(0,-94,23,11,red);star(4,-97,7,gold,5);}
        if(k==92){disc(-20,-73,8,12,ink);line(-20,-66,-3,-56,3,c);disc(-3,-56,4,4,ink);}
        if(k==98){disc(-1,-88,32,7,gold);disc(-4,-97,17,8,gold);line(-21,-93,13,-93,4,red);}
        break;
    case 88:
        for(int n=-1;n<=1;n++)disc(13*n,-97+abs(n)*4,13,12,milk,1);
        box(-21,-95,43,12,milk);box(-21,-87,43,4,red);break;
    case 85:case 91:case 94:case 99:
        for(int j=-2;j<=2;j++)poly(hair,{{-7.f+j*9,-83},{j*10.f+drift,-102.f+abs(j)*6},{7.f+j*9,-83}});
        if(k==85){box(-13,-93,23,9,milk);line(-13,-93,0,-86,2,c);line(0,-86,10,-93,2,c);}
        if(k==91){box(-23,-89,46,6,milk);box(-9,-92,16,12,pale);}
        if(k==94)for(int d:{-1,1})oval(5+d*7,-58,11,4,hair);
        if(k==99)for(int d:{-1,1}){disc(d*22,-75,7,11,ink,2);disc(d*23,-75,5,5,c,1);}
        break;
    case 64:case 67:case 76:
        disc(-1,-86,23,14,k==67?red:c,2);box(-27,-88,54,8,ink);box(-25,-86,49,4,gold);
        if(k==64)oval(6,-56,12,4,hair);
        if(k==67){line(0,-96,0,-86,4,milk);line(-5,-91,5,-91,4,milk);}
        if(k==76)box(-12,-100,24,9,milk);
        break;
    case 65:case 69:case 71:case 78:
        for(int j=-2;j<3;j++)disc(j*8,-88+abs(j)*3,8,9,hair);
        for(int j:{-1,1}){oval(20*j,-70,5,14+(k%4)*3,hair);disc(21*j,-57,3,4,gold);}
        if(k==65)disc(-15,-95,11,10,hair,1);
        if(k==69)box(-20,-88,41,5,c);
        if(k==71)line(3,-95,13,-84,4,c);
        if(k==78)disc(0,-91,21,9,red,2);
        break;
    case 66:case 79:
        for(int j=-2;j<=2;j++)poly(k==66?hair:c,{{-7.f+j*9,-83},{j*10.f+drift,-109.f+abs(j)*5},{7.f+j*9,-83}});
        for(int d:{-1,1})disc(21*d,-71,6,10,k==66?c:gold,2);
        break;
    case 68:case 73:
        oval(1,-87,23,12,hair);box(-22,-88,46,5,k==68?c:ink);
        for(int d:{-1,1})oval(6+d*9,-59,11,4,hair);
        if(k==73){line(-4,-94,3,-86,3,milk);line(5,-95,12,-86,3,milk);}
        break;
    case 70:case 75:
        for(int j=0;j<5;j++)line(j*7-18,-83,j*7-5,-94,6,hair);
        if(k==70)box(-14,-73,39,9,ink);
        else box(-12,-92,25,4,c);
        break;
    case 72:
        disc(1,-88,22,11,c,1);box(-27,-87,52,7,ink);star(4,-88,5,red,5);break;
    case 74:case 77:
        disc(-19,-76,11,18,hair);disc(-27+drift,-66,10,12,hair);disc(0,-88,22,10,hair);
        if(k==74){disc(-8,-92,7,7,gold);disc(-5,-94,6,6,hair);}
        else {line(-22,-79,-11,-57,3,c);disc(-9,-57,5,4,c);}
        break;
    case 63:
        disc(0,-89,24,12,red);box(-24,-89,48,7,milk);star(1,-90,6,gold,5,t*.2f);
        for(int d:{-1,1})oval(6+d*7,-59,9,3.8,hair);
        break;
    }
}
