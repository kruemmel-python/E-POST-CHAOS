#pragma once
namespace campus {
string unit(double d,string suffix=""){
    char value[36];std::snprintf(value,sizeof value,"%.1f",d);
    return string(value)+suffix;
}
void extraDraw(){
    if(board::open){board::draw();return;}
    if(panel==45&&stadt::visible){stadt::draw();return;}
    if(panel==45)stadt::button(924,660,321,46,stadt::tr("D   Firmenstadt","D   Company town"),true);
    if(panel==44||panel==45||panel==48){stripe(38,661,285,45,0x195060);label("B    Konzernzentrale",180,683,19,gold,1);}
    auto& d=data;
    constexpr C mint=0x5ef2c1,navy=0x19314d,blue=0x253e59;
    auto caption=[](string s){label(s,640,618,19,gold,1,0,1190);};
    stripe(1045,30,180,51,red);label("ESC   Zurück",1135,55,20,milk,1);
    label(!note.empty()?note:panel==43?"G / X / C ändern den sozialen Zustand der ausgewählten Person.":"ESC   Hauptmenü",640,683,19,accents[1],1,0,1164);
    label(portal::entries[6][panel-43],389,60,37,gold,1,0,650);
    label(timeText(),879,53,18,milk,1);
    label(string(seasonTitle[seasonId()])+"   /   "+weatherNames[d.weather]+((panel==44||panel==45||panel==48)?("   /   "+to_string(speed)+"×"):""),879,80,16,pale,1);
    if(panel==43||panel==47||panel==45){
        int a=selection;
        auto& m=leben::view.values[a];auto& e=employees[a];
        stripe(60,130,300,442,navy);
        label("PERSONAL    /    "+two(a+1)+"   •   100",210,161,17,pale,1);
        oval(212,386,98,19,ink);actor(a,208,386,1.67f,1,e.moving,0,0);
        label(roles[a].name,210,432,27,gold,1,0,272);
        label(names[e.room],210,474,20,milk,1,0,273);
        label(to_string(d.shifts[a])+" Arbeitseinsätze",210,531,18,mint,1);
        if(panel==43){
            auto& svc=leben::view;
            if(svc.state<0){
                string error=svc.state==-10?"Organismen werden geladen":svc.state==-1?"EPostTatarus.dll fehlt":svc.state==-2?"Unpassende Schnittstelle":svc.state==-3?"Profil konnte nicht geöffnet werden":svc.state==-5?"Profil bereits geöffnet oder schreibgeschützt":"Simulation angehalten";
                label(error,785,324,25,gold,1);
            }else{
                string status=svc.state==3?"Beschädigt • schreibgeschützt":svc.saving?"Speichert …":svc.saved<0?"Speicherfehler":svc.saved?"Gesichert":svc.state==2?"Reserve geladen":m.restored?"Fortgesetzt":"Neu";
                label("SYNTHETIC ORGANISM    /    "+to_string(m.steps)+" Schritte    •    "+unit(m.seconds," s")+"    /    "+status,812,138,18,mint,1,0,806);
                box(402,163,811,97,navy);
                for(int k=0;k<4;k++)box(404,174+24*k,805,1,blue);
                int n=min(80,traceCount);
                auto sample=[&](int i){return trace[a][(traceCount-n+i)%80];};
                float lo=999,hi=0;
                for(int k=0;k<n;k++){lo=min(lo,sample(k));hi=max(hi,sample(k));}
                auto yAt=[&](int i){return 240-(sample(i)-lo)*56/max(3.f,hi-lo);};
                for(int k=1;k<n;k++)line(1196-8*(n-k),yAt(k-1),1204-8*(n-k),yAt(k),3,mint);
                label("PULS   /   "+unit(m.pulse),484,200,18,milk,1);
                label("letzte "+to_string(n)+" Werte",484,228,15,pale,1);
                string values[]={"Atmung    "+unit(m.respiration," / min"),"Sauerstoff    "+unit(100*m.oxygen," %"),"Herzleistung    "+unit(m.flow," l/min"),"Blutdruck    "+unit(m.pressure," mmHg"),"Nieren    "+unit(m.filtration," ml/min"),"Glukose    "+unit(m.glucose," mmol/l"),"NERVUS    "+unit(100*m.sympathetic," %"),"Reflex    "+unit(m.reflex*100," %"),"Spikes    "+to_string(m.spikes),"Synapsen    "+to_string(m.synapses),"Energie    "+unit(m.energy),"Neuheit    "+unit(100*m.novelty," %"),"Vorsicht    "+unit(100*m.caution," %"),"Initiative    "+unit(100*m.initiative," %"),"Sicherheit    "+unit(100*m.safety," %"),"Kontakte    "+to_string(m.interactions),"Lernproben    "+to_string(m.samples),"Episoden    "+to_string(m.episodes)};
                for(int i=0;i<18;i++){
                    int u=402+i/6*272,v=277+i%6*42;box(u,v,265,38,i%2?navy:blue);
                    label(values[i],u+132,v+19,18,i%6?milk:mint,1,0,249);
                }
                label("100 Organismen    •    letzter Rechenschritt   "+unit(svc.spent," ms")+"    /    S   Speichern",810,555,18,pale,1);
            }
            caption("Pfeile   Person    /    Tab   Beziehungen    /    G   Hilfe    /    X   Streit    /    C   Klären    /    Enter   Besuchen");
        }else if(panel==47){
            for(int j=0;j<12;j++){
                int u=400+(j/6)*415,v=141+(j%6)*55,value=d.temperament[a][j];
                label(string(traits[j])+"   /   "+to_string(value),u+194,v+14,19,milk,1);
                box(u+17,v+35,350,8,blue);box(u+17,v+35,3.5f*value,8,j%2?mint:gold);
            }
            auto person=[](int n){return n?roles[n-1].name:string("offen");};
            label("Befreundet mit   "+person(d.friends[a])+"    /    Streit mit   "+person(d.enemies[a]),809,496,23,gold,1,0,803);
            label(to_string(d.meetings[a])+" Gespräche    •    "+to_string(d.favors[a])+" Gefallen    •    "+to_string(d.disputes[a])+" Konflikte",810,545,18,pale,1);
            caption("Pfeile   Person    /    Tab   Live-Monitor    /    Enter   Auf dem Campus besuchen");
        }else{
            for(int j=0;j<100;j++){
                int u=395+j%10*82,v=132+j/10*37,population=0;
                for(auto& colleague:employees)population+=colleague.room==j;
                box(u,v,79,34,j==e.room?gold:population?0x196159:blue);
                label(string(names[j])+"   "+to_string(population),u+40,v+17,14,j==e.room?ink:milk,1,0,76);
            }
            label("Sortiert   "+to_string(d.output)+"    /    Moral   "+to_string(d.morale)+" %    /    Budget   "+to_string(d.budget),805,514,18,mint,1);
            const auto& m=moraleReport;
            if(m.target>=0){
                string trend=m.target>d.morale?" ↑ ":m.target<d.morale?" ↓ ":" = ";
                label("Ziel"+trend+to_string(m.target)+" %   Vorrat "+to_string(m.stock)+"   + Pausen "+to_string(m.breaks)+"   + Lohn "+to_string(m.salary)
                    +"   − Preis "+to_string(m.price)+"   − Erschöpft "+to_string(m.exhausted)+"   + Ruhe "+to_string(m.resting)+"   − Störungen "+to_string(m.faults),805,539,15,pale,1,0,800);
            }else label("Kaffee   "+to_string(d.stock)+"    /    Nächste Moralwertung in "+to_string(30-d.minutes%30)+" Firmenmin.",805,539,15,d.stock?pale:gold,1,0,800);
            label(bulletins?history[(bulletins-1)%10]:"Die Schicht beginnt",808,565,17,milk,1,0,804);
            caption("Pfeile   Beobachten    /    Leertaste   Übernehmen    /    F6   Tempo    /    M   Leitung    /    G   Wetter");
        }
    }
    if(panel==44){
        int values[]={d.staff,d.salary,d.breaks,d.coffeePrice,d.machines,d.kitchen,d.science,d.stock,d.faults,d.morale};
        for(int i=0;i<10;i++){
            int v=147+i*41;
            stripe(80,v,605,37,i==selection?gold:navy);
            C c=i==selection?ink:milk;
            label(investments[i],238,v+18,18,c,1);label(to_string(values[i]),464,v+18,19,c,1);
            label(managerCost[i]?to_string(managerCost[i])+" €":"laufend",596,v+18,17,c,1);
        }
        stripe(721,146,490,413,navy);
        label("SCHICHTBILANZ",965,182,22,mint,1);
        label(to_string(d.budget)+" €",965,247,43,gold,1);
        label(to_string(d.output)+" Briefe sortiert",965,316,24,milk,1);
        label("Moral   "+to_string(d.morale)+" %    /    Ausfälle   "+to_string(d.faults),965,375,18,pale,1);
        box(771,411,386,13,blue);box(771,411,d.morale*3.86f,13,mint);
        label(significance[selection],965,487,18,milk,1,0,458);
        caption("↑ ↓   Auswahl    /    ← →   Ändern    /    Enter   Kaufen    /    F6   Tempo    /    G   Wetter");
    }
    if(panel==46){
        for(int j=0;j<6;j++){
            int u=82+j%3*370,v=160+j/3*170;
            stripe(u,v,353,155,j==selection?gold:navy);
            actor(j==0?devId:74+j,u+60,v+118,.83f,1,.1f,0,0);
            label(projects[j],u+215,v+49,22,j==selection?ink:mint,1,0,230);
            label(projectsInfo[j],u+213,v+95,16,j==selection?ink:milk,1,0,240);
        }
        label(string(stages[labs[selection]])+"   •   "+rules[rulesLab[selection]],640,548,21,milk,1);
        caption("Enter   Experiment    /    F6   CPU-Duell    /    Tab   Labor besuchen");
    }
    if(panel==48){
        stripe(78,133,310,427,navy);actor(7,229,436,2.1f,1,0,0,0);
        label("E-POST TV",231,503,29,gold,1);
        stripe(405,132,801,72,red);label(topics[channel],805,167,29,milk,1);
        string headlines[]={"Seit Schichtbeginn sortiert   "+to_string(d.output),"Kaffeevorrat   "+to_string(d.stock),"Störungsmeldungen   "+to_string(d.accidents),"Reparaturen   "+to_string(d.repairs),"Saison   "+to_string(d.seasonNo),weatherNames[d.weather],"Versuche   "+to_string(d.experiments),"Schichtgröße   "+to_string(d.staff),"Budget   "+to_string(d.budget)+" €","Moral   "+to_string(d.morale)+" %"};
        label(headlines[channel],807,246,23,mint,1);
        for(int i=0;i<min(6,bulletins);i++){
            box(411,287+i*45,788,40,i%2?navy:blue);
            label(history[(bulletins+9-i)%10],806,307+i*45,18,milk,1,0,767);
        }
        caption("Pfeile   Ressort    /    Enter   Sport    /    H   Highlights    /    F6   Tempo");
    }
    if(panel==49){
        string categories[]={"Modus","Person","Arena"};
        label(language::translate(categories[searchTab])+"   /   "+(query.empty()?language::translate("Tippen zum Suchen"):query),649,141,25,mint,1,0,1100,false);
        int row=0;
        for(int k=0;k<100;k++){
            int j=(selection+k)%100;if(!matches(j))continue;
            int v=180+row*47;stripe(86,v,620,42,row?navy:gold);
            label((fav[searchTab]==j?"★   ":"")+itemName(j),393,v+21,21,row?milk:ink,1,0,598);
            if(++row==8)break;
        }
        if(!row)label(language::english?"No matches • Backspace to edit":"Keine Treffer • Rücktaste korrigiert",393,220,21,gold,1);
        stripe(738,181,450,368,navy);
        actor(searchTab==1?selection:slot[0],962,383,1.46f,1,.2f,0,0);
        label(rules[searchTab?opt.rule:selection],964,433,24,gold,1,0,421);
        label(stages[searchTab==2?selection:opt.stage],963,496,22,milk,1,0,419);
        caption("Tab   Kategorie    /    Entf   Leeren    /    F2   Merken    /    F3   Abrufen    /    Enter   Wählen    /    F6   CPU");
    }
}
}
