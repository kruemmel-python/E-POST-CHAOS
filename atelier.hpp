#pragma once
#include <iomanip>
namespace atelier {
using wardrobe::Look;
using wardrobe::looks;
bool visible=false,editing=false,failed=false,damaged=false,guide=false;
int focus=0,hero=0;
string draft;
std::array<Look,castSize> working{};
constexpr int Look::* fields[]={&Look::costume,&Look::head,&Look::hair,&Look::beard,&Look::glasses,&Look::body,
                                &Look::skin,&Look::weapon,&Look::voice,&Look::victory,&Look::emote};
constexpr int choices[]={40,8,7,6,6,6,7,castSize+1,4,5,int(std::size(reactions))};
static_assert(std::size(choices)==std::size(fields));
const string captions[]={"Kampfstil","Rufname","Kostüm","Frisur","Haarfarbe","Bart","Brille","Statur",
                         "Hautton","Werkzeug","Siegeston","Jubel","Emote","Spruch","Übernehmen"};
constexpr int count=int(std::size(captions));
const string costumes[]={"Original","Nachtschicht","Wikinger","TATARUS","Gold","Homeoffice","KR Master","Freitag 15:59","Neon","Postheld","Winterdienst","AURELIS","Hacker","Labor","Kupfer","Galaxie","Eiszeit","Punk","Roboter","Papierflieger","Tiefsee","Rennteam","Mondbasis","Varieté","Forstdienst",
    "Tiefenstrom","MYCELIA","Premiere","Frostlabor","Schmied",
    "Mitternacht","Biolab","Vulkan","Hologramm","Safari","Satellit","Detektiv","Bergwacht","Radteam","Zeitsprung"};
const string tools[]={"Kaffeebecher","Schraubenschlüssel","Briefe","Klemmbrett","Tastatur","Wischmopp","Paket","Telefon",
                      "Toner","Notizblock","Zwei PC-Mäuse","Rohrzange","Schredder","Gesetzbuch","Pfanne","Kopierer",
                      "Absperrung","Taschenrechner","Personalakte","Sackkarre","Tablet","Kalender","Schranke",
                      "Zange","Lupe","Feuerlöscher","Reifen","Glocke","Leitkegel","Schichtbuch","Router","Stock","Chatfenster",
 "Riesenspritze","Taschenrechner","Inventurscanner","Werbebanner","Radkreuz","Headset","Lötkolben","Taschenlampe","Gesetzbuch","Grafiktablett","Excel-Tabelle","Feuerwehrschlauch","Motivationskarten","Präsentationskoffer","Fehlerfenster",
 "Pfadfeder","Schutzschild","Turbolader","Wolkenstab","Bandlaufwerk","Messschieber","Ticketspender","Buchungsschere","Spiegelwürfel","Lasermodul","Funkrouter","Wecker","Reißwolf","Stromzange","Java-Tasse","Streikschild",
    "Hubwagen","Gehaltsstreifen","Patchkabel","Löschpistole","Schlüsselring","Handscanner","Schwarzmarker","Abmahnungsmappe","Stechkarte","Zeitstempel","Mondlaterne","Rechenblatt","Walzenkassette","WLAN-Antenne","Megafon","Glitchkolben",
    "Prüflupe","Säumnisuhr","Kleberolle","Gong","Werkzeugkasten","Mailserver","Sprechrohr","Webcam","Kochkelle","Kistenstapel","Vorhängeschloss","Fieberthermometer","Telefonhörer","Umleitungsschild","Stempeluhr","Zählbrett","Projektor","Tariffahne","Sonnenschirm","Ein-Aus-Schalter"};
static_assert(std::size(costumes)==choices[0]&&std::size(tools)==castSize);
int victoryTone(){return scene==Result&&winner>=0&&winner<4?looks[p[winner].k].voice:0;}
bool available(int n){
    switch(n){
        case 0:case 1:case 5:return true;
        case 2:return records.kos>=3;
        case 3:return records.rounds>=5;
        case 4:return records.kos>=20;
        case 6:return records.rounds>=15;
        case 7:return records.rounds>=1;
        case 8:return records.kos>=8;
        case 9:return records.rounds>=10;
        case 10:return records.rounds>=3;
        case 11:return records.kos>=30;
        case 12:return wardrobe::hacker;
        case 13:return true;
        case 14:return records.kos>=4;
        case 15:return records.rounds>=8;
        case 16:return records.kos>=12;
        case 17:return records.rounds>=12;
        case 18:return records.kos>=25;
        case 19:return records.rounds>=15;
        case 20:return true;
        case 21:return records.rounds>=6;
        case 22:return records.kos>=18;
        case 23:return records.rounds>=20;
        case 24:return records.kos>=35;
        case 25:return true;
        case 26:return records.kos>=10;
        case 27:return records.rounds>=16;
        case 28:return records.kos>=30;
        case 29:return records.rounds>=25;
        case 30:return true;
        case 31:return records.rounds>=4;
        case 32:return records.kos>=7;
        case 33:return records.rounds>=13;
        case 34:return records.kos>=17;
        case 35:return records.rounds>=19;
        case 36:return records.kos>=24;
        case 37:return records.rounds>=23;
        case 38:return records.kos>=33;
        case 39:return records.rounds>=30;
        default:return false;
    }
}
string requirement(int n){
    if(available(n))return "Freigeschaltet";
    if(n==12)return "Geheimcode im Hauptmenü";
    if(n>=14){
        const int need[]={4,8,12,12,25,15,0,6,18,20,35,0,10,16,30,25,0,4,7,13,17,19,24,23,33,30};
        return to_string(n%2?records.rounds:records.kos)+" / "+to_string(need[n-14])+(n%2?" Runden":" K. o.");
    }
    if(n==8||n==11)return to_string(records.kos)+" / "+(n==8?"8":"30")+" K. o.";
    if(n==9||n==10)return to_string(records.rounds)+" / "+(n==9?"10":"3")+" Runden";
    if(n==2||n==4)return to_string(records.kos)+" / "+(n==2?"3":"20")+" K. o.";
    return to_string(records.rounds)+" / "+(n==3?"5 Runden":n==6?"15 Runden":"1 Runde");
}
bool validText(const string& s,int length){
    return s.size()<=size_t(length)&&validName(s)&&std::none_of(s.begin(),s.end(),[](unsigned char v){return v<32||v==127;});
}
std::filesystem::path file(){
    auto name=saveFile;name+=".Figuren";return name;
}
void load(){
    looks={};failed=damaged=false;academy::load();
    if(saveFile.empty())return;
    std::error_code ec;
    auto path=file();
    if(!std::filesystem::exists(path,ec)&&!ec)return;
    damaged=true;
    if(std::filesystem::file_size(path,ec)>32768||ec)return;
    auto loaded=looks;
    std::ifstream in(path);string tag;
    if(!(in>>tag)||(tag!="EPOST_ATELIER_1"&&tag!="EPOST_ATELIER_2"&&tag!="EPOST_ATELIER_3"&&tag!="EPOST_ATELIER_4"&&tag!="EPOST_ATELIER_5"&&tag!="EPOST_ATELIER_6"))return;
    int size=tag=="EPOST_ATELIER_1"?21:tag=="EPOST_ATELIER_2"?33:tag=="EPOST_ATELIER_3"?48:tag=="EPOST_ATELIER_4"?64:tag=="EPOST_ATELIER_5"?80:castSize;
    for(int k=0;k<size;k++){
        Look& l=loaded[k];
        if(!(in>>std::quoted(tag))||tag!=roles[k].name)return;
        for(size_t j=0;j<std::size(fields);j++){
            int& v=l.*fields[j];
            int end=j==0&&size<castSize?(size==21?8:size==33?13:size==48?20:size==64?25:30):j==7?size+1:choices[j];
            if(size<castSize){
                if(j==1)end=5;
                if(j>=3&&j<=5)end=4;
            }
            if(!(in>>v)||v<0||v>=end)return;
        }
        if(!(in>>std::quoted(l.name)>>std::quoted(l.line))||!validText(l.name,20)||!validText(l.line,40))return;
        if(size>=48&&(!(in>>l.skillMode>>l.finishMode>>l.passiveId)||l.skillMode<0||l.skillMode>3||
           l.finishMode<0||l.finishMode>1||l.passiveId< -1||l.passiveId>=size))return;
        if(size>=64&&(!(in>>l.personality)||l.personality< -1||l.personality>=10))return;
        if(!available(l.costume))l.costume=0;
    }
    if(!(in>>tag)||tag!="END"||(in>>tag)||!in.eof())return;
    looks=loaded;damaged=false;
}
void save(){
    failed=false;
    if(saveFile.empty()){failed=true;return;}
    failed=true;
    if(damaged)return;
    auto path=file(),tmp=path;tmp+=".tmp";
    std::ofstream out(tmp,std::ios::trunc);
    if(!out)return;
    out<<"EPOST_ATELIER_6\n";
    for(int k=0;k<castSize;k++){
        auto& l=looks[k];out<<std::quoted(roles[k].name);
        for(auto field:fields)out<<" "<<l.*field;
        out<<" "<<std::quoted(l.name)<<" "<<std::quoted(l.line)<<" "<<l.skillMode<<" "<<l.finishMode<<" "<<l.passiveId<<" "<<l.personality<<"\n";
    }
    out<<"END\n";out.close();
    if(out&&MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))failed=false;
}
#include "trainingsliga.hpp"
void enter(){
    tab=0;league::confirm=-1;league::message.clear();
    visible=true;editing=guide=failed=false;focus=0;hero=slot[cursor];working=looks;
}
void text(const char* txt){
    if(!visible||!editing||!txt)return;
    string s=draft+txt;
    if(validText(s,focus==1?20:40))draft=s;
}
void finishText(bool accept){
    if(accept){
        if(draft.find_first_not_of(' ')==string::npos)draft.clear();
        (focus==1?working[hero].name:working[hero].line)=draft;
    }
    if(win)SDL_StopTextInput(win);
    editing=false;
}
void close(bool apply){
    if(apply){
        for(int k=0;k<castSize;k++)if(!available(working[k].costume)){hero=k;focus=2;return;}
        auto previous=looks;
        looks=working;save();
        if(failed){looks=previous;return;}
        slot[cursor]=hero;tone(650,920,.14f);
    }
    visible=false;portal::enter();
}
void change(int dir){
    if(focus==0)hero=(hero+castSize+dir)%castSize;
    else if(focus>=2&&focus<=12){
        int& v=working[hero].*fields[focus-2];
        int n=choices[focus-2];v=(v+n+dir)%n;
    }else return;
    if(focus==10)tone(230,320+155*working[hero].voice,.15f);
    else tone(415,580,.05f);
}
void key(SDL_Keycode k){
    if(editing){
        if(k==SDLK_RETURN||k==SDLK_ESCAPE)finishText(k==SDLK_RETURN);
        else if(k==SDLK_BACKSPACE&&!draft.empty()){
            size_t i=draft.size()-1;
            while(i&&(draft[i]&0xc0)==0x80)--i;
            draft.resize(i);
        }
        return;
    }
    if(guide){guideKey(k);return;}
    if(k==SDLK_ESCAPE){close(false);return;}
    if(k==SDLK_TAB||k==SDLK_F1){selectPage(1);return;}
    if(k==SDLK_F2){selectPage(4);return;}
    if(k==SDLK_F3){powerRow=0;selectPage(5);return;}
    if(k==SDLK_DELETE){working[hero]={};return;}
    if(k==SDLK_UP||k==SDLK_DOWN)focus=(focus+count+(k==SDLK_UP?-1:1))%count;
    if(k==SDLK_LEFT||k==SDLK_RIGHT||k==SDLK_SPACE)change(k==SDLK_LEFT?-1:1);
    if(k==SDLK_RETURN){
        if(focus==1||focus==13){
            draft=focus==1?working[hero].name:working[hero].line;
            editing=true;if(win)SDL_StartTextInput(win);
        }else close(true);
    }
}
void click(float x,float y,int button){
    if(guide){guideClick(x,y);return;}
    if(editing){finishText(button==SDL_BUTTON_LEFT);return;}
    if(x>=49&&x<=472&&y>=588&&y<=639){selectPage(x<189?1:x<334?4:5);return;}
    if(y>=651){key(x<310?SDLK_ESCAPE:x>990?SDLK_DELETE:SDLK_TAB);return;}
    if(x<511||x>1231||y<54||y>=54+count*39)return;
    focus=int(y-54)/39;
    if(focus==1||focus==13||focus==count-1)key(SDLK_RETURN);
    else change(button==SDL_BUTTON_RIGHT||x<850?-1:1);
}
string value(int row){
    const auto& l=working[hero];
    if(editing&&focus==row)return draft+"|";
    const string head[]={"Original","Glatze","Locken","Stacheln","Zopf","Dutt","Irokese","Seitenscheitel"};
    const string hair[]={"Original","Schwarz","Kastanie","Blond","Kupfer","Silber","Violett"};
    const string beard[]={"Original","Schnauzer","Vollbart","Langbart","Ziegenbart","Doppelzopf"};
    const string glasses[]={"Original","Ohne","Lesebrille","Sonnenbrille","Visier","Monokel"};
    const string body[]={"Original","Sportlich","Gemütlich","Schulterpanzer","Exoskelett","Westentaschen"};
    const string skin[]={"Original","Sand","Aprikose","Ocker","Kastanie","Espresso","Türkis"};
    const string voice[]={"Publikum","Tief","Hell","Hoch"};
    const string victory[]={"Original","Luftsprung","Tanz","Verbeugung","Sternstunde"};
    switch(row){
        case 0:return roles[hero].name+"  /  "+roles[hero].job;
        case 1:return l.name.empty()?roles[hero].name:l.name;
        case 2:return costumes[l.costume]+(available(l.costume)?"":"    ·    Vorschau");
        case 3:return head[l.head];
        case 4:return hair[l.hair];
        case 5:return beard[l.beard];
        case 6:return glasses[l.glasses];
        case 7:return body[l.body];
        case 8:return skin[l.skin];
        case 9:return l.weapon?tools[l.weapon-1]:"Original";
        case 10:return voice[l.voice];
        case 11:return victory[l.victory];
        case 12:return reactions[l.emote];
        case 13:return l.line.empty()?roles[hero].quote:l.line;
    }
    return "Anlegen auf Platz "+to_string(cursor+1);
}
void controls(){
    box(0,0,1280,720,ink);
    label("RALF    /    ENTWICKLERTRICKS",640,64,33,gold,1);
    label("Spezial und die angegebenen Tasten gleichzeitig drücken.",640,108,21,milk);
    const string keys[]={"Spezial","Block + Richtung","Block","Sprung","Schlag + Richtung","Ladeschlag","Schlag","Spezial bei 100 %"};
    const string effects[]={"Zwei Mäuse fliegen aus und kehren zurück.","Zieht ein Ziel vor dir heran.","Kurzes Blockfenster mit automatischem Konter.",
        "Zurück an die Position vor drei Sekunden.","Bremst und sperrt Spezial kurzzeitig.","Schleudert Gegner im Umkreis nach oben.",
        "Drei Codefragmente decken einen Fächer ab.","Schockwelle und zwei fliegende Mäuse."};
    for(int j=0;j<8;j++){
        float y=168+j*56;
        box(58,y-25,1164,51,j%2?0x252c47:0x313556);
        label(j==0||j==7?keys[j]:"Spezial + "+keys[j],233,y,20,pale,1,0,325);
        label(j==0?"DOPPELKLICK":j==7?"TATARUS":technique::names[j-1],563,y,20,0x52ead5,1,0,289);
        label(effects[j],951,y,20,milk,0,0,508);
    }
    label("BART & DROP    /    Spezial + Block + Sprung + Schlag zieht Gegner hinter Ralf.",640,610,19,gold,1);
}
void draw(){
    if(guide){if(tab==1)controls();else if(tab==4)drawLeague();else if(tab==5)powerCard();else if(tab>=6)knowledge();else helpPage(tab);guideTabs();return;}
    auto& l=working[hero];
    bool earned=available(l.costume);
    C accent=roles[hero].color;
    box(0,0,1280,720,ink);
    box(45,54,431,524,0x252941);
    stripe(67,152,385,296,roles[hero].shade,15);
    star(259,301,150,roles[hero].color,11,.17f);
    label("FIGURENEDITOR",261,83,29,milk,1);
    label(to_string(hero+1)+"  /  "+to_string(castSize)+"    ·    "+roles[hero].job,261,123,18,accent,1);
    oval(258,423,134,15,ink,117);
    // Preview the draft temporarily, including locked items. No persistent change on Escape.
    std::swap(looks[hero],l);
    personnel::pose(hero,244,425,2.14f,0);
    if(looks[hero].costume==7)friday(241,337,viewOptions.calm()?0:t);
    emote(hero,358,191);
    std::swap(looks[hero],l);
    label(value(1),259,472,29,milk,2,0,393);
    label(talent::skill(hero,l.skillMode)+"    /    "+talent::ultimate(hero,l.finishMode),259,512,17,pale,1,0,401);
    string status=earned?(focus==12?"Emote bei kurzem Block":focus==10?"Sprechtempo beim Sieg":focus==9?"Der Kampfstil bestimmt den Angriff":costumes[l.costume]+"    ·    "+requirement(l.costume)):
        "Gesperrt    /    "+requirement(l.costume);
    label(status,259,547,18,earned?0x6eedb3:gold,1,0,398);
    box(45,588,431,51,0x2d3653);
    label("Tab   Hilfe",117,614,18,gold,1);
    box(189,588,144,51,0x17524e);label("F2   KI-Training",261,614,17,milk,1);
    box(334,588,142,51,0x49365f);label("F3   Kampfstil",405,614,17,milk,1);
    for(int j=0;j<count;j++){
        int y=54+j*39;
        bool on=j==focus;
        box(510,y,720,36,on?0x3c4867:j==count-1?0x125552:j%2?0x232840:0x282e47);
        if(on)box(510,y,6,36,gold);
        label(captions[j],620,y+18,18,on?gold:pale,1);
        bool edit=j==1||j==13||j==count-1;
        label(value(j),947,y+18,19,j==2&&!earned?gold:milk,1,0,406);
        if(!edit){label("‹",727,y+16,31,accent,1);label("›",1195,y+16,31,accent,1);}
        else label("↵",1195,y+18,21,on?gold:pale,1);
    }
    box(45,651,1185,48,0x242840);
    if(damaged||failed)label(damaged?"Profildatei für Figuren beschädigt.  Esc   Zurück ohne Speichern":"Speichern fehlgeschlagen.  Esc   Zurück ohne Speichern",640,675,20,gold,1);
    else if(editing)label("Enter   Text bestätigen     /     Esc   Abbrechen     /     "+to_string(draft.size())+(focus==1?" von 20 Bytes":" von 40 Bytes"),640,675,20,gold,1);
    else{
        label("Esc   Abbrechen",169,675,19,pale,1);
        label("↑ ↓   Auswahl     ← →   Ändern     Enter   Text oder übernehmen",645,675,19,milk,1,0,667);
        label("Entf   Figur zurücksetzen",1100,675,18,pale,1);
    }
}
}
