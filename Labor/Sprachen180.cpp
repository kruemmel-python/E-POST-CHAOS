#define main release_entry
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    using namespace hub;
    namespace cc=hub::campus::control;
    namespace ls=cc::studio180;
    namespace fs=std::filesystem;
    auto work=fs::current_path();
    if(fs::exists("Technik.txt")||fs::exists("Stempelpass.txt")||fs::exists("TATARUS-150")||fs::exists("KR-Sprachen.csv"))return 3;
    int count=0,errors=0;
    auto check=[&](bool ok,string name){++count;if(!ok){++errors;std::cout<<"FAIL "<<name<<std::endl;}};
    if(!SDL_Init(0))return 4;
    auto canvas=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(canvas);if(!r)return 4;
    auto shot=[&](string name){SDL_RenderPresent(r);check(SDL_SavePNG(canvas,(name+".png").c_str()),"image");};
    saveFile=work/"Stempelpass.txt";home=work;
    tech::init();
    check(language::localeIndex()==tech::windowsLanguage(),"first launch");
    check(tech::localeFromTag("pt_BR",true)==7&&tech::localeFromTag("PT",true)==6,"Portugal/Brazil");
    check(tech::localeFromTag("en-US",true)==2&&tech::localeFromTag("en-AU",true)==1,"US/GB");
    check(tech::localeFromTag("ja-JP",false)==16&&tech::localeFromTag("unknown",false)==-1,"Japanese");
    for(int flag=0;flag<2;flag++){
        std::ofstream out("Technik.txt");
        out<<"TECH_1 0 2 0 1 0 "<<flag;
        for(int i=0;i<display::Total;i++)out<<' '<<(i%2);
        out.close();tech::init(false);
        check(language::localeIndex()==flag&&tech::cap==2&&display::on[1]&&!display::on[0],"legacy");
    }
    tech::tab=0;selection=4;language::setLocale(0);
    for(int i=0;i<20;i++){
        int id=(i+1)%20;
        tech::change(1,false);
        check(language::localeIndex()==id,"language "+to_string(id));
        tech::init(false);
        check(language::localeIndex()==id,"persist "+to_string(id));
        check(epci18n::locale()==language::localeCodes[id],"engine locale");
        check(language::translate("ENTER   SCHICHT STARTEN").starts_with("ENTER   "),"Enter shortcut");
        check(language::translate("TAB   MENÜ").starts_with("TAB   "),"Tab shortcut");
        check(!id||language::translate("Schnellspiel")!="Schnellspiel","translated quick play");
        for(int j=0;j<castSize;++j){
            check(epci18n::contains(roles[j].job),"staff job "+roles[j].job);
            check(epci18n::contains(roles[j].special),"staff special "+roles[j].special);
            check(epci18n::contains(roles[j].quote),"staff quote "+roles[j].quote);
        }
        for(const auto& title:rules)check(epci18n::contains(title),"mode "+title);
        check(!finder::fold(language::translate("Schnellspiel")).empty(),"search alphabet");
        check(language::translate("ENTER")=="ENTER","literal ENTER");
        check(language::translate("TAB")=="TAB","literal TAB");
        SDL_SetRenderDrawColor(r,20,22,43,255);SDL_RenderClear(r);tech::draw();shot("Locale-"+to_string(id));
    }
    tech::change(-1,false);check(language::localeIndex()==19,"wrap");
    tech::change(1,false);
    cc::key(SDLK_F4,0,0);check(ls::shown,"F4");
    check(ls::slots("%2 %1 %%3 %0")==ls::slots("%0 %1 %2"),"parameter signatures");
    for(int i=0;i<20;i++){
        check(ls::locale==i,"preview index");
        std::cout<<language::localeCodes[i]<<" valid "<<ls::checked<<" missing "<<ls::missing<<" invalid "<<ls::badSlots<<" duplicate "<<ls::duplicates<<" files "<<ls::broken<<std::endl;
        check(!ls::broken&&!ls::duplicates&&!ls::badSlots&&!ls::missing&&ls::checked>0,"catalog "+to_string(i));
        if(!i){cc::draw();shot("Studio");}
        cc::key(SDLK_F7,0,0);check(ls::glyphChecked,"font probe");
        cc::key(SDLK_RIGHT,1,0);
    }
    cc::key(SDLK_F5,0,0);cc::key(SDLK_F2,0,0);
    check(language::inspect!=nullptr,"inspect on");
    cc::key(SDLK_ESCAPE,0,0);
    label("Technik",100,100,35,milk,1,0,2);
    ls::inspectFrame();check(!ls::overflows.empty(),"width measurement");
    cc::click(822,36);check(ls::shown,"mouse");
    cc::key(SDLK_F2,0,0);check(language::inspect==nullptr,"inspect off");
    cc::key(SDLK_F6,0,0);check(fs::exists("KR-Sprachen.csv"),"csv");
    cc::click(1122,36);check(!ls::shown,"close");
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
    std::cout<<count<<" checks, "<<errors<<" errors\n";return errors?9:0;
}
