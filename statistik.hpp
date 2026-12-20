#pragma once
namespace firm {
constexpr C accents[]={0xffde56,0x68f7da,0xfe856e,0x89bfff,0xeba3ff};
string ratio(int a,int b){return b?to_string(int(100LL*a/b))+" %":"–";}
string timeText(int s){return to_string(s/60)+":"+(s%60<10?"0":"")+to_string(s%60);}
void csv(){
    auto file=saveFile.parent_path()/"Statistik.csv";std::ofstream out(file);
    out<<"\xef\xbb\xbf"<<"Figur;Spiele;Siege;KO;Sekunden_110;Duelle;Gegner_besiegt;Gegen_Gegner_verloren\n";
    for(int k=0;k<castSize;k++)out<<roles[k].name<<';'<<card.played[k]<<';'<<card.won[k]<<';'<<card.outs[k]<<';'<<data.clock[k]<<';'<<data.duels[k]<<';'<<data.wins[k]<<';'<<data.loss[k]<<'\n';
    out<<"\nArena;Besuche\n";
    for(int j=0;j<arenaCount;j++)out<<stages[j]<<';'<<card.visits[j]<<'\n';
    out<<"\nTrefferorte;Spalten 1 bis 12\n";
    for(int j=0;j<72;j++)out<<data.heat[j]<<(j%12==11?'\n':';');
    out<<"\nAngriffe;Erfolg;Stress;Kombo;Rekord;Laengste_Runde;Schaden_EUR\n"<<data.attempt<<';'<<data.success<<';'<<data.damage<<';'<<data.combo<<';'<<data.best<<';'<<data.longest<<';'<<data.invoice<<'\n';
    out.close();note=out?"Statistik.csv im Profilordner gespeichert":"Export fehlgeschlagen";
}
void stats(){
    auto& d=data;
    string headers[]={"Schichtbilanz","Duelle und Siegquote","Trefferorte   /   Spielfeld","Arenen"};
    label(headers[side],830,60,21,pale,1,0,391);
    if(side==0){
        auto top=[](auto& arr){return int(std::max_element(std::begin(arr),std::end(arr))-std::begin(arr));};
        const string names[]={"Spielzeit ab 1.1","Siege","Trefferquote","Stress verursacht","Beste Kombo","Schnellster Sieg","Längste Partie","Sachschaden","Lieblingsfigur","Stammarena","Rivale","K. o."};
        string values[]={timeText(d.seconds),ratio(card.a[Wins],card.a[Games]),ratio(d.success,d.attempt),to_string(d.damage)+" %",to_string(d.combo),
            timeText(d.best),timeText(d.longest),to_string(d.invoice)+" €",card.a[Games]?roles[top(card.played)].name:"–",card.a[Games]?stages[top(card.visits)]:"–",
            d.loss[top(d.loss)]?roles[top(d.loss)].name:"–",to_string(card.a[KO])};
        for(int j=0;j<12;j++){
            float u=62+391*(j%3),v=116+96*(j/3);
            stripe(u,v,366,84,0x303856,5);
            label(names[j],u+183,v+22,17,pale,1);label(values[j],u+183,v+55,29,gold,0,0,332);
        }
        label("Letzte 20 Partien   ›",195,552,20,milk,1);
        for(int j=0;j<20;j++){
            int n=j>=min(20,d.history)?-1:d.trend[(max(0,d.history-20)+j)%20];
            box(356+43*j,566-n*15,34,26+n*15,n<0?0x343b5e:n==2?accents[1]:n==1?pale:red);
        }
    }
    if(side==1||side==3){
        int count=side==1?castSize:arenaCount;
        int maximum=max(1,*std::max_element(std::begin(card.visits),std::end(card.visits)));
        for(int j=0;j<11;j++){
            int k=selection/11*11+j;if(k>=count)break;
            float v=122+43*j;bool on=k==selection;
            box(85,v,1110,39,on?0x445576:0x282f4f);
            label(side==1?roles[k].name:stages[k],278,v+20,19,on?gold:milk,1,0,358);
            int num=side==1?card.won[k]:card.visits[k],den=side==1?card.played[k]:maximum;
            box(476,v+13,302,13,ink);box(476,v+13,302.f*num/max(1,den),12,accents[1]);
            label(side==1?ratio(num,den)+"   /   "+to_string(den)+" Spiele   /   "+timeText(d.clock[k]):to_string(num)+" Besuche",976,v+19,19,milk,1,0,391);
        }
        if(side==1)label("Gegen "+roles[selection].name+"    /    "+to_string(d.wins[selection])+" Siege    •    "+to_string(d.loss[selection])+" Niederlagen    •    "+to_string(d.duels[selection])+" Begegnungen",640,610,20,gold,1);
    }
    if(side==2){
        int m=max(1,*std::max_element(std::begin(d.heat),std::end(d.heat)));
        for(int j=0;j<72;j++){
            float u=109+89*(j%12),v=124+77*(j/12);
            box(u,v,84,72,0x2a3952);box(u,v,84,72,0xff682d,int(255*sqrt(float(d.heat[j])/m)));
            if(d.heat[j])label(to_string(d.heat[j]),u+42,v+36,21,milk,1);
        }
        label("Treffer pro Feld    /    Orange zeigt die höchste Dichte",640,613,19,gold,1);
    }
    label("← →   Ansicht       ↑ ↓   Blättern       Enter   CSV exportieren",640,641,18,pale,1);
}
const string edition[]={"Dienstantritt","Spezialauftrag","Nachtschicht","Legende"};
void cards(){
    int k=subject(selection),grade=selection%4;C c=accents[grade+1];
    label(to_string(std::count_if(std::begin(data.count),std::end(data.count),[](int v){return v>0;}))+" / "+to_string(size)+"   •   "+to_string(duplicate())+" doppelt",850,63,21,milk,1,0,350);
    for(int j=0;j<12;j++){
        int id=selection/12*12+j;if(id>=size)break;
        float u=71+163*(j%4),v=132+157*(j/4);
        bool has=data.count[id]>0;
        stripe(u,v,149,144,selection==id?gold:has?accents[j%4+1]:0x384363,4);
        box(u+7,v+7,134,130,0x202c44);
        if(has)actor(subject(id),u+73,v+108,.77f,1,0,j%4==1,j%4==2,false,j%4==3);
        else envelope(u+73,v+68,48,0x4d5871);
        label("#"+to_string(id+1)+(has?"  × "+to_string(data.count[id]):""),u+71,v+121,15,milk,1);
    }
    stripe(780,125,390,472,c,8);box(791,135,369,451,ink);
    label(subjectTitle(selection),976,176,35,c,0,0,344);
    label(venueCard(selection)>=0?"Schauplatz":selection>=620?"Montagsausgabe":selection>=564?"Sonderdruck":selection>=500?edition[grade]:selection>=411?"Geheimdokument":selection>=192&&(selection<300||selection>=364)?(selection%2?"Signatur":"Talent"):edition[grade],976,217,21,milk,1);
    if(data.count[selection])actor(k,977,441,1.63f,1,0,grade==1,grade==2,false,grade==3);
    else label("?",976,346,110,c);
    int stars=grade+2;
    for(int j=0;j<stars;j++)star(977+28*(j-.5f*(stars-1)),467,13,c);
    string texts[]={roles[k].quote,roles[k].special,"Nach 18 Uhr nur mit Zuschlag.",k==devId?"5 Sterne. Eine DLL fehlt.":finals[k]};
    label(venueCard(selection)>=0?taglines[venueCard(selection)]:selection>=780?roles[k].special:selection>=700?finals[k]:selection>=620?talent::story(k):selection>=564?talent::passive(k):selection>=500?texts[grade]:selection>=475?finals[k]:selection>=411?talent::story(k):selection>=192&&(selection<300||selection>=364)?(selection%2?talent::ultimate(k,1):talent::passive(k)):texts[grade],976,510,18,milk,1,0,348);
    label(data.count[selection]?"Im Album":"Preis   "+to_string(3+grade)+" doppelte Karten",976,556,19,c,1);
    label("Pfeile   Karte      /      Tab   Nächste Seite      /      Enter   Doppelte eintauschen",640,632,20,pale,1);
}
const string custom[]={"Rahmen","Namensfarbe","Büro","Treffereffekt"};
int& attribute(int j){auto& d=data;int* a[]={&d.trim,&d.paint,&d.deskStyle,&d.sparks};return *a[j];}
void career(){
    auto& d=data;
    label(season.empty()?ranks[rank()]:season,834,60,23,gold,1,0,372);
    for(int j=0;j<8;j++){
        int n=min(needs[j],j==6?std::popcount(unsigned(d.tasks[j]))+std::popcount(unsigned(d.high))+std::popcount(unsigned(d.high2))+std::popcount(unsigned(d.high3)):d.tasks[j]);
        float v=125+j*58;
        stripe(65,v,614,51,n==needs[j]?0x1d6260:0x303855);
        label(j<4?"TAG":"WOCHE",133,v+25,15,gold,1);
        label(jobs[j],370,v+25,19,milk,1,0,369);
        label(to_string(n)+" / "+to_string(needs[j]),608,v+25,18,gold,1);
    }
    box(743,130,419,199,0x324763);
    for(int j=0;j<=d.deskStyle;j++){float u=785+81*j;star(u,169,22,accents[j]);box(u-17,195,34,7,ink);}
    box(764,291,368,15,0x98674c);actor(card.pic,953,299,.79f,1,0,0,0);
    stripe(764,306,365,45,accents[d.trim]);box(777,311,346,35,ink);
    label(card.name,951,328,21,accents[d.paint],1);
    for(int j=0;j<4;j++){
        stripe(742,369+54*j,423,47,selection==j?gold:0x303855);
        label(custom[j]+"     ‹   "+to_string(attribute(j)+1)+"   ›",951,392+54*j,20,selection==j?ink:milk,1);
    }
    label("Tag +80 XP    /    Woche +200 XP    /    Beförderung schaltet Stile frei    /    Pfeile   Büro gestalten",640,617,20,pale,1,0,1180);
}
}
