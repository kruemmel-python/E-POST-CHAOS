#include "core.inc"
#include <iostream>
using namespace std;
void resetCase(int count,int game){
    rng.seed(27);cpuShow=false;opt={};opt.stage=5;opt.rule=game;opt.chaos=false;opt.frequency=0;chapter=0;
    for(int i=0;i<4;i++){mode[i]=i<count?1:0;slot[i]=0;}
    begin();frame=5;
    for(int i=0;i<4;i++){p[i].x=240+240*i;p[i].y=535;p[i].ground=0;}
}
int main(){
    int fail=0;
    cout<<"count,rule,knockout_relative_to_pickup,inv0,inv1,first_vulnerable_tick\n";
    for(auto g:{Classic,Teams})for(int count:{3,4})for(int when:{-1,0,20,110,999}){
        resetCase(count,g);Keys k[4]{};
        auto eliminate=[&](){p[count-1].hp=1;p[count-1].x=-100;};
        if(when==-1){eliminate();tick(k);}
        if(!when)eliminate();
        drop={p[0].x,p[0].y-42,2,100};tick(k);
        if(p[0].inv!=210||drop.id!=-1)return 3;
        cout<<count<<','<<int(g)<<','<<when<<','<<p[0].inv;
        int n=0;
        for(;n<=211;n++){
            if(n==1)cout<<','<<p[0].inv;
            hit(0,1,12,100,false,1);
            if(p[0].stress)break;
            if(when==n+1)eliminate();
            tick(k);
        }
        cout<<','<<n<<'\n';
        fail+=n!=210;
    }
    resetCase(4,Classic);Keys k[4]{};
    p[0].x=-100;p[3].hp=1;p[3].x=-100;tick(k);if(p[0].wait!=30)return 4;
    for(int i=0;i<30;i++)tick(k);
    if(p[0].inv!=48)return 5;
    drop={p[0].x,p[0].y-42,2,100};tick(k);tick(k);
    cout<<"4,0,after_respawn,210,"<<p[0].inv<<",-\n";fail+=p[0].inv!=209;
    cerr<<"Failures "<<fail<<"\n";
    return fail?1:0;
}
