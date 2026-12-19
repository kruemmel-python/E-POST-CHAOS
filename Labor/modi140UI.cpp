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
    expect(b.fifth&&!b.fourth&&!b.third&&!b.nextGen&&b.mission==a.mission&&b.boss==a.boss&&a.invoice==b.invoice&&b.field.inside==a.field.inside
           &&b.field.signs==a.field.signs&&b.field.jobs==a.field.jobs&&b.field.secrets==a.field.secrets,"Kampagnenfelder übertragen");
    out.data.pop_back();online::Reader torn{out.data};
    expect(!modi::read(torn,copy),"Unvollständige Kampagnenfelder ablehnen");
}
void fifthCampaign(){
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
    for(int id=0;id<40;id++){
        if(id)command(SDLK_RETURN);
        expect(modi::visible&&modi::career.fifth.chapter==id,"Kapitel "+to_string(id));
        expect(storySpeech.find(modi::mondayBook[id].line)!=string::npos,"Sprechertext");
        if(id%2)command(SDLK_RIGHT);
        t+=2.05f;snap("Montag"+to_string(id+1));
        command(SDLK_RETURN);
        expect(scene==Round&&modi::monday()&&run.shift.mission==id,"Start "+to_string(id+1));
        expect(run.shift.choice==id%2,"Dialogwahl");
        for(int frameId=0;frameId<12000&&scene==Round;frameId++){
            step();
            if(frame==114&&modi::battle())snap("Boss"+to_string(run.shift.boss));
            if(frame==114&&!modi::battle())snap("Auftrag"+to_string(id+1));
            if(frame==75&&modi::battle()&&run.shift.boss==44)snap("DarkRalf");
        }
        expect(scene==Result&&run.passed&&modi::career.fifth.chapter==id+1,"Teamfortschritt "+to_string(id+1));
        if(!run.passed)break;
        modi::update();expect(!modi::writeError&&!modi::career.dirty,"Schichtfolge gespeichert");
        wireProgress();
        auto packet=online::makeView(1);
        expect(!online::receiveView(packet.substr(0,packet.size()-1)),"Unvollständige Übertragung abgelehnt");
        if(id==39){
            expect(online::receiveView(packet)&&modi::monday()&&run.shift.mission==39&&run.shift.boss==44
                   &&run.passed&&scene==Result,"Abschluss übertragen");
            snap("Siegertreppe");t+=1.3f;snap("Finale");
        }
    }

    expect(!modi::career.mission&&!modi::career.second.chapter&&modi::career.fifth.chapter==40,"Getrennte Kampagnen");
    expect(modi::career.fifth.votes==20,"Dialogentscheidungen gespeichert");
    auto profile=saveFile;saveFile.clear();modi::readSeason();
    saveFile=profile;modi::readSeason();
    expect(modi::fifthStory&&modi::career.fifth.chapter==40&&modi::career.endings5,"Nach Neustart geladen");
    prepareLocal();command(SDLK_RETURN);snap("Kampagnenabschluss");
    command(SDLK_F);expect(modi::endingShelf,"Endengalerie öffnen");snap("Endengalerie");
    command(SDLK_ESCAPE);expect(modi::visible&&!modi::endingShelf,"Zurück zur Kapitelkarte");
    command(SDLK_N);
    expect(modi::resetting,"Neustart angefordert");
    command(SDLK_ESCAPE);
    expect(modi::career.fifth.chapter==40,"Abbruch ohne Datenverlust");
    command(SDLK_RETURN);command(SDLK_F6);
    expect(scene==Round&&onlyBots()&&run.shift.mission==0&&modi::monday(),"F6 innerhalb der Kapitelkarte");
    finish();
    expect(modi::career.fifth.chapter==40&&modi::demo.fifth.chapter==1,"KI-Fortschritt getrennt");
}
void showcase(){
    for(int id=MailAll;id<RuleCount;id++){
        prepareLocal();opt.rule=id;opt.stage=56+id-MailAll;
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
    auto dir=fs::temp_directory_path()/("EPC140-Modi-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
    if(!fs::create_directory(dir))return 2;
    if(!SDL_Init(0))return 3;
    surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 4;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    saveFile=dir/"Testprofil";
    portal::enabled=true;portal::visible=false;
    fifthCampaign();showcase();
    fs::remove(dir/"Schichtfolge100.txt");fs::remove(dir);
    SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();
    std::cout<<tests<<" UI-Prüfungen / "<<errors<<" Fehler\n";
    return errors?1:0;
}
