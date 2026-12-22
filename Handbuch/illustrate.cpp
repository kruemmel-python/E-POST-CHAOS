#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
SDL_Surface* paper;
void canvas(int w,int h,float z=1){
    if(r){clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(paper);}
    paper=SDL_CreateSurface(w,h,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(paper);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);SDL_SetRenderScale(r,z,z);tr={};
}
void wipe(){SDL_SetRenderDrawColor(r,0,0,0,0);SDL_RenderClear(r);tr={};}
void save(string name){
    flush();SDL_RenderPresent(r);
    if(!SDL_SavePNG(paper,("art/"+name+".png").c_str())){std::cerr<<SDL_GetError();exit(5);}
}
void screen(string name){render();save(name);}
void setRound(int level,int game,int one,int two,int n=2){
    opt={};opt.rule=game;opt.stage=level;slot[0]=one;slot[1]=two;
    mode[0]=1;mode[1]=3;mode[2]=mode[3]=n>2?3:0;
    begin();t=1.6f;frame=394;
    p[0].x=438;p[1].x=860;p[0].stress=42;p[1].stress=118;
    p[0].super=68;p[1].super=38;
    if(!timed()&&rule!=Practice)p[0].hp=2;
}
static void edition190(){
    scene=Lobby;portal::visible=false;modi::visible=false;hub::panel=0;
    canvas(2560,1440,2);
    t=3.6f;portal::enter();screen("start100");portal::visible=false;
    online::show();screen("online");
    online::internet::review=true;online::internet::broker="broker.example.org:47935";
    online::internet::creating=true;online::internet::relayOnly=true;online::message.clear();
    screen("create190");online::internet::creating=false;screen("join190");
    online::internet::end(false);online::panel=false;
    hub::open(28);hub::tech::tab=0;screen("lang190");hub::panel=0;
    hub::firm::testing=true;hub::open(36);hub::campus::room(1);
    hub::firm::data.stock=22;hub::firm::key(SDLK_RETURN);screen("action190");
    hub::campus::room(29);hub::firm::data.minutes=359;
    hub::firm::key(SDLK_RETURN);screen("safe190");
    hub::firm::data.minutes=368;hub::firm::key(SDLK_RETURN);screen("closed190");
    namespace ca=hub::campus;
    ca::room(74);ca::x=630;ca::y=480;hub::firm::key(SDLK_RETURN);
    ca::world.resultTime=4.2f;screen("ice200");
    hub::firm::testing=false;
    ca::resetDay();
    leben::open(std::filesystem::current_path()/"Musterprofil200");
    for(int i=0;i<600&&!leben::view.values[79].steps;++i){SDL_Delay(20);ca::senses(.02f);}
    hub::open(56);
    for(int i=0;i<1500&&!ca::control::ready();++i){SDL_Delay(20);hub::update(.02f);}
    if(!ca::control::ready())std::exit(21);
    ca::control::monitor170::shown=true;ca::control::monitor170::tab=5;
    screen("monitor200");ca::control::closeConsole();leben::close();
    hub::panel=0;hub::firm::testing=false;
    ca::stadt::zeitung::open(6);screen("invest200");ca::stadt::setTab(8);screen("training200");
    ca::stadt::visible=false;portal::visible=false;hub::open(29);hub::broadcast::marathon::key(SDLK_M);screen("tv200");
}
int main(){
    SDL_Init(0);t=.64f;
    if(const char* requested=std::getenv("EPOST_MANUAL_LOCALE")){
        int i=0;
        while(i<20&&std::string(requested)!=language::localeCodes[i])++i;
        if(i==20)return 7;
        if(!language::setLocale(i)||language::localeIndex()!=i)return 8;
    }
    if(std::getenv("EPOST_EDITION_ONLY")){edition190();return 0;}
    canvas(900,836);
    for(int k=0;k<castSize;k++){
        wipe();actor(k,k==devId?450:376,795,k==devId?7.1f:7.35f,1,0,0,0,false,true);save("f"+to_string(k));
        wipe();actor(k,298,787,6.65f,1,.95f,1,1);save("a"+to_string(k));
    }
    canvas(432,432,5);t=0;
    for(int j=0;j<10;j++){wipe();tr={143,143};drop={-100,-100,j,300};drawItem();save("i"+to_string(j));}
    canvas(1600,1120,5);wipe();run.chief.x=160;run.chief.y=121;t=2;drawChief();save("boss");
    canvas(2560,1440,2);
    t=.4;screen("lobby");
    t=3.6f;portal::enter();screen("start100");portal::visible=false;
    {
        auto savedRng=rng;
        portal::enter();command(SDLK_RETURN);screen("kursWahl");
        command(SDLK_F12);command(SDLK_DOWN);command(SDLK_DOWN);screen("kursTasten");
        command(SDLK_ESCAPE);command(SDLK_F3);screen("kursTest");
        command(SDLK_ESCAPE);command(SDLK_RETURN);
        for(int j=0;j<course::lessons;++j){
            Keys input[4]{};
            while(frame<1)tick(input);
            if(course::step==12){
                input[0].heavy=true;
                for(int f=0;f<23;++f)tick(input);
            }
            if(course::step==11){
                input[0].jump=true;tick(input);input[0]={};
                for(int f=0;f<14;++f)tick(input);
            }
            screen("kurs"+to_string(j+1));
            course::next();
        }
        course::stop();
        portal::enter();command(SDLK_RETURN);command(SDLK_F5);screen("kursListe");
        command(SDLK_ESCAPE);portal::enter();command(SDLK_F1);screen("spielzentrale");
        finder::text("Kaffee");screen("suche");command(SDLK_ESCAPE);portal::visible=false;
        for(int lesson=12;lesson<24;lesson++){
            course::enter(1,true,lesson);
            Keys input[4]{};
            for(int j=0;j<240&&frame<1;j++)tick(input);
            if(course::step==15||course::step==14){
                while(frame<51&&!course::delay){input[0].guard=frame==50;tick(input);}
            }
            screen("kurs"+to_string(lesson+1));course::stop();
        }
        setRound(5,Classic,0,1);p[0].block=73;p[0].guarding=true;p[1].inv=12;
        screen("kampfhilfe");
        scene=Lobby;mode[1]=3;mode[2]=mode[3]=0;opt={};
        rng=savedRng;
    }
    for(int id:{8,10,16,17}){hub::open(id);screen("hub"+to_string(id));hub::panel=0;}
    atelier::enter();screen("editor100");atelier::visible=false;
    for(int id:{Story,Cup,Sandbox}){
        opt.rule=id;startMatch();screen("modus"+to_string(id));command(SDLK_ESCAPE);
    }
    opt={};scene=Lobby;page=0;portal::visible=false;
    for(int id=7;id<arenaCount;id++){setRound(id,Classic,id,20);screen("arena"+to_string(id));}
    setRound(15,Classic,10,17);studio::tape.frames.push_back(online::makeView());
    scene=Lobby;hub::open(13);screen("studio100");hub::panel=0;studio::reset();
    opt={};for(int i=0;i<4;i++){slot[i]=i;mode[i]=i==0?1:i==1?3:0;}
    t=.4;
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
    if(!SDL_InitSubSystem(SDL_INIT_AUDIO)||!SDL_GetCurrentAudioDriver()||string(SDL_GetCurrentAudioDriver())!="dummy")return 11;
    settings::open();settings::draft.automatic=true;settings::row=3;
    settings::preview::record();
    voice::Frame sample{};
    for(int i=0;i<voice::samples;i++)sample[i]=Sint16(1500*sin(tau*150*i/voice::rate)+1200*sin(tau*450*i/voice::rate));
    for(int j=0;j<175;j++)settings::preview::consume(sample);
    screen("settings");settings::close();
    bindings::open();bindings::row=2;bindings::draft[2]=SDL_SCANCODE_SPACE;screen("keys");bindings::visible=false;
    biography=true;screen("info");research=true;screen("research");research=biography=false;
    slot[0]=devId;screen("ralf");slot[0]=0;
    page=1;opt.rule=Collect;opt.stage=2;screen("rules");page=0;
    online::show();screen("online");
    online::state=online::Hosting;online::localIPs="192.0.2.24";online::code="BEISPIEL";online::roomPin="SHA-256   /   Fingerabdruck des Hosts im Spiel vergleichen";
    online::message="Raum geöffnet. Teile IPv4 und Code mit deinen Gästen.";screen("host");
    online::state=online::Off;online::roomPin.clear();online::code="";online::address="192.0.2.24";online::focus=3;online::message="";screen("join");
    online::panel=false;online::state=online::Guest;online::seat=1;cursor=1;mode[1]=8;slot[1]=5;screen("guest");
    online::panel=true;online::address="192.0.2.24";mode[2]=mode[3]=8;
    voice::players[0].activeUntil=SDL_GetTicks()+10000;
    voice::automatic=true;voice::players[2].silenced=true;screen("chat");
    voice::reset();online::panel=false;mode[2]=mode[3]=0;
    online::state=online::Off;cursor=0;mode[1]=3;slot[1]=1;
    page=2;workshop[1]={186,285,422};workshop[2]={710,329,386};workshop[3]={455,239,270};deck=2;screen("build");page=0;
    setRound(6,Classic,3,7);screen("own");
    for(int i=0;i<6;i++){
        setRound(i,Classic,(i+2)%10,(i+4)%10);
        p[0].x=382;p[1].x=924;p[1].y=decks[2].y;p[1].ground=2;
        drop={644, decks[3].y-34,i,300};screen("map"+to_string(i));
    }
    setRound(2,Classic,devId,1);p[0].x=640;p[1].x=930;
    Keys none[4]{};movePlayer(0,{0,false,false,true});
    for(int j=0;j<16;j++)tick(none);
    screen("mice");
    setRound(0,Classic,0,1);p[1].hp=3;drop={640,257,7,320};screen("hud");
    setRound(0,Classic,0,1);p[0].x=578;p[1].x=651;p[0].stress=p[1].stress=0;
    p[0].super=p[1].super=0;p[0].hp=3;
    movePlayer(0,{0,false,true});for(int k=0;k<4;k++)movePlayer(0,{});screen("hit");
    Keys idle[4]{};
    for(int k=0;k<11;k++)tick(idle);
    screen("launch");
    setRound(3,Classic,2,6);p[0].x=570;p[1].x=856;
    p[0].guarding=true;screen("guard");p[0].guarding=false;p[0].charge=43;screen("charge");
    p[0].charge=0;p[1].x=625;movePlayer(0,{0,false,true,false,true});for(int k=0;k<6;k++)tick(idle);
    screen("throw");
    setRound(2,Classic,7,5);p[0].x=636;p[0].super=100;screen("ready");
    movePlayer(0,{0,false,false,true});for(int i=0;i<26;i++)tick(idle);
    screen("final");
    setRound(4,Classic,devId,8);p[0].x=575;p[0].roll=12;p[0].vx=540;screen("roll");
    setRound(0,Classic,devId,2);p[0].x=84;p[0].y=552;p[0].ground=-1;screen("edge");
    movePlayer(0,{1,false,false,true});for(int k=0;k<15;k++)movePlayer(0,{1});screen("back");
    setRound(2,Collect,9,7);run.stats[0].points=6;run.stats[1].points=9;
    run.coins={{692,361,140},{867,313,200},{535,490,450}};screen("coins");
    setRound(5,Teams,3,4,4);slot[2]=5;slot[3]=9;p[2].k=5;p[3].k=9;
    p[0].x=332;p[1].x=925;p[2].x=525;p[3].x=756;screen("team");
    setRound(1,Practice,5,8);screen("training");
    setRound(3,Targets,2,0);run.count=4;positionTarget();screen("target");
    setRound(5,Chief,8,7);p[0].x=348;p[1].x=963;
    for(int j=0;j<3;j++){auto& b=run.chief;b.action=j;b.cycle=124;b.aim=330;b.health=324;screen("chief"+to_string(j));}
    setRound(2,Tour,1,0);chapter=3;begin();frame=-90;screen("tour");
    chapter=0;setRound(1,Classic,7,6);ev=0;evTime=300;for(int j=0;j<6;j++)shots.push_back({260.f+j*148,150.f+39*j,0,400,-1,50,2});screen("paper");
    ev=-1;evTime=0;shots.clear();scene=Pause;screen("pausemenu");
    scene=Lobby;page=3;records={15,28,2,851,4,0,7,587,31};screen("pass");
    setRound(0,Classic,devId,1);p[1].hp=0;winner=0;scene=Result;run.stats[0].kos=3;run.stats[0].falls=1;run.stats[1].falls=3;run.stats[1].kos=1;screen("result");
    scene=Lobby;page=0;book={};course::enter(1);frame=31;screen("course");course::stop();
    personnel::hero=10;personnel::opened=true;personnel::task=2;screen("dossier");personnel::opened=false;
    setRound(0,Classic,0,1,4);mode[2]=p[2].mode=2;p[2].hp=0;
    council::accept(2,desk::sheet.id,1,1);screen("council");
    scene=Lobby;settings::open();settings::switchTab(2);screen("effects");settings::close();
    scene=Lobby;help=biography=portal::visible=false;page=0;modi::visible=false;
    for(int id=22;id<=28;id++){
        hub::open(id);
        if(id==24)hub::selection=devId*4+3;
        if(id==27){
            hub::mods::Pack sample;
            if(!hub::mods::parse("../../Mods/Nachtschalter.epmod",sample)&&!hub::mods::parse("../../../Mods/Nachtschalter.epmod",sample))return 9;
            hub::mods::packs={sample};
        }
        screen("firma"+to_string(id));
        if(id==28){hub::tech::tab=1;screen("effekte110");hub::tech::tab=2;screen("backup110");}
    }
    hub::panel=0;
    for(int id=Zombie;id<RuleCount;id++){
        opt={};opt.rule=id;opt.stage=(19+id-Zombie)%arenaCount;mode[0]=1;mode[1]=mode[2]=mode[3]=3;
        slot[0]=10;slot[1]=32;slot[2]=23;slot[3]=21;cpuShow=true;begin();
        for(int j=0;j<305&&scene==Round;j++)tick(idle);
        screen("neu"+to_string(id));scene=Lobby;
    }
    for(int id=-1;id<12;id++){
        scene=Lobby;opt={};opt.stage=89;opt.rule=DeskGames;
        slot[0]=id==8?devId:0;slot[1]=19;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;
        modi::sportPick=id;cpuShow=false;startMatch();
        if(id==-1)screen("sportwahl");
        command(SDLK_F6);
        if(scene!=Round||rule!=DeskGames||modi::sportPick!=id)return 22;
        for(int j=0;j<520&&scene==Round;j++){
            tick(idle);
            if(frame<1)continue;
            if(id==8?abs(p[0].x-640)<45&&p[0].y<490:
               id==11?run.stats[0].hits+run.stats[1].hits>0:
               id==9?run.shift.y<380:id==3||id==4||id==6?run.shift.room.tail[0]>=62:frame>=120)break;
        }
        screen("sport"+to_string(id));
    }
    modi::sportPick=-1;scene=Lobby;
    cpuShow=false;opt.rule=Story;modi::secondStory=modi::thirdStory=false;startMatch();command(SDLK_TAB);screen("story110");command(SDLK_TAB);if(!modi::thirdStory)return 15;screen("story120");command(SDLK_TAB);if(!modi::fourthStory)return 16;screen("story130");command(SDLK_TAB);if(!modi::fifthStory)return 17;screen("story140");command(SDLK_TAB);if(!modi::sixthStory)return 20;screen("story150");command(SDLK_ESCAPE);
    scene=Lobby;modi::visible=false;atelier::enter();atelier::key(SDLK_F2);screen("ki110");atelier::visible=false;
    settings::open();settings::switchTab(3);screen("voice110");settings::close();
    page=0;scene=Lobby;portal::visible=false;modi::visible=false;
    for(int id=29;id<=35;id++){
        hub::open(id);screen("bereich"+to_string(id));
        if(id==32)for(int j=0;j<6;j++){hub::editor::tab=j;screen("studio"+to_string(j));}
    }
    hub::open(22);for(int j=0;j<6;j++){hub::firm::level=j;screen("tour"+to_string(j));}
    hub::open(35);command(SDLK_F6);
    screen("achtStart");
    Keys field[8]{};for(int j=0;j<230;j++)gross::tick(field);
    screen("acht");gross::stop();hub::panel=0;

    scene=Lobby;modi::visible=false;portal::visible=false;hub::panel=0;
    online::show();command(SDLK_D);screen("netz120");online::panel=false;
    hub::open(29);command(SDLK_F6);for(int j=0;j<455;j++)tick(field);
    screen("live120");hub::broadcast::leave();hub::panel=0;
    portal::enter();portal::tab=5;portal::pick=0;screen("start130");portal::visible=false;
    hub::open(36);hub::campus::room(2);hub::campus::tick(.05f);screen("campus130");
    hub::campus::map=true;screen("karte130");hub::campus::map=false;
    for(int id:{38,39,40,41,42,16}){hub::open(id);screen("nacht"+to_string(id));}
    hub::open(41);
    for(int i:{1,3,4,5,7,9}){hub::director::kind=i;command(SDLK_N);}screen("regie130");
    command(SDLK_TAB);for(int j=0;j<3;j++)command(SDLK_N);
    hub::director::node=0;hub::director::connect(1,false);hub::director::connect(2,true);
    hub::director::node=1;hub::director::connect(3,false);screen("pfad130");
    hub::panel=0;modi::workdayStart(true);
    for(int j=0;j<550&&scene==Round;j++)tick(field);
    screen("tag130");
    scene=Lobby;portal::visible=false;modi::visible=false;hub::panel=0;
    hub::campus::resetDay();
    leben::open(std::filesystem::current_path()/"Musterprofil");
    hub::open(45);
    for(int i=0;i<600;i++){
        SDL_Delay(20);hub::campus::senses(.02f);
        if(hub::campus::traceCount>=35)break;
    }
    if(leben::view.state<0||!leben::view.values[79].steps){leben::close();return 18;}
    for(int id=43;id<=49;id++){
        hub::open(id);
        if(id==43||id==47)hub::selection=devId;
        if(id==49){command(SDLK_TAB);command(SDLK_V);command(SDLK_A);}
        screen("leben"+to_string(id));
    }
    for(int id=50;id<=56;id++){
        hub::open(id);
        if(id==50||id==52){
            if(id==52)command(SDLK_RETURN);
            for(int i=0;i<6000;i++){
                SDL_Delay(20);hub::campus::senses(.02f);
                if(id==50?leben::view.net.nodes>0:hub::campus::trialState==2)break;
            }
            if(id==50?!leben::view.net.nodes:hub::campus::trialState!=2){leben::close();return 19;}
        }
        if(id==51){hub::campus::record(hub::selection,epclife::Help,1,51);hub::campus::record(hub::selection,epclife::Praise,5,72);}
        if(id==55){command(SDLK_TAB);command(SDLK_DOWN);}
        if(id==56){
            for(int i=0;i<1500&&!hub::campus::control::ready();++i){SDL_Delay(20);hub::update(.02f);}
            if(!hub::campus::control::ready()){hub::campus::control::closeConsole();leben::close();return 21;}
            hub::campus::control::execute(12,6);hub::campus::control::index=0;
        }
        screen("dienstag"+to_string(id));
        if(id==50)for(int j=1;j<10;j++){hub::campus::station=j;screen("neuro"+to_string(j));}
        if(id==56)for(int j:{6,23}){hub::campus::control::index=j;screen("konsole"+to_string(j));}
        if(id==56){
            hub::campus::control::index=12;screen("personal151");
            hub::campus::control::index=18;screen("kampf151");
            command(SDLK_F3);screen("monitor170");command(SDLK_ESCAPE);
        }
    }
    hub::open(36);
    for(int place:{6,7}){hub::campus::room(place);hub::campus::tick(.02f);screen("firma151-"+to_string(place));}
    for(int place=0;place<100;++place){
        hub::campus::room(place);hub::campus::actorId=(place+40)%100;
        screen("stadt"+to_string(place));
    }
    namespace ca=hub::campus;
    namespace b=hub::campus::board;
    hub::open(45);
    ca::data.budget=2249197;ca::data.morale=39;ca::data.stock=0;ca::data.staff=100;
    b::show();
    for(int j=0;j<12;j++)b::action(14,j,1);
    for(int id=0;id<20;id++){
        if(id==15){
            ca::data.staff=20;ca::data.budget=15313039;ca::data.morale=73;
            ca::economy::state.strategy=5;
            for(int j=0;j<12;j++){
                ca::build160::state.level[j]=j==0?7:j==1?5:4;
                ca::build160::state.wear[j]=100;
            }
            ca::roster::plan(true);ca::roster::service();
        }
        b::selectPage(id);wipe();ca::extraDraw();save("konzern"+to_string(id));
        if(id==5){b::mapView=true;wipe();ca::extraDraw();save("konzernWelt");}
    }
    for(int id=20;id<24;id++){b::selectPage(id);wipe();ca::extraDraw();save("board"+to_string(id));}
    for(int j=0;j<10;j++){
        ca::games160::start(j,false);wipe();ca::extraDraw();save("konzernspiel"+to_string(j));
    }
    b::close();hub::open(45);ca::stadt::show();
    for(int i=0;i<6;i++){ca::stadt::setTab(i);screen("welt"+to_string(i));}
    ca::stadt::setTab(2);ca::stadt::key(SDLK_R);screen("alltag");
    ca::stadt::setTab(0);ca::stadt::key(SDLK_I);screen("haus");
    ca::stadt::visible=false;
    wed::open();screen("mittwoch");wed::section(wed::Story7);screen("kapitel");
    wed::account.chapter=59;screen("bossfinale");wed::account.chapter=0;
    wed::section(wed::League);screen("bundesliga");
    wed::section(wed::Manager);screen("transfer");
    wed::section(wed::Radio);screen("radio170");
    hub::panel=0;scene=Lobby;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;opt={};
    combatlab::open();render();combatlab::draw();save("labor170");
    combatlab::beginLesson();render();combatlab::draw();save("analyse170");
    combatlab::leaveLesson();combatlab::key(SDLK_ESCAPE);
    leben::close();edition190();
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(paper);SDL_Quit();
}
