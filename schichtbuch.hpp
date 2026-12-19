#pragma once
#include <bit>
int row=0,deck=1;
string titles[]={"Schichtplan","Spielregeln","Werkstatt","Stempelpass"};
Layout backup;
std::array<int,4> backupTools;
Options priorRules;
int priorModes[4]{};
string planMessage;
void transferPlan(bool receive){
    if(saveFile.empty())return;
    auto path=saveFile.parent_path()/"Arena.epc";
    planMessage="Übertragung fehlgeschlagen";
    if(receive){
        std::error_code ec;
        if(std::filesystem::file_size(path,ec)>1024||ec)return;
        std::ifstream in(path);Layout d;std::array<int,4> a;string tag;
        if(!(in>>tag)||tag!="EPC_ARENA_1")return;
        for(auto& b:d)if(!(in>>b.x>>b.y>>b.w))return;
        for(int& v:a)if(!(in>>v))return;
        if(!usable(d)||!toolsOK(a)||in>>tag)return;
        workshop=d;workshopTools=a;planMessage="Import geprüft   /   Enter zum Speichern";
    }else if(usable(workshop)){
        std::ofstream out(path);
        out<<"EPC_ARENA_1 ";
        for(auto b:workshop)out<<b.x<<" "<<b.y<<" "<<b.w<<" ";
        for(auto v:workshopTools)out<<v<<" ";
        out.close();if(out)planMessage="Arena.epc gespeichert   /   F öffnet Ordner";
    }
}
void openPage(int n);
int pending=0;
bool naming=false;
string draftName;
void stopName(){
    if(naming&&win)SDL_StopTextInput(win);
    naming=false;
}
void planKey(SDL_Keycode k){
    auto& q=plans[selectedPlan];
    if(naming){
        if(k==SDLK_BACKSPACE&&!draftName.empty()){
            size_t pos=draftName.size()-1;
            while(pos&&((draftName[pos]&0xc0)==0x80))--pos;
            draftName.erase(pos);
        }
        if(k==SDLK_ESCAPE)stopName();
        if(k==SDLK_RETURN&&!draftName.empty()&&validName(draftName)){
            auto old=q.name;q.name=draftName;stopName();
            auto temp=workshop;auto tools=workshopTools;workshop=backup;workshopTools=backupTools;saveBook();workshop=temp;workshopTools=tools;
            if(saveFailed)q.name=old;
        }
        return;
    }
    planMessage.clear();
    if(k==SDLK_B)workshopTools[0]=(workshopTools[0]+1)%13;
    if(k==SDLK_P)workshopTools[1]=(workshopTools[1]+1)%4;
    if(k==SDLK_G)workshopTools[2]=(workshopTools[2]+1)%4;
    if(k==SDLK_J)workshopTools[3]=(workshopTools[3]+1)%10;
    if(k==SDLK_X||k==SDLK_I)transferPlan(k==SDLK_I);
    if(k==SDLK_F&&!saveFile.empty())ShellExecuteW(nullptr,L"open",saveFile.parent_path().c_str(),nullptr,nullptr,SW_SHOW);
    if(k==SDLK_T&&usable(workshop)&&!online::inRoom()){
        priorRules=opt;std::copy_n(mode,4,priorModes);testBench=true;
        opt.stage=6;opt.rule=Classic;opt.hazards=true;cpuShow=false;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;page=0;begin();return;
    }
    if(k==SDLK_ESCAPE){if(pending)pending=0;else openPage(0);return;}
    if(k==SDLK_DELETE&&!q.name.empty()){pending=2;return;}
    if(k==SDLK_RETURN){
        if(!pending&&!q.name.empty()){pending=1;return;}
        auto previous=q;
        if(pending==2){
            q={};auto temp=workshop;auto tools=workshopTools;workshop=backup;workshopTools=backupTools;saveBook();workshop=temp;workshopTools=tools;
            if(saveFailed)q=previous;
            pending=0;return;
        }
        if(!usable(workshop)){pending=3;return;}
        if(q.name.empty())q.name="Bühne "+to_string(selectedPlan+1);
        q.platforms=workshop;q.tools=workshopTools;saveBook();
        if(saveFailed){q=previous;pending=0;return;}
        backup=workshop;backupTools=workshopTools;opt.stage=6;openPage(0);info("Bühne gespeichert und gewählt");return;
    }
    pending=0;
    if(k>=SDLK_1&&k<=SDLK_5)selectedPlan=int(k-SDLK_1);
    if(k==SDLK_L&&!q.name.empty()){workshop=q.platforms;workshopTools=q.tools;}
    if(k==SDLK_N&&!q.name.empty()){
        draftName.clear();naming=true;if(win)SDL_StartTextInput(win);
    }
}

void openPage(int n){
    if(page==2&&n!=2){workshop=backup;workshopTools=backupTools;}
    if(page!=2&&n==2){backup=workshop;backupTools=workshopTools;planMessage.clear();}
    stopName();pending=0;page=n;until=0;tone(385,570,.07f);
}
void adjust(int d){
    if(row==0)opt.rule=(opt.rule+RuleCount+d)%RuleCount;
    if(row==1&&opt.rule==Tour)opt.hardTour=!opt.hardTour;
    if(row==1&&opt.rule!=Tour)opt.stage=(opt.stage+arenaCount+d)%arenaCount;
    if(row==2)opt.lives=1+(opt.lives+4+d)%5;
    if(row==3)opt.seconds=30+(opt.seconds-30+180+d*30)%180;
    if(row==4){
        constexpr int levels[]={3,0,4,1,5,2,6};
        int pos=0;while(pos<6&&levels[pos]!=opt.difficulty)++pos;
        opt.difficulty=levels[(pos+7+d)%7];
    }
    if(row==5)opt.frequency=(opt.frequency+3+d)%3;
    if(row==6){
        int n=(opt.chaos?(opt.expanded?2:1):0);n=(n+d+3)%3;
        opt.chaos=n!=0;opt.expanded=n==2;opt.eventPick=-1;
    }
    if(row==7)opt.gravity=(opt.gravity+3+d)%3;
    if(row==8)opt.music=!opt.music;
    tone(292,460,.07f);
}
void editDeck(int dx,int dy,int dw){
    auto d=workshop[deck];
    d.w=clamp(d.w+dw,120.f,360.f);
    d.x=clamp(d.x+dx,120.f,1160.f-d.w);d.y=clamp(d.y+dy,205.f,462.f);
    for(int i=1;i<=3;i++)if(i!=deck){
        auto a=workshop[i];if(d.x<a.x+a.w+4&&d.x+d.w+4>a.x&&abs(d.y-a.y)<62)return;
    }
    workshop[deck]=d;
}
void pageKey(SDL_Keycode k){
    if(page==2){planKey(k);if(page!=2||k==SDLK_RETURN||k==SDLK_ESCAPE||naming)return;}
    if(k==SDLK_ESCAPE){openPage(0);return;}
    if(k==SDLK_RETURN){
        openPage(0);return;
    }
    if(page==1){
        if(k==SDLK_G)opt.hazards=!opt.hazards;
        if(k==SDLK_UP||k==SDLK_W)row=(row+8)%9;
        if(k==SDLK_DOWN||k==SDLK_S)row=(row+1)%9;
        if(k==SDLK_RIGHT||k==SDLK_D||k==SDLK_SPACE)adjust(1);
        if(k==SDLK_LEFT||k==SDLK_A)adjust(-1);
    }else if(page==2){
        if(k==SDLK_SPACE)deck=deck%3+1;
        if(k==SDLK_R)workshop=presets[0];
        editDeck((int(k==SDLK_RIGHT)-int(k==SDLK_LEFT))*15,
                 (int(k==SDLK_DOWN)-int(k==SDLK_UP))*15,(int(k==SDLK_E)-int(k==SDLK_Q))*20);
    }
}
void header(){
    box(0,0,1280,720,ink);
    for(int j=0;j<20;j++)stripe(-280+103*j,0,47,720,0x1c2039,260);
    for(int j=0;j<4;j++){
        stripe(32+j*307,25,292,54,j==page?gold:0x363956);
        label("F"+to_string(j?j+1:1)+"   "+titles[j],182+j*307,51,22,j==page?ink:milk,1);
    }
}
void optionsPage(){
    header();
    const string freq[]={"Aus","Normal","Häufig"},grav[]={"Mond","Normal","Schwer"};
    const string names[]={"Modus","Arena","Leben","Zeitlimit","Computer","Gegenstände","Ereignisse","Schwerkraft","Musik"};
    const string values[]={rules[opt.rule],opt.rule==Tour?(opt.hardTour?"1 Leben":"Standard"):stages[opt.stage],to_string(opt.lives),durationText(opt.seconds*60),
        difficultyName[opt.difficulty],freq[opt.frequency],opt.chaos?(opt.expanded?"Alle 30":"Klassisch"):"Aus",grav[opt.gravity],opt.music?"An":"Aus"};
    const string hints[]={"Wähle einen Modus mit den Pfeiltasten.",opt.rule==Tour?"Einsatz 5 gegen Stefan mit drei Leben oder als Ein-Leben-Challenge.":taglines[opt.stage],
        "Gilt im Einzel-, Team-, Boss- und Endloskampf.","Zeitvertrag, Portojagd und Express-Check nutzen die Uhr.",
        "Bestimmt Reaktion, Blocken und Stärke des Chefs.","Häufigkeit der zufälligen Lieferungen.",
        "Aktiviert Papierstau, Schichtwechsel und mehr.","Verändert Sprunghöhe und Falltempo.","Originale elektronische Schichtmusik."};
    for(int i=0;i<9;i++){
        float y=108+i*55;
        C c=row==i?ink:milk;
        stripe(39,y,529,48,row==i?gold:0x303451,6);
        label(names[i],168,y+23,20,c,1);
        label(values[i],417,y+23,23,c,1,0,212);
        label("<",293,y+22,23,c);label(">",545,y+22,23,c);
    }
    int id=opt.rule==Tour?1:opt.stage;
    auto d=layout(id);C c=accents[id];
    box(609,109,631,482,0x303451);
    box(616,116,617,278,skies[id]);
    for(int j=0;j<18;j++){
        float h=49+sin(j*3.6f)*44;
        box(616+34*j,394-h,32,h,ink,96);
    }
    oval(1100,198,62,62,c,64);oval(1100,198,45,45,c);
    label(opt.rule==Tour?"6 Einsätze":stages[id],829,153,30,milk,1);
    for(auto a:d){
        float x=648+a.x*.43f,y=121+a.y*.45f;
        box(x-3,y-3,a.w*.43f+6,18,ink);box(x,y,a.w*.43f,9,c);
    }
    actor(slot[0],770,361,.86f,1,0,0,0,false,true);
    if(opt.rule!=Targets)actor(opt.rule==Chief?3:slot[1],1067,361,opt.rule==Chief?1.32f:.86f,-1,0,0,0,false,true);
    label(rules[opt.rule],924,438,47,gold,0,0,590);
    label(goals[opt.rule],924,492,19,milk,1,0,582);
    string seats=solo(opt.rule)?"Solo   /   Platz 1":opt.rule==Chief?"1 bis 4 gemeinsam":opt.rule==Teams?"Team A   P1 + P3      Team B   P2 + P4":"2 bis 4 Plätze";
    stripe(695,523,447,45,ink);label(seats,925,545,18,c,1);
    label(hints[row],457,627,19,gold,1,0,810);label(opt.hazards?"G   Gefahren an":"G   Gefahren aus",1078,627,18,milk,1);
    label("↑ ↓   Regel        ← →   Ändern        TAB   Seiten        ENTER   Zum Schichtplan",640,678,21,milk,1);
}
void builder(){
    header();
    for(int i=0;i<27;i++)box(100+i*41,168,2,415,0x344263);
    for(int j=0;j<11;j++)box(100,168+j*41,1068,2,0x344263);
    for(int j=0;j<5;j++){
        float x=48+j*238;auto& q=plans[j];bool chosen=j==selectedPlan;
        box(x,92,230,65,chosen?gold:0x303451);
        label(to_string(j+1)+"  "+(q.name.empty()?"Frei":q.name),x+75,124,19,chosen?ink:milk,1,0,138);
        if(!q.name.empty())for(auto a:q.platforms)box(x+141+a.x*.068f,85+a.y*.115f,a.w*.068f,3,chosen?ink:pale);
    }
    for(int i=0;i<4;i++){
        auto a=workshop[i];C c=i==deck?gold:i?pale:0x6889aa;
        box(a.x-4,a.y-3,a.w+8,35,ink);box(a.x,a.y,a.w,26,c);
        label(i?to_string(i):"BASIS",a.x+a.w/2,a.y+12,17,ink,1);
        if(i==deck)actor(slot[0],a.x+a.w/2,a.y,.81f,1,0,0,0);
    }
    const string move[]={"fest","seitlich","auf und ab","Kreis"},trap[]={"keine","Wagen","Papier","Hitze"};
    label("B   "+stages[6+workshopTools[0]]+"      P   "+move[workshopTools[1]]+"      G   "+trap[workshopTools[2]]+"      J   Song "+to_string(workshopTools[3]+1)+"       T   Proberunde       X / I   Export / Import",640,586,17,pale,1,0,1190);
    label("Leertaste   Wählen       Pfeile   Verschieben       Q / E   Breite       R   Zurücksetzen",640,620,20,milk,1);
    label("1–5  Platz     L  Laden     N  Umbenennen     Entf  Löschen     Enter  Speichern und spielen",640,657,19,gold,1);
    string status=naming?"Neuer Name   "+draftName+"_    Enter bestätigen":pending==2?"Bühne löschen? Enter bestätigt, Esc bricht ab":
        pending==1?"Platz überschreiben? Enter bestätigt, Esc bricht ab":saveFailed?"Speichern fehlgeschlagen. Profil prüfen.":
        !usable(workshop)?"Plattformen zu weit auseinander oder überlappend":"Werkstatt   /   Plattform "+to_string(deck);
    label(planMessage.empty()?status:planMessage,640,693,18,milk,1);
}
void passport(){
    header();auto a=records;
    label("STEMPELPASS",640,138,55,gold);
    const string names[]={"Eingestempelt","Rausschmeißer","Chefbezwinger","Expresskraft","Schichtheld","Karrieresprung","Portokönig","Multitalent","Außendienst"};
    const string hints[]={"1 Runde beendet","10 K. o.","1 Chef besiegt","Alle 10 Ziele","5 in Dauerschicht","Karriere geschafft","8 Marken in einer Runde","11 Figuren","6 Arenen gespielt"};
    int scores[]={a.rounds,a.kos,a.chiefs,a.targetTime?1:0,a.wave,a.cups,a.stamps,std::popcount(unsigned(a.heroes)),std::popcount(unsigned(a.arenas))};
    int needs[]={1,10,1,1,5,1,8,11,6};
    for(int i=0;i<9;i++){
        float x=55+(i%3)*397,y=202+(i/3)*130;
        bool got=scores[i]>=needs[i];C c=got?gold:0x434a69;
        stripe(x,y,362,113,c);star(x+60,y+55,47,ink,11);
        label(got?"OK":to_string(scores[i]),x+60,y+55,23,got?gold:pale);
        label(names[i],x+226,y+36,26,got?ink:milk,1,0,244);
        label(hints[i],x+226,y+76,17,got?ink:pale,1);
    }
    label("Runden   "+to_string(a.rounds)+"      K. o.   "+to_string(a.kos)+"      Express   "+(a.targetTime?durationText(a.targetTime):"–")+"      Wellen   "+to_string(a.wave),640,629,23,gold,1);
    label(saveFailed?"Speicherort nicht verfügbar":"Leertaste / X   Mitarbeiterakten      •      Enter   Zurück",640,678,18,milk,1);
}
void extraClick(float x,float y,int button){
    if(y<90){openPage(clamp(int((x-26)/307),0,3));return;}
    if(page==1&&x<582&&y>=108&&y<603){row=int(y-108)/55;adjust(button==SDL_BUTTON_RIGHT||x<333?-1:1);}
    else if(page==2&&y>=92&&y<159&&x>=48&&x<1238){
        if(!naming)planKey(SDL_Keycode(SDLK_1+int((x-48)/238)));
    }else if(page==2&&y>=635&&y<678){
        if(x<350)pageKey(SDLK_L);
        else if(x<628)pageKey(SDLK_N);
        else if(x<820)pageKey(SDLK_DELETE);
        else pageKey(SDLK_RETURN);
    }else if(page==2&&y>=160&&y<600){
        for(int i=1;i<=3;i++){
            auto d=workshop[i];
            if(x>d.x&&x<d.x+d.w&&abs(y-d.y)<34){deck=i;return;}
        }
        editDeck(int(x-workshop[deck].x-workshop[deck].w/2),int(y-workshop[deck].y),0);
    }else if(y>630||page==3)pageKey(SDLK_RETURN);
}
namespace modi{bool result();}
void resultScreen(){
    if(modi::result())return;
    string title=winner<0?"GLEICHSTAND!":"P"+to_string(winner+1)+"  "+roles[p[winner].k].name+" GEWINNT!";
    if(rule==Teams&&winner>=0)title=team(winner)?"TEAM B GEWINNT!":"TEAM A GEWINNT!";
    if(rule==Targets)title=winner<0?"FRIST VERPASST!":"EXPRESS GELIEFERT!";
    if(rule==Chief)title=winner<0?"ÜBERSTUNDEN!":"CHEF AUSGESTEMPELT!";
    if(rule==Survival)title=to_string(run.count)+" KOLLEGEN GESCHAFFT!";
    if(run.passed&&chapter==5)title="KARRIERE GESCHAFFT!";
    if(winner>=0&&rule!=Teams&&rule!=Chief&&!(opt.rule==Tour&&chapter==3)){
        static int focusId=-1;
        static float at=0;
        if(focusId!=desk::sheet.id){focusId=desk::sheet.id;at=t;}
        float zoom=desk::sheet.decisive==winner&&!viewOptions.calm()?max(0.f,1-(t-at)*1.8f):0;
        if(zoom>0)star(640,181,140+70*zoom,milk,15,t*.4f);
        star(640,181,125,gold,12,t*.16f);
        personnel::pose(p[winner].k,640,265,1.61f+.26f*zoom,outfit(winner));
    }else {star(640,177,106,red,11,t*.15f);envelope(640,177,103);}
    poster(title,640,289,57,milk,-3);
    string line=winner>=0?wardrobe::lineFor(p[winner].k):"Morgen ist auch noch eine Schicht.";
    if(winner>=0&&(outfit(winner)&2))line=personnel::sayings[p[winner].k];
    if(rule==Chief)line=winner>=0?"Der Chef macht jetzt Pause.":"Urlaub abgelehnt!";
    if(rule==Targets)line=to_string(run.count)+" / 10 Briefe   •   "+durationText(frame);
    if(opt.rule==Tour&&chapter<5&&run.passed)line="Weiter zu Einsatz "+to_string(chapter+2)+"   /   "+orders[chapter+1];
    if(viewOptions.value[0]&&!radio::caption.empty()&&!solo(opt.rule)&&rule!=Teams&&
        (winner<0||!(outfit(winner)&2)))line=radio::caption;
    if(rule==Teams)line=winner<0?"Gleiche Bilanz.":"Gemeinsam ausgestempelt!";
    label(line,640,353,22,gold,1,0,1080);
    int n=0,j=0;for(auto& f:p)n+=f.mode!=0;
    for(int i=0;i<4;i++)if(p[i].mode){
        float x=640+(j++-(n-1)*.5f)*298;
        auto a=run.stats[i];stripe(x-141,391,272,128,ink);box(x-127,391,264,5,tags[i]);
        label("P"+to_string(i+1)+"  "+wardrobe::nameFor(p[i].k),x,420,23,tags[i],1,0,245);
        label(to_string(a.kos)+" K. o.   /   "+to_string(a.falls)+" Abstürze",x,455,17,milk,1);
        label(rule==Collect||rule==Clocked?to_string(a.points)+" Punkte":to_string(a.hits)+" Treffer",x,491,21,gold,1);
    }
    label("TAB / X     Schichtabrechnung",640,630,18,gold,1);
    int leaders=council::leaders();
    if(leaders){
        string names;
        for(int s=0;s<6;s++)if(leaders&(1<<s))names+=(names.empty()?"":" + ")+stages[s];
        label("Betriebsrat    "+names+(online::client()?"":"     F3 / Y   Übernehmen    •    Nächste Arena  "+stages[opt.stage]),640,698,18,gold,1,0,1180);
    }
    stripe(385,548,500,59,red);
    string action=run.passed&&chapter<5?"ENTER   Nächster Einsatz":"ENTER   Noch eine Runde";
    if(online::client())action="Der Host entscheidet";
    if(autoNext)action=string(run.passed?"Weiter":"Neuer Versuch")+" in "+to_string((autoNext+59)/60)+" s";
    label(action,640,577,26,milk,1);
    label(online::client()?"F5   Online-Raum":"R   Zeitlupe der letzten Sekunden       /       ESC   Schichtplan",640,658,21,milk,1);
}
