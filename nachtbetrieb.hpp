#pragma once
// Shared simulation clock for live matches, replay drawings and servers.
float expressX(int cycle){return 1500-(cycle-234)*15.f;}
float wagonX(int cycle){return 120+cycle*3.f;}
float waterline(){return 469+103*cos(frame*.019f);}
void nightShift(int n){
    for(auto& f:p)if(f.mode&&f.hp&&!f.wait){
        switch(stage){
        case 41:if(n>184&&n<305&&f.y>330&&!f.guarding)f.x+=f.ground<0?4.5f:2.f;break;
        case 43:
            if(f.ground==0)f.x+=n<180?-1.5f:1.5f;
            if((f.x<216||f.x>1064)&&f.ground==0){f.x=f.x<216?975:305;f.vy=-282;f.ground=-1;}
            break;
        case 46:if(f.ground<0&&f.vy>-750)f.vy-=14;break;
        case 50:if(f.y>waterline()){f.vx*=.93f;if(f.ground<0)f.vy=max(-173.f,min(f.vy-24.f,110.f));}break;
        case 54:if(n==283&&abs(f.x-640)<226){f.pixelTime=129;f.vx=sign(f.x-640)*400;f.vy=-300;f.ground=-1;}break;
        case 55:if(f.ground<0)f.vx+=8*sin(frame*.031f);break;
        }
    }
    if(stage==44&&n%9==0)zone(wagonX(n),521,57,9);
    if(stage==47&&n>233&&n%24==0)for(int j=0;j<3;j++)if(!run.props[j])fly(crateX(j),539,0,-570);
    if(stage==49&&n%120==0){
        int x=crateX(n/120);drop={float(x),333,1+n/120,170};
        for(int v:{-320,320})fly(x,272,v,-126);
    }
    if(stage==51&&n>=235&&n%5==0)zone(expressX(n),513,125,17);
    if(stage==54&&n==283){fly(640,388,380,-260);fly(640,388,-380,-260);}
}
void nightEvent(){
    int q=(ev-150)/5,v=ev%5,n=330-evTime,j=std::array<int,5>{1,3,2,1,2}[v];
    float x=232+204*v,h=93+13*v;
    if(q==0&&n%31==0)fly(x+43*sin(n),0,0,410+v*34);
    if(q==1&&n%(79-7*v)==0)fly(137,492,347+89*v,-45);
    if(q==5&&n%105==0)drop={x,409,v,193};
    if(q==9&&n%9==0)zone(1260-(n%126)*10,518,45+17*v,7+2*v);
    if(q==10){
        auto& d=decks[j];float y=layout(stage)[j].y+(43+8*v)*sin(tau*n*(v+1)/329.f);
        for(auto& f:p)if(f.ground==j)f.y+=y-d.y;
        d.y=y;
    }
    if(q==15&&n%35==0)zone(x,530,h,6+v);
    if(q==19&&n%(82-v*8)==0)for(int dir:{-1,1})fly(640-dir*540,356+29*v,dir*(316+88*v),-97);
    for(auto& f:p)if(f.hp&&f.mode&&!f.wait){
        bool insideZone=abs(f.x-x)<h;
        switch(q){
        case 2:if(insideZone&&f.y>396){f.vx*=.71f;f.vy=min(f.vy,76.f);}break;
        case 3:if(abs(f.x-x)>22)f.x+=sign(x-f.x)*1.8f;break;
        case 4:if(f.ground==j){f.ground=-1;f.vy=-575-v*40;}break;
        case 6:if(insideZone&&n%8==0)f.super=max(0,f.super-3);break;
        case 7:if(insideZone&&n%10==0)f.stress=max(0,f.stress-3);break;
        case 8:if(insideZone)f.pixelTime=52;break;
        case 11:if(!f.guarding)f.x+=.7f*(v+1);break;
        case 12:if(!n){f.x=x+32*int(&f-p);f.y=310;f.ground=-1;f.vx=f.vy=0;}break;
        case 13:if(insideZone&&n%44==0){f.vy=-530;f.ground=-1;}break;
        case 14:if(f.ground==j&&n%9==0)f.super=min(100,f.super+v+1);break;
        case 16:if(f.ground<0)f.vy-=3*(v+1);break;
        case 17:if(insideZone)f.inv=max(f.inv,4);break;
        case 18:if(insideZone&&f.ground>=0&&!f.guarding)f.glitch=29;break;
        }
    }
}
