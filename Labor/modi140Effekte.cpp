#include "core.inc"
#include <iostream>
namespace effects140 {
int checks=0,errors=0;
void verify(bool ok){
    ++checks;
    if(!ok){++errors;std::cerr<<"Fehler Bühne "<<stage<<" Ereignis "<<ev<<" Frame "<<frame<<std::endl;}
}
void reset(int area){
    opt={};opt.stage=area;opt.rule=Classic;opt.expanded=true;
    for(int i=0;i<4;i++){mode[i]=i?0:1;slot[i]=i;}
    begin();frame=90;ev=-1;evTime=0;
    auto& f=p[0];f.x=635;f.y=535;f.ground=0;f.wait=f.inv=0;f.stress=42;f.super=40;f.face=1;
}
void effects(){
    for(int id=250;id<400;id++){
        reset(0);opt.hazards=false;
        int q=(id-150)/5,v=id%5;auto& f=p[0];
        float x=232+204*v;f.x=x;
        ev=id;evTime=330;
        if(q==21)evTime=320;
        if(q==23)f.x=x+182;
        if(q==22||q==29||q==44||q==46)f.ground=-1;
        if(q==24||q==39)f.guarding=true;
        if(q==28||q==48||q==46||q==44)f.vx=f.vy=111;
        if(q==30||q==34||q==43)shots.push_back({x-1,436,300,30,-1,50,2});
        if(q==33)f.cd=34;
        if(q==35||q==47)f.ground=2;
        if(q==37&&v%2)f.x=x-4;
        if(q==38)f.attack=6;
        if(q==40)f.x=x+10;
        shiftFX::world();
        switch(q){
            case 20:verify(shots.size()==2&&shots.front().x==x-141);break;
            case 21:verify(f.x>x);break;
            case 22:verify(f.super==42);break;
            case 23:verify(f.super==38);break;
            case 24:verify(f.stress==37);break;
            case 25:verify(f.vy==-731&&f.ground<0);break;
            case 26:verify(shots.size()==1&&shots[0].x==x);break;
            case 27:verify(drop.id==0&&drop.x==x&&shots.size()==1);break;
            case 28:verify(f.vx<60&&f.vx>0);break;
            case 29:verify(f.stress==41);break;
            case 30:verify(shots.front().vx==186);break;
            case 31:verify(f.ground<0&&f.vy==-537);break;
            case 32:verify(f.ground<0&&f.x==(x<640?979:301));break;
            case 33:verify(f.cd==33);break;
            case 34:verify(shots.front().vx==-300);break;
            case 35:verify(abs(f.x-x)>.4);break;
            case 36:verify(shots.size()==2&&abs(shots.front().vx)==342+30*v);break;
            case 37:verify(v%2?f.super==41:f.stress==41);break;
            case 38:verify(f.super==41);break;
            case 39:verify(f.inv==38);break;
            case 40:verify(f.vx==-572);break;
            case 41:verify(drop.id==0&&drop.x==x);break;
            case 42:verify(f.pixelTime==133);break;
            case 43:verify(shots.front().vx==450);break;
            case 44:verify(f.x>x);break;
            case 45:verify(shots.size()==8);break;
            case 46:verify(f.vy==135);break;
            case 47:verify(f.super==41);break;
            case 48:verify(f.vx<90&&f.vx>0);break;
            case 49:verify(shots.size()==2&&shots.front().y==212+57*v);break;
            default:verify(false);
        }
    }
}
void places(){
    for(int id=56;id<80;id++){
        reset(id);frame=0;auto& f=p[0];auto original=layout(id);
        if(id==58)frame=250;
        if(id==59){frame=160;f.ground=-1;}
        if(id==61)frame=251;
        if(id==65){frame=288;f.x=shiftFX::bolt();}
        if(id==67||id==77)f.ground=-1;
        if(id==76){frame=287;f.x=1280-shiftFX::expressX(frame);}
        shiftPlatforms();shiftFX::world();
        switch(id){
            case 56:case 62:case 71:case 72:case 74:verify(!shots.empty());break;
            case 57:case 60:case 63:case 66:case 69:case 73:case 75:case 78:case 79:
                verify(abs(decks[1].x-original[1].x)+abs(decks[1].y-original[1].y)>1);break;
            case 58:case 67:verify(f.x<635);break;
            case 59:case 61:case 77:verify(f.vy<0);break;
            case 64:verify(f.x>635);break;
            case 65:case 76:verify(f.stress>42);break;
            case 68:verify(drop.id==7);break;
            case 70:verify(f.stress==39);break;
            default:verify(false);
        }
    }
}
}
int main(){
    saveFile.clear();rng.seed(11234);
    effects140::effects();effects140::places();
    std::cout<<effects140::checks<<" Effekte / "<<effects140::errors<<" Fehler\n";
    return effects140::errors?1:0;
}
