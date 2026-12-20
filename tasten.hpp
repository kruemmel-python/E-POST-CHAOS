#pragma once
namespace bindings {
// Two keyboard layouts, one keyboard talk key and one shared pad layout.
constexpr int talk=14,padStart=15,lt=100,rt=101;
using Layout=std::array<int,21>;
const Layout standard={
    SDL_SCANCODE_A,SDL_SCANCODE_D,SDL_SCANCODE_W,SDL_SCANCODE_F,SDL_SCANCODE_G,SDL_SCANCODE_H,SDL_SCANCODE_S,
    SDL_SCANCODE_LEFT,SDL_SCANCODE_RIGHT,SDL_SCANCODE_UP,SDL_SCANCODE_K,SDL_SCANCODE_L,SDL_SCANCODE_J,SDL_SCANCODE_DOWN,
    SDL_SCANCODE_C,SDL_GAMEPAD_BUTTON_SOUTH,SDL_GAMEPAD_BUTTON_WEST,SDL_GAMEPAD_BUTTON_NORTH,
    SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,SDL_GAMEPAD_BUTTON_EAST,lt
};
Layout current=standard,draft=standard;
const string actions[]={"Nach links","Nach rechts","Springen","Angriff","Spezial","Ladeschlag","Blocken","Sprechtaste"};
bool visible=false,waiting=false;
int col=0,row=0;
string hint;
std::filesystem::path file;
int index(int x,int y){
    if(x==2)return y<2?-1:padStart+y-2;
    return y==7?talk:x*7+y;
}
string name(int id,int k){
    if(id<0)return "Stick / Steuerkreuz";
    if(id>=padStart){
        switch(k){
            case SDL_GAMEPAD_BUTTON_SOUTH:return "A";
            case SDL_GAMEPAD_BUTTON_EAST:return "B";
            case SDL_GAMEPAD_BUTTON_WEST:return "X";
            case SDL_GAMEPAD_BUTTON_NORTH:return "Y";
            case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:return "LB";
            case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:return "RB";
            case SDL_GAMEPAD_BUTTON_LEFT_STICK:return "LS";
            case SDL_GAMEPAD_BUTTON_RIGHT_STICK:return "RS";
            case lt:return "LT";case rt:return "RT";default:return "";
        }
    }
    switch(k){
        case SDL_SCANCODE_LEFT:return "Links";case SDL_SCANCODE_RIGHT:return "Rechts";
        case SDL_SCANCODE_UP:return "Oben";case SDL_SCANCODE_DOWN:return "Unten";
        case SDL_SCANCODE_SPACE:return "Leertaste";case SDL_SCANCODE_LSHIFT:return "Umschalt links";
        case SDL_SCANCODE_RSHIFT:return "Umschalt rechts";
        default:break;
    }
    auto scan=SDL_Scancode(k);
    auto label=SDL_GetKeyName(SDL_GetKeyFromScancode(scan,SDL_KMOD_NONE,false));
    return label&&*label?label:SDL_GetScancodeName(scan);
}
string caption(int id){return name(id,current[id]);}
string ptt(){return caption(talk)+" oder "+caption(20);}
bool allowed(int id,int k){
    if(id>=padStart){
        if(id==20&&k!=lt&&k!=rt&&k!=SDL_GAMEPAD_BUTTON_LEFT_STICK&&k!=SDL_GAMEPAD_BUTTON_RIGHT_STICK)return false;
        return !name(id,k).empty();
    }
    if(!((k>=SDL_SCANCODE_A&&k<=SDL_SCANCODE_0)||(k>=SDL_SCANCODE_SPACE&&k<=SDL_SCANCODE_SLASH)||
         (k>=SDL_SCANCODE_INSERT&&k<=SDL_SCANCODE_UP)||(k>=SDL_SCANCODE_KP_DIVIDE&&k<=SDL_SCANCODE_NONUSBACKSLASH)||
         k==SDL_SCANCODE_LSHIFT||k==SDL_SCANCODE_RSHIFT||k==SDL_SCANCODE_LCTRL||k==SDL_SCANCODE_RCTRL))return false;
    auto sym=SDL_GetKeyFromScancode(SDL_Scancode(k),SDL_KMOD_NONE,false);
    if(!sym)sym=SDL_GetKeyFromScancode(SDL_Scancode(k),SDL_KMOD_NONE,true);
    if(k==SDL_SCANCODE_KP_ENTER||sym==SDLK_M||sym==SDLK_V||sym==SDLK_P||sym==SDLK_R||sym==SDLK_T||sym==SDLK_I)return false;
    if(id==talk){
        if(k>=SDL_SCANCODE_1&&k<=SDL_SCANCODE_0)return false;
        if(k>=SDL_SCANCODE_LEFT&&k<=SDL_SCANCODE_UP)return false;
        if(k==SDL_SCANCODE_RIGHT||k==SDL_SCANCODE_SPACE||k==SDL_SCANCODE_LCTRL||k==SDL_SCANCODE_RCTRL)return false;
        if(sym==SDLK_A||sym==SDLK_D||sym==SDLK_S||sym==SDLK_W||sym==SDLK_E||sym==SDLK_Q)return false;
    }
    return true;
}
bool valid(const Layout& keys){
    for(int i=0;i<int(keys.size());i++){
        if(!allowed(i,keys[i]))return false;
        for(int j=i<padStart?0:padStart;j<i;j++)if(keys[i]==keys[j])return false;
    }
    return true;
}
bool practiceInfo=false,showHints=true,showInputs=false;
int ticks=5;
void loadCombat(){
    combatBuffer=5;combatHints=true;practiceInfo=false;
    if(saveFile.empty())return;
    std::ifstream in(saveFile.parent_path()/"Kampfhilfe.txt");
    int n,h,v;string tag,tail;
    if(in>>tag>>n>>h>>v&&tag=="EPC_INPUT_1"&&n>=0&&n<=8&&h>=0&&h<=1&&v>=0&&v<=1&&!(in>>tail)){
        combatBuffer=n;combatHints=h;practiceInfo=v;
    }
}
bool saveCombat(){
    if(!file.empty()&&!saveFile.empty()&&(ticks!=combatBuffer||showHints!=combatHints||showInputs!=practiceInfo)){
        auto path=saveFile.parent_path()/"Kampfhilfe.txt";auto temp=path;temp+=".tmp";
        std::ofstream out(temp);out<<"EPC_INPUT_1 "<<ticks<<" "<<showHints<<" "<<showInputs<<std::endl;out.close();
        if(!out||!MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING))return false;
        preferencesBackup::remember(path);
    }
    combatBuffer=ticks;combatHints=showHints;practiceInfo=showInputs;
    edge::reset();return true;
}
void load(){
    auto decode=[](){
        std::ifstream in(file);Layout keys{};string header;
        if(!(in>>header)||header!="EPOST_KEYS_1")return false;
        for(int& k:keys)if(!(in>>k))return false;
        if(!valid(keys)||in>>header)return false;
        current=keys;return true;
    };
    if(!decode()&&!file.empty()&&preferencesBackup::recover(file))decode();
}
bool save(){
    if(!valid(draft)){hint="Belegung ungültig. Bitte Tasten prüfen.";return false;}
    if(!file.empty()){
        auto temp=file;temp+=".tmp";
        std::ofstream out(temp);out<<"EPOST_KEYS_1";
        for(int k:draft)out<<" "<<k;
        out<<"\n";out.close();
        if(!out||!MoveFileExW(temp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING)){
            hint="Speichern fehlgeschlagen. Prüfe deinen Profilordner.";return false;
        }
    }
    if(!file.empty())preferencesBackup::remember(file);
    if(!saveCombat()){hint=language::english?"Cannot save combat options":"Kampfhilfen konnten nicht gespeichert werden";return false;}
    current=draft;visible=waiting=false;
    info(file.empty()?"Tasten für diese Sitzung übernommen":"Tasten gespeichert");return true;
}
void open(){
    ticks=combatBuffer;showHints=combatHints;showInputs=practiceInfo;
    visible=true;waiting=false;draft=current;row=col=0;hint.clear();until=0;
}
void assign(int key,bool gamepad){
    int id=index(col,row);
    if(id<0||!waiting||(id>=padStart)!=gamepad)return;
    if(!allowed(id,key)){
        hint=gamepad?(id==20?"Zum Sprechen LT, RT, LS oder RS wählen.":"Wähle A, B, X, Y, LB, RB, LT, RT, LS oder RS."):"Taste reserviert. Wähle eine andere Taste oder drücke Esc.";
        return;
    }
    int other=-1;
    for(int i=gamepad?padStart:0;i<(gamepad?int(draft.size()):padStart);i++)
        if(i!=id&&draft[i]==key)other=i;
    if(other>=0&&!allowed(other,draft[id])){
        hint="Bitte zuerst die Sprechtaste auf einen freien Platz legen.";return;
    }
    if(other>=0){
        hint="Getauscht mit "+string(gamepad?"Gamepad":other==talk?"Sprachchat":other<7?"Tastatur 1":"Tastatur 2");
        if(other!=talk)hint+=" / "+actions[gamepad?other-padStart+2:other%7];
        draft[other]=draft[id];
    }else hint="Neue Belegung mit F2 speichern.";
    draft[id]=key;waiting=false;
}
void key(SDL_Keycode k,SDL_Scancode sc=SDL_SCANCODE_UNKNOWN){
    if(k==SDLK_ESCAPE){
        if(waiting){waiting=false;hint.clear();}else visible=false;
        return;
    }
    if(waiting){if(sc!=SDL_SCANCODE_UNKNOWN)assign(int(sc),false);return;}
    if(k==SDLK_F4){ticks=(ticks+1)%9;return;}
    if(k==SDLK_F5){showHints=!showHints;return;}
    if(k==SDLK_F6){showInputs=!showInputs;return;}
    if(k==SDLK_F2){save();return;}
    if(k==SDLK_DELETE){draft=standard;ticks=5;showHints=true;showInputs=false;hint="Standard geladen. F2 übernimmt die Änderung.";return;}
    if(k==SDLK_UP||k==SDLK_DOWN)row=(row+(k==SDLK_UP?7:1))%8;
    if(k==SDLK_LEFT||k==SDLK_RIGHT)col=(col+(k==SDLK_LEFT?2:1))%3;
    if(k==SDLK_RETURN||k==SDLK_KP_ENTER){
        waiting=index(col,row)>=0;hint=waiting?"":"Stick und Steuerkreuz bleiben fest belegt.";
    }
}
void click(float x,float y){
    if(!waiting&&y>=542&&y<579&&x>=88&&x<1192){key(x<456?SDLK_F4:x<824?SDLK_F5:SDLK_F6);return;}
    if(y>=616&&y<=682){
        if(x>=92&&x<420)key(SDLK_ESCAPE);
        else if(x>=469&&x<811){waiting=false;key(SDLK_DELETE);}
        else if(x>=864&&x<1190){waiting=false;save();}
        return;
    }
    if(y<172||y>=540||x<368||x>=1178)return;
    col=int(x-368)/270;row=int(y-172)/46;
    waiting=false;key(SDLK_RETURN);
}
Keys keyboard(int n,const bool* state){
    auto b=[&](int i){return state[current[7*n+i]];};
    return {b(1)-b(0),b(2),b(3),b(4),b(6),b(5)};
}
bool padKey(SDL_Gamepad* pad,int k){
    if(k==lt||k==rt)return SDL_GetGamepadAxis(pad,k==lt?SDL_GAMEPAD_AXIS_LEFT_TRIGGER:SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)>16000;
    return SDL_GetGamepadButton(pad,SDL_GamepadButton(k));
}
void draw(){
    box(0,0,1280,720,ink);
    for(int j=0;j<20;j++)stripe(-280+103*j,0,47,720,0x1c2039,260);
    stripe(-18,34,270,44,gold);label("F12   /   STEUERUNG",117,55,20,ink,1);
    label("TASTENBELEGUNG",640,61,55,milk);
    label("Wähle ein Feld und drücke die neue Taste. Belegte Tasten werden getauscht.",640,106,18,pale,1);
    for(int i=0;i<3;i++)label(i==2?"GAMEPAD":"TASTATUR "+to_string(i+1),502+270*i,147,21,gold,1);
    for(int j=0;j<8;j++){
        float y=172+46*j;
        box(99,y,260,41,0x303451);label(actions[j],229,y+20,20,milk,1);
        for(int i=0;i<3;i++){
            if(j==7&&i==1)continue;
            int id=index(i,j);bool selected=index(col,row)==id&&id>=0;
            float w=(j==7&&i==0)?529:259,x=371+270*i;
            C c=selected?(waiting?0x45efcb:gold):id<0?0x20243b:0x394263;
            box(x,y,w,41,c);
            string text=selected&&waiting?(i==2?"Pad-Taste drücken":"Taste drücken"):
                id<0?"Stick / Steuerkreuz":name(id,draft[id]);
            if(j==7&&i==0&&!waiting)text+="   /   beide Tastaturen";
            label(text,x+w/2,y+20,19,selected?ink:id<0?pale:milk,1,0,w-16);
        }
    }
    string note=hint.empty()?(waiting?"Esc / Back bricht die Eingabe ab.":"Pfeile + Enter / A oder Mausklick   •   Esc / B verwirft Änderungen."):hint;
    bool en=language::english;
    string options[]={
        string(en?"F4 / LB   Buffer ":"F4 / LB   Puffer ")+to_string(ticks)+(en?"   Online 5":"   Online 5"),
        string(en?"F5 / RB   HUD ":"F5 / RB   Kampfhilfe ")+(showHints?(en?"on":"an"):(en?"off":"aus")),
        string(en?"F6 / X   Practice input ":"F6 / X   Trainingseingabe ")+(showInputs?(en?"on":"an"):(en?"off":"aus"))};
    for(int j=0;j<3;j++){
        box(88+368*j,542,364,36,0x303451);
        label(options[j],270+368*j,560,18,gold,1,0,345);
    }
    label(note,640,596,18,0x45efcb,1,0,1120);
    for(int i=0;i<3;i++){
        stripe(88+i*383,620,322,56,i==2?gold:0x393e60);
        label(i==0?(waiting?"Esc / Back   Abbrechen":"Esc / B   Zurück"):i==1?"Entf / Y   Standard":"F2 / Start   Speichern",254+i*383,647,21,i==2?ink:milk,1);
    }
}
}
