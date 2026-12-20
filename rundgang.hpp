#pragma once
namespace firm {
int door=0,level=0,parcelAt=-1,parcelFloor=0;
float worldTime=0,chase=0,ritaX=710,ritaY=325,clockedIn=0;
bool outage=false;
const string floors[]={"Empfang","Produktion","Parkdeck","Versorgung","Untergrund","TATARUS"};
const string sites[][12]={
    {"Drucksaal","Rolltor","Sortierung","Siegelstation","Kran","Verladung","Küche","Lager","Presse","Qualität","Scanner","Retouren"},
    {"Rampe A","Rampe B","Pforte","Werkstatt","Ladestation","Fuhrpark","Waschhalle","Tiefgarage","Kasse","Schranke","Haltestelle","Ausfahrt"},
    {"Strom","Kessel","Notdienst","Lüftung","IT","Werkschutz","Kühlung","Pumpe","Leitwarte","Notstrom","Update","Aufzug"},
    {"Kanal","Schacht","Rohrpost","Tresor","Heizraum","Tunnel","Archiv","Fluchtweg","Weiche","Notruf","Schleuse","Wartung"},
    {"Labor A","Labor B","AURELIS","MYCELIA","TATARUS","Prototyp","Prüfstand","KR IDE","Sensorik","Signal","Debug","Büro 01"}};
string roomLabel(int zone,int i);
bool peer(int i){
    auto& q=online::positions[i];
    return online::inRoom()&&i!=online::visitorIndex()&&q.area==level&&SDL_GetTicks()-q.seen<1500;
}
int hourOfDay(){return (8+data.hour+int(worldTime/24))%24;}
int weather(){return (data.simDay+int(worldTime/32))%5;}
void elevator(int direction){
    if(outage){
        level=5;outage=false;data.lab=1;store();note="Ralf hat den Aufzug aktualisiert. Willkommen unter der Firma!";
    }else{
        int n=data.lab?6:5;level=(level+n+direction)%n;
        note="Aufzug   /   "+floors[level];tone(401,665,.16f);
    }
}
float x=124,y=296,walk=0,autoAt=0;
bool autoShift=false;
const string rooms[]={"Empfang","Kantine","Personalbüro","Umkleide","Serverraum","Konferenz",
    "Training","Betriebsrat","Chefetage","Archiv","Forschung","Parkplatz"};
string roomLabel(int zone,int i){return zone?sites[zone-1][i]:rooms[i];}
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
    if(level)return (level*11+j+hourOfDay()/3)%castSize;
    if(j==1||j==3||j==5||j==10)return first[j];
    int rot=(data.simDay-1+data.hour+int(worldTime/36))%3;
    return rot?(first[j]+(rot==1?11:22))%castSize:first[j];
}
float npcX(int j){return dx(j)+41*sin(walk*(.6f+.03f*j)+j);}
void approach(float elapsed){
    if(panel==26&&autoShift&&!side&&t>=autoAt){
        turn(data.stock<3?0:data.dirt>2?1:data.faults>=2?2:3);autoAt=t+1.6f;
        if(side)autoShift=false;
    }
    if(panel!=22)return;
    worldTime+=elapsed;
    online::worldPosition(level,int(x),int(y),card.pic);
    if(!viewOptions.calm())walk+=elapsed;
    if(!level&&door==3&&worldTime>chase+4){
        chase=worldTime+7;ritaX=dx(3);ritaY=dy(3);note="Rita   /   Frisch gewischt! Stehen bleiben!";
    }
    if(!level&&chase>worldTime){
        ritaX+=clamp(x-ritaX,-elapsed*174,elapsed*174);ritaY+=clamp(y-ritaY,-elapsed*174,elapsed*174);
        if(abs(ritaX-x)+abs(ritaY-y)<32){chase=worldTime;bond(5,-1);note="Rita drückt dir den Wischmopp in die Hand.";}
    }
    if(!level&&hourOfDay()>8&&door==5&&worldTime>clockedIn){
        clockedIn=worldTime+80;note="Stefan   /   Schon so spät? Das kommt ins Notizbuch!";bond(3,-1);
    }
    if(!level&&door==1&&!data.stock&&worldTime>clockedIn){
        note="Klaus   /   Ohne Kaffee streike ich!";bond(0,-1);clockedIn=worldTime+10;
    }
    if(parcelAt>=0&&parcelFloor==level)for(int j=0;j<online::worldPlaces;j++)if(peer(j)){
        auto& q=online::positions[j];
        if(abs(q.x-dx(parcelAt))<90&&abs(q.y-dy(parcelAt))<85){
            parcelAt=-1;data.errands++;note="Im Team zugestellt!   /   "+drawCard(data.errands+data.day);store();break;
        }
    }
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
int campusSite(int floor,int id){
    constexpr int target[6][12]={
        {0,2,6,3,10,7,15,7,5,87,11,8},{1,99,16,1,42,36,2,16,1,88,10,37},
        {36,36,0,65,46,8,47,8,26,49,41,99},{86,86,98,65,10,0,85,86,83,98,12,8},
        {13,13,16,26,13,17,87,13,48,98,13,27},{11,25,31,32,25,34,88,12,88,82,12,5}
    };
    return target[floor][id];
}
void hall(){
    bool night=hourOfDay()>=19||hourOfDay()<6;
    const C walls[]={0x263855,0x433849,0x233d42,0x3c4651,0x1d2340,0x13444e};
    box(0,98,1280,479,walls[level]);
    const string states[]={"Sonne","Regen","Nebel","Schnee","Gewitter"};
    label(floors[level]+"   /   "+to_string(hourOfDay())+" Uhr   /   "+states[weather()],812,61,20,milk,1,0,405);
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
        stripe(a-92,top,181,38,c,5);label(roomLabel(level,i),a,top+18,19,ink,1,0,164);
        box(a-56,top+38,112,113,ink);box(a-49,top+45,98,106,i==door?0xff7c51:0x566589);
        box(a-37,top+56,74,45,0x1d324a);
        box(a-45,top+47,90,5,c);box(a-50,top+146,100,5,0x21394a);
        if(i==door){
            box(a-95,top+39,5,116,gold);box(a+87,top+39,5,116,gold);
            stripe(a-65,b+19,124,18,gold,6);
        }
        if(!level&&i==1)for(int n=0;n<3;n++)oval(a+38,top+103-9*n+sin(walk*4+n)*3,4,8,milk,152);
        if(!level&&i==4)for(int n=0;n<6;n++)box(a-48,top+65+n*12,6,4,(n+int(walk*4))%3?0x4bddac:red);
        if(!level&&i==10)for(int n=0;n<3;n++)disc(a-34+n*22,top+115,6,6,n==1?gold:0x5ce8d8);
        box(a+30,top+111,10,6,milk);
        label((i<9?"0":"")+to_string(i+1),a,top+79,18,c,1);
        box(a-87,b-43,21,18,ink);
        for(int n=-1;n<=1;n++)oval(a-77+n*7,b-51+n*3,6,13,n?0x47cf98:0x98ec7e);
        if(level==1){box(a-92,b-29,184,19,ink);parcel(a-76+fmod(walk*52+i*7,153.f),b-52,26);}
        if(level==2){float u=a+16*sin(walk+i);box(u-68,b-57,136,35,c);box(u-39,b-87,74,32,c);for(int d:{-1,1})disc(u+44*d,b-22,13,13,ink);}
        if(level==3||level==4)for(int j=0;j<2;j++)line(a-101,b-36+16*j,a+101,b-36+16*j,10,j?0x956b44:0x50729a);
        if(level==5)for(int j=0;j<5;j++)box(a-45,b-109+j*14,94,5,(j+i+int(walk))%3?0x45cad8:gold);
        if(parcelFloor==level&&i==parcelAt)star(a,b-97,23,gold);
        if(!level&&i==3&&chase>worldTime)continue;
        auto u=i==door?a+54:npcX(i);
        if(!level&&i==1&&!data.stock)u=x+38;
        oval(u,b-8,32,5,ink,95);
        actor(npc(i),u,b-9,.74f,i==door?-1:cos(walk*(.6f+.03f*i)+i)>0?1:-1,sin(walk*7),0,0);
    }
    if(night)box(0,98,1280,479,ink,35);
    if(display::activeFX(display::Weather)){
        if(weather()==2)box(0,98,1280,479,milk,42);
        if(weather()==3||weather()==1||weather()==4)for(int j=0;j<91;j++){
            float u=(j*273)%1280+8*sin(walk+j),v=108+fmod(49*j+walk*(weather()==3?46:267),450.f);
            if(weather()==3)disc(u,v,3,3,milk);else line(u,v,u-5,v+13,1,pale);
        }
        if(weather()==4&&viewOptions.value[5]&&int(walk*5)%58==0)box(0,98,1280,479,milk,72);
    }
    if(!level&&chase>worldTime)actor(5,ritaX,ritaY,.9f,x<ritaX?-1:1,sin(walk*12),1,0);
    online::drawVisitors(level);
    oval(x,y+15,44,9,ink,130);actor(card.pic,x,y+14,1.04f,x>dx(door)?-1:1,sin(walk*8),0,0);
    star(x,y-107,13,gold,5,walk);int friendId=npc(door);
    label(roomLabel(level,door)+"   /   "+(parcelAt>=0?"→ "+floors[parcelFloor]+"   "+roomLabel(parcelFloor,parcelAt):level?"Zustellung":hints[door])+"     •     "+roles[friendId].name+"   /   "+relation(friendId),640,598,23,gold,1,0,1130);
    label("WASD   Laufen    /    Pfeile   Tür    /    Q E   Aufzug    /    Enter   Öffnen    /    Leertaste   Reden    /    M   Auftrag    /    Tab   Firma",640,632,19,pale,1);
}
void delivery(){
    if(parcelAt<0){parcelFloor=(level+1+data.errands%4)%5;parcelAt=(door+data.simDay+data.errands*3)%12;}
    if(parcelFloor==level&&door==parcelAt){
        parcelAt=-1;data.errands++;note="Zugestellt!   /   "+drawCard(data.day+data.errands);store();
    }else note="Lieferung nach "+floors[parcelFloor]+"   /   "+roomLabel(parcelFloor,parcelAt);
}
void speak(){
    if((!level&&door==10)||(level==3&&door==10)){outage=true;note="Ralf   /   Update läuft … Aufzug bitte NICHT benutzen!";return;}
    int k=npc(door);bond(k,1);
    leben::signal(k,epclife::Help,card.pic,campusSite(level,door));
    note=roles[k].name+"   /   "+(card.top==5&&card.hero!=5?"Schon wieder gegen Rita verloren?":data.loss[k]>data.wins[k]?"Noch eine Revanche?":data.bonds[k]>=14?"Ich halte dir in der Pause einen Platz frei.":wardrobe::lineFor(k));
    if(!store())note="Firmenakte konnte nicht gesichert werden";
}
void room(bool bots,bool coffee){
    if(door==parcelAt&&level==parcelFloor){delivery();return;}
    if(level==3&&door==10){speak();return;}
    if(online::inRoom()){delivery();return;}
    if(level==5&&door==11){panel=34;selection=0;return;}
    if(level){opt.rule=Classic;opt.stage=(level*7+door+22)%arenaCount;panel=0;startMatch(false,bots);return;}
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
