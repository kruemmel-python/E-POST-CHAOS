#pragma once
// Included inside hub::campus::control. All diagnostics are local and opt-in.
namespace studio180 {
bool shown=false,tracking=false,issuesOnly=false;
int locale=0,cursor=0,broken=0,duplicates=0,missing=0,badSlots=0,checked=0;
string message;
vector<unsigned> unsupported;
bool glyphChecked=false;
struct Entry {string id,source,target,problem;};
struct Sample {string id,source,target;float x,y,w,limit;int size;};
vector<Entry> rows;
vector<int> view;
vector<Sample> samples;
std::unordered_map<string,int> overflows;
using Catalog=std::unordered_map<string,string>;
string unescape(const string& s){
    string value;
    for(size_t i=0;i<s.size();i++){
        if(s[i]=='\\'&&i+1<s.size()){
            char c=s[++i];value+=c=='s'?' ':c=='n'?'\n':c=='t'?'\t':c=='r'?'\r':c;
        }else value+=s[i];
    }
    return value;
}
Catalog read(const std::filesystem::path& path){
    std::ifstream in(path);Catalog out;
    if(!in){++broken;return out;}
    string line;
    while(std::getline(in,line)){
        if(line.starts_with("\xEF\xBB\xBF"))line.erase(0,3);
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        size_t first=line.find_first_not_of(" \t");
        if(first==string::npos||line[first]=='#'||line.compare(first,5,"@meta")==0)continue;
        auto colon=line.find(':',first);
        if(colon==string::npos){++broken;continue;}
        auto key=line.substr(first,min(colon,line.find_first_of("( \t",first))-first);
        if(key.size()<16||key.substr(0,16).find_first_not_of("0123456789abcdefABCDEF")!=string::npos||
            (key.size()>16&&(key[16]!='{'||key.back()!='}'))){++broken;continue;}
        for(auto& c:key)if(c>='A'&&c<='Z')c+='a'-'A';
        auto text=line.find_first_not_of(" \t",colon+1);
        if(!out.emplace(key,text==string::npos?"":unescape(line.substr(text))).second)++duplicates;
    }
    if(in.bad()||out.empty())++broken;
    return out;
}
vector<string> slots(const string& s){
    vector<string> ids;
    for(size_t i=0;i+1<s.size();i++)if(s[i]=='%'){
        auto j=i+1;if(s[j]=='%'){i=j;continue;}
        while(j<s.size()&&s[j]>='0'&&s[j]<='9')++j;
        if(j>i+1){ids.push_back(s.substr(i+1,j-i-1));i=j-1;}
    }
    std::sort(ids.begin(),ids.end());return ids;
}
string visible(const string& s){
    string text;
    for(size_t i=0;i<s.size();i++){
        char c=s[i];if((c=='@'||c=='%')&&i+1<s.size()&&s[i+1]==c)++i;
        text+=(c=='\n'||c=='\r'||c=='\t')?' ':c;
    }
    return text;
}
void filter(){
    cursor=0;view.clear();
    for(size_t i=0;i<rows.size();i++)if(!issuesOnly||!rows[i].problem.empty())view.push_back(int(i));
}
void scan(){
    broken=duplicates=missing=badSlots=checked=0;
    rows.clear();message.clear();unsupported.clear();glyphChecked=false;
    const auto dir=language::localeFolder();
    auto source=read(dir/"de-DE.txt");
    auto target=locale?read(dir/(string(language::localeCodes[locale])+".txt")):source;
    for(auto& [id,s]:source){
        auto it=target.find(id);
        bool absent=it==target.end()||it->second.empty();
        string reason;
        if(absent){++missing;reason="Fehlt";}
        else if(slots(s)!=slots(it->second)){++badSlots;reason="Platzhalter";}
        else ++checked;
        rows.push_back({id,s,absent?"":it->second,reason});
        if(it!=target.end())target.erase(it);
    }
    for(auto& [id,s]:target)rows.push_back({id,"",s,"Zusatz"});
    std::sort(rows.begin(),rows.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    filter();
}
void capture(const string& src,const string& dst,float x,float y,float width,float limit,int size){
    if(shown)return;
    if(width>limit&&overflows.size()<10000){
        string key=string(language::localeCodes[language::localeIndex()])+";"+epci18n::token(src);
        overflows[key]=max(overflows[key],int(std::ceil(width-limit)));
    }
    if((SDL_GetModState()&SDL_KMOD_CTRL)&&samples.size()<512)
        samples.push_back({epci18n::token(src),src,dst,x,y,width,limit,size});
}
void inspectFrame(){
    if(!tracking||samples.empty())return;
    if(win&&!shown&&(SDL_GetModState()&SDL_KMOD_CTRL)){
        float x,y;SDL_GetMouseState(&x,&y);SDL_RenderCoordinatesFromWindow(r,x,y,&x,&y);
        for(auto it=samples.rbegin();it!=samples.rend();++it){
            auto& m=*it;
            if(std::abs(m.x-x)>min(m.w,m.limit)/2||std::abs(m.y-y)>m.size*.7f)continue;
            int top=y>360?28:565;
            box(100,top,1080,125,0x10182a);
            label(string(language::localeCodes[language::localeIndex()])+".txt   /   "+m.id+
                  "    •    "+to_string(int(m.w))+" / "+to_string(int(m.limit))+" px",
                  640,top+24,19,m.w>m.limit?orange:teal,1,0,1030,false);
            label(m.source,640,top+61,20,milk,1,0,1030,false);
            label(m.target,640,top+98,20,gold,1,0,1030,false);
            break;
        }
    }
    samples.clear();
}
void close(){shown=false;rows.clear();view.clear();samples.clear();}
// A conservative font-coverage check for installed UI fonts. Shaping still
// depends on the renderer and needs a visual check for each writing system.
void glyphs(){
    unsupported.clear();glyphChecked=false;
    vector<bool> seen(65536);
    for(auto& row:rows){
        if(row.target.empty())continue;
        auto text=visible(row.target);
        std::wstring chars(text.size(),L' ');
        int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,text.data(),int(text.size()),chars.data(),int(chars.size()));
        if(!n){message="Ungültiges UTF-8";return;}
        for(int j=0;j<n;j++)if(chars[j]>=32)seen[chars[j]]=true;
    }
    std::wstring chars;for(size_t i=32;i<seen.size();i++)if(seen[i])chars+=wchar_t(i);
    if(chars.empty()){message="Keine Treffer";return;}
    HDC dc=CreateCompatibleDC(nullptr);
    if(!dc){message="Prüfung fehlgeschlagen";return;}
    vector<WORD> indices(chars.size());int tested=0;
    for(auto face:{L"Segoe UI",L"Segoe UI Symbol",L"Arial",L"Microsoft YaHei",L"Malgun Gothic",L"MS Gothic"}){
        HFONT font=CreateFontW(-40,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,0,0,face);
        if(!font)continue;
        auto prev=SelectObject(dc,font);
        if(GetGlyphIndicesW(dc,chars.data(),int(chars.size()),indices.data(),GGI_MARK_NONEXISTING_GLYPHS)!=GDI_ERROR){
            ++tested;
            for(size_t j=0;j<chars.size();j++)if(indices[j]&&indices[j]!=0xffff)seen[chars[j]]=false;
        }
        SelectObject(dc,prev);DeleteObject(font);
    }
    DeleteDC(dc);
    if(!tested){message="Prüfung fehlgeschlagen";return;}
    for(wchar_t c:chars)if(seen[c])unsupported.push_back(c);
    glyphChecked=true;message="UTF-16   /   "+to_string(chars.size()-unsupported.size())+" / "+to_string(chars.size())+"   •   F6 CSV";
}
void report(){
    if(saveFile.empty()){message="Kein Profil";return;}
    std::ofstream out(saveFile.parent_path()/"KR-Sprachen.csv");
    out<<"locale;token;state;excess_px\n";
    for(auto& item:rows)out<<language::localeCodes[locale]<<';'<<item.id<<';'<<(item.problem.empty()?"OK":item.problem)<<";\n";
    for(auto& [id,pixels]:overflows)out<<id<<";WIDTH;"<<pixels<<'\n';
    if(glyphChecked){
        out<<language::localeCodes[locale]<<";UTF-16;MISSING_"<<unsupported.size()<<";\n";
        for(unsigned c:unsupported)out<<language::localeCodes[locale]<<";0x"<<std::hex<<c<<std::dec<<";GLYPH;\n";
    }
    out.close();message=out?"KR-Sprachen.csv":"Export fehlgeschlagen";
}
void key(SDL_Keycode k,int h,int v){
    if(!shown){shown=true;locale=language::localeIndex();issuesOnly=false;scan();return;}
    if(k==SDLK_ESCAPE||k==SDLK_F4){close();return;}
    if(h){locale=(locale+20+h)%20;scan();return;}
    if(k==SDLK_TAB){issuesOnly=!issuesOnly;filter();return;}
    if(k==SDLK_F5){
        bool ok=language::setLocale(language::localeIndex());scan();
        if(!ok)message="Sprachdatei fehlt oder ist beschädigt";
        return;
    }
    if(k==SDLK_F6){report();return;}
    if(k==SDLK_F7){glyphs();return;}
    if(k==SDLK_F2){
        tracking=!tracking;samples.clear();language::inspect=tracking?capture:nullptr;
        if(tracking)overflows.clear();
        return;
    }
    if(view.empty())return;
    if(k==SDLK_PAGEUP)v=-9;
    if(k==SDLK_PAGEDOWN)v=9;
    int count=int(view.size());
    cursor=((cursor+v)%count+count)%count;
    if(k==SDLK_HOME)cursor=0;
    if(k==SDLK_END)cursor=count-1;
}

void click(float x,float y){
    if(y>=15&&y<61){
        if(x>=1080)key(SDLK_ESCAPE,0,0);
        else if(x>=455&&x<1040)key(0,x<748?-1:1,0);
    }
    if(y>=158&&y<482&&x>=36&&x<1244){
        int n=cursor/9*9+int(y-158)/36;
        if(n<int(view.size()))cursor=n;
    }
    if(y>=644&&y<695&&x>=36&&x<1244){
        SDL_Keycode controls[]={SDLK_TAB,SDLK_PAGEUP,SDLK_PAGEDOWN,SDLK_F2,SDLK_F5,SDLK_F6,SDLK_F7};
        key(controls[int(x-36)/173],0,0);
    }
}
void draw(){
    auto text=[](string s,int x,int y,int size,C color,int width,bool localize=true){label(s,x,y,size,color,1,0,width,localize);};
    box(0,0,1280,720,0x10182a);
    box(0,0,1280,74,0x182940);
    text("KR Localization Studio",228,38,28,gold,378,false);
    box(455,15,585,46,slate);
    text("‹",482,38,30,milk,42,false);text("›",1010,38,30,milk,42,false);
    text(string(language::localeNames[locale])+"   /   "+language::localeCodes[locale],747,38,22,teal,462,false);
    box(1080,15,166,46,0xab3746);text("Esc   Zurück",1163,38,18,milk,146);
    const string fields[]={"Geprüft","Fehlt","Platzhalter","Doppelt","Dateifehler","Breite"};
    const string values[]={to_string(checked)+" / "+to_string(checked+missing+badSlots),to_string(missing),to_string(badSlots),
        to_string(duplicates),to_string(broken),to_string(overflows.size())};
    for(int i=0;i<6;i++){
        int x=133+i*202;box(x-97,82,194,61,slate);
        text(fields[i],x,98,17,dim,179);
        text(values[i],x,125,20,i==0?teal:values[i]=="0"?milk:orange,179,false);
    }
    for(int j=0;j<9;j++){
        int n=cursor/9*9+j,y=158+36*j;
        if(n>=int(view.size()))break;
        auto& row=rows[view[n]];
        bool on=n==cursor;C col=on?ink:milk;
        box(36,y,1208,33,on?gold:slate);
        text(row.id,156,y+16,16,on?ink:dim,229,false);
        text(visible(row.source),473,y+16,16,col,380,false);
        text(visible(row.target),871,y+16,16,col,392,false);
        text(row.problem.empty()?"OK":row.problem,1157,y+16,16,on?ink:row.problem.empty()?teal:orange,161);
    }
    box(36,490,1208,92,0x182940);
    if(!view.empty()){
        auto& row=rows[view[cursor]];
        text("de-DE",114,514,17,dim,128,false);
        text(visible(row.source),707,514,21,milk,1040,false);
        text(language::localeCodes[locale],114,557,17,dim,128,false);
        text(visible(row.target),707,557,21,teal,1040,false);
    }else text("Keine Treffer",640,535,20,pale,1120);
    text(to_string(view.empty()?0:cursor+1)+" / "+to_string(view.size()),151,613,18,gold,216,false);
    text(!message.empty()?message:tracking?"Strg halten und auf einen Text zeigen":"← →   Sprache     ↑ ↓   Text",738,613,18,milk,945);
    const string actions[]={issuesOnly?"Tab   Alle":"Tab   Fehler","Bild ↑","Bild ↓",tracking?"F2   Stopp":"F2   Prüfen","F5   Laden","F6   Export","F7   Zeichen"};
    for(int i=0;i<7;i++){
        box(36+i*173,644,169,51,i==3&&tracking?teal:slate);
        text(actions[i],120+i*173,669,17,i==3&&tracking?ink:milk,156);
    }
}
}
