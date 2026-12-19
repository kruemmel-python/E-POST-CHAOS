#pragma once
// Shared simulation clock for live matches, replay drawings and servers.
float expressX(int cycle){return 1500-(cycle-234)*15.f;}
float wagonX(int cycle){return 120+cycle*3.f;}
float waterline(){return 469+103*cos(frame*.019f);}
void nightShift(int n){
    for(auto& f:p)if(f.mode&&f.hp&&!f.wait){
        switch(stage){
        case 58:if(n>231&&!f.guarding)f.x+=1.55f*sign(f.x-640);break;
        case 59:if(n>141&&abs(f.x-640)<138&&f.ground<0)f.vy=max(-380.f,f.vy-32);break;
        case 61:if(n==251&&!f.guarding){f.ground=-1;f.vx=sign(640-f.x)*450;f.vy=-520;}break;
        case 64:if(f.ground==0&&abs(f.x-640)<241)f.x+=f.face*1.9f;break;
        case 67:if(n<206&&f.ground<0)f.x-=2.2f;break;
        case 70:if(n%33==0&&abs(f.x-640)<140)f.stress=max(0,f.stress-3);break;
        case 77:if(n<170&&f.y>410&&f.ground<0)f.vy=max(-225.f,f.vy-29);break;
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
    if(stage==56&&n%70==0)fly(249+152*(n/70),537,0,-453);
    if(stage==62&&n%120==0)for(int j=0;j<4;j++)fly(262+251*j,0,0,366);
    if(stage==65&&n>=277&&n%12==0)zone(bolt(),535,72,8);
    if(stage==68&&n%87==0)drop={298.f+153*(n/87),272,7,152};
    if(stage==71&&n%116==0)for(int j:{-1,1})fly(640+j*520,456,-j*545,0);
    if(stage==72&&n%61==0)fly(n%2?1092:192,318,n%2?-608:608,-39);
    if(stage==74&&n%120==0)for(int j=0;j<3;j++)fly(crateX(j),530,62-j*62,-535);
    if(stage==76&&n>=235&&n%7==0)zone(1280-expressX(n),518,122,13);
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
    if(q==20&&n%37==0)for(int dir:{-1,1})fly(x+dir*141,62,-dir*148,433);
    if(q==27&&n%99==0){drop={x,148,0,170};fly(x,540,0,-511);}
    if(q==36&&n%51==0)for(int dir:{-1,1})fly(640+dir*521,469,-dir*(342+30*v),-108);
    if(q==41&&n%84==0)drop={x,498,0,80};
    if(q==45&&n%98==0)for(int dir=0;dir<8;dir++)fly(x,338,cos(dir*tau/8)*344,sin(dir*tau/8)*344);
    if(q==49&&n%90<10&&n%5==0)for(int dir:{-1,1})fly(640+dir*551,212+57*v+n%90*22,-dir*622,0);
    if((q==30||q==34||q==43)&&n%18==0)for(auto& u:shots)if(abs(u.x-x)<h&&u.kind<8){
        if(q==30){u.vx*=.62f;u.vy*=.62f;}
        if(q==34)u.vx=abs(u.vx)*sign(u.x-x);
        if(q==43)u.vx=clamp(u.vx*1.5f,-910.f,910.f);
    }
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
        case 21:if(insideZone)f.x+=2*sin(n*.082f);break;
        case 22:if(insideZone&&f.ground<0&&n%9==0)f.super=min(100,f.super+2);break;
        case 23:if(!insideZone&&n%17==0)f.super=max(0,f.super-2);break;
        case 24:if(insideZone&&f.guarding&&n%9==0)f.stress=max(0,f.stress-5);break;
        case 25:if(insideZone){if(n==0){f.vy=-731;f.ground=-1;}f.vy=min(f.vy,116.f);}break;
        case 26:if(insideZone&&abs(f.vx)<13&&n%73==0)fly(f.x,88,0,542);break;
        case 28:if(insideZone)f.vx*=.53f;break;
        case 29:if(f.ground<0&&n%(17-v)==0)f.stress=max(0,f.stress-1);break;
        case 31:if(f.ground==0&&n%(72-v*5)==0){f.ground=-1;f.vy=-537;}break;
        case 32:if(insideZone&&n%101==0){f.x=x<640?979:301;f.y=310;f.ground=-1;}break;
        case 33:if(insideZone&&f.cd>1)--f.cd;break;
        case 35:if(f.ground>0)f.x+=sign(640-f.x)*(v+1)*.41f;break;
        case 37:if(n%12==0){if(f.x<x)f.super=min(100,f.super+1);else f.stress=max(0,f.stress-1);}break;
        case 38:if(insideZone&&f.attack&&n%3==0)f.super=min(100,f.super+1);break;
        case 39:if(insideZone&&f.guarding)f.inv=max(f.inv,38);break;
        case 40:if(f.ground==0&&n%71==0)f.vx=sign(x-f.x)*572;break;
        case 42:if(insideZone)f.pixelTime=133;break;
        case 44:if(f.ground<0&&f.vy>50)f.x+=f.face*(1+v*.45f);break;
        case 46:if(insideZone&&f.ground<0&&f.vy>0)f.vy=min(740.f,f.vy+24);break;
        case 47:if(f.ground>0&&n%(13-v)==0)f.super=min(100,f.super+1);break;
        case 48:if(f.ground==0&&!f.guarding&&insideZone)f.vx*=.79f;break;
        case 18:if(insideZone&&f.ground>=0&&!f.guarding)f.glitch=29;break;
        }
    }
}
