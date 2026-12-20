#define main epcMain
#include "kr_cpp.cpp"
#undef main
#include <iostream>
namespace scenarios {
int tests=0,errors=0;
SDL_Surface* surface=nullptr;
Keys held[4]{};
void expect(bool ok,string label){
    ++tests;
    if(!ok){++errors;std::cerr<<"Fehler   "<<label<<"    Modus "<<rule<<"    Frame "<<frame<<std::endl;}
}
void snap(string name){
    render();SDL_RenderPresent(r);
    expect(SDL_SavePNG(surface,(name+".png").c_str()),"SDL "+name);
}
void step(){
    tick(held);t+=dt;
}
void finish(){
    for(int i=0;i<12000&&scene==Round;i++)step();
    expect(scene==Result&&desk::sheet.frozen,"Runde abgerechnet");modi::update();
}
void prepareLocal(){
    scene=Lobby;page=0;opt={};opt.rule=Story;opt.expanded=true;
    for(int j=0;j<4;j++){slot[j]=j;mode[j]=!j?1:3;}
}
void wireProgress(){
    online::Writer out;
    modi::write(out,run,1);
    online::Reader input{out.data};Progress copy{};
    expect(modi::read(input,copy)&&input.done(),"Erweiterte Netzwerkfelder");
    auto& a=run.shift;auto& b=copy.shift;
    expect(b.sixth&&!b.fifth&&!b.fourth&&!b.third&&!b.nextGen&&b.mission==a.mission&&b.boss==a.boss&&a.invoice==b.invoice&&b.field.inside==a.field.inside
           &&b.field.signs==a.field.signs&&b.field.jobs==a.field.jobs&&b.field.secrets==a.field.secrets,"Kampagnenfelder übertragen");
    out.data.pop_back();online::Reader torn{out.data};
    expect(!modi::read(torn,copy),"Unvollständige Kampagnenfelder ablehnen");
}
void sixthCampaign(){
    prepareLocal();
    command(SDLK_RETURN);
    expect(modi::visible&&!modi::thirdStory,"Kapitelkarte I");
    command(SDLK_TAB);
    expect(modi::secondStory,"Kapitelkarte II");
    command(SDLK_TAB);
    expect(modi::thirdStory&&!modi::secondStory,"Kapitelkarte III");
    command(SDLK_TAB);
    expect(modi::fourthStory&&!modi::thirdStory,"Kapitelkarte IV");
    command(SDLK_TAB);
    expect(modi::fifthStory&&!modi::fourthStory,"Kapitelkarte V");
    command(SDLK_TAB);
    expect(modi::sixthStory&&!modi::fifthStory,"Kapitelkarte VI");
    command(SDLK_T);expect(modi::career.forked&&modi::career.branch,"Zeitlinie kopiert");
    command(SDLK_T);expect(!modi::career.branch,"Original wieder aktiv");
    for(int id=0;id<60;id++){
        if(id)command(SDLK_RETURN);
        expect(modi::visible&&modi::career.sixth.chapter==id,"Kapitel "+to_string(id));
        expect(storyText.find(modi::tuesdayBook[id].line)!=string::npos,"Dialogtext");
        if(id%2)command(SDLK_RIGHT);
        t+=2.05f;snap("Dienstag"+to_string(id+1));
        command(SDLK_RETURN);
        expect(scene==Round&&modi::tuesday()&&run.shift.mission==id,"Start "+to_string(id+1));
        expect(run.shift.choice==id%2,"Dialogwahl");
        for(int frameId=0;frameId<12000&&scene==Round;frameId++){
            step();
            if(frame==114&&modi::battle())snap("Boss"+to_string(run.shift.boss));
            if(frame==114&&!modi::battle())snap("Auftrag"+to_string(id+1));
            if(frame==75&&modi::battle()&&run.shift.boss==56)snap("Prime");
        }
        expect(scene==Result&&run.passed&&modi::career.sixth.chapter==id+1,"Teamfortschritt "+to_string(id+1));
        if(!run.passed)break;
        modi::update();expect(!modi::writeError&&!modi::career.dirty,"Schichtfolge gespeichert");
        wireProgress();
        auto packet=online::makeView(1);
        expect(!online::receiveView(packet.substr(0,packet.size()-1)),"Unvollständige Übertragung abgelehnt");
        if(id==59){
            expect(online::receiveView(packet)&&modi::tuesday()&&run.shift.mission==59&&run.shift.boss==56
                   &&run.passed&&scene==Result,"Abschluss übertragen");
            snap("Siegertreppe");t+=1.3f;snap("Finale");
        }
    }

    expect(!modi::career.mission&&!modi::career.second.chapter&&modi::career.sixth.chapter==60,"Getrennte Kampagnen");
    expect(modi::career.sixth.votes==30,"Dialogentscheidungen gespeichert");
    auto profile=saveFile;saveFile.clear();modi::readSeason();
    saveFile=profile;modi::readSeason();
    expect(modi::sixthStory&&modi::career.sixth.chapter==60&&modi::career.endings6,"Nach Neustart geladen");
    prepareLocal();command(SDLK_RETURN);snap("Kampagnenabschluss");
    command(SDLK_F);expect(modi::endingShelf,"Endengalerie öffnen");snap("Endengalerie");
    command(SDLK_ESCAPE);expect(modi::visible&&!modi::endingShelf,"Zurück zur Kapitelkarte");
    command(SDLK_N);
    expect(modi::resetting,"Neustart angefordert");
    command(SDLK_ESCAPE);
    expect(modi::career.sixth.chapter==60,"Abbruch ohne Datenverlust");
    command(SDLK_RETURN);command(SDLK_F6);
    expect(scene==Round&&onlyBots()&&run.shift.mission==0&&modi::tuesday(),"F6 innerhalb der Kapitelkarte");
    finish();
    expect(modi::career.sixth.chapter==60&&modi::demo.sixth.chapter==1,"KI-Fortschritt getrennt");
}
void sports(){
    for(int id=-1;id<12;id++){
        prepareLocal();opt.rule=DeskGames;opt.stage=89;
        command(SDLK_RETURN);
        expect(modi::visible,"Disziplinen-Auswahl");
        if(id==-1)modi::click(600,140);
        else modi::click(id<6?341:951,199+63*(id%6));
        expect(modi::focus==id+1,"Sport per Maus");
        if(id==-1)snap("Sportauswahl");
        command(SDLK_F6);
        expect(scene==Round&&rule==DeskGames&&onlyBots(),"Sport mit F6 gestartet");
        expect(modi::sportPick==id&&(id==-1||run.shift.room.index==id),"Sport übernommen");
        for(int j=0;j<390&&scene==Round;j++)step();
        snap("Disziplin"+to_string(id));
        finish();
        int score=0;for(auto a:run.stats)score+=a.points;
        std::cout<<"Sport "<<id<<" Punkte "<<score<<std::endl;
        expect(score>0,"Mindestens ein Wertungspunkt");
    }
}
void showcase(){
    for(int id=PunchOut;id<RuleCount;id++){
        prepareLocal();opt.rule=id;opt.stage=80+id-PunchOut;
        command(SDLK_F6);
        expect(scene==Round&&rule==id&&onlyBots()&&stage==opt.stage,"F6 startet mit gewählter Bühne");
        for(int j=0;j<244&&scene==Round;j++)step();
        snap("Runde"+to_string(id));
        online::Writer out;modi::write(out,run,5);
        online::Reader input{out.data};Progress copy{};
        expect(modi::read(input,copy)&&input.done(),"Netzwerk");
        for(int n=0;n<12000&&scene==Round;n++){
            step();
        }
        expect(scene==Result&&desk::sheet.frozen,"Runde abgerechnet");
        t+=1.4f;snap("Ergebnis"+to_string(id));
    }
}
}
int main(){
    namespace fs=std::filesystem;
    using namespace scenarios;
    auto dir=fs::temp_directory_path()/("EPC150-Modi-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
    if(!fs::create_directory(dir))return 2;
    if(!SDL_Init(0))return 3;
    surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 4;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    saveFile=dir/"Testprofil";
    portal::enabled=true;portal::visible=false;
    sixthCampaign();showcase();sports();
    prepareLocal();hub::open(53);
    hub::campus::club={};hub::campus::club.games=1;
    for(int id=-1;id<11;id++){
        hub::campus::discipline=id;command(SDLK_F6);
        expect(scene==Round&&rule==DeskGames&&onlyBots()&&modi::sportPick==id,"Sportmanager F6 "+to_string(id));
        for(int n=0;n<5300&&scene==Round;n++)step();
        expect(scene==Result&&run.stats[0].points+run.stats[1].points>0,"Wertung im Sportmanager "+to_string(id));
        command(SDLK_ESCAPE);
        expect(scene==Lobby&&hub::panel==53,"Sportmanager Rückkehr");
    }
    hub::campus::club={};hub::campus::club.games=1;
    hub::campus::discipline=11;
    command(SDLK_F6);
    expect(scene==Round&&rule==DeskGames&&modi::sportId()==11&&onlyBots()&&p[0].k==0&&p[1].k==19,"Sportmanager F6 Klaus gegen Fred");
    int first=-1;
    for(int j=0;j<620&&scene==Round;j++){
        step();
        if(first<0&&(run.stats[0].hits||run.stats[1].hits)){
            first=frame;snap("DerbyKontakt");
            expect(p[0].stress+p[1].stress>0,"Derby: echter Kampfschaden");
        }
    }
    expect(first>0&&first<=120&&run.stats[0].hits&&run.stats[1].hits,"Derby: früher Kontakt und beidseitige Treffer");
    std::cout<<"Derby erster Treffer "<<first<<" / Treffer "<<run.stats[0].hits<<" + "<<run.stats[1].hits<<std::endl;
    command(SDLK_ESCAPE);
    expect(hub::panel==53&&scene==Lobby,"Derby zum Sportmanager zurück");
    command(SDLK_ESCAPE);
    hub::panel=0;portal::visible=false;
    prepareLocal();opt.rule=Classic;opt.lives=1;cpuShow=false;begin();frame=0;
    p[0].x=-200;p[0].y=920;step();
    expect(council::eligible(0),"Beobachten nach Ausscheiden");
    for(bool english:{false,true}){
        language::english=english;
        snap(english?"Spectator":"Beobachtung");
    }
    language::english=false;
    fs::remove(dir/"Schichtfolge100.txt");if(fs::is_empty(dir))fs::remove(dir);
    SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();
    std::cout<<tests<<" UI-Prüfungen / "<<errors<<" Fehler\n";
    return errors?1:0;
}
