#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    namespace fs=std::filesystem;
    int failures=0;
    auto require=[&](bool ok,string name){std::cout<<(ok?"OK ":"FEHLER ")<<name<<std::endl;if(!ok)++failures;};
    if(!SDL_Init(0))return 2;
    SDL_Surface* canvas=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(canvas);if(!r)return 2;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    auto picture=[&](string name){
        hub::renderFrame(.5f);SDL_RenderPresent(r);
        require(SDL_SavePNG(canvas,(name+".png").c_str()),name);
    };
    saveFile=fs::current_path()/"Stempelpass.txt";
    if(!fs::exists(saveFile))return 2;
    portal::enabled=true;hub::init();portal::enter();t=3.6f;
    require(!corrupt&&records.rounds==8&&records.kos==1&&progress.hero==9&&progress.next==6&&plans[0].name=="Bühne 1","0.9.0 Profil");
    book.earned[20]=7;book.wear[20]=5;saveBook();book={};readBook();
    require(!corrupt&&book.wear[20]==5&&fs::exists("Stempelpass.txt.bak"),"Profil 4 mit Backup");
    picture("Start");
    command(SDLK_RIGHT);command(SDLK_DOWN);command(SDLK_RETURN);
    require(hub::panel==8,"Menü Ausweis");picture("Ausweis");
    hub::card.name="Schicht Süd";require(hub::save(),"Ausweis sichern");
    hub::switchTo(1);require(!records.rounds&&hub::card.name!="Schicht Süd","Getrenntes Profil");
    hub::switchTo(0);require(records.rounds==8&&hub::card.name=="Schicht Süd","Profil zurück");
    command(SDLK_ESCAPE);
    for(auto k:{SDLK_R,SDLK_E,SDLK_T,SDLK_R,SDLK_O})command(k);
    require(portal::retro&&portal::visible,"Retro");picture("Retro");portal::retro=false;
    for(int n:{10,16,17}){portal::dispatch(n);picture("Panel"+to_string(n));command(SDLK_ESCAPE);}
    require(hub::prizes().size()>=300,"Trophäen");
    for(int n=21;n<28;n++){
        portal::dispatch(n);require(hub::panel==n+1,"Firmenseite "+to_string(n));picture("Firma"+to_string(n));
        if(n==27){command(SDLK_TAB);picture("Grafik");command(SDLK_TAB);picture("Sicherung");}
        command(SDLK_ESCAPE);
    }
    portal::dispatch(12);
    for(auto k:{SDLK_B,SDLK_P,SDLK_G,SDLK_J,SDLK_X,SDLK_B,SDLK_I})command(k);
    require(workshopTools==std::array<int,4>{1,1,1,1},"Arenaaustausch");
    std::ofstream("Arena.epc")<<"EPC_ARENA_1 0 0 -99";
    command(SDLK_I);require(workshopTools[0]==1&&usable(workshop),"Defekter Import");
    command(SDLK_T);require(scene==Round&&testBench&&stage==6,"Testschicht");
    command(SDLK_ESCAPE);require(scene==Lobby&&page==2&&!testBench,"Zurück in Werkstatt");
    command(SDLK_2);command(SDLK_RETURN);readBook();
    require(!corrupt&&plans[1].tools[0]==1&&workshopTools[3]==1,"Bühnenoptionen");
    Keys idle[4]{};
    for(int s=0;s<arenaCount;s++){
        opt={};opt.stage=s;opt.expanded=true;mode[0]=1;mode[1]=mode[2]=mode[3]=3;
        for(int i=0;i<4;i++)slot[i]=(s+i*6)%castSize;
        startMatch(false,true);
        for(int j=0;j<390;j++)tick(idle);
        picture("Buehne"+to_string(s));
        auto view=online::makeView();
        {studio::Restore guard;require(online::receiveView(view),"Netzbild "+to_string(s));}
        scene=Lobby;
    }
    require(!hub::card.a[hub::XP],"Keine KI-Punkte");
    opt={};opt.rule=Clocked;opt.seconds=30;opt.stage=15;
    slot[0]=10;slot[1]=9;mode[2]=mode[3]=0;mode[0]=1;mode[1]=3;
    startMatch();hub::motion=true;
    for(int j=0;j<3000&&scene==Round;j++){
        idle[0]=bot(0);hub::previous();tick(idle);studio::record();hub::finish();
        if(j==290)picture("Kamera");
    }
    require(scene==Result&&hub::card.a[hub::Games]==1&&hub::card.a[hub::XP]>=35,"Gewertete Schicht");
    auto xp=hub::card.a[hub::XP];hub::finish();hub::read();
    require(hub::card.a[hub::XP]==xp&&hub::card.a[hub::Games]==1,"Keine doppelte Gutschrift");
    scene=Lobby;hub::open(9);picture("Zeitung");
    require(studio::length()>700&&studio::save(),"Komplettes Replay schreiben");
    auto filmCount=studio::length();studio::tape={};
    require(studio::load()&&filmCount==studio::length(),"Replay lesen");
    std::ofstream(studio::location(),std::ios::binary)<<"EPC8 1 0\n50\nkaputt";
    require(!studio::load()&&filmCount==studio::length(),"Abgeschnittenes Replay");
    hub::open(13);command(SDLK_RIGHT);require(studio::index==1,"Einzelbild");
    command(SDLK_E);command(SDLK_P);picture("Studio");
    command(SDLK_A);hub::update(.1f);require(studio::index>=3,"Highlights");
    command(SDLK_H);studio::index=studio::length()-240;command(SDLK_V);
    for(int i=0;i<250&&studio::remaining;i++)render();
    require(!studio::remaining&&!studio::clip.failed&&fs::exists(studio::clip.file),"AVI");
    require(scene==Lobby&&mode[0]==1&&slot[0]==10,"Studio isoliert");
    hub::discard();clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);
    canvas=SDL_CreateSurface(2560,1080,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(canvas);if(!r)return 2;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);hub::panel=0;portal::enter();hub::resize();
    require(hub::wings==213,"Ultrabreit");picture("Ultrabreit");
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
    if(!SDL_InitSubSystem(SDL_INIT_AUDIO))return 4;
    SDL_AudioSpec spec{SDL_AUDIO_F32,2,44100};
    music=SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,&spec,nullptr,nullptr);
    if(!music)return 5;
    Speaker singer;hub::open(16);opt.music=true;
    for(int i=0;i<int(std::size(hub::songs));i++){
        hub::track=i;playMusic(singer);
        require(SDL_GetAudioStreamQueued(music)>0,"Jukebox "+to_string(i+1));
        SDL_ClearAudioStream(music);
    }
    SDL_DestroyAudioStream(music);music=nullptr;
    hub::shutdown();clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
    std::cout<<failures<<" Fehler"<<std::endl;
    return failures?1:0;
}
