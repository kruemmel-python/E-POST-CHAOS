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
    expect(b.nextGen&&b.mission==a.mission&&b.boss==a.boss&&a.invoice==b.invoice&&b.field.inside==a.field.inside
           &&b.field.signs==a.field.signs&&b.field.jobs==a.field.jobs&&b.field.secrets==a.field.secrets,"Kampagnenfelder übertragen");
    out.data.pop_back();online::Reader torn{out.data};
    expect(!modi::read(torn,copy),"Unvollständige Kampagnenfelder ablehnen");
}
void story(){
    prepareLocal();
    command(SDLK_RETURN);
    expect(modi::visible&&!modi::secondStory,"Erste Kampagne");
    command(SDLK_TAB);
    expect(modi::secondStory,"Zweite Kampagne");
    bool archiveSeen=false;
    for(int id=0;id<15;id++){
        if(id)command(SDLK_RETURN);
        expect(modi::visible&&modi::career.second.chapter==id,"Kapitelkarte "+to_string(id));
        if(id%2)command(SDLK_RIGHT);
        t+=2.05f;snap("Betriebsstillstand"+to_string(id+1));
        command(SDLK_RETURN);
        expect(scene==Round&&modi::blackout()&&run.shift.mission==id,"Kapitel "+to_string(id+1));
        expect(run.shift.choice==id%2,"Dialogwahl");
        for(int frameId=0;frameId<12000&&scene==Round;frameId++){
            step();
            if(frame==114&&modi::battle())snap("Maschine"+to_string(run.shift.boss));
            if(modi::secretRoom()&&!archiveSeen){snap("Geheimarchiv");wireProgress();archiveSeen=true;}
        }
        expect(scene==Result&&run.passed&&modi::career.second.chapter==id+1,"Teamfortschritt");
        if(!run.passed)break;
        modi::update();expect(!modi::writeError&&!modi::career.dirty,"Schichtfolge gespeichert");
        wireProgress();
        if(id==14){
            auto packet=online::makeView(1);
            int damage=run.shift.invoice;
            expect(!online::receiveView(packet.substr(0,packet.size()-1)),"Abgeschnittenes Finalbild ablehnen");
            expect(online::receiveView(packet)&&modi::blackout()&&run.shift.mission==14&&run.shift.boss==13
                   &&run.shift.invoice==damage&&run.passed&&scene==Result,"Finalbild mit echter Schadenssumme übertragen");
            snap("Startpodest");t+=1.3f;snap("Siegertreppe");
            display::on[display::Victory]=false;
            snap("ReduzierteAnimation");display::on[display::Victory]=true;
        }
    }
    expect(archiveSeen,"Geheimraum wirklich betreten");
    expect(modi::career.mission==0&&modi::career.second.chapter==15,"Getrennte Kampagnen");
    expect(modi::career.second.votes==0x5555,"Dialogentscheidungen gespeichert");
    auto profile=saveFile;saveFile.clear();modi::readSeason();
    saveFile=profile;modi::readSeason();
    expect(modi::secondStory&&modi::career.second.chapter==15,"Nach Neustart geladen");
    prepareLocal();command(SDLK_RETURN);snap("Kampagnenabschluss");command(SDLK_N);
    expect(modi::resetting,"Neustart angefordert");
    command(SDLK_ESCAPE);
    expect(modi::career.second.chapter==15,"Abbruch ohne Datenverlust");
    command(SDLK_RETURN);command(SDLK_F6);
    expect(scene==Round&&onlyBots()&&run.shift.mission==0&&modi::blackout(),"F6 innerhalb der Kapitelkarte");
    finish();
    expect(modi::career.second.chapter==15&&modi::demo.second.chapter==1,"KI-Fortschritt getrennt");
}
void vehicles(){
    prepareLocal();
    mode[1]=2;
    opt.rule=Forklift;
    command(SDLK_RETURN);
    held[0].move=1;held[1].move=-1;held[0].guard=true;
    for(int i=0;i<181;i++)step();
    held[0].guard=false;
    expect(run.shift.field.marker[0]>0&&p[0].x>p[1].x,"Lokale Fahrsteuerung und Spurwechsel");
    snap("Stapler");finish();
    expect(run.shift.invoice==shiftFX::damage,"Sachschaden übernommen");
    held[0]=held[1]={};
    prepareLocal();opt.rule=Royale;command(SDLK_RETURN);
    for(int i=0;i<159;i++)step();
    snap("Rundkurs");
    expect(run.shift.field.remaining==16,"16 Bürostühle beim Start");
    finish();
    expect(run.shift.field.remaining<=1&&run.shift.invoice>=15*85,"Ausgeschiedene Drehstühle");
    snap("Podesteinzug");t+=1.5f;snap("Stuhlmeister");
}
void classic(){
    prepareLocal();opt.rule=Teams;command(SDLK_F6);
    finish();snap("Einzug");t+=1.1f;snap("Teamsieg");
    expect(winner>=0,"Sieger im Schichtduell");
    command(SDLK_TAB);expect(personnel::detail==desk::sheet.id,"Abrechnung erhalten");
    command(SDLK_TAB);command(SDLK_R);expect(scene==Replay,"Zeitlupe erhalten");command(SDLK_ESCAPE);
}
}
int main(){
    namespace fs=std::filesystem;
    using namespace scenarios;
    auto dir=fs::temp_directory_path()/("EPC110-Modi-"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
    if(!fs::create_directory(dir))return 2;
    if(!SDL_Init(0))return 3;
    surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 4;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    saveFile=dir/"Testprofil";
    portal::enabled=true;portal::visible=false;
    prepareLocal();slot[2]=31;slot[3]=32;snap("Schichtplan");
    for(int k=0;k<castSize;k++){
        if(k&&k%11==0)click(970,580,SDL_BUTTON_LEFT);
        click(360+56*(k%11),580,SDL_BUTTON_LEFT);
        expect(slot[0]==k,"Figurenwahl "+to_string(k));
        if(k%11==10)snap("Auswahl"+to_string(k/11+1));
    }
    click(970,580,SDL_BUTTON_LEFT);expect(slot[0]==(castSize-1)%11,"Figurenwahl umlaufend");
    click(310,580,SDL_BUTTON_LEFT);expect(slot[0]==castSize-1,"Figurenwahl rückwärts");
    click(700,646,SDL_BUTTON_LEFT);expect(modi::secondStory,"Kampagne per Klick wechseln");
    command(SDLK_B);expect(!modi::secondStory&&modi::thirdStory,"Kampagne III");
    command(SDLK_B);expect(modi::fourthStory,"Kampagne IV");
    command(SDLK_B);expect(!modi::secondStory&&!modi::thirdStory&&!modi::fourthStory,"Kampagne per Taste zurück");
    story();vehicles();classic();
    fs::remove(dir/"Schichtfolge100.txt");fs::remove(dir);
    SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();
    std::cout<<tests<<" UI-Prüfungen / "<<errors<<" Fehler\n";
    return errors?1:0;
}
