#define main release_entry
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    using namespace hub;
    namespace cc=hub::campus::control;
    namespace mm=cc::monitor170;
    namespace fs=std::filesystem;
    auto work=fs::current_path();
    if(fs::exists("Firma.txt")||fs::exists("Stempelpass.txt")||fs::exists("TATARUS-150"))return 3;
    int count=0,errors=0;
    auto check=[&](bool ok,string name){++count;if(!ok){++errors;std::cout<<"FAIL "<<name<<std::endl;}};
    if(!SDL_Init(0))return 4;
    auto canvas=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(canvas);if(!r)return 4;
    auto shot=[&](string name){renderFrame(.25f);SDL_RenderPresent(r);check(SDL_SavePNG(canvas,(name+".png").c_str()),"image");};
    saveFile=work/"Stempelpass.txt";portal::enabled=true;hub::init();portal::enter();
    leben::open(work);
    auto wait=[](auto pred){for(int i=0;i<2000&&!pred();i++){SDL_Delay(10);hub::update(.01f);}return pred();};
    if(!wait([]{return leben::view.values[99].steps>=5;})){leben::close();return 5;}
    for(auto k:{SDLK_A,SDLK_D,SDLK_M,SDLK_I,SDLK_N})command(k);
    if(panel!=56||!wait(cc::ready)){leben::close();return 6;}
    auto before=firm::data.budget;
    shot("Center");
    command(SDLK_F3);check(mm::shown,"F3 monitor");
    for(int i=0;i<100;i++){
        check(cc::who!=cc::rival&&leben::view.values[cc::who].steps>0,"organism");
        command(SDLK_RIGHT);
    }
    command(SDLK_F5);check(mm::reference.valid,"reference");
    ++firm::data.budget;
    for(int i=0;i<6;i++){
        cc::click(120+i*200,107);
        check(mm::tab==i,"page");
        for(int j=0;j<6;j++){
            cc::click(100+400*(j%3),252+(j/3)*120);check(mm::item==j,"metric");
        }
        if(i==2){for(int n=0;n<3;n++){SDL_Delay(780);tech::monitorFrame();}}
        shot("Monitor"+to_string(i));
    }
    check(tech::meter.cpu>=0&&tech::meter.ram>0&&tech::meter.fps>=0,"resources");
    check(mm::take().finance[0]-mm::reference.finance[0]==1,"comparison");
    command(SDLK_F6);
    std::ifstream input(work/mm::noteLine);int rows=0;string row;
    while(std::getline(input,row))rows++;
    check(rows==30319+600,"export rows including careers");
    check(std::filesystem::exists(std::filesystem::path(work/mm::noteLine).replace_extension(".json")),"JSON export");
    command(SDLK_ESCAPE);check(panel==56&&!mm::shown,"back to console");
    cc::click(728,35);check(mm::shown,"monitor click");
    cc::click(1110,39);command(SDLK_ESCAPE);
    check(!cc::backup&&!firm::testing&&before==firm::data.budget,"original");
    leben::close();clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
    std::cout<<count<<" checks, "<<errors<<" errors\n";return errors?9:0;
}
