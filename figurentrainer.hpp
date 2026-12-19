#pragma once
namespace trainer {
struct Tips { string title,action,comment; };
Tips advice(int i){
    auto& l=desk::sheet.line[i];
    if(l.breaks)return {"Block überlastet","Nach drei geblockten Treffern seitlich ausweichen und die Blocklast abbauen.","Deine Schicht dauert länger als dein Schild."};
    if(l.tumbles>=2)return {"Kanten absichern","Erst mit dem zweiten Sprung Höhe gewinnen, dann Spezial zur Rettung nutzen.","Der Keller ist keine Außenstelle."};
    if(l.received>=70&&l.blocks==0)return {"Zu offen","Bei einem nahen Schlag kurz blocken und sofort mit Schlag kontern.","Deine Nase hat heute genug gearbeitet."};
    if(l.starts>=6&&3*l.specials>=2*l.starts)return {"Spezial vorhersehbar","Mit einem kurzen Schlag beginnen und Spezial für den Landepunkt aufsparen.","Der Kopierer hätte die Abwechslung geliebt."};
    if(l.starts>=6&&3*l.hit<=l.starts)return {"Abstand einschätzen","Bis auf eine Körperbreite heranlaufen und beim Ausholen stehen bleiben.","Die Luft ist ausreichend gelocht."};
    if(l.blocks>=3&&!l.counters)return {"Gutes Timing beim Block","Direkt nach dem Block loslassen und mit einem Schlag antworten.","Die Eingangspost ist sortiert. Zeit für den Ausgang."};
    if(!l.starts)return {"Erste Schritte","Mit Schlag die Reichweite prüfen. Auf einer oberen Plattform mit Block und Sprung abtauchen.","Das Team hat deinen Kalender auf beschäftigt gestellt."};
    if(l.best>=3)return {"Starke Serie","Den nächsten Treffer in der Luft mit einem gerichteten Angriff verlängern.","Der Betriebsrat prüft schon die Taktzahl."};
    return {"Nächste Übung","Den gegnerischen Ladeschlag mit einer Rolle umgehen und aus der Rolle schlagen.","Noch eine Runde passt auf den Stundenzettel."};
}
void draw(){
    box(0,0,1280,720,ink,248);
    label("KI-TRAINER    /    NACHBESPRECHUNG",640,56,30,gold,2);
    label("TREFFER   /   AUSGETEILTER UND ERHALTENER STRESS   /   BLOCKS   /   KONTER   /   BESTE SERIE",640,97,17,pale,1);
    int n=0;
    for(int i=0;i<4;i++)if(p[i].mode){
        auto& l=desk::sheet.line[i];auto tip=advice(i);int y=128+130*n++;
        auto& r=roles[p[i].k];box(50,y,1180,121,0x262b47);box(50,y,7,121,r.color);
        label("P"+to_string(i+1)+"   "+wardrobe::nameFor(p[i].k),227,y+27,21,r.color,1,0,302);
        label(to_string(l.hit)+"   /   "+to_string(l.given)+" · "+to_string(l.received)+"   /   "+
            to_string(l.blocks)+"   /   "+to_string(l.counters)+"   /   "+to_string(l.best),227,y+62,19,milk,1,0,305);
        label(talent::profiles[talent::temper(p[i].k)],227,y+95,16,pale,1,0,292);
        label(tip.title,800,y+27,21,gold,1);
        label(tip.action,800,y+62,19,milk,1,0,792);
        label(tip.comment,800,y+95,17,pale,1,0,792);
    }
    label("F4    Zurück zum Ergebnis",640,681,19,milk,1);
}
}
