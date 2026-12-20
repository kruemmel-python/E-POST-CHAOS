#include <bitset>
#include <set>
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

    {
        fs::path file=root/"Sicherungstest.txt";
        std::ofstream(file)<<"Ton 85";
        preferencesBackup::remember(file);
        std::ofstream(file)<<"defekt";
        check(preferencesBackup::recover(file),"Sicherung wiederherstellen");
        string row;std::ifstream input(file);std::getline(input,row);input.close();
        check(row=="Ton 85","Gesicherter Inhalt");
        std::ofstream(file.string()+".stand")<<"kaputt";
        std::ofstream(file)<<"Ton 25";
        check(!preferencesBackup::recover(file),"Defekte Kopie abweisen");
    }
    check(archive::sound()&&card.name=="Schicht Süd"&&card.pic==32&&card.visits[28]&&firm::data.count[131],"Altprofil 1.1");
    check(prizes().size()==2500&&firm::size==1500&&std::size(songs)==150,"2500 Erfolge, 1500 Karten, 150 Titel");
    card.pic=47;card.jobs[43]++;card.visits[40]++;card.played[47]++;
    firm::data.high=1<<10;firm::data.count[299]=2;firm::data.experience[47]=9800;
    book.earned[63]=book.wear[63]=7;records.heroes=1ULL<<63;records.arenas=1ULL<<55;
    workshopTools={49,3,3,99};saveBook();
    check(!saveFailed,"Stempelpass schreiben");book={};records={};readBook();
    check(!corrupt&&book.wear[63]==7&&records.heroes==(1ULL<<63)&&workshopTools[3]==99,"Rolle mit Leerzeichen, Bit 63 und Titel 100");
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
    hub::open(24);for(int j=0;j<firm::size;j+=12){selection=min(firm::size-1,j+11);hub::draw();flush();}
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
    command(SDLK_ESCAPE);check(panel==0&&portal::visible,"Chaos Studio regulär schließen");portal::tab=5;portal::pick=0;shot("Nacht");
    command(SDLK_RETURN);check(panel==36,"Campus");
    auto& d=firm::data;
    campus::room(0);campus::autoWalk=true;
    std::bitset<100> rooms;
    for(int frameNo=0;frameNo<22000&&!rooms.all();frameNo++){
        campus::tick(.1f);rooms.set(d.roomId);
    }
    check(rooms.all()&&panel==36,"F6 erreicht alle hundert Räume");
    campus::start();
    for(int j=0;j<100;j++){
        campus::room(j);campus::tick(.05f);check(d.roomId==j,"Direktbesuch "+to_string(j));shot("Bereich"+to_string(j));
        campus::interact();check(d.eggs[j<40?32+j:102+j-40],"Raumaktion "+to_string(j));panel=36;
    }
    campus::room(0);campus::x=1199;campus::move(21,0);check(d.roomId==1,"Raum über Kante wechseln");
    campus::room(12);campus::converse(10,1);campus::converse(10,-1);
    check(d.favors[10]&&d.disputes[10]&&d.memories[10]==13,"Erinnerung");
    campus::room(8);campus::x=211;campus::y=328;campus::travel=659.98f;campus::tick(.05f);check(d.eggs[11]&&d.roomId==11,"Aufzugsgrenze");
    for(int i=0;i<11;i++)campus::unlock(i);
    check(d.tree==2047,"Forschung");firm::load();check(!firm::bad&&d.tree==2047&&d.favors[10]&&d.disputes[10],"Campus laden");
    for(int j:{38,39,40,41,42}){hub::open(j);shot("Nacht"+to_string(j));}
    hub::open(39);
    for(int i=0;i<250;i++){check(selection==i,"Archiv");if(i%25==0)shot("Fund"+to_string(i));command(SDLK_RIGHT);}
    leben::open(root);
    auto waitFor=[](auto ready){
        for(int i=0;i<6000;i++){
            SDL_Delay(10);campus::senses(.01f);
            if(ready())return true;
        }
        return false;
    };
    auto& life=leben::view;
    check(waitFor([&]{return life.values[0].steps>=4;}),"DLL läuft");
    for(auto& m:life.values)check(m.steps>0&&m.pulse>0&&m.synapses>0,"Organismus in Spiel");
    for(int j=43;j<=49;j++){
        command(SDLK_ESCAPE);portal::tab=6;portal::pick=j-43;command(SDLK_RETURN);
        check(panel==j,"Menü Leben "+to_string(j));shot("Leben"+to_string(j));
    }
    for(int j=50;j<=56;j++){
        command(SDLK_ESCAPE);portal::tab=7;portal::pick=j-50;command(SDLK_RETURN);
        check(panel==j,"Menü Dienstag "+to_string(j));
        if(j==50){
            selection=98;command(SDLK_RIGHT);
            check(waitFor([&]{return life.net.id==99&&life.net.nodes>0;}),"Neuronen sichtbar");
            for(int x=0;x<10;x++){shot("Labor"+to_string(x));command(SDLK_DOWN);}
            command(SDLK_E);check(fs::file_size(root/"Neurozentrum.csv")>1000,"Messwert-Export");
        }
        if(j==52){
            command(SDLK_RETURN);
            check(waitFor([&]{return campus::trialState==2;}),"Kontrollierte Studie");
            command(SDLK_E);check(fs::file_size(root/"Zeitlinien.csv")>200,"Vergleichsexport");
        }
        if(j==53){
            command(SDLK_G);check(campus::club.training[0]==1,"Training");
            command(SDLK_RIGHT);command(SDLK_F6);check(scene==Round&&rule==DeskGames&&cpuShow,"Sport");command(SDLK_ESCAPE);
        }
        if(j==55){
            command(SDLK_TAB);command(SDLK_DOWN);command(SDLK_H);command(SDLK_I);command(SDLK_RETURN);
            campus::loadDiary();check(campus::cityPlan[selection].message=="HI"&&campus::cityPlan[selection].target==1,"Stadtplanung");
        }
        shot("Dienstag"+to_string(j));
    }
    hub::open(43);selection=79;
    auto interactions=life.values[79].interactions;
    command(SDLK_G);command(SDLK_X);command(SDLK_C);
    check(waitFor([&]{return life.values[79].interactions>=interactions+3;}),"Soziale Eingaben");
    check(life.values[78].interactions==0,"Zustände getrennt");shot("Rolle80");
    command(SDLK_TAB);check(panel==47&&selection==79,"Beziehungen");command(SDLK_RETURN);
    check(panel==36&&d.roomId==campus::employees[79].room,"Betriebsbesuch");
    command(SDLK_M);int staff=d.staff,budget=d.budget;command(SDLK_RIGHT);
    check(panel==44&&d.staff==staff+1&&d.budget==budget-350,"Investition");
    hub::open(45);command(SDLK_F6);int output=d.output;
    for(int i=0;i<60;i++)campus::senses(.1f);
    check(campus::speed==60&&d.output>output&&campus::bulletins>0,"Produktion und Meldungen");
    shot("Produktion");hub::open(48);shot("Meldungen");
    hub::open(49);command(SDLK_TAB);command(SDLK_R);command(SDLK_I);command(SDLK_T);
    check(campus::matches(selection)&&campus::query=="RIT","Suche");
    command(SDLK_F2);int person=selection;command(SDLK_DELETE);command(SDLK_DOWN);command(SDLK_F3);check(person==selection,"Favorit");
    for(int i=0;i<6;i++){
        hub::open(46);selection=i;command(SDLK_F6);
        check(scene==Round&&rule==campus::rulesLab[i]&&cpuShow,"Forschungswelt "+to_string(i));command(SDLK_ESCAPE);
    }
    int savedWinner=winner,savedRule=rule;auto savedScene=scene;
    panel=0;scene=Lobby;
    auto settled=life.values[0].steps;
    check(waitFor([&]{return life.values[0].steps>=settled+3;}),"Vorherige Ereignisse verarbeitet");
    scene=Result;rule=Teams;winner=0;
    ++desk::sheet.id;
    for(int i=0;i<4;i++){p[i].mode=3;p[i].k=70+i;assignedSquad[i]=i%2;}
    auto earlier=life.values[70].interactions;
    check(waitFor([&]{return life.values[70].interactions>earlier;}),"Teamergebnis angekommen");
    for(int k=70;k<=73;k++)std::cout<<"Rolle "<<k<<" Kontakte "<<life.values[k].interactions<<" Signal "<<life.values[k].lastSignal<<std::endl;
    check(life.values[70].lastSignal==epclife::Success&&life.values[72].lastSignal==epclife::Success&&life.values[71].lastSignal==epclife::Defeat,"Teamsieg");
    auto prior=life.values[70].interactions;p[1].k=70;
    auto last=life.values[73].interactions;++desk::sheet.id;
    check(waitFor([&]{return life.values[73].interactions>last;})&&life.values[70].interactions==prior,"Doppelgänger");
    for(int& v:assignedSquad)v=-1;
    winner=savedWinner;rule=savedRule;scene=savedScene;
    auto steps=life.values[79].steps;leben::close();
    leben::open(root/"Probeprofil");
    check(waitFor([&]{return life.values[79].steps>0;})&&!life.values[79].restored&&life.values[79].interactions==0,"Zweitprofil");
    leben::open(root);
    check(waitFor([&]{return life.values[79].steps>steps;})&&life.values[79].restored&&life.values[79].interactions>=interactions+3,"Fortsetzen");
    leben::close();
    hub::open(41);
    for(int i=0;i<97;i++){director::kind=i%10;command(SDLK_N);}
    command(SDLK_N);check(a.parts.size()==97,"100 Plattformen inklusive der drei ursprünglichen");
    a.style.personality=9;a.skin=39;a.weapon=100;a.decor=93;a.pick=599;
    check(editor::publish()&&fs::exists(root/"Mods"/"MeinStudio.epmod.bak"),"Version 3 mit Sicherung");
    mods::Pack fresh;check(mods::parse(root/"Mods"/"MeinStudio.epmod",fresh)&&fresh.parts.size()==97&&fresh.style.personality==9&&fresh.decor==93&&fresh.weapon==100&&fresh.skin==39&&fresh.pick==599,"Regie importieren");
    shot("Regie");command(SDLK_TAB);shot("Graph");director::connect(1,true);
    check(a.chapters[0].no==2,"Verlustzweig");
    a.parts[1]=a.parts[0];check(!editor::publish(),"Konflikt erkannt");a=fresh;
    command(SDLK_F6);check(customSession&&studioFloor,"Plattform-Hook");
    if(customSession){
        auto z=a.parts[0];p[0].x=z.x+10;p[0].y=z.y+2;p[0].vy=99;p[0].phasing=0;
        studioFloor(0,z.y-3);check(p[0].y==z.y&&p[0].vy==0,"Landung auf Zusatzplattform");
        for(int i=0;i<440&&scene==Round;i++){tick(idle);mods::advance();}
        shot("RegieSpiel");mods::stop();hub::update(.1f);
    }
    check(!studioFloor&&!customSession,"Mod verlassen");
    std::set<string> sayings;
    for(int g=0;g<radio::TopicCount;g++)for(int j=0;j<192;j++)sayings.insert(radio::commentary(g,j));
    check(sayings.size()==1536,"Dialogvarianten");
    hub::open(35);
    for(int n=0;n<24;n++){
        for(int j=0;j<8;j++)firm::seats[j]=(n*8+j)%castSize;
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
    for(int i=0;i<980000&&firm::data.seasonNo==season;i++){
        tick(idle);if(!completed)studio::record();hub::finish();hub::broadcast::tick();t+=1.f/60;
        if(!completed&&frame==521)shot("Fernsehen");
        if(scene==Replay)stopFilm();
        if(scene==Result){completed++;command(SDLK_RETURN);}
    }
    if(hub::broadcast::active())command(SDLK_ESCAPE);
    check(firm::data.seasonNo==season+1&&completed==231&&firm::data.votes==1,"Vollständige Saison und Pokal");
    std::cout<<completed<<" TV-Spiele, Meister "<<roles[firm::data.champions[0]].name<<" Pokal "<<roles[firm::data.trophies[0]].name<<std::endl;
    firm::load();check(!firm::bad&&firm::data.seasonNo==season+1,"Saison gesichert");
    hub::open(30);shot("Liga");
    panel=0;opt={};opt.chaos=false;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;cpuShow=false;
    for(int id=29;id<arenaCount;id++){opt.stage=id;begin();frame=258;shiftFX::world();shot("Ort"+to_string(id));}
    hub::shutdown();clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
    std::cout<<count<<" Pruefungen, "<<errors<<" Fehler\n";return errors?1:0;
}
