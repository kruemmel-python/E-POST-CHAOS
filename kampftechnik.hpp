#pragma once
namespace technique {
// Skill ids 14 and 15 stay reserved for heavy attacks and throws.
// Every chord goes through the normal special cooldown. No healing on rewind.
const string names[]={"DRAG & DROP","RECHTSKLICK","STRG + Z","TASK-MANAGER","BLUESCREEN","COMPILERFEHLER"};
void special(int i,int k){
    auto& f=p[i];
    auto s=pathSpec[k];
    auto fire=[&](float height,float vy,float speed=1){
        shots.push_back({f.x,f.y-height,f.face*s.speed*speed,vy,i,s.life,k-1});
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
    return s.origin==desk::Ultimate?130:push[s.kind-10];
}
int damage(const Missile& s){
    constexpr int power[]={15,16,15,15,15,16,15,15,13,15,
        13,14,14,15,13,14,15,15,14,14,15,13,16,13,11,11,8,24,13,17};
    if(s.kind==33)return 10+(68-s.life)/7;
    return s.origin==desk::Ultimate?24:power[s.kind-10];
}
}
