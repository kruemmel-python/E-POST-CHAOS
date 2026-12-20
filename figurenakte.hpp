#pragma once
// Included inside atelier. Keep edits in the preview until Übernehmen.
int powerRow=0;
bool biography=false;
void choosePower(int dir){
    auto& l=working[hero];
    if(powerRow==0)hero=(hero+castSize+dir)%castSize;
    if(powerRow==1)l.skillMode=(l.skillMode+4+dir)%4;
    if(powerRow==2)l.finishMode=(l.finishMode+2+dir)%2;
    if(powerRow==3)l.personality=(l.personality+1+11+dir)%11-1;
}
void powerCard(){
    const auto& l=working[hero];auto role=roles[hero];
    C c=role.color;int pass=l.passiveId>=0?l.passiveId:hero;
    box(0,0,1280,720,ink);
    box(42,40,576,539,0x262b47);box(640,40,598,539,0x20243d);
    label("MEIN KAMPFSTIL",327,77,29,gold,1);
    label(biography?"PERSONALNOTIZ":"KI-PERSÖNLICHKEIT",938,77,29,milk,1);
    stripe(67,110,521,146,role.shade,17);
    std::swap(looks[hero],working[hero]);personnel::pose(hero,293,244,1.10f,0);std::swap(looks[hero],working[hero]);
    const string profile=l.personality<0?"Automatisch":talent::profiles[l.personality];
    const string fields[]={"Rolle","Spezial  "+to_string(l.skillMode+1)+"/4","Finale  "+to_string(l.finishMode+1)+"/2","KI-Stil"};
    const string values[]={role.name,talent::skill(hero,l.skillMode),talent::ultimate(hero,l.finishMode),profile};
    for(int j=0;j<4;j++){
        float y=290+56*j;
        box(66,y-22,522,47,j==powerRow?0x455475:ink);
        label(fields[j],141,y,18,powerRow==j?gold:pale,1);
        label("‹",227,y,26,milk);label(values[j],393,y,19,milk,1,0,292);label("›",566,y,26,milk);
    }
    label("PASSIV   /   "+talent::passive(pass),328,508,21,c,1,0,493);
    label(talent::effect(pass),328,545,18,milk,1,0,501);
    box(671,528,531,39,0x354660);
    label(biography?"F5    KI und Gedächtnis":"F5    Geschichte, Rivalen und Teamangriffe",937,548,17,milk,1);
    label("↑ ↓   Auswahl     /     ← →   Ändern     /     Esc   Zurück zum Editor     /     Im Editor mit Enter speichern",640,611,19,gold,1);
    if(biography){
        int rival=talent::rival(hero);
        actor(rival,731,225,1.04f,-1,0,0,0);
        label("RIVALITÄT MIT",1018,136,18,pale,1);
        label(roles[rival].name,1018,173,23,roles[rival].color,1,0,356);
        auto story=talent::story(hero);
        size_t split=story.size()>53?story.rfind(' ',53):string::npos;
        label(story.substr(0,split),938,259,18,milk,1,0,550);
        if(split!=string::npos)label(story.substr(split+1),938,287,18,milk,1,0,550);
        label("TEAM-FINALES   /   BEIDE SPEZIAL BEI 100 %",938,341,18,gold,1);
        int row=0,total=0;
        for(auto& d:duo::list)if(d.left==hero||d.right==hero)total++;
        float pitch=min(29.f,134.f/max(1,total-1));
        for(auto& d:duo::list)if(d.left==hero||d.right==hero){
            int mate=d.left==hero?d.right:d.left;
            label(roles[mate].name+"    ·    "+d.title,938,379+pitch*row++,int(min(18.f,pitch-1)),roles[mate].color,1,0,546);
        }
        return;
    }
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
    std::swap(looks[hero],working[hero]);
    string resolved=talent::profiles[talent::temper(hero)];
    std::swap(looks[hero],working[hero]);
    label(resolved,938,100,16,c,1,0,498);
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
       "Setzt Bühnenaufbau, Hindernisse und Ereignis zurück.","Schleudert Gegner mit einer Fehlermeldung aus dem Weg.",
       "Zwei Mäuse mit unabhängigen Flugbahnen und Rückflug.","Erst markieren, erneut ausführen und zwischen Orten wechseln.",
       "Zieht das Ziel auf die andere Seite von Ralf.","Unterbricht den Angriff und verzögert den nächsten Trick.",
       "Baut die Bühne neu auf. Die einzelne Welle lässt sich umgehen."};
    const string input[]={"Block + Ladeschlag + Sprung","Wie oben + Richtung","Schlag + Ladeschlag","Schlag in der Luft",
        "Block an der Kante","Block + zur Wand","Beim Werfen","Beide mit Ladeschlag","Block + Ladeschlag + Schlag",
        "Block + Ladeschlag + Spezial","Zwei Geschosse kreuzen sich","Schlag während einer Rolle","Block + Schlag kurz vor Kontakt",
        "Block + Ladeschlag kurz vor Kontakt","Im Griff Sprung + Schlag","Sprung + Richtung beim Wandtreffer"};
    const string notes[]={"Schaltet den aktiven Berufstrick für dieses Spiel weiter.","Wechselt zwischen den beiden Finales.",
        "Bodenangriff. Ab 50 Energie gegen Ziele ab 140 Stress ein Finisher.","Nach Lufttreffer erneut schlagen, bis zu vier Treffer.",
        "Festhalten. Mit Sprung zurück oder mit Schlag befreien.","An der Plattform hinauflaufen.",
        "Schlag loslassen. Richtung, Sprung hoch oder Block abwärts.","Zeitgleich im Nahkampf gewinnt der stärker geladene Schlag.",
        "Betäubung für 30 Energie brechen. Fünf Sekunden Abklingzeit.",
        "Teamrettung. Ralf und Torsten drücken dazu zusätzlich Schlag.","Gleich starke Geschosse neutralisieren sich.",
        "Rolle mit einem schnellen Schlag beenden.","Geschoss fangen. Mit Schlag zurückwerfen.",
        "Feindliches Geschoss bei perfektem Timing reflektieren.","Vor dem Wurf losreißen und abspringen.",
        "Von der Wand weg lenken, um sich abzufangen."};
    for(int j=0;j<16;j++){
        float y=129+j*29.5f;
        box(49,y-13,1182,27,j%2?0x242840:0x303856);
        if(build)label(to_string(technique::cost[j])+" %",109,y,17,pale,1);
        label(build?technique::tasks[j]:input[j],build?345:282,y,19,0x67ede4,1,0,build?363:441);
        label(build?fx[j]:notes[j],870,y,18,milk,1,0,695);
    }
    label(build?"Richtung links blättert rückwärts. Die Anzeige an Ralf zeigt den nächsten Befehl und die Ladung.":
        "Torsten repariert mit Block + Ladeschlag + Spezial die Hindernisse der Bühne.",640,615,18,gold,1);
}
