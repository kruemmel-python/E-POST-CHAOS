#pragma once
namespace technique {
// Skill ids 14 and 15 stay reserved for heavy attacks and throws.
// Every chord goes through the normal special cooldown. No healing on rewind.
const string names[]={"DRAG & DROP","RECHTSKLICK","STRG + Z","TASK-MANAGER","BLUESCREEN","COMPILERFEHLER"};
void special(int i,int k){
    auto& f=p[i];
    auto s=pathSpec[k];
    auto fire=[&](float height,float vy,float speed=1){
        shots.push_back({f.x,f.y-height,f.face*s.speed*speed,vy,i,s.life,k>=48?k+18:k>=33?k+7:k-1});
    };
    switch(k){
        case 11:fire(39,-38);break;
        case 12:f.ground=-1;f.vy=-315;break;
        case 14:fire(46,-282);break;
        case 15:fire(48,-45);fire(81,96,.86f);break;
        case 17:fire(53,0);break;
        case 18:fire(48,0);fire(25,-110);break;
        case 20:fire(66,-112);break;
        case 21:fire(33,-57);fire(87,75);break;
        case 24:fire(45,0);break;
        case 25:for(int n=-1;n<=1;n++)fire(47,145*n);break;
        case 26:fire(38,-118);break;
        case 27:fire(48,0);fire(62,41,.75f);break;
        case 28:fire(54,-228);break;
        case 30:fire(49,0);break;
        case 32:fire(43,0);fire(73,98,.87f);break;
        case 34:fire(42,0);fire(60,-55,.81f);break;
        case 35:fire(49,0);break;
        case 37:fire(54,-115);break;
        case 38:fire(53,0);break;
        case 40:for(int n:{-1,1})fire(47,94*n);break;
        case 42:fire(42,-74);fire(57,66);break;
        case 43:fire(28,0);fire(81,0);break;
        case 44:fire(31,-31);break;
        case 45:for(int j:{-1,0,1})fire(42+13*j,68*j);break;
        case 47:fire(58,0);break;
        case 48:for(int d:{-1,1})fire(44,d*91);break;
        case 49:f.fieldX=int(f.x+f.face*64);f.fieldY=int(f.y-45);f.shieldTime=max(f.shieldTime,25);break;
        case 50:f.vx=f.face*670;break;
        case 51:for(int j:{0,1,2})shots.push_back({f.x+f.face*(67.f+64*j),f.y-152.f-j*18,0,490.f,i,34,69});break;
        case 52:fire(45,-108);f.block=max(0,f.block-11);break;
        case 53:fire(47,0);break;
        case 54:for(int j:{-1,0,1})fire(48+9*j,56*j,.91f-.07f*j);break;
        case 55:fire(64,-36);break;
        case 56:for(int d:{-1,1})shots.push_back({f.x+d*121.f,f.y-43,-d*525.f,0,i,36,74});break;
        case 57:fire(39,0,1.12f);break;
        case 58:fire(41,0);break;
        case 59:f.vx=-109*f.face;break;
        case 60:f.vy=-296;f.ground=-1;break;
        case 61:fire(49,-53);fire(55,56,.91f);break;
        case 62:fire(49,-8);break;
        case 63:f.vx=0;break;
        case 64:f.vx=402*f.face;break;
        case 65:fire(69,-46);break;
        case 66:f.vx=-90*f.face;break;
        case 67:for(int n:{-1,1})fire(49,n*95,.97f);break;
        case 68:fire(40,0);break;
        case 69:fire(58,0);break;
        case 70:f.fieldX=int(f.x+f.face*46);f.fieldY=int(f.y-47);f.shieldTime=max(f.shieldTime,13);break;
        case 71:fire(41,-29);break;
        case 72:f.vx=556*f.face;break;
        case 73:f.vx=0;break;
        case 74:fire(49,-40);break;
        case 75:f.fieldX=int(f.x);f.fieldY=int(f.y-47);break;
        case 76:for(int n:{0,1})fire(35+n*47,n?42:-42,n?.89f:1.f);break;
        case 77:{
            float to=clamp(f.x+f.face*129,186.f,1094.f);
            if(f.x>=180&&f.x<=1100&&f.ground>=0){
                burst(f.x,f.y-43,roles[k].color,"",7);
                // Keep facing the closest visible opponent after leaving the tunnel.
                float nearest=1e9f;int turn=-f.face;
                for(int j=0;j<4;j++)if(active(j)&&enemy(i,j)){
                    float d=abs(p[j].x-to)+abs(p[j].y-f.y);
                    if(d<nearest){nearest=d;turn=p[j].x>to?1:-1;}
                    else if(d==nearest)turn=-f.face;
                }
                f.x=to;f.ground=-1;f.face=turn;f.inv=max(f.inv,7);
            }
            fire(46,0,.92f);break;
        }
        case 78:f.vx=0;break;
        case 79:fire(53,0);break;
        case 80:fire(46,0,.93f);break;
        case 81:fire(36,-21,.79f);break;
        case 82:fire(48,-45,1.14f);break;
        case 83:for(int d:{-1,1})fire(49,0,d*.83f);break;
        case 84:fire(70,-159);break;
        case 85:fire(39,-45);fire(83,75,.88f);break;
        case 86:fire(45,-51);fire(31,-190,.95f);break;
        case 87:fire(50,0);break;
        case 88:fire(29,-97,.91f);break;
        case 89:for(float h:{29.f,77.f})fire(h,-49,shelfSpeedScale);break;
        case 90:fire(37,13,1.08f);break;
        case 91:fire(51,-96);break;
        case 92:fire(54,0,1.12f);break;
        case 93:fire(48,-14);break;
        case 94:fire(39,-17,.94f);break;
        case 95:fire(65,-51);fire(27,39);break;
        case 96:fire(51,0);fire(34,63,.85f);break;
        case 97:fire(41,0);fire(59,0,-.8f);break;
        case 98:fire(71,-134,.89f);break;
        case 99:fire(42,0,.91f);break;
    }
}
void animate(int i){
    auto& f=p[i];
    int age=21-f.attack;
    switch(f.move){
        case 17:wave(i,115,17,107,true);break;
        case 18:if(age>=5)wave(i,135,13,99);break;
        case 21:
            if(age<3&&f.block<65)f.guarding=true;
            else if(age>=7&&age<14)wave(i,124,14,100);
            break;
        case 24:
            if(age<12){f.vx=f.face*pathSpec[19].speed;wave(i,79,14,98);}
            break;
        case 33:if(age>=5&&age<11)wave(i,138,15,104,true);break;
        case 34:if(age>=3&&age<9)wave(i,128,14,103);break;
        case 40:if(age>=4&&age<8)wave(i,164,15,109);break;
        case 42:if(age>=9&&age<14)wave(i,154,16,107,true);break;
        case 64:if(age>=4&&age<9)wave(i,139,14,102);break;
        case 67:if(age>=2&&age<7)wave(i,133,14,105,true);break;
        case 70:if(age>=3&&age<12)wave(i,110,13,101);break;
        case 72:if(age>=6&&age<11)wave(i,157,15,102,true);break;
        case 77:if(age>=5&&age<13)wave(i,140,16,106);break;
        case 103:if(age>=4&&age<9)wave(i,121,13,98);break;
        case 104:if(age<11){f.vx=f.face*627;wave(i,91,13,101);}break;
        case 113:if(age>=5&&age<11)wave(i,169,13,106);break;
        case 114:if(age<13)wave(i,112,14,100,true);break;
        case 117:if(age>=6&&age<12)wave(i,108+age*4,14,104,true);break;
        case 134:if(age<=10){f.vx=f.face*462;if(age>=2)wave(i,95,13,102);}break;
        case 136:if(age>=3&&age<11)wave(i,90+(age-3)*11,14,102);break;
        case 140:if(age>=6&&age<13)wave(i,136,15,104);break;
        case 142:if(age<11){f.vx=f.face*527;wave(i,95,13,105);}break;
        case 143:if(age==7||age==13)wave(i,age==7?96:136,15,107,true);break;
        case 145:if(age>=5&&age<10)wave(i,146,15,103);break;
        case 148:if(age>=3&&age<14)wave(i,42+age*10,14,104,true);break;
        case Drag:if(age>=3&&age<9)wave(i,195,11,65);break;
        case Right:
            if(f.strength){wave(i,147,19,119,true);f.strength=0;f.attack=7;}
            else if(age<11&&f.block<65)f.guarding=true;
            break;
        case Manager:if(age>=3&&age<10)wave(i,165,11,85);break;
        case Blue:if(age>=8&&age<14)wave(i,134,17,110,true);break;
    }
}
void advance(Missile& s){
    switch(s.kind){
        case 10:s.vy+=147*dt;break;
        case 13:s.vy+=880*dt;break;
        case 16:s.vy=97*sin(s.life*.29f);break;
        case 23:if(s.life==(s.origin==desk::Ultimate?35:23))s.vx=-s.vx;break;
        case 25:s.vy+=332*dt;break;
        case 27:s.vy+=916*dt;break;
        case 29:if(s.life==29||s.life==16)s.x+=sign(s.vx)*17;break;
        case 31:s.vy=111*sin(s.life*.34f);break;
        case 41:if(s.origin!=desk::Ultimate)s.vy=87*sin(s.life*.29f);break;
        case 42:if(s.life==18)s.vx*=.8f;break;
        case 44:s.vy+=332*dt;break;
        case 45:if(s.life==(s.origin==desk::Ultimate?34:22))s.vx=-s.vx;break;
        case 47:s.vy+=115*dt;break;
        case 49:if(s.origin!=desk::Ultimate)s.vy=98*sin(s.life*.41f);break;
        case 51:s.vy+=126*dt;break;
        case 52:s.vy+=59*dt;break;
        case 54:if(s.life%9==3)s.y+=(s.life/9)%2?25:-25;break;
        case 55:s.vy+=634*dt;break;
        case 56:s.vy=134*sin(s.life*.29f);break;
        case 57:if(s.life==22)s.vx=-s.vx;break;
        case 66:if(s.life%11==0)s.vy=-s.vy;break;
        case 70:s.vy+=467*dt;break;
        case 73:if(s.life==23)s.vy=125;break;
        case 76:if(s.life==25||s.life==14)s.x+=sign(s.vx)*24;break;
        case 79:s.vy=137*sin(s.life*.55f);break;
        case 80:if(s.life==19)s.vx=-s.vx;break;
        case 83:s.vy+=207*dt;break;
        case 85:if(s.life%14==7)s.vy=-s.vy;break;
        case 86:if(s.life==19&&s.origin!=desk::Ultimate)s.vx=-s.vx;break;
        case 87:if(s.life==18)s.vx*=1.24f;break;
        case 89:s.vy+=95*dt;break;
        case 92:s.vy+=293*dt;break;
        case 94:s.vy+=65*sin(s.life*.67f);break;
        case 95:if(s.life==18)s.x+=sign(s.vx)*34;break;
        case 97:if(s.life%6==0)s.y+=s.life%12?-17:17;break;
        case 98:if(s.life==23)s.x+=sign(s.vx)*43;break;
        case 99:if(s.life==24)s.vx*=1.53f;break;
        case 100:if(s.life==18&&s.origin!=desk::Ultimate)s.vx=-s.vx;break;
        case 101:s.vy=160*sin(s.life*.36f);break;
        case 102:if(s.origin!=desk::Ultimate)s.vy+=877*dt;break;
        case 103:if(s.life%10==0)s.vy=-s.vy;break;
        case 104:if(s.life==20)s.vy-=150;break;
        case 105:if(s.life%9==5)s.x+=sign(s.vx)*15;break;
        case 106:s.vy+=375*dt;break;
        case 107:if(s.life==16)s.vy+=242;break;
        case 108:if(s.life==13&&s.origin!=desk::Ultimate)s.vx=0;break;
        case 109:s.vy+=480*dt;break;
        case 110:s.vy=193*sin(s.life*.52f);if(s.life==14&&s.origin!=desk::Ultimate)s.vx=-s.vx;break;
        case 111:if(s.life==18)s.vy=-217;break;
        case 112:if(s.life%8==4)s.vx*=1.09f;break;
        case 113:if(s.life==25)s.vy=-s.vy*2;break;
        case 114:s.vy=72*sin(s.life*.41f);break;
        case 115:if(s.life==24)s.vy=-75;break;
        case 116:if(s.origin!=desk::Ultimate)s.vy+=559*dt;break;
        case 117:if(s.life==26)s.vx*=.29f;else if(s.life==20)s.vx*=4;break;
        case 19:{
            // Adjust pitch only. Once the target passes, the drone cannot turn around.
            float dy=0,dist=600;
            for(int j=0;j<4;j++)if(active(j)&&enemy(j,s.owner)){
                float dx=p[j].x-s.x,v=p[j].y-50-s.y;
                float d=abs(dx)+abs(v);
                if(dx*s.vx>0&&(d<dist||(d==dist&&v<dy))){dy=v;dist=d;}
            }
            s.vy+=clamp(clamp(dy*6,-260.f,260.f)-s.vy,-30.f,30.f);
            break;
        }
    }
}
int force(const Missile& s){
    constexpr int push[]={100,100,100,104,106,100,103,103,95,105,
        96,99,104,103,99,100,102,105,98,104,110,102,112,101,74,96,102,130,103,111};
    if(s.origin==desk::Ultimate)return 130;
    if(s.kind>=40)return s.kind==51?111:s.kind==57?110:99+s.kind%5;
    return push[s.kind-10];
}
int damage(const Missile& s){
    constexpr int power[]={15,16,15,15,15,16,15,15,13,15,
        13,14,14,15,13,14,15,15,14,14,15,13,16,13,11,11,8,24,13,17};
    if(s.kind>=40)return s.origin==desk::Ultimate?24:s.kind==45?16:s.kind==41||s.kind==44||s.kind==49||s.kind==51||s.kind==52?15:s.kind==65?7:13+s.kind%3;
    if(s.kind==33)return 10+(68-s.life)/7;
    return s.origin==desk::Ultimate?24:power[s.kind-10];
}
}
