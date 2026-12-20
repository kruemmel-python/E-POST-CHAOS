#define main release_entry
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    using namespace combatlab;
    if(GetEnvironmentVariableW(L"EPOST_COMBAT_AUDIT",nullptr,0))return audit();
    int checks=0;
    auto require=[&](bool ok,const char* msg){++checks;if(!ok){std::cerr<<msg<<" @ "<<checks<<std::endl;std::exit(1);}};
    require(SDL_Init(0),"SDL");
    auto canvas=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(canvas);require(r,"software renderer");
    auto shot=[&](const char* path){render();draw();flush();SDL_RenderPresent(r);require(SDL_SavePNG(canvas,path),"PNG");};
    saveFile=std::filesystem::current_path()/"LabTest.txt";
    scene=Lobby;mode[0]=1;mode[1]=3;mode[2]=mode[3]=0;opt={};opt.stage=5;
    require(key(SDLK_J)&&menu,"open");
    key(SDLK_RIGHT);key(SDLK_DOWN);key(SDLK_LEFT);
    require(styles[0]==1&&styles[1]==2,"styles");
    shot("KR-Labor.png");
    for(int hero=0;hero<100;hero++)for(int variant=0;variant<3;variant++){
        slot[0]=hero;styles[0]=variant;
        beginLesson();require(p[0].combatStyle==variant&&p[0].k==hero&&p[1].combatStyle==2,"hero");
        Keys in[4]{};in[0].hit=true;
        require(advance(in)&&p[0].attack==(variant==1?11:13),"strike");
        int recovery=style[hero].recovery;
        require(p[0].cd==(variant==1?std::max(12,recovery-3):variant==2?recovery+2:recovery),"recovery");
        in[0]={};
        for(int i=0;i<5;i++)advance(in);
        key(SDLK_F5);int savedTick=frame;float x=p[1].x;int stress=p[1].stress;
        if(!hero&&variant==1)shot("KR-Training.png");
        key(SDLK_F2);for(int i=0;i<15;i++)advance(in);require(frame==savedTick,"pause");
        key(SDLK_F3);advance(in);require(frame==savedTick+1,"step");
        key(SDLK_F6);require(frame==savedTick&&p[1].x==x&&p[1].stress==stress,"restore");
        spawn(0,false);require(p[0].combatStyle==variant,"respawn");
        key(SDLK_ESCAPE);require(menu&&!testBench&&opt.rule==Classic&&opt.stage==5&&scene==Lobby,"exit");
    }
    slot[0]=0;slot[1]=1;styles[0]=1;styles[1]=2;
    for(int j=0;j<4;j++){
        enemyMode=j;beginLesson();Keys in[4]{};rate=1;
        for(int n=0;n<10;n++)advance(in);
        require(frame==1,"10 percent");
        if(j==1)require(p[1].guarding,"block");
        if(j==2)require(p[1].attack,"hit");
        leaveLesson();
    }
    rate=10;enemyMode=0;beginLesson();Keys idle[4]{};
    slow=6;key(SDLK_F3);advance(idle);
    require(frame==1,"step during hit stop");slow=0;paused=false;
    for(int i=0;i<2;i++){p[i].x=500.f+i*50;p[i].y=535;p[i].ground=0;p[i].face=i?-1:1;}
    idle[0].hit=true;advance(idle);idle[0]={};advance(idle);
    require(p[1].lastImpact>0&&p[1].stress==12,"measured impact");
    point.take();for(int i=0;i<28;i++)advance(idle);
    auto expectedX=p[1].x;auto expectedY=p[1].y;
    key(SDLK_F6);for(int i=0;i<28;i++)advance(idle);
    require(p[1].x==expectedX&&p[1].y==expectedY,"reproduce trajectory");
    leaveLesson();
    seeds=2;launch();require(worker,"audit");
    require(WaitForSingleObject(worker,30000)==WAIT_OBJECT_0,"timeout");
    checkWorker();require(result==0,"result");
    std::ifstream csv(report/"Duelle.csv");string s;int rows=0;while(std::getline(csv,s))rows++;
    require(rows==5&&fs::file_size(report/"Matrix.html")>500,"matrix");
    std::cout<<checks<<" checks OK\n";
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
}
