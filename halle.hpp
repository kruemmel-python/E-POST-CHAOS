#pragma once
#include "kampfanzeige.hpp"
namespace hub::cinema{extern int last404[4];}
#include "welten.hpp"
void hall(){
    box(-40,-40,1360,800,0x243450);
    for(int i=0;i<7;i++){
        float x=i*212-95;
        box(x,50,203,286,0x517596);
        for(int j=0;j<5;j++){
            box(x+6,53+j*55,191,51,0x709ab4+j*0x040505);
            box(x+99,53+j*55,5,51,0x507491);
        }
        poly(0xfffbc3,{{x+42,54},{x+92,54},{x+15,202},{x,202},{x,150}},28);
        box(x-8,20,13,390,0x324967);box(x-8,25,3,385,0x517695);
        line(x,42,x+210,140,11,0x304362);
        box(x+27,62,145,12,ink);box(x+30,70,139,6,0xc0feff);
        box(x+24,69,150,12,milk,42);
        poly(0xe4ffff,{{x+30,77},{x+167,77},{x+215,238},{x-30,238}},18);
    }
    for(int i=0;i<20;i++){
        float h=20+(i*47)%74;
        box(i*70-30,341-h,68,h,0x547896);
        for(int j=0;j<3;j++)box(i*70-21+j*16,347-h,10,7,0x88afbe);
    }
    box(-20,122,1340,16,0x263953);box(-20,125,1340,8,0xda893b);
    box(-20,125,1340,3,0xffcf6b);
    for(int i=0;i<3;i++){
        float x=std::fmod(t*59+i*550,1550.f)-125;
        box(x,132,52,10,0x2c425c);
        for(int j:{0,1})line(x+7+j*36,141,x+1+j*49,190,3,0x344961);
        box(x-10,187,78,43,0x985e49);box(x-6,189,70,36,0xd39861);
        box(x+19,189,13,36,0xecc084);box(x-2,207,18,12,0xffddaa);
    }
    box(-20,330,1320,305,0x344967);
    for(int j=0;j<9;j++){
        float x=j*160-30;
        box(x,341,147,156,0x456082);box(x+5,343,135,9,0x6081a2);
        for(int y=0;y<5;y++)box(x+24,377+y*7,90,3,0x2b405e);
        box(x,466,147,9,0x7993a7);
    }
    for(int s:{0,1}){
        float x=s?1134:-29;
        box(x,253,180,302,0x22334c);box(x+6,260,168,287,0x536e91);
        box(x+26,241,129,20,0x344764);box(x+32,239,117,6,0xf6a947);
        box(x+18,285,144,75,0x1e293e);box(x+28,294,124,56,0x2e596e);
        for(int i=0;i<6;i++)box(x+36+i*19,303,9,8,(i+int(t*4))%3?0x61d7bd:0xffae35);
        label(s?"KUV 02":"KUV 01",x+90,333,23,0xa0e3db);
        box(x+13,390,155,81,ink);
        for(int j=0;j<3;j++){
            float pos=std::fmod(t*112+j*55,165.f);
            box(x+12+pos,413,17,34,0xb5c6cc);
        }
        box(x+8,461,166,19,0x869ba4);
        for(int j=0;j<7;j++)oval(x+21+j*22,470,8,8,0x374662);
        for(int j=0;j<5;j++)box(x+30,493+j*8,121,5,0x243854);
    }
    box(-40,553,1360,190,0x19283f);
    for(int x=-80;x<1400;x+=110)line(x,566,x*1.6f-384,730,4,0x33465d);
    for(int y:{580,620,684})box(-40,y,1400,4,0x33465d);
    for(int x:{230,454,794,1018}){
        box(x,558,40,114,ink);box(x+6,558,28,114,0x354763);
        line(x+17,573,x+(x<640?86:-52),646,14,ink);
    }
    box(538,107,204,62,ink);box(543,112,194,52,0xffc539);
    label("E-POST",640,137,46,ink,0,-3);
    for(int j=1;j<=3;j++){
        if(!modi::floorReady(j))continue;
        auto d=decks[j];if(d.w<1)continue;
        box(d.x+8,d.y+13,d.w-16,23,ink);
        box(d.x+13,d.y+14,d.w-26,15,0x466278);
        for(int i=0;i<6;i++)box(d.x+19+i*31,d.y+19,20,6,0x172b3c);
        box(d.x-3,d.y-2,d.w+6,19,ink);box(d.x,d.y,d.w,13,gold);box(d.x,d.y,d.w,4,milk);
        for(int i=0;i<7;i++)stripe(d.x+6+i*30,d.y+4,11,9,0xc17a22,5);
    }
    box(164,531,952,55,ink);box(170,537,940,6,0xeefffa);
    box(170,568,940,12,gold);
    for(int j=0;j<31;j++){
        float x=188+30*j,a=t*4*belt();
        oval(x,555,11,11,0x6a8498);line(x-8*cos(a),555-8*sin(a),x+8*cos(a),555+8*sin(a),4,0x334868);
        stripe(x-13,568,14,12,ink,9);
    }
    for(int j=0;j<22;j++){
        float x=181+std::fmod(940+42*j+belt()*std::fmod(t*38,924.f),924.f);
        box(x,536,7,7,0x647486);
    }
    for(int j:{0,1}){
        float x=j?1101:180;
        disc(x,556,22,22,0xffba24,4);disc(x,556,14,14,0x465b70);
        poly(milk,{{x+10*belt(),556},{x-6*belt(),547},{x-6*belt(),565}});
    }
}
void drawItem(){
    float x=drop.x,y=drop.y+sin(t*5)*5;
    star(x,y,36,gold,9,t);disc(x,y,21,21,ink);
    switch(drop.id){
        case 0:tool(0,x,y+5,0);break;
        case 1:for(int i=0;i<3;i++)oval(x,y+6-i*6,14,6,i==1?0x64c548:0xffc172);break;
        case 2:box(x-12,y-11,24,24,gold);box(x-4,y-12,8,13,ink);box(x-12,y+5,24,4,milk);break;
        case 3:box(x-7,y-14,14,28,0x38bfff);star(x,y,10,milk,5);break;
        case 4:box(x-12,y-13,24,26,milk);box(x-8,y-3,16,6,red);box(x-3,y-8,6,16,red);break;
        case 5:box(x-6,y,6,13,red);poly(milk,{{x-13,y-6},{x+12,y-13},{x+12,y+8},{x-13,y+2}});break;
        case 6:box(x-11,y-11,5,18,red);box(x-11,y+4,25,4,red);for(int j:{-8,9})oval(x+j,y+10,3,3,milk);break;
        case 7:envelope(x,y,30,gold);break;
        case 8:envelope(x-3,y-4,24);envelope(x+4,y+4,24);break;
        case 9:box(x-7,y-10,14,24,red);box(x-7,y-2,14,8,milk);box(x-11,y-14,15,4,pale);break;
    }
    poster(items[drop.id],x,y-42,18,milk,-4,2);
}
bool hideGameHUD=false;
#include "modusbild.hpp"
void drawRound(){
    Transform origin{shake*sin(t*93)*.6f,shake*cos(t*72)*.44f};
    if(viewOptions.calm()||!viewOptions.value[3])origin={};
    tr=origin;
    if(stage)room();else hall();
    if(display::activeFX(display::Crowd)){
        for(int j=0;j<20;j++){
            float x=j<10?20+13*j:1260-13*(j-10),y=462+17*(j%3)+sin(t*(desk::sheet.peak?12:4)+j)*7;
            C c=tags[j%4];box(x-8,y,17,37,ink);oval(x,y-6,10,12,ink);
            line(x-7,y+6,x-13,y-13,5,ink);line(x+6,y+6,x+12,y-19,4,c);
            box(x-8,y-9,16,4,c);
        }
    }
    stageObjects();modi::backdrop();if(rule!=DeskGames)floorWarnings();
    if(drop.id>=0)drawItem();
    for(auto& s:shots){
        if(s.kind>=10){newShot(s);continue;}
        if(s.kind==8||s.kind==9){
            auto& a=p[s.owner];float x=a.x+(s.kind==8?-32:32),y=a.y-40;
            C tint=s.kind==8?0xff426d:0x37ffe2;
            float lastX=x,lastY=y;
            for(int j=1;j<=12;j++){
                float u=j/12.f,X=x+(s.x-x)*u,Y=y+(s.y-y)*u+sin(u*tau*.5f)*19;
                line(lastX,lastY,X,Y,5,ink);line(lastX,lastY,X,Y,2,tint);
                lastX=X;lastY=Y;
            }
            Transform old=tr;tr={old.x+s.x,old.y+s.y,1.3f,1};pcMouse(0,0,tint,false);tr=old;
        }
        else if(s.kind==2)for(int j=0;j<4;j++)box(s.x-23,s.y-j*6,46,5,milk);
        else if(s.kind==3) {box(s.x-23,s.y-18,46,36,ink);label("404",s.x,s.y,23,0x68ffbb);}
        else if(s.kind==4)parcel(s.x,s.y,19);
        else if(s.kind==5)disc(s.x,s.y,12,12,s.vy==0?gold:s.vy<0?0xff3388:0x55ccff);
        else if(s.kind==6)star(s.x,s.y,42,red,9,t*8);
        else {line(s.x-s.vx*.085f,s.y,s.x,s.y,6,gold);envelope(s.x,s.y,39,s.kind==7?gold:milk);}
    }
    for(int i=0;i<4;i++)if(active(i)&&!modi::onWheels()&&!modi::invisible(i)){
        auto& f=p[i];float x=f.x,y=f.y;
        if(display::activeFX(display::Shadows)){
            float floor=535;
            for(auto& d:decks)if((rule!=DeskGames||&d==&decks[0])&&x>=d.x&&x<=d.x+d.w&&d.y>=y-1)floor=min(floor,d.y);
            oval(x,floor,clamp(39-(floor-y)/10,12.f,39.f),6,ink,119);
        }
        if(display::activeFX(display::Reflections)&&f.ground==0){
            oval(x,554,22,6,roles[f.k].color,106);oval(x,565,14,4,roles[f.k].color,74);
        }
        if(f.guarding){oval(x,y-50,60,65,tags[i],130);oval(x,y-50,55,60,ink,70);}
        if(f.move==6&&f.attack>24){
            oval(x,y-48,62+(42-f.attack)*2,66,roles[f.k].color,84);
        }
        if(f.move==3||f.move==5||(f.move==6&&f.k==3&&f.attack<=24)||f.move==8){
            float d=f.move==3?keySpin.radius-11.f:f.move==5?max(1,15-f.attack)*13.f:80+max(0,24-f.attack)*16.f;
            if(f.move==8)d=mopFlip.radius-11.f;
            oval(x,y-43,d,69,f.move==6?roles[f.k].color:gold,94);
            for(int j=0;j<10;j++){
                float a=t*16+j*tau/10;
                line(x+d*cos(a),y-43+69*sin(a),x+d*cos(a+.37f),y-43+69*sin(a+.37f),5,milk);
            }
        }
        if(f.move==2||f.roll)for(int j=0;j<6;j++)line(x,y-17-j*10,x-sign(f.vx)*(54+j%3*13),y-17-j*10,5,tags[i]);
        combatDisplay::contour(f);
        if(f.inv>12){
            bool flash=viewOptions.value[5]&&!viewOptions.calm();
            star(x,y-48,67,flash&&(frame/5)%2?milk:gold,12,flash?t*3:0);
        }
        float walk=f.ground<0?.45f:abs(f.vx)>80?sin(t*24):0;
        bool away=f.k==devId&&std::any_of(shots.begin(),shots.end(),[i](const Missile& m){return m.owner==i&&(m.kind==8||m.kind==9);});
        if(f.stress!=404||hub::cinema::last404[i]<0||frame-hub::cinema::last404[i]>72)actor(f.k,x,y,(f.roll?.6f:1.f)*modi::scale(),f.face,walk,f.attack?1:0,f.ground<0,f.stun>0,false,away,outfit(i),
            f.move==technique::Rebuild?clamp((240-f.rebuild)/40.f,.2f,1.f):0.f);
        fighterPulse(i);
        auto& l=desk::sheet.line[i];
        if(scene==Round&&l.signal&&frame>=l.when&&frame-l.when<8+l.signal){
            int n=l.signal;float radius=25+2*(frame-l.when);
            if(n==2){for(int d:{-1,1})line(x+d*30,y-81,x+d*30,y-14,6,0x76ceff);}
            else if(n==6)for(int d:{-1,1})line(x-32,y-48+d*32,x+32,y-48-d*32,7,red);
            else if(n==4)line(x,y-80,x-f.face*61,y-107,7,milk);
            else star(x+27*f.face,y-51,radius*.75f,n==7?gold:milk,n==1?4:n==3?6:n==5?8:12,t);
        }
        if(f.move==1&&f.attack>4)star(x+74*f.face,y-45,17,gold,6);
        if(f.charge)star(x+41*f.face,y-41,9+f.charge*.6f,gold,8,t*10);
        if(f.move==14||f.move==15)star(x+80*f.face,y-45,36,f.move==15?red:milk,7,t);
        if(f.glitch)poster("OFFLINE",x,y-100,15,red,0,2);
    }
    tr={};
    modi::hud();
    if(hideGameHUD)return;
    auto marks=markers();
    int messages=0;
    Point shown[4]={{0,0},{0,0},{0,0},{0,0}};
    for(auto& e:fx){
        if(e.msg.empty()){if(viewOptions.value[4]||e.color==milk)stripe(e.x,e.y,7,5,e.color,3);}
        else if(messages<4){
            float x=clamp(e.x,145.f,1135.f),y=clamp(e.y,154.f,549.f);
            for(int j=0;j<4;j++)if(active(j)&&abs(x-marks[j].x)<163&&abs(y-marks[j].y)<37)y=marks[j].y+42;
            bool clear=y<555;
            for(int j=0;j<messages;j++)if(abs(x-shown[j].x)<275&&abs(y-shown[j].y)<32)clear=false;
            for(int j=0;j<4;j++)if(active(j)&&abs(x-p[j].x)<166&&abs(y-p[j].y+57)<60)clear=false;
            if(clear){shown[messages++]={x,y};label(e.msg,x,y,23,e.color,2,0,270);}
        }
    }
    if(rule==DeskGames&&modi::hasBall(modi::sportId())){
        auto& d=run.shift;bool puck=modi::sportId()==10;
        disc(d.x,d.y,23,puck?11:23,ink);disc(d.x,d.y,19,puck?7:19,modi::sportId()==9?0xff8222:milk);
        disc(d.x,d.y,9,puck?4:9,ink);
    }
    box(0,615,1280,105,ink);box(0,615,1280,4,0x465675);
    int n=0,j=0;for(auto& f:p)n+=f.mode!=0;
    for(int i=0;i<4;i++)if(p[i].mode){
        auto& f=p[i];
        float x=640+(j++-n*.5f)*315+10;
        C c=f.hp?tags[i]:0x737585;
        stripe(x,628,282,78,c,14); stripe(x+7,633,270,68,ink,12);
        actor(f.k,x+41,699,.64f,1,0,0,0,!f.hp);
        if(rule==DeskGames&&modi::sportId()!=11){
            label("P"+to_string(i+1)+"  "+wardrobe::nameFor(f.k),x+164,651,20,c,1,0,196);
            int sport=modi::sportId();
            bool race=sport==1||sport==2||sport==8;
            string detail=race?(modi::sportsGate(i)<640?"←  A":"B  →"):modi::hasBall(sport)?(run.shift.last==i?"AM BALL":"ANGRIFF"):sport==5?"GONG":sport==7?"ZIEL":"WURF";
            if(sport==2)detail=modi::sportsGate(i)<640?"←  PALETTE":"ABGABE  →";
            label(detail,x+164,680,16,milk,1,0,190);
            continue;
        }
        label(ev==80&&evTime>0?"██████":"P"+to_string(i+1)+"  "+wardrobe::nameFor(f.k),x+(rule==DeskGames?119:124),650,21,c,0,0,rule==DeskGames?105:158);
        if(rule==Clocked||rule==Collect)label(to_string(run.stats[i].points)+(rule==Clocked?" Pkt.":" Porto"),x+124,677,18,milk,1);
        else if(rule==Practice||rule==Targets)label(to_string(run.stats[i].hits)+" Treffer",x+124,677,15,pale,1);
        else if(f.hp)for(int h=0;h<f.hp;h++)envelope(x+91+min(31,83/max(1,f.hp-1))*h,678,f.hp>3?15:22,c);
        else if(council::eligible(i)&&viewOptions.value[9]){
            int m=f.mode==8?1:f.mode,v=council::panel.votes[i];
            label(actionName(m,3)+" Applaus",x+125,675,15,pale,1,0,120);
            label(actionName(m,0)+" / "+actionName(m,1)+"   "+(v?stages[v-1]:"Arena wählen"),x+160,693,13,gold,1,0,202);
        }else label("FEIERABEND",x+124,680,16,pale);
        if(council::eligible(i)&&rule==Classic){
            // Only already public HUD values. No camera, input or simulation changes.
            int live[4]{},count=0;
            for(int j=0;j<4;j++)if(p[j].mode&&p[j].hp>0)live[count++]=j;
            label(f.credit&&f.last>=0?"K.O. P"+to_string(f.last+1):"AUS",x+222,649,16,milk,1,0,76);
            if(count){
                int j=live[viewOptions.calm()?0:(max(frame,0)/180)%count];
                label("P"+to_string(j+1)+"  "+to_string(p[j].stress)+"%",x+222,673,15,tags[j],1,0,72);
            }
        }else label(f.wait&&f.hp?"...":f.hp?to_string(f.stress)+"%":"AUS",x+219,664,43,f.stress>=100?red:milk,0,0,94);
        if(f.hp){
            box(x+79,693,178,5,0x3e4563);box(x+79,693,1.78f*f.super,5,gold);
            if(!f.cd)oval(x+262,648,4,4,c);
            if(rule==Teams)label(team(i)?"B":"A",x+22,642,19,team(i)?0x52cff5:red);
            if(f.super==100&&f.buff<0)poster("FINALE!",x+147,602,21,gold,-3,2);
        }
        combatDisplay::bar(i,x,c);
        if(f.move==6&&f.attack>24)label(warning[f.k],x+141,600,17,gold,1,0,274);
        else if(f.buff>=0)poster(items[f.buff],x+150,601,18,gold,0,2);
    }
    scoreboard();
    if(scene==Round&&course::step<0&&evTime<=205&&rule!=Chief&&rule<Cup){
        auto& c=council::panel;
        string text;
        if(viewOptions.value[0]&&frame<=radio::until)text=radio::caption;
        if(text.empty()&&viewOptions.value[9]&&c.who>=0&&c.end>frame)
            text="P"+to_string(c.who+1)+"   "+council::messages[c.kind-1];
        for(int i=0;i<4;i++)if(active(i)&&marks[i].y<90&&abs(marks[i].x-640)<338)text.clear();
        if(!text.empty()){box(335,42,610,30,ink);label(text,640,56,18,milk,1,0,580);}
    }
    if(evTime>0 && evTime>205){
        stripe(393,0,480,76,ink,13);label(events[ev],640,24,30,gold);label(eventInfo[ev],640,57,17,milk,1);
    }
    if(frame<=29)poster(frame>0?"LOS!":to_string(1-frame/50),640,345,123,gold,-7,7);
    if(frame<0&&rule==Classic&&!onlyBots()){
        stripe(205,580,870,31,ink);
        label("Schlag   /   Block + Schlag wirft   /   Zweimal springen   /   Spezial am Rand rettet   /   F1 Hilfe",640,595,17,gold,1,0,821);
    }
    if(frame<0&&course::step<0)poster(opt.rule==Tour?orders[chapter]:modi::tuesday()?"Brecht die Zeitschleife!":modi::monday()?"Beendet den Montag des Grauens!":modi::nightProject()?"Verhindert die endlose Nachtschicht!":modi::rebellion()?"Rettet die Belegschaft vor der Retouren-KI!":modi::blackout()?"Befreit die Firma aus den Fängen von PLUS 300!":goals[rule],640,553,24,milk,-2,3);
    for(int i=0;i<4;i++)if(active(i)&&!modi::onWheels()&&!modi::invisible(i)){
        float xx=marks[i].x,yy=marks[i].y;
        if(abs(xx-p[i].x)>5||abs(yy-p[i].y+126)>5)
            line(xx,yy,clamp(p[i].x,0.f,1280.f),clamp(p[i].y-96,42.f,574.f),2,tags[i]);
    }
    for(int i=0;i<4;i++)if(active(i)&&!modi::onWheels()&&!modi::invisible(i)){
        float xx=marks[i].x,yy=marks[i].y;
        poly(ink,{{xx-9,yy+11},{xx+9,yy+11},{xx,yy+20}});
        stripe(xx-25,yy-14,44,28,ink,6);stripe(xx-22,yy-11,38,22,tags[i],6);
        label("P"+to_string(i+1),xx,yy,16,ink,1);
    }
    if(scene==Replay){
        float progress=online::client()?online::replayPercent*.01f:float(playback)/max(1,int(film.size()*3));
        box(0,713,1280.f*progress,7,gold);
    }
}
