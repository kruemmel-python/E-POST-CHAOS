#pragma once
namespace gross {
void draw(){
    const C band[]={red,0x6bbaff,0x84f795,gold,0xf38bdb,0x6bece8,0xff9858,0xb995ff};
    box(0,0,1280,720,0x1b2440);skyline(true);
    for(int i=0;i<8;i++){
        float x=82+160*i;box(x-71,98,142,498,band[i],13);
        for(int j=0;j<4;j++)stripe(x-67,110+j*108,124,3,band[i],2);
    }
    for(auto& d:state.floors){
        box(d[0],d[2],d[1]-d[0],27,ink);box(d[0],d[2],d[1]-d[0],6,gold);
        for(int j=d[0]+22;j<d[1]-18;j+=42)stripe(j,d[2]+10,18,11,0x4a5b74);
    }
    poster("GROSSKAMPF",202,51,43,gold);
    label("ESC   Zurück",1140,52,21,milk,1);
    label(to_string(clamp((state.limit+59-state.clock)/60,0,180))+" s",915,50,31,milk);
    label(rules[state.kind],573,38,25,milk,1,0,395);
    label(slow()?"ZEITLUPE":state.kind==CaptureCoffee?"A   "+to_string(tally(0))+"    •    "+to_string(tally(1))+"   B":stages[state.stage],573,68,17,gold,1,0,400);
    if(state.kind==CaptureCoffee)for(int j=0;j<2;j++){
        float x=state.floors[0][j]+(j?-44:44),y=state.floors[0][2];C c=j?0x6bbaff:red;
        box(x-39,y-90,78,90,c,62);box(x-39,y-95,78,6,c);label(j?"B":"A",x,y-58,35,c,1);
    }
    if(prizes()){
        float x=state.prizeX,y=state.prizeY;C c=state.lock?pale:gold;
        oval(x,y,30,30,c,67);oval(x,y,22,22,ink);
        if(state.kind==Bean){oval(x,y,13,16,0xd18c52);line(x-4,y-12,x+4,y+12,3,ink);}
        else if(state.kind==CaptureCoffee){
            oval(x+10,y-2,8,7,c);oval(x+11,y-2,4,4,ink);box(x-12,y-10,23,20,c);box(x-15,y+11,30,3,c);
        }else{box(x-13,y-12,26,24,c);box(x-3,y-12,6,24,0xd18c52);}
    }
    for(int i=0;i<8;i++){
        auto& f=state.seats[i];C c=!f.hp?0x87909e:sided()?(state.team[i]?0x6bbaff:red):band[i];
        int x=5+159*i;box(x,607,152,105,ink);box(x,607,152,6,c);
        label("P"+to_string(i+1)+"  "+roles[f.k].name,x+76,632,19,c,1,0,140);
        label(f.hp?to_string(f.stress)+" %":"AUS",x+76,661,29,milk);
        string stat=points()?to_string(state.score[i])+" Pkt.":to_string(f.hp)+"   /   "+to_string(f.ko)+" K.o.";
        label(string(f.human?"● ":"KI ")+(sided()?(state.team[i]?"B   ":"A   "):"")+stat,x+76,689,15,pale,1,0,145);
        box(x,705,f.charge*1.52f,5,f.charge>=50?gold:c);
        if(!f.hp)continue;
        oval(f.x,f.y,36,6,ink,96);
        actor(f.k,f.x,f.y,.82f,f.face,f.vx?sin(state.clock*.2f):0,f.attack>0,f.vy!=0,f.stun>0);
        if(f.shield)oval(f.x,f.y-39,46,53,c,94);
        if(uprising()&&!i&&f.attack>=20){
            bool impact=f.attack<=23;
            oval(f.x,f.y-39,232,166,impact?red:gold,impact?85:46);
            label("SYSTEM OVERRIDE",clamp(f.x,131,1149),clamp(f.y-142,118,548),20,gold,1);
        }
        if(f.attack)line(f.x,f.y-39,f.x+(f.attack>19?150:76)*f.face,f.y-43,6,c);
        box(f.x-19,f.y-105,38,21,c);label("P"+to_string(i+1),f.x,f.y-95,16,ink,1);
    }
    if(state.winner||state.clock<90){
        string s=state.winner==255?"UNENTSCHIEDEN":state.winner?"SIEG  ":uprising()?"RALF GEGEN ALLE":"ACHTUNG!";
        for(int i=0;i<8;i++)if(state.winner!=255&&(state.winner&(1u<<i)))s+=" P"+to_string(i+1);
        stripe(240,226,800,102,ink);label(s,640,277,49,gold,0,0,718);
    }
}
}