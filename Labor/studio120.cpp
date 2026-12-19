#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    namespace fs=std::filesystem;
    using namespace hub;
    int count=0,errors=0;
    auto check=[&](bool ok,string name){
        if(!ok){++errors;std::cout<<"FEHLER "<<name<<std::endl;}
        ++count;
    };
    fs::path root=fs::current_path();
    if(!fs::exists("Stempelpass.txt")||!fs::exists("Ausweis.txt")||!fs::exists("Firma.txt"))return 3;
    if(!SDL_Init(0))return 4;
    auto canvas=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);r=SDL_CreateSoftwareRenderer(canvas);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    auto shot=[&](string name){
        renderFrame(.35f);SDL_RenderPresent(r);
        check(SDL_SavePNG(canvas,(name+".png").c_str()),"Bild "+name);
    };
    saveFile=root/"Stempelpass.txt";portal::enabled=true;hub::init();portal::enter();

    check(archive::sound()&&card.name=="Schicht Süd"&&card.pic==32&&card.visits[28]&&firm::data.count[131],"Altprofil 1.1");
    check(prizes().size()==600&&firm::size==300&&std::size(songs)==60,"600 Erfolge, 300 Karten, 60 Titel");
    card.pic=47;card.jobs[43]++;card.visits[40]++;card.played[47]++;
    firm::data.high=1<<10;firm::data.count[299]=2;firm::data.experience[47]=9800;
    check(hub::save()&&firm::store(),"Speichern");archive::reload(root);
    check(card.pic==47&&card.jobs[43]&&card.visits[40]&&card.played[47]&&firm::data.high==(1<<10)&&firm::data.count[299]==2&&firm::data.experience[47]==9800,"Neue Felder");
    check(archive::snapshot(root/"Qualitaet"),"Sicherung");
    std::ofstream(root/"Qualitaet"/"Firma.txt",std::ios::app)<<" ";
    check(!archive::restore(root/"Qualitaet"),"Prüfsumme erkennt gültige aber veränderte Daten");
    for(int i=0;i<100;i++)portal::point(1120,283,true);
    check(firm::data.press==100,"Drucker");
    portal::tab=4;shot("Start");
    for(int n=0;n<7;n++){
        portal::pick=n;command(SDLK_RETURN);check(panel==29+n,"Öffnen "+to_string(n));shot("Studio"+to_string(n));command(SDLK_ESCAPE);
    }
    portal::visible=false;
    hub::open(28);command(SDLK_TAB);command(SDLK_1);check(!display::on[display::Glow],"Grafikprofil Sparsam");command(SDLK_3);check(display::on[display::Glow],"Grafikprofil Alle");
    hub::open(24);for(int j=0;j<firm::size;j+=12){selection=j+11;hub::draw();flush();}
    shot("Sonderdruck");
    hub::open(22);firm::level=0;firm::door=10;command(SDLK_SPACE);command(SDLK_E);
    check(firm::data.lab&&firm::level==5,"Aufzug ins Labor");
    for(int j=0;j<6;j++){hub::update(.1f);shot("Rundgang"+to_string(firm::level));command(SDLK_E);}
    auto dispatches=firm::data.errands;
    command(SDLK_M);for(int j=0;j<6&&firm::level!=firm::parcelFloor;j++)command(SDLK_E);
    firm::door=firm::parcelAt;command(SDLK_RETURN);
    check(firm::data.errands==dispatches+1,"Lieferauftrag");
    hub::open(31);firm::trainee=47;command(SDLK_RETURN);check(firm::freePoints(47)==31,"Talentpunkt");
    command(SDLK_SPACE);check(scene==Round&&p[0].super==5,"Erster Talentpunkt gibt fünf Energie");command(SDLK_ESCAPE);
    for(int j=1;j<10;j++)command(SDLK_RETURN);
    command(SDLK_SPACE);check(scene==Round&&p[0].super==50,"Ausgebauter Ausbildungsauftrag");command(SDLK_ESCAPE);
    check(panel==31&&scene==Lobby,"Rückkehr");
    hub::open(32);auto& a=editor::project;
    editor::click(811,381,1);editor::motion(858,375);editor::drag=0;check(int(a.layout[1].y)==398,"Verschieben");
    command(SDLK_N);a.chapters[0].yes=2;a.chapters[0].no=2;a.chapters[1].rule=4;a.style.passiveId=47;
    a.decor=34;a.pick=149;a.skin=19;
    for(int j=0;j<6;j++){editor::tab=j;selection=0;shot("Werkzeug"+to_string(j));}
    check(editor::publish(),"Mod exportieren");
    mods::Pack imported;check(mods::parse(root/"Mods"/"MeinStudio.epmod",imported)&&imported.chapters.size()==2&&imported.decor==34&&imported.style.passiveId==47,"Mod prüfen");
    a.chapters[0].yes=1;check(!editor::publish(),"Rücksprung abgewiesen");a.chapters[0].yes=2;
    command(SDLK_F6);Keys idle[8]{};
    for(int j=0;j<2;j++){
        check(customSession&&scene==Round&&mods::chapter==j,"Vorschau");
        for(int i=0;i<50000&&scene==Round;i++){tick(idle);mods::advance();}
        check(scene==Result,"Kapitelende");command(SDLK_RETURN);hub::update(.01f);
    }
    check(!customSession&&panel==32,"Studio zurück");
    hub::open(35);
    for(int n=0;n<20;n++){
        for(int j=0;j<8;j++)firm::seats[j]=(n*8+j)%48;
        command(SDLK_F6);
        for(int j=0;j<7350&&!gross::winnerMask();j++){
            gross::tick(idle);if(n==0&&j==220)shot("Grosskampf");
            if(j%60==0){
                online::Writer w;gross::write(w);online::Reader in{w.data};
                check(gross::read(in),"Acht Plätze übertragen");
            }
        }
        check(gross::active()&&gross::winnerMask(),"Großkampf bis zum Ergebnis");
        command(SDLK_ESCAPE);check(panel==35&&!gross::active(),"Großkampf schließen");
    }
    hub::open(29);command(SDLK_1);command(SDLK_F6);
    int completed=0;int season=firm::data.seasonNo;
    for(int i=0;i<680000&&firm::data.seasonNo==season;i++){
        tick(idle);if(!completed)studio::record();hub::finish();hub::broadcast::tick();t+=1.f/60;
        if(!completed&&frame==521)shot("Fernsehen");
        if(scene==Replay)stopFilm();
        if(scene==Result){completed++;command(SDLK_RETURN);}
    }
    if(hub::broadcast::active())command(SDLK_ESCAPE);
    check(firm::data.seasonNo==season+1&&completed==127&&firm::data.votes==1,"Vollständige Saison und Pokal");
    std::cout<<completed<<" TV-Spiele, Meister "<<roles[firm::data.champions[0]].name<<" Pokal "<<roles[firm::data.trophies[0]].name<<std::endl;
    firm::load();check(!firm::bad&&firm::data.seasonNo==season+1,"Saison gesichert");
    hub::open(30);shot("Liga");
    panel=0;opt={};opt.chaos=false;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;cpuShow=false;
    for(int id=29;id<=40;id++){opt.stage=id;begin();frame=258;shiftFX::world();shot("Ort"+to_string(id));}
    hub::shutdown();clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
    std::cout<<count<<" Pruefungen, "<<errors<<" Fehler\n";return errors?1:0;
}
