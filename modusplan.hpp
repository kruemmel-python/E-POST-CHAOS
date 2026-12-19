#pragma once
void dialogLine(const string& s,float y,C color);
bool garage(int id){return id==OfficeKart||id==Pilot;}
bool planning(int id){return garage(id)||id==CompanyWar||id==Marathon;}
int vehicleSeat=0;
const string upgrades[]={"Laufband","Erholung","Verstärker","Lebenskonto"};
const string boostInfo[]={"+5 % Tempo","Alle 5 s −4 Stress","Schutz und Bossschaden","Je zwei Stufen +1 Leben"};
void mapFocus(int from,int dir){
    auto plan=resetting?Board{}:file().map;
    if(captured(plan))plan={};
    focus=nextSector(plan,from,dir);
}
void mapPage(){
    auto plan=file().map;
    bool complete=captured(plan);
    if(resetting)plan={};
    stripe(81,156,330,379,0x283b59,19);
    star(255,244,77,0x735d2c,9,t*.3f);trophy(255,234);
    label("Fünf Gebiete gewinnen",250,350,21,milk);
    label("A    "+to_string(std::popcount(unsigned(plan.blue)))+"     :     "+to_string(std::popcount(unsigned(plan.red)))+"    B",250,401,34,gold);
    label(complete&&!resetting?"Neuer Feldzug":"Runde "+to_string(plan.rounds+1),250,466,20,pale,1);
    for(int id=0;id<9;id++){
        int x=561+249*(id%3),y=216+132*(id/3);
        bool a=plan.blue&(1<<id),b=plan.red&(1<<id),selected=id==focus;
        C c=a?tags[0]:b?tags[1]:selected?gold:0x344c6e;
        stripe(x-114,y-51,218,103,c,12);
        C text=a||b||selected?ink:milk;
        label(sectors[id],x,y-11,20,text,0,0,202);
        label(a?"Team A":b?"Team B":selected?"Angreifen":"Frei",x,y+20,17,text,1);
    }
    label("Unbesetztes Gebiet wählen. Die Mehrheit in der Kontrollzone übernimmt die Abteilung.",640,579,19,pale,1);
}
void garagePage(){
    const string track[]={"Rascher Spurwechsel","Höchste Geschwindigkeit","Rammt Sperren weg"};
    const string fight[]={"Sog im Nahbereich","Panzerung reparieren","Gegner rammen"};
    bool pilot=opt.rule==Pilot;
    label("Links und Rechts   Fahrzeug    •    Hoch und Runter   Platz",640,166,22,pale,1);
    for(int i=0;i<4;i++){
        float x=232+272*i;int kind=vehicle[i];bool active=i==vehicleSeat;
        C tint=active?gold:0x304462,text=active?ink:milk;
        stripe(x-124,203,241,327,tint,10);
        label("P"+to_string(i+1)+(mode[i]==3?"    KI":!mode[i]?"    Aus":""),x,238,23,text);
        actor(slot[i],x,361,.89f,1,0,0,0);
        box(x-51,349,102,39,ink);box(x-45,354,90,27,tags[i]);
        for(int dir:{-1,1})caster(x+dir*37,389,12,tint);
        if(kind==0)disc(x,370,19,19,milk,5);
        if(kind==1)line(x+37,359,x+83,pilot?341:384,8,tags[i]);
        if(kind==2){box(x+41,307,8,90,ink);box(x+41,387,43,9,ink);}
        label(string("<  ")+(pilot?mechs[kind]:fleet[kind])+"  >",x,442,22,text,0,0,214);
        label(pilot?fight[kind]:track[kind],x,494,16,text,1,0,212);
    }
    label(pilot?"Schlag feuert auf das nächste Ziel. Spezial aktiviert das Fahrzeugwerkzeug.":"Sprung und Block wechseln die Spur. Schlag aktiviert die Abkürzung.",640,579,19,gold,1);
}
void deepPage(){
    auto z=file().deep;if(resetting)z=DeepShift{};
    label("Raum "+to_string(z.room)+"    /    Rekord "+to_string(file().deep.best),640,176,32,milk);
    bool upgrade=owesPerk(z);
    for(int i=0;i<4;i++){
        int x=227+i*272;bool pick=upgrade&&focus==i;
        stripe(x-117,236,227,251,pick?gold:0x2d4566,9);
        C c=pick?ink:milk;
        star(x,305,47,pick?0x905e25:0x5377a3,7,t*.3f);label("+"+to_string(z.bonus[i]),x,305,24,milk);
        label(upgrades[i],x,392,22,c);label(boostInfo[i],x,439,17,c,1,0,193);
    }
    label(upgrade?"Ein Upgrade wählen. Jede vierte Tür führt in eine Bosskammer.":"Gemeinsam durch wechselnde Räume. Bei einer Niederlage endet eure Serie.",640,551,21,pale,1);
}
void fourthGallery(){
    int seen=file().endings4;
    label("Schichtprotokolle    "+to_string(std::popcount(unsigned(seen)))+" / 12",640,142,27,milk);
    for(int j=0;j<12;j++){
        float x=259+j%3*381,y=224+j/3*96;
        bool known=seen&(1<<j);
        stripe(x-180,y-40,352,82,known?0x49446e:0x2a405e,8);
        label(known?midnightNames[j]:"Ende "+to_string(j+1),x,y-18,18,known?gold:pale,0,0,331);
        if(known){
            auto& text=midnightLines[j];auto split=text.find(' ',text.size()/2-7);
            label(text.substr(0,split),x,y+4,15,milk,1,0,328);
            label(text.substr(split+1),x,y+22,15,milk,1,0,328);
        }else{
            label(string(j/3%2?"Betriebsrat":"Geschäftsführung")+(j>=6?" + Ralfs Update":" + Isolation"),x,y+4,16,milk,1);
            label(j%3==0?"System abschalten":j%3==1?"Rettung und KI-Pakt":"Rebellion",x,y+23,16,pale,1);
        }
    }
    label("Vier oder mehr Stimmen entscheiden die Richtung. Der KI-Pakt erfordert mindestens vier Rettungen.",640,586,17,pale,1);
    stripe(406,632,456,55,gold);label("ENTER    Zur Kapitelkarte",640,658,22,ink);
}
void fourthPage(){
    auto& q=file().fourth;int id=resetting?0:min(29,q.chapter);auto& ep=nightBook[id];
    for(int j=0;j<30;j++){
        float x=95+j*37.6f;
        if(j)line(x-26,141,x-14,141,3,j<=id?gold:pale);
        disc(x,141,14,14,j==id?gold:j<id?0x68ddba:0x405577);
        label(to_string(j+1),x,141,14,j<=id?ink:milk);
        if(!resetting&&(q.secrets&(1<<j)))star(x+11,127,7,0xf196de,5);
    }
    float age=viewOptions.calm()?3.f:std::fmod(max(0.f,t-beganAt),8.f);
    box(75,178,447,253,0x192846);box(84,186,429,228,0x15344a);
    for(int j=0;j<14;j++){
        float x=88+j*30;
        for(int k=0;k<8;k++)box(x,217+k*18,23,11,(k+j*3+int(age*4))%11==0?0x5df4e6:0x245069);
    }
    label(stages[ep.stage],298,199,17,milk,1,0,409);
    actor(devId,180,368,1.08f,1,0,age<1.6f,0);
    if(ep.boss)digitalBoss(ep.boss,383,300+sin(age*4)*6,false);
    else{
        box(282,239,178,108,ink);box(289,246,164,93,0x1c4051);
        label(id?"PROTOKOLL":"UPDATE",371,268,18,0x8bfced,1);
        int percent=int(min(100.f,age*67));
        label(percent>=100?"DIGITALISIERT":to_string(percent)+" %",371,300,18,percent>=100?red:milk);
        box(304,320,percent*1.35f,6,gold);
        if(age>1.5f)for(int j=0;j<38;j++)box(111+j*8,360-std::fmod(age*47+j*23,120.f),5,5,0x86e9ea);
    }
    label(!id?"FREITAG     21:59":("Geheimarchive   "+to_string(resetting?0:std::popcount(unsigned(q.secrets)))+" / 10"),298,396,17,gold,1);
    box(84,417,429*age/8,5,0x60efcf);
    box(539,178,674,252,0x263855);
    label(ep.title,876,207,28,gold,0,0,619);
    dialogLine(ep.script,249,milk);
    if(!id){
        label("SYSTEMMELDUNG    Mitarbeiter wurden erfolgreich digitalisiert.",876,309,17,0x8bfced,1,0,616);
        label("Feierabend wurde aus Effizienzgründen deaktiviert.",876,335,17,0x8bfced,1);
        label("Vielen Dank für Ihre Mitarbeit.",876,359,17,0x8bfced,1);
    }else{
        label("Bisherige Stimmen in diesem Kapitelstrang",876,314,17,pale,1);
        int a=votesFor(q.votes,id,id%5);
        label(to_string(a)+"    :    "+to_string(id/5-a),876,352,24,0x6cf0d9);
    }
    label(nightTask(id),876,399,19,gold,1,0,618);
    for(int j=0;j<2;j++){
        float x=354+565*j;
        stripe(x-256,449,501,115,j==focus?gold:0x334968,13);
        label(nightChoice[id%5][j],x,481,23,j==focus?ink:milk,0,0,457);
        label(nightGains[id%5][j],x,528,18,j==focus?ink:pale,1,0,451);
    }
    label("Entscheidungen wirken bis zum letzten Kampf. Die nächsten Geschichten stehen in der Endengalerie.",640,591,17,pale,1);
}
