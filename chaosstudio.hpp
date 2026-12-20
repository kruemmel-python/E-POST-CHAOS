#pragma once
namespace editor {
mods::Pack project;
int tab=0,sceneId=0,deck=1,drag=0;
string* writing=nullptr;
string buffer;
bool preview=false;
void fresh(){
    if(!project.chapters.empty())return;
    auto& a=project;a.name="Meine Schicht";a.author=card.name;a.hero=devId;a.heroName=roles[a.hero].name;
    a.style=wardrobe::looks[a.hero];a.skin=a.style.costume;a.weapon=a.style.weapon;
    a.event="Paketsturm";a.pick=78;a.period=15;a.item="Eilpost";a.bpm=127;
    int melody[]={12,16,19,24,21,19,14,16};std::copy_n(melody,8,a.lead);
    a.chapters.push_back({0,3,1,2,"Keine Überstunden mehr!",0,0,0,1});
}
bool publish(){
    auto& a=project;
    if(home.empty()||!usable(a.layout))return false;
    auto dir=home/"Mods";std::error_code ec;fs::create_directories(dir,ec);
    if(ec||!archive::regular(dir))return false;
    auto file=dir/"MeinStudio.epmod",tmp=dir/"MeinStudio.tmp";
    if(fs::exists(tmp,ec))return false;
    std::ofstream out(tmp);
    out<<"EPC_MOD_3 "<<std::quoted(a.name)<<" "<<std::quoted(a.author)<<"\nFIGUR "<<a.hero<<" "<<std::quoted(a.heroName)<<" "<<a.skin<<" "<<a.weapon
       <<"\nARENA "<<a.decor<<" "<<a.motion<<" "<<a.hazard<<"\n";
    for(int j=1;j<=3;j++){auto d=a.layout[j];out<<int(d.x)<<" "<<int(d.w)<<" "<<int(d.y)<<"\n";}
    out<<"CHAOS "<<a.pick<<" "<<a.period<<" "<<std::quoted(a.event)<<"\nPAKET "<<a.delivery<<" "<<std::quoted(a.item)<<"\nMUSIK "<<a.bpm;
    for(int n:a.lead)out<<" "<<n;
    out<<"\nSTUDIO";
    auto& l=a.style;
    for(int n:{a.weather,a.lights,a.breakable,a.vehicle,a.persona,l.head,l.hair,l.beard,l.body,l.skin,l.glasses,l.skillMode,l.finishMode,l.passiveId,l.victory,l.voice})out<<" "<<n;
    out<<"\nREGIE 150 "<<l.personality<<" "<<a.parts.size();
    for(auto z:a.parts)out<<"\nTEIL "<<z.type<<" "<<z.x<<" "<<z.y<<" "<<z.w<<" "<<z.group;
    for(auto& c:a.chapters)out<<"\nRUNDE "<<c.rule<<" "<<c.enemy<<" "<<c.gravity<<" "<<c.lives<<" "<<std::quoted(c.dialogue)<<" "<<c.yes<<" "<<c.no<<" "<<c.goal<<" "<<c.cut;
    out<<"\nENDE\n";out.close();mods::Pack checked;
    auto backup=dir/"MeinStudio.epmod.bak";
    bool existed=fs::exists(file,ec);
    if(!out||!mods::parse(tmp,checked)||(existed&&(!fs::is_regular_file(file,ec)||
        (GetFileAttributesW(file.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)||
        (fs::exists(backup,ec)&&(GetFileAttributesW(backup.c_str())&FILE_ATTRIBUTE_REPARSE_POINT))||
        !CopyFileW(file.c_str(),backup.c_str(),FALSE)))||!MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){DeleteFileW(tmp.c_str());return false;}
    return true;
}
void writeText(string text){if(writing&&atelier::validText(buffer+text,writing==&project.heroName?20:40))buffer+=text;}
void cancel(){writing=nullptr;if(win)SDL_StopTextInput(win);}
struct Field{string name,value;int* ref=nullptr;int low=0,high=0;string* text=nullptr;};
vector<Field> rows(){
    auto& a=project;auto& c=a.chapters[sceneId];auto& l=a.style;vector<Field> list;
    auto add=[&](string name,int& n,int minVal,int maxVal,string v=""){list.push_back({name,v.empty()?to_string(n):v,&n,minVal,maxVal});};
    auto text=[&](string name,string& s){list.push_back({name,s,nullptr,0,0,&s});};
    if(tab==0){
        text("Titel",a.name);text("Autor",a.author);
        add("Kulisse",a.decor,0,93,a.decor?stages[a.decor+6]:"Neutral");
        add("Plattform",deck,1,3);add("Bewegung",a.motion,0,3);add("Gefahr",a.hazard,0,3);
        add("Wetter",a.weather,0,3,std::array<string,4>{"Klar","Regen","Schnee","Funken"}[a.weather]);
        add("Licht",a.lights,0,2);add("Kisten",a.breakable,0,1);add("Fahrzeug",a.vehicle,0,2);
    }else if(tab==1){
        add("Vorlage",a.hero,0,castSize-1,roles[a.hero].name);text("Rufname",a.heroName);
        add("Kostüm",a.skin,0,39,atelier::costumes[a.skin]);add("Statur",l.body,0,3);add("Frisur",l.head,0,4);add("Haarfarbe",l.hair,0,6);
        add("Bart",l.beard,0,3);add("Haut",l.skin,0,6);add("Brille",l.glasses,0,3);add("Waffe",a.weapon,0,castSize,a.weapon?atelier::tools[a.weapon-1]:"Original");
    }else if(tab==2){
        add("Spezial",l.skillMode,0,3,talent::skill(a.hero,l.skillMode));add("Finale",l.finishMode,0,1,talent::ultimate(a.hero,l.finishMode));
        add("Passiv",l.passiveId,-1,castSize-1,talent::passive(l.passiveId<0?a.hero:l.passiveId));
        add("Jubel",l.victory,0,4);add("Siegeston",l.voice,0,3);
        add("Gegner-KI",a.persona,0,3,std::array<string,4>{"Vorsichtig","Wach","Erfahren","Profi"}[a.persona]);
        add("Tempo",a.bpm,72,172);
        add("Persönlichkeit",l.personality,-1,9,l.personality<0?"Automatisch":talent::profiles[l.personality]);
    }else if(tab==3){
        add("Kapitel",sceneId,0,int(a.chapters.size())-1,to_string(sceneId+1)+" / "+to_string(a.chapters.size()));
        text("Dialog",c.dialogue);add("Gegner",c.enemy,0,castSize-1,roles[c.enemy].name);
        add("Regel",c.rule,0,4,rules[c.rule==4?Chief:c.rule]);add("Leben",c.lives,1,5);
        add("Schwerkraft",c.gravity,0,2);add("Film",c.cut,0,3);
        add("Ziel",c.goal,0,3,std::array<string,4>{"Sieg","Ohne Fall","Fünf Treffer","In 60 Sekunden"}[c.goal]);
        add("Bei Sieg",c.yes,0,int(a.chapters.size()),c.yes?to_string(c.yes):"Weiter");
        add("Bei Verlust",c.no,0,int(a.chapters.size()),c.no?to_string(c.no):"Wiederholen");
    }else if(tab==4){
        add("Ereignis",a.pick,0,599,events[a.pick]);text("Titel",a.event);add("Sekunden",a.period,6,60);add("Lieferung",a.delivery,0,9);text("Paket",a.item);
    }else for(int j=0;j<8;j++)add("Note "+to_string(j+1),a.lead[j],0,36);
    return list;
}
void key(SDL_Keycode k){
    auto& a=project;
    if(writing){
        if(k==SDLK_BACKSPACE&&!buffer.empty()){auto pos=buffer.size()-1;while(pos&&(buffer[pos]&0xc0)==0x80)--pos;buffer.erase(pos);}
        if(k==SDLK_ESCAPE)cancel();
        if(k==SDLK_RETURN&&!buffer.empty()){*writing=buffer;cancel();}
        return;
    }
    if(k==SDLK_TAB){tab=(tab+1)%6;selection=0;return;}
    if(k==SDLK_N&&a.chapters.size()<24){a.chapters.push_back({0,(a.hero+int(a.chapters.size()))%castSize,1,2,"Die nächste Lieferung."});sceneId=int(a.chapters.size())-1;tab=3;selection=1;return;}
    if(k==SDLK_DELETE&&a.chapters.size()>1){
        a.chapters.pop_back();sceneId=min(sceneId,int(a.chapters.size())-1);
        for(auto& c:a.chapters){if(c.no>int(a.chapters.size()))c.no=0;if(c.yes>int(a.chapters.size()))c.yes=0;}return;
    }
    if(k==SDLK_I){
        mods::Pack p;if(mods::parse(home/"Mods"/"MeinStudio.epmod",p)){a=p;sceneId=selection=0;note="Projekt geladen";}else note="Projekt fehlt oder ist ungültig";return;
    }
    if(k==SDLK_X||k==SDLK_T||k==SDLK_F6){
        if(!publish()){note="Export fehlgeschlagen. Abstände und Zweige prüfen.";return;}
        note="Mods / MeinStudio.epmod gespeichert";
        if(k!=SDLK_X){mods::packs={a};preview=true;mods::start(0,k==SDLK_F6);}return;
    }
    if(k==SDLK_Q||k==SDLK_E){auto& d=a.layout[deck];d.w=clamp(d.w+(k==SDLK_E?10:-10),120.f,min(360.f,1160.f-d.x));return;}
    auto list=rows();int n=int(list.size());
    selection=(selection+n+(k==SDLK_DOWN)-(k==SDLK_UP))%n;
    auto f=list[selection];
    if(k==SDLK_RETURN&&f.text){writing=f.text;buffer=*writing;if(win)SDL_StartTextInput(win);return;}
    int d=(k==SDLK_RIGHT||k==SDLK_RETURN)-(k==SDLK_LEFT);
    if(d&&f.ref){
        int& z=*f.ref;int count=f.high-f.low+1;
        z=f.low+(z-f.low+count+d)%count;
        if(tab==3&&selection>=8&&z&&z<=sceneId+1)z=d<0||sceneId+1>=f.high?0:sceneId+2;
        if(f.ref==&a.hero){a.heroName=roles[a.hero].name;a.style=wardrobe::looks[a.hero];a.skin=a.style.costume;a.weapon=a.style.weapon;}
        if(f.ref==&a.pick)a.event=events[z];
        if(tab==5&&z)tone(110*pow(2,z/12.f),110*pow(2,z/12.f),.15f);
    }
}
void motion(float x,float y){
    if(!drag||panel!=32||tab!=0)return;
    auto& d=project.layout[drag];
    d.x=clamp(float(int((x-626)*2-d.w/2)),135.f,min(1040.f,1160-d.w));d.y=clamp(float(int((y-176)*2)),205.f,462.f);
}
void click(float x,float y,int b){
    if(writing)return;
    if(y>=100&&y<146){tab=clamp(int((x-60)/193),0,5);selection=0;return;}
    if(y>=158&&x<604&&y<588){selection=clamp(int((y-158)/43),0,int(rows().size())-1);key(b==SDL_BUTTON_RIGHT?SDLK_LEFT:SDLK_RETURN);return;}
    if(tab==0&&x>624&&y<470){
        for(int j=1;j<=3;j++){auto& d=project.layout[j];if(abs(y-176-d.y*.5f)<19&&x>=626+d.x*.5f&&x<=626+(d.x+d.w)*.5f){drag=deck=j;return;}}
    }
    if(y>=592)key(x<320?SDLK_N:x<640?SDLK_X:x<960?SDLK_I:SDLK_T);
}
void draw(){
    const string tabs[]={"Arena","Figur","Talente","Drehbuch","Chaos","Musik"};
    for(int j=0;j<6;j++){stripe(63+193*j,100,184,43,j==tab?gold:0x263855);label(tabs[j],154+193*j,121,20,j==tab?ink:milk,1);}
    int j=0;for(auto& f:rows()){
        float y=158+j*43;bool hot=selection==j++;
        stripe(68,y,523,39,hot?gold:0x263855);
        label(f.name,164,y+19,17,hot?ink:pale,1);
        label(writing&&writing==f.text?buffer+"_":f.value,413,y+19,19,hot?ink:milk,1,0,306);
    }
    auto& a=project;auto& c=a.chapters[sceneId];
    box(616,158,590,371,0x263855);box(626,168,570,350,ink);
    if(!tab){
        for(int j=0;j<4;j++){auto d=a.layout[j];float x=626+d.x*.5f,y=176+d.y*.5f;
            box(x,y,d.w*.5f,17,deck==j?gold:0x61bdaa);label(to_string(j),x+d.w*.25f,y+9,15,ink);}
        label(usable(a.layout)?"Plattformen ziehen   •   Q / E   Breite":"Abstand oder Rand prüfen",914,489,19,usable(a.layout)?pale:red,1);
    }else if(tab==5){
        for(int i=0;i<8;i++){int h=a.lead[i]*7;box(651+i*67,472-h,47,h,selection==i?gold:pale);}
    }else{
        auto prev=wardrobe::looks[a.hero];auto& l=wardrobe::looks[a.hero];l=a.style;l.costume=a.skin;l.weapon=a.weapon;
        actor(a.hero,tab==3?762:912,419,1.98f,1,0,tab==2,0,false,true);l=prev;
        if(tab==3)actor(c.enemy,1044,419,1.98f,-1,0,0,0);
        label(tab==3?c.dialogue:tab==4?a.event:a.heroName,915,475,24,gold,1,0,520);
    }
    label("Tab   Bereich   /   Pfeile   Wert   /   Enter   Text   /   Entf   Letztes Kapitel",922,562,17,pale,1,0,572);
    label("N   Kapitel +         X   Export         I   Import         T   Spielen   /   F6   KI",640,620,23,gold,1);
}
}