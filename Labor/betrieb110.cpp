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
    if(!fs::exists("Stempelpass.txt")||!fs::exists("Ausweis.txt")||fs::exists("Firma.txt"))return 3;
    if(!SDL_Init(0))return 4;
    auto canvas=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);r=SDL_CreateSoftwareRenderer(canvas);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    auto shot=[&](string name){
        renderFrame(.35f);SDL_RenderPresent(r);
        check(SDL_SavePNG(canvas,(name+".png").c_str()),"Bild "+name);
    };
    saveFile=root/"Stempelpass.txt";portal::enabled=true;hub::init();portal::enter();
    check(archive::sound()&&card.name=="Schicht Süd"&&card.a[Games]==1,"EPC_CARD_1 / BOOK_4");
    check(archive::files(root/"Sicherung"/"1")>0,"Sicherung beim Start");
    auto prior=card;card.title=16;card.pic=32;card.visits[28]++;card.jobs[Royale]++;
    records.heroes|=uint64_t(1)<<32;records.arenas|=1<<28;book.earned[32]=7;
    saveBook();check(!saveFailed&&hub::save(),"Höchste IDs sichern");archive::reload(root);
    check(card.title==16&&card.pic==32&&card.visits[28]==1&&card.jobs[Royale]==1&&book.earned[32]==7&&(records.heroes>>32)==1,"Höchste IDs auslesen");
    check(prizes().size()>=300,"300 Erfolge");std::cout<<prizes().size()<<" Erfolge\n";
    for(auto k:{SDLK_1,SDLK_3,SDLK_3,SDLK_7})command(k);
    check(wardrobe::hacker&&firm::data.hacker,"Hacker");
    for(auto k:{SDLK_4,SDLK_0,SDLK_4})command(k);
    check(portal::hideUntil>t,"404");t+=3;
    for(auto k:{SDLK_T,SDLK_A,SDLK_T,SDLK_A,SDLK_R,SDLK_U,SDLK_S})command(k);
    check(research&&biography,"Tatarus");biography=research=false;
    portal::enter();
    command(SDLK_K);command(SDLK_R);check(panel==27&&firm::side==1,"KR Inspector");shot("Inspector");command(SDLK_ESCAPE);
    command(SDLK_F10);check(panel==22,"Rundgang");
    for(int j=0;j<12;j++){check(firm::door==j,"Tür");command(SDLK_SPACE);command(SDLK_RIGHT);}
    shot("Rundgang");command(SDLK_TAB);
    for(int j=0;j<8;j++){command(SDLK_DOWN);command(SDLK_RETURN);}
    check(firm::data.simDay==2&&firm::side==1,"Tag beendet");shot("Zeitung");
    command(SDLK_F6);
    for(int hour=0;hour<8;hour++){t+=2;hub::update(.01f);}
    check(firm::data.simDay==3&&!firm::autoShift&&firm::side==1,"Automatischer Tag");
    auto last=firm::data;firm::load();check(firm::data.simDay==3&&std::equal(std::begin(last.previous),std::end(last.previous),firm::data.previous),"Tageszeitung gespeichert");
    SYSTEMTIME now{};now.wYear=2026;now.wDay=5;now.wMonth=4;
    firm::calendar(now);check(firm::season=="Osterpost","Ostern");
    firm::data.tasks[3]=firm::data.tasks[5]=1;now.wDay=6;firm::calendar(now);
    check(!firm::data.tasks[3]&&!firm::data.tasks[5],"Montag");
    now.wMonth=12;firm::calendar(now);check(!firm::season.empty(),"Winter");
    // IDs 192 to 299 are reserved by the 1.2 album. The new base series starts at 300.
    for(int i=0;i<192;i++)firm::data.count[i]=1;
    for(int i=300;i<364;i++)firm::data.count[i]=1;
    for(int i=500;i<564;i++)firm::data.count[i]=1;
    for(int i=800;i<880;i++)firm::data.count[i]=1;
    for(int i=80;i<100;i++){
        check(firm::subject(800+4*(i-80))==i&&firm::subject(880+2*(i-80))==i,"Album 1.5");
        check(firm::subject(920+i-80)==i,"Dienstagsakte");
    }
    for(int i=64;i<80;i++){
        check(firm::subject(500+4*(i-64))==i&&firm::subject(564+2*(i-64))==i,"Album 1.4");
        check(firm::subject(620+i)==i&&firm::subject(700+i)==i,"Montagsakte und Duodruck");
    }
    for(int i=0;i<64;i++){
        check(firm::subject(411+i)==i,"Nachtakte");
        check(firm::subject(i<48?4*i:300+4*(i-48))==i,"Albumzuordnung");
    }
    for(int i=0;i<castSize;i++)check(firm::copies(i)==4,"Karten");
    firm::data.count[0]=7;firm::data.count[131]=0;check(firm::trade(131)&&!firm::duplicate()&&!firm::trade(131),"Tausch");
    hub::open(24);selection=131;shot("Album");check(firm::store(),"Firma speichern");
    check(archive::snapshot(root/"Export"),"Export");
    switchTo(1);check(card.name!=prior.name&&!firm::data.hacker,"Profiltrennung");
    switchTo(0);check(card.name==prior.name&&firm::data.hacker&&wardrobe::hacker,"Profil wiederherstellen");
    std::ofstream("Firma.txt")<<"EPC_FIRMA_1 -1";firm::load();check(firm::bad&&!firm::store(),"Schreibsperre");
    check(archive::restore(root/"Export")&&archive::sound()&&firm::data.count[131]==1,"Wiederherstellung");
    std::ofstream("Export/Firma.txt")<<"EPC_FIRMA_1 2";
    check(!archive::restore(root/"Export")&&archive::sound()&&firm::data.count[131]==1,"Beschädigten Export ablehnen");
    hub::open(28);selection=4;command(SDLK_RETURN);check(language::english&&language::translate("Einstellungen")=="Settings","Englisch");
    shot("English");command(SDLK_ESCAPE);shot("MenuEN");
    language::english=false;
    for(int j=0;j<11;j++){hub::open(28);command(SDLK_TAB);selection=j;command(SDLK_RETURN);check(!display::on[j],"Deaktivieren");command(SDLK_RETURN);check(display::on[j],"Aktivieren");}
    for(int j=0;j<4;j++){tech::color=j;tech::apply();check(tags[0]!=tags[1],"Farbsatz");}
    tech::write();tech::color=0;tech::init();check(tech::color==3,"Technik gespeichert");
    check(mapped(SDL_GAMEPAD_BUTTON_NORTH)==SDLK_F6&&mapped(SDL_GAMEPAD_BUTTON_BACK)==SDLK_ESCAPE,"Pad-Navigation");
    std::ofstream("Mods/defekt.epmod")<<"EPC_MOD_1 \"kaputt\" \"a\" FIGUR 999";
    hub::open(27);check(mods::packs.size()==1&&mods::rejected==1,"Mod einlesen");
    if(mods::packs.size()!=1)return 5;
    auto old=opt;int rounds=records.rounds;int played=card.a[Games];auto appearance=wardrobe::looks[devId].name;
    command(SDLK_F6);Keys idle[4]{};
    for(int chapterNo=0;chapterNo<3;chapterNo++){
        check(customSession&&scene==Round&&cpuShow&&mods::chapter==chapterNo,"Kampagnenstart");
        shot("Mod"+to_string(chapterNo));
        for(int n=0;n<60000&&scene==Round;n++){tick(idle);mods::advance();hub::finish();}
        check(scene==Result,"Kampagnenende");command(SDLK_RETURN);
    }
    check(!customSession&&panel==27&&old.stage==opt.stage&&records.rounds==rounds&&card.a[Games]==played&&wardrobe::looks[devId].name==appearance,"Mod isoliert");
    command(SDLK_RETURN);check(customSession&&!cpuShow,"Mod Mensch");command(SDLK_ESCAPE);command(SDLK_Q);
    check(!customSession&&panel==27,"Mod zurück");command(SDLK_ESCAPE);
    portal::visible=false;panel=0;scene=Lobby;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;slot[0]=10;slot[1]=32;
    opt={};opt.stage=28;opt.rule=Clocked;opt.seconds=60;startMatch();
    for(int n=0;n<8000&&scene==Round;n++){idle[0]=bot(0);tick(idle);cinema::tickFX();hub::finish();}
    check(card.a[Games]==played+1&&firm::data.attempt>0&&firm::data.success>0&&firm::data.damage>0&&firm::data.duels[32]>0,"Statistik nach echter Partie");
    int locations=0;for(int n:firm::data.heat)locations+=n;
    std::cout<<"Angriffe "<<firm::data.attempt<<" Erfolg "<<firm::data.success<<" Treffer "<<locations<<" / "<<run.stats[0].hits<<std::endl;
    check(locations==run.stats[0].hits,"Alle Treffer erfasst");
    check(firm::data.success<=firm::data.attempt,"Trefferquote");firm::csv();check(fs::file_size("Statistik.csv")>500,"CSV");
    scene=Lobby;hub::open(23);
    for(int j=0;j<4;j++){shot("Statistik"+to_string(j));command(SDLK_RIGHT);}
    hub::shutdown();
    saveFile=root/"Alt120"/"Stempelpass.txt";
    hub::read();firm::load();
    check(!immutable&&card.pic==47&&card.name=="Schicht Süd"&&card.jobs[43]&&card.visits[40]&&card.played[47],"EPC_CARD_3");
    check(!firm::bad&&firm::data.count[299]&&firm::data.experience[47]==9800,"EPC_FIRMA_2");
    check(hub::save()&&firm::store(),"Profil 1.2 migrieren");
    hub::read();firm::load();
    check(!immutable&&!firm::bad&&card.pic==47&&firm::data.count[299]&&firm::data.experience[47]==9800,"Migration 1.2 erneut laden");
    if(fs::exists(root/"Alt130"/"Firma.txt")){
        archive::reload(root/"Alt130");
        check(archive::sound()&&card.name=="Schicht Süd"&&card.pic==47,"EPC_CARD_4");
        check(!corrupt&&book.wear[63]==7&&workshopTools[3]==99,"EPOST_BOOK_7");
        check(!firm::bad&&firm::data.tree==2047&&firm::data.count[299]&&firm::data.seasonNo>=2,"EPC_FIRMA_3");
        int score=firm::data.headlines[0];book.wear[79]=book.earned[79]=7;
        records.heroesHigh=1ULL<<15;records.arenasHigh=1ULL<<15;card.pic=79;
        firm::data.need[79]=96;firm::data.workplaceId[79]=40;
        saveBook();check(!saveFailed&&hub::save()&&firm::store(),"Profil 1.3 migrieren");
        archive::reload(root/"Alt130");
        check(archive::sound()&&book.wear[79]==7&&card.pic==79&&firm::data.need[79]==96&&firm::data.workplaceId[79]==40&&firm::data.headlines[0]==score&&records.heroesHigh==(1ULL<<15)&&records.arenasHigh==(1ULL<<15),"Profil 1.4 wiederherstellen");
    }
    if(fs::exists(root/"Alt140"/"Firma.txt")){
        archive::reload(root/"Alt140");
        check(archive::sound()&&card.pic==47&&firm::data.tree==2047&&firm::data.favors[10],"Übernahme 1.4");
        book.wear[99]=book.earned[99]=7;card.pic=99;firm::data.eggs[249]=1;firm::data.workplaceId[99]=100;
        records.heroesHigh=1ULL<<35;records.arenasHigh=1ULL<<35;
        saveBook();check(!saveFailed&&hub::save()&&firm::store(),"Profil 1.4 migrieren");
        archive::reload(root/"Alt140");
        check(archive::sound()&&book.wear[99]==7&&card.pic==99&&firm::data.eggs[249]&&firm::data.workplaceId[99]==100&&records.heroesHigh==(1ULL<<35)&&records.arenasHigh==(1ULL<<35),"Profil 1.5 wiederherstellen");
    }
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
    std::cout<<count<<" Pruefungen, "<<errors<<" Fehler\n";return errors?1:0;
}
