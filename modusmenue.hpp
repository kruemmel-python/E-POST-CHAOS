#pragma once
namespace modi {
bool visible=false,againFlag=false,adjusting=false;
bool resetting=false,revealed=false,chart=false,endingShelf=false;
int focus=0,localSeat=-1,treePage=0,chartHalf=0,cupSize=8;
SandboxOptions draft;
Bracket tree;
Options beforeLab;
string failure;
float beganAt=0;
#include "modusplan.hpp"
#include "modusplan140.hpp"
#include "modusplan150.hpp"
void narrate(){
    if(!visible||opt.rule!=Story)return;
    if(sixthStory){setStoryText(tuesdayBook[resetting?0:min(file().timeline().chapter,59)].line);return;}
    if(fifthStory){setStoryText(mondayBook[resetting?0:min(file().fifth.chapter,39)].line);return;}
    if(fourthStory){
        int id=resetting?0:min(file().fourth.chapter,29);
        setStoryText(nightBook[id].script+(id?"":" "+systemNotice));return;
    }
    if(!thirdStory)return;
    auto& ep=returns[resetting?0:min(file().third.chapter,24)];
    setStoryText(ep.opening+" "+ep.voice);
}
void switchBook(){
    readSeason();int index=sixthStory?0:fifthStory?5:fourthStory?4:thirdStory?3:secondStory?2:1;
    sixthStory=index==5;fifthStory=index==4;fourthStory=index==3;thirdStory=index==2;secondStory=index==1;
    endingShelf=resetting=false;focus=0;beganAt=t;
    info((sixthStory?"VI    ":fifthStory?"V    ":fourthStory?"IV   ":thirdStory?"III   ":secondStory?"II   ":"I   ")+bookTitle());narrate();
    tone(340,710,.115f);
}
void restore(){
    if(!adjusting)return;
    adjusting=false;
    opt.frequency=beforeLab.frequency;opt.gravity=beforeLab.gravity;
    opt.chaos=beforeLab.chaos;opt.expanded=beforeLab.expanded;opt.eventPick=beforeLab.eventPick;
}
void activateLab(){
    beforeLab=opt;adjusting=true;
    opt.frequency=lab.frequency;opt.gravity=lab.gravity;opt.chaos=lab.event>0;opt.expanded=true;
    opt.eventPick=max(-1,lab.event-2);
}
int nextLocal(int current){
    for(int i=current+1;i<4;i++)if(mode[i]&&mode[i]!=3&&mode[i]!=8)return i;
    return -1;
}
bool pendingPerk(){return earned(file())<file().wave-1;}
void refreshTree(){
    if(!resetting&&file().cup.size)tree=file().cup;
    else seedCup(tree,cupSize);
    treePage=min(tree.played/8,(tree.size-2)/8);
}
bool prepare(bool again,bool automatic){
    if(prepared){prepared=false;return false;}
    restore();visible=endingShelf=false;
    if(opt.rule<Cup)return false;
    bool humans=std::any_of(mode,mode+4,[](int m){return m!=0&&m!=3;});
    if(!again){
        preview=cpuShow||automatic||!humans;
        if(preview)demo={};
    }
    leader=secret=-1;decision=0;
    if(opt.rule==Story&&(launchDay||(again&&run.shift.day))){launchDay=true;return false;}
    if(preview){
        if(opt.rule==Story&&sixthStory){
            if(demo.timeline().chapter==60&&again)demo.timeline()={};
            decision=(demo.timeline().chapter+demo.timeline().chapter/10)%2;
        }
        if(opt.rule==Story&&fifthStory){
            if(demo.fifth.chapter==40&&again)demo.fifth={};
            decision=(demo.fifth.chapter+demo.fifth.chapter/8)%2;
        }
        if(opt.rule==Story&&fourthStory){
            if(demo.fourth.chapter==30&&again)demo.fourth={};
            decision=(demo.fourth.chapter+demo.fourth.chapter/7)%2;
        }
        if(opt.rule==Story&&thirdStory&&demo.third.chapter==25&&again)demo.third={};
        if(opt.rule==Story&&thirdStory)decision=(demo.third.chapter+demo.third.chapter/3)%2;
        if(opt.rule==Story&&secondStory&&demo.second.chapter==15&&again)demo.second={};
        if(opt.rule==Marathon&&owesPerk(demo.deep))roomPerk=(demo.deep.room-2)%4;
        if(opt.rule==CompanyWar)mapTarget=-1;
        if(opt.rule==Cup&&(!demo.cup.size||demo.cup.complete()))seedCup(demo.cup,cupSize);
        if(opt.rule==Night&&pendingPerk())demo.medals[(demo.wave-2)%5]++;
        if(opt.rule==Story&&demo.mission==10&&again&&run.shift.mission==10&&run.passed)demo.mission=demo.signatures=0;
        if(opt.rule==Sandbox)activateLab();
        return false;
    }
    if(opt.rule==Precision)readSeason();
    if(opt.rule!=Story&&opt.rule!=Cup&&opt.rule!=Night&&!hiddenRole(opt.rule)&&opt.rule!=Sandbox&&opt.rule!=DeskGames&&opt.rule!=Chair&&!asymmetry(opt.rule)&&!planning(opt.rule))return false;
    readSeason();
    beganAt=t;againFlag=again;revealed=resetting=chart=false;failure.clear();
    focus=0;localSeat=nextLocal(-1);
    vehicleSeat=0;
    if(opt.rule==CompanyWar)mapFocus(file().map.target,1);
    if(hiddenRole(opt.rule)){
        vector<int> candidates;
        for(int i=0;i<4;i++)if(mode[i])candidates.push_back(i);
        for(int i=0;i<4&&candidates.size()<3;i++)if(!mode[i])candidates.push_back(i);
        secret=candidates[scramble(unsigned(SDL_GetTicks())^roundKey)%candidates.size()];
        if(localSeat<0)return false;
    }
    if(opt.rule==DeskGames)focus=clamp(sportPick+1,0,12);
    if(opt.rule==Sandbox)draft=lab;
    if(opt.rule==Cup){
        if(file().cup.size)cupSize=file().cup.size;
        refreshTree();
    }
    visible=true;narrate();
    return true;
}
void workdayStart(bool automatic){
    opt.rule=Story;launchDay=true;
    startMatch(false,automatic);
    launchDay=false;
}
void enter(){
    if(hiddenRole(opt.rule)&&localSeat>=0){
        if(!revealed){revealed=true;return;}
        revealed=false;localSeat=nextLocal(localSeat);if(localSeat>=0)return;
    }
    for(int m:mode)if(m>=4&&m<=7&&!pads[m-4]){failure="Gamepad fehlt. Mit ESC zurück zur Belegung.";return;}
    auto& s=file();
    if(opt.rule==Cup){
        if(tree.complete()){resetting=true;refreshTree();return;}
        s.cup=tree;s.dirty=true;
    }
    if(opt.rule==Night){
        if(resetting){s.wave=1;std::fill_n(s.medals,5,0);s.dirty=true;}
        if(pendingPerk()){s.medals[focus]++;s.dirty=true;}
    }
    if(opt.rule==CompanyWar){
        if(resetting||captured(s.map)){s.map=Board{};s.dirty=true;}
        mapTarget=focus;
    }
    if(opt.rule==Marathon){
        if(resetting){int best=s.deep.best;s.deep=DeepShift{};s.deep.best=best;s.dirty=true;}
        roomPerk=focus;
    }
    if(opt.rule==Story){
        if(sixthStory){
            if(resetting){s.timeline()={};s.dirty=true;}
        }else if(fifthStory){
            if(resetting){s.fifth={};s.dirty=true;}
        }else if(fourthStory){
            if(resetting){s.fourth={};s.dirty=true;}
        }else if(thirdStory){
            if(resetting){s.third={};s.dirty=true;}
        }else if(secondStory){
            if(resetting){
                int best=s.second.precision;
                s.second={};s.second.precision=best;s.dirty=true;
            }
        }else if(resetting){s.mission=s.signatures=0;s.dirty=true;}
        int book=sixthStory?5:fifthStory?4:fourthStory?3:thirdStory?2:int(secondStory);
        if(s.lastStory!=book){s.lastStory=book;s.dirty=true;}
        decision=focus;
    }
    if(opt.rule==DeskGames)sportPick=focus-1;
    if(opt.rule==Sandbox){lab=draft;activateLab();}
    if((opt.rule==Chair||asymmetry(opt.rule)))leader=focus-1;
    flushSeason();
    visible=false;prepared=true;
    startMatch(againFlag);
    prepared=false;
}
bool resettable(){
    return (opt.rule==CompanyWar&&file().map.rounds)||(opt.rule==Marathon&&file().deep.room>1)||(opt.rule==Story&&(sixthStory?file().timeline().chapter:fifthStory?file().fifth.chapter:fourthStory?file().fourth.chapter:thirdStory?file().third.chapter:secondStory?file().second.chapter:file().mission))||(opt.rule==Cup&&file().cup.size)||(opt.rule==Night&&file().wave>1);
}
void adjustLab(int n,int dir){
    int* entries[]={&draft.scale,&draft.tempo,&draft.damage,&draft.gravity,&draft.frequency,&draft.event};
    if(n<6){int& item=*entries[n],range=n==5?int(std::size(events))+2:3;item=(item+range+dir)%range;}
    if(n==6)draft.infinite=!draft.infinite;
    if(n==7)draft.finals=!draft.finals;
}
void key(SDL_Keycode k){
    if(!endingShelf&&opt.rule==Story&&sixthStory&&k==SDLK_T&&!online::client()){
        auto& s=file();
        if(!s.forked){s.fork=s.sixth;s.forked=true;}
        s.branch=!s.branch;s.dirty=true;s.lastStory=5;resetting=false;
        flushSeason();narrate();return;
    }
    if(opt.rule==Story&&(thirdStory||fourthStory||fifthStory||sixthStory)&&k==SDLK_F){
        endingShelf=!endingShelf;tone(465,739,.08f);return;
    }
    if(endingShelf&&(k==SDLK_RETURN||k==SDLK_ESCAPE)){endingShelf=false;return;}
    if(endingShelf&&k!=SDLK_F6&&k!=SDLK_TAB&&k!=SDLK_B)return;
    if(k==SDLK_ESCAPE){
        visible=false;resetting=prepared=false;secret=-1;
        if(scene==Result)scene=Lobby;
        return;
    }
    if(opt.rule==Story&&(k==SDLK_TAB||k==SDLK_B||k==SDLK_F1||k==SDLK_F3)){switchBook();return;}
    if(k==SDLK_F6&&!online::client()){
        if(opt.rule==DeskGames)sportPick=focus-1;
        visible=false;startMatch(false,true);return;
    }
    if(k==SDLK_RETURN){enter();return;}
    if(opt.rule==Cup&&k==SDLK_TAB){
        chart=!chart;
        if(chart&&tree.size==64){
            int remaining=tree.played,round=32;
            while(round>1&&remaining>=round){remaining-=round;round/=2;}
            chartHalf=remaining>=round/2&&round>1;
        }
        return;
    }
    if((k==SDLK_N||k==SDLK_SPACE)&&resettable()){
        resetting=!resetting;focus=0;narrate();
        if(opt.rule==CompanyWar)mapFocus(0,1);
        if(opt.rule==Cup)refreshTree();
        return;
    }
    int d=k==SDLK_LEFT||k==SDLK_UP?-1:k==SDLK_RIGHT||k==SDLK_DOWN?1:0;
    if(!d)return;
    bool vertical=k==SDLK_UP||k==SDLK_DOWN;
    if(opt.rule==Story)focus=1-focus;
    if(opt.rule==DeskGames)focus=(focus+d+13)%13;
    if(opt.rule==Marathon&&owesPerk(file().deep))focus=(focus+d+4)%4;
    if(opt.rule==CompanyWar)mapFocus(focus+(vertical?3*d:d),d);
    if(garage(opt.rule)){
        if(vertical)vehicleSeat=(vehicleSeat+d+4)%4;
        else vehicle[vehicleSeat]=(vehicle[vehicleSeat]+d+3)%3;
    }
    if(opt.rule==Night&&pendingPerk()&&!resetting)focus=(focus+d+5)%5;
    if((opt.rule==Chair||asymmetry(opt.rule))){
        do{focus=(focus+d+5)%5;}while(focus&&!mode[focus-1]);
    }
    if(opt.rule==Sandbox){
        if(vertical)focus=(focus+8+d)%8;
        else adjustLab(focus,d);
    }
    if(opt.rule==Cup){
        if(vertical&&chart&&tree.size==64)chartHalf^=1;
        else if(vertical){int pages=(tree.size+6)/8;treePage=(treePage+d+pages)%pages;}
        else if(resetting||!file().cup.size){
            cupSize=d>0?(cupSize==64?4:cupSize*2):(cupSize==4?64:cupSize/2);
            refreshTree();
        }
    }
    tone(370,490,.04f,.05f);
}
void click(float x,float y){
    if(opt.rule==Story&&(thirdStory||fourthStory||fifthStory||sixthStory)&&((x>=709&&x<=935&&y>15&&y<93)||(endingShelf&&y>=616))){key(SDLK_F);return;}
    if(endingShelf)return;
    if(opt.rule==Story&&sixthStory&&y>=577&&y<616){key(SDLK_T);return;}
    if(opt.rule==DeskGames&&y>=114&&y<545&&x>=110&&x<1170){
        if(y<168)focus=0;else focus=1+int((y-168)/63)+6*(x>=640);
        return;
    }
    if(y>=616){
        if(x<311)key(SDLK_ESCAPE);
        else if(x<687)key(SDLK_N);
        else key(SDLK_RETURN);
        return;
    }
    if(opt.rule==CompanyWar&&x>=441&&x<1184&&y>=160&&y<538){
        int id=clamp(int((y-153)/132),0,2)*3+clamp(int((x-438)/249),0,2);
        mapFocus(id,1);return;
    }
    if(garage(opt.rule)&&x>=107&&x<=1168&&y>=203&&y<530){
        vehicleSeat=clamp(int(x-97)/272,0,3);
        key(x<232+vehicleSeat*272?SDLK_LEFT:SDLK_RIGHT);return;
    }
    if(opt.rule==Marathon&&y>=235&&y<487&&x>=98&&x<1183)focus=clamp(int(x-98)/272,0,3);
    if(opt.rule==Story&&y<105){switchBook();return;}
    if(opt.rule==Story&&y>=443&&y<579)focus=x>=640;
    if(opt.rule==Night&&y>=248&&y<523&&pendingPerk()&&!resetting)focus=clamp(int(x-70)/230,0,4);
    if((opt.rule==Chair||asymmetry(opt.rule))&&y>=248&&y<523){int n=clamp(int(x-70)/230,0,4);if(!n||mode[n-1])focus=n;}
    if(opt.rule==Sandbox&&y>=149&&y<149+8*51){
        focus=int(y-149)/51;adjustLab(focus,x<761?-1:1);
    }
    if(opt.rule==Cup&&chart&&tree.size==64&&x>=447&&x<833&&y>430&&y<550){key(SDLK_DOWN);return;}
    if(opt.rule==Cup&&((y>551&&y<610)||(!chart&&x>=183&&x<=363&&y>314&&y<392))){key(SDLK_TAB);return;}
    if(opt.rule==Cup&&!chart&&x>=97&&x<=438){
        if(y>=202&&y<316)key(x<276?SDLK_LEFT:SDLK_RIGHT);
        if(y>=469&&y<540)key(x<276?SDLK_UP:SDLK_DOWN);
    }
}
void update(){
    if(visible&&(online::client()||scene==Round||opt.rule<Cup)){visible=false;prepared=false;}
    if(scene==Lobby)restore();
    static Uint64 retry=0;
    Uint64 now=SDL_GetTicks();
    if(career.dirty&&(!writeError||now>=retry)){flushSeason();retry=now+3000;}
    static int last=-1;
    static Uint64 untilNext=0;
    if(scene!=Result||online::client()||visible||personnel::detail==desk::sheet.id||playback>=0)return;
    if(!preview||!onlyBots()||(rule!=Story&&rule!=Cup&&rule!=Night&&rule!=Marathon&&rule!=CompanyWar))return;
    if(rule==CompanyWar&&captured(demo.map))return;
    if(rule==Story&&(run.shift.day||(run.shift.mission==(tuesday()?59:monday()?39:nightProject()?29:rebellion()?24:blackout()?14:10)&&run.passed)))return;
    if(rule==Cup&&demo.cup.complete())return;
    if(last!=desk::sheet.id){last=desk::sheet.id;untilNext=now+4100;}
    if(now>=untilNext){untilNext=now+4100;startMatch(true);}
}
#include "modifilm.hpp"
void storyPage(){
    auto& s=file();
    int id=resetting?0:s.mission;
    constexpr const char* log[]={
        "15:56 Uhr. Der Pausenraum verriegelt sich. Das Display flackert.",
        "Die Kuvertierer drucken Kündigungen. Sogar für die Kaffeemaschine.",
        "Der Drucker hat die Tür verschluckt. Und den Schlüssel gleich mit.",
        "Der Server begrüßt uns mit 147 ungelesenen Abmahnungen.",
        "Auf der Rampe steht die letzte Palette mit den Sicherungskopien.",
        "Die Personalabteilung verlangt drei Durchschläge in zweifacher Ausführung.",
        "Ein Automat hat sämtliche Bohnen beschlagnahmt. Die Kantine bebt.",
        "Im Sitzungssaal springt ein leerer Chefsessel von selbst an.",
        "Nur noch acht Sicherheitsschalter bis zum Hauptrechner.",
        "P.O.S.T. bietet euch ewige Beschäftigung an. Pausen sind ausverkauft.",
        "Auf dem Heimweg hört ihr zwei Mausklicks aus dem TATARUS-Labor."
    };
    constexpr const char* replies[]={
        "P.O.S.T.   »Die letzte Tasse ist leer. Feierabend wurde deaktiviert.«",
        "»Wer hat die Maschinen eigentlich in den Betriebsrat gewählt?«",
        "»Wartet auf den Papiereinzug und haut dann auf das Ausgabefach!«",
        "»Feierabend.exe wurde nicht gefunden. Bitte manuell freischalten.«",
        "»Drei Lieferungen! Diesmal hat die Post wirklich keine Zeit.«",
        "»Wer nicht blockt, wird vom Dienst freigestellt. Unbezahlt!«",
        "»Raus aus dem Dampf! Der hat den Kaffee viel zu heiß aufgebrüht.«",
        "»Wenn er den Stempel hebt, ist es höchste Zeit zu springen.«",
        "»Ich hab die Tür. Ihr kümmert euch um die leuchtenden Umschläge!«",
        "»Der Rechner kopiert unsere Angriffe und verschiebt sogar den Boden!«",
        "Ralf   »Eine Runde noch. Dann ist aber wirklich Schluss.«"
    };
    for(int j=0;j<=10;j++){
        float x=150+j*98;
        if(j)line(x-80,149,x-16,149,3,j<=id?gold:pale);
        disc(x,149,17,17,j==id?gold:j<id?0x55e6c6:0x435877);
        if(j==10)star(x,149,11,j<=id?ink:milk,5);else label(to_string(j+1),x,149,16,j<=id?ink:milk);
    }
    stripe(88,194,1097,219,0x263855,18);
    box(104,199,228,208,0x192844);
    star(218,289,90,0x334863,13,t*.18f);
    if(encounters[id])machineSprite(encounters[id],218,282);
    else actor(slot[max(0,nextLocal(-1))],215,368,1.52f,1,0,0,0);
    stripe(108,375,213,28,gold);label(stages[rooms[id]],220,389,17,ink,1,0,200);
    label(chapters[id],752,233,35,gold,0,0,787);
    label(log[id],752,284,21,milk,1,0,807);
    label(replies[id],752,321,21,pale,1,0,798);
    label(storyGoal(id),752,374,21,0x72f4d0,1,0,785);
    for(int j=0;j<2;j++){
        float x=358+560*j;
        stripe(x-260,447,508,118,j==focus?gold:0x374766,16);
        C c=j==focus?ink:milk;
        label(j?"Allein vorpreschen":"Gemeinsam unterschreiben",x,483,25,c);
        string hint=j?(encounters[id]?"+3 Schaden pro Treffer":"Schnellere Schalter und Lieferungen"):"Zwei Sekunden Schutz für alle";
        label(hint,x,529,18,c,1,0,457);
    }
}
void cards(){
    bool night=opt.rule==Night;
    bool pick=!night||(pendingPerk()&&!resetting);
    string head=night?"Welle "+to_string(resetting?1:file().wave)+(pick?"    /    Verstärkung wählen":"    /    Euer Team"):opt.rule==Hide?"Wer sucht die Kollegen?":opt.rule==Trainee?"Wer spielt den letzten Azubi?":opt.rule==Council?"Wer spielt gegen den Betriebsrat?":"Wer sitzt auf dem Chefsessel?";
    label(head,640,186,34,milk);
    constexpr const char* effects[]={"Kürzere Abklingzeit","Extra-Sprung","+2 Schaden","−7 Stress","+0,42 s Schutz"};
    for(int j=0;j<5;j++){
        float x=181+230*j;
        bool selected=focus==j&&pick;
        stripe(x-104,254,199,259,selected?gold:0x364866);
        C c=selected?ink:milk;
        if(night){
            disc(x,343,53,53,ink,3);tool(j==0?4:j==1?3:j==2?7:j==3?0:1,x,349,0);
            label(perks[j],x,426,22,c,0,0,177);
            label(effects[j],x,455,16,c,1,0,170);
            label("Stufe "+to_string(resetting?0:file().medals[j]),x,488,16,c,1);
        }else if(!j||mode[j-1]){
            if(j)actor(slot[j-1],x,394,1.18f,1,0,0,0);
            else label("?",x,341,87,c);
            label(j?"P"+to_string(j):"Losentscheid",x,441,24,c);
            if(j)label(wardrobe::nameFor(slot[j-1]),x,478,18,c,1,0,168);
        }else label("Aus",x,385,22,pale);
    }
    label(night?"Kaffee und Schild wirken alle 5,3 Sekunden. In jeder fünften Welle wartet ein Boss.":opt.rule==Hide?"Sieben Sekunden Vorsprung für die Versteckten. Schlag durchsucht einen Gegenstand.":opt.rule==Trainee?"Alle gegen einen. Der Azubi beginnt schwach und wächst mit jedem vierten Treffer.":opt.rule==Council?"Block und Spezial bei 100 Prozent. Der Chef kürzt Pausen, der Betriebsrat streikt.":opt.rule==Executive?"Eine starke Führungskraft gegen das gesamte Team. Wer zuletzt steht, gewinnt.":"Der Chef ist stärker und schneller. Jede volle Sekunde zählt als Punkt.",640,548,19,pale,1);
}
void roleCard(){
    string title="P"+to_string(localSeat+1)+"    /    "+wardrobe::nameFor(slot[localSeat]);
    label(title,640,181,31,milk);
    stripe(202,244,869,280,0x304364,20);
    C color=!revealed?gold:localSeat==secret?red:0x73ffd3;
    actor(slot[localSeat],378,468,1.75f,1,0,0,0);
    if(opt.rule==SpyCouncil&&revealed){
        label(localSeat==secret?"Du bist der Maulwurf!":"Du schützt das Archiv!",763,308,34,color);
        label(localSeat==secret?"Zerstöre vier Akten oder spiele auf Zeit.":"Sichert gemeinsam acht Akten.",763,377,20,milk,1,0,554);
        label("Benutze Angriff an der markierten Akte.",763,424,19,pale,1,0,553);
        return;
    }
    if(opt.rule==Undercover&&revealed){
        label(localSeat==secret?"Du bist der Maulwurf!":"Du bist im Team!",763,308,34,color);
        label(localSeat==secret?"Block + Spezial beschädigt eine Station.":"Block + Schlag sortiert und repariert.",763,377,20,milk,1,0,554);
        label(localSeat==secret?"Vier Störungen vor 15 Sortierungen schaffen.":"Block + Ladeschlag meldet den nächsten Verdächtigen.",763,424,19,pale,1,0,553);
        label("Reparaturen und Zeugen hinterlassen Spuren. Ein Fehlalarm kostet zwei Sortierungen.",640,554,19,pale,1);
        return;
    }
    label(!revealed?"Nur du darfst schauen!":localSeat==secret?"Du sabotierst!":"Du gehörst zum Team!",763,308,34,color);
    label(!revealed?"Alle anderen drehen sich kurz um.":localSeat==secret?"Triff vier Schalter oder lass die Zeit ablaufen.":"Aktiviert acht Schalter. Beobachtet die anderen.",763,377,20,milk,1,0,554);
    label(!revealed?"Danach Karte mit ENTER verdecken.":localSeat==secret?"Lass dich nach dem Schlag nicht erwischen!":"Block + Ladeschlag meldet die nächste Person.",763,424,19,pale,1,0,553);
    label("Falsche Verdächtigung kostet einen Schalter.",640,554,19,pale,1);
}
string entrantName(int id){
    string who=tree.desk[id]<0?"KI":"P"+to_string(tree.desk[id]+1);
    return to_string(id+1)+". "+wardrobe::nameFor(tree.role[id])+"   "+who;
}
void cupChart(){
    // Two mirrored halves meet in the centre. Each node uses the same index
    // as Bracket::field, so the tree also works before any duel has been played.
    bool split=tree.size==64;
    int n=split?32:tree.size;
    float step=481.f/(std::bit_width(unsigned(n))-2);
    float width=min(118.f,step-18.f);
    for(int half=0;half<2;half++){
        int offset=0;
        float dir=half?-1.f:1.f;
        for(int count=n,level=0;count>=2;count/=2,level++){
            int rows=count/2;
            float x=640+dir*(level*step-562);
            float dy=402.f/rows;
            for(int j=0;j<rows;j++){
                float y=120+(j+.5f)*dy;
                int id=offset+half*rows+j+(split?chartHalf*count:0);
                bool known=id<tree.size+tree.played,now=!tree.complete()&&id/2==tree.played;
                C c=now?gold:known?0x345570:0x273350;
                float h=min(31.f,dy-4);
                if(rows>1){
                    float link=x+dir*step*.5f;
                    line(x,y,link,y,2,0x6790a8);
                    line(link,y,link,y+(j%2?-1:1)*dy*.5f,2,0x6790a8);
                    line(link,y+(j%2?-1:1)*dy*.5f,x+dir*step,y+(j%2?-1:1)*dy*.5f,2,0x6790a8);
                }
                box(x-width*.5f,y-h*.5f,width,h,c);
                string name=known?to_string(tree.field[id]+1)+" "+wardrobe::nameFor(tree.role[tree.field[id]]):"Spiel "+to_string(id-tree.size+1);
                label(name,x,y,n==32?14:16,now?ink:known?milk:pale,1,0,width-10);
            }
            offset+=split?count*2:count;
        }
    }
    trophy(640,245);
    label("VS",640,321,22,gold);
    label(tree.complete()?entrantName(tree.field[2*tree.size-2]):roundName(tree.roundSize()),640,400,20,gold,1,0,234);
    if(split){
        stripe(466,436,348,41,0x345570,12);
        label(chartHalf?"↑  Gruppe B     Plätze 33 – 64  ↓":"↑  Gruppe A     Plätze 1 – 32  ↓",640,456,17,milk,1);
        auto finalist=[&](int side)->string{
            return tree.played>=61+side?entrantName(tree.field[124+side]):"Sieger "+string(side?"B":"A");
        };
        label("Finale    "+finalist(0)+"    vs.    "+finalist(1),640,511,17,pale,1,0,420);
    }
    label("TAB    Zur Paarungsliste",640,578,21,gold,1);
}
void cupPage(){
    if(chart){cupChart();return;}
    int pages=(tree.size+6)/8;
    stripe(88,163,345,399,0x263855,18);
    label(stages[tree.stageId],268,196,22,pale,1,0,295);
    string size=to_string(tree.size)+" Plätze";
    bool choose=resetting||!file().cup.size;
    label(choose?"<    "+size+"    >":size,268,262,34,gold);
    trophy(267,348);
    label(tree.complete()?"Pokalsieger":roundName(tree.roundSize()),268,421,23,milk);
    label(tree.complete()?entrantName(tree.field[tree.size*2-2]):"Spiel "+to_string(tree.played+1)+" von "+to_string(tree.size-1),268,457,18,gold,1,0,290);
    label(pages>1?"<    Seite "+to_string(treePage+1)+" / "+to_string(pages)+"    >":"Kompletter Spielplan",268,510,20,pale,1);
    label("Spiel",514,146,16,pale,1);label("Paarung",764,146,18,milk,1);label("Weiter",1084,146,18,pale,1);
    for(int j=0;j<8;j++){
        int id=j+treePage*8;if(id>=tree.size-1)break;
        int y=185+j*47;bool active=id==tree.played;
        stripe(477,y-19,715,41,active?gold:0x2a3956);
        C fg=active?ink:milk;
        label(to_string(id+1),513,y,19,fg);
        for(int z=0;z<2;z++){
            int pos=id*2+z;
            string name=pos<tree.size+tree.played?entrantName(tree.field[pos]):"Sieger Spiel "+to_string(pos-tree.size+1);
            label(name,646+214*z,y,17,fg,1,0,189);
        }
        label("vs.",754,y,14,fg,1);
        label(id<tree.played?entrantName(tree.field[tree.size+id]):active?"Jetzt":"–",1084,y,16,active?ink:gold,1,0,195);
    }
    label("TAB    Turnierbaum anzeigen     •     Freie Plätze übernimmt die KI. Bei Gleichstand zählen Stress und Treffer.",640,576,17,pale,1);
}
void labPage(){
    const string controls[]={"Figurengröße","Spieltempo","Schaden","Schwerkraft","Gegenstände","Ereignis","Leben","Finale"};
    string values[]={to_string(70+30*draft.scale)+" %",to_string(50+50*draft.tempo)+" %",to_string(50<<draft.damage)+" %",
        draft.gravity==0?"Niedrig":draft.gravity==1?"Normal":"Hoch",draft.frequency==0?"Aus":draft.frequency==1?"Normal":"Häufig",
        draft.event<2?(draft.event==0?"Aus":"Alle "+to_string(std::size(events))):events[draft.event-2],draft.infinite?"Unbegrenzt":to_string(opt.lives),"Normal"};
    if(draft.finals)values[7]="Immer bereit";
    for(int j=0;j<8;j++){
        float y=171+51*j;
        stripe(156,y-21,960,43,j==focus?gold:0x2a3956);
        C c=j==focus?ink:milk;
        label(controls[j],345,y,22,c);label("<",565,y,24,c);label(">",1049,y,24,c);
        label(values[j],804,y,21,c,1,0,445);
    }
    label(draft.event>=2?eventInfo[draft.event-2]:"Eigene Regeln gelten nur in der Sandbox. Keine Wertung im Stempelpass.",640,581,17,pale,1);
}
void draw(){
    box(0,0,1280,720,ink);
    for(int j=0;j<20;j++)stripe(j*93-398,0,47,720,0x192442,336);
    box(0,0,1280,107,0x263855);box(0,101,1280,6,gold);
    if(opt.rule==Story){
        label((sixthStory?"VI    ":fifthStory?"V    ":fourthStory?"IV    ":thirdStory?"III    ":secondStory?"II    ":"I    ")+bookTitle(),(thirdStory||fourthStory||fifthStory||sixthStory)?370:502,52,42,milk,0,0,(thirdStory||fourthStory||fifthStory||sixthStory)?628:874);
        if(thirdStory||fourthStory||fifthStory||sixthStory){stripe(709,22,217,58,0x563e7d);label("F    Enden",822,50,21,milk,1);}
        stripe(965,22,263,58,gold);label("TAB    Kampagne",1102,50,21,ink,1);
    }else label(rules[opt.rule],640,52,47,milk);
    if(endingShelf&&opt.rule==Story&&(thirdStory||fourthStory||fifthStory||sixthStory)){if(sixthStory)sixthGallery();else if(fifthStory)fifthGallery();else if(fourthStory)fourthGallery();else endGallery();return;}
    string message="Start";
    if(opt.rule==Cup){cupPage();message=tree.complete()?"Neuer Pokal":"Zum Duell";}
    if(opt.rule==Story){
        if(sixthStory)sixthPage();else if(fifthStory)fifthPage();else if(fourthStory)fourthPage();else if(thirdStory)thirdPage();else if(secondStory)secondPage();else storyPage();
        message=((sixthStory&&file().timeline().chapter==60)||(fifthStory&&file().fifth.chapter==40)||(fourthStory&&file().fourth.chapter==30)||(thirdStory&&file().third.chapter==25)||(secondStory&&file().second.chapter==15))&&!resetting?"Finale wiederholen":"Kapitel starten";
    }
    if((opt.rule==Chair||asymmetry(opt.rule))||opt.rule==Night)cards();
    if(hiddenRole(opt.rule)&&localSeat>=0){roleCard();message=revealed?"Verdecken":"Karte ansehen";}
    if(opt.rule==DeskGames){
        for(int j=0;j<=12;j++){
            float x=j?j>6?908:372:640,y=j?199+((j-1)%6)*63:140;
            stripe(x-253,y-24,506,49,j==focus?gold:0x324764,9);
            label(j?sportNames[j-1]:"Zehnkampf   •   10 von 12",x,y,21,j==focus?ink:milk,0,0,492);
        }
        label(focus?sportGoal[focus-1]:"Wechsel alle acht Sekunden. Gold zählt drei, Silber zwei und Bronze einen Punkt.",640,579,19,pale,1,0,1120);
        message=focus?"Einzelwettkampf":"Zehnkampf";
    }
    if(opt.rule==Sandbox)labPage();
    if(opt.rule==Marathon)deepPage();
    if(garage(opt.rule))garagePage();
    if(opt.rule==CompanyWar)mapPage();
    stripe(77,623,201,57,0x34496e);label("ESC    Zurück",182,651,20,milk,1);
    if(resettable()){
        stripe(313,623,331,57,resetting?red:0x34496e);
        label(resetting?"N    Fortsetzen":"N    Neustart wählen",481,651,20,milk,1);
    }
    stripe(677,623,505,57,gold);
    label(resetting?"ENTER    Neustart bestätigen":"ENTER    "+message,937,651,23,ink,1,0,480);
    string status="Pfeiltasten oder Maus zum Auswählen";
    if(resettable())status="Pfeiltasten oder Maus    /    N oder X auf dem Gamepad für einen Neustart";
    if(opt.rule==Story)status="TAB oder Y   Kampagne    •    F6   KI    •    Links / Rechts   Entscheidung";
    if(opt.rule==Cup)status="Links / Rechts   Größe    •    Hoch / Runter   Seite    •    ENTER   Bestätigen";
    if((opt.rule==Cup||opt.rule==Story||opt.rule==Night||opt.rule==Marathon||opt.rule==CompanyWar)&&(loadError||writeError||saveFile.empty()))
        status=loadError?"Schichtfolge beschädigt. Die Datei bleibt unverändert.":"Fortschritt nur in dieser Sitzung verfügbar.";
    if(!failure.empty())status=failure;
    label(status,640,700,17,pale,1);
}
}

namespace heroGallery {
constexpr int perPage=11;
constexpr int pages=(castSize+perPage-1)/perPage;
int selectAt(int current,float x){
    int group=current/perPage;
    if(x<332||x>=948){
        group=(group+pages+(x<332?-1:1))%pages;
        return min(castSize-1,group*perPage+current%perPage);
    }
    int id=group*perPage+int(x-332)/56;
    return id<castSize?id:current;
}
void gallery(int seat){
    int selected=slot[seat],group=selected/perPage;
    box(288,554,704,60,ink);
    for(int dir:{-1,1}){
        float x=dir<0?310:970;
        line(x-4*dir,566,x+4*dir,575,4,gold);
        line(x-4*dir,584,x+4*dir,575,4,gold);
        label(to_string(group+1)+"/"+to_string(pages),x,602,14,milk,1);
    }
    for(int j=0;j<perPage;j++){
        int id=group*perPage+j;if(id>=castSize)break;
        float x=360+j*56;
        bool active=id==selected;
        box(x-27,555,54,58,active?milk:ink);
        box(x-25,557,50,37,active?gold:roles[id].color);
        actor(id,x,596,.354f,1,0,0,0);
        label(wardrobe::nameFor(id),x,604,13,active?ink:milk,0,0,46);
    }
}
}
