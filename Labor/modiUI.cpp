#define main epcMain
#include "kr_cpp.cpp"
#undef main
int main(){
    namespace fs=std::filesystem;
    if(!SDL_Init(0))return 2;
    auto surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 3;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    int checks=0,errors=0;
    auto expect=[&](bool ok,const string& name){
        ++checks;
        if(!ok){std::cerr<<"FEHLER   "<<name<<"   "<<rule<<"    "<<frame<<std::endl;++errors;}
    };
    auto snap=[&](string name){
        render();SDL_RenderPresent(r);
        expect(SDL_SavePNG(surface,(name+".png").c_str()),"SDL-Bild "+name);
    };
    auto dir=fs::temp_directory_path()/("EPC-Modi-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
    if(!fs::create_directory(dir))return 4;
    saveFile=dir/"Testprofil";
    auto progressFile=dir/"Schichtfolge100.txt";
    Keys k[4]{};
    auto playRound=[&]{
        for(int i=0;i<12000&&scene==Round;i++)tick(k);
        expect(scene==Result,"Abrechnung "+rules[opt.rule]);modi::update();
    };
    portal::enabled=true;portal::visible=false;
    for(int id=0;id<RuleCount;id++){
        scene=Lobby;opt={};opt.rule=id;opt.seconds=30;opt.stage=id%6;
        slot[0]=id;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;
        command(SDLK_F6);
        expect(!modi::visible&&scene==Round&&onlyBots()&&p[0].mode==3,"F6 "+rules[id]);
        if(id!=Practice)playRound();
        else for(int i=0;i<1350;i++)tick(k);
        scene=Lobby;mode[0]=3;command(SDLK_RETURN);
        expect(!modi::visible&&scene==Round&&onlyBots(),"Nur KI mit ENTER "+rules[id]);
        scene=Lobby;std::fill_n(mode,4,0);command(SDLK_F6);
        expect(scene==Round&&living()>=(solo(id)||id==Chief?1:2),"Leere Plätze "+rules[id]);
        scene=Lobby;modi::update();
    }
    expect(!fs::exists(progressFile)&&!records.rounds,"KI ohne Profiländerung");
    mode[0]=1;mode[1]=3;slot[0]=0;slot[1]=1;
    for(int id=Cup;id<RuleCount;id++){
        scene=Lobby;opt={};opt.rule=id;
        command(SDLK_RETURN);
        if(modi::visible){
            if(id==Cup){command(SDLK_RIGHT);command(SDLK_RIGHT);command(SDLK_DOWN);expect(modi::tree.size==32&&modi::treePage==1,"32er-Baum");
                command(SDLK_TAB);expect(modi::chart,"Baumansicht");snap("Turnierbaum");command(SDLK_TAB);}
            if(id==Sandbox){
                command(SDLK_RIGHT);
                for(int j=0;j<5;j++)command(SDLK_DOWN);
                command(SDLK_LEFT);
                expect(modi::draft.event==int(std::size(events))+1,"Sandbox bis zum letzten Ereignis");
                for(int pick=int(std::size(events))-1;pick>29;pick--){
                    expect(modi::draft.event==pick+2,"Ereignis "+events[pick]);command(SDLK_LEFT);
                }
                command(SDLK_DOWN);command(SDLK_RIGHT);
            }
            snap("Start"+to_string(id));command(SDLK_RETURN);
        }
        if(id==Mole||id==Undercover){expect(modi::revealed,"Rollenkarten");snap(id==Mole?"Geheim":"Maulwurf");command(SDLK_RETURN);}
        expect(scene==Round&&!modi::visible&&p[0].mode==1,"Lokaler Start");
        if(id==Sandbox)expect(modi::scale()>1.29f&&opt.eventPick==29&&timed(),"Sandbox an");
        for(int i=0;i<248&&scene==Round;i++)tick(k);
        snap("Runde"+to_string(id));playRound();snap("Ende"+to_string(id));
        if(id==Cup){
            expect(modi::career.cup.size==32&&modi::career.cup.played==1,"Erstes Pokalduell");
            command(SDLK_RETURN);expect(modi::visible&&modi::tree.played==1,"Turnierfortsetzung");
            command(SDLK_N);command(SDLK_ESCAPE);
            expect(modi::career.cup.played==1,"Abgebrochener Neustart");
        }
        scene=Lobby;modi::update();
        if(id==Sandbox)expect(opt.eventPick==-1&&!opt.expanded&&opt.chaos,"Sandbox aus");
    }
    expect(fs::exists(progressFile)&&modi::career.mission==1,"Erstes Storykapitel");
    int played=modi::career.cup.played;
    saveFile.clear();modi::readSeason();
    expect(!modi::career.cup.size&&!modi::career.mission,"Leerer Profilpfad");
    saveFile=dir/"Testprofil";modi::readSeason();
    expect(modi::career.cup.played==played&&modi::career.mission==1,"Profil neu geladen");
    opt.rule=Story;
    for(int mission=1;mission<=10;mission++){
        command(SDLK_RETURN);expect(modi::visible,"Kapitelkarte");
        if(mission%2)command(SDLK_RIGHT);
        snap("Kapitel"+to_string(mission));command(SDLK_RETURN);
        expect(scene==Round&&run.shift.mission==mission,"Fortsetzung in Kapitel "+to_string(mission+1));
        for(int j=0;j<235&&scene==Round;j++)tick(k);
        if(modi::battle())snap("Boss"+to_string(run.shift.boss));
        playRound();
        expect(run.passed,"KI-Kollege erledigt Kapitel "+to_string(mission+1));
        if(!run.passed)break;
    }
    scene=Lobby;opt.rule=Night;command(SDLK_RETURN);
    if(modi::pendingPerk()){
        command(SDLK_RIGHT);command(SDLK_RIGHT);snap("Verstaerkung");command(SDLK_RETURN);
        expect(run.shift.ability[2]==1,"Verstärkung gewählt");
        command(SDLK_ESCAPE);command(SDLK_Q);command(SDLK_RETURN);
        expect(!modi::pendingPerk()&&modi::career.medals[2]==1,"Kein doppelter Bonus nach Abbruch");
    }
    command(SDLK_ESCAPE);
    saveFile.clear();modi::readSeason();
    std::ofstream(progressFile)<<"EPOST_SCHICHT_1 0 0 1 0 0 0 0 0 8";
    auto bytes=fs::file_size(progressFile);
    saveFile=dir/"Testprofil";modi::readSeason();
    modi::career.dirty=true;modi::flushSeason();
    expect(modi::loadError&&fs::file_size(progressFile)==bytes,"Defekte Datei bleibt erhalten");
    fs::remove(progressFile);fs::remove(dir);
    SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();
    std::cout<<checks<<" UI-Prüfungen   /   "<<errors<<" Fehler\n";
    return errors?1:0;
}
