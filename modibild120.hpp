#pragma once
void tableTennis(){
    auto& d=run.shift;
    box(-18,77,1314,542,ink,226);
    box(154,88,972,478,0xc0ebe4);box(159,93,962,468,0x245d67);
    for(int j=0;j<20;j++)box(638,97+j*23,5,14,milk,194);
    disc(640,326,106,106,0x5d9397,5);
    int index[2]{};
    for(int i=0;i<4;i++)if(p[i].mode){
        int partner=index[side(i)]++;
        auto& u=d.field.npc[i];float x=u.x,y=u.y;
        float dir=side(i)?1.f:-1.f;
        float avatar=x+dir*(51+54*partner);
        float edge=x+dir*partner*15;
        box(edge-9,y-60,18,120,ink);box(edge-6,y-56,12,112,u.lock>11?gold:tags[i]);
        actor(p[i].k,avatar,y+34,.66f,-int(dir),0,u.lock>11,0);
        poster("P"+to_string(i+1),avatar,y-59,17,tags[i],0,2);
    }
    if(!d.lock||d.lock%18<10)parcel(d.x,d.y,19);
}
void ghostWorld(){
    auto& d=run.shift;
    box(-12,63,1314,528,0x070c21,203);
    for(auto& f:p)if(f.hp){
        oval(f.x,f.y-49,110,94,0x91affb,52);oval(f.x,f.y-49,78,73,0xabc8ff,39);
    }
    for(auto& a:decks)box(a.x,a.y,a.w,4,0x728aa3);
    int q=min(5,max(0,run.count));
    float x=keyX(q),y=keyY(q);
    if(q==5){box(x-35,y-109,70,109,0x72ffbc);box(x-27,y-101,54,101,ink);label("EXIT",x,y-52,19,milk);}
    else{
        star(x,y-48,34,0x544d63,10,t);
        disc(x-10,y-57,11,11,gold,5);line(x-3,y-49,x+16,y-30,7,gold);line(x+8,y-37,x+16,y-45,6,gold);
    }
    C c=d.field.cycle?0x6276a5:0xbab9ec;
    x=d.x;y=d.y;
    disc(x,y-12,31,32,c);box(x-31,y-13,62,38,c);
    for(int j=-1;j<=1;j++)disc(x+20*j,y+23+4*sin(7*t+j),11,11,c);
    for(int j:{-1,1})disc(x+11*j,y-14,6,9,ink);
    box(x-10,y+4,20,6,red);
}
void objectLineup(){
    for(int j=0;j<9;j++){
        float x=propX(j);
        if(j%3==0){
            box(x-21,470,42,65,ink);box(x-17,474,34,57,0x97b1cb);
            for(int q=0;q<3;q++){box(x-14,477+18*q,28,15,0x364666);box(x-6,481+18*q,12,4,milk);}
        }else if(j%3==1){
            box(x-19,505,38,30,0xb66040);
            for(int k=-1;k<=1;k++){line(x,511,x+k*18,468+abs(k)*16,5,ink);disc(x+k*18,468+abs(k)*16,11,15,0x78d29b);}
        }else{
            box(x-22,480,44,55,ink);box(x-17,486,34,20,0x86ace5);
            disc(x,470,18,17,0x83dfed);box(x-18,465,36,19,0x83dfed);box(x-6,509,12,14,milk);
        }
        box(x-27,535,54,5,gold);
    }
    auto& d=run.shift;
    if(!d.field.timer[d.leader]&&frame>=420){
        float x=propX(nearestProp(p[d.leader].x));
        star(x,417,13,gold,5,t);
    }
}
void unitArt(){
    auto& w=run.shift.field;
    for(int j=0;j<unitCount();j++){
        auto& u=w.npc[j];if(!u.hp)continue;
        float x=u.x,y=u.y;
        if(rule==Uprising){
            C c=u.id==1?0x66daf5:u.id==2?0xa881f4:0xf99167;
            box(x-23,y-62,46,49,ink);box(x-19,y-58,38,41,c);
            box(x-14,y-50,28,13,ink);
            for(int dir:{-1,1}){disc(x+dir*7,y-44,3,3,red);disc(x+dir*12,y-11,9,11,ink);}
            if(u.id==1)line(x,y-24,x+sign(u.vx)*37,y-24,9,c);
            if(u.id==2)star(x,y-73,10,c,7,t);
        }else{
            actor(u.id,x,y,.81f,u.vx<0?-1:1,sin(8*t),u.lock>96,0);
            if(rule==Timeline){
                for(int k=0;k<8;k++)box(x-30,y-81+k*10,60,4,0x65e5ff,135);
                poster("P"+to_string(j+1)+"  v0."+to_string(run.shift.wave),x,y-114,15,0x71e6ff,0,2);
            }
        }
        box(x-22,y-94,44,6,ink);box(x-20,y-93,min(40.f,u.hp*.47f),4,red);
    }
}
void shiftArt(){
    auto& d=run.shift;auto& w=d.field;
    if(rule==Weekend)chairWorld();
    if(rule==Pong)tableTennis();
    if(rule==Horror)ghostWorld();
    if(rule==Hide)objectLineup();
    if(enemiesAI())unitArt();
    if(rule==Undercover){
        for(int j=0;j<4;j++){
            float x=postX(j);
            C c=w.lap[j]?red:0x68f5b2;
            box(x-29,428,58,107,ink);box(x-24,433,48,98,0x2d4960);
            box(x-19,443,38,33,c);envelope(x,460,26);
            label(w.lap[j]?"!":to_string(j+1),x,497,21,c);
        }
    }
    if(molten()){
        float level=coffeeLevel();
        box(-31,level,1342,608-level,0x612f23,217);
        for(int j=0;j<30;j++)oval(42*j+15,level+4+3*sin(j+5*t),27,7,0xf5c797,224);
        for(int j=0;j<12;j++)disc(108*j+47+7*sin(j+t),level+12+15*sin(3*t+j),6,6,gold,2);
    }
    if(boxing())for(int i=0;i<4;i++)if(w.npc[i].hp){
        auto& u=w.npc[i];line(u.x,u.y,u.x-u.vx*4,u.y,13,tags[i]);parcel(u.x,u.y,24);
    }
    if(rule==Olympics){
        int n=sport();
        if(n==1||n==9)for(int j:{247,1033}){
            box(j-6,407,12,128,gold);star(j,401,21,gold,8,t);
        }
        if(n==2)for(int i=0;i<4;i++)if(p[i].mode){
            float x,y;targetPoint(i,x,y);disc(x,y,21,21,tags[i]);disc(x,y,14,14,ink);label(to_string(i+1),x,y,18,milk);
        }
        if(n==3||n==8){
            float x=n==8?640:centerOf(zoneDeck()),y=n==8?535:decks[zoneDeck()].y,width=n==8?232:194;
            box(x-width/2,y-78,width,78,0x55ffbb,92);box(x-width/2,y-8,width,8,0x55ffbb);
        }
        if(n==7&&!w.task){star(letterX(),483,32,gold,8,t);envelope(letterX(),483,33);}
    }
    if(rule==Cartel){
        constexpr const char* labels[]={"Kunde B","Mühle A","Bohnen","Mühle B","Kunde A"};
        int j=0;
        for(int x:{259,401,640,879,1021}){
            box(x-30,458,60,77,ink);box(x-25,465,50,65,j==2?0x94593e:0x789ebf);
            disc(x,488,14,14,milk);disc(x,488,10,10,0x613529);poster(labels[j++],x,429,18,gold,0,2);
        }
        for(int i=0;i<4;i++)if(active(i)){
            float x=brewStop(i,w.marker[i]);
            box(x-33+i*18,446,15,10,tags[i]);
        }
    }
    if(rule==SpaceShift){
        box(-12,78,1305,494,0x14142a,156);
        for(int j=0;j<46;j++)star(51+(j*179)%1180,110+(j*121)%431,3+j%3,0x9ca6e8,4,j);
        disc(226,223,74,74,0x534787);oval(226,236,108,11,0xa8addc,112);
    }
}
void returnHUD(string& center,string& right,string& hint){
    auto& d=run.shift;auto& w=d.field;
    if(secretRoom()){
        center="Geheimarchiv   "+to_string(w.token)+" / 3";hint="Trefft alle drei Schlüssel!";right=durationText(w.inside);return;
    }
    if(!d.boss||run.chief.cycle<70){
        if(!w.task&&frame<1800)hint="Nebenauftrag   Violetten Stern retten   "+durationText(1800-frame);
        else if(hasRoom()&&w.task&&!w.deadline)hint="Am Portal blocken, um ins Archiv zu gelangen.";
        else if(w.found)hint="Archiv gesichert    /    "+returnGoal(d.mission);
        else hint=returnGoal(d.mission);
    }
    if(reflecting())hint="Spiegelschild aktiv! Angriffe kommen zurück.";
    if(d.boss==16)for(int i=0;i<4;i++)if(w.timer[i])envelope(p[i].x,p[i].y-52,102);
    if(d.boss==17)hint+="   •   "+to_string(max(0,d.mission-std::popcount(unsigned(w.jobs))))+" frühere Fehler";
    if(d.boss==18&&w.cycle){
        for(int j=0;j<6;j++){
            float x=91+133*j,y=146+j*58;
            box(x,y,505,36,0x050617,219);star(x+11,y+17,6,gold,4,t);
        }
    }
    if(d.boss==20)hint+="   •   "+to_string(w.value)+(w.value==1?" Kopf":" Köpfe");
    if(d.boss==21&&w.value==99)hint="Bei 99 % eingefroren! Doppelter Schaden!";
}
string performance(int i){
    auto& w=run.shift.field;auto& a=run.stats[i];
    if(rule==Lava)return timeStamp(a.points);
    if(rule==Weekend)return p[i].hp?"Im Kreis":"Ausgeschieden";
    if(rule==Undercover)return to_string(a.points)+" sortiert";
    if(rule==Cartel){
        string step=w.marker[i]==0?"Bohnen":w.marker[i]==1?"Mühle":"Kunde";
        return to_string(a.points)+" / 4    "+step;
    }
    if(rule==Hide)return i==run.shift.leader?to_string(a.points)+" gefunden":w.marker[i]==255?"Gefunden":timeStamp(a.points);
    if(rule==Pong)return to_string(a.hits)+" Retouren";
    if(rule==Executive||rule==Trainee)return to_string(p[i].hp)+" Leben";
    if(rule==Horror)return to_string(a.points)+" Aktionen";
    if(rule==SpaceShift&&scene!=Result)return to_string(a.kos-a.falls)+" Punkte";
    if(rule==Endurance)return "+ "+to_string(w.power[i])+" Stärke   + "+to_string(w.lap[i])+" Tempo";
    if(rule==Olympics&&scene==Round)return to_string(w.timer[i])+"   /   "+to_string(a.points)+" gesamt";
    return to_string(a.points)+(a.points==1?" Punkt":" Punkte");
}
void dutyHUD(string& center,string& right,string& hint){
    auto& d=run.shift;auto& w=d.field;
    if(rule==Weekend){
        center=to_string(w.remaining)+" / 32 im Rennen um das Wochenende";
        hint="Sprung / Block   Lenken   •   Schlag   Rammen   •   SA   Rettung";
    }
    if(rule==Undercover){
        center=to_string(run.count)+" / 15 sortiert   •   "+to_string(d.charge)+" / 4 Störungen";
        hint=frame/209%2?"Block + Schlag   Sortieren    /    Block + Ladeschlag   Melden":"Block + Spezial   Sabotage    /    Zeugen und Reparaturen geben Hinweise";
        if(online::client()&&online::seat>0&&online::seat<4&&online::seat==d.hidden)hint="Du bist der Maulwurf!   Block + Spezial an der Station.";
        for(int i=0;i<4;i++)if(active(i)&&w.marker[i]>=2)poster("VERDACHT",p[i].x,p[i].y-162,17,red,0,2);
    }
    if(rule==Horror){
        center="Schlüssel   "+to_string(min(5,run.count))+" / 5   •   Mut   "+to_string(w.value)+" / 5";
        hint=run.count<5?"Findet die Schlüssel! Ein Treffer vertreibt den Geist kurz.":"Schnell zum grünen Ausgang!";
    }
    if(rule==Bowling){
        center="Schlag   Paket werfen    /    Block   Abwehren";
        hint="Durchschuss! Erster Treffer +1, zweiter +2, dritter +3.";
    }
    if(rule==Executive||rule==Trainee){
        center=string(rule==Executive?"Chef":"Azubi")+"   P"+to_string(d.leader+1)+" gegen die Belegschaft";
        hint=rule==Trainee?"Stufe "+to_string(w.value)+" / 5   •   Vier Treffer oder 25 s bis zum Aufstieg":"Der Chef macht mehr Schaden und steckt mehr ein.";
    }
    if(rule==Lava){center="Im Trockenen zählt jede Sekunde";hint="Weicht der Flut über die Plattformen aus!";}
    if(enemiesAI()){
        center="Welle   "+to_string(d.wave)+" / "+to_string(roundCap())+"    •    Gegner   "+to_string(w.remaining);
        if(rule==Endurance)hint="Nach jeder Welle   Block + Schlag   Kraft   /   Laden   Tempo   /   Spezial   Pause";
        if(rule==Uprising)hint="Rot   Nahkampf    •    Blau   Impulse    •    Violett   Störung";
        if(rule==Timeline)hint="Die Spiegelbilder folgen euren eigenen vergangenen Bewegungen.";
        if(w.deadline>frame&&d.wave)center+="    •    Pause   "+durationText(w.deadline-frame);
    }
    if(rule==Olympics){
        center=to_string(sport()+1)+" / 10    •    "+disciplines[sport()];
        right=durationText(720*(sport()+1)-frame);hint=sportsRules[sport()];
    }
    if(rule==Hide){
        center="P"+to_string(d.leader+1)+" sucht   •   "+to_string(run.stats[d.leader].points)+" gefunden";
        hint=frame<420?"Versteckt euch mit Block. Der Sucher dreht sich um!":"Block   Tarnen    •    Schlag unter dem Stern   Durchsuchen";
    }
    if(rule==Cartel){
        center="Vier Kannen zuerst!";
        hint="Block halten bei Bohnen, Mühle und Kunde. Folgt eurer Farbe.";
        for(int i=0;i<4;i++)if(w.timer[i]&&active(i)){
            box(p[i].x-34,p[i].y-156,68,6,ink);
            box(p[i].x-34,p[i].y-156,68.f*w.timer[i]/(w.marker[i]==1?70:25),6,tags[i]);
        }
    }
    if(rule==Pong){
        center="A    "+to_string(d.score[0])+"    :    "+to_string(d.score[1])+"    B     /     bis 7";
        hint="Links / Rechts   Hoch und runter    •    Schlag   Schnelle Rückgabe";
    }
    if(rule==SpaceShift){
        center="Schwerelos   /   K. o. minus Stürze";hint="Sprung   Steigen   •   Block   Sinken";
    }
    if(hideGameHUD||rule==Pong||rule==Weekend||rule==Hide||rule==Undercover)return;
    int n=0,j=0;for(auto& f:p)n+=f.mode!=0;
    for(int i=0;i<4;i++)if(p[i].mode){
        float x=640+(j++-(n-1)*.5f)*315-56;
        stripe(x-94,581,179,30,ink);label(performance(i),x,596,16,tags[i],1,0,170);
    }
}
void dutyReport(string& title,string& sub,string& next){
    auto& d=run.shift;auto& w=d.field;
    if(rebellion()){
        title=run.passed?"Rücksendung gestoppt!":"Unzustellbar!";
        sub=returns[d.mission].name+"   •   "+allies[(d.mission+d.choice)%3]+(run.passed?" +1":" wartet auf euch");
        if(w.found)sub+="   •   Archiv gesichert";
        if(run.passed&&d.mission==24){int id=finale(w);title=finalNames[id];sub=finalLines[id];}
        next=run.passed?(d.mission==24?"Zum Abschluss":"Nächstes Kapitel"):"Neuer Versuch";
        return;
    }
    if(rule==Weekend){
        if(w.rival>=0&&w.rival<32)title=(winner>=0?"P"+to_string(winner+1):"KI "+to_string(w.rival+1))+"   "+wardrobe::nameFor(w.npc[w.rival].id)+" hat frei!";
        sub="Ein Wochenende für 32   •   "+to_string(32-w.remaining)+" Stühle ausgeschieden";
    }
    if(rule==Undercover){
        title=winner==d.hidden?"Die Abteilung steht still!":"Maulwurf gestoppt!";
        sub="P"+to_string(d.hidden+1)+" war der Maulwurf   •   "+to_string(d.charge)+" Störungen   •   "+to_string(run.count)+" sortiert";
    }
    if(rule==Horror){title=run.passed?"Dem Büro entkommen!":"Für immer Nachtschicht!";sub=to_string(min(5,run.count))+" Schlüssel   •   "+to_string(w.value)+" Mut übrig";}
    if(rule==Executive||rule==Trainee||rule==Hide){
        string role=rule==Executive?"Chef":rule==Trainee?"Azubi":"Sucher";
        if(winner>=0)title=winner==d.leader?"Der "+role+" gewinnt!":"Das Team gewinnt!";
        sub="P"+to_string(d.leader+1)+" war "+role+"   •   "+performance(d.leader);
    }
    if(enemiesAI()){
        title=run.passed?(rule==Timeline?"Die Gegenwart gewinnt!":rule==Uprising?"Maschinen gestoppt!":"Schicht überlebt!"):"Team außer Dienst!";
        sub="Welle   "+to_string(d.wave)+" / "+to_string(roundCap())+"    •    "+to_string(w.remaining)+" Gegner übrig";
    }
    if(rule==Olympics&&winner>=0)sub="Gold in "+to_string(w.lap[winner])+" Disziplinen   •   "+performance(winner);
    if(rule==Pong)sub="A    "+to_string(d.score[0])+"    :    "+to_string(d.score[1])+"    B     •     "+to_string(run.count)+" Paketwechsel";
    if((rule==Bowling||rule==Lava||rule==Cartel||rule==SpaceShift)&&winner>=0)sub=rules[rule]+"    •    "+performance(winner);
}
