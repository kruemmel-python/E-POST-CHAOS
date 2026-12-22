#pragma once
// Each stop has a working counter and its own pair of background props.
// Coordinates are in the game's 1280 × 720 logical viewport.
namespace setting {
#include "stationsanimation.hpp"
enum Prop {Desk,Plans,Seats,Terminal,Mail,Locker,Tree,Brew,Clinic,Server,Lab,Machine,Car,Station,Shop,Music,Cup,Sport,Bed,Wheel,Water,Dish,Books,Gate,Board,Flower };
struct Stop {Prop left,main,right;int style;};
constexpr Stop set[]={
    {Tree,Desk,Board,0},{Terminal,Machine,Mail,1},{Seats,Brew,Shop,2},{Locker,Locker,Seats,0},{Seats,Tree,Gate,3},
    {Books,Desk,Tree,4},{Books,Board,Desk,2},{Plans,Seats,Board,5},{Gate,Car,Terminal,1},{Tree,Dish,Gate,3},
    {Server,Terminal,Server,6},{Lab,Lab,Terminal,7},{Books,Terminal,Lab,6},{Gate,Station,Mail,1},{Tree,Music,Shop,4},
    {Cup,Sport,Locker,5},{Machine,Mail,Car,1},{Books,Locker,Gate,4},{Machine,Server,Machine,6},{Board,Cup,Books,4},
    {Shop,Brew,Mail,2},{Flower,Bed,Seats,2},{Mail,Shop,Terminal,0},{Music,Brew,Seats,4},{Plans,Clinic,Bed,7},
    {Lab,Terminal,Server,7},{Books,Desk,Locker,4},{Gate,Station,Seats,1},{Tree,Water,Flower,3},{Gate,Locker,Books,4},
    {Server,Gate,Terminal,6},{Terminal,Dish,Lab,7},{Flower,Lab,Tree,5},{Server,Terminal,Books,6},{Lab,Machine,Server,1},
    {Terminal,Server,Terminal,6},{Mail,Car,Gate,8},{Station,Mail,Gate,8},{Terminal,Music,Dish,6},{Tree,Flower,Seats,3},
    {Board,Station,Seats,8},{Car,Station,Board,8},{Mail,Water,Machine,9},{Gate,Water,Car,9},{Station,Dish,Gate,8},
    {Locker,Terminal,Mail,1},{Tree,Wheel,Station,3},{Water,Car,Machine,8},{Machine,Station,Terminal,1},{Water,Gate,Station,9},
    {Flower,Shop,Tree,3},{Books,Brew,Shop,2},{Brew,Shop,Flower,2},{Tree,Flower,Shop,5},{Flower,Books,Seats,4},
    {Shop,Clinic,Locker,7},{Board,Shop,Brew,8},{Locker,Desk,Plans,2},{Cup,Shop,Mail,3},{Seats,Shop,Flower,9},
    {Tree,Mail,Bed,3},{Books,Bed,Flower,4},{Lab,Bed,Terminal,6},{Flower,Tree,Seats,3},{Tree,Flower,Water,5},
    {Desk,Gate,Bed,1},{Locker,Bed,Brew,2},{Flower,Seats,Tree,3},{Shop,Brew,Tree,3},{Tree,Water,Station,9},
    {Board,Sport,Cup,8},{Seats,Sport,Brew,4},{Locker,Sport,Plans,5},{Gate,Sport,Tree,3},{Water,Sport,Cup,6},
    {Locker,Water,Seats,9},{Cup,Clinic,Sport,7},{Music,Seats,Cup,8},{Sport,Locker,Board,5},{Flower,Cup,Board,4},
    {Plans,Books,Terminal,5},{Lab,Dish,Server,6},{Tree,Dish,Machine,8},{Terminal,Server,Lab,6},{Server,Machine,Lab,7},
    {Tree,Wheel,Machine,3},{Wheel,Machine,Terminal,8},{Board,Books,Mail,4},{Dish,Lab,Machine,7},{Books,Desk,Terminal,5},
    {Seats,Tree,Flower,3},{Tree,Board,Seats,8},{Seats,Music,Cup,4},{Dish,Terminal,Music,6},{Mail,Desk,Gate,6},
    {Water,Dish,Gate,9},{Brew,Music,Seats,6},{Shop,Wheel,Music,8},{Gate,Car,Machine,1},{Tree,Gate,Flower,3}
};
static_assert(std::size(set)==100);
struct Tint {C wall,trim,ground,tile,base;};
constexpr Tint paints[]={
    {0x4e7586,0xffc749,0x44647a,0x3c596f,0x294158},
    {0x465577,0xf5a442,0x48566a,0x414f62,0x243249},
    {0xb6785a,0xffdc83,0x865b4b,0x785145,0x513846},
    {0x468d88,0xe6d06c,0x378379,0x347a70,0x285e5d},
    {0x775270,0xf4bc75,0x755065,0x67485c,0x493450},
    {0x3c837e,0x85e2bc,0x426e69,0x3c6562,0x265954},
    {0x28355a,0x59dfea,0x334668,0x303f60,0x172b48},
    {0x588895,0x68f4d0,0x467687,0x406d80,0x2a5265},
    {0x4f7086,0xffbc41,0x536076,0x49576d,0x324256},
    {0x477da1,0x91f1e4,0x436d85,0x3a6076,0x244461}
};
constexpr C paper=0xffefcf,wood=0xb06a44,shadow=0x172738,leaf=0x54bd89,cyan=0x6aeee1;
float seconds(){return viewOptions.calm()?0.f:clock;}
void panelBox(float x,float y,float w,float h,C c){
    box(x-3,y-3,w+6,h+6,ink);box(x,y,w,h,c);box(x,y,w,4,milk,50);
}
void pot(float u,float b,float scale=1.f,bool bloom=false){
    for(int i=-2;i<=2;++i){
        float px=u+19*i*scale,py=b-(92-11*abs(i))*scale;
        line(u,b-27*scale,px,py,4*scale,0x165547);
        oval(px,py,16*scale,23*scale,i%2?leaf:0x268868);
        if(bloom){disc(px,py-17*scale,10*scale,10*scale,i%2?gold:red);oval(px,py-17*scale,4,4,paper);}
    }
    poly(ink,{{u-27*scale,b-39*scale},{u+27*scale,b-39*scale},{u+18*scale,b},{u-18*scale,b}});
    box(u-22*scale,b-34*scale,44*scale,26*scale,0xd66d49);box(u-26*scale,b-39*scale,52*scale,9*scale,0xffb062);
}
void monitor(float u,float b,C accent){
    box(u-6,b-34,12,34,ink);box(u-30,b-5,60,6,shadow);panelBox(u-53,b-83,106,65,ink);
    box(u-47,b-78,94,52,0x234562);
    for(int i=0;i<5;i++)box(u-38,b-70+i*8,21+(i*13+int(seconds()*12))%52,4,i==2?gold:accent);
}
void table(float u,float b,C trim){
    for(int side:{-1,1})panelBox(u+side*93-8,b-54,16,54,shadow);
    panelBox(u-120,b-72,240,19,wood);box(u-119,b-72,238,6,trim);
}
void prop(Prop type,float u,float b,int j,C trim){
    float sec=seconds();C active=world.effect>0&&u==640?gold:trim;
    oval(u,b,133,12,ink,90);
    switch(type){
    case Desk:case Terminal:{
        table(u,b,trim);monitor(u-20,b-75,cyan);
        for(int i=0;i<4;i++)box(u+44,b-80-i*5,54,4,i==2?red:paper);
        if(type==Desk)pot(u-97,b-75,.54f,true);
        else{monitor(u+82,b-75,trim);line(u-95,b-78,u-98,b-115,4,ink);disc(u-98,b-122,13,12,cyan);}
        break;}
    case Plans:case Board:{
        panelBox(u-128,b-156,256,134,type==Plans?0x23645d:0x985e43);
        if(type==Board){
            for(int i=0;i<6;i++){
                float sx=u-109+i%3*76,sy=b-143+i/3*58;
                box(sx+3,sy+3,60,48,shadow,102);box(sx,sy,60,48,i%3?paper:0xffdd70);
                oval(sx+30,sy+4,4,4,red);for(int k=0;k<3;k++)box(sx+9,sy+14+8*k,37-k*5,3,0x886553);
            }
            if(j==6){box(u-75,b-107,150,37,ink);label("URLAUB",u,b-89,20,gold,1);}
        }else{
            for(int i=0;i<4;i++){float sx=u-100+i*55;box(sx,b-60-i*15,25,26+i*15,i%2?trim:cyan);}
            line(u-91,b-83,u+64,b-135,4,paper);line(u+64,b-135,u+56,b-120,4,paper);
        }
        break;}
    case Seats:{
        for(int i=-1;i<=1;i++){float p=u+76*i;panelBox(p-30,b-111,60,66,0x33536c);box(p-26,b-95,52,19,0x507896);box(p-6,b-54,12,52,ink);}
        table(u,b,trim);
        for(int d:{-1,1}){box(u+d*64-21,b-80,42,7,paper);box(u+d*64-18,b-86,37,5,trim);}
        if(j==7){panelBox(u-65,b-118,130,38,ink);label("SITZUNG",u,b-99,18,trim,1);}
        break;}
    case Locker:case Books:case Server:{
        panelBox(u-116,b-156,232,152,type==Books?wood:shadow);
        for(int i=0;i<4;i++){
            float sx=u-108+i*55;
            if(type==Locker){panelBox(sx,b-149,51,141,i==j%4?trim:0x57839a);
                for(int l=0;l<3;l++)box(sx+10,b-136+l*7,31,3,ink);
                box(sx+36,b-76,7,18,ink);}
            else for(int l=0;l<5;l++){
                float sy=b-146+l*28;
                if(type==Server){
                    box(sx,sy,50,24,0x385071);box(sx+5,sy+5,39,4,ink);
                    for(int n=0;n<3;n++)oval(sx+8+n*12,sy+16,3,3,(l+i+n+int(sec*4))%4?cyan:gold);
                }else{for(int n=0;n<4;n++){int h=17+(j+n*5+l*7+i)%9;box(sx+13*n,sy+24-h,11,h,std::array<C,5>{red,paper,shadow,leaf,gold}[(n+i+l)%5]);}
                    box(sx-3,sy+25,55,3,ink);}
            }
        }
        break;}
    case Mail:case Machine:{
        if(type==Machine){panelBox(u-90,b-140,180,112,0x466583);panelBox(u-75,b-127,150,51,ink);
            for(int i=0;i<5;i++)box(u-60+i*26,b-117,17,28,i==int(sec*3)%5?gold:cyan);}
        for(int i=0;i<3;i++){float a=u-86+i*79+sin(sec)*8;::parcel(a,b-60,type==Mail?66:43);}
        panelBox(u-127,b-31,254,26,shadow);
        for(int i=0;i<9;i++)disc(u-111+i*27+float(fmod(sec*15,15)),b-18,8,8,0x87a9b5);
        break;}
    case Brew:case Shop:{
        panelBox(u-103,b-131,206,125,0x623d37);
        for(int i=-2;i<=2;i++){box(u+i*39-19,b-141,39,27,i%2?red:paper);oval(u+i*39,b-115,19,9,i%2?red:paper);}
        if(type==Brew){
            panelBox(u-41,b-104,82,63,0x9cadbe);box(u-27,b-75,54,30,ink);disc(u+22,b-92,8,8,gold);
            for(int i=0;i<3;i++)oval(u-5+9*sin(sec*3+i),b-78-i*8,4,9,milk,115);
        }
        table(u,b-1,trim);
        for(int i=-2;i<=2;i++){
            if(type==Brew){disc(u+i*38+8,b-82,9,7,paper);box(u+i*38-12,b-94,23,20,paper);oval(u+i*38,b-94,12,4,wood);}
            else disc(u+i*38,b-87,15,12,i%2?gold:leaf);
        }
        break;}
    case Tree:case Flower:pot(u,b,1.35f,type==Flower);pot(u-82,b,.72f,true);pot(u+87,b,.9f);break;
    case Lab:case Clinic:{
        table(u,b,trim);
        if(type==Clinic){panelBox(u-75,b-154,150,79,paper);box(u-11,b-143,22,57,red);box(u-30,b-126,60,22,red);}
        else for(int i=-1;i<=1;i++){
            float p=u+i*64;panelBox(p-20,b-155,40,79,0x315977);box(p-16,b-118,32,38,i?cyan:leaf);
            for(int n=0;n<5;n++)oval(p+10*sin(n*34+sec),b-84-fmod(n*17+sec*20,55),3,3,paper,177);
        }
        break;}
    case Car:case Station:{
        C paint=type==Car?trim:0x38aac1;
        panelBox(u-116,b-79,232,55,paint);panelBox(u-78,b-128,156,56,paint);
        for(int d:{-1,1}){
            box(u+37*d-32,b-119,64,39,0x30516c);box(u+37*d-31,b-119,60,6,cyan,114);
            disc(u+79*d,b-22,22,22,ink);disc(u+79*d,b-22,11,11,pale);
        }
        box(u+97,b-65,17,13,milk);box(u-116,b-65,13,13,red);break;}
    case Music:{
        for(int d:{-1,1}){
            panelBox(u+d*87-36,b-125,72,124,shadow);
            for(int n=0;n<2;n++){disc(u+d*87,b-92+n*54,25,25,0x3b4860);disc(u+d*87,b-92+n*54,10+sin(sec*5)*3,10+sin(sec*5)*3,active);}
        }
        line(u,b-1,u,b-114,6,ink);disc(u,b-125,13,20,pale);box(u-22,b-8,44,8,ink);break;}
    case Cup:{
        panelBox(u-84,b-37,168,34,wood);box(u-14,b-85,28,52,gold);
        for(int d:{-1,1}){disc(u+d*51,b-105,26,27,gold);oval(u+d*51,b-105,17,17,shadow);}
        disc(u,b-106,52,47,gold);box(u-57,b-149,114,10,trim);star(u,b-111,23,ink);break;}
    case Sport:{
        if(j==73||j==70){panelBox(u-116,b-137,232,132,0x245868);for(int i=0;i<10;i++)box(u-109+i*24,b-133,2,122,pale);
            for(int i=0;i<5;i++)box(u-111,b-128+i*26,222,2,pale);
            disc(u+27*sin(sec),b-29,29,29,paper);star(u+27*sin(sec),b-29,15,ink);}
        else{for(int i=0;i<2;i++){float y=b-39-i*61;line(u-105,y,u+105,y,10,pale);
            for(int d:{-1,1}){panelBox(u+85*d-11,y-28,22,56,trim);box(u+d*61-8,y-18,16,36,ink);}}}
        break;}
    case Bed:panelBox(u-110,b-68,220,53,paper);panelBox(u-100,b-92,59,25,pale);panelBox(u-30,b-83,140,68,0x47a8bb);box(u-118,b-122,12,122,wood);break;
    case Wheel:case Dish:{
        line(u-40,b,u,b-95,9,ink);line(u+40,b,u,b-95,9,ink);disc(u,b-95,65,65,shadow);
        for(int i=0;i<10;i++){float r=i*tau/10+sec*.28f;float sx=u+59*sin(r),sy=b-95+59*cos(r);
            line(u,b-95,sx,sy,3,pale);disc(sx,sy,9,9,i%2?trim:red);}
        disc(u,b-95,13,13,active);break;}
    case Water:{
        for(int i=0;i<4;i++)for(int l=0;l<10;l++)oval(u-120+l*26,b-62+i*15+6*sin(sec+i+l),20,12,i%2?0x3e9bc1:0x4db8c8);
        poly(paper,{{u,b-147},{u,b-74},{u-63,b-74}});box(u,b-151,5,88,ink);
        poly(wood,{{u-91,b-71},{u+91,b-71},{u+64,b-46},{u-61,b-46}});break;}
    case Gate:
        panelBox(u-113,b-151,226,151,shadow);
        for(int i=0;i<9;i++)box(u-107,b-145+i*15,214,11,i==3?active:0x4e6981);
        break;
    }
}
void backdrop(int j){
    auto setUp=set[j];auto c=paints[setUp.style];float sec=seconds();
    bool night=data.minutes<360||data.minutes>=1140;bool outside=setUp.style==8||setUp.style==3||setUp.style==9;
    box(0,0,1280,720,ink);box(0,78,1280,230,c.wall);
    for(int k=0;k<8;k++)box(3+160*k,80,155,205,shadow,k%2?25:42);
    auto skyline=[&](int a,int w){
        panelBox(a,93,w,183,night?0x223151:data.weather?0x65819a:0x61b9cf);
        box(a,141,w,126,night?0x595382:0xffba70,70);
        if(!data.weather)oval(a+w*.8f,132,22,22,night?paper:gold);
        for(int k=0;k<w/47;k++){
            float u=a+k*47+3;int h=35+(k*77+j*19)%72;
            box(u,273-h,43,h,night?0x192644:0x487193);
            for(int z=0;z<3;z++)for(int l=0;l<h/20;l++)box(u+6+z*12,279-h+l*18,6,9,(k+l+j+z)%4==1?gold:pale,night?165:92);
        }
        if(data.weather&&display::activeFX(display::Weather))for(int n=0;n<w/7;n++){
            float u=a+6+fmod(n*167+sec*21,w-18),v=98+fmod(n*133+sec*(data.weather==2?49:310),156.f);
            if(data.weather==2)oval(u,v,3,3,milk,179);else line(u,v,u+4,v+11,2,pale);
        }
        if(!outside){box(a+w/2-4,93,8,183,shadow);box(a,165,w,6,shadow);box(a-7,270,w+14,10,c.trim);}
    };
    if(outside)skyline(0,1280);
    else{
        skyline(318,162);skyline(800,162);
        box(0,78,1280,13,c.base);
        for(int i=0;i<3;i++){float u=160+i*480;
            poly(0xffe7a5,{{u-58,98},{u+58,98},{u+139,284},{u-139,284}},25);
            box(u-70,87,140,12,ink);box(u-60,93,120,7,paper);}
    }
    box(0,278,1280,10,c.base);box(0,288,1280,294,c.ground);
    for(int i=0;i<6;i++)for(int k=-1;k<11;k++){
        float y=288+i*49,x=128*k+(i%2)*64;
        box(x,y,127,48,(i+k)%2?c.tile:c.ground);
        box(x,y+1,126,2,pale,14);
    }
    box(0,288,1280,14,ink,55);
    for(int s:{0,1})for(int a=0;a<5;a++)stripe(19+a*22+s*1125,298,11,15,c.trim,5);
    prop(setUp.left,161,281,j,c.trim);prop(setUp.main,640,281,j,c.trim);prop(setUp.right,1119,281,j,c.trim);
    for(int side:{-1,1}){
        float u=640+side*249;
        if(!outside)pot(u,286,.77f,(j+side)%3==0);
        else{box(u-6,156,12,132,shadow);disc(u,151,14,19,gold);oval(u,151,37,43,gold,39);}
    }
    // Always use the actual place label. Combat backgrounds have independent titles.
    box(0,0,1280,78,0x152139);box(0,75,1280,4,c.trim);
    stripe(24,16,73,43,c.trim,7);label(control::number(j+1),64,37,23,ink,1);
    label(names[j],286,37,28,milk,1,0,349);
    label(timeText(),575,30,17,c.trim,1,0,213);
    label(string(weatherNames[data.weather])+"    •    "+to_string(explored())+"/100",575,53,15,pale,1);
    int population=0;for(int k=0;k<castSize;k++)population+=employees[k].room==j&&k!=actorId;
    label(to_string(population)+" vor Ort",743,38,18,milk,1);
    if(!online::inRoom()){box(819,17,197,44,firm::testing?gold:0x2d5168);label(firm::testing?"F9   Testkopie":"F9   Control Center",917,39,18,firm::testing?ink:milk,1);}
    stripe(1041,17,198,44,red);label("ESC   Zurück",1146,39,19,milk,1);
    if(world.effect>0){for(int i=0;i<9;i++)star(537+26*i,164+18*sin(sec*8+i),5+world.effect*3,gold);}
}

void walkers(){
    int j=data.roomId;
    float sec=seconds();auto c=paints[set[j].style];
    vector<int> visible;
    for(int i=0;i<castSize;i++)if(i!=actorId&&employees[i].room==j)visible.push_back(i);
    std::stable_sort(visible.begin(),visible.end(),[](int a,int b){return employees[a].v<employees[b].v;});
    for(int i:visible){
        auto& e=employees[i];float u=e.u,v=e.v;
        bool hot=focus==i||world.pinned==i;
        C tag=hot?gold:world.crew[i].strain>.35?0xff9871:0x8befd6;
        oval(u,v,37,9,ink,145);
        if(hot)oval(u,v,29,6,gold,190);
        bool works=world.crew[i].task==DutyWork&&world.crew[i].aim==j;
        bool coaching=stadt::zeitung::session(i);
        if(coaching)exercise::render(j,i,u,v,.84f,5.f,viewOptions.calm()?1.f:std::fmod(sec+.21f*i,5.f));
        else if(world.crew[i].aim==j&&(world.crew[i].task==DutyClean||world.crew[i].task==DutyFix))exercise::render(world.crew[i].task==DutyClean?63:17,i,u,v,.84f,5.f,std::fmod(sec,5.f));
        else actor(i,u,v-(dance?abs(29*sin(sec*8+i)):0),.84f,u<x?1:-1,e.moving>.3?sin(sec*9+i):.18f*sin(sec*2+i),dance||(works&&sin(sec*3+i)>.75),0);
        box(u-65,v+5,130,23,ink,232);box(u-65,v+5,4,23,tag);
        label(roles[i].name,u+2,v+16,15,tag,1,0,119);
        if(hot||visible.size()<=5){
            box(u-62,v+28,124,20,shadow,228);label(coaching?string(tasks[j]):duty(i),u,v+38,13,milk,1,0,119);
        }
    }
    bool training=exercise::active(j);
    bool driving=!training&&car&&canDrive(j);
    float lift=zeroG?abs(75*sin(sec)):dance?abs(30*sin(sec*8)):0;
    if(training)lift=0;
    oval(x,y+2,49,10,ink,170);oval(x,y+2,39,7,c.trim,170);
    if(driving){
        stripe(x-94,y-63,181,54,gold);box(x-42,y-96,86,42,red);
        for(int d:{-1,1})disc(x+58*d,y-10,23,23,ink);
    }
    if(training)exercise::draw(j);
    else actor(actorId,x,y-(driving?27:0)-lift,1.12f,1,world.wasWalking?sin(sec*10):.3f,pose==1||dance,pose==2);
    if(actorId==devId&&beard)for(int a=0;a<(control::beardLength+9)/10;++a)oval(x+11*sin(sec*3+a*.16f),y-75-lift+a*3,16-a*.25f,7,a%3?0x877162:0xb39d82);
    float top=y-131-lift-(driving?27:0);
    poly(gold,{{x-12,top},{x+12,top},{x,top+11}});
    if(online::inRoom())online::drawVisitors(6+j);
    if(j%10)label("‹",41,435,63,gold);
    if(j%10<9)label("›",1241,435,63,gold);
    if(j>9)label("↑",640,314,26,gold);
    if(j<90)label("↓",640,558,26,gold);
}
void actions(){
    int j=data.roomId;
    const auto& c=paints[set[j].style];
    box(0,580,1280,140,0x11192d);box(0,580,1280,3,c.trim);
    auto chip=[](float x,float w,string s,C bg,C fg){box(x,593,w,39,bg);label(s,x+w/2,613,18,fg,1,0,w-16);};
    chip(28,328,world.errand>=0?"R   Route  /  "+string(names[world.errand]):"R   Auftrag holen",0x293f58,milk);
    chip(370,540,"Enter    /    "+string(tasks[j]),gold,ink);
    chip(924,328,"Tab   Stadtplan",0x293f58,milk);
    label("WASD   Gehen    •    Leertaste   Reden    •    G / X   Helfen / Streit    •    F   Folgen    •    L   Livewerte    •    F6   Rundgang",640,655,17,pale,1,0,1207);
    if(world.resultTime>0&&!map){
        box(260,104,760,87,ink,248);
        box(260,104,6,87,gold);
        label(world.resultTitle,640,129,23,gold,1,0,714,false);
        label(world.resultLine,640,162,20,milk,1,0,714,false);
        box(266,187,754*min(1.f,world.resultTime/world.resultDuration),4,0x6de9cd);
    }
    string status=note;
    if(world.feedback<=0&&world.errand>=0)status=roles[world.caller].name+"    /    "+tasks[world.errand]+"    •    "+names[world.errand]+"    +35 €";
    else if(world.feedback<=0&&focus>=0){
        auto& m=leben::view.values[focus];
        status=roles[focus].name+"    •    "+duty(focus)+"    /    "+(m.steps?"Puls "+unit(m.pulse)+"    •    ":"")+to_string(data.meetings[focus])+" Gespräche";
    }else if(world.feedback<=0&&firm::testing)status="TEST   /   "+control::statusText()+"   •   F9 zurück";
    else if(world.feedback<=0&&status==names[j])status="Klicke auf die Station oder auf einen Kollegen.";
    label(status,640,695,19,0x6de9cd,1,0,1210);
    if(data.cityTarget||parcel>=0){
        string s=parcel>=0?"Paket   /   "+string(names[parcel]):"Express   /   "+string(names[data.cityTarget-1]);
        box(24,91,254,31,ink);label(s,151,106,16,gold,1,0,244);
    }
    if(firm::testing){box(994,91,262,31,ink);label(control::statusText(),1125,106,16,gold,1,0,251);}
}
}
void drawWorld(){
    setting::backdrop(data.roomId);setting::walkers();setting::actions();
    if(map){
        box(0,78,1280,502,ink,215);box(32,94,1216,465,0x1d2b45);
        for(int k=0;k<100;k++){
            int u=49+k%10*119,v=112+k/10*40;
            bool here=k==data.roomId,goal=k==world.errand||k==parcel||k==data.cityTarget-1;
            box(u,v,115,36,here?gold:goal?0xc2523b:visited(k)?0x226457:0x344962);
            label(names[k],u+57,v+17,15,here?ink:milk,1,0,107);
        }
        label("Ziel anklicken    /    Gelb   Hier    •    Rot   Auftrag    •    Grün   Besucht    /    Tab   Schließen",640,534,16,pale,1);
    }
}
