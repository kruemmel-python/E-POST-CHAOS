#pragma once
namespace studio {
namespace fs=std::filesystem;
struct Sequence {
    vector<string> frames;
    vector<int> cuts;
    int hits=0,falls=0,id=-1,combo=0;
} tape;
int slotId=0,index=0,speed=2,remaining=0;
float cx=640,cy=360,zoom=1,phase=0;
bool highlight=false,playing=false,supercut=false,hide=false,photo=false,loaded=false;
const float rates[]={.25f,.5f,1,1.5f,2};
string message;
fs::path location(){return saveFile.parent_path()/("Film-"+to_string(slotId+1)+".epcr");}
void record(){
    if(!portal::enabled||online::client()||scene!=Round||course::step>=0||testBench)return;
    if(tape.id!=desk::sheet.id||loaded){tape={};loaded=highlight=false;tape.id=desk::sheet.id;}
    if(frame<0||(frame&1)||tape.frames.size()>=54000)return;
    int n=int(tape.frames.size()),hits=0,falls=0;
    for(auto s:run.stats){hits+=s.hits;falls+=s.falls;}
    int chain=0;for(auto& f:p)if(f.mode)chain=max(chain,f.chain);
    bool peak=chain>tape.combo&&chain>=3;tape.combo=max(tape.combo,chain);
    if((peak||falls>tape.falls||hits>=tape.hits+6)&&(tape.cuts.empty()||n-tape.cuts.back()>86)){
        tape.cuts.push_back(n);tape.hits=hits;
    }
    tape.falls=falls;
    tape.frames.push_back(online::makeView(-1,true));
}
bool save(fs::path path={}){
    if(saveFile.empty()||tape.frames.empty())return false;
    if(path.empty())path=location();
    auto tmp=path;tmp+=".tmp";
    std::ofstream out(tmp,std::ios::binary);
    out<<"EPC14 "<<tape.frames.size()<<" "<<tape.cuts.size()<<"\n";
    for(auto n:tape.cuts)out<<n<<"\n";
    for(auto& line:tape.frames){
        out<<line.size()<<"\n";out.write(line.data(),line.size());
    }
    out.close();
    if(!out)return false;
    std::error_code ec;
    auto bak=path;bak+=".bak";
    if(fs::exists(path,ec)&&!CopyFileW(path.c_str(),bak.c_str(),FALSE))return false;
    return MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
// Only drawing data is decoded. Preserve the active roster, options and run even on failure.
struct Restore {
    Options opts=opt;
    State state=scene;
    Snapshot data{};
    desk::Sheet sheet=desk::sheet;
    council::Panel panel=council::panel;
    int modes[4],ids[4],r0=rule,s0=stage,c0=chapter,w0=winner,l0=limit,a0=autoNext,rp=online::replayPercent;
    bool quiet=muted;
    Restore(){snapshot(data);std::copy_n(mode,4,modes);std::copy_n(slot,4,ids);muted=true;}
    ~Restore(){
        muted=quiet;opt=opts;scene=state;project(data);desk::sheet=sheet;council::panel=panel;
        std::copy_n(modes,4,mode);std::copy_n(ids,4,slot);
        rule=r0;stage=s0;chapter=c0;winner=w0;limit=l0;autoNext=a0;online::replayPercent=rp;
    }
};
bool load(fs::path path={}){
    if(path.empty())path=location();
    std::error_code ec;
    if(fs::file_size(path,ec)>180000000||ec)return false;
    Restore guard;
    std::ifstream in(path,std::ios::binary);Sequence next;int n,h;string magic;
    string tag;
    if(!(in>>tag)||(tag!="EPC8"&&tag!="EPC9"&&tag!="EPC10"&&tag!="EPC11"&&tag!="EPC12"&&tag!="EPC13"&&tag!="EPC14")||!(in>>n>>h)||n<=0||n>54000||h<0||h>n)return false;
    for(int j=0;j<h;j++){int pos;if(!(in>>pos)||pos<0||pos>=n||(!next.cuts.empty()&&pos<=next.cuts.back()))return false;next.cuts.push_back(pos);}
    for(int j=0;j<n;j++){
        int len;
        if(!(in>>len)||len<4||len>16384||in.get()!='\n')return false;
        string s(len,0);
        if(!in.read(s.data(),len)||!online::loadReplayView(s)||scene!=Round)return false;
        next.frames.push_back(std::move(s));
    }
    if(in.peek()!=EOF)return false;
    loaded=true;highlight=false;tape=std::move(next);index=0;phase=0;playing=supercut=false;return true;
}
bool loadHighlight(const fs::path& path){
    if(remaining||!load(path))return false;
    highlight=true;hide=photo=false;message.clear();
    zoom=1;cx=640;cy=360;
    return true;
}
// AVI 1.0, single silent 24-bit DIB stream. No codec or external process required.
struct Clip {
    std::ofstream out;
    fs::path file;
    int total=0;
    bool failed=false;
    static constexpr int bytes=640*360*3;
    void word(int v){out.put(char(v));out.put(char(v>>8));}
    void d(int v){word(v);word(v>>16);}
    bool start(int n){
        if(n<=0||n>240||saveFile.empty()||out.is_open())return false;
        file=saveFile.parent_path()/("Clip-"+to_string(GetTickCount64())+".avi");
        std::error_code ec;
        for(int i=1;fs::exists(file,ec);++i){
            if(ec||i>1000)return false;
            file=saveFile.parent_path()/("Clip-"+to_string(GetTickCount64())+"-"+to_string(i)+".avi");
        }
        if(ec)return false;
        out.clear();out.open(file,std::ios::binary);if(!out)return false;
        total=n;failed=false;
        out<<"RIFF";d(224-8+n*(8+bytes)+8+16*n);out<<"AVI LIST";d(192);out<<"hdrlavih";d(56);
        for(int v:{33333,bytes*30,0,16,n,0,1,bytes,640,360,0,0,0,0})d(v);
        out<<"LIST";d(116);out<<"strlstrh";d(56);out<<"vidsDIB ";
        for(int v:{0,0,0,1,30,0,n,bytes,-1,0,0})d(v);
        word(640);word(360);
        out<<"strf";d(40);d(40);d(640);d(360);word(1);word(24);
        for(int v:{0,bytes,0,0,0,0})d(v);
        out<<"LIST";d(4+(8+bytes)*n);out<<"movi";
        if(!out){close(true);return false;}
        remaining=n;
        return true;
    }
    void close(bool abort=false){
        if(!out.is_open())return;
        if(!abort){
            out<<"idx1";d(total*16);
            for(int j=0;j<total;j++){out<<"00db";d(16);d(4+(8+bytes)*j);d(bytes);}
        }
        remaining=0;out.close();
        failed=abort||!out;
        if(failed){std::error_code ec;fs::remove(file,ec);}
        message=failed?"Export abgebrochen":"AVI gespeichert   /   F öffnet Ordner";
    }
    void add(SDL_Surface* pixels){
        if(!remaining)return;
        auto surface=SDL_CreateSurface(640,360,SDL_PIXELFORMAT_BGR24);
        if(!surface||!pixels||!SDL_BlitSurfaceScaled(pixels,nullptr,surface,nullptr,SDL_SCALEMODE_LINEAR)){
            SDL_DestroySurface(surface);close(true);return;
        }
        out<<"00db";d(bytes);
        for(int j=359;j>=0;j--)out.write(static_cast<char*>(surface->pixels)+surface->pitch*j,1920);
        SDL_DestroySurface(surface);
        if(!out)close(true);
        else if(!--remaining)close();
    }
} clip;
int length(){return int(tape.frames.size());}
void key(SDL_Keycode k){
    message.clear();
    if(remaining){if(k==SDLK_ESCAPE)clip.close(true);return;}
    if(k==SDLK_TAB)slotId=(slotId+1)%5;
    if(k==SDLK_S)message=save()?"Gespeichert":"Speichern fehlgeschlagen";
    if(k==SDLK_L)message=load()?"Geladen":"Datei fehlt oder ist ungültig";
    if(k==SDLK_F&&!saveFile.empty())ShellExecuteW(nullptr,L"open",saveFile.parent_path().c_str(),nullptr,nullptr,SW_SHOW);
    if(!length())return;
    if(k==SDLK_SPACE||k==SDLK_RETURN){if(index==length()-1)index=0;playing=!playing;}
    if(k==SDLK_LEFT||k==SDLK_RIGHT){playing=false;index=clamp(index+(k==SDLK_LEFT?-1:1),0,length()-1);}
    if(k==SDLK_UP||k==SDLK_DOWN)speed=(speed+(k==SDLK_UP?1:4))%5;
    if(k==SDLK_J)cx-=45;
    if(k==SDLK_U)cy-=35;
    if(k==SDLK_K)cy+=35;
    if(k==SDLK_I)cx+=45;
    if(k==SDLK_Q||k==SDLK_E)zoom=clamp(zoom+(k==SDLK_E?.2f:-.2f),1.f,4.f);
    if(k==SDLK_R){cx=640;cy=360;zoom=1;}
    if(k==SDLK_H)hide=!hide;
    if(k==SDLK_P)photo=true;
    if(k==SDLK_A){supercut=!supercut;index=0;playing=true;}
    if(k==SDLK_N){
        auto it=std::find_if(tape.cuts.begin(),tape.cuts.end(),[](int j){return j>index+61;});
        index=it==tape.cuts.end()?0:*it-60;playing=true;
    }
    if(k==SDLK_V){
        playing=false;supercut=false;
        // A marathon highlight is already cut. Export the entire sequence even
        // after auto-play reached the last frame. Keep normal studio trimming.
        if(highlight||index>=length()-1)index=0;
        if(!clip.start(min(240,length()-index)))message="Export fehlgeschlagen";
    }
}
void update(float delta){
    if(remaining||!length()||!playing)return;
    phase+=delta*30*rates[speed];index+=int(phase);phase-=int(phase);
    if(supercut&&!tape.cuts.empty()){
        auto it=std::find_if(tape.cuts.begin(),tape.cuts.end(),[](int j){return j+32>=index;});
        index=it==tape.cuts.end()?length():max(index,*it-60);
    }
    if(index>=length()){index=length()-1;playing=false;}
}
SDL_Texture* camera=nullptr;
void reset(){if(camera)SDL_DestroyTexture(camera);camera=nullptr;}
void draw(){
    box(0,0,1280,720,ink);
    if(length()){
        Restore guard;
        index=clamp(index,0,length()-1);
        if(!online::receiveView(tape.frames[index])||scene!=Round){
            message="Ungültiges Bild";playing=false;clip.close(true);
        }else{
            if(!camera)camera=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_TARGET,1280,720);
            flush();auto original=SDL_GetRenderTarget(r);
            if(camera&&SDL_SetRenderTarget(r,camera)){
                SDL_SetRenderDrawColor(r,20,22,43,255);SDL_RenderClear(r);
                hideGameHUD=hide;
                drawRound();flush();hideGameHUD=false;
                SDL_SetRenderTarget(r,original);
                float w=1280/zoom,h=720/zoom;
                cx=clamp(cx,w/2,1280-w/2);cy=clamp(cy,h/2,720-h/2);
                SDL_FRect src{cx-w/2,cy-h/2,w,h},dst{0,0,1280,720};
                SDL_RenderTexture(r,camera,&src,&dst);
                if(photo||remaining){
                    SDL_Rect area{0,0,1280,720};
                    auto output=SDL_CreateTexture(r,SDL_PIXELFORMAT_RGBA8888,SDL_TEXTUREACCESS_TARGET,1280,720);
                    if(output&&SDL_SetRenderTarget(r,output)){
                        SDL_RenderTexture(r,camera,&src,&dst);
                        auto pixels=SDL_RenderReadPixels(r,&area);
                        if(photo){
                            auto path=saveFile.parent_path()/("Foto-"+to_string(GetTickCount64())+".png");
                            auto utf=path.u8string();
                            bool ok=pixels&&SDL_SavePNG(pixels,reinterpret_cast<const char*>(utf.c_str()));
                            message=ok?"Foto gespeichert":"Fehler beim Speichern";photo=false;
                        }
                        if(remaining){clip.add(pixels);if(remaining)index++;}
                        SDL_DestroySurface(pixels);SDL_SetRenderTarget(r,original);
                    }else clip.close(true);
                    SDL_DestroyTexture(output);
                }
            }else{message="Kamera nicht verfügbar";clip.close(true);}
        }
    }else{
        poster("REPLAY-STUDIO",640,283,77,gold,-3);
        label("Erst eine lokale Partie spielen oder einen Film mit L laden.",640,384,25,milk);
    }
    if(hide&&!remaining&&message.empty()&&length())return;
    box(0,0,1280,49,ink);box(0,604,1280,116,ink);
    label("STUDIO   /   Film "+to_string(slotId+1)+"   /   Bild "+to_string(length()?index+1:0)+" von "+to_string(length())+"   /   Tempo "+to_string(rates[speed]).substr(0,4)+"   /   "+(supercut?"Highlights":"Alle Szenen"),640,23,20,gold,1);
    box(0,603,1280.f*(index+1)/max(1,length()),5,gold);
    for(auto j:tape.cuts)box(j*1280.f/length(),600,3,11,red);
    label("Leertaste   Play / Pause      ← →   Schritt      ↑ ↓   Tempo      N   Szene      A   Highlights      H   HUD      ESC   Zurück",640,630,18,milk,1);
    label("Q / E   Zoom      J I U K   Kamera      R   Reset      P   Foto      V   AVI bis 8 s      TAB   Platz      S / L   Sichern / Laden",640,663,18,pale,1);
    label(remaining?"Export   "+to_string(remaining)+" Bilder übrig   /   Esc bricht ab":message.empty()?"F   Ordner öffnen   •   Keine Sprachaufzeichnung":message,640,697,18,gold,1);
}
// Called by the headless renderer with consecutive snapshots from a real match.
bool exportProof(Sequence captured){
    if(captured.frames.size()<3||remaining||scene!=Round)return false;
    auto before=online::makeView(-1,true);
    auto previous=std::move(tape);auto oldPath=saveFile;
    std::error_code ec;
    auto dir=fs::current_path()/"TV-Export-Test";
    fs::create_directories(dir,ec);
    saveFile=dir/"Profil.txt";
    tape=std::move(captured);tape.cuts.push_back(1);
    auto path=dir/"Marathon.epcr";
    int count=length();
    bool ok=!ec&&save(path)&&loadHighlight(path)&&length()==count;
    if(ok){
        index=count-1;
        key(SDLK_V);
        ok=remaining==count;
        if(ok){draw();flush();ok=remaining==count-1;}
        key(SDLK_ESCAPE);
        ok=ok&&!remaining&&!fs::exists(clip.file,ec)&&!ec;
    }
    if(ok){
        index=count-1;key(SDLK_V);
        for(int i=0;i<count&&remaining;i++){draw();flush();}
        ok=!clip.failed&&!remaining&&fs::file_size(clip.file,ec)==232u+size_t(count)*(Clip::bytes+24)&&!ec;
    }
    if(remaining)clip.close(true);
    tape=std::move(previous);saveFile=oldPath;
    loaded=highlight=playing=supercut=false;index=0;message.clear();reset();
    return ok&&before==online::makeView(-1,true);
}
}
