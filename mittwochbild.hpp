#pragma once
constexpr C mint=0x65efda;
const char* nav[][2]={
 {"Stadt & Dokumentation","City & documentary"},{"Mittwoch des Wahnsinns","Wednesday madness"},{"E-POST Bundesliga","E-POST League"},
 {"Transfermarkt & Stadion","Transfers & stadium"},{"KR Combat Laboratory","KR Combat Laboratory"},{"Zukunftsfonds","Investment fund"},
 {"KR Research Labs","KR Research Labs"},{"Weltmarkt","World market"},{"Jukebox & Büroklang","Jukebox & office audio"},{"Developer Control Center","Developer Control Center"}};
string navName(int i){return nav[i][language::english?1:0];}
void draw(){
    auto& s=account.season;
    bool en=language::english;
    box(0,0,1280,720,ink);
    for(int i=0;i<17;i++)stripe(i*93-280,0,40,720,0x1b2440,320);
    stripe(48,24,899,66,0x273b57);
    string title=view==Home?tx("Mittwoch • Die Firma lebt. Leider.","Wednesday • The company lives. Alas."):
        navName(view==Story7||view==Ending?1:view==League?2:view==Manager?3:8);
    label(title,490,56,36,gold,1,0,810);
    stripe(1040,24,197,66,red);label(tx("Esc   Zurück","Esc   Back"),1136,57,22,milk,1);
    auto pick=[](int x,int y,int w,int h,string text,bool hot){
        stripe(x,y,w,h,hot?gold:0x283953);label(text,x+w*.5f,y+h*.5f,20,hot?ink:milk,1,0,w-32);
    };
    string helpLine;
    if(view==Home){
        for(int i=0;i<10;i++){
            int y=114+48*i;
            pick(62,y,470,43,to_string(i+1)+"    "+navName(i),i==row);
        }
        box(565,114,657,476,0x182338);
        for(int i=0;i<18;i++){
            int h=34+int(scramble(37*i)%104);
            box(568+36*i,382-h,32,h,0x324766);
            for(int j=0;j<h/23;j++)box(577+36*i,390-h+20*j,9,7,j%2?mint:gold);
        }
        disc(919,249,88,88,0xffbb60);
        stripe(610,380,559,12,gold);
        actor(row*9,720,377,1.26f,1,0,0,0,false,true);
        actor(devId,899,377,1.6f,1,0,0,0);
        actor((row*11+5)%100,1070,377,1.26f,-1,0,0,0,false,true);
        label(navName(row),893,443,29,gold,1,0,610);
        const char* hints[][2]={
          {"100 Kollegen • 100 Orte • 1 Kaffeemaschine","100 people • 100 places • 1 coffee machine"},
          {"60 Kapitel • 12 Bosse • 3 Enden","60 chapters • 12 bosses • 3 endings"},
          {"Zwei Ligen • Pokal • Live-Konferenz","Two divisions • cup • live scores"},
          {"Dein Kader, deine Kasse, deine Fans","Your team, your budget, your fans"},
          {"Stile wählen und Treffer vermessen","Choose styles and analyse attacks"},
          {"Investieren, finanzieren, wachsen","Invest, finance and grow"},
          {"Experimente und Patente","Experiments and patents"},
          {"Sechs Rivalen und neue Aufträge","Six rivals and new contracts"},
          {"Eigener Soundtrack für jede Arena","Your soundtrack for each arena"},
          {"Experimente in einer Testkopie","Experiments in a test copy"}};
        label(hints[row][en],893,502,21,milk,1,0,600);
        label(tx("X   Firmenzeit im Kampf  ","X   Company time in matches  ")+(hub::campus::background?"ON":"OFF"),893,555,18,mint,1);
        helpLine=tx("↑ ↓  Wählen     Enter  Öffnen     F6  KI in Liga und Kampagne","↑ ↓  Select     Enter  Open     F6  CPU league and campaign");
    }else if(view==Story7){
        int n=account.chapter;auto& act=acts[n/5];int left=hero==act.id?(hero+1)%100:hero;
        label(tx("Kapitel  ","Chapter  ")+to_string(n+1)+" / 60     •     "+stages[venueId(n)],640,137,24,mint,1);
        for(int i=0;i<60;i++)box(70+19*i,169,16,6,i<n?mint:i==n?gold:0x405178);
        label(tx(act.story,act.english),640,219,23,milk,1,0,1130);
        actor(left,300,428,1.65f,1,0,0,0,false,true);
        actor(act.id,980,428,1.65f,-1,0,.4f,0);
        poster("VS",640,344,62,gold);
        label(roles[left].name,300,466,23,milk,1,0,458);
        label(tx(act.name,act.en),980,466,23,milk,1,0,492);
        label(objective(n),640,515,23,gold,1,0,1100);
        label(tx("X   Gerät ","X   Device ")+to_string(device)+"     /     Q E   "+(choice?tx("Boss • 30 Energie","Boss • 30 energy"):tx("Boss • 40 Schutzschritte","Boss • 40 shield ticks")),640,563,20,mint,1);
        helpLine=tx("← →  Figur     Enter  Spielen     F6  KI     Q E  Weg","← →  Fighter     Enter  Play     F6  CPU     Q E  Path");
    }else if(view==Ending){
        const char* de[]={"","Betriebsrat übernimmt. Das Wochenende beginnt am Mittwoch.","Kompromiss! Die Excel-Zelle erhält ein eigenes Büro.","Der Algorithmus regiert. Ralf zieht den Stecker."};
        const char* eng[]={"","Council takeover. Weekends start on Wednesday.","Compromise! The spreadsheet cell gets an office.","The algorithm rules. Ralf pulls the plug."};
        actor(devId,640,390,2,1,0,0,0,false,true);
        label((en?eng:de)[account.ending],640,476,28,gold,1,0,1120);
        helpLine=tx("X   Kampagne erneut spielen","X   Replay campaign");
    }else if(view==League&&league::live){
        for(int j=0;j<6;j++){
            auto [a,b]=s.fixture(j);
            pick(123,124+j*70,1034,60,string(league::clubs[a])+"     "+to_string(league::goals[j][0])+" : "+to_string(league::goals[j][1])+"     "+league::clubs[b],j==league::focus);
        }
        label(tx("Sechs Live-Partien • 2×   ","Six games • 2×   ")+to_string(league::clock/60)+" / 15 s    •    "+(league::follow?"AUTO":"MANUAL"),640,578,23,mint,1);
        helpLine=tx("← →  Begegnung    Enter  Automatischer Wechsel    Esc  Abbruch","← →  Match    Enter  Auto switch    Esc  Cancel");
    }else if(view==League){
        auto [a,b]=s.fixture();string event=s.sport?modi::sportNames[s.sport-1]:tx("Zeitkampf","Timed fight");
        label(tx("Saison ","Season ")+to_string(s.year)+"   /   "+to_string(s.game+1)+" / 37   •   "+event,640,128,24,mint,1);
        label(string(league::clubs[a])+"     vs     "+league::clubs[b],640,179,30,gold,1);
        for(int div:{0,1}){
            int x=65+585*div;auto ids=s.table(div);
            label(tx("Liga ","Division ")+to_string(div+1)+"     /     "+tx("Siege • Remis • Punkte","Wins • Draws • Points"),x+273,231,20,milk,1);
            for(int i=0;i<6;i++){
                int id=ids[i];auto& c=s.team[id];
                pick(x,258+i*45,552,39,to_string(i+1)+"    "+league::clubs[id]+"     "+to_string(c.wins)+"    "+to_string(c.draws)+"    "+to_string(c.points),id==a||id==b);
            }
        }
        label(tx("X  Konferenz am Spieltagbeginn     Leertaste  KI-Saison","X  Conference at start of matchday     Space  CPU season"),640,565,20,milk,1);
        helpLine=tx("← →  Sport     Enter  Spielen     F6  Zuschauen","← →  Sport     Enter  Play     F6  Watch");
    }else if(view==Manager){
        for(int i=0;i<12;i++)pick(60,108+40*i,409,36,league::clubs[i],i==row);
        auto& c=s.team[row];actor(c.captain,740,290,1.25,1,0,0,0);actor(c.sub,1045,290,1.25,-1,0,0,0);
        label(roles[c.captain].name+"   /   "+roles[c.sub].name,887,323,22,milk,1,0,685);
        label(tx("Einsätze ","Contract ")+to_string(c.contract)+tx("   •   Verletzt ","   •   Injury ")+to_string(c.injury)+"   •   "+to_string(c.cash)+" €",887,369,21,gold,1);
        label(tx("Stadion ","Stadium ")+to_string(c.stadium)+"   •   Fans "+to_string(c.fans)+"   •   Sponsor "+to_string(c.sponsor),887,415,21,milk,1);
        string choices[]={tx("Transfer 12 €","Transfer €12"),tx("Vertrag 9 €","Contract €9"),tx("Stadion ","Stadium ")+to_string(20+c.stadium*3)+" €","Sponsor",tx("Fanclub 6 €","Fan club €6")};
        pick(570,450,620,53,choices[slotId],true);
        label("Q / E    "+roles[choice].name,887,557,22,mint,1);
        helpLine=tx("↑ ↓  Verein    ← →  Aktion    Q E  Markt    Enter  Bestätigen","↑ ↓  Club    ← →  Action    Q E  Market    Enter  Confirm");
    }else{
        for(int i=0;i<9;i++){
            int j=(row+i+arenaCount-4)%arenaCount;
            pick(83,111+i*50,1114,45,to_string(j+1)+"    "+stages[j]+"     /     "+(account.music[j]?hub::songs[account.music[j]-1]:"Auto"),i==4);
        }
        label(string("X   ")+tx("Büroklang ","Office sounds ")+(account.ambience?"ON":"OFF")+"      F6   "+tx("Dynamik ","Dynamic ")+(account.smart?"ON":"OFF"),640,588,21,mint,1);
        helpLine=tx("↑ ↓  Arena    ← →  Titel     Q E  ±10    Enter  Auto","↑ ↓  Arena    ← →  Song    Q E  ±10    Enter  Auto");
    }
    label(notice.empty()?helpLine:notice,640,618,19,gold,1,0,1170);
    const char* keys[]={"↑","↓","←","→","Q","E","X","F6","Enter"};
    for(int i=0;i<9;i++)pick(52+131*i,647,124,48,keys[i],i==8);
}
bool click(float x,float y,int button){
    if(finder::shown)return false;
    if(portal::visible&&!portal::device&&x>=981&&x<1240&&y>=628&&y<660){open();return true;}
    if(panel!=pageID)return false;
    if(button==SDL_BUTTON_RIGHT||(y<100&&x>1010))return key(SDLK_ESCAPE);
    if(y>=647&&x>=52&&x<1231){
        SDL_Keycode keys[]={SDLK_UP,SDLK_DOWN,SDLK_LEFT,SDLK_RIGHT,SDLK_Q,SDLK_E,SDLK_X,SDLK_F6,SDLK_RETURN};
        return key(keys[int(x-52)/131]);
    }
    if(view==Home&&x>=52&&x<550&&y>=114&&y<594){row=int(y-114)/48;return key(SDLK_RETURN);}
    if(view==Manager&&x<470&&y>=108&&y<588)row=int(y-108)/40;
    if(view==Radio&&y>=111&&y<561)row=(row+arenaCount+int(y-111)/50-4)%arenaCount;
    if(view==League&&league::live&&y>=124&&y<544)league::focus=int(y-124)/70;
    return true;
}
void overlay(){
    if(returnTo!=pageID||scene!=Round)return;
    string s=view==Story7?objective(account.chapter):account.season.sport?modi::sportNames[account.season.sport-1]:tx("Liga • Zeitkampf","League • timed fight");
    box(315,80,650,32,ink,222);label(s,640,96,18,gold,1,0,626);flush();
}
