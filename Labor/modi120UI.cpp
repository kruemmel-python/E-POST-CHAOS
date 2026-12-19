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
    expect(b.third&&!b.nextGen&&b.mission==a.mission&&b.boss==a.boss&&a.invoice==b.invoice&&b.field.inside==a.field.inside
           &&b.field.signs==a.field.signs&&b.field.jobs==a.field.jobs&&b.field.secrets==a.field.secrets,"Kampagnenfelder übertragen");
    out.data.pop_back();online::Reader torn{out.data};
    expect(!modi::read(torn,copy),"Unvollständige Kampagnenfelder ablehnen");
}
void thirdCampaign(){
    prepareLocal();
    command(SDLK_RETURN);
    expect(modi::visible&&!modi::thirdStory,"Kapitelkarte I");
    command(SDLK_TAB);
    expect(modi::secondStory,"Kapitelkarte II");
    command(SDLK_TAB);
    expect(modi::thirdStory&&!modi::secondStory,"Kapitelkarte III");
    int seen=0;
    for(int id=0;id<25;id++){
        if(id)command(SDLK_RETURN);
        expect(modi::visible&&modi::career.third.chapter==id,"Kapitel "+to_string(id));
        expect(storySpeech.find(modi::returns[id].voice)!=string::npos,"Sprechertext");
        if(id%2)command(SDLK_RIGHT);
        t+=2.05f;snap("Retouren"+to_string(id+1));
        command(SDLK_RETURN);
        expect(scene==Round&&modi::rebellion()&&run.shift.mission==id,"Start "+to_string(id+1));
        expect(run.shift.choice==id%2,"Dialogwahl");
        for(int frameId=0;frameId<12000&&scene==Round;frameId++){
            step();
            if(frame==114&&modi::battle())snap("Boss"+to_string(run.shift.boss));
            if(modi::secretRoom()&&!seen){snap("Archiv");wireProgress();seen=1;}
        }
        expect(scene==Result&&run.passed&&modi::career.third.chapter==id+1,"Teamfortschritt "+to_string(id+1));
        if(!run.passed)break;
        modi::update();expect(!modi::writeError&&!modi::career.dirty,"Schichtfolge gespeichert");
        wireProgress();
        auto packet=online::makeView(1);
        expect(!online::receiveView(packet.substr(0,packet.size()-1)),"Unvollständige Übertragung abgelehnt");
        if(id==24){
            expect(online::receiveView(packet)&&modi::rebellion()&&run.shift.mission==24&&run.shift.boss==22
                   &&run.passed&&scene==Result,"Abschluss übertragen");
            snap("Siegertreppe");t+=1.3f;snap("Finale");
        }
    }
    expect(seen,"Geheimraum wirklich betreten");
    expect(!modi::career.mission&&!modi::career.second.chapter&&modi::career.third.chapter==25,"Getrennte Kampagnen");
    expect(modi::career.third.votes==0x1555555,"Dialogentscheidungen gespeichert");
    auto profile=saveFile;saveFile.clear();modi::readSeason();
    saveFile=profile;modi::readSeason();
    expect(modi::thirdStory&&modi::career.third.chapter==25&&modi::career.seen,"Nach Neustart geladen");
    prepareLocal();command(SDLK_RETURN);snap("Kampagnenabschluss");
    command(SDLK_F);expect(modi::endingShelf,"Endengalerie öffnen");snap("Endengalerie");
    command(SDLK_ESCAPE);expect(modi::visible&&!modi::endingShelf,"Zurück zur Kapitelkarte");
    command(SDLK_N);
    expect(modi::resetting,"Neustart angefordert");
    command(SDLK_ESCAPE);
    expect(modi::career.third.chapter==25,"Abbruch ohne Datenverlust");
    command(SDLK_RETURN);command(SDLK_F6);
    expect(scene==Round&&onlyBots()&&run.shift.mission==0&&modi::rebellion(),"F6 innerhalb der Kapitelkarte");
    finish();
    expect(modi::career.third.chapter==25&&modi::demo.third.chapter==1,"KI-Fortschritt getrennt");
}
void showcase(){
    for(int id=Weekend;id<RuleCount;id++){
        prepareLocal();opt.rule=id;
        command(SDLK_F6);
        expect(scene==Round&&rule==id&&onlyBots(),"F6 startet");
        for(int j=0;j<244&&scene==Round;j++)step();
        snap("Runde"+to_string(id));
        online::Writer out;modi::write(out,run,5);
        online::Reader input{out.data};Progress copy{};
        expect(modi::read(input,copy)&&input.done(),"Netzwerk");
        if(rule==Undercover)expect(copy.shift.hidden==4,"Zuschauer sieht Maulwurf nicht");
        if(rule==Weekend)expect(copy.shift.field.npc[31].id==run.shift.field.npc[31].id,"32 Plätze übertragen");
        for(int n=0;n<12000&&scene==Round;n++){
            step();
            if(id==Olympics&&frame%720==146)snap("Sport"+to_string(modi::sport()));
        }
        expect(scene==Result&&desk::sheet.frozen,"Runde abgerechnet");
        t+=1.4f;snap("Ergebnis"+to_string(id));
    }
}
}
int main(){
    namespace fs=std::filesystem;
    using namespace scenarios;
    auto dir=fs::temp_directory_path()/("EPC120-Modi-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
    if(!fs::create_directory(dir))return 2;
    if(!SDL_Init(0))return 3;
    surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 4;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    saveFile=dir/"Testprofil";
    portal::enabled=true;portal::visible=false;
    thirdCampaign();showcase();
    fs::remove(dir/"Schichtfolge100.txt");fs::remove(dir);
    SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();
    std::cout<<tests<<" UI-Prüfungen / "<<errors<<" Fehler\n";
    return errors?1:0;
}
