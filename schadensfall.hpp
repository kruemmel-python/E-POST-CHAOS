#pragma once
// Shared by renderer and simulation. The moving obstacles use the simulation clock.
float ballX(){return 640+377*sin(frame*.022f);}
float ballY(){float d=ballX()-640;return 501-d*d/760;}
int property(int j){return (stage+j)%9;}
const int costs[]={129,299,590,85,1299,750,26400,420,70};
const string objects[]={"Monitor","Aktenschrank","Kaffeeautomat","Drehstuhl","Bandmotor","Glaswand","Dienstwagen","Leuchte","Löscher"};
int damage=0;
void broken(int j,int id){
    lastBreaker=id;
    if(stage<19){damage+=55;return;}
    int kind=property(j);damage+=costs[kind];
    float x=crateX(j);
    if(kind==2){zone(x,530,134,12);burst(x,481,red,"HEISS!",24);}
    if(kind==8&&id>=0){auto& f=p[id];f.vx=-660*f.face;f.vy=-422;f.ground=-1;}
    if(kind==3||kind==1)fly(x,494,(id>=0?p[id].face:1)*452,0);
    if(kind==5)for(int n=-1;n<=1;n++)fly(x+n*40,370,n*53,352);
    if(kind==6)zone(x,514,86,10);
}
#include "retouren.hpp"
#include "nachtbetrieb.hpp"
void extras(int cycle){
    if(stage>=41)nightShift(cycle);else if(stage>=29)shipment(cycle);
    if(stage==19&&cycle%30==0)zone(hazardX(),531,104,10);
    if(stage==20&&!run.props[2]&&frame%75==0)fly(520+130*sin(frame*.025f),0,100,408);
    if(stage==21&&cycle<220)for(auto& f:p)if(f.hp&&f.ground<0)f.x+=1.55f;
    if(stage==22&&frame%122==0)for(auto& f:p)if(f.ground>=0&&!f.guarding){f.ground=-1;f.vy=-468;}
    if(stage==23&&cycle==40)drop={640,343,1,242};
    if(stage==24&&cycle==310)zone(640,535,230,14);
    if(stage==25&&frame%120==0)for(int i=0;i<5;i++)fly(242+i*196,-15,0,490);
    if(stage==26&&frame%14==0)zone(ballX(),ballY(),66,13);
    if(stage==27&&cycle>265)for(auto& f:p)if(f.hp&&!f.guarding&&f.y>240)f.vy-=33;
    if(stage==28&&cycle==300)for(int i=0;i<4;i++)if(active(i)&&p[i].y<490)hit(i,-1,13,91,true);
    for(int j=0;j<3;j++)if(run.props[j]){
        for(auto& f:p)if(f.hp&&f.k==1&&f.guarding&&abs(f.x-crateX(j))<80)
            run.props[j]=max(1,run.props[j]-5);
    }
}
void surprise(){
    if(ev>=150){nightEvent();return;}
    if(ev>=75){incident();return;}
    const bool start=evTime==330;
    switch(ev){
        case 30:if(evTime%19==0)fly(200+rnd(880),24,0,501);break;
        case 31:if(evTime%20==0)fly(1190,315+rnd(184),-721,0);break;
        case 36:drop.id=-1;break;
        case 37:if(evTime%88==0)zone(640,535,451,6);break;
        case 39:if(start)drop={640,498,3,308};break;
        case 41:if(evTime==165||start)for(auto& s:shots)if(s.kind<8){s.vx*=-1;s.vy*=-1;}break;
        case 42:if(evTime%70==0){zone(320,535,130);zone(960,535,130);}break;
        case 43:if(evTime%17==0)zone(hazardX(),535,106);break;
        case 44:if(evTime%44==0)std::erase_if(shots,[](const Missile& m){return m.kind!=8&&m.kind!=9;});break;
        case 51:if(evTime%60==0)drop={258.f+rnd(718),498,0,80};break;
        case 52:{
            float y=layout(stage)[3].y+51*sin((330-evTime)*tau/658);
            for(auto& f:p)if(f.ground==3)f.y+=y-decks[3].y;
            decks[3].y=y;break;
        }
        case 53:if(evTime%27==0)fly(212+rnd(813),576,0,-412);break;
        case 56:if(evTime%75==0)for(int j=0;j<3;j++)fly(90,250+115*j,759,0);break;
        case 57:if(evTime%70==0)drop={640,501,1,88};break;
        case 59:if(evTime%40==0)drop={220.f+rnd(846),490,rnd(10),94};break;
        case 61:if(evTime%22==0)zone(1280-hazardX(),526,92);break;
        case 62:if(start)for(auto& s:shots)if(s.kind!=8&&s.kind!=9)s.vx*=1.6f;break;
        case 63:if(evTime%48==0){float x=256+rnd(716);fly(x-32,0,-28,472);fly(x+32,0,28,472);}break;
        case 65:if(evTime%101==0){auto d=decks[1+evTime/101%3];drop={d.x+d.w/2,d.y-32,2,110};}break;
        case 66:if(evTime%40==0){float x=384+rnd(300);fly(x,10,0,740);fly(1280-x,10,0,740);}break;
        case 67:if(evTime%38==0){zone(211,535,73,11);zone(1078,535,73,11);}break;
        case 70:if(evTime%61==0)fly(evTime%2?70:1210,487,evTime%2?800:-800,0);break;
        case 71:if(evTime%80==0)zone(640,369,540);break;
        case 72:std::erase_if(shots,[](auto m){return m.owner<0;});break;
    }
    for(int i=0;i<4;i++)if(active(i)){
        auto& f=p[i];
        if(ev==32&&f.ground<0)f.x+=2;
        if(ev==33&&f.ground>=0&&evTime%67==0){f.ground=-1;f.vy=-450;}
        if(ev==34&&start)f.super/=2;
        if(ev==35&&abs(f.x-640)<198)f.x+=sign(f.x-640)*2;
        if(ev==38&&f.ground>=0&&evTime%34==0)f.stress=max(0,f.stress-3);
        if(ev==40&&start)f.glitch=75;
        if(ev==45&&f.ground==0&&abs(f.x-640)>322){f.vy=-676;f.ground=-1;}
        if(ev==46&&start){f.x=1280-f.x;f.face=-f.face;f.ground=-1;}
        if(ev==47&&start)f.super=min(100,f.super+f.stress/3);
        if(ev==48&&start){f.x=402+158*i;f.y=535;f.ground=0;f.vx=0;f.vy=0;}
        if(ev==49&&start){f.vy=-700;f.ground=-1;}
        if(ev==50&&start)f.super=min(100,f.super*2);
        if(ev==54&&f.vy>161)f.vy=161;
        if(ev==55&&f.ground<0)f.vy+=14;
        if(ev==58)f.x+=(640-f.x)*.0042f;
        if(ev==60&&f.ground>=0)f.x+=.004f*f.vx;
        if(ev==64&&start)f.vx=sign(f.x-640)*950;
        if(ev==68&&evTime>210&&f.ground>0)f.roll=0;
        if(ev==69&&start&&f.stress>=100)f.inv=max(f.inv,145);
        if(ev==73&&abs(f.x-640)>322&&evTime%20==0)f.stress=max(0,f.stress-4);
        if(ev==74&&start)f.super=100;
    }
}
