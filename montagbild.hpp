#pragma once
void mondayScene(int id){
    C c=accents[id];float z=display::activeFX(display::Parallax)?t:0;
    if(id==57||id==67||id==77||id==78)skyline(id==78);
    if(id==56||id==57){
        for(int j=0;j<7;j++){
            float x=82+j*186,dy=125*sin(z+j*2);
            if(id==56){
                box(x-51,0,102,528,ink);box(x-42,0,85,512,0x405978);
                for(int i=0;i<5;i++)box(x-59,i*115,118,21,c);
                envelope(x,511-fmod(598*j+z*187,546.f),68);
            }else{
                for(int i:{-61,61})box(x+i,47,5,540,ink);
                box(x-77,371+dy,154,22,c);parcel(x,329+dy,85);
            }
        }
    }else if(id==58||id==66||id==70){
        C team[]={0x53a1ba,0xca6856};
        for(int i:{-1,1}){
            float x=640+i*371;
            box(x-213,103,426,228,ink);box(x-204,112,408,210,team[i>0]);
            if(id==70){
                box(x-17,140,34,152,milk);box(x-76,199,152,34,milk);
            }else{
                label(id==66?(i>0?"BEWERBUNG":"LEBENSLAUF"):i>0?"LEITUNG":"BETRIEBSRAT",x,165,23,milk);
                for(int j=0;j<5;j++)box(x-135,218+18*j,240+41*sin(j*4+z),9,milk);
            }
            for(int j=-1;j<=1;j++){
                float xx=x+j*137;
                box(xx-33,388,66,103,ink);box(xx-49,470,98,17,c);
                if(id!=70)actor((j+2)*4+(i>0),xx,477,.78f,-i,0,0,0);
            }
            if(id!=70)box(x-223,425,441,106,0x5d4034);
        }
        disc(640,231,74,74,milk);disc(640,231,71,71,ink,8);
        line(640,231,640+52*sin(z),231-52*cos(z),6,ink);line(640,231,608,223,7,ink);
    }else if(id==59||id==61||id==64){
        for(int j=0;j<4;j++){
            float x=155+j*323,y=310;
            box(x-142,y-169,284,388,ink);box(x-134,y-162,268,377,id==59?0x9e563a:0x426580);
            for(int i=0;i<6;i++)box(x-112+i*40,177,28,12,i==int(z*2+j)%6?gold:c);
            if(id==64){
                box(x-83,218,166,224,ink);box(x-76,247,152,188,c);
                for(int i=0;i<12;i++)disc(x+49*sin(i*7+z),422-fmod(42*z+i*31,157.f),9,9,milk,2);
            }else{
                disc(x,y+28,114,114,c);disc(x,y+28,102,102,ink);
                for(int i=0;i<6;i++){
                    float a=i*tau/6+z*(id==59?.7f:3.f);
                    float dx=x+70*cos(a),dy=y+28+70*sin(a);
                    if(id==59){oval(dx,dy,14,22,0xc78558);line(dx,dy-15,dx,dy+15,3,ink);}
                    else box(dx-11,dy-19,22,38,i%2?milk:c);
                }
            }
        }
    }else if(id==60||id==63||id==69||id==71||id==79){
        for(int j=0;j<5;j++){
            float x=128+j*256,y=304+22*sin(z+j);int dir=j<2?1:-1;
            box(x-116,y-147,232,288,ink);box(x-108,y-139,216,253,c,93);
            if(id==63||id==71){
                for(int i=0;i<12;i++){
                    float dx=x-96+16*i,h=21+122*(.5f+.5f*cos(z*2+i+j));
                    if(id==63)box(dx,y+45-h,10,h,c);
                    else box(x-89,y-105+i*17,45+h,6,i%3?red:c);
                }
                label(id==71?"NULL":"CPU "+to_string(j+1),x,y+80,21,milk);
            }else{
                bool ralf=id==79||id==69;
                actor(ralf?devId:j*7,x,y+76,1.42f,dir,0,cos(z*2+j)>.35f,0,false,false,false,id==79&&j%2?1:0);
                if(id==60)disc(x-84,y-112,7,7,(j+int(z))%5?red:gold);
                if(id==69)line(x-88,y-111,x+68,y+68,9,c);
                if(id==79)for(int i=0;i<3;i++)box(x-109,y+75*sin(z*2+i),217,4,0xff6497);
            }
        }
    }else if(id==62||id==65){
        if(id==62)for(int i=0;i<5;i++)for(int j=-i;j<=i;j++)parcel(640+j*103,157+80*i,99);
        else{
            disc(640,306,211,211,ink);disc(640,306,192,192,0x517586);disc(640,306,138,138,ink,9);
            for(int i=0;i<10;i++){
                float a=i*tau/10+z*.13f;disc(640+165*sin(a),306-165*cos(a),13,13,milk);
                if(i%2)line(640,306,640+98*sin(a*3),306-98*cos(a*3),16,ink);
            }
            for(int j:{175,1105})for(int i=0;i<5;i++){box(j-89,175+i*65,178,58,ink);box(j-27,188+i*65,54,10,gold);}
        }
    }else if(id==67||id==77){
        for(int j=0;j<30;j++){
            float x=j*45,y=389+14*sin(z*2+j);
            box(x,y,46,158,0x286183);oval(x,y,40,8,c);
        }
        if(id==67){
            for(int j=0;j<4;j++){
                float x=119+348*j,y=396+24*sin(z+j);
                box(x-7,146,17,321,ink);box(x-55,147,278,15,ink);
                line(x+161,154,x+161,y,3,ink);
                oval(x+161,y,61,73,0xb47c46);label("KAFFEE",x+161,y,18,ink);
            }
        }else{
            poly(milk,{{812,471},{838,199},{934,199},{959,471}});
            for(int i=0;i<3;i++)box(833,247+i*74,112,28,red);
            box(813,157,144,65,ink);box(832,166,106,41,gold);
            poly(gold,{{834,174},{834,202},{0,433+77*sin(z)},{0,218+62*sin(z)}},65);
        }
    }else if(id==68||id==72){
        for(int j=0;j<9;j++){
            float x=62+j*145,u=x+194*sin(z*.7f+j);
            line(x,38,x,143,6,ink);disc(x,144,21,21,c);
            poly(id==68?c:gold,{{x-13,143},{x+13,143},{u+159,535},{u-159,535}},53);
            if(id==68)star(x,244+38*sin(j),33,milk,5,z*.6f);
            else line(x,151,u,538,4,c);
        }
    }else if(id==73||id==75){
        for(int j=0;j<7;j++){
            float x=88+j*184;
            if(id==73){
                float xx=x;
                for(int i=0;i<12;i++){
                    float y=533-i*36,dx=x+43*sin(i*.36f+j+z*.3f);
                    line(xx,y,dx,y-36,26-i*2,c);
                    if(i%2){
                        float bud=dx+(i%4-2)*68;
                        line(dx,y,bud,y-45,4,c);disc(bud,y-45,9,9,milk);
                    }
                    xx=dx;
                }
            }else for(int i=0;i<4;i++){
                float y=143+i*113;
                box(x-41,y-41,81,81,ink);box(x-31,y-31,61,61,c);
                line(x+41,y,x+144,y,6,ink);
                box(x+46+std::fmod(49*z+i*19,88.f),y-6,11,11,milk);
                label(to_string(4*j+i+1),x,y,19,ink);
            }
        }
    }else if(id==74){
        for(int j=0;j<5;j++){
            float x=110+j*266,u=x+99*sin(z*1.6f+j),y=323+82*cos(z*1.6f+j);
            line(x,36,x,211,24,ink);line(x,211,u,y,29,c);disc(x,211,31,31,ink);
            disc(x,211,17,17,gold);parcel(u,y+64,73);
            for(int s:{-1,1}){line(u,y,u+49*s,y+24,14,ink);line(u+49*s,y+24,u+49*s,y+72,14,ink);}
        }
    }else if(id==76){
        for(int i=0;i<9;i++){
            float x=i*190-fmod(z*122,190.f);
            box(x,0,44,541,ink);box(x+7,157,28,106,c);
        }
        stripe(437,155,404,76,ink);label("M1    •    ZENTRALE",640,193,31,milk);
        for(int j=0;j<4;j++)box(0,464+j*19,1280,11,ink);
    }else if(id==78){
        for(int j=0;j<12;j++){
            float x=j*112,y=110+167*(.5f+.5f*sin(j*3));
            box(x,y,92,541-y,ink);
            for(int i=0;i<5;i++)if(i+j%3<=4)box(x+9,y+19+i*46,48,36,(i+j)%3?0x302b40:c);
        }
        for(int i=0;i<10;i++)parcel(67+i*127,483+23*sin(i*7),83);
    }
    box(0,76,1280,462,ink,88);
}
void mondaySignal(int n){
    using namespace shiftFX;
    if(stage==56&&n%70>40)oval(249+152*((n/70+1)%6),528,42,7,gold);
    if(stage==58&&n>195)for(int j:{-1,1})label(j<0?"<<<":">>>",640+268*j,465,32,gold);
    if(stage==59&&n>141)box(502,162,276,371,gold,46);
    if(stage==61&&n>=198&&n<=257)label("SCHLEUDERGANG",640,428,23,gold);
    if(stage==62&&n%120>84)for(int i=0;i<4;i++)label("!",262+251*i,172,26,red);
    if(stage==64)oval(640,530,241,7,0x5dc4e7,151);
    if(stage==65&&n>=209){box(bolt()-72,126,144,409,red,n>=277?114:53);label("!",bolt(),495,27,gold);}
    if(stage==67&&n<206)for(int j=0;j<5;j++)label("<<<",248+194*j,236,23,milk);
    if(stage==70){
        oval(640,530,140,7,0x40f7ac);label("+",640,436,31,0x40f7ac);
    }
    if(stage==71&&n%116>86)for(int j:{-1,1})label("!",640+520*j,457,34,red);
    if(stage==74&&n%120>86)for(int i=0;i<3;i++)oval(crateX(i),529,46,6,gold);
    if(stage==76&&n>155){
        if(n<234)label("EXPRESS    >>>",256,401,25,gold);
        else{
            float x=1280-expressX(n);
            stripe(x-125,433,249,95,gold);stripe(x-122,491,245,17,red);
            for(int j=0;j<5;j++)box(x-100+43*j,446,29,33,ink);
        }
    }
    if(stage==77&&n<170){box(0,413,1280,136,0x2175a6,113);box(0,410,1280,4,milk);}
}
