#pragma once
namespace campus {
void drawWorld(){
    int j=data.roomId;
    if(decor[j]>=41)nightScene(decor[j]);else workplace(decor[j]);
    box(0,0,1280,98,ink);
    box(0,280,1280,311,0x151f36,224);
    for(int k=0;k<8;k++)line(0,277+43*k,1280,277+43*k,2,0x273953);
    for(int k=0;k<13;k++)line(k*105,280,k*105,591,2,0x273953);
    if(j==0)for(int k=0;k<3;k++)actor(20+k,80+std::fmod(clock*121+414*k,1110.f),364,.7f,1,1,0,0);
    if(j==2||j==3||j==10||j==16||j==18)for(int i=0;i<5;i++){
        float u=156+i*208;stripe(u,152,146,111,ink);
        if(j==16)::parcel(u+66,214,44);
        else if(j==2){oval(u+66,211,45,20,milk);oval(u+66,206,34,11,0xab6531);}
        else if(j==18){disc(u+72,198,44,34,pale);box(u+46,184,52,15,ink);box(u+56,188,28,5,red);}
        else for(int l=0;l<6;l++)box(u+16,164+l*14,115,8,(l+int(t))%3?0x344c65:0x34e6be);
    }
    if(j==8){stripe(95,285,267,108,0x29354a);label("AUFZUG",222,336,19,gold,1);}
    if(j==14)for(int i=0;i<11;i++){oval(129+100*i,190+25*sin(i),10,10,i%2?red:gold);}
    if(j==15)for(int i=0;i<4;i++){float u=145+300*i;line(u,214,u+128,214,11,pale);for(int a:{0,107})box(u+a,176,22,77,ink);}
    if(j==9){oval(642,379,137,63,milk);oval(642,379,128,55,ink);label("H",640,375,84,gold);}
    if(j==12){
        for(int i:{0,1}){
            float u=396+471*i;oval(u,373,26,38,ink);oval(u,373,21,32,pale);
            line(u,341,u,317,4,ink);line(u,317,u+91,284,4,ink);box(u-4,350,8,17,ink);
        }
        stripe(798,302,59,48,0xb45337);oval(825,305,28,8,ink);
        for(int i=0;i<3;i++)oval(810+i*12,282+9*sin(i+t),4,11,milk,97);
        stripe(162,186,956,61,ink);label("Bitte nicht stören. Ich behebe gerade einen Fehler, den ich gestern eingebaut habe.",640,216,21,gold,1);}
    if(j==8||car){
        float u=car?x:442,v=car?y:417;stripe(u-102,v-66,205,61,gold);box(u-57,v-97,107,39,red);
        for(int i:{-61,61})disc(u+i,v-9,24,24,ink);
    }
    for(int i=0;i<castSize;i++){
        auto& e=employees[i];if(i==actorId||e.room!=j)continue;
        float u=e.u,v=e.v;oval(u,v,31,9,ink,133);
        actor(i,u,v,.89f,u<x?1:-1,.6f,0,0);
        label(roles[i].name,u,v+16,15,focus==i?gold:milk,1,0,115);
    }
    if(!data.minutes||data.merges)actor(47,240+73*cos(clock),344+22*sin(clock),1.2f,1,0,0,1);
    actor(actorId,x,y-(car?27:0),1.14f,1,1,pose==1,pose==2);
    if(online::inRoom())online::drawVisitors(6+j);
    if(data.weather&&(j==0||j==9||j==14||j==20||j==28||j==39))for(int n=0;n<75;n++){
        float a=std::fmod(117*n+24*clock,1280.f),b=std::fmod(53*n+clock*(data.weather==2?72:420),580.f);
        if(data.weather==2)oval(a,b,3,3,milk,179);else line(a,b,a+5,b+11,2,pale);
    }
    stripe(33,26,929,54,0x263953);
    label(names[j],305,52,31,gold,1,0,505);
    label(to_string(data.minutes/60)+":"+(data.minutes%60<10?"0":"")+to_string(data.minutes%60)+"   /   "+to_string(explored())+" von 40",791,52,23,milk,1);
    stripe(1045,36,180,51,red);label("ESC   Zurück",1135,60,20,milk,1);
    if(j%5)label("‹",48,420,65,gold);
    if(j%5<4)label("›",1233,420,65,gold);
    if(j>4)label("↑",640,279,25,gold);
    if(j<35)label("↓",640,559,25,gold);
    if(parcel>=0){stripe(23,102,389,45,ink);label("Ziel   /   "+string(names[parcel]),216,124,17,gold,1,0,365);}
    box(0,585,1280,135,ink);
    if(focus>=0){
        int k=focus;string last=data.memories[k]?names[data.memories[k]-1]:"Erstkontakt";
        label(roles[k].name+"    /    "+last+"     •     "+to_string(data.meetings[k])+" Gespräche     +"+to_string(data.favors[k])+" Gefallen     −"+to_string(data.disputes[k])+" Streit",640,607,18,gold,1);
    }else label("Enter   /   "+string(tasks[j]),640,607,19,gold,1);
    label("WASD   Gehen    •    Tab   Plan    •    Leertaste   Reden    •    G / X   Helfen / Streit    •    Enter   Aktion    •    F6   Rundgang",640,640,18,milk,1,0,1203);
    if(map){
        stripe(65,118,1150,428,ink);
        for(int k=0;k<40;k++){
            float u=88+k%5*222,v=149+k/5*45;
            stripe(u,v,213,40,k==j?gold:visited(k)?0x226457:0x283550);
            label(names[k],u+107,v+20,19,k==j?ink:milk,1,0,194);
        }
        label("Ziel anklicken zum automatischen Gehen",640,526,15,pale,1);
    }
}
void office(){
    for(int j=0;j<11;j++){
        int u=j<9?82+302*(j/3):1009,v=j<9?178+111*(j%3):259+(j-9)*121;
        if(j<9&&j%3==0)label(std::array<string,3>{"ENTWICKLER","FORSCHER","INGENIEUR"}[j/3],u+134,139,23,gold);
        if(j<9&&j%3<2)line(u+131,v+64,u+131,v+111,5,pale);
        stripe(u,v,j<9?265:201,70,j==selection?gold:data.tree&(1<<j)?0x147159:ready(j)?0x3c5171:0x26334c);
        label(research[j],u+(j<9?132:99),v+34,22,j==selection?ink:milk,1,0,j<9?246:190);
    }
    for(int j:{0,1}){oval(1053+j*84,529,24,37,pale);line(1053+j*84,489,1053+j*84,457,5,milk);line(1053+j*84,492,1053+j*84,513,4,ink);}
    label("Forschungspunkte   "+to_string(labPoints())+"   /   2 Räume, 1 Lieferung oder 4 Partien bringen 1 Punkt",504,533,18,milk,1,0,837);
    label("Pfeile   Projekt    /    Enter   Lernen    /    Tab   Ins Büro    /    Leertaste oder F6   Testkampf",640,611,20,gold,1);
}
void archiveView(){
    int a=selection;
    for(int j=a/52*52;j<min(102,a/52*52+52);j++){
        float u=72+88*(j%13),v=130+89*((j%52)/13);
        stripe(u,v,79,80,j==a?gold:data.eggs[j]?0x176659:0x283658);
        if(data.eggs[j])star(u+40,v+33,21,j==a?ink:gold,5);
        label(to_string(j+1),u+40,v+59,16,a==j?ink:milk,1);
    }
    label(secrets[a],640,522,31,gold,1);
    label(data.eggs[a]?"Gefunden   •   "+string((a<32||a>=72)?"Personalakte":names[a-32]):(a<32||a>=72)?"Noch gesperrt":"Benutze die Station im Raum "+string(names[a-32]),640,569,20,milk,1);
    label("Pfeile   Blättern   /   "+to_string(std::count(std::begin(data.eggs),std::end(data.eggs),1))+" von 102   /   Enter   Zum Campus",640,625,20,pale,1);
}
int selectionPlayer=0,transferTarget=8;
void newsroom(){
    auto& d=data;broadcast::fixture();int a=broadcast::a,b=broadcast::b;
    int host=broadcaster?32:7;
    stripe(65,124,1150,338,0x19314d);
    for(int j=0;j<8;j++)box(73+144*j,136,137,305,j%2?0x224769:0x1d3b59);
    actor(host,255,424,2,1,0,int(t*2)%3==0,0);actor(selection==7&&d.monthlyGoals?d.goalHero:d.roundsTV?d.scorer:a,1039,424,2,-1,0,0,0);
    stripe(354,158,571,235,ink);
    label("E-POST TV     •     "+string(broadcaster?"CHAT-BERT":"BIRGIT"),640,194,25,gold,1);
    string topic[]={"Taktik","Spieler des Tages","Panne des Tages","Interview","Saisonrückblick","Transfermarkt","Lazarett","Tor des Monats"};
    label(topic[selection],640,255,28,milk);
    string headline=roles[a].name+" gegen "+roles[b].name+"   /   "+to_string(broadcast::prediction())+" % für "+roles[a].name;
    if(selection==1||selection==2)headline=d.roundsTV?roles[selection==1?d.scorer:d.flop].name+(selection==1?" entscheidet die Partie":" verpasst den Feierabend"):"Noch kein Ergebnis";
    if(selection==3)headline=speech(d.roundsTV?d.scorer:a);
    if(selection==4)headline=d.seasonNo==1?"Die erste Saison läuft":roles[d.champions[(d.seasonNo-2)%12]].name+" ist Meister";
    if(selection==5)headline=roles[d.order[selectionPlayer]].name+"  ↔  "+roles[d.order[transferTarget]].name+"    /   Enter tauscht vor dem ersten Spiel";
    if(selection==6){int k=d.order[selectionPlayer];headline=roles[k].name+(d.injury[k]?"   /   Noch "+to_string(d.injury[k])+" Spiele Schonzeit":"   /   Fit");}
    if(selection==7)headline=d.monthlyGoals?roles[d.goalHero].name+"   /   Tore in einem Spiel   "+to_string(d.monthlyGoals):"Noch kein eigenes Tor im Firmenfußball";
    label(headline,640,323,20,pale,1,0,534);
    stripe(90,417,1100,64,red);
    int idx=d.roundsTV?(d.roundsTV-1-int(t/4)%min(12,d.roundsTV)+12)%12:0;
    label(d.roundsTV?"SPORT   /   "+roles[d.headlines[idx]/castSize].name+" gewinnt gegen "+roles[d.headlines[idx]%castSize].name:"SPORT    /    Neue Saison in der Firmenliga",640,446,24,milk,1);
    label("↑ ↓   Ressort   /   ← →   Personal   /   G   Tauschpartner   /   Tab   Moderation   /   H   Highlights",640,555,20,gold,1);
    label("Leertaste   Live zum Spiel     /     F6   Dauersendung",640,610,20,milk,1);
}
void arcade(){
    const string games[]={"Pakete fangen","Toner ausweichen","Sortierband"};
    label(games[arcadeMode]+"   •   "+to_string(points)+" Punkte   /   Rekord "+to_string(data.arcade[arcadeMode]),640,133,26,gold);
    for(int j=0;j<5;j++)box(320+j*130,173,123,340,column==j?0x294962:0x1d2b45);
    float v=clamp(1-(until-t)/1.44f,0.f,1.f);
    ::parcel(382+lineId*130,196+262*v,46);
    if(arcadeMode==2)label(to_string(1+lineId%3),382+lineId*130,196+262*v,24,ink);
    actor(actorId,382+130*column,505,.84f,1,0,0,0);
    label("← →   Bewegen    /    Tab   Spiel wechseln    /    F6   Autopilot",640,576,20,milk,1);
    label(arcadeMode==2?"Stelle dich unter die Spur mit der Paketnummer (1 bis 3)":arcadeMode?"Bleib dem Toner fern!":"Fange die Pakete auf!",640,620,19,gold,1);
}
void draw(){
    auto f=std::array<void(*)(),7>{drawWorld,nullptr,office,archiveView,newsroom,nullptr,arcade}[panel-36];
    if(f)f();
}
void update(float dt){
    check();senses(dt);
    if(panel==36)tick(dt);
    if(panel==42&&until<=t){
        bool ok=arcadeMode==2?column==lineId%3:(column==lineId)!=(arcadeMode==1);
        points=ok?points+1:0;
        if(!autoWalk&&points>data.arcade[arcadeMode]){data.arcade[arcadeMode]=points;dirty=true;}
        lineId=int(scramble(++round+data.day)%5);until=t+max(.66f,1.44f-points*.04f);
        if(autoWalk)column=arcadeMode==0?lineId:arcadeMode==1?(lineId+1)%5:lineId%3;
    }
}
void input(SDL_Keycode k,int h,int v){
    if(panel==36){
        if(!online::inRoom()&&(k==SDLK_L||k==SDLK_M)){extraOpen(k==SDLK_L?43:44);return;}
        if(k==SDLK_TAB)map=!map;
        if(k==SDLK_F6)autoWalk=!autoWalk;
        if(k==SDLK_RETURN)interact();
        if(k==SDLK_SPACE||k==SDLK_G||k==SDLK_X)converse(focus,(k==SDLK_G)-(k==SDLK_X));
        if(h||v)move(58*h,49*v);
    }else if(panel==38){
        selection=(selection+11+v+3*h)%11;
        if(k==SDLK_RETURN)unlock(selection);
        if(k==SDLK_TAB){panel=36;start();room(12);actorId=devId;}
        if(k==SDLK_SPACE||k==SDLK_F6){
            broadcast::duel(38,devId,47,k==SDLK_F6,45);
            if(broadcast::active()){
                p[0].super=(data.tree&1024)?100:5*std::popcount(unsigned(data.tree));
                p[0].compiler=(data.tree&512)?100:0;
                if(data.tree&56)p[0].inv+=60;
                if(data.tree&448)p[0].hp++;
            }
        }
    }else if(panel==39){
        selection=(selection+102+h+13*v)%102;
        if(k==SDLK_RETURN){panel=36;start();}
    }else if(panel==40){
        selection=(selection+8+v)%8;selectionPlayer=(selectionPlayer+castSize+h)%castSize;
        if(k==SDLK_G)transferTarget=(transferTarget+1)%castSize;
        if(k==SDLK_TAB)broadcaster=1-broadcaster;
        if(k==SDLK_RETURN&&selection==5&&!data.match){std::swap(data.order[selectionPlayer],data.order[transferTarget]);data.transfer++;dirty=true;save();}
        if(k==SDLK_H&&studio::length()){panel=13;studio::supercut=true;studio::index=0;studio::playing=true;}
        if(k==SDLK_SPACE||k==SDLK_F6){panel=29;broadcast::start(k==SDLK_F6);}
    }else if(panel==42){
        column=clamp(column+h,0,4);
        if(k==SDLK_TAB){arcadeMode=(arcadeMode+1)%3;points=0;until=t+1.44f;}
        if(k==SDLK_F6){autoWalk=!autoWalk;points=0;}
    }
}
void click(float u,float v,int b){
    if(panel==36&&map){
        if(u>=88&&u<1198&&v>=149&&v<509)destination=int(u-88)/222+5*(int(v-149)/45);
        map=false;return;
    }
    if(panel==36&&v<575){destination=-1;move(u-x,v-y);return;}
    if(panel==38){
        if(u>=82&&u<988&&v>=178&&v<511)selection=int(u-82)/302*3+int(v-178)/111;
        else if(u>=1009&&v>=259&&v<501)selection=9+int(v-259)/121;
        else{input(SDLK_TAB,0,0);return;}
    }
    if(panel==39&&u>=72&&u<1216&&v>=130&&v<486){selection=min(101,selection/52*52+int(u-72)/88+13*(int(v-130)/89));return;}
    if(panel==40){input(SDLK_DOWN,0,1);return;}
    if(panel==42){column=clamp(int(u-320)/130,0,4);return;}
    input(b==SDL_BUTTON_RIGHT?SDLK_SPACE:SDLK_RETURN,0,0);
}
}
