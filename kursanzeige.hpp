#pragma once
string courseName(int id){
    static const char* names[]={"Find your workplace","Coffee is ready","First hit","Block","Throw","Recovery","Special and final","First duel",
       "Move left","Move right","Jump","Double jump","Charged hit","Roll","Perfect block","Riposte","Perfect dodge","Roll cut",
       "Air directions","Air combo","Escape a grab","Reflect a shot","Combo breaker","Rescue ally","Team final","Final exam"};
    return language::english?string(names[id]):course::title[id];
}
void advancedHint(){
    using namespace course;
    bool en=language::english;
    auto k=[](int j){return actionName(mode[0],j);};
    string right=k(1),jump=k(2),hit=k(3),spec=k(4),heavy=k(5),guard=k(6);
    auto& a=p[0];
    string action,tip,failure;
    switch(step){
    case 14:case 15:case 16:
        action=guard+(step==16?" + "+right:"")+(en?" just before contact":" kurz vor dem Treffer");
        if(step==15){
            action=guard+(en?" then release and hit ":" lösen, dann ")+hit;
            if(!perfect)action=guard+(en?" just before impact, then release and hit ":" kurz vor Treffer, lösen, dann ")+hit;
            tip=en?"Holding block while attacking throws instead.":"Mit gehaltenem Block wird der Angriff zum Wurf.";
        }else tip=step==14?(en?"Only the first three block ticks count.":"Nur die ersten drei Blockschritte zählen."):(en?"Roll as the punch arrives.":"Beim eintreffenden Schlag rollen.");
        if(frame>0&&frame<=51)tip+=(en?"   Contact in ":"   Treffer in ")+to_string(51-frame);
        failure=step==16?(en?"No attack dodged in the opening roll ticks.":"Kein Angriff im Startfenster der Rolle."):thrown?(en?"Throw detected. Release block before attacking.":"Wurf erkannt. Vor dem Angriff Block lösen."):perfect?(en?"Riposte missed or window expired.":"Konter verfehlt oder Zeitfenster vorbei."):walk?(en?"Ordinary block. Block later.":"Normaler Block. Später blocken."):(en?"No perfect block at impact.":"Beim Treffer fehlte der perfekte Block.");
        break;
    case 17:
        action=guard+" + "+right+(en?", then during the roll ":", dann in der Rolle ")+hit;
        tip=en?"Let the roll start first.":"Erst anrollen und dann angreifen.";
        failure=en?"Roll cut missed. Attack halfway through the roll.":"Kein Rollentreffer. Erst in der Mitte der Rolle angreifen.";break;
    case 18:
        action=(en?"At GO, hit in midair with ":"Bei LOS in der Luft treffen mit ")+(phase==0?right:phase==1?jump:guard)+" + "+hit;
        tip=to_string(phase+1)+" / 3    "+(phase==0?(en?"Forward":"Vorwärts"):phase==1?(en?"Up":"Aufwärts"):(en?"Down":"Abwärts"));
        failure=en?"Direction missed. Press both together before landing.":"Richtung verfehlt. Beides vor der Landung gleichzeitig drücken.";break;
    case 19:
        action=right+" + "+hit+(en?", keep moving and tap again ":", weiterfliegen und erneut ")+hit;
        tip=en?"Chase the first hit. Strike again after a quarter second.":"Nach dem ersten Treffer folgen. Nach einer Viertelsekunde erneut treffen.";
        failure=first?(en?"Follow-up missed. Keep moving right.":"Folgetreffer fehlt. Nach rechts mitfliegen."):(en?"First air hit missing.":"Erster Lufttreffer fehlt.");break;
    case 20:
        action=(en?"When grabbed press ":"Im Griff gleichzeitig ")+jump+" + "+hit;
        tip=en?"Wait until grabbed, then escape before the throw.":"Erst nach dem Zupacken, vor dem Abwurf.";
        failure=en?"Missed the grab window. Press both once you are held.":"Grifffenster verpasst. Erst beim Festhalten beide Tasten drücken.";break;
    case 21:
        action=guard+" + "+heavy+(en?" just before the projectile hits":" kurz vor dem Geschosstreffer");
        tip=en?"Reflect during the first three guard ticks. No attack button.":"Spiegle im ersten bis dritten Blockschritt. Ohne Angriffstaste.";
        if(frame>0&&frame<=58)tip+=(en?"   Impact in ":"   Kontakt in ")+to_string(58-frame);
        failure=en?"No reflection. Wait until the shot reaches Klaus.":"Nicht reflektiert. Bis kurz vor Klaus warten.";break;
    case 22:
        action=(en?"While stunned ":"In Betäubung ")+guard+" + "+heavy+" + "+hit;
        tip=en?"Take the hit first. Costs 30 energy and needs 5 seconds to recharge.":"Erst treffen lassen. Kostet 30 Energie und braucht 5 Sekunden Erholung.";
        failure=en?"No breaker while stunned. Press all three together after the hit.":"Keine Befreiung in Betäubung. Erst nach Treffer alle drei drücken.";break;
    case 23:
        action=(en?"Teams • At GO ":"Teams • Bei LOS ")+guard+" + "+heavy+" + "+spec;
        tip=en?"Torsten may repair props and Ralf compiles. With those roles add attack.":"Torsten repariert ggf., Ralf kompiliert. Bei beiden Angriff dazu halten.";
        failure=en?"Ally out of range. Act immediately at GO.":"Partner außer Reichweite. Sofort bei LOS helfen.";break;
    case 24:
        action=(en?"Teams • Near your ally press ":"Teams • Neben deinem Partner ")+spec;
        tip=en?"Both bars full. The nearby CPU partner joins automatically.":"Beide Leisten voll. Der nahe KI-Partner löst gleichzeitig aus.";
        failure=en?"No team final. Stay near your ally and use Special.":"Kein Teamfinale. Beim Partner bleiben und Spezial nutzen.";break;
    case 25:
        action=(en?"Win and use two techniques   ":"Siegen und zwei Techniken zeigen   ")+to_string(successes())+" / 2";
        tip=(en?"Examples • Charged hit ":"Beispiele • Ladeschlag ")+heavy+(en?", air hit ":", Lufttreffer ")+right+" + "+hit;
        failure=winner!=0?(en?"Duel not won. Guard and counter.":"Duell nicht gewonnen. Blocken und kontern."):(en?"Win without two different techniques.":"Sieg ohne zwei verschiedene Techniken.");break;
    }
    if(step==15&&a.parry)tip=(en?"Release block now! ":"Block jetzt lösen! ")+hit;
    if(delay){
        action=phaseDone?(en?"Direction hit!":"Richtung getroffen!"):passed?(en?"Passed!":"Bestanden!"):failure;
        tip=en?"R to retry or Start then X":"R wiederholt die Übung oder Start und dann X";
    }
    box(0,0,1280,108,ink);
    label(to_string(lesson+1)+" / 24    "+courseName(step),254,20,20,gold,1,0,490);
    label((mode[0]>=4?"Controller ":en?"Keyboard ":"Tastatur ")+to_string(mode[0]>=4?mode[0]-3:mode[0])+"   Modern",640,20,17,milk,1,0,250);
    label(en?"Tab / Back  Skip    R  Retry    Esc / Start  Pause":"Tab / Back  Weiter    R  Neu    Esc / Start  Pause",1020,20,16,pale,1,0,490);
    label(action,640,52,24,passed?gold:milk,1,0,1240);
    label(tip,640,87,18,pale,1,0,1240);
}
