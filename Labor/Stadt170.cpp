#include <set>
#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    namespace city=hub::campus::stadt;
    namespace cp=hub::campus;
    namespace fs=std::filesystem;
    if(!SDL_Init(0))return 1;
    auto folder=fs::current_path()/("Stadtprobe-"+to_string(GetTickCount64()));
    if(!fs::create_directory(folder))return 2;
    saveFile=folder/"Stempelpass.txt";
    auto surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 3;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    int checks=0,fails=0;
    auto check=[&](bool ok,string name){++checks;if(!ok){++fails;std::cout<<"Fehler "<<name<<"\n";}};
    auto& d=cp::data;auto& j=city::journal;
    d.budget=5000000;d.minutes=480;d.staff=30;d.salary=20;
    cp::resetDay();
    hub::panel=45;cp::extraOpen(45);cp::extraKey(SDLK_D,0,0);
    check(city::visible,"Firmenstadt");
    for(int a=0;a<100;a++)for(int b=a+1;b<100;b++){
        city::meet(a,b,true);
        check(city::relation(b,a)==2,"pair");
    }
    for(int i=0;i<100;i++){
        int a=i,b=(i+1)%100;
        city::meet(a,b,false);check(city::relation(a,b)==-1,"rival");
    }
    city::baseline();std::set<string> nameset;
    for(int i=0;i<100;i++){
        d.elapsedDays=i;d.faults=0;d.minutes=480;city::tick();
        check(j.pending==i,"issue id");
        nameset.insert(city::issue(i));
        int before=d.budget;city::decide(i%3);
        check(j.pending==-1&&d.budget==before-(i%3?0:city::price(i)),"decision");
        city::decide(0);check(j.total==i+1,"only once");
    }
    check(nameset.size()==100,"unique issues");
    d.minutes=480;city::tick();d.minutes=0;d.elapsedDays++;city::tick();
    check(j.pending==-1&&j.total==101,"automatic");
    auto& p=cp::people::state.staff[1];p.cash=10000;p.skill=9;p.trust=80;cp::employees[1].need=0;
    city::career(1,1);city::career(1,1);check(p.skill==10,"shift");
    city::career(2,1);city::career(2,1);check(p.skill==15,"class");
    city::career(3,1);check(p.rank==1,"rank");
    city::career(4,1);city::career(5,1);city::career(6,1);
    check((p.property&40)==40&&p.leave>d.elapsedDays,"purchases");
    for(int i=0;i<6;i++)city::meet(1,i+2,i%2==0);
    auto size=j.log.size();city::persist();city::reset();
    check(j.total==101&&!city::damaged&&size==j.log.size(),"restore");
    city::show();hub::selection=1;cp::extraClick(70,170,SDL_BUTTON_LEFT);
    city::key(SDLK_P);int before=d.minutes;cp::senses(.2f);check(d.minutes==before,"pause");city::key(SDLK_P);
    for(int i=0;i<6;i++)for(int en=0;en<2;en++){
        language::english=en;city::setTab(i);city::draw();SDL_RenderPresent(r);
        check(SDL_SavePNG(surface,("Stadt"+to_string(i)+"-"+to_string(en)+".png").c_str()),"image");
    }
    for(int pass=0;pass<2;pass++){
        viewOptions.value[2]=pass;t=pass?5.5f:.9f;
        box(0,0,1280,720,ink);
        for(int i=0;i<100;i++){
            int u=(i%10)*126+68,v=(i/10)*70+70;
            auto prev=tr;
            actor(i,u,v,.57f,1,0,0,0,false,false,false,0,0,(i%4)-2);
            check(prev.x==tr.x&&prev.y==tr.y&&prev.s==tr.s,"restore transform");
        }
        SDL_RenderPresent(r);
        check(SDL_SavePNG(surface,("Team"+to_string(pass)+".png").c_str()),"actors");
    }
    language::english=false;
    hub::selection=1;city::setTab(2);city::key(SDLK_R);check(city::leisure,"daily menu");
    city::draw();SDL_RenderPresent(r);
    check(SDL_SavePNG(surface,"Alltag.png"),"daily render");
    city::key(SDLK_1);check(hub::panel==36&&d.roomId==61,"flat");
    city::show();city::daily(2,1);check(cp::car&&d.roomId==8,"car");
    city::show();int oldCash=p.cash;city::daily(3,1);check(p.cash==oldCash-30&&d.roomId==70,"sport");
    city::show();city::daily(5,1);check(d.roomId==28,"holiday");
    city::show();p.leave=0;city::daily(4,1);city::daily(4,1);check(p.shift==0,"contract");
    p.rank=5;int heir=city::successor(1);int skill=cp::people::state.staff[heir].skill;
    city::daily(6,1);check(!p.fired,"confirm retirement");
    city::daily(6,1);check(p.fired&&j.successor[1]==heir+1&&cp::people::state.staff[heir].skill==skill+5,"retirement");
    city::persist();city::reset();check(!city::damaged&&j.successor[1]==heir+1,"retirement saved");
    int cashRetired=p.cash;d.minutes=0;d.elapsedDays++;city::tick();
    check(p.cash==cashRetired+2*d.salary+p.rank,"pension");
    p.fired=0;d.minutes=30;city::tick();check(j.successor[1]==0,"rehire");
    city::show();city::setTab(1);hub::selection=2;city::peer=3;city::meet(2,3,false);
    city::key(SDLK_F);check(scene==Round&&cpuShow&&hub::broadcast::returnTo==45,"rival duel");
    Keys idle[4]{};
    for(int i=0;i<30000&&scene==Round;i++)tick(idle);
    check(scene==Result,"duel result");hub::broadcast::tick();
    check(j.log.back().type==12||j.log.back().type==13||j.wins[2]+j.wins[3]==1,"duel remembered");
    hub::broadcast::leave();check(hub::panel==45,"return");
    int now=int(j.log.size());
    city::meet(2,3,false);now=int(j.log.size());
    city::key(SDLK_RETURN);check(scene==Round&&!cpuShow&&mode[0]==1,"rival P1");hub::broadcast::leave();
    check(int(j.log.size())==now,"abort no result");
    city::setTab(0);city::place=51;city::key(SDLK_I);city::draw();SDL_RenderPresent(r);
    check(SDL_SavePNG(surface,"Gebaeude.png"),"room preview");
    int visits=d.cityUses[51];city::key(SDLK_RETURN);
    check(d.cityUses[51]==visits+1&&d.roomId==51,"location action");
    city::show();
    city::setTab(0);city::place=74;city::key(SDLK_RETURN);
    check(hub::panel==36&&d.roomId==74,"enter");
    std::ofstream(folder/"Stadt170.txt")<<"EPC_CITY_1 1000";
    city::reset();check(city::damaged&&!city::enabled(),"corruption");
    std::cout<<checks<<" checks, "<<fails<<" failures\n";
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(surface);SDL_Quit();return fails?4:0;
}
