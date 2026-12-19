#pragma once
void golfArt(){
    auto& d=run.shift;auto& w=d.field;
    box(-18,77,1314,542,0x172b3b);
    for(int i=0;i<4;i++)if(p[i].mode){
        float y=courseY(i);
        auto& u=w.npc[i];int hole=clamp(w.lap[i],0,2);
        box(79,y-79,1121,103,0x264857);box(78,y+12,1122,13,0x63ac75);
        poster("P"+to_string(i+1),119,y-31,22,tags[i],0,2);
        if(w.lap[i]==3){label("Fertig   /   "+to_string(d.room.cash[i])+" Schläge",640,y-27,24,gold);continue;}
        float x=deskAt(hole),goal=flagAt(hole);
        box(x-17,y-14,6,26,ink);box(x+11,y-14,6,26,ink);
        box(x-29,y-19,58,8,0xdd9664);
        line(goal,y+11,goal,y-62,4,milk);
        poly(tags[i],{{goal,y-62},{goal+49,y-62},{goal+41,y-47},{goal+49,y-32},{goal,y-32}});
        label(to_string(hole+1),goal+20,y-47,16,ink);
        oval(goal,y+10,33,6,ink);
        float dir=d.room.tail[i]?-1:1;
        actor(p[i].k,u.x-30*dir,y+8,.59f,int(dir),0,w.power[i]?1:0,0);
        parcel(u.x,u.y,14);
        line(u.x,u.y-33,u.x+dir*(14+w.power[i]),u.y-33,6,gold);
    }
}
void pilotArt(){
    auto& w=run.shift.field;
    box(-18,77,1314,542,0x172536);
    for(int j=0;j<20;j++)box(164+50*j,130,2,438,0x24435b);
    for(int j=0;j<10;j++)box(161,134+48*j,966,2,0x24435b);
    for(int i=0;i<4;i++)if(w.npc[i].hp){
        auto& u=w.npc[i];float x=u.x,y=u.y;
        int kind=ride(i);
        C tint=tags[i];
        if(run.shift.room.tools[i])disc(x,y,67,61,tint,3);
        if(kind==0){
            disc(x,y,40,36,ink);disc(x,y,35,31,tint);
            for(int j=0;j<8;j++){
                float a=j*tau/8+t*4;
                line(x+35*cos(a),y+31*sin(a),x+49*cos(a),y+41*sin(a),4,milk);
            }
        }else{
            for(int sign:{-1,1}){
                box(x+sign*37-10,y-35,20,70,ink);
                for(int j=0;j<5;j++)box(x+sign*37-8,y+j*13-29,16,8,0x637382);
            }
            box(x-30,y-31,60,62,tint);disc(x,y-4,23,23,ink);
            if(kind==1)line(x,y-6,x+p[i].face*66,y-6,13,tint);
            else for(int dir:{-1,1})line(x+14*p[i].face,y+dir*25,x+62*p[i].face,y+dir*25,8,gold);
        }
        actor(p[i].k,x,y+14,.4f,p[i].face,0,0,0);
        box(x-33,y-51,66,8,ink);box(x-30,y-49,min(60.f,u.hp*.47f),4,tint);
        poster("P"+to_string(i+1),x,y-68,16,tint,0,2);
        auto& b=w.npc[i+4];
        if(b.hp){line(b.x,b.y,b.x-b.vx*4,b.y-b.vy*4,5,tint);disc(b.x,b.y,8,8,gold);}
    }
}
void terminalPost(float x,C c,const string& name){
    box(x-33,436,66,99,ink);box(x-28,443,56,86,0x455975);
    box(x-23,449,46,36,c);box(x-23,498,46,6,ink);
    poster(name,x,415,18,c,0,2);
}
void arcArt(){
    auto& d=run.shift;auto& w=d.field;auto& s=d.room;
    if(rule==Contract)chairWorld();
    if(rule==Golf)golfArt();
    if(rule==Pilot)pilotArt();
    if(rule==OfficeKart)forkliftWorld();
    if(rule==Outing){
        if(!s.index){
            box(481,411,313,107,0xeba345);
            for(int j=0;j<5;j++)box(495+j*55,422,47,38,0x85e2ef);
            for(int x:{533,741})caster(x,517,17,0x8dbad1);
            poster("AUSFLUG",645,487,21,milk,0,2);
        }
        if(s.index==1){
            auto& a=decks[tripDeck()];float x=centerOf(tripDeck());
            star(x,a.y-46,49,0x876b39,9,t*.31f);
            actor((run.count+4)%castSize,x,a.y-5,.74f,-1,0,0,0);
            poster("MITNEHMEN",x,a.y-106,16,gold,0,2);
        }
    }
    if(rule==CaptureCoffee){
        for(int id=0;id<2;id++){
            float x=postGate(id);terminalPost(x,tags[id],id?"B":"A");int held=s.cash[1-id]-1;
            float xx=x,y=462;
            if(held>=0&&held<4){xx=p[held].x;y=p[held].y-147;}
            disc(xx+14,y+3,10,9,milk,4);box(xx-16,y-10,32,27,milk);oval(xx,y-9,16,6,0x613421);
            box(xx-14,y,28,5,tags[id]);
        }
    }
    if(rule==Express){
        terminalPost(postGate(s.index),gold,"ZIEL");
        parcel(d.x,d.y,19);
    }
    if(rule==Bean){
        star(d.x,d.y,28,gold,9,t);oval(d.x,d.y,15,20,0x82421f);line(d.x-3,d.y-13,d.x+4,d.y+13,3,ink);
    }
    if(rule==Ghosts){
        for(int i=0;i<2;i++)terminalPost(i?958:322,s.index==i?gold:pale,i==s.index?"SCHLAG":"AUS");
        for(int i=0;i<4;i++)if(!p[i].hp&&w.npc[i].hp){
            auto& u=w.npc[i];float x=u.x,y=u.y;
            disc(x,y,25,26,tags[i]);box(x-25,y,50,24,tags[i]);
            for(int j:{-1,1})disc(x+j*8,y,4,7,ink);
            poster("P"+to_string(i+1),x,y-42,18,tags[i],0,2);
        }
    }
    if(rule==Inventory)for(int j=0;j<4;j++)terminalPost(postX(j),j==3?red:gold,j==3?"CHAOS":to_string(j+2)+" KISTEN");
    if(rule==Crumble){
        auto& base=decks[0];float width=base.w/12;
        for(int j=0;j<12;j++){
            float x=base.x+width*j;
            if(s.sector[j]<0){
                box(x,base.y-7,width+1,60,0x12192d);line(x,base.y+51,x+width,base.y+51,2,red);
            }else{
                box(x,base.y+1,width-2,7,s.sector[j]?red:gold);
                if(s.sector[j])line(x+12,base.y+7,x+width-11,base.y+33,4,ink);
            }
        }
        for(int j=1;j<4;j++)if(s.level[j])box(decks[j].x,decks[j].y-4,decks[j].w,9,red);
    }
    if(rule==DebugTeam){
        for(int j=0;j<16;j++)if(w.npc[j].hp){
            auto& u=w.npc[j];float x=u.x,y=u.y-37;
            C c=u.id==0?red:u.id==1?0x66e8f4:0xd9a3ff;
            for(int a:{-1,1})for(int b:{-1,0,1})line(x+a*8,y,x+29*a,y+b*22+5*sin(t*9),4,c);
            disc(x,y,18,24,ink);line(x,y-16,x,y+18,3,c);disc(x,y-23,9,9,c);
            poster(u.id==0?"BUG":u.id==1?"IO":"ERR",x,y-48,14,c,0,2);
        }
    }
    if(rule==Virus)for(int i=0;i<4;i++)if(active(i)&&side(i)){
        oval(p[i].x,p[i].y-48,49,60,0x99fc53,94);
        star(p[i].x,p[i].y-148,12,0xb6ed56,9,t);
    }
    if(rule==Cable)for(int i=0;i<4;i++)if(active(i))for(int j=i+1;j<4;j++)if(active(j)&&side(i)==side(j)){
        auto& a=p[i];auto& b=p[j];float span=std::hypot(a.x-b.x,a.y-b.y);
        float x=(a.x+b.x)*.5f,y=(a.y+b.y)*.5f-45+max(0.f,231-span)*.24f;
        C c=span>290?red:tags[side(i)];
        line(a.x,a.y-45,x,y,6,ink);line(b.x,b.y-45,x,y,6,ink);
        line(a.x,a.y-45,x,y,3,c);line(b.x,b.y-45,x,y,3,c);
    }
    if(rule==Invisible)for(int i=0;i<4;i++)if(active(i)&&w.npc[i].lock){
        auto& u=w.npc[i];
        for(int j:{-1,1})oval(u.x+9*j,u.y-3+2*j,7,4,tags[i],min(245,u.lock*7));
        disc(u.x,u.y-8,43-u.lock,(43-u.lock)*.45f,tags[i],2);
    }
    if(rule==CompanyWar||(rule==Marathon&&s.index==2)){
        float x=zoneCenter(),y=zoneHeight();box(x-55,y-93,110,93,0x8cfff3,91);box(x-55,y-4,110,4,0x8cfff3);
        star(x,y-80,22,gold,5,t);
    }
}
string status130(int i){
    auto& d=run.shift;auto& s=d.room;int pts=run.stats[i].points;
    if(rule==Contract)return p[i].hp?"Vertrag im Blick":"Gekündigt";
    if(rule==Empire)return to_string(pts)+" P.   "+to_string(s.cash[i])+" €   "+to_string(s.sector[i*3])+"/"+to_string(s.sector[i*3+1])+"/"+to_string(s.sector[i*3+2]);
    if(rule==Bean||rule==CompanyWar)return timeStamp(pts);
    if(rule==OfficeKart)return string(fleet[ride(i)])+"   "+to_string(d.field.lap[i])+"/3";
    if(rule==Golf)return to_string(d.field.lap[i])+" / 3    "+to_string(s.cash[i])+" Schläge";
    if(rule==Pilot)return to_string(d.field.npc[i].hp)+" KP    "+(s.cool[i]?durationText(s.cool[i]):"Spezial");
    if(rule==Inventory)return to_string(pts)+" / 10";
    if(rule==Ghosts)return !p[i].hp?to_string(pts)+" Mal gespukt":to_string(p[i].hp)+" Leben";
    if(rule==Virus)return side(i)?"Infiziert":"Gesund";
    if(rule==Council)return string(i==d.leader?"Chef":"Betriebsrat")+"   "+to_string(s.cash[i])+" %";
    if(rule==Cable||rule==Crumble)return to_string(p[i].hp)+" Leben";
    if(rule==SlowChaos||rule==Invisible)pts=run.stats[i].kos-run.stats[i].falls;
    return to_string(pts)+(pts==1?" Punkt":" Punkte");
}
void shiftHUD130(string& center,string& right,string& hint){
    auto& d=run.shift;auto& s=d.room;auto& w=d.field;
    if(rule==Contract){center=to_string(w.remaining)+" / 64   •   Ein Vertrag";hint="Sprung und Block   Lenken   •   Schlag   Rammen";}
    if(rule==OfficeKart){center="Drei Runden   •   Spezial nutzt Fundstück";hint="Rechts   Gas    /    Sprung und Block   Spur    /    Schlag   Abkürzung";}
    if(rule==Golf){center="Drei Löcher   /   Wenigste Schläge";hint="Links und Rechts   Richtung    •    Schlag halten    •    Spezial   Putten";}
    if(rule==Pilot){center="Schlag   Automatisch zielen und feuern";hint="Sprung und Block   Hoch und runter   •   Spezial   Fahrzeugfähigkeit";}
    if(rule==Outing){
        center=string(s.index==0?"Bus reparieren   ":s.index==1?"Kollegen sammeln   ":"Gepäck verstauen   ")+to_string(run.count)+(s.index==0?" / 5":s.index==1?" / 6":" / 3");
        hint=s.index==0?"Schalter treffen":s.index==1?"Zum markierten Kollegen springen":"Pakete zu wechselnden Toren bringen";
    }
    if(rule==CaptureCoffee){center="A    "+to_string(d.score[0])+"    :    "+to_string(d.score[1])+"    B   /   bis 4";hint="Kaffee vom Gegner holen und zurück zur eigenen Farbe!";}
    if(rule==Express){center="Fünf Pakete zustellen";hint="Treffer auf den Paketträger übernehmen die Sendung.";}
    if(rule==Empire){
        center=branches[min(2,s.index)]+" im Aufschwung    /    Ausbau 3 €";
        hint="Block + Schlag   Versand    /    Laden   Forschung    /    Spezial   Personal";
    }
    if(rule==Bean){center=d.owner<0?"Bohne einsammeln":"P"+to_string(d.owner+1)+" trägt die Bohne";hint="Treffer übernehmen die Bohne. Insgesamt 60 Sekunden halten!";}
    if(rule==Ghosts){center="Nach dem Aus spukt ihr weiter!";hint="Als Geist zur goldenen Maschine laufen und Schlag drücken.";}
    if(rule==Inventory){center="Kisten zählen und zum passenden Regal";hint="Block + Schlag   Sortieren oder am roten Regal sabotieren";}
    if(rule==Crumble){center="Rot bricht weg!";hint="In Bewegung bleiben. Die Platten wachsen nach.";}
    if(rule==Council){center="Block + Spezial bei 100 Prozent";hint="Chef sperrt Spezialangriffe   •   Streik heilt und stoppt den Chef";}
    if(rule==DebugTeam){center="Ralf und Team   •   Welle "+to_string(d.wave)+" / 5";hint="Fehler bekämpfen. Bei Störungen funktionieren nur normale Angriffe.";}
    if(rule==Virus){center=to_string(run.count)+" infiziert";hint="Grün steckt an! Übersteht die Schicht ohne Kontakt.";}
    if(rule==Cable){center="Das Kabel zieht euch zurück";hint="In der Nähe des Partners lädt das Finale.";}
    if(rule==Invisible){center="Achtet auf Schritte und Geräusche";hint="Angriffe verraten eure Position. K. o. minus Stürze.";}
    if(rule==SlowChaos){center=slow?"ZEITLUPE!":"Jeder Treffer bremst die Zeit.";hint="K. o. minus Stürze";}
    if(rule==Marathon){
        if(d.boss){nightHUD(center,right,hint);return;}
        center=roomNames[clamp(s.index,0,3)]+"   "+(s.index==2?timeStamp(run.count):to_string(run.count))+" / "+(s.index==2?timeStamp(w.value):to_string(w.value));
        hint=s.index==0?"Abwechselnd an beide Tore liefern":s.index==1?"Leuchtende Schalter treffen":"Zone gemeinsam halten";
    }
    if(rule==CompanyWar){center=sectors[clamp(s.map.target,0,8)]+"     A "+timeStamp(d.score[0])+"    B "+timeStamp(d.score[1]);hint="Die Mehrheit in der Zone zählt. Fünf Abteilungen gewinnen den Krieg!";}
    if(hideGameHUD||rule==Contract||sides(rule))return;
    int n=0,j=0;for(auto& f:p)n+=f.mode!=0;
    for(int i=0;i<4;i++)if(p[i].mode){
        float x=640+(j++-(n-1)*.5f)*315-56;
        stripe(x-94,581,179,30,ink);
        if(rule==Inventory){
            int count=clamp(s.tools[i],2,4);
            for(int q=0;q<count;q++)parcel(x-74+22*q,596,9);
            label(status130(i),x+52,596,16,tags[i],1,0,73);
        }else label(status130(i),x,596,16,tags[i],1,0,172);
    }
}
void report130(string& title,string& sub,string& next){
    auto& d=run.shift;auto& w=d.field;
    if(d.day){
        title=run.passed?"Der ganz normale Feierabend!":"Der Tag war zu lang!";
        sub=run.passed?"Stefan hat seine fünf Minuten bekommen. Die Tür ist offen.":dayText[clamp(d.room.index,0,12)];
        next="Neuer Arbeitstag";return;
    }
    if(d.fourth){
        title=run.passed?"Nachtschicht verkürzt!":"Zutritt gesperrt!";
        sub=nightBook[d.mission].title+"   •   "+nightChoice[d.mission%5][d.choice];
        if(run.passed&&d.mission==29){int id=midnightEnding(w.signs);title=midnightNames[id];sub=midnightLines[id];}
        next=!run.passed?"Neuer Versuch":d.mission==29?"Zum Abschluss":"Nächstes Kapitel";return;
    }
    if(rule==Contract&&w.rival>=0&&w.rival<64){
        title=wardrobe::nameFor(w.npc[w.rival].id)+" bekommt den Vertrag!";
        sub="Platz "+to_string(w.rival+1)+"   •   "+to_string(64-w.remaining)+" Kündigungen";
    }else if(rule==CompanyWar){
        auto& b=d.room.map;bool ended=captured(b);
        title=ended?teamName(side(winner))+" übernimmt die Firma!":winner<0?"Umkämpfte Abteilung":teamName(side(winner))+" erobert "+sectors[clamp(b.target,0,8)];
        sub="Abteilungen     A   "+to_string(std::popcount(unsigned(b.blue)))+"     B   "+to_string(std::popcount(unsigned(b.red)));
        next=ended?"Neuer Firmenkrieg":"Firmenkarte";
    }else if(rule==Marathon){
        title="Raum "+to_string(d.wave)+(run.passed?" geschafft!":" gescheitert!");
        sub=run.passed?"Ein Upgrade für den nächsten Raum wählen.":"Die Serie endet hier. Euer Rekord bleibt erhalten.";
        next=run.passed?"Weiter":"Neue Serie";
    }else if(rule==Outing||rule==DebugTeam){
        title=rule==Outing?(run.passed?"Alle an Bord!":"Ausflug abgesagt!"):(run.passed?"Build erfolgreich!":"Kompilierung abgebrochen!");
        sub=rule==Outing?"Etappe "+to_string(min(3,d.room.index+1))+" von 3":"Fehlerwelle "+to_string(d.wave)+" von 5";
    }else if(rule==Virus){title=winner>=0&&side(winner)?"Alle haben Montag!":"Quarantäne gelungen!";sub=to_string(run.count)+" infizierte Kollegen";}
    else if(rule==Council&&winner>=0)title=winner==d.leader?"Der Chef gewinnt!":"Der Betriebsrat gewinnt!";
    else if(winner>=0)sub=rules[rule]+"   •   "+status130(winner);
}
