#pragma once
namespace technique {
// Skill ids 14 and 15 stay reserved for heavy attacks and throws.
// Every chord goes through the normal special cooldown. No healing on rewind.
const string names[]={"DRAG & DROP","RECHTSKLICK","STRG + Z","TASK-MANAGER","BLUESCREEN","COMPILERFEHLER"};
bool chord(int i,Keys& key){
    Fighter& f=p[i];
    if(f.k!=devId||!key.special||f.cd||f.buff==7||f.super>=100||
       (f.ground<0&&f.rescue&&(f.x<185||f.x>1095||f.y>535)))return false;
    int move=key.guard?(key.move?Drag:Right):key.heavy?Blue:key.hit?(key.move?Manager:Compile):key.jump?Undo:0;
    if(!move)return false;
    auto& history=locations[i];
    if(move==Undo&&history.count<history.path.size()){
        if(!f.charge)burst(f.x,f.y-61,pale,"NOCH KEIN BACKUP",3);
        key={};f.cd=14;return true;
    }
    desk::start(i,desk::Skill);
    f.mask=f.charge=f.strength=0;f.move=move;f.attack=21;f.cd=56;
    if(key.move)f.face=key.move;
    key={};
    burst(f.x,f.y-88,roles[devId].color,names[move-Drag],10);
    if(move==Undo){
        auto old=history.previous();
        f.x=old.x;f.y=old.y;f.vx=f.vy=0;f.ground=-1;
        f.inv=max(f.inv,10);f.cd=90;f.attack=10;
        burst(f.x,f.y-50,roles[devId].color,"",12);
    }
    if(move==Compile)for(int n=-1;n<=1;n++)
        shots.push_back({f.x,f.y-47,f.face*633.f,n*207.f,i,36,18});
    tone(move==Undo?740:255,move==Undo?185:780,.12f,.1f);
    return true;
}
void special(int i){
    auto& f=p[i];int k=f.k;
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
    constexpr int push[]={100,100,100,104,106,100,103,103,95,105};
    return s.origin==desk::Ultimate?130:push[s.kind-10];
}
int damage(const Missile& s){
    constexpr int power[]={15,16,15,15,15,16,15,15,13,15};
    return s.origin==desk::Ultimate?24:power[s.kind-10];
}
}
