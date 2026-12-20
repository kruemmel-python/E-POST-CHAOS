#pragma once
void sixthGallery(){
    int seen=file().endings6;
    label("Morgen ist frei?    "+to_string(std::popcount(unsigned(seen)))+" / 8",640,124,27,milk);
    for(int j=0;j<8;j++){
        float y=179+j*56;bool known=seen&(1<<j);
        stripe(112,y-24,1045,49,known?0x49446e:0x2a405e,8);
        label("Ende "+to_string(j+1),208,y,21,known?gold:pale);
        label(known?loopEndings[j]:"Noch nicht entdeckt",690,y-10,18,milk,1,0,855);
        label(string(j%2?"Ab 30":"Unter 30")+" Teamstimmen    •    "+(j&2?"ab 15":"unter 15")+" Minuten    •    Finale mit "+(j&4?"Tempo":"Team"),690,y+11,16,gold,1);
    }
    stripe(406,632,456,55,gold);label("ENTER    Zur Kapitelkarte",640,658,22,ink);
}
void sixthPage(){
    auto& q=file().timeline();int id=resetting?0:min(59,q.chapter);auto& ep=tuesdayBook[id];
    for(int j=0;j<6;j++){
        float x=145+j*198;
        label(tuesdayActs[j],x,122,16,id/10==j?gold:pale,1,0,188);
        for(int k=0;k<10;k++){
            int n=j*10+k;float dx=x-85+k*19;
            disc(dx,149,9,9,n==id?gold:n<id?0x68ddba:0x405577);
            label(to_string(n+1),dx,149,11,n<=id?ink:milk);
        }
    }
    float age=viewOptions.calm()?0.f:max(0.f,t-beganAt);
    box(75,178,447,253,0x192846);box(84,186,429,228,0x15344a);
    for(int i=0;i<11;i++)for(int j=0;j<6;j++){
        float x=95+i*37,y=229+j*20;
        box(x,y,31,16,(i*7+j+int(age*2))%6?0x1d465f:0x266783);
    }
    box(84,368,429,8,0x4ab79d);
    label(stages[ep.place],298,199,17,milk,1,0,409);
    actor(devId,180,368,1.08f,1,0,sin(age*3)>.56,0);
    if(ep.chief)chronoBoss(ep.chief,377,296+4*sin(age*4),false);
    else{
        float y=286+9*sin(age*4);
        disc(367,y,65,65,0x234663);disc(367,y,53,53,gold,5);
        envelope(367,y,78);
    }
    label(string(file().branch?"Kopie":"Original")+"    •    Kapitel "+to_string(id+1)+" von 60",298,396,17,gold,1);
    box(539,178,674,252,0x263855);
    label(ep.title,876,207,28,gold,0,0,619);
    dialogLine(ep.line,249,milk);
    label("Bisherige Entscheidungen",876,314,17,pale,1);
    label(to_string(resetting?0:q.votes)+" × Team    •    "+to_string(resetting?0:id-q.votes)+" × Tempo    •    "+to_string(resetting?0:q.tasks)+" × Minuten",876,352,21,0x6cf0d9);
    label(loopGoal(id),876,399,19,gold,1,0,618);
    for(int j=0;j<2;j++){
        float x=354+565*j;
        stripe(x-256,449,501,115,j==focus?gold:0x334968,13);
        label(j?"Tempo machen":"Team schützen",x,481,23,j==focus?ink:milk,0,0,457);
        label(j?"Schneller zustellen und härter zuschlagen":"Länger geschützt starten und Stress abbauen",x,528,18,j==focus?ink:pale,1,0,451);
    }
    label("T    "+string(file().forked?"Zeitlinie wechseln":"Kopie anlegen und dort spielen")+"    •    Fangt in den ersten 25 Sekunden die goldene Uhr für mehr Energie.",640,591,17,pale,1,0,1150);
}
