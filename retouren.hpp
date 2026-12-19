#pragma once
float tide(){return 498+104*cos(frame*.014f);}
int vote(){
    int n=0;for(auto& f:p)if(f.hp)n+=f.x<640?-1:1;
    return n==0?(frame/360)%2:n>0;
}
void shipment(int cycle){
    if(stage==29&&cycle<220)for(auto& f:p)if(f.hp&&f.ground<0){f.vy-=17;f.x+=2*sin(frame*.07f);}
    if(stage==30)for(auto& f:p)if(f.hp&&f.y>tide()){f.vx*=.93f;f.vy=min(f.vy,102.f);if(f.ground<0)f.vy-=14;}
    if(stage==31&&cycle%90==72){int x=310+330*(cycle/90%3);zone(x,530,88,11);fly(x,485,170, -312);}
    if(stage==32&&cycle%80==0)for(int j:{1,2})fly(decks[j].x+60,85,0,500);
    if(stage==33){
        if(cycle%90==0)fly(640,0,0,622);
        for(auto& f:p)if(f.hp&&f.ground==0)f.x+=f.x<640?2:-2;
    }
    if(stage==34&&cycle==280){
        bool right=vote();burst(640,348,gold,right?"TURBO":"PAUSE");
        for(auto& f:p)if(f.hp){if(right)f.super=min(f.super+40,100);else f.inv=max(f.inv,35);}
    }
    if(stage==35&&cycle%120==104){int x=crateX(cycle/120);zone(x,528,117,15);burst(x,498,red,"BOOM!",36);}
    if(stage==36&&frame%600==0)drop={decks[3].x+75,decks[3].y-23,2,115};
    if(stage==37)for(auto& f:p)if(f.hp&&f.ground<0)f.vy+=cycle<180?-22:11;
    if(stage==38&&cycle%90==0)for(auto& f:p)if(f.hp&&abs(f.x-hazardX())<173)f.pixelTime=124;
    if(stage==39)for(auto& f:p)if(f.hp&&f.ground==0)f.x+=1.9f*cos(frame*.031f);
    if(stage==40&&cycle==310)for(auto& f:p)if(f.hp&&!f.guarding){f.ground=-1;f.vy=-400;f.vx=577;}
}
void incident(){
    const int n=evTime;
    const bool start=n==330;
    auto lift=[&](int j,float y){
        float h=layout(stage)[j].y+y*sin((330-n)*tau/658);
        for(auto& f:p)if(f.ground==j)f.y+=h-decks[j].y;
        decks[j].y=h;
    };
    if(start&&ev==77&&viewOptions.value[1])for(auto& f:p)if(f.hp&&f.k==0)
        radio::add("Unter diesen Arbeitsbedingungen kann ich nicht eskalieren!",4,180);
    switch(ev){
        case 76:drop.id=-1;break;
        case 78:if(n%14==0){fly(20,130,320,220);fly(1260,130,-320,220);}break;
        case 79:if(n%30==0)drop={200.f+rnd(880),450,0,49};break;
        case 82:if(n%42==0)for(int i=0;i<4;i++)if(active(i))fly(1280-p[i].x,122,0,407);break;
        case 83:for(int j=1;j<=3;j++)lift(j,210);break;
        case 85:if(n%40==0)fly(278+rnd(724),585,rnd(300)-150,-555);break;
        case 86:if(n%24==0)zone(hazardX(),535,106);break;
        case 87:if(start){int first=-1;for(int i=0;i<4;i++)if(active(i)){
            if(first<0)first=i;
            else{std::swap(p[first].x,p[i].x);std::swap(p[first].y,p[i].y);p[first].ground=p[i].ground=-1;}
        }}break;
        case 91:if(start)for(int i=frame%4,j=0;j<4;j++,i=(i+1)%4)if(active(i)){p[i].super=100;p[i].inv=160;burst(p[i].x,p[i].y-85,gold,"BOSS");break;}break;
        case 93:if(n%34==0)fly(220+rnd(828),0,0,538);break;
        case 95:if(n%25==0)fly(20,240+rnd(145),696,0);break;
        case 97:if(n%60==0){float x=240+rnd(800);fly(x,30,27,410);fly(x,30,-27,410);}break;
        case 103:if(n%25==0)fly(60,40,633,280);break;
        case 104:if(n%28==0)fly(52,500,630,0);break;
        case 105:if(n%28==0)fly(1228,500,-630,0);break;
        case 108:if(n%61==0)for(int x:{251,1029})zone(x,535,95);break;
        case 109:if(n%60==0)fly(1228,434,-953,0);break;
        case 112:{int k=-1;for(int i=0;i<4;i++)if(active(i)&&(k<0||p[i].y<p[k].y))k=i;if(k>=0&&n%60==0)p[k].inv=24;break;}
        case 114:if(start)for(auto& f:p)if(f.hp)fly(f.x,20,0,406);break;
        case 117:case 118:case 119:case 120:if(start)drop={ev==117?285.f:ev==118?995.f:640.f,444,ev==120?0:ev-114,313};break;
        case 122:for(auto& m:shots)m.vx+=m.vx>0?-3:3;break;
        case 130:if(n%45==0)fly(640,35,0,621);break;
        case 132:if(n%40==0)zone(640,531,175,8);break;
        case 134:std::erase_if(shots,[](auto& m){return m.kind==2;});break;
        case 138:if(n%52==0)fly(38,461,1288,0);break;
        case 139:if(n%55==0){burst(640,511,gold,"PARTY",40);zone(640,526,210,5);}break;
        case 140:for(int j:{1,2})lift(j,61*sin(n*.15f));break;
        case 141:lift(3,-118);break;
        case 144:drop.id=-1;std::erase_if(shots,[](auto& m){return m.owner<0;});break;
        case 146:if(n%38==0)for(int x:{450,830})zone(x,535,66);break;
        case 147:if(n%30==0)for(int x:{275,1005})zone(x,544,55+40*cos(n*.05f));break;
    }
    for(int i=0;i<4;i++)if(active(i)){
        auto& f=p[i];bool air=f.ground<0;float dx=f.x-640;
        auto boost=[&](int v){f.super=min(100,f.super+v);};
        auto stress=[&](int v){f.stress=clamp(f.stress+v,0,999);};
        switch(ev){
            case 75:if(n>245){f.stun=4;f.vx=0;}else if(n==245)f.inv=40;break;
            case 76:f.btime=0;f.buff=-1;break;
            case 77:if(f.k==0){f.x-=dx*.02f;f.cd=min(f.cd,4);}else if(start)stress(12);break;
            case 81:if(start){f.x=415+i*150;f.y=535;f.ground=0;f.vx=f.vy=0;}break;
            case 84:f.pixelTime=12;break;
            case 89:if(f.y>490&&n%24==0)stress(4);break;
            case 90:if(f.attack&&n%4==0)boost(2);break;
            case 92:if(n>186&&f.y>160){f.vy=max(-288.f,f.vy-43);f.ground=-1;}break;
            case 93:f.glitch=3;f.x+=sin(n*.06f)*2;break;
            case 94:if(start)stress(80);break;
            case 96:if(f.y<370&&n%6==0)boost(2);break;
            case 98:if(!air)f.vx=clamp(f.vx,-100.f,100.f);break;
            case 99:case 100:f.x+=ev==99?1.7f:-1.7f;break;
            case 101:if(abs(dx)<200)f.x+=sign(dx)*3;break;
            case 102:f.x-=dx*.011f;break;
            case 106:if(start)f.super/=2;break;
            case 107:if(abs(dx)<124&&f.y>230){f.ground=-1;f.vy-=37;}break;
            case 110:if(air)f.x+=2.6f*sin(n*.042f);break;
            case 111:if(!air&&f.attack)f.cd=max(f.cd,25);break;
            case 113:if(!air&&n%20==0)stress(-3);break;
            case 115:if(air&&f.vy<0&&n%10==0)stress(2);break;
            case 116:if(!air&&f.y>459){f.ground=-1;f.vy=-715;}break;
            case 121:if(air)f.jumps=min(f.jumps,1);break;
            case 123:case 124:if((ev==123?-dx:dx)>294)f.inv=max(f.inv,4);break;
            case 125:if(f.y>485)f.vx*=.56f;break;
            case 126:case 127:if(ev==126?start:n%63==0){f.vy=-548;f.ground=-1;}break;
            case 128:if(f.cd>0)--f.cd;break;
            case 129:if(abs(dx)<333)f.x+=sign(dx)*1.3f;break;
            case 131:if(!air&&abs(f.vx)<44&&n%4==0)boost(1);break;
            case 133:if(air&&f.vy>0)f.vy+=21;break;
            case 135:if(f.guarding&&n%4==0)stress(-2);break;
            case 136:if(n%20==0)for(int j=0;j<4;j++)if(j!=i&&active(j)&&abs(f.x-p[j].x)<105)stress(3);break;
            case 137:f.vy=min(f.vy,126.f);break;
            case 142:if(f.vy<0)f.vy+=17;break;
            case 143:if(!air&&n%10==0)boost(3);break;
            case 145:if(air&&n%94==0){f.x=1280-f.x;f.vx=-f.vx;}break;
            case 148:if(n%15==0)stress(-4);break;
            case 149:if(n%3==0)boost(4);break;
        }
    }
}