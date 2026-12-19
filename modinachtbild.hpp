#pragma once
const string nightMoves[][3]={
    {"Doppelter Espresso","Kaffeeregen","Koffeinschub"},{"Papierlawine","Papierschnelllauf","Endlosdruck"},
    {"Doppelte Schicht","Arbeitszeit ×2","Mehrarbeit"},{"Abmahnung","Vermerk","Aktenverweis"},
    {"Pause!","Zwangspause","Auszeit"},{"Paket aufnehmen","Kartonfalte","Neuer Aufbau"},
    {"Leichtgewicht","Finale frei","Springpflicht"},{"Plattform links","Plattform rechts","Mitteldeck"},
    {"Angriffe vertauscht","Plattformwechsel","Neu kompiliert"},{"Systemstart","Nachtschicht","Endlosschleife"},
    {"Nur fünf Minuten","Teamsitzung","Eine Kleinigkeit"},{"Fehler","Abbruch","Neustart"}
};
string nightWarning(){
    int id=clamp(currentThreat()-23,0,11);return nightMoves[id][clamp(run.chief.action,0,2)];
}
string nightTask(int id){
    auto& ep=nightBook[id];
    if(ep.boss)return "Besiegt "+bosses[ep.boss]+"!";
    return to_string(ep.count)+(ep.parcel?" Lieferungen an wechselnde Tore.":" beleuchtete Stationen treffen.");
}
void digitalBoss(int type,float x,float y,bool hurt){
    auto& d=run.shift;
    float a=viewOptions.calm()?0:t;
    if(type==33){
        actor(3,x,y+65,1.39f,x<640?1:-1,0,run.chief.cycle>=70,0,hurt);
        disc(x+46,y-10,25,25,milk);line(x+46,y-10,x+46,y-26,3,ink);
        line(x+46,y-10,x+61,y-17,4,red);label("+5",x+46,y+2,15,ink);
        return;
    }
    static constexpr C types[]={0xd5996f,0xc0e0ec,0xff796f,0xbf9546,0x68d8c6,0xe7a46d,0x86b9ff,0xd53586,0x4dedd6,0xa37fff,0xeff28a,0xe94368};
    C color=hurt?milk:types[type-23];
    oval(x,y+58,53,8,ink,117);
    if(type==32||type==31||type==30){
        if(type==32)for(int j=0;j<9;j++){
            float phase=tau*j/9+a;
            disc(x+73*cos(phase),y+68*sin(phase),12,12,types[j],2);
            if(j==d.room.index)star(x+73*cos(phase),y+68*sin(phase),14,gold,7,a);
        }
        star(x,y,68,ink,9,a*.5f);star(x,y,61,color,9,a*.5f);
        disc(x,y,44,44,ink);disc(x,y,36,36,color,3);
        label(type==30?"404":type==31?"K.R.":"EXE",x,y+11,21,milk);
        for(int j:{-1,1})line(x+j*7,y-9,x+j*23,y-21,6,red);
        if(type!=32)for(int q=0;q<5;q++)box(x-43+16*sin(q+a*12),y+31-14*q,20+6*q,3,color);
        return;
    }
    if(type==28){
        for(int j=0;j<3;j++)for(int k=0;k<3;k++)parcel(x+(j-1)*35,y+(k-1)*37,18);
        for(int dir:{-1,1})parcel(x+dir*66,y+sin(a*6)*12,19);
    }else{
        box(x-46,y-44,92,91,ink);box(x-40,y-39,80,81,color);
        for(int dir:{-1,1}){
            line(x+dir*31,y+30,x+dir*45,y+46,13,ink);
            disc(x+dir*42,y+51,12,8,color);
            line(x+dir*40,y,x+dir*55,y-7,14,ink);
            disc(x+dir*57,y-9,11,15,color,3);
        }
    }
    if(type==23){
        for(int j:{-1,0,1})line(x+j*15,y-40,x+j*15+7*sin(4*a+j),y-70,5,milk);
        box(x-16,y+2,32,28,milk);disc(x+18,y+13,8,8,milk,4);oval(x,y+4,15,4,0x5c2f19);
    }
    if(type==24||type==26){
        box(x-34,y-77,68,56,ink);box(x-29,y-72,58,47,milk);
        for(int k=0;k<4;k++)box(x-24,y-66+8*k,43-k*3,3,k==0?red:ink);
        if(type==26){box(x-23,y,46,36,milk);label("!",x,y+19,25,red);}
        else label("9000",x,y+21,19,ink);
    }
    if(type==25||type==27){
        disc(x,y-47,29,29,ink);disc(x,y-47,24,24,milk);
        line(x,y-47,x+16*sin(a*4),y-47-16*cos(a*4),4,ink);line(x,y-47,x+16,y-46,3,red);
        label(type==25?"×2":"PAUSE",x,y+22,18,ink);
    }
    if(type==29){disc(x,y-48,9,9,red);line(x,y-43,x,y-28,6,ink);label("...",x,y+12,29,ink);}
    box(x-34,y-24,68,21,ink);
    for(int dir:{-1,1})line(x+dir*6,y-9,x+dir*23,y-18,5,hurt?milk:red);
}
string workClock(){
    int id=run.shift.room.index;
    int minutes=id<=8?min(18,max(0,frame)/60):id==9?min(600,18+(frame-run.shift.room.pace)*582/600):600;
    int h=6+minutes/60,m=minutes%60;
    return (h<10?"0":"")+to_string(h)+":"+(m<10?"0":"")+to_string(m);
}
void dayArt(){
    auto& d=run.shift;int id=d.room.index;
    if(id<=7){
        box(969,379,102,156,ink);box(979,394,82,141,0x804c3e);disc(1046,470,6,6,gold);
        if(id>=3){
            oval(961,535,144,12,0x6abcf2,170);actor(5,930,532,.79f,-1,0,1,0);
            poster("FRISCH GEWISCHT!",991,361,18,gold,0,2);
        }
        if(id>=5)actor(devId,380,533,.73f,1,0,1,0);
        if(id==6)box(-24,74,1324,530,0x091326,209);
    }
    if(id==10){box(975,396,90,139,0x55ccac);box(985,406,70,129,ink);label("EXIT",1020,455,19,milk);}
    if(id==11)actor(3,1020,536,1.14f,-1,0,1,0);
}
void nightHUD(string& center,string& right,string& hint){
    auto& d=run.shift;auto& w=d.field;auto& s=d.room;
    if(d.day){
        if(d.boss&&run.chief.cycle>=70)hint=nightWarning();
        else hint=dayText[clamp(s.index,0,12)];
        if(s.index==9)center="Stationen   "+to_string(run.count)+" / 6";
        return;
    }
    if(secretRoom()){
        center="Archiv   "+to_string(w.token)+" / 3";hint="Trefft alle drei Schlüssel!";right=durationText(w.inside);return;
    }
    if(d.boss&&run.chief.cycle>=70)hint="Achtung!   "+nightWarning();
    else if(nightProject()){
        if(!w.task&&frame<1800)hint="Violetten Stern retten   "+durationText(1800-frame);
        else if(hasRoom()&&w.task&&!w.deadline)hint="Am Portal blocken. Drei Schlüssel sichern!";
        else hint=nightTask(d.mission);
    }
    if(w.cycle){
        const string changes[]={"","Weniger Schwerkraft","Finale lädt automatisch","Automatische Sprünge","Schlag und Spezial vertauscht","Pause! Angriffe führen zur Sperre.","Paket holen, bevor der Koloss sich repariert!"};
        hint=changes[clamp(s.outcome,0,6)]+"   "+durationText(w.cycle);
    }
    if(d.boss==25)hint="Arbeitszeit ×"+to_string(s.pace)+"    /    "+hint;
    if(d.boss==26)for(int i=0;i<4;i++)if(active(i)&&s.level[i])poster(to_string(s.level[i])+" / 3",p[i].x,p[i].y-155,17,red,0,2);
    if(currentThreat()==30&&run.chief.cycle>=70){
        auto& deck=decks[1+clamp(run.chief.action,0,2)];
        box(deck.x,deck.y-10,deck.w,17,red,211);
    }
}
