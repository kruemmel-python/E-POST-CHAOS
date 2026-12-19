#pragma once
// Included inside atelier. Keep edits in the preview until Übernehmen.
int powerRow=0;
void choosePower(int dir){
    auto& l=working[hero];
    if(powerRow==0)hero=(hero+castSize+dir)%castSize;
    if(powerRow==1)l.skillMode=(l.skillMode+4+dir)%4;
    if(powerRow==2)l.finishMode=(l.finishMode+2+dir)%2;
}
void powerCard(){
    const auto& l=working[hero];auto role=roles[hero];
    C c=role.color;int pass=l.passiveId>=0?l.passiveId:hero;
    box(0,0,1280,720,ink);
    box(42,40,576,539,0x262b47);box(640,40,598,539,0x20243d);
    label("MEIN KAMPFSTIL",327,77,29,gold,1);
    label("KI-PERSÖNLICHKEIT",938,77,29,milk,1);
    stripe(67,110,521,146,role.shade,17);
    std::swap(looks[hero],working[hero]);personnel::pose(hero,293,244,1.10f,0);std::swap(looks[hero],working[hero]);
    const string fields[]={"Rolle","Spezial  "+to_string(l.skillMode+1)+"/4","Finale  "+to_string(l.finishMode+1)+"/2"};
    const string values[]={role.name,talent::skill(hero,l.skillMode),talent::ultimate(hero,l.finishMode)};
    for(int j=0;j<3;j++){
        float y=290+56*j;
        box(66,y-22,522,47,j==powerRow?0x455475:ink);
        label(fields[j],141,y,18,powerRow==j?gold:pale,1);
        label("‹",227,y,26,milk);label(values[j],393,y,19,milk,1,0,292);label("›",566,y,26,milk);
    }
    label("PASSIV   /   "+talent::passive(pass),328,478,21,c,1,0,493);
    label(talent::effect(pass),328,516,19,milk,1,0,501);
    label("Spezial und Finale gelten im modernen Kampfsystem.",328,551,16,pale,1,0,498);
    const auto& a=academy::traits[hero];
    const int v[]={a.courage,a.fear,a.aggression,a.glee,a.team,a.risk,a.patience,a.revenge,a.learning,a.help};
    const char* names[]={"Mut","Angst","Aggressivität","Schadenfreude","Teamfähigkeit","Risiko","Geduld","Rache","Lernbereitschaft","Hilfsbereitschaft"};
    for(int n=0;n<10;n++){
        float y=124+n*29;label(names[n],777,y,17,pale,1);
        box(900,y-5,233,10,ink);box(900,y-5,v[n]*2.33f,10,c);label(to_string(v[n]),1172,y,17,milk,1);
    }
    auto& m=academy::data.memory[hero];
    label(string("LOKALES GEDÄCHTNIS   /   ")+(academy::data.enabled?"AN":"AUS"),938,442,19,gold,1);
    const string notes[]={"Siege "+to_string(m.wins),"Hilfe "+to_string(m.help),"Serien "+to_string(m.spam),
        "Kaffeeklau "+to_string(m.coffee),"Rückzüge "+to_string(m.fear),"Teams "+to_string(m.teams)};
    for(int j=0;j<6;j++)label(notes[j],755+j%3*184,482+j/3*32,17,milk,1,0,173);
    label("F2   Lernen und Löschen",938,551,16,pale,1);
    label("↑ ↓   Auswahl     /     ← →   Ändern     /     Esc   Zurück zum Editor     /     Im Editor mit Enter speichern",640,611,19,gold,1);
}
void knowledge(){
    bool build=tab==6;
    box(0,0,1280,720,ink);
    label(build?"RALF    /    COMPILER":"MODERNES KAMPFSYSTEM",640,46,31,gold,1);
    label(build?"Block + Ladeschlag halten. Mit Schlag wählen, mit Spezial ausführen. Treffer füllen die Leiste.":
        "Die neue Variante ist in den Spielregeln wählbar. Hilfe zu den bisherigen Aktionen steht unter Techniken.",640,91,19,milk,1,0,1150);
    const string fx[]={"Zeigt aktive Trefferbereiche und Geschosse drei Sekunden lang.",
       "Entfernt Störung, Betäubung und Energieverlust.","Nimmt die Hälfte des letzten Treffers binnen 3,5 Sekunden zurück.",
       "Kopiert den gegnerischen Berufstrick.","Löscht feindliche Geschosse in der Nähe.","Zwei Kurzzeitkopien greifen beim Standardschlag mit an.",
       "Repariert zerstörte Hindernisse.","Zieht nahen Gegnern Energie vom Finalbalken ab.","Zerlegt die Umgebung in Pixel und sperrt Spezial kurzzeitig.",
       "Setzt Bühnenaufbau, Hindernisse und Ereignis zurück.","Schleudert Gegner mit einer Fehlermeldung aus dem Weg."};
    const string input[]={"Block + Ladeschlag + Sprung","Wie oben + Richtung","Schlag + Ladeschlag","Schlag in der Luft",
        "Block an der Kante","Block + zur Wand","Beim Werfen","Beide mit Ladeschlag","Block + Ladeschlag + Schlag",
        "Block + Ladeschlag + Spezial","Zwei Geschosse kreuzen sich"};
    const string notes[]={"Schaltet den aktiven Berufstrick für dieses Spiel weiter.","Wechselt zwischen den beiden Finales.",
        "Bodenangriff. Ab 50 Energie gegen Ziele ab 140 Stress ein Finisher.","Nach Lufttreffer erneut schlagen, bis zu vier Treffer.",
        "Festhalten. Mit Sprung zurück oder mit Schlag befreien.","An der Plattform hinauflaufen.",
        "Links, rechts, mit Sprung hoch oder mit Block abwärts.","Zeitgleich im Nahkampf gewinnt der stärker geladene Schlag.",
        "Betäubung für 30 Energie brechen. Fünf Sekunden Abklingzeit.",
        "Teamrettung. Ralf und Torsten drücken dazu zusätzlich Schlag.","Gleich starke Geschosse neutralisieren sich."};
    for(int j=0;j<11;j++){
        float y=147+j*42;
        box(49,y-19,1182,39,j%2?0x242840:0x303856);
        if(build)label(to_string(technique::cost[j])+" %",109,y,17,pale,1);
        label(build?technique::tasks[j]:input[j],build?345:282,y,19,0x67ede4,1,0,build?363:441);
        label(build?fx[j]:notes[j],870,y,18,milk,1,0,695);
    }
    label(build?"Richtung links blättert rückwärts. Die Anzeige an Ralf zeigt den nächsten Befehl und die Ladung.":
        "Torsten repariert mit Block + Ladeschlag + Spezial die Hindernisse der Bühne.",640,615,18,gold,1);
}
