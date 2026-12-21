#pragma once
// Local navigation only. Results retain stable keys, never pointers into a rescanned mod list.
void command(SDL_Keycode k);
namespace finder {
namespace fs=std::filesystem;
enum Shelf { Quick, Fight, Party, Business, Life, Create, Multi, Learn, Stars, Recent, All };
enum Type { Menu, Mode, Character, Arena, Company, Pack, Advanced, Input, Help, Last, Shared, Favourites, History };
const char* de[]={"Sofort spielen","Kämpfen","Party & Sport","Firma & Wirtschaft","Leben & Forschung","Kreativstudio","Multiplayer","Lernen","Favoriten","Zuletzt geöffnet","Alle Ziele"};
const char* en[]={"Play now","Fight","Party & sports","Company & finance","Life & research","Creative studio","Multiplayer","Learn","Favourites","Recently opened","All destinations"};
string tr(const string& a,const string& b){return language::english?b:a;}
string title(int i){return tr(de[i],en[i]);}
string fold(const string& value){
    string out;
    for(size_t i=0;i<value.size();){
        const char* p=value.c_str()+i;
        auto c=SDL_StepUTF8(&p,nullptr);
        if(!c)break;
        i=size_t(p-value.c_str());
        if(c==0xdf||c==0x1e9e){out+="ss";continue;}
        if(c==228||c==196)c='a';
        if(c==252||c==220)c='u';
        if(c==246||c==214)c='o';
        if(c>='A'&&c<='Z')c+=32;
        if(c=='e'&&!out.empty()&&(out.back()=='a'||out.back()=='o'||out.back()=='u'))continue;
        if((c>='a'&&c<='z')||(c>='0'&&c<='9'))out+=char(c);
        else if(c>=128&&c!=0xfffd){
            auto lower=int(c);
            if(c<=0xffff){
                wchar_t src=wchar_t(c),dst{};
                if(LCMapStringW(LOCALE_INVARIANT,LCMAP_LOWERCASE,&src,1,&dst,1)==1)lower=dst;
            }
            char bytes[5]{};auto tail=SDL_UCS4ToUTF8(Uint32(lower),bytes);
            out.append(bytes,size_t(tail-bytes));
        }
        else if(!out.empty()&&out.back()!=' ')out+=' ';
    }
    if(!out.empty()&&out.back()==' ')out.pop_back();
    return out;
}
struct Entry{
    string id,name,detail,index,primary;
    Type type; int route,mask;
};
struct Setup{
    Options rules;
    int seats[4]{},heroes[4]{};
    bool valid()const{
        auto& o=rules;
        if(unsigned(o.rule)>=RuleCount||unsigned(o.stage)>=arenaCount||o.lives<1||o.lives>5||o.seconds<30||o.seconds>180||o.seconds%30||
           unsigned(o.difficulty)>=std::size(difficultyName)||unsigned(o.frequency)>2||unsigned(o.gravity)>2||
           o.eventPick< -1||o.eventPick>=int(std::size(events)))return false;
        int n=0;
        for(int i=0;i<4;i++){
            int m=seats[i];if(unsigned(m)>7||unsigned(heroes[i])>=castSize)return false;
            if(m)++n;
            if(m&&m!=3)for(int j=0;j<i;j++)if(seats[j]==m)return false;
        }
        return n>0;
    }
};
struct User{
    vector<string> stars,recent;
    Setup setup;
    bool use=false;
} user;
vector<Entry> catalog;
vector<int> hits;
bool shown=false,pending=false,keyboard=false,readonly=false;
int shelf=Quick,pos=0,top=0,cell=0;
string query,status;
fs::path location;
constexpr int rows=7;
string keyFor(Type kind,int n){return to_string(kind)+"."+to_string(n);}
bool has(const vector<string>& list,const string& id){return std::find(list.begin(),list.end(),id)!=list.end();}
void insert(vector<string>& list,const string& id){
    if(id.empty()||id.size()>384||has(list,id))return;
    if(id.starts_with("mod:")){
        int length=0;std::istringstream s(id.substr(4));
        if(!(s>>length)||length<=0||length>160)return;
        auto prefix="mod:"+to_string(length)+":";
        if(!id.starts_with(prefix)||id.size()<=prefix.size()+length)return;
        auto p=id.c_str();while(*p){auto c=SDL_StepUTF8(&p,nullptr);if(c<32||c==0xfffd)return;}
    }
    else{
        int a=-1,b=-1;char dot=0;std::istringstream in(id);
        if(!(in>>a>>dot>>b)||dot!='.'||a<0||a>History||b<0||b>=100||keyFor(Type(a),b)!=id)return;
        if(a==Pack||(a==Menu&&((b>55&&b!=portal::tutorial)||b==20))||(a==Company&&b>=24)||(a>Pack&&b))return;
    }
    list.push_back(id);
}
void save(){
    if(location.empty()||readonly){status=tr("Profil schreibgeschützt","Profile read only");return;}
    auto tmp=location;tmp+=".tmp";
    std::ofstream out(tmp);
    auto& o=user.setup.rules;
    out<<"NAV_1 "<<user.use<<"\n";
    for(auto& id:user.stars)out<<"F "<<id<<"\n";
    for(auto& id:user.recent)out<<"R "<<id<<"\n";
    if(user.setup.valid()){
        out<<"S "<<o.rule<<" "<<o.stage<<" "<<o.lives<<" "<<o.seconds<<" "<<o.difficulty<<" "<<o.frequency<<" "<<o.gravity<<" "
           <<o.chaos<<" "<<o.hardTour<<" "<<o.eventPick<<" "<<o.hazards<<" "<<o.expanded<<" "<<o.modern;
        for(int j=0;j<4;j++)out<<" "<<user.setup.seats[j]<<" "<<user.setup.heroes[j];
        out<<"\n";
    }
    out.close();
    if(!out||!MoveFileExW(tmp.c_str(),location.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        status=tr("Speichern fehlgeschlagen","Save failed");return;
    }
    preferencesBackup::remember(location);
}
void load(fs::path dir){
    user={};readonly=false;location.clear();shown=pending=keyboard=false;query.clear();status.clear();shelf=Quick;top=pos=0;
    if(dir.empty())return;
    location=dir/"Spielzentrale.txt";
    std::fill_n(hub::campus::fav,3,-1);
    std::error_code fileError;
    if(fs::exists(location,fileError)&&(fs::file_size(location,fileError)>131072||fileError||
       GetFileAttributesW(location.c_str())&FILE_ATTRIBUTE_REPARSE_POINT)){readonly=true;return;}
    std::ifstream in(location);
    string line,extra;
    if(!in){
        std::error_code ec;
        if(fs::exists(location,ec)||ec){readonly=true;return;}
        std::ifstream old(dir/"Favoriten.txt");
        for(int i=0;i<3;i++){
            string field;if(!(old>>field))break;
            int k=-1;std::istringstream f(field);
            if(f>>k&&!(f>>extra)&&unsigned(k)<100){insert(user.stars,keyFor(Type(Mode+i),k));hub::campus::fav[i]=k;}
        }
        return; // the original remains intact, including after the first write
    }
    if(!std::getline(in,line)||(line!="NAV_1 0"&&line!="NAV_1 1")){readonly=true;return;}
    user.use=line.back()=='1';
    while(std::getline(in,line)){
        if(line.starts_with("F "))insert(user.stars,line.substr(2));
        if(line.starts_with("R ")&&user.recent.size()<32)insert(user.recent,line.substr(2));
        if(!line.starts_with("S "))continue;
        std::istringstream f(line.substr(2));Setup a;auto& o=a.rules;
        f>>o.rule>>o.stage>>o.lives>>o.seconds>>o.difficulty>>o.frequency>>o.gravity>>o.chaos>>o.hardTour>>o.eventPick>>o.hazards>>o.expanded>>o.modern;
        for(int i=0;i<4;i++)f>>a.seats[i]>>a.heroes[i];
        if(f&&!(f>>extra)&&a.valid())user.setup=a;
    }
    for(int cat=0;cat<3;++cat){
        hub::campus::fav[cat]=-1;
        for(auto& id:user.stars)if(id.starts_with(to_string(Mode+cat)+"."))hub::campus::fav[cat]=std::atoi(id.c_str()+2);
    }
}
void legacy(int cat,int id){
    string code=keyFor(Type(Mode+cat),id);
    std::erase(user.stars,code);user.stars.push_back(code);save();
}
void touch(const string& id){
    auto& r=user.recent;
    std::erase(r,id);r.insert(r.begin(),id);if(r.size()>32)r.pop_back();
}
void remember(){
    if(location.empty()||testBench||course::step>=0||online::inRoom()||customSession||hub::firm::testing)return;
    Setup a;a.rules=opt;
    std::copy_n(mode,4,a.seats);std::copy_n(slot,4,a.heroes);
    if(!a.valid())return;
    user.setup=a;touch(keyFor(Mode,opt.rule));save();
}
void build(){
    catalog.clear();
    auto add=[](Type type,int id,int mask,string name,string detail,string synonyms="",string key=""){
        catalog.push_back({key.empty()?keyFor(type,id):key,language::translate(name),language::translate(detail),
            fold(name+" "+detail+" "+synonyms+" "+language::translate(name)+" "+language::translate(detail)),fold(name),type,id,mask});
    };
    constexpr int quick=1,fight=2,party=4,business=8,life=16,create=32,multi=64,learn=128;
    auto menu=[&](int i,int mask,string aliases=""){add(Menu,i,mask,portal::entries[i/7][i%7],portal::tips[i/7][i%7],aliases);};
    add(Menu,portal::tutorial,quick|learn,tr("Kampftutorial","Combat tutorial"),tr("Grundkurs mit zwölf Übungen","Twelve basic lessons"),"training tutorial lernen");
    menu(0,quick|multi,"lokale Runde local multiplayer duell");
    add(Last,0,quick,tr("Letzte Konfiguration","Last setup"),tr("Letzte lokale Runde im Schichtplan prüfen","Review your last local match in the lobby"));
    add(Favourites,0,quick,title(Stars),tr("F2 fügt hinzu oder entfernt","F2 adds or removes"));
    add(History,0,quick,title(Recent),tr("Letzte Ziele und gespielte Modi","Recent destinations and modes"));
    const int groups[]={0,fight,fight,fight,multi,fight,learn,fight,quick,life,quick,create,create,create,quick,learn,quick,quick,learn,learn,0,
       life,business,life,life,business,create,quick,multi,party,fight,create,life,life,multi,life,life,life,life,party,create,party,life,business,business,life,life,life,quick,life,life,life,party,party,create,life};
    static_assert(std::size(groups)==56);
    for(int i=1;i<56;i++){
        if(i==20)continue; // quit is never a search action
        menu(i,groups[i],i==4?"zuschauer netzraum spectator":i==33?"kaffee forschung":i==26?"mods epmod offline":i==43?"firma leiten management personal":i==52?"sportmanager sport olympiade":i==1?"kampagnen story campaigns":i==2?"turniere tournament":i==25?"koop co-op party":i==34?"acht plätze multiplayer":i==21?"campus leben":"");
    }
    add(Advanced,0,learn,tr("Aufbaukurs","Advanced course"),tr("Stationen 13 bis 24","Lessons 13 to 24"),"kampftutorial");
    add(Input,0,learn,tr("Eingabetest","Input test"),tr("P1 testen • Esc für Gerätewahl","Test P1 • Esc for device selection"),"steuerung testen gamepad controller");
    add(Help,0,learn,tr("Spielhilfe","Game help"),"F1");
    add(Shared,0,multi|business,tr("Gemeinsame Geschäftsführung","Shared management"),tr("Szenarien • externer Dienst erforderlich","Scenarios • external service required"),"vorstand");
    for(int i=0;i<24;i++)add(Company,i,business,hub::campus::board::tabs[i],tr("Konzernzentrale • Lokales Firmenprofil","Management • Local company profile"),
        string("Firma Konzernzentrale ")+(i==2?"Verträge ":i==4?"Kaffee Forschung ":i==18?"Unternehmen":""));
    for(int i=0;i<100;i++){
        string n=to_string(i+1);
        string info=goals[i];
        if(i==29)info=tr("32 Bürostühle im schrumpfenden Kreis","32 office chairs in a shrinking circle");
        if(i==80)info=tr("Drei Pulte bedienen, dann am Tor ausstempeln","Work at three desks, then clock out at the gate");
        if(i==34)info=tr("Gesamtzeit im Trockenen zählt","Total time spent dry counts");
        if(i==81)info=tr("Ein Punkt pro halber Sekunde im Trockenen","One point per half second spent dry");
        add(Mode,i,fight|((i>=Chair&&i!=Story)?party:0),rules[i],info,"modus mode "+n+(i==Practice?" training":i==Classic?" duell":i==Chief||i==Defense?" koop cooperative":""));
        add(Character,i,fight,roles[i].name,roles[i].job+"  •  "+roles[i].special,"figur person character "+n+(i==0?" kaffee klaus":""));
        add(Arena,i,fight,stages[i],tr("Im Schichtplan auswählen","Select in the lobby"),"arena bühne stage "+n);
    }
    for(auto& m:hub::mods::packs){
        string list;
        for(auto& c:m.chapters)if(list.find(rules[c.rule])==string::npos)list+=(list.empty()?"":" / ")+language::translate(rules[c.rule]);
        add(Pack,0,create,m.name+"  •  "+m.author,tr("Offline ohne Wertung • ","Offline unranked • ")+list,"mods epmod","mod:"+to_string(m.author.size())+":"+m.author+m.name);
    }
}

int relevance(const Entry& e,const string& q){
    if(q.empty())return 0;
    if(q==e.primary)return 10000;
    int score=e.primary.starts_with(q)?700:0;
    if(e.type==Character&&e.route==0&&q=="kaffee")score+=790;
    std::istringstream words(q);string w;
    while(words>>w){
        if(w.find_first_not_of("0123456789")==string::npos){
            if(e.type<Mode||e.type>Arena||w!=to_string(e.route+1))return -1;
            score+=500;continue;
        }
        if(e.primary.starts_with(w))score+=130;
        else if(e.primary.find(w)!=string::npos)score+=95;
        else if(e.index.starts_with(w)||e.index.find(" "+w)!=string::npos)score+=55;
        else if(e.index.find(w)!=string::npos)score+=10;
        else return -1;
    }
    return score;
}
void clampView(){
    pos=clamp(pos,0,max(0,int(hits.size())-1));
    top=clamp(top,max(0,pos-rows+1),min(pos,max(0,int(hits.size())-rows)));
}
int findKey(const string& id){
    for(int i=0;i<int(catalog.size());i++)if(catalog[i].id==id)return i;
    return -1;
}
void filter(bool reset=true){
    if(reset)pos=top=0;
    hits.clear();status.clear();
    auto q=fold(query);
    if(!q.empty()){
        vector<std::pair<int,int>> match;
        for(int i=0;i<int(catalog.size());i++){
            int score=relevance(catalog[i],q);
            if(score>=0)match.emplace_back(-score,i);
        }
        std::sort(match.begin(),match.end());
        for(auto& m:match)hits.push_back(m.second);
    }else if(shelf==Stars||shelf==Recent){
        for(auto& id:shelf==Stars?user.stars:user.recent){
            int i=findKey(id);if(i>=0)hits.push_back(i);
        }
    }else{
        for(int i=0;i<int(catalog.size());i++)if(shelf==All||(catalog[i].mask&(1<<shelf)))hits.push_back(i);
    }
    clampView();
}
void focus(bool active){
    if(!win)return;
    if(active)SDL_StartTextInput(win);else SDL_StopTextInput(win);
}
void open(bool back=false){
    if(online::inRoom()||online::panel||scene!=Lobby||hub::panel||atelier::visible||modi::visible||naming||portal::device||bindings::visible||settings::visible||hub::firm::testing||hub::firm::modded||hub::editor::writing)return;
    string id=back&&!hits.empty()?catalog[hits[pos]].id:"";
    if(!back){shelf=Quick;query.clear();pos=top=0;}
    hub::mods::scan();build();filter(false);
    if(!id.empty()){
        auto it=std::find(hits.begin(),hits.end(),findKey(id));
        if(it!=hits.end())pos=int(it-hits.begin());
    }
    clampView();portal::keys.clear();portal::secret=0;
    shown=true;pending=false;keyboard=false;focus(true);
}
void close(bool back){
    focus(false);shown=keyboard=false;pending=back;
}
void resume(){
    if(pending&&portal::visible&&!portal::device)open(true);
}
void text(const string& input){
    if(!shown||input.empty()||query.size()+input.size()>96)return;
    const char* p=input.c_str();
    while(*p){auto c=SDL_StepUTF8(&p,nullptr);if(c<32||c==0xfffd)return;}
    query+=input;filter();
}
void eraseChar(){
    if(query.empty())return;
    size_t i=query.size()-1;
    while(i&&(query[i]&192)==128)--i;
    query.resize(i);filter();
}
void tab(int i){shelf=(i+All+1)%(All+1);query.clear();filter();}
void toggle(const string& id,bool remove=true){
    bool exists=has(user.stars,id);
    if(exists&&remove)std::erase(user.stars,id);
    if(!exists)insert(user.stars,id);
    for(int cat=0;cat<3;cat++){
        int& chosen=hub::campus::fav[cat];
        if(!exists&&id.starts_with(to_string(Mode+cat)+"."))chosen=std::atoi(id.c_str()+2);
        if(exists&&remove&&id==keyFor(Type(Mode+cat),chosen)){
            chosen=-1;
            for(auto& code:user.stars)if(code.starts_with(to_string(Mode+cat)+"."))chosen=std::atoi(code.c_str()+2);
        }
    }
    filter(false);
    status=exists&&remove?tr("Entfernt","Removed"):tr("Gemerkt","Saved");save();
}
void reorder(int direction){
    if(shelf!=Stars||!query.empty()||hits.empty()||pos+direction<0||pos+direction>=int(hits.size()))return;
    auto& a=user.stars;
    auto first=std::find(a.begin(),a.end(),catalog[hits[pos]].id);
    auto second=std::find(a.begin(),a.end(),catalog[hits[pos+direction]].id);
    if(first==a.end()||second==a.end())return;
    std::iter_swap(first,second);pos+=direction;filter(false);save();
}
void activate(bool cpu=false){
    if(hits.empty())return;
    auto e=catalog[hits[pos]];
    if(scene!=Lobby||online::inRoom()||online::panel||hub::panel||hub::firm::testing||hub::firm::modded||hub::editor::writing||naming||atelier::visible||modi::visible){
        status=tr("Nur im lokalen Hauptmenü","Local menu only");return;
    }
    if(e.type==Favourites||e.type==History){tab(e.type==Favourites?Stars:Recent);return;}
    if(e.type==Last){
        if(!user.setup.valid()){status=tr("Erst eine lokale Runde starten","Start a local match first");return;}
        for(int m:user.setup.seats)if(m>=4&&!pads[m-4]){status=tr("Controller anschließen","Connect the controller");return;}
    }
    if((e.type==Company||e.type==Shared)&&(hub::campus::board::protectedFile||hub::firm::bad)){
        status=tr("Lokales, intaktes Firmenprofil erforderlich","Valid local company profile needed");return;
    }
    if(cpu&&(e.type<Mode||e.type>Arena))return;
    touch(e.id);save();
    close(true);
    switch(e.type){
    case Mode: case Character: case Arena:
        if(e.type==Mode)opt.rule=e.route;
        else if(e.type==Character)slot[0]=e.route;
        else opt.stage=e.route;
        portal::dispatch(0);
        if(cpu)startMatch(false,true);
        break;
    case Last:{
        auto& a=user.setup;bool music=opt.music;opt=a.rules;opt.music=music;
        std::copy_n(a.seats,4,mode);std::copy_n(a.heroes,4,slot);portal::dispatch(0);break;
    }
    case Company:case Shared:
        portal::dispatch(43);hub::campus::board::show();
        if(hub::campus::board::open){
            hub::campus::board::selectPage(e.type==Shared?16:e.route);
            if(e.type==Shared)hub::campus::board::row=9;
        }
        break;
    case Pack:
        portal::dispatch(26);
        for(int i=0;i<int(hub::mods::packs.size());i++){
            auto& m=hub::mods::packs[i];
            if("mod:"+to_string(m.author.size())+":"+m.author+m.name==e.id){hub::selection=i;return;}
        }
        hub::note=tr("Mod nicht verfügbar","Mod unavailable");break;
    case Help:portal::dispatch(0);command(SDLK_F1);break;
    case Input:portal::dispatch(portal::tutorial);portal::key(SDLK_F3);break;
    case Advanced:portal::dispatch(portal::tutorial);portal::key(SDLK_F6);break;
    case Menu:portal::dispatch(e.route);break;
    default:break;
    }
}
const string boardKeys[]={"A","B","C","D","E","F","G","H","I","J","K","L","M","N","O","P","Q","R","S","T","U","V","W","X","Y","Z","Ä","Ö","Ü","ß","0","1","2","3","4","5","6","7","8","9","-"," ","⌫","OK"};
void boardPress(){
    if(cell==43)keyboard=false;
    else if(cell==42)eraseChar();
    else text(boardKeys[cell]);
}
void key(SDL_Keycode k){
    if(k==SDLK_BACKSPACE){eraseChar();return;}
    if(k==SDLK_DELETE){query.clear();filter();return;}
    if(k==SDLK_F5){keyboard=!keyboard;return;}
    if(keyboard){
        if(k==SDLK_ESCAPE)keyboard=false;
        if(k==SDLK_RETURN)boardPress();
        cell=(cell+44+(k==SDLK_LEFT?-1:k==SDLK_RIGHT?1:k==SDLK_UP?-11:k==SDLK_DOWN?11:0))%44;
        return;
    }
    if(k==SDLK_ESCAPE){close(false);return;}
    if(k==SDLK_RIGHT||k==SDLK_LEFT||k==SDLK_TAB)tab(shelf+(k==SDLK_LEFT?-1:1));
    else if(k==SDLK_UP||k==SDLK_DOWN||k==SDLK_PAGEUP||k==SDLK_PAGEDOWN){
        pos+=k==SDLK_UP?-1:k==SDLK_DOWN?1:k==SDLK_PAGEUP?-rows:rows;
        clampView();
    }else if(k==SDLK_F2&&!hits.empty())toggle(catalog[hits[pos]].id);
    else if(k==SDLK_F3)tab(Stars);
    else if(k==SDLK_F4){
        user.use=!user.use;
        status=user.use?tr("Start in der Spielzentrale","Start in game hub"):tr("Start im Hauptmenü","Start in main menu");save();
    }else if(k==SDLK_F7||k==SDLK_F8)reorder(k==SDLK_F7?-1:1);
    else if(k==SDLK_RETURN||k==SDLK_F6)activate(k==SDLK_F6);
}
SDL_Keycode button(int id){
    switch(id){
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT:return SDLK_LEFT;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:return SDLK_RIGHT;
    case SDL_GAMEPAD_BUTTON_DPAD_UP:return SDLK_UP;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN:return SDLK_DOWN;
    case SDL_GAMEPAD_BUTTON_SOUTH:return SDLK_RETURN;
    case SDL_GAMEPAD_BUTTON_EAST:case SDL_GAMEPAD_BUTTON_BACK:return SDLK_ESCAPE;
    case SDL_GAMEPAD_BUTTON_NORTH:return SDLK_F2;
    case SDL_GAMEPAD_BUTTON_WEST:return SDLK_F5;
    case SDL_GAMEPAD_BUTTON_START:return SDLK_F4;
    case SDL_GAMEPAD_BUTTON_RIGHT_STICK:return SDLK_F3;
    case SDL_GAMEPAD_BUTTON_LEFT_STICK:return SDLK_BACKSPACE;
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:return shelf==Stars?SDLK_F7:SDLK_PAGEUP;
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:return shelf==Stars?SDLK_F8:SDLK_PAGEDOWN;
    default:return 0;
    }
}

string kind(const Entry& e){
    string s;
    if(e.type==Mode)s=tr("Modus","Mode");
    if(e.type==Character)s=tr("Figur","Fighter");
    if(e.type==Arena)s=tr("Arena","Stage");
    if(!s.empty())return s+" "+to_string(e.route+1);
    if(e.type==Pack)return "Mod";
    if(e.type==Company)return tr("Konzern","Company");
    return tr("Menü","Menu");
}
void draw(){
    const C navy=0x263850;
    box(0,0,1280,720,ink);
    label(tr("Spielzentrale","Game hub"),176,49,32,gold,1,0,305);
    box(344,20,670,60,navy);
    label(query.empty()?tr("Tippe für globale Suche   |   F5 / X   Tastatur","Type to search   |   F5 / X   Keyboard"):query+"  |",679,49,21,milk,1,0,636,false);
    box(1033,20,222,60,red);label(tr("Esc / B   Zurück","Esc / B   Back"),1144,49,20,milk,1);
    for(int i=0;i<=All;i++){
        bool selected=i==(query.empty()?shelf:All);
        box(26,104+i*46,295,41,selected?gold:navy);
        label(title(i),174,124+i*46,19,selected?ink:milk,1,0,272);
    }
    label(to_string(hits.empty()?0:pos+1)+" / "+to_string(hits.size()),432,114,17,pale,1);
    label(status.empty()?(shelf==Stars&&query.empty()?tr("F7 / F8 oder LB / RB   Reihenfolge","F7 / F8 or LB / RB   Reorder"):tr("Enter / A   Öffnen     •     Bild ↑ ↓ / LB RB   Blättern","Enter / A   Open     •     PgUp PgDn / LB RB   Page")):status,855,114,18,gold,1,0,716);
    for(int i=top;i<min(top+rows,int(hits.size()));i++){
        auto& e=catalog[hits[i]];int y=140+66*(i-top);
        box(344,y,911,61,i==pos?gold:navy);
        C fg=i==pos?ink:milk;
        label(kind(e),417,y+30,17,fg,1,0,129);
        label(e.name,830,y+17,21,fg,1,0,684);
        label(e.detail,830,y+45,16,i==pos?ink:pale,1,0,684);
        label(has(user.stars,e.id)?"★":"☆",1211,y+30,25,fg,1);
    }
    if(hits.empty())label(query.empty()?tr("Noch keine Einträge","No entries yet"):tr("Keine Treffer   •   Rücktaste korrigiert, Entf leert","No results   •   Backspace edits, Delete clears"),795,345,23,milk,1,0,852);
    string actions[]={"F2 / Y   ★ + / −","F3 / RS   "+title(Stars),"F4 / Start   "+tr("Startansicht","Start view")+"   "+(user.use?"★":"○"),tr("Entf   Leeren","Del   Clear")};
    for(int j=0;j<4;j++){
        box(26+310*j,632,299,62,navy);
        label(actions[j],175+310*j,663,19,gold,1,0,270);
    }
    if(shelf==Stars&&query.empty()){
        box(1134,96,59,39,navy);box(1196,96,59,39,navy);
        label("↑",1164,115,22,milk,1);label("↓",1225,115,22,milk,1);
    }
    if(!keyboard)return;
    box(25,96,1230,599,ink);box(34,112,1212,539,navy);
    label(tr("Steuerkreuz + A   Zeichen     •     LS   Löschen     •     B   Fertig","D-pad + A   Type     •     LS   Erase     •     B   Done"),640,165,22,milk,1);
    for(int i=0;i<44;i++){
        int x=62+(i%11)*106,y=217+(i/11)*98;
        box(x,y,96,86,i==cell?gold:ink);
        label(i==41?"␣":boardKeys[i],x+48,y+43,29,i==cell?ink:milk,1);
    }
}
void click(float x,float y,int button){
    if(y>=20&&y<80&&x>=1033){key(SDLK_ESCAPE);return;}
    if(keyboard){
        if(x>=62&&x<1228&&y>=217&&y<609){cell=int((x-62)/106)+11*int((y-217)/98);boardPress();}
        return;
    }
    if(y>=20&&y<80&&x>=344&&x<1014){keyboard=true;return;}
    if(x>=1134&&x<1255&&y>=96&&y<135&&shelf==Stars){reorder(x<1196?-1:1);return;}
    if(x>=26&&x<321&&y>=104&&y<610){tab(int((y-104)/46));return;}
    if(x>=26&&x<1266&&y>=632&&y<694){
        SDL_Keycode buttons[]={SDLK_F2,SDLK_F3,SDLK_F4,SDLK_DELETE};
        key(buttons[int((x-26)/310)]);return;
    }
    if(x>=344&&x<1255&&y>=140&&y<602){
        int index=top+int((y-140)/66);
        if(index>=int(hits.size()))return;
        pos=index;
        if(x>=1176||button==SDL_BUTTON_RIGHT)key(SDLK_F2);else activate();
    }
}
}
