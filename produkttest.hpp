#pragma once
#include "spur.hpp"
template<class Check,class Snap>
void productTests(Check check,Snap snap){
    online::leave();scene=Lobby;page=0;help=false;biography=false;online::panel=false;settings::visible=false;
    saveFile="Migration.txt";corrupt=false;
    std::ofstream(saveFile)<<"7 8 2 0 0 1 4 3 2\n172 936 535\n315 247 409\n753 227 409\n531 218 292\n";
    readBook();check(!corrupt&&records.kos==8&&plans[0].platforms[1].w==247,"Altprofil und Einzelarena");
    openPage(2);pageKey(SDLK_2);pageKey(SDLK_RIGHT);pageKey(SDLK_RETURN);
    check(page==0&&plans[1].platforms[1].x==330&&!saveFailed,"Zweite Arena angelegt");
    openPage(2);pageKey(SDLK_N);draftName="Frühschicht";pageKey(SDLK_RETURN);readBook();
    check(plans[1].name=="Frühschicht","Umbenennung UTF-8");
    pageKey(SDLK_1);pageKey(SDLK_L);pageKey(SDLK_RETURN);
    check(pending==1&&page==2,"Ueberschreiben braucht Bestaetigung");pageKey(SDLK_ESCAPE);
    pageKey(SDLK_DELETE);check(pending==2&&!plans[0].name.empty(),"Loeschen braucht Bestaetigung");
    pageKey(SDLK_ESCAPE);pageKey(SDLK_RETURN);pageKey(SDLK_RETURN);
    check(workshop[1].x==315&&opt.stage==6&&usable(workshop),"Laden, bestaetigen, aktivieren");
    Layout invalid=workshop;invalid[1]=invalid[2];check(!usable(invalid),"Ueberlappung abgelehnt");
    for(int j=1;j<4;j++)invalid[j]={float(125+j*238),133,215};
    check(!usable(invalid),"Unerreichbare Plattform abgelehnt");
    opt={};opt.rule=Tour;opt.difficulty=2;opt.gravity=0;opt.frequency=2;opt.hardTour=true;
    slot[0]=4;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;cpuShow=false;
    progress={};chapter=0;begin();p[1].hp=0;evaluate();
    auto old=records;progress={};readBook();
    check(progress.next==1&&progress.hero==4&&progress.rules.difficulty==2&&progress.rules.hardTour&&progress.rules.frequency==2&&progress.rules.gravity==0,"Checkpoint nach abgeschlossenem Einsatz");
    scene=Lobby;slot[0]=7;startMatch();check(restartAsk,"Fortsetzen angeboten");
    command(SDLK_RETURN);check(chapter==1&&scene==Round&&p[0].k==4&&old.rounds==records.rounds&&old.cups==records.cups,"Fortsetzen ohne Gutschrift");
    scene=Lobby;startMatch();command(SDLK_R);check(chapter==0&&scene==Round,"Letzten Einsatz wiederholen");
    scene=Lobby;startMatch(false,true);p[1].hp=0;evaluate();readBook();
    check(progress.next==1&&records.rounds==old.rounds,"KI ohne Profilzugriff");
    scene=Lobby;startMatch();command(SDLK_ESCAPE);check(progress.next==1&&!restartAsk,"Neustart abgesagt");
    startMatch();command(SDLK_N);readBook();check(progress.next==0&&chapter==0,"Neustart bestaetigt");
    std::ofstream("Migration.txt.tmp")<<"EPOST_BOOK_2\n";readBook();check(!corrupt&&records.kos==8,"Unterbrochenes Schreiben");
    auto real=saveFile;saveFile="Readonly.txt";
    std::ofstream(saveFile)<<"original";
    bool locked=SetFileAttributesW(saveFile.c_str(),FILE_ATTRIBUTE_READONLY);saveBook();
    string content;std::ifstream(saveFile)>>content;
    check(locked&&saveFailed&&content=="original","Schreibschutz bewahrt Original");
    SetFileAttributesW(saveFile.c_str(),FILE_ATTRIBUTE_NORMAL);
    std::ofstream(saveFile)<<"EPOST_BOOK_2\n9 8";readBook();saveBook();
    check(corrupt&&saveFailed&&records.kos==8&&std::filesystem::file_size(saveFile)==string("EPOST_BOOK_2\r\n9 8").size(),"Beschaedigtes Profil bleibt unangetastet");
    saveFile=real;readBook();saveFile.clear();
    opt={};opt.stage=6;scene=Lobby;mode[2]=mode[3]=3;
    begin();frame=2;capture();auto view=online::makeView();auto wrong=view;wrong[1]=5;
    check(!online::receiveView(wrong),"Protokoll 5 abgelehnt");
    check(online::receiveView(view)&&decks[1].x==315&&decks[1].w==247,"Geladene Arena im Netzbild");
    startFilm();tick(nullptr);check(scene==Replay&&decks[1].x==315&&decks[1].w==247,"Geladene Arena im Replay");stopFilm();
    check(!online::parseInvite("EPOST5|127.0.0.1|47931|00000000|bad"),"Alte Einladung abgelehnt");
    std::error_code ec;
    check(std::filesystem::is_regular_file(manualPath(),ec),"F8 PDF am Programmort");
    recordTrace("Produkt.trace");
    opt={};opt.stage=5;for(int i=0;i<4;i++){mode[i]=3;slot[i]=i;}
    begin();frame=256;
    for(int i=0;i<4;i++){p[i].x=640;p[i].y=535;p[i].ground=0;}
    snap("Dichte.png");
    begin();frame=1;
    std::ofstream perf("Last.csv");
    perf<<"n,scene,tick_us,render_us,working_bytes,effects\n";
    Keys k[4]{};
    for(int n=0;n<1500;n++){
        if(n==1100)startFilm();
        if(scene==Result){begin();frame=1;}
        auto a=SDL_GetTicksNS();tick(k);auto b=SDL_GetTicksNS();
        if(n%5==0){render();SDL_RenderPresent(r);}
        auto end=SDL_GetTicksNS();
        PROCESS_MEMORY_COUNTERS stats{};K32GetProcessMemoryInfo(GetCurrentProcess(),&stats,sizeof(stats));
        perf<<n<<","<<scene<<","<<(b-a)/1000.<<","<<(n%5==0?(end-b)/1000.:0)<<","<<stats.WorkingSetSize<<","<<fx.size()<<"\n";
    }
    check(scene==Replay,"Lastprobe bis Replay");
}
