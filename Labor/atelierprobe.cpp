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
    // Exercise both key layouts through the real keyboard reader, action
    // filter and guest wire format. No SDL events or physical keyboard needed.
    for(int keyboard=0;keyboard<2;keyboard++){
        scene=Round;
        Keys last{};
        bool keys[SDL_SCANCODE_COUNT]{};
        auto readGuest=[&](){
            auto input=bindings::keyboard(keyboard,keys);
            auto packet=online::pack(griffe::read(4,input,last));
            last=input;
            return online::unpack(packet);
        };
        auto press=[&](int action,bool down){keys[bindings::current[7*keyboard+action]]=down;};
        press(1,true);press(4,true);press(5,true);
        bool maintained=true;
        for(int n=0;n<50;n++){
            auto guest=readGuest();
            maintained&=guest.move==1&&guest.special&&guest.heavy&&!guest.hit&&!guest.jump&&!guest.guard;
        }
        check(maintained,"Beide Belegungen übertragen Spezialladung");
        press(5,false);check(!readGuest().special,"Ladungsende im Gastpaket");
        press(4,false);press(6,true);press(3,true);
        auto grab=readGuest();
        check(grab.guard&&grab.hit&&grab.move==1,"Griffanfang im Gastpaket");
        press(6,false);press(1,false);
        for(int n=1;n<15;n++)maintained&=readGuest().hit;
        check(maintained&&!readGuest().hit,"Griff maximal 15 Ticks");
        press(3,false);readGuest();
        press(4,true);press(2,true);press(3,true);
        auto build=readGuest();
        check(build.jump&&build.hit&&build.special&&!build.move&&technique::commandId(build)==technique::Build,"KR Compiler im Gastpaket");
        auto again=readGuest();
        check(!again.jump&&!again.hit&&!again.special,"KR Compiler nur einmal pro Eingabe");
    }
    auto dir=fs::temp_directory_path()/("EPC-Atelierprobe-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
    if(!fs::create_directory(dir))return 4;
    saveFile=dir/"Testprofil";a::load();
    portal::enabled=true;portal::visible=false;
    scene=Lobby;cursor=0;slot[0]=10;t=.5f;
    portal::dispatch(11);check(a::visible&&a::hero==devId,"Öffnen im Hauptmenü");snap("Atelier");
    command(SDLK_TAB);check(a::guide,"Tastenkombinationen");snap("Kombinationen");
    command(SDLK_TAB);check(a::tab==2,"Forschung");snap("Forschung");
    command(SDLK_TAB);check(a::tab==3,"Techniken");snap("Techniken");
    command(SDLK_TAB);check(a::tab==4,"Training");snap("Training");
    command(SDLK_TAB);check(a::tab==5,"Kampfstil");snap("Kampfstil");
    command(SDLK_DOWN);command(SDLK_RIGHT);command(SDLK_DOWN);command(SDLK_RIGHT);
    check(a::working[devId].finishMode==1&&a::working[devId].skillMode==1,"Alternativen wählen");
    command(SDLK_TAB);check(a::tab==6,"Compiler");snap("Compiler");
    command(SDLK_TAB);check(a::tab==7,"Modern");snap("Modern");
    command(SDLK_F2);
    command(SDLK_RETURN);check(academy::data.enabled&&fs::is_regular_file(academy::file()),"Lernen aktiv");
    command(SDLK_DOWN);command(SDLK_RETURN);check(academy::competition&&scene==Round&&onlyBots(),"Ligarunde startet");
    command(SDLK_ESCAPE);check(!academy::competition&&academy::data.played==0&&slot[0]==devId&&mode[0]==1,"Ligaabbruch ohne Punkt");
    command(SDLK_DOWN);
    Keys blank[4]{};
    for(int round=0;round<castSize-1;round++){
        command(SDLK_RETURN);
        int n=0;
        while(academy::competition&&++n<300000)tick(blank);
        check(!academy::competition&&academy::data.played==(round+1)*academy::perRound,"Spieltag "+to_string(round+1));
        if(academy::competition){command(SDLK_ESCAPE);break;}
    }
    check(academy::data.played==1128,"1128 echte Ligaduelle");
    check(records.rounds==0&&records.kos==0&&academy::data.learned==academy::Counts{},"Keine fiktiven Spielerleistungen in der KI-Liga");
    a::load();
    for(auto& row:academy::data.board)check(row.played==47,"47 echte Gegner pro Teilnehmer");
    snap("Abschlusstabelle");
    command(SDLK_DOWN);command(SDLK_DOWN);command(SDLK_RETURN);
    check(academy::data.played==1128,"Rückfrage vor Saisonreset");
    command(SDLK_RETURN);check(academy::data.played==0,"Liga zurückgesetzt");
    command(SDLK_ESCAPE);fs::remove(academy::file());a::load();
    command(SDLK_DOWN);command(SDLK_RETURN);a::text("Ralf ä");command(SDLK_BACKSPACE);a::text("K.");
    command(SDLK_RETURN);check(a::working[10].name=="Ralf K.","UTF-8 Name");
    command(SDLK_DOWN);command(SDLK_RIGHT);command(SDLK_RIGHT);command(SDLK_RETURN);
    check(a::visible&&!fs::exists(a::file())&&!looks[10].costume,"Keine gesperrten Kostüme speichern");
    snap("Gesperrt");
    command(SDLK_LEFT);command(SDLK_RETURN);
    check(!a::visible&&looks[10].costume==1&&fs::is_regular_file(a::file()),"Anlegen und speichern");
    a::load();check(looks[10].name=="Ralf K."&&looks[10].costume==1,"Wieder laden");
    check(looks[10].skillMode==1&&looks[10].finishMode==1,"Fähigkeiten gespeichert");
    records.kos=30;records.rounds=15;wardrobe::hacker=true;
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
    check(looks[castSize-1].line=="Nächste Runde!"&&looks[castSize-1].costume==19&&looks[castSize-1].weapon==castSize,"Berufe und alle Werte speichern");
    auto original=a::file();
    saveFile=dir/"Profil2";a::load();check(looks[10].name.empty()&&!looks[castSize-1].weapon,"Profiltrennung");
    portal::dispatch(11);a::click(1140,154,SDL_BUTTON_LEFT);
    check(a::working[a::hero].costume==1,"Maus");command(SDLK_ESCAPE);
    check(!looks[a::hero].costume&&!fs::exists(a::file()),"Abbruch");
    {
        std::ofstream legacy(a::file());
        legacy<<"EPOST_ATELIER_1\n";
        for(int i=0;i<21;i++)legacy<<roles[i].name<<" 7 0 0 0 0 0 0 21 3 2 0 \"Alt "<<i<<"\" \"Test\"\n";
        legacy<<"END\n";
    }
    a::load();check(!a::damaged&&looks[20].weapon==21&&looks[20].name=="Alt 20"&&looks[21].name.empty(),"Alte 21 Rollen lesen");
    a::save();a::load();check(!a::damaged&&looks[20].line=="Test"&&looks[32].line.empty(),"Migration der 21 Rollen auf 48");
    {
        std::ofstream legacy(a::file());
        legacy<<"EPOST_ATELIER_2\n";
        for(int i=0;i<33;i++)legacy<<roles[i].name<<" 12 0 0 0 0 0 0 33 3 2 0 \"Eins "<<i<<"\" \"Akte\"\n";
        legacy<<"END\n";
    }
    a::load();check(!a::damaged&&looks[32].weapon==33&&looks[32].name=="Eins 32"&&looks[33].name.empty(),"Alte 33 Rollen lesen");
    a::save();a::load();check(!a::damaged&&looks[32].costume==12&&looks[47].line.empty(),"Migration der 33 Rollen auf 48");
    {std::ofstream broken(a::file());broken<<"EPOST_ATELIER_1\nKLAUS 2147483647\n";}
    auto bytes=fs::file_size(a::file());
    a::load();a::save();check(a::damaged&&a::failed&&fs::file_size(a::file())==bytes,"Beschädigter Stand bleibt erhalten");
    fs::remove(a::file());fs::remove(original);fs::remove(dir);saveFile.clear();a::load();
    std::set<unsigned long long> hashes;
    for(int k=0;k<castSize;k++){
        for(int suit=0;suit<a::choices[0];suit++){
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
        int x=54+k%12*106,y=135+k/12*178;
        actor(k,x,y,.935f,1,0,0,0);
        label(roles[k].name,x,y+29,17,roles[k].color,1,0,113);
    }
    flush();SDL_RenderPresent(r);check(SDL_SavePNG(surface,"Figuren.png"),"Vorschau aller Figuren");
    portal::visible=false;mode[0]=1;mode[1]=2;slot[0]=devId;slot[1]=13;
    opt.stage=5;begin();frame=108;
    p[0].super=100;Keys k[4]{};k[0].special=true;tick(k);k[0]={};
    for(int j=0;j<12;j++)tick(k);
    check(tatarusBoot(),"TATARUS Start");snap("Tatarus");
    for(int j=0;j<10;j++)tick(k);
    check(!tatarusBoot(),"TATARUS Ton wieder aktiv");snap("Impuls");
    opt.frequency=0;opt.chaos=false;begin();frame=108;
    for(int n=1;n<=5;n++){
        k[0]={0,true,true,false,true};tick(k);k[0]={};for(int m=0;m<21;m++)tick(k);
        check(p[0].form==n,"Form");snap("Form"+to_string(n));
    }
    p[0].super=100;k[0].special=true;tick(k);k[0]={};
    for(int j=0;j<32;j++)tick(k);
    check(p[0].ideTime>0,"IDE-Finale");snap("KR-IDE");
    begin();frame=96;
    for(int q=20;q<40;q++)shots.push_back({100.f+(q%10)*115,185.f+(q/10-2)*80,310,0,0,31,q});
    snap("Projektile");
    shots.clear();for(int q=40;q<66;q++)shots.push_back({93.f+(q-40)%13*91,185.f+((q-40)/13)*96,310,0,0,31,q});
    snap("Projektile120");
    begin();frame=97;p[0].compiler=100;p[0].cmd=10;
    k[0]={0,false,false,true,true,true};tick(k);check(p[0].godTime==240&&p[0].compiler==0,"Kosten Godmode");k[0]={};
    for(int j=0;j<52;j++)tick(k);
    check(p[0].godTime>0&&p[0].godTime<240&&p[0].compiler==28&&run.stats[0].hits==1,"Compiler Godmode lädt exakt den neuen Fernkampftreffer");snap("Godmode");
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();
    std::cout<<hashes.size()<<" verschiedene Darstellungen, "<<tests<<" Prüfungen, "<<fails<<" Fehler\n";
    return fails?1:0;
}
