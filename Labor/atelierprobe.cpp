#define main epcMain
#include "kr_cpp.cpp"
#undef main
#include <set>
int main(){
    namespace fs=std::filesystem;
    namespace a=atelier;
    using wardrobe::looks;
    if(!SDL_Init(0))return 2;
    auto surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 3;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    int tests=0,fails=0;
    auto check=[&](bool ok,const string& name){
        ++tests;if(!ok){++fails;std::cerr<<"Fehler: "<<name<<"\n";}
    };
    auto snap=[&](string name){
        render();SDL_RenderPresent(r);
        check(SDL_SavePNG(surface,(name+".png").c_str()),name);
    };
    auto dir=fs::temp_directory_path()/("EPC-Atelierprobe-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
    if(!fs::create_directory(dir))return 4;
    saveFile=dir/"Testprofil";a::load();
    portal::enabled=true;portal::visible=false;
    scene=Lobby;cursor=0;slot[0]=10;t=.5f;
    portal::dispatch(11);check(a::visible&&a::hero==devId,"Öffnen im Hauptmenü");snap("Atelier");
    command(SDLK_TAB);check(a::guide,"Tastenkombinationen");snap("Kombinationen");command(SDLK_ESCAPE);
    command(SDLK_DOWN);command(SDLK_RETURN);a::text("Ralf ä");command(SDLK_BACKSPACE);a::text("K.");
    command(SDLK_RETURN);check(a::working[10].name=="Ralf K.","UTF-8 Name");
    command(SDLK_DOWN);command(SDLK_RIGHT);command(SDLK_RIGHT);command(SDLK_RETURN);
    check(a::visible&&!fs::exists(a::file())&&!looks[10].costume,"Keine gesperrten Kostüme speichern");
    snap("Gesperrt");
    command(SDLK_LEFT);command(SDLK_RETURN);
    check(!a::visible&&looks[10].costume==1&&fs::is_regular_file(a::file()),"Anlegen und speichern");
    a::load();check(looks[10].name=="Ralf K."&&looks[10].costume==1,"Wieder laden");
    records.kos=20;records.rounds=15;
    portal::dispatch(11);
    for(int k=0;k<castSize;k++){
        a::hero=k;
        for(int j=0;j<int(std::size(a::fields));j++){
            a::focus=j+2;
            auto& field=a::working[k].*a::fields[j];
            int old=field;
            for(int n=0;n<a::choices[j];n++)a::change(1);
            check(old==field&&a::available(a::working[k].costume),"Umlauf "+to_string(k)+" "+to_string(j));
            a::change(-1);
        }
    }
    a::focus=13;command(SDLK_RETURN);a::text("Nächste Runde!");command(SDLK_RETURN);snap("Individuell");
    command(SDLK_DOWN);check(a::focus==a::count-1,"Übernehmen ausgewählt");
    command(SDLK_RETURN);check(!a::visible&&!a::failed,"Auf dem neuen Platz angelegt");a::load();
    check(looks[20].line=="Nächste Runde!"&&looks[20].costume==7&&looks[20].weapon==castSize,"Berufe und alle Werte speichern");
    auto original=a::file();
    saveFile=dir/"Profil2";a::load();check(looks[10].name.empty()&&!looks[20].weapon,"Profiltrennung");
    portal::dispatch(11);a::click(1140,154,SDL_BUTTON_LEFT);
    check(a::working[a::hero].costume==1,"Maus");command(SDLK_ESCAPE);
    check(!looks[a::hero].costume&&!fs::exists(a::file()),"Abbruch");
    {std::ofstream broken(a::file());broken<<"EPOST_ATELIER_1\nKLAUS 2147483647\n";}
    auto bytes=fs::file_size(a::file());
    a::load();a::save();check(a::damaged&&a::failed&&fs::file_size(a::file())==bytes,"Beschädigter Stand bleibt erhalten");
    fs::remove(a::file());fs::remove(original);fs::remove(dir);saveFile.clear();a::load();
    std::set<unsigned long long> hashes;
    for(int k=0;k<castSize;k++){
        for(int suit=0;suit<8;suit++){
            looks[k].costume=suit;
            box(0,0,1280,720,ink);
            actor(k,641,486,2.1f,1,0,0,0);
            flush();SDL_RenderPresent(r);
            unsigned long long h=1469598103934665603ull;
            for(int y=200;y<520;y++){
                const auto* line=static_cast<unsigned char*>(surface->pixels)+surface->pitch*y;
                for(int x=495*4;x<860*4;x++)h=(h^line[x])*1099511628211ull;
            }
            check(hashes.insert(h).second,"Erkennbar "+to_string(k)+" "+to_string(suit));
        }
        looks[k]={};
    }
    box(0,0,1280,720,ink);
    for(int k=0;k<castSize;k++){
        int x=92+k%7*182,y=174+k/7*236;
        actor(k,x,y,1.37f,1,0,0,0);
        label(roles[k].name,x,y+29,20,roles[k].color,1);
    }
    flush();SDL_RenderPresent(r);check(SDL_SavePNG(surface,"Figuren.png"),"Vorschau aller Figuren");
    portal::visible=false;mode[0]=1;mode[1]=2;slot[0]=devId;slot[1]=13;
    opt.stage=5;begin();frame=108;
    p[0].super=100;Keys k[4]{};k[0].special=true;tick(k);k[0]={};
    for(int j=0;j<12;j++)tick(k);
    check(tatarusBoot(),"TATARUS Start");snap("Tatarus");
    for(int j=0;j<10;j++)tick(k);
    check(!tatarusBoot(),"TATARUS Ton wieder aktiv");snap("Impuls");
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();
    std::cout<<hashes.size()<<" verschiedene Darstellungen, "<<tests<<" Prüfungen, "<<fails<<" Fehler\n";
    return fails?1:0;
}
