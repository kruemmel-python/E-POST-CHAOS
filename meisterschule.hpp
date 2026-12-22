#pragma once
namespace firm {
int trainee=devId;
int seats[8]={0,1,2,3,4,5,6,devId};
int largeRule=Classic;
const string office[]={"Wandfarbe","Teppich","Schreibtisch","Pflanzen","Monitor","Pokale"};
const string tracks[]={"Entwickler","Forscher","Techniker"};
const string skills[][3]={{"Debugger","Compiler","Multicore"},{"TATARUS","AURELIS","MYCELIA"},{"Reparatur","Hardware","Robotik"}};
int freePoints(int k){auto a=data.skills[k];return data.experience[k]/300-a[0]-a[1]-a[2];}
int target(int k){return (k+11+data.prestige[k]%34)%castSize;}
void lifeKey(SDL_Keycode k,int h,int v,bool ok,bool tab){
    if(panel==29&&broadcast::marathon::key(k))return;
    bool bots=k==SDLK_F6;
    if(panel==29||panel==30){
        if(tab){panel=panel==29?30:29;side=data.match%8;return;}
        if(panel==29&&(k==SDLK_1||k==SDLK_2))broadcast::pick=k==SDLK_1?0:1;
        if(panel==29&&k==SDLK_H&&studio::length()){
            panel=13;studio::index=0;studio::playing=studio::supercut=true;studio::phase=0;return;
        }
        if(panel==30)side=(side+h+8)%8;
        if(ok||bots)broadcast::start(bots);
        return;
    }
    if(panel==31){
        trainee=(trainee+castSize+h+tab)%castSize;
        selection=(selection+v+5)%5;
        int j=trainee;
        if(ok&&selection<3){
            auto& z=data.skills[j][selection];
            if(freePoints(j)>0&&z<10){z++;store();}
            else note="Alle 300 XP ein Talentpunkt   /   Höchstens 10 je Zweig";
        }else if(ok&&selection==4){
            if(data.exam[j]){
                data.experience[j]=data.exam[j]=0;data.prestige[j]++;std::fill_n(data.skills[j],3,0);store();
                note="Prestige erreicht. Ein neuer Lehrgang beginnt.";
            }else note="Zuerst die Prüfung bestehen";
        }else if(bots||(ok&&selection==3)||k==SDLK_SPACE){
            if(k==SDLK_SPACE)selection=0;
            if(selection==3&&data.experience[j]<9900){note="Prüfung ab Level 100";return;}
            broadcast::duel(panel,j,target(j),bots,29+j%12);
        }
    }
    if(panel==33){
        selection=(selection+6+v)%6;
        int& n=data.furniture[selection];int limit=min(6,2+card.a[Games]/4+data.errands/2);
        if(h||ok){n=(n+h+ok+limit)%limit;store();}
        if(tab||bots)broadcast::duel(33,card.pic,target(card.pic),bots,(card.a[Games]+3)%arenaCount);
    }
    if(panel==34){
        selection=(selection+4+v+h)%4;
        if(ok||bots){
            if(selection==2&&!data.lab){note="Der defekte Aufzug kennt den Weg.";return;}
            if(selection==3&&data.press<100){note="Der Drucker hat noch keine 100 Klicks.";return;}
            broadcast::classic=!selection;
            broadcast::duel(34,!selection?0:selection==3?8:devId,!selection?1:selection==1?devId:47,bots,!selection?0:selection==1?36:selection==2?37:4);
        }
    }
    if(panel==35){
        selection=(selection+8+v+tab)%8;int& n=seats[selection];n=(n+castSize+h)%castSize;
        if(k==SDLK_R)largeRule=gross::nextKind(largeRule);
        if(ok||bots){bool humans[8]={!bots};gross::begin(seats,humans,largeRule,0,3,120,nullptr,combatBuffer);panel=0;portal::visible=false;}
    }
}
void lifeDraw(){
    if(panel==29||panel==30){broadcast::draw();return;}
    auto row=[](int j,string s,int height=67){
        float u=138+j*height;stripe(88,u,493,height-6,selection==j?gold:0x263855);
        label(s,336,u+height*.45f,21,selection==j?ink:milk,1,0,458);
    };
    if(panel==31){
        int k=trainee;auto& d=data;int level=d.experience[k]/100+1;
        label(roles[k].name+"   /   LV "+to_string(level)+"   /   "+to_string(freePoints(k))+" TP",811,62,20,gold,1,0,402);
        actor(k,897,366,2.38f,1,0,0,0,false,true);
        for(int j=0;j<3;j++){
            int n=d.skills[k][j];
            row(j,tracks[j]+"   "+to_string(n)+" / 10      "+(k==devId?skills[j][min(2,n/4)]:j==0?"Energie":j==1?"Schutz":"Tempo"));
        }
        row(3,d.exam[k]?"Prüfung bestanden":"Meisterprüfung   /   Level 100");
        row(4,"Prestige   "+to_string(d.prestige[k])+"   /   Neustart");
        label(d.exam[k]||d.prestige[k]?(k==devId?"KR MASTER":"MEISTER"):roles[k].job,902,405,28,gold,1);
        const string memory[]={"lernte das Kämpfen in der Mittagspause.","rettete eine Schicht ohne Strom.","entkam dem Fahrstuhl durch die Decke.","fand den ersten Fehler im System.","versteckte den Schlüssel im Drucker.","eröffnete den ersten Betriebsclub.","überlistete die Gesichtskontrolle.","bewahrte die letzte Briefmarke auf."};
        string tale=k==devId?"Ralf baute aus zwei Mäusen den ersten KR-Controller.":roles[k].name+" "+memory[k%8];
        label(level>=10?tale:"Geschichte ab Level 10",902,451,21,milk,1,0,531);
        label(level>=25?talent::effect(k):"Spezialwissen ab Level 25",902,484,17,pale,1,0,505);
        label("Auftrag   /   Besiege "+roles[target(k)].name+" in "+stages[29+k%12],640,534,23,gold,1,0,1150);
        label("Nur im Auftrag   •   Startenergie, Schutzzeit und Tempo. Die Prüfung bleibt neutral.",640,570,18,pale,1);
        label("← →   Figur    /    Enter   Wählen    /    Leertaste   Auftrag    /    F6   KI",640,627,21,milk,1);
    }
    if(panel==33){
        for(int j=0;j<6;j++)row(j,office[j]+"     "+to_string(data.furniture[j]+1));
        auto f=data.furniture;
        auto paint=[](int n){return n==5?C(0xe98246):accents[n];};
        box(633,138,549,391,paint(f[0]));box(651,157,513,353,0x26334c);
        box(664,370,488,140,paint(f[1]),145);
        box(734,279,171,91,ink);box(741,286,157,77,paint(f[4]));envelope(819,326,52,ink);
        actor(card.pic,966,388,1.52f,-1,0,0,0);
        box(706,388,384,100,ink);box(698,379,400,21,paint(f[2]));
        box(1100,349,38,28,0xb45332);box(1096,344,46,9,0xdf9361);
        line(1119,347,1119,315-f[3]*18,4,0x327347);
        for(int j=0;j<=f[3];j++)oval(1117+12*sin(j*1.7f),343-j*18,16,24,0x4ab998);
        for(int j=0;j<=f[5];j++)star(715+43*j,214,18,gold);
        int k=int(std::max_element(card.leader,card.leader+castSize)-card.leader);
        label(card.leader[k]?"Mitarbeiter des Monats   /   "+roles[k].name:"Für den Monatstitel eine Runde gewinnen",901,557,20,gold,1,0,541);
        label("↑ ↓   Möbel    /    ← →   Stil    /    Tab   Büroduell    /    F6   KI",640,617,21,milk,1);
    }
    if(panel==34){
        row(0,"Archiv   /   Klassisches Duell");row(1,"Git Merge Conflict");row(2,data.lab?"TATARUS   /   Tiefenlabor":"Geheime Etage");row(3,"Drucker   /   "+to_string(data.press)+" von 100");
        actor(selection==3?8:devId,875,440,2.8f,-1,0,1,0);
        label(card.a[Coffee]>=1000?"KOFFEIN-GOTT":card.won[devId]>=100?"CODE-LEGENDE":"KR   /   EXPERIMENTE",910,510,31,gold);
        label("↑ ↓   Experiment    /    Enter   Start    /    F6   KI",640,619,21,milk,1);
    }
    if(panel==35){
        for(int j=0;j<8;j++){
            int k=seats[j],x=204+286*(j%4),y=135+212*(j/4);
            stripe(x-132,y,264,195,j==selection?gold:roles[k].shade);
            box(x-121,y+8,242,179,ink);actor(k,x,y+142,1.27f,1,0,0,0);
            label((j?"KI ":"P1 ")+roles[k].name,x,y+164,20,milk,1,0,221);
        }
        label("R   "+rules[largeRule]+"   •   "+(language::english?"Input buffer ":"Puffer ")+to_string(combatBuffer),640,558,18,gold,1,0,1120);
        label(language::english?"Block 42 ticks, break 30 + release  •  Block + attack throws  •  Special costs 50, otherwise punch":
            "Block 42 Schritte, Bruch 30 + loslassen  •  Block + Angriff wirft  •  Spezial kostet 50, sonst Schlag",640,586,17,milk,1,0,1130);
        label("↑ ↓   Platz     /     ← →   Figur     /     Enter   Solo     /     F6   KI     /     Online unter F5",640,620,20,gold,1);
    }
}
}
