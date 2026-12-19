void archive(){
    box(-18,77,1324,538,0x151332);
    for(int j=0;j<20;j++){
        float x=j*70-17;
        box(x,92,55,453,0x302450);
        for(int k=0;k<19;k++)box(x+7,111+k*21,41,11,((k+j+frame/16)%8)?0x453769:0x61e6db);
    }
    for(auto& a:decks){
        box(a.x,a.y,a.w,21,ink);box(a.x,a.y,a.w,4,0x79f6ea);
        box(a.x+4,a.y+7,a.w-8,11,0x613ba1);
    }
    stripe(391,87,484,35,0x4c3680);label("GEHEIMARCHIV   /   TATARUS",640,105,24,milk);
}
void objectiveArt(){
    auto& d=run.shift;auto& w=d.field;
    if(rule==Forklift)forkliftWorld();
    if(rule==Royale)chairWorld();
    if(holdout())defenseWorld();
    if(rule==Detective)detectiveWorld();
    if(rule==Canteen){
        C c=d.owner<0?gold:tags[d.owner];
        box(d.x-79,d.y-101,158,98,c,83);
        for(int k:{-1,1})box(d.x+79*k-3,d.y-105,6,104,c);
        box(d.x-82,d.y-5,164,5,c);
        star(d.x,d.y-76,20,c,5,t);
    }
    if(blackout()){
        if(!w.task&&frame<1800){
            float x=centerOf(sideDeck()),y=decks[sideDeck()].y-45;
            disc(x,y,23,23,0xb985ff);star(x,y,18,milk,5,t);
        }
        if(hasRoom()&&w.task&&!w.deadline){
            float x=centerOf(portalDeck()),y=decks[portalDeck()].y;
            box(x-36,y-84,72,84,0x8952df);box(x-30,y-78,60,78,ink);
            star(x,y-38,19,0xc382ff,8,t);poster("BLOCK",x,y-93,17,milk,0,2);
        }
    }
}
void detailStrip(){
    auto& w=run.shift.field;
    int n=0,j=0;for(auto& f:p)n+=f.mode!=0;
    for(int i=0;i<4;i++)if(p[i].mode){
        string line;
        if(rule==Detective){
            line=w.marker[i]?(w.rival<2?"Rot":"Blau"):"Befragen";
            if(w.marker[i]==2)line+=w.rival%2?" + Milch":" + Schwarz";
            if(w.timer[i])line+="  "+durationText(w.timer[i]);
        }
        if(rule==Precision)line=to_string(w.marker[i])+" / 10";
        if(rule==Canteen)line=timeStamp(run.stats[i].points);
        if(rule==Forklift){
            line=to_string(min(3,w.lap[i]+1))+" / 3";
            if(w.power[i])line+=w.power[i]==1?"   Turbo":"   Öl";
        }
        if(rule==Zombie)line="Werkzeug +"+to_string(w.lap[i]);
        if(rule==Dice)line=to_string(run.stats[i].kos-run.stats[i].falls)+" Punkte";
        if(line.empty())continue;
        float x=640+(j++-(n-1)*.5f)*315-56;
        stripe(x-94,581,179,30,ink);label(line,x,596,16,tags[i],1,0,170);
    }
}
string eventGoal(int id){
    auto& ep=seasonTwo[id];
    if(ep.boss)return "Besiegt "+bosses[ep.boss]+"!";
    if(id==2||id==9)return "Drei Pakete an wechselnde Tore liefern.";
    return to_string(ep.targets)+" leuchtende Schalter treffen.";
}
void extendedHUD(string& left,string& center,string& right,string& hint){
    auto& d=run.shift;auto& w=d.field;
    if(rule==Rush){
        left="Boss "+to_string(d.wave)+" / "+to_string(std::size(gauntlet));
        if(w.deadline>frame&&w.boost<5)hint="Erholung −12 Stress   /   "+perks[w.boost];
    }
    if(holdout()){
        center="Welle "+to_string(run.count)+"    •    "+(rule==Zombie?"Ausgang ":"Buffet ")+to_string(w.value)+" %";
        right=to_string(w.token)+" Teile    "+right;
        hint=rule==Defense?"Block + Schlag   Anlage bauen oder aufwerten (3 Teile)":
            (frame/225%2?"Block + Spezial   Werkzeug (5)    /    Block + Ladeschlag   Retten":"Block + Schlag   Barrikade bauen (3 Teile)");
    }
    if(rule==Canteen){
        center="Zone wechselt in "+to_string(9-max(0,frame)/60%9)+" s";
        hint="Zone allein halten. 20 Sekunden Kontrolle gewinnen.";
    }
    if(rule==Detective){
        center="Zwei verschiedene Personen befragen";
        hint="Block + Schlag   Fragen    /    Block + Ladeschlag   Festnahme";
    }
    if(rule==HotParcel){
        bool shown=frame%210<62||d.field.cycle<66;
        center=d.owner<0?"Das Paket rollt weiter":"P"+to_string(d.owner+1)+" hat das Paket!";
        hint=shown?"Explosion in "+timeStamp(d.field.cycle):"Verdeckter Countdown   /   Berühren oder treffen";
        if(d.owner>=0){
            float x=p[d.owner].x,y=p[d.owner].y-155;
            star(x,y,28,red,9,t);parcel(x,y,17);
        }
    }
    if(rule==Dice){
        center=dieFaces[min(5,w.value)];
        hint="Nächster Wurf in "+to_string(20-max(frame,0)/60%20)+" s   •   K. o. minus Stürze";
    }
    if(rule==Forklift){
        center="3 Runden   /   Spezial setzt Fundstücke ein";
        hint="Rechts   Gas    •    Links   Bremse    •    Sprung / Block   Spur";
    }
    if(rule==Precision){
        center="Zehn Ziele in deiner Farbe";
        hint=w.value?"Bestzeit   "+timeStamp(w.value):"Hochspringen und mit Block + Sprung absteigen";
        if(frame>0)for(int i=0;i<4;i++)if(p[i].mode&&!w.timer[i]){
            float x,y;targetPoint(i,x,y);
            disc(x,y,22,22,tags[i]);disc(x,y,15,15,ink);label(to_string(i+1),x,y,18,milk);
        }
    }
    if(rule==Royale){
        center=to_string(w.remaining)+" / 16 Stühle im Kreis";
        hint="Sprung / Block   Hoch und runter    •    Schlag   Rammen";
    }
    if(blackout()){
        if(secretRoom()){
            center="Archiv   "+to_string(w.token)+" / 3";
            right=durationText(w.inside);hint="Trefft alle drei Archivschlüssel!";
        }else if(!d.boss||run.chief.cycle<70){
            if(w.found)hint="Geheimarchiv entschlüsselt";
            else if(!w.task&&frame<1800)hint="Nebenauftrag   Violetten Stern holen   "+durationText(1800-frame);
            else if(hasRoom()&&w.task&&!w.deadline)hint="Geheimarchiv   Am violetten Portal blocken";
            else hint=eventGoal(d.mission);
        }
    }
    if(!hideGameHUD)detailStrip();
}
void modeReport(string& title,string& sub,string& next){
    auto& d=run.shift;auto& w=d.field;
    if(holdout()){
        title=rule==Zombie?(run.passed?"Der Morgen ist da!":"Büro überrannt!"):(run.passed?"Buffet gerettet!":"Alles aufgegessen!");
        sub=to_string(run.count)+" Wellen   •   "+to_string(w.value)+" % übrig";
    }
    if(rule==Royale){
        if(w.rival>=0&&w.rival<16)title=(winner>=0?"P"+to_string(winner+1):"KI "+to_string(w.rival+1))+"   "+wardrobe::nameFor(w.npc[w.rival].id)+" gewinnt!";
        sub=to_string(16-w.remaining)+" Stühle aus dem Kreis   •   "+timeStamp(frame);
    }
    if(rule==Rush){
        title=run.passed?"ALLE BOSSE BESIEGT!":"Die Serie endet hier.";
        sub=to_string(d.wave-int(run.chief.health>0))+" von "+to_string(std::size(gauntlet))+" Bossen   •   "+timeStamp(frame);
    }
    if(rule==Precision)sub=winner<0?"Zu spät!":(w.task?"Persönliche Bestzeit!   ":"Zehn Treffer   ")+timeStamp(frame);
    if(rule==Detective){
        title=winner>=0?"P"+to_string(winner+1)+" löst den Fall!":"Fall ungeklärt!";
        if(w.rival>=0&&w.rival<4)sub=wardrobe::nameFor((12+4*w.rival)%castSize)+" hatte die letzte Tasse.";
    }
    if(rule==Forklift)sub="Drei Runden   •   "+timeStamp(frame);
    if(blackout()){
        title=run.passed?(d.mission==14?"FEIERABEND 2.0!":"Einsatz abgeschlossen!"):"Störfaktor erkannt!";
        sub=seasonTwo[d.mission].name+"   •   Nebenauftrag "+(w.task?"erledigt":"verpasst");
        if(w.found)sub+="   •   Archiv gesichert";
        if(run.passed&&d.mission==14)sub=outcomes[endings(w)];
        next=run.passed?(d.mission==14?"Zum Abschluss":"Nächstes Kapitel"):"Neuer Versuch";
    }
}
