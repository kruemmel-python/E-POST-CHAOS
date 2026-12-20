#define NOMINMAX
#include <windows.h>
#include <SDL3/SDL.h>
#include <cassert>
#include <iostream>
#include "grafik.hpp"
#include "figuren.hpp"
namespace campus {
struct Fixture { int minutes=0,staff=100,budget=0,weather=0,output=0,science=0,stock=0,morale=45,faults=0,injury[100]{};} data;
struct Worker { int room=0,need=0; } employees[100];
string note;
vector<string> reports;
void report(string s){reports.push_back(s);}
namespace economy {
struct Network {int sites=255;} state;
constexpr const char* places[]={"Hamburg","Berlin","München","Köln","Wien","Zürich","London","New York","Tokio","Mallorca","Mondstation Ralf I"};
int siteCost(int i){return 90000*(i+1)*(i+1);}
}
#include "bau160.hpp"
}
int main(){
    using namespace campus::build160;
    auto& d=campus::data;
    assert(hit(0,0)<0);
    for(int i=0;i<12;i++){
        assert(hit(cx(i),cy(i))==i);
        act(14,i,1);
        assert(!state.level[i]);
        d.budget=99999999;
        for(int j=0;j<lots[i].cap;j++){
            int remain=d.budget-cost(i);
            act(15,i,1);
            assert(d.budget==remain&&state.level[i]==j+1);
        }
        int balance=d.budget;
        act(14,i,1);
        assert(balance==d.budget);
        d.budget=0;
        campus::employees[i].room=lots[i].room;
    }
    d.budget=1000000; d.staff=1;
    tick(1000);
    assert(d.output==0);
    d.staff=100;
    tick(1000);
    assert(d.output==200&&d.stock==8&&d.morale==55);
    assert(SDL_Init(0));
    auto canvas=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(canvas);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    draw(1);flush();SDL_RenderPresent(r);
    assert(SDL_SavePNG(canvas,"Bau160.png"));
    for(int i=0;i<11;i++){assert(worldHit(sx[i],sy[i])==i);assert(worldHit(1080,170+i*35)==i);}
    assert(worldHit(0,0)<0);
    worldMap(8);flush();SDL_RenderPresent(r);
    assert(SDL_SavePNG(canvas,"Welt160.png"));
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
    for(int n=0;n<50;++n)tick(1000);
    assert(!expense());
    act(14,0,-1);
    assert(active(0)==10);
    std::cout<<"Campus OK\n";
}
