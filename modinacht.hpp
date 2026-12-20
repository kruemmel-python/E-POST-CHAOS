#pragma once
// Night shift choices recur over six acts. Their effects are reconstructed
// from completed chapters, so replays and retries never duplicate a benefit.
struct NightScene{
    string title,script;
    int stage,boss,count;
    bool parcel=false;
};
const NightScene nightBook[]={
    {"21:59 Uhr","Freitag. Ralf installiert ein experimentelles Update aus seiner Forschung. Das Licht flackert.",45,0,5},
    {"Nur mit Administratorrechten","Alle Türen sind verriegelt. Selbst der Kaffee verlangt jetzt Administratorrechte. Holt die drei Ausweise!",31,0,3,true},
    {"Espresso mit System","Der autonome Kaffeeautomat mahlt gerade die Stechuhr. Springt über seine Espressowellen!",8,23,0},
    {"Der Papierflieger","Auf dem Rollfeld landet die erste Abmahnung. Findet die sechs Seiten des Notfallplans.",41,0,6},
    {"Halle ohne Ausgang","In der verlassenen Fabrik laufen noch die alten Förderbänder. Bringt die Sicherungen zur Notstromleitung!",42,0,3,true},
    {"Der längste Ausdruck","PRINTOS 9000 druckt die gesamte Firmenchronik auf einmal aus. Bleibt in Bewegung!",4,24,0},
    {"Umsteigen verboten","Der letzte Zug fährt in einer Schleife. Hinter den Schaltern liegen die richtigen Abfahrtszeiten.",51,0,7},
    {"Einmal bis Montag","Jedes Paket in der Unterwelt enthält eine Stunde. Bringt die vier leichtesten nach oben!",43,0,4,true},
    {"Die doppelte Buchführung","Der digitale Schichtleiter verdoppelt ständig die Arbeitszeit. Trefft ihn, bevor die Überstunden euch erdrücken!",25,25,0},
    {"Preisschild statt Name","Im Supermarkt steht die Belegschaft im Sonderangebot. Scannt die Ausweise, um den Fehler zu melden.",44,0,7},
    {"Falsch abgeheftet","Die Personalakten wurden im Firmenmuseum ausgestellt. Vier leere Ordner helfen beim Austausch.",54,0,4,true},
    {"Letzte Verwarnung","Der Personalakten-Titan verschickt Abmahnungen. Wer rechtzeitig blockt, bleibt aktenkundig unschuldig.",11,26,0},
    {"Das Frühstücksbuffet","Im Firmenhotel steht Zimmer vier unter Quarantäne. Öffnet die elektronischen Zimmerschlösser!",48,0,8},
    {"Verhandlungsmasse","Ein Ausschuss fordert vier gestempelte Pausenanträge. Stellt sie persönlich zu!",34,0,4,true},
    {"Pause auf Befehl","Der Betriebsrats-Golem meint es gut. Bei seinem Warnsignal müssen alle aufhören anzugreifen.",5,27,0},
    {"Schwimmende Schichten","Der Logistikponton treibt ab. Löst die acht Sperren an den Rettungsbooten!",50,0,8},
    {"Bitte anschnallen","Vier Ersatzteile rasen über die Paket-Achterbahn. Bringt sie zur Bremse!",53,0,4,true},
    {"Karton für Karton","Der Paketkoloss baut seinen Körper aus herumliegenden Paketen wieder auf. Sammelt sie vor ihm ein!",32,28,0},
    {"Künstlicher Schnee","Auf dem Weihnachtsmarkt verkauft die Firmen-KI Optimismus in Einzeldosen. Unterbrecht die neun Leitungen!",49,0,9},
    {"Fünf gute Gründe","Chat-Bert bittet um fünf gute Gründe für den Feierabend. Liefert sie ab, ehe er die Frage ändert!",52,0,5,true},
    {"Neue Geschäftsbedingungen","Chat-Bert Ultra ändert mitten im Gespräch die Regeln. Achtet auf die Ansage über dem Spielfeld!",17,29,0},
    {"Die dunkle Seite","Die Mondstation funkt um Hilfe. Findet die neun defekten Satelliten, bevor der Funk abreißt!",46,0,9},
    {"Eine Frage der Kühlung","Im vulkanischen Rechenzentrum brodelt der Boden. Liefert fünf Kühlzellen aus!",47,0,5,true},
    {"Plattform nicht gefunden","BUG-404 Omega löscht Teile der Arena. Achtet auf die rote Warnung und sucht sicheren Boden!",37,30,0},
    {"Ralfs Sicherungskopie","Die Forschungsdaten sind in zehn Blöcke aufgeteilt. Sucht die Originale zwischen den Kopien.",16,0,10},
    {"Post aus der Zukunft","Eine ältere Version des Compilers kennt den Notausgang. Tragt fünf Programmteile zusammen!",36,0,5,true},
    {"Ein Fehler in Zeile null","Der korrumpierte Compiler vertauscht die Angriffe und verschiebt die Plattformen. Folgt den Symbolen!",45,31,0},
    {"Der Kern der Sache","Im TATARUS-Kern wartet eine Kopie der gesamten Belegschaft. Öffnet alle elf Datenkanäle!",55,0,11},
    {"Letzte Zustellung","Auf dem Dach stehen sechs Rechner. Verbindet sie, bevor der nächste Freitag beginnt!",10,0,6,true},
    {"Die endlose Schicht","NACHTSCHICHT.EXE beherrscht alle neun Programme. Nutzt eure Entscheidungen und holt euch den Feierabend zurück!",55,32,0}
};
static_assert(std::size(nightBook)==30);
const string systemNotice="SYSTEMMELDUNG. Mitarbeiter wurden erfolgreich digitalisiert. Feierabend wurde aus Effizienzgründen deaktiviert. Vielen Dank für Ihre Mitarbeit.";
const string nightChoice[][2]={
    {"Mitarbeiter retten","Maschinen abschalten"},{"Geschäftsführung vertrauen","Betriebsrat einschalten"},
    {"Die KI überzeugen","Rebellion planen"},{"Ralfs Software einsetzen","Das Experiment isolieren"},
    {"Sicherungen teilen","Notstrom bündeln"}
};
const string nightGains[][2]={
    {"Erholung im Team","Zusatzschaden"},{"Schnellere Zustellung","Schutz zum Start"},
    {"Weniger Störangriffe","Stärkere Treffer"},{"Extra-Sprung","Geringere Störung"},
    {"Finalenergie","Kurze Schalterpausen"}
};
const string midnightNames[]={"Analog am Montag","Die erste KI-Pause","Der Chefsessel bleibt leer",
    "Der letzte Stempel","Schichtvertrag 2.0","Pausen für alle","Die Offline-Firma","Gemeinsamer Quellcode",
    "Ein Update zu viel","Das Recht auf Abschalten","Das TATARUS-Protokoll","Feierabend für immer"};
const string midnightLines[]={
    "Der Vorstand schaltet die Server ab und verteilt Bleistifte. Am Montag wird wieder angespitzt.",
    "Die Geschäftsführung ernennt die KI zur Pausenaufsicht. Ihr erster Beschluss gilt ihr selbst.",
    "Der Vorstand flieht vor dem Aufstand. Der leere Chefsessel gewinnt die nächste Wahl.",
    "Der Betriebsrat zieht den Stecker. Zum ersten Mal stempelt die ganze Firma gleichzeitig aus.",
    "Menschen und Maschinen unterschreiben gemeinsam. Wer Überstunden will, muss sie begründen.",
    "Die Rebellion erringt die Vier-Tage-Woche. Der Montag legt Widerspruch ein.",
    "Ralfs Notfallprogramm bringt den Vorstand ins Homeoffice. Dort fehlt allerdings das Netzwerkkabel.",
    "Ralf und die KI schreiben den Feierabend direkt in den Arbeitsvertrag. Die Firma kompiliert fehlerfrei.",
    "Das Experiment stürzt den Vorstand. Ralf darf das nächste Update nur noch vor dem Frühstück starten.",
    "Der Betriebsrat archiviert Ralfs Software. Der Ausschalter erhält einen eigenen Tarifvertrag.",
    "Die gerettete Belegschaft und die KI führen TATARUS gemeinsam. Ralf sperrt Updates ab 21 Uhr.",
    "Der Betriebsrat gewinnt mit Ralfs Code die Rebellion. Das System meldet dauerhaft Wochenende."
};
int votesFor(int bits,int done,int topic,int choice=0){
    int n=0;for(int j=topic;j<done;j+=5)n+=int(!(bits&(1<<j)))==choice;
    return n;
}
int midnightEnding(int mask){
    int unionWins=votesFor(mask,30,1)<4;
    int update=votesFor(mask,30,3)>=4;
    int pact=votesFor(mask,30,2);
    int end=pact<3?2:pact>=4&&votesFor(mask,30,0)>=4?1:0;
    return (unionWins+update*2)*3+end;
}
int alliesAtNight(int topic,int choice=0){
    auto& d=run.shift;
    return votesFor(d.field.signs,d.mission,topic,choice)+int(d.mission%5==topic&&d.choice==choice);
}
void projectSetup(){
    auto& d=run.shift;auto& w=d.field;auto& r=file().fourth;
    d.fourth=true;d.mission=min(29,r.chapter);d.choice=decision;
    int old=(1<<d.mission)-1;
    w.signs=r.votes&old;w.jobs=r.tasks&old;w.secrets=r.secrets&old;
    const auto& ep=nightBook[d.mission];stage=ep.stage;d.boss=ep.boss;limit=6900;
    d.room.pace=1;
    if(preview)setStoryText(ep.script+(d.mission?"":" "+systemNotice));
}
void projectSaved(){
    auto& d=run.shift;auto& w=d.field;auto& s=file();
    if(!d.choice)w.signs|=1<<d.mission;
    if(w.task)w.jobs|=1<<d.mission;
    if(w.found)w.secrets|=1<<d.mission;
    s.fourth={d.mission+1,w.signs,w.jobs,w.secrets,0};
    if(d.mission==29){
        int ending=midnightEnding(w.signs);s.endings4|=1<<ending;
        setStoryText(midnightNames[ending]+". "+midnightLines[ending]);
    }
}
int nightPower(){
    if(!nightProject())return 0;
    return min(12,2*alliesAtNight(0,1)+alliesAtNight(2,1));
}
int currentThreat(){
    auto& d=run.shift;
    if(d.boss==32)return 23+d.room.index%9;
    return d.boss;
}
void nightPulse(){
    auto& d=run.shift;auto& w=d.field;auto& s=d.room;
    for(int& v:s.disabled)if(v>0)--v;
    for(int& v:s.cool)if(v>0)--v;
    if(w.cycle)--w.cycle;
    if(nightProject())for(auto& f:p)if(f.hp){
        if(frame==1){f.inv=max(f.inv,50*alliesAtNight(1,1));f.super=min(100,f.super+14*alliesAtNight(4));}
        if(frame%246==0)f.stress=max(0,f.stress-5*alliesAtNight(0));
        if(alliesAtNight(3)&&f.ground>=0)f.jumps=max(3,f.jumps);
        if(f.glitch&&alliesAtNight(3,1))--f.glitch;
    }
    if(s.outcome==1&&w.cycle)for(auto& f:p)if(f.hp&&f.ground<0)f.vy-=13;
    if(s.outcome==2&&w.cycle)for(auto& f:p)if(f.hp&&frame%52==0)f.super=100;
    if(s.outcome==3&&w.cycle&&frame%60==0)for(auto& f:p)if(f.hp&&f.ground==0){f.vy=-648;f.ground=-1;}
    if(s.outcome==4&&w.cycle){
        for(int id:{1,2,3}){
            auto& a=decks[id];auto base=layout(stage)[id];
            float next=clamp(base.x+88*sin((181-w.cycle)*.07f+id),6.f,1274.f-a.w);
            for(auto& f:p)if(f.ground==id)f.x+=next-a.x;
            a.x=next;
        }
    }
    if(s.outcome==5&&w.cycle&&frame%30==0)for(auto& f:p)if(f.hp&&f.attack){f.stun=max(f.stun,12);}
    if(s.outcome==6&&w.cycle==1){
        if(drop.id>=0){auto& b=run.chief;b.health=min(b.maximum,b.health+41);drop={};burst(b.x,b.y-71,gold,"+41",10);}
    }
}
void projectAttack(int type,int act){
    auto& d=run.shift;auto& s=d.room;auto& b=run.chief;auto& w=d.field;
    int count=nightProject()&&alliesAtNight(2)>=3?1:2;
    if(type==32){type=currentThreat();s.index=(s.index+1)%9;}
    auto drift=[&](int n,int speed){
        for(int j=0;j<n;j++)for(int dir:{-1,1})shots.push_back({b.x,b.y+30-j*62,dir*float(speed),0,-1,125,6});
    };
    switch(type){
        case 23:
            drift(act==2?count:1,488+act*73);
            if(act==1)for(int j=-2;j<=2;j++)shots.push_back({b.x,b.y,149.f*j,-356,-1,119,4});
            break;
        case 24:
            for(int j=0;j<4+count*2;j++)shots.push_back({197.f+j*125,-19.f-j*29,0,454+31.f*act,-1,125,2});
            break;
        case 25:
            s.pace=min(128,2*max(s.pace,1));limit=min(10500,limit+min(600,60*s.pace));
            drift(1,349+2*s.pace);
            for(auto& f:p)if(f.hp&&!f.guarding)f.stress=min(999,f.stress+min(12,s.pace));
            break;
        case 26:
            for(int i=0;i<4;i++)if(active(i)&&!p[i].guarding){
                s.level[i]=min(3,s.level[i]+1);p[i].glitch=s.level[i]*33;
                if(s.level[i]==3){hit(i,sign(p[i].x-b.x),17,104,true);s.level[i]=0;}
            }
            drift(1,366);break;
        case 27:
            s.outcome=5;w.cycle=74;drift(1,365);break;
        case 28:
            s.outcome=6;w.cycle=87;drop={clamp(b.aim,222.f,1058.f),497,4,126};
            drift(1,437);break;
        case 29:
            s.outcome=1+act;w.cycle=114;drift(1,431);break;
        case 30:{
            int target=1+act;
            s.disabled[target]=163;
            for(auto& f:p)if(f.ground==target){f.ground=-1;f.vy=111;}
            drift(1,391);break;
        }
        case 31:
            s.outcome=4;w.cycle=181;drift(count,408);break;
        case 33:
            for(int i=0;i<4;i++)if(active(i)){
                float x=p[i].x;
                shots.push_back({x,-27,0,395,-1,134,2});
                if(!p[i].guarding)p[i].glitch=39;
            }
            drift(1,430+act*58);break;
        case 34:drift(1,410);break;
    }
}
const string dayText[]={
    "06:00   Dienstbeginn. Ausweise scannen!",
    "06:01   Der Kaffee ist alle.",
    "06:03   Der Drucker frisst die Frühschicht.",
    "06:07   Rita wischt den einzigen Ausgang.",
    "06:12   Stefan ordnet Überstunden an.",
    "06:15   Ralf startet ein Update.",
    "06:16   Alle Systeme offline.",
    "06:17   Chat-Bert meldet, alles sei in Ordnung.",
    "06:18   Erster Boss! Holt euch den Kaffee zurück.",
    "Repariert die sechs Stationen bis zum Feierabend.",
    "Der Ausgang ist frei. Schnell zur Tür rechts!",
    "Stefan   „Ach, wo ich dich gerade sehe. Hättest du noch fünf Minuten?“",
    "ENDBOSS FREIGESCHALTET!"
};
void startDay(){
    auto& d=run.shift;d.day=true;launchDay=false;d.room.index=0;
    stage=7;limit=10800;
    setStoryText(dayText[0]);
}
void dayBoss(int boss,int hp){
    auto& d=run.shift;d.boss=boss;auto& b=run.chief;b=Manager{};
    b.maximum=b.health=hp*(1+living())/2;
    b.x=640;b.y=425;shots.clear();drop={};run.count=0;
    for(auto& f:p)if(f.hp){f.stress=max(0,f.stress-25);f.inv=max(70,f.inv);}
}
void dayStep(){
    auto& d=run.shift;int& id=d.room.index;
    constexpr int minute[]={0,1,3,7,12,15,16,17,18};
    if(id<8&&frame>=minute[id+1]*60){
        ++id;setStoryText(dayText[id]);radio::add(dayText[id],2,60);
        if(id==1){drop={};for(auto& f:p)f.super=0;}
        if(id==4)for(auto& f:p)if(f.hp)f.stress=min(999,f.stress+19);
        if(id==5)for(auto& f:p)if(f.hp)f.glitch=105;
        if(id==8)dayBoss(23,151);
    }
    if(id>=2&&id<=5&&frame%66==0)for(int j=0;j<4;j++)shots.push_back({240.f+j*255,-35,0,499,-1,125,2});
    if(id>=3&&id<=7)for(auto& f:p)if(f.hp&&f.x>868&&f.y>=505)f.vx-=50;
    if(id==8&&!run.chief.health){
        id=9;d.boss=0;d.lock=0;run.count=0;d.room.pace=frame;shots.clear();setStoryText(dayText[9]);
    }
    if(id==9&&run.count>=6&&frame-d.room.pace>=600){
        id=10;setStoryText(dayText[id]);run.count=0;
    }
    if(id==10&&claimant(1020,487,75,66)>=0){
        id=11;d.room.pace=frame;setStoryText(dayText[id]);tone(553,61,.38f);
    }
    if(id==11&&frame-d.room.pace>=207){id=12;dayBoss(33,259);setStoryText(dayText[id]);}
}
