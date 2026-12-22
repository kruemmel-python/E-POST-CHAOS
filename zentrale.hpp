#pragma once
#include "leben.hpp"
#include "kartei.hpp"
#include "schnitt.hpp"
void render();
namespace wed {void load();}
namespace hub {
int resolution=0,track=0;
int lyricLine=0;
bool lyrics=false,customMusic=true;
unsigned musicRevision=0;
bool motion=false,contrast=false,dynamic=true,blend=true;
int widths[]={1280,1600,1920,2560,3840,2560,3440};
int heights[]={720,900,1080,1440,2160,1080,1440};
void palette(){
    constexpr C colors[][4]={{0xff5241,0x46c5ff,0x6de67b,0xffbb39},{0xffa45b,0x77dfff,0xf5ebff,0xda74ff}};
    std::copy_n(colors[contrast],4,tags);
}
void preferences(){
    if(home.empty())return;
    std::ofstream out(home/"Anzeige.txt");
    out<<resolution<<" "<<motion<<" "<<contrast<<" "<<dynamic<<" "<<blend<<" "<<typeScale<<" "<<broadcaster<<" "<<profile;
    out.close();if(out)preferencesBackup::remember(home/"Anzeige.txt");
}
#include "sicherung.hpp"
#include "technik.hpp"
#include "firma.hpp"
#include "dramaturgie.hpp"
void switchTo(int n){
    if(n<0||n>3||home.empty())return;
    fs::path path=n?home/("Profil-"+to_string(n+1)):home;
    std::error_code ec;fs::create_directories(path,ec);
    if(ec){note="Profilordner nicht verfügbar";return;}
    campus::control::closeConsole();leben::close();campus::save();campus::dirty=false;flushBook();modi::flushSeason();
    course::flushStatus();saveFile=path/"Stempelpass.txt";profile=n;bindings::loadCombat();course::loadStatus();
    firm::level=firm::door=0;firm::parcelAt=-1;firm::outage=false;
    firm::clockedIn=firm::chase=firm::worldTime=0;
    broadcast::pick=-1;broadcast::report.clear();
    book={};records={};progress={};selectedPlan=0;plans={};workshop=presets[0];workshopTools={};
    readBook();read();firm::load();atelier::load();modi::readSeason();archive::automatic();
    campus::resetDay();
    finder::load(path);wed::load();
    if(win&&portal::enabled&&!firm::bad)leben::open(path);
    studio::tape={};studio::loaded=false;announcements.clear();untilToast=0;
    note=!archive::sound()?"Profil beschädigt   /   Sicherung prüfen":"Profil "+to_string(n+1)+" aktiv";
}
void init(bool retry=true){
    desk::audit=firm::audit;home=saveFile.parent_path();
    if(home.empty())return;
    std::ifstream in(home/"Anzeige.txt");
    int n=0;
    if(!(in>>resolution>>motion>>contrast>>dynamic>>blend>>typeScale>>broadcaster>>n)||resolution<0||resolution>=7||
       typeScale<0||typeScale>3||broadcaster<0||broadcaster>1||n<0||n>3){
        in.close();if(retry&&preferencesBackup::recover(home/"Anzeige.txt")){init(false);return;}
        resolution=typeScale=broadcaster=n=0;motion=contrast=false;dynamic=blend=true;
    }
    palette();switchTo(n);tech::init();
    if(resolution&&!full)SDL_SetWindowSize(win,widths[resolution],heights[resolution]);
}
void open(int n){
    if(n!=56&&firm::testing){campus::control::closeConsole();portal::visible=false;}
    panel=n;selection=0;note.clear();
    if(panel>=22)firm::enter(panel);
    if(n==13){studio::index=0;studio::playing=false;studio::message.clear();studio::key(SDLK_R);}
    if(n==16)track=0;
}
int playable(){return min(150,2+card.a[Games]/2);}
void text(string s){if(panel==56){campus::control::type(s);return;}if(panel==32){editor::writeText(s);return;}if(editing&&validName(draft+s))draft+=s;}
void key(SDL_Keycode k){
    if(panel==45&&campus::stadt::visible){campus::stadt::key(k);return;}
    if(panel==49&&k==SDLK_BACKSPACE){campus::searchText("",true);return;}
    if(panel==49&&k==SDLK_ESCAPE)finder::focus(false);
    if(panel==56){firm::key(k);return;}
    if(firm::testing&&panel==36&&(k==SDLK_ESCAPE||k==SDLK_BACKSPACE)){campus::control::openConsole(36);return;}
    if(panel==32&&editor::writing){editor::key(k);return;}
    if(editing){
        if(k==SDLK_BACKSPACE&&!draft.empty()){
            size_t pos=draft.size()-1;
            while(pos&&(draft[pos]&192)==128)--pos;
            draft.erase(pos);
        }
        if(k==SDLK_RETURN||k==SDLK_ESCAPE){
            if(k==SDLK_RETURN&&!draft.empty()){card.name=draft;if(!save())note="Speichern fehlgeschlagen";}
            editing=false;SDL_StopTextInput(win);
        }
        return;
    }
    if(panel==16&&k==SDLK_I){customMusic=!customMusic;++musicRevision;return;}
    if(panel==16&&k==SDLK_Z){track=selection=scramble(SDL_GetTicks())%playable();return;}
    if(panel==16&&k==SDLK_G){lyrics=!lyrics;return;}
    if(panel==13&&studio::remaining){studio::key(k);return;}
    if(k==SDLK_BACKSPACE&&panel==55){firm::key(k);return;}
    if((k==SDLK_ESCAPE||k==SDLK_BACKSPACE)&&campus::board::open){if(campus::games160::running){campus::games160::running=false;campus::save();return;}campus::board::close();campus::save();return;}
    if(k==SDLK_ESCAPE||k==SDLK_BACKSPACE){leben::watched=-1;campus::save();panel=0;if(online::inRoom())online::show();else portal::enter();return;}
    if(panel>=22){firm::key(k);return;}
    if(panel==13){studio::key(k);return;}
    if(panel==8&&card.won[devId]>=100&&k==SDLK_R){panel=21;return;}
    int d=k==SDLK_LEFT?-1:k==SDLK_RIGHT||k==SDLK_RETURN||k==SDLK_SPACE?1:0;
    int dy=k==SDLK_UP?-1:k==SDLK_DOWN?1:0;
    note.clear();
    if(panel==10){
        int pages=int(prizes().size()+7)/8;
        selection=(selection+d+dy+pages)%pages;return;
    }
    if(panel==9){selection=(selection+d+dy+3)%3;return;}
    int rows=panel==17?8:panel==16?150:4;
    selection=(selection+dy+rows)%rows;
    if(!d)return;
    if(panel==21){if(k==SDLK_RETURN){panel=0;opt.stage=16;slot[0]=devId;startMatch();}return;}
    if(panel==8){
        if(selection==0){switchTo((profile+4+d)%4);preferences();return;}
        if(selection==1){editing=true;draft.clear();SDL_StartTextInput(win);return;}
        if(selection==2)card.pic=(card.pic+d+castSize)%castSize;
        if(selection==3)card.title=(card.title+d+rank()+1)%(rank()+1);
        if(!save())note="Speichern fehlgeschlagen";
    }
    if(panel==16){
        if(selection<playable())track=selection;
        else note="Noch "+to_string((selection-1)*2-card.a[Games])+" Schichten bis zur Freigabe";
    }
    if(panel==17){
        if(selection==0){
            resolution=(resolution+d+7)%7;
            if(full)note="Fenstergröße gilt nach F11";
            else{SDL_SetWindowSize(win,widths[resolution],heights[resolution]);SDL_SetWindowPosition(win,SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED);}
        }
        if(selection==1){contrast=!contrast;tech::color=0;palette();tech::write();}
        if(selection==2)typeScale=(typeScale+d+4)%4;
        if(selection==3)dynamic=!dynamic;
        if(selection==4)motion=!motion;
        if(selection==5)blend=!blend;
        if(selection==6)broadcaster=!broadcaster;
        if(selection==7&&k==SDLK_RETURN)SDL_OpenURL("https://github.com/kruemmel-python/E-POST-CHAOS/releases/latest");
        preferences();
    }
}
void click(float x,float y,int button){
    if(panel==56){campus::control::click(x,y);return;}
    if(y<80&&x>1040){key(SDLK_ESCAPE);return;}
    if(panel>=22){firm::click(x,y,button);return;}
    if(panel==8&&y>=575&&y<650){key(SDLK_R);return;}
    if(panel==21){key(SDLK_RETURN);return;}
    if(panel==13){
        if(studio::remaining)return;
        if(y>565&&studio::length())studio::index=clamp(int(studio::length()*x/1280),0,studio::length()-1);
        else key(SDLK_SPACE);
        return;
    }
    if(panel==9||panel==10){key(x<640?SDLK_LEFT:SDLK_RIGHT);return;}
    int top=panel==8?234:140,h=panel==8?64:panel==17?57:46;
    if(y<top||y>=top+h*(panel==8?4:panel==17?8:10))return;
    selection=int(y-top)/h+(panel==16?selection/10*10:0);if(panel==16&&selection>=150){selection=149;return;}key(button==SDL_BUTTON_RIGHT?SDLK_LEFT:SDLK_RETURN);
}
void rowItem(int i,string title,string value,int top=140,int h=57){
    float y=top+i*h;
    bool chosen=selection==i;
    stripe(94,y,680,h-6,chosen?gold:0x2d3557,6);
    label(title,251,y+h/2-3,20,chosen?ink:milk,1,0,292);
    label(value,563,y+h/2-3,20,chosen?ink:gold,1,0,364);
}
void news(){
    auto& a=card.a;
    int rival=int(std::max_element(card.rivals,card.rivals+castSize)-card.rivals);
    int starId=int(std::max_element(card.leader,card.leader+castSize)-card.leader);
    auto name=[](int id){return id<0?string("Niemand"):roles[id].name;};
    box(75,122,1130,493,milk);box(105,220,1070,4,ink);box(809,244,3,331,ink);
    label(selection==1?"DIE GEHALTSABRECHNUNG":selection==2?"DIE BESTENLISTE":"DIE STEMPELUHR",640,172,46,ink);
    if(!a[Games]){label("Die Redaktion wartet auf die erste gewertete Schicht.",640,380,28,ink,1);return;}
    if(!selection){
        label(name(card.top)+" holt die letzte Schicht",454,276,37,ink,0,0,666);
        label("Tatort "+stages[card.place]+"   /   "+rules[card.last],455,335,23,ink,1,0,658);
        label(name(card.hero)+" meldet "+to_string(card.score)+" K. o. und fordert mehr Urlaub.",454,383,21,ink,1,0,652);
        label("Rivalität mit "+name(rival)+"   /   "+to_string(card.rivals[rival])+" Begegnungen",451,438,23,ink,1,0,650);
        label("Bisher "+to_string(a[Crates])+" Kisten zerlegt. Der Einkauf schweigt.",449,516,21,ink,1,0,658);
    }else if(selection==1){
        label(card.name+"  /  "+ranks[rank()],452,270,29,ink,1,0,641);
        label("Brutto   "+to_string(a[Games]*42+a[KO]*5)+" Büro-Taler",450,332,24,ink);
        label("Abzüge   "+to_string(a[Crates]*3+a[Coffee]*2)+" für Mobiliar und Kaffee",450,384,21,ink,1,0,632);
        label("Zeugnis   "+string(a[Wins]*2>=a[Games]?"Stets tonangebend.":"Bemüht sich um Schadensbegrenzung."),455,447,21,ink,1,0,646);
        label(a[Crates]>10?"Abmahnung wegen vorsätzlicher Paketöffnung.":"Keine Abmahnung. Noch.",455,517,21,0xac2e36,1,0,657);
    }else{
        int ids[castSize];for(int i=0;i<castSize;i++)ids[i]=i;
        std::stable_sort(ids,ids+castSize,[](int i,int j){return card.chart[i]>card.chart[j];});
        for(int i=0;i<7;i++)label(to_string(i+1)+"   "+name(ids[i])+"    /    "+to_string(card.chart[ids[i]])+" Siege",450,262+i*47,23,ink,1);
    }
    label("Mitarbeiter des Monats",1008,268,22,ink,1,0,315);
    if(card.leader[starId])actor(starId,1000,511,2,1,0,0,0,false,true);
    label(card.leader[starId]?name(starId):"Noch offen",1005,554,30,ink);
}
void draw(){
    if(panel==13){studio::draw();return;}
    box(0,0,1280,720,ink);
    for(int i=0;i<23;i++)stripe(i*90-510,0,36,720,0x191f39,340);
    if(panel>=22){firm::draw();return;}
    if(panel==21){
        workplace(16);actor(devId,640,572,2.7f,1,0,1,0,false,true);
        stripe(125,52,1030,104,ink);poster("RALFS ENTWICKLERZIMMER",640,98,57,gold);
        box(120,186,264,237,ink);box(130,196,244,217,0x0b2433);
        label("KR   /   TATARUS",252,232,21,0x6dfbac);
        label("Build 2.1.0",252,292,20,milk);
        label("Keine Fehler*",252,363,20,0x6dfbac);
        label("*bis zum nächsten Update",640,559,18,pale,1);
        label("Enter   Als Ralf ins Labor      /      Esc   Zurück",640,655,24,milk,1);
        return;
    }
    label(portal::entries[panel/7][panel%7],340,61,45,gold,0,-2,616);
    stripe(1045,36,180,51,red);label("ESC   Zurück",1135,60,20,milk,1);
    if(panel==8){
        label(ranks[rank()]+"    /    Level "+to_string(1+card.a[XP]/150)+"    /    "+to_string(card.a[XP])+" XP",433,167,25,milk,1);
        box(105,199,656,8,0x303451);box(105,199,656*(card.a[XP]%150)/150.f,8,gold);
        rowItem(0,"Profil",to_string(profile+1)+" von 4",234,64);
        rowItem(1,"Name",editing?draft+"_":card.name,234,64);
        rowItem(2,"Foto",roles[card.pic].name,234,64);
        rowItem(3,"Titel",ranks[card.title],234,64);
        stripe(822,138,358,425,firm::accents[firm::data.trim]);stripe(830,146,342,409,roles[card.pic].color);actor(card.pic,990,503,2.85f,1,0,0,0,false,true);
        stripe(818,482,351,78,ink);label(card.name,999,506,26,firm::accents[firm::data.paint],1,0,316);label(ranks[card.title],999,539,17,milk,1,0,320);
        label(to_string(card.a[Wins])+" Siege      "+to_string(card.a[KO])+" K. o.      "+to_string(card.a[Coffee])+" Kaffee",433,546,23,pale,1);
        if(card.won[devId]>=100)label("R   Entwicklerzimmer   /   Ralfs privater TATARUS-Build",643,610,22,gold);
    }
    if(panel==9)news();
    if(panel==10){
        auto v=prizes();int n=int(v.size());
        int count=int(std::count_if(v.begin(),v.end(),[](auto& q){return q.done();}));
        label(to_string(count)+" / "+to_string(n)+"    •    Seite "+to_string(selection+1)+" / "+to_string((n+7)/8),824,62,20,milk,1);
        for(int j=0;j<8&&selection*8+j<n;j++){
            auto q=v[selection*8+j];float x=66+585*(j%2),y=132+127*(j/2);
            stripe(x,y,549,110,0x2e3556,9);
            star(x+53,y+54,31,q.done()?gold:0x626482);
            label(q.title,x+287,y+27,23,q.done()?gold:milk,1,0,370);
            label(q.task,x+271,y+64,17,pale,1,0,371);
            label(to_string(min(q.have,q.need))+" / "+to_string(q.need),x+490,y+64,15,milk,1);
            box(x+95,y+87,414,5,ink);box(x+95,y+87,414.f*min(q.have,q.need)/q.need,5,gold);
        }
    }
    if(panel==16){
        for(int i=selection/10*10;i<min(150,selection/10*10+10);i++)rowItem(i,to_string(i+1)+(i==track?"   PLAY":""),i<playable()?songs[i]:"Ab "+to_string(2*(i-1))+" Schichten",140-selection/10*460,46);
        label("↑ ↓     "+to_string(selection+1)+" / 150",1009,613,18,pale,1);
        disc(1009,340,175,175,0x384670);
        for(int j=0;j<16;j++)oval(1009,340,160-8*j,160-8*j,j%2?ink:0x252e4d);
        disc(1009,340,62,62,red);disc(1009,340,9,9,ink);
        oval(1009+37*cos(t*3),340+37*sin(t*3),7,7,milk);
        label(customMusic?"I   Eigene Musik an    /   Z   Zufall":"I   Eigene Musik aus    /   Z   Zufall",1009,506,16,pale,1);
        if(!track){
            const char* words[]={"Fünf vor sechs","Der Kaffee ist weg","Rita macht sauber","Wir machen Dreck","Schicht für Schicht","Das Licht geht nicht aus","Feierabend","Wir wollen nach Haus"};
            label(lyrics?"G    /    "+string(words[lyricLine]):"G   Liedtext anzeigen",1009,534,18,lyrics?settings::mint:pale,1);
        }
        label(songs[track],1009,572,23,gold,1,0,385);
    }
    if(panel==17){
        auto yes=[](bool on){return on?"An":"Aus";};
        rowItem(0,"Fenster",to_string(widths[resolution])+" × "+to_string(heights[resolution]));
        rowItem(1,"Farbsehschwäche",yes(contrast));rowItem(2,"Textgröße","+"+to_string(typeScale));
        rowItem(3,"Dynamische Kamera",yes(dynamic));rowItem(4,"Bewegungsspur",yes(motion));
        rowItem(5,"Zwischenbilder",yes(blend));rowItem(6,"Kommentar",broadcaster?"Sportreporter":"Trocken");
        rowItem(7,"Updates","GitHub im Browser öffnen");
        for(int j=0;j<4;j++){disc(906+80*j,233,27,27,tags[j]);label("P"+to_string(j+1),906+80*j,233,17,ink,1);}
        label("Simulation   60 Hz",1020,350,28,milk);
        label("Ausgabe mit Monitorfrequenz",1020,396,21,pale,1,0,374);
        label("F11   Vollbild",1020,478,22,gold,1);
    }
    label(!note.empty()?note:panel==9||panel==10?"← →   Blättern      /      ESC   Hauptmenü":"↑ ↓   Auswahl     /     ← →   Ändern     /     ENTER   Bestätigen",640,675,21,milk,1);
}
#include "bildregie.hpp"
}
