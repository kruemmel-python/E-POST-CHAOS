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
    if(fs::exists("Firma.txt")||fs::exists("TATARUS-150"))return 3;
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
    if(!SDL_Init(SDL_INIT_AUDIO))return 4;
    auto canvas=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);r=SDL_CreateSoftwareRenderer(canvas);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    auto shot=[&](string name){
        renderFrame(.35f);SDL_RenderPresent(r);
        check(SDL_SavePNG(canvas,(name+".png").c_str()),"Bild "+name);
    };
    saveFile=root/"Stempelpass.txt";portal::enabled=true;hub::init();portal::enter();


    namespace ca=hub::campus;
    namespace cc=hub::campus::control;
    auto& d=firm::data;
    auto waitFor=[&](auto condition){
        for(int i=0;i<2000&&!condition();i++){SDL_Delay(10);hub::update(.01f);}
        return condition();
    };
    auto cmd=[&](string line){hub::text(line);command(SDLK_RETURN);};
    auto readAll=[](fs::path p){std::ifstream in(p,std::ios::binary);return string(std::istreambuf_iterator<char>(in),{});};
    settings::output.refresh();settings::reopenGameAudio();
    check(sound&&music,"Separate Spielton- und Musikstreams");
    bool chat=voice::enabled;
    std::vector<voice::Frame> sample=online::jingle(1);
    check(online::saveClip(1,sample)&&online::playAnnouncement(1),"Eigener lokaler Clip");
    online::clearClip();command(SDLK_V);
    check(!ownClips&&!online::playAnnouncement(1)&&voice::enabled==chat,"V sperrt nur eigene Clips");
    command(SDLK_V);check(ownClips&&online::playAnnouncement(1)&&voice::enabled==chat,"V aktiviert eigene Clips");
    online::clearClip();
    portal::visible=false;hub::open(16);command(SDLK_G);playMusic();
    check(hub::lyrics&&music&&SDL_GetAudioStreamQueued(music)>0,"Liedtext und Musik");
    command(SDLK_G);check(!hub::lyrics,"Liedtext aus");command(SDLK_ESCAPE);
    portal::enter();
    leben::open(root);
    if(!waitFor([]{return leben::view.values[99].steps>=5;})){leben::close();return 5;}
    check(firm::store(),"Startprofil");
    auto before=readAll("Firma.txt");auto old=d;
    check(!before.empty(),"Profil vorhanden");
    command(SDLK_3);
    check(waitFor([]{return cc::ritaPhase==2;}),"Rita Startkopie");
    shot("RitaVorher");
    command(SDLK_RETURN);
    check(waitFor([]{return cc::ritaPhase==4;}),"Rita Streit verarbeitet");
    shot("RitaNachher");
    std::cout<<"Rita A/B "<<cc::ritaA<<" "<<cc::ritaB<<std::endl;
    command(SDLK_ESCAPE);
    check(!firm::testing&&!cc::backup&&readAll("Firma.txt")==before,"Rita Originalprofil");
    portal::enter();
    for(auto key:{SDLK_A,SDLK_D,SDLK_M,SDLK_I,SDLK_N})command(key);
    check(panel==56&&firm::testing,"ADMIN");
    if(panel!=56||!waitFor(cc::ready)){std::cout<<"Fehler beim Start "<<panel<<" / "<<leben::view.state<<std::endl;leben::close();return 6;}
    hub::update(.01f);shot("Start");
    for(int k=0;k<100;k++){
        cmd("person "+to_string(k+1));check(cc::who==k&&leben::view.values[k].steps>0&&leben::watched==k,"Live "+to_string(k));
    }
    cmd("person rita");check(cc::who==5,"Rita gefunden");cmd("tempo 0");cmd("zeit 08:15");
    check(d.minutes==495&&ca::speed==0,"Uhr stellen");
    auto contacts=leben::view.values[5].interactions;
    cmd("lob");cmd("streit");cmd("klaeren");
    check(waitFor([&]{return leben::view.values[5].interactions>=contacts+3;}),"Drei Kontakte im Test");
    shot("Rita");
    cmd("pause");hub::update(.02f);SDL_Delay(250);hub::update(.02f);
    auto steps=leben::view.values[5].steps;
    SDL_Delay(300);hub::update(.02f);check(leben::view.values[5].steps==steps,"Neuronale Pause");
    cmd("schritt");check(d.minutes==496,"Eine Minute");cmd("pause");
    cmd("zeit 25:00");check(cc::warning&&d.minutes==496,"Uhrzeit abgelehnt");command(SDLK_DELETE);
    cmd("falsch");check(cc::warning,"Unbekannter Befehl");command(SDLK_ESCAPE);
    hub::text("kaff");command(SDLK_TAB);cmd("999");check(ca::coffee==999,"Vervollständigung");
    cmd("schwerkraft 0");cmd("alle_tanzen");cmd("chef_urlaub");cmd("rita_wutmodus");cmd("ralf_bart 500");
    check(ca::zeroG&&ca::dance&&ca::holiday&&ca::beard&&cc::angry&&ca::actorId==devId,"Effekte");
    cmd("stoerung 99");check(d.faults==99,"Defekte");
    cmd("torsten_reparieren");check(!d.faults,"Reparatur");
    cmd("montag_entfernen");check(d.elapsedDays%7!=0,"Wochentag");
    cmd("wetter 3");check(d.weather==3,"Gewitter");cmd("rufen");check(ca::world.forced==5,"Ruf");cmd("rufen");
    cmd("folgen");check(panel==36&&ca::world.following==5&&d.roomId==ca::employees[5].room,"Verfolgen");
    command(SDLK_F9);cmd("raum 7");check(panel==36&&d.roomId==6,"Personal");
    shot("Effekte");command(SDLK_F9);
    cmd("gegner 2");cmd("arena 3");cmd("ereignis 600");
    for(bool chaos:{false,true}){
        cmd(chaos?"chaos":"duell");
        check(scene==Round&&p[0].k==5&&p[1].k==1&&cpuShow&&::stage==2&&opt.chaos==chaos,"KI-Duell");
        Keys idle[4]{};
        for(int i=0;i<230&&scene==Round;i++){tick(idle);hub::update(dt);}
        if(chaos)check(ev==599,"Ereignis 600 / erhalten "+to_string(ev));
        command(SDLK_ESCAPE);check(panel==56&&scene==Lobby,"Rückkehr");
    }
    cmd("hilfe");check(cc::showHelp,"Hilfe");command(SDLK_ESCAPE);
    cmd("protokoll");check(cc::logging,"Protokoll");shot("Log");command(SDLK_ESCAPE);
    cmd("export");auto csv=readAll("KR-Messwerte.csv");
    check(std::count(csv.begin(),csv.end(),'\n')==101&&!readAll("KR-Protokoll.txt").empty(),"Export");
    cmd("reset");check(cc::confirm==29&&ca::coffee==999,"Bestätigung");cmd("reset");
    if(!waitFor(cc::ready)){leben::close();return 7;}
    check(ca::coffee==0&&!ca::beard&&!ca::dance&&d.repairs==old.repairs&&leben::view.values[5].interactions==contacts,"Originale nach Reset");
    hub::click(600,110,1);check(cc::index==12,"Reiter Personal");
    int id=cc::who;hub::click(625,170,1);check(cc::who==(id+1)%100,"Maus Plus");
    cmd("tempo 0");cmd("raum 7");hub::update(.05f);shot("Personal");
    hub::click(617,193,1);for(int i=0;i<14;i++)hub::update(.1f);check(d.morale==100&&ca::world.effect>0,"Station anklicken");
    hub::click(1130,600,1);check(ca::map,"Karte");shot("Plan");hub::click(50+7*119,120,1);check(ca::destination==7,"Reiseziel");
    for(int i=0;i<90&&ca::destination>=0;i++)hub::update(.1f);
    check(d.roomId==7,"Auf Route angekommen");shot("Rat");
    command(SDLK_R);int target=ca::world.errand;check(target>=0,"Auftrag");command(SDLK_R);
    for(int i=0;i<1500&&ca::destination>=0;i++)hub::update(.1f);
    check(d.roomId==target,"Auftrag erreicht");
    int money=d.cash;command(SDLK_RETURN);check(ca::world.completed==1&&d.cash==money+35,"Auftrag erledigt");
    command(SDLK_F9);cmd("zeit 01:00");
    cmd("person guenther");check(roles[cc::who].name=="GÜNTHER","Namen mit Umlaut suchen");
    cmd("person rita");cmd("person Günther");check(roles[cc::who].name=="GÜNTHER","Umlaut direkt eingeben");
    std::bitset<100> active;
    for(int j=0;j<1440;j++){
        ca::elapse();
        for(int k=0;k<100;k++){
            if(ca::world.crew[k].next>ca::world.shift)active.set(k);
            if(unsigned(ca::employees[k].room)>=100||unsigned(ca::world.crew[k].aim)>=100){leben::close();return 8;}
        }
    }
    check(active.all()&&ca::world.visits>0,"100 Tagespläne und Produktion");
    std::cout<<"Tag: "<<ca::world.decisions<<" Entscheidungen, "<<ca::world.visits<<" Arbeitsvorgänge"<<std::endl;
    ca::save();command(SDLK_ESCAPE);
    check(!firm::testing&&leben::preview==0&&d.minutes==old.minutes&&d.cash==old.cash&&d.roomId==old.roomId&&readAll("Firma.txt")==before,"Unverändertes Profil");
    portal::visible=false;hub::open(22);firm::level=0;firm::door=2;shot("Flur");int site=firm::campusSite(0,2);
    command(SDLK_C);check(panel==36&&d.roomId==site,"Flur zu Station");
    command(SDLK_F9);check(panel==56,"F9");command(SDLK_ESCAPE);check(!firm::testing&&panel==36&&d.roomId==site,"Abbruch während Kopieren");
    hub::open(45);command(SDLK_F6);
    check(panel==45&&ca::speed==60,"Beobachter mit 60-fachem Tempo");
    d.minutes=1254;d.elapsedDays=2;d.weather=1;d.morale=0;d.stock=0;
    d.salary=15;d.breaks=2;d.kitchen=1;d.coffeePrice=1;
    ca::worldAccumulator=0;shot("MoralVorher");
    for(int j=0;j<20;j++)hub::update(.02f);
    check(d.morale>0&&d.minutes>=1260,"Erholung trotz leerem Vorrat");
    shot("MoralNachher");
    leben::close();
    scene=Round;frame=0;radio::reset();radio::add("Erste Zeile",3,300);updateCaptions();
    radio::add("Nächste Zeile",4,300);frame=80;updateCaptions();check(radio::caption=="Erste Zeile","Zeile bleibt lesbar");
    frame=160;updateCaptions();check(radio::caption=="Nächste Zeile","Folgezeile");
    if(music)SDL_DestroyAudioStream(music);
    if(sound)SDL_DestroyAudioStream(sound);
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
    std::cout<<count<<" Prüfungen, "<<errors<<" Fehler"<<std::endl;return errors?9:0;
}
