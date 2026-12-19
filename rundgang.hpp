#pragma once
namespace firm {
int door=0;
float x=124,y=296,walk=0,autoAt=0;
bool autoShift=false;
const string rooms[]={"Empfang","Kantine","Personalbüro","Umkleide","Serverraum","Konferenz",
    "Training","Betriebsrat","Chefetage","Archiv","Forschung","Parkplatz"};
const string hints[]={"Zum Ausweis","Essensschlacht","Bilanz ansehen","Figur gestalten","Online spielen","Pokal starten",
    "Im Training üben","Aufträge prüfen","Chefvisite","Replay öffnen","TATARUS","Stapler-Rennen"};
const string headlines[]={"Klaus trinkt den letzten Kaffee","Rita stoppt den Betrieb wegen Schmutz","Torsten repariert den Drucker",
    "Drucker nach 30 Sekunden wieder defekt","Stefan ordnet Überstunden an","Ralf installiert ein Update. Drei neue Bugs!",
    "Geschäftsführung ruft Krisenstab ein","Belegschaft erkämpft den Feierabend"};
const int crew[]={0,5,1,1,3,devId,18,13};
const string actions[]={"Kaffee kaufen","Wischen helfen","Fehler beheben","Pause geben"};
string hours(){return to_string(8+data.hour)+":00";}
string relation(int v){return data.bonds[v]>=14?"Freund":data.bonds[v]&&data.bonds[v]<7?"Rivale":"Kollege";}
void bond(int who,int change){
    auto& n=data.bonds[who];n=clamp((n?n:10)+change,1,20);
}
void turn(int choice){
    auto& d=data;
    int event=d.hour;
    if(event==6&&d.morale>=57&&d.faults<4)event=7;
    if(event==7&&d.hour==7&&d.morale<40)event=6;
    if(event==0)d.stock=max(0,d.stock-8);
    if(event==1)d.dirt+=4;
    if(event==2)d.faults=max(0,d.faults-1);
    if(event==3)d.faults+=2;
    if(event==4)d.morale-=15;
    if(event==5)d.faults+=3;
    if(event==6)d.morale-=12;
    if(event==7)d.morale+=10;
    const int staff[]={0,5,1,13};
    bond(staff[choice],2);bond(crew[event],crew[event]==staff[choice]?1:-1);
    if(choice==0)d.stock+=8;
    if(choice==1)d.dirt=max(0,d.dirt-6);
    if(choice==2)d.faults=max(0,d.faults-4);
    if(choice==3){d.morale+=18;bond(3,-1);}
    d.stock=clamp(d.stock,0,100);d.dirt=min(100,d.dirt);d.faults=min(100,d.faults);
    d.morale=clamp(d.morale+(d.stock?2:-5)-(d.dirt>2?4:0)-(d.faults>2?6:0),0,100);
    d.paper[d.hour++]=event;
    note=headlines[event];
    if(d.hour==8){
        std::copy_n(d.paper,8,d.previous);d.hour=0;d.simDay++;side=1;
        note=d.morale>=60?"Schicht gerettet!":"Krisenstab tagt morgen erneut.";
    }
    if(!store())note="Firmenakte konnte nicht gesichert werden";
}
float dx(int i){return 128+205*(i%6);}
float dy(int i){return 297+224*(i/6);}
int npc(int j){
    constexpr int first[]={27,0,18,5,1,3,9,13,17,8,10,26};
    int rot=(data.simDay-1+data.hour)%3;
    return rot?(first[j]+(rot==1?11:22))%castSize:first[j];
}
float npcX(int j){return dx(j)+41*sin(walk*(.6f+.03f*j)+j);}
void approach(float elapsed){
    if(panel==26&&autoShift&&!side&&t>=autoAt){
        turn(data.stock<3?0:data.dirt>2?1:data.faults>=2?2:3);autoAt=t+1.6f;
        if(side)autoShift=false;
    }
    if(panel!=22)return;
    if(!viewOptions.calm())walk+=elapsed;
    auto keys=SDL_GetKeyboardState(nullptr);
    float h=0,v=0;
    if(win&&SDL_GetKeyboardFocus()==win){
        h=keys[SDL_SCANCODE_D]-keys[SDL_SCANCODE_A];v=keys[SDL_SCANCODE_S]-keys[SDL_SCANCODE_W];
        for(auto pad:pads)if(pad){
            int a=SDL_GetGamepadAxis(pad,SDL_GAMEPAD_AXIS_LEFTX),b=SDL_GetGamepadAxis(pad,SDL_GAMEPAD_AXIS_LEFTY);
            if(abs(a)>9000)h=a/32768.f;
            if(abs(b)>9000)v=b/32768.f;
        }
    }
    if(h||v){
        x=clamp(x+h*elapsed*360,54.f,1226.f);y=clamp(y+v*elapsed*360,278.f,550.f);
        door=clamp(int((x-25)/205),0,5)+(y>407?6:0);note.clear();
    }else{
        float speed=min(1.f,elapsed*12);
        x+=(dx(door)-38-x)*speed;y+=(dy(door)-y)*speed;
    }
}
void hall(){
    box(0,98,1280,479,0x263855);
    for(int row=0;row<2;row++){
        float floor=dy(6*row);
        box(0,floor-31,1280,94,0x466280);
        for(int j=0;j<20;j++)line(64*j,floor-31,64*j-46,floor+63,2,0x354c6d);
        box(0,floor+15,1280,3,0xacc7d7);
        box(0,floor+47,1280,6,0xe6bc68);
    }
    for(int i=0;i<12;i++){
        float a=dx(i),b=dy(i),top=b-179;
        C c=i==door?gold:0x91c5cd;
        stripe(a-92,top,181,38,c,5);label(rooms[i],a,top+18,19,ink,1,0,164);
        box(a-56,top+38,112,113,ink);box(a-49,top+45,98,106,i==door?0xff7c51:0x566589);
        box(a-37,top+56,74,45,0x1d324a);box(a+30,top+111,10,6,milk);
        label((i<9?"0":"")+to_string(i+1),a,top+79,18,c,1);
        box(a-87,b-43,21,18,ink);
        for(int n=-1;n<=1;n++)oval(a-77+n*7,b-51+n*3,6,13,n?0x47cf98:0x98ec7e);
        auto u=i==door?a+54:npcX(i);oval(u,b-8,32,5,ink,95);
        actor(npc(i),u,b-9,.74f,i==door?-1:cos(walk*(.6f+.03f*i)+i)>0?1:-1,sin(walk*7),0,0);
    }
    oval(x,y+15,44,9,ink,130);actor(card.pic,x,y+14,1.04f,x>dx(door)?-1:1,sin(walk*8),0,0);
    star(x,y-107,13,gold,5,walk);int friendId=npc(door);
    label(rooms[door]+"   /   "+hints[door]+"     •     "+roles[friendId].name+"   /   "+relation(friendId),640,598,23,gold,1,0,1130);
    label("WASD   Laufen     •     Pfeile   Tür     •     Enter   Öffnen     •     Leertaste   Reden     •     Tab   Simulation",640,632,19,pale,1);
}
void speak(){
    int k=npc(door);bond(k,1);
    note=roles[k].name+"   /   "+(card.top==5&&card.hero!=5?"Schon wieder gegen Rita verloren?":data.loss[k]>data.wins[k]?"Noch eine Revanche?":data.bonds[k]>=14?"Ich halte dir in der Pause einen Platz frei.":wardrobe::lineFor(k));
    if(!store())note="Firmenakte konnte nicht gesichert werden";
}
void room(bool bots,bool coffee){
    int route[]={8,-1,22,11,4,2,0,24,0,13,19,0};
    panel=0;
    if(door==1||door==6||door==8||door==11||door==5){
        opt.rule=door==1?Canteen:door==6?Practice:door==8?Chief:door==5?Cup:Forklift;
        if(coffee&&door==1&&card.a[Coffee]>=100){opt.rule=Classic;slot[1]=0;mode[1]=3;mode[2]=mode[3]=0;opt.difficulty=9;opt.lives=1;opt.eventPick=0;}
        startMatch(false,bots);return;
    }
    portal::dispatch(door==9&&coffee?10:door==0&&coffee?24:route[door]);
    if(door==10)research=true;
}
void sim(){
    auto& d=data;int who=crew[d.hour];
    if(side){
        box(78,116,1124,475,milk);
        stripe(97,129,1086,70,red);label("DAS SCHICHTBLATT     /     AUSGABE "+to_string(d.simDay-1),640,164,34,milk);
        if(d.simDay==1)label("Die erste Ausgabe erscheint nach acht Entscheidungen.",640,384,26,ink,1);
        else for(int j=0;j<8;j++){
            float y=242+43*j;
            label(to_string(8+j)+":00",202,y,21,red,1);
            label(headlines[d.previous[j]],700,y,24,ink,1,0,832);
        }
        label("Tab   Zurück zur Schicht",640,623,22,gold,1);return;
    }
    stripe(70,124,548,429,0x273b57);stripe(656,124,550,429,0x24304c);
    label("TAG "+to_string(d.simDay)+"     /     "+hours(),346,168,34,gold);
    actor(who,344,416,1.86f,1,0,1,0);
    label(roles[who].name+"   /   "+relation(who),346,452,23,milk,1);
    label(headlines[d.hour==6&&d.morale>=57&&d.faults<4?7:d.hour==7&&d.morale<40?6:d.hour],346,502,19,gold,1,0,494);
    label("Stimmung "+to_string(d.morale)+" %   •   Kaffee "+to_string(d.stock),932,179,25,milk,1);
    label("Schmutz "+to_string(d.dirt)+"     /     Bugs "+to_string(d.faults),932,223,21,pale,1);
    for(int j=0;j<4;j++){
        stripe(710,266+64*j,445,54,j==selection?gold:ink);
        label(actions[j],933,292+64*j,23,j==selection?ink:milk,1);
    }
    label(autoShift?"F6   KI anhalten":"↑ ↓   Entscheiden    /    Enter   Eine Stunde    /    F6   KI    /    Tab   Zeitung    /    F10   Rundgang",640,615,20,pale,1);
}
}
