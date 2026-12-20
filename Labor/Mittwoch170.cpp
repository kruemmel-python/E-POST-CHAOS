#include <set>
#define main release_entry
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    if(wed::league::workerMode())return wed::league::worker();
    namespace w=wed;
    using namespace std;
    int count=0;
    auto require=[&](bool ok,string name){++count;if(!ok){cerr<<name<<" @ "<<count<<endl;exit(1);}};
    require(SDL_Init(0),"SDL");
    auto canvas=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(canvas);require(r,"renderer");
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    auto shot=[&](string name){render();flush();SDL_RenderPresent(r);require(SDL_SavePNG(canvas,(name+".png").c_str()),name);};
    auto root=filesystem::current_path()/"WednesdayTest";filesystem::create_directories(root);
    saveFile=root/"Test.txt";hub::home=root;scene=Lobby;
    require(!filesystem::exists(root/"Mittwoch.txt"),"Use a new test folder");
    w::load();portal::enabled=true;portal::enter();command(SDLK_N);
    require(hub::panel==70,"menu");shot("Mittwoch");
    command(SDLK_DOWN);command(SDLK_RETURN);require(w::view==w::Story7,"campaign");shot("Kampagne");
    command(SDLK_LEFT);command(SDLK_Q);require(w::choice==1,"choice");
    auto fixture=[&](){
        require(scene==Round&&hub::broadcast::returnTo==70,"fixture");
        int steps=0;
        while(scene==Round&&steps++<60000){
            Keys k[4]{};tick(k);hub::broadcast::tick();w::advance();
        }
        require(scene==Result&&w::scored,"scored");
        command(SDLK_RETURN);require(scene==Lobby&&hub::panel==70,"return");
    };
    rng.seed(170);int tries=0;
    for(int n=0;n<60;n++){
        require(w::account.chapter==n,"progress "+to_string(n));
        int attempts=0;
        do{
            require(++attempts<=100,"no victory "+to_string(n));++tries;
            w::hero=(n+attempts*7)%100;command(SDLK_F6);require(onlyBots(),"bots");
            require(p[1].k==w::enemyId(n),"boss");
            fixture();
        }while(w::account.chapter==n);
        if(n%5==4)cout<<"Chapter "<<n+1<<", "<<tries<<" fights"<<endl;
    }
    require(w::view==w::Ending&&w::account.ending==3,"ending");
    w::load();require(w::account.chapter==60,"resume");
    command(SDLK_X);command(SDLK_ESCAPE);command(SDLK_DOWN);command(SDLK_DOWN);command(SDLK_RETURN);
    require(w::view==w::League,"league");shot("Liga");
    auto& s=w::account.season;
    for(int yr=1;yr<=2;yr++){
        set<pair<int,int>> pairs;
        for(int i=0;i<37;i++){
            auto [a,b]=s.fixture();
            require(a!=b,"self match");
            if(i<30)require(pairs.insert(minmax(a,b)).second,"duplicate");
            if(i==29){command(SDLK_RETURN);require(mode[0]!=3,"local human");command(SDLK_ESCAPE);require(s.game==29,"cancel");}
            command(SDLK_RIGHT);command(SDLK_F6);
            if(s.sport)require(modi::sportId()==s.sport-1,"sport "+to_string(s.sport));
            fixture();
            require(s.game==(i+1)%37,"exactly once");
        }
        require(s.year==yr+1&&s.champ>=0&&s.cup>=0,"season");w::load();require(!w::locked,"read");
    }
    command(SDLK_X);require(w::league::live,"live");shot("Konferenz");
    for(int i=0;i<30000&&w::league::live;i++){w::advance();if(w::league::clock<1)SDL_Delay(1);}
    require(!w::league::live&&s.game==6,"conference");
    w::section(w::Manager);w::choice=50;command(SDLK_RETURN);require(s.team[0].captain==50,"transfer");shot("Manager");
    w::section(w::Radio);command(SDLK_LEFT);require(w::musicKey(8,false)==149,"preview");shot("Radio");
    w::load();require(w::account.music[0]==150,"saved");
    ofstream(root/"Mittwoch.txt")<<"bad";w::load();require(w::locked&&!w::store(),"corrupt");
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
    cout<<count<<" checks, "<<tries<<" campaign duels, 74 league matches OK"<<endl;
}
