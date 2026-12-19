#include "core.inc"
#include <iostream>
using namespace desk;
uint64_t state=0;
void mix(unsigned x){state=(state^x)*1099511628211ULL;}
void seen(const Event& e){
    for(int x:{e.tick,e.actor,e.target,e.side,e.other,e.projectile,int(e.serial),int(e.move),
        int(e.effect),int(e.back),int(e.guarded),int(e.eliminated)})mix(x);
}
int main(){
    saveFile.clear();listener=seen;
    std::cout<<"hero,variant,display,council,actions,ticks,frame,winner,state\n";
    for(int hero=0;hero<11;hero++){
        uint64_t expected=0;
        for(int variant=0;variant<8;variant++)for(int display=0;display<3;display++)for(int panel=0;panel<3;panel++){
            book={};viewOptions={};book.earned[hero]=7;book.wear[hero]=variant;
            viewOptions.value[9]=panel!=0;viewOptions.value[1]=display;
            if(display){viewOptions.value[2]=1;for(int j=3;j<=5;j++)viewOptions.value[j]=0;}
            if(display==2)for(int j=6;j<=8;j++)viewOptions.value[j]=0;
            opt={};opt.lives=1;opt.stage=hero%7;cpuShow=false;rng.seed(314+hero);
            for(int j=0;j<4;j++){mode[j]=j<2?j+1:j+2;slot[j]=hero;}
            begin();state=17;int n=0,interactions=0;
            while(scene==Round&&++n<=25000){
                Keys keys[4]{};
                for(int j=0;j<4;j++){
                    if(!p[j].hp){
                        if(panel==2&&frame>=council::panel.next[j]&&frame>=council::panel.group)
                            interactions+=council::accept(j,sheet.id,n,1+n%5);
                        continue;
                    }
                    if(j<2)keys[j].move=sign(p[j].x-640);
                    else if(frame>0)keys[j]=bot(j);
                }
                tick(keys);
                if(display&&frame%25==0)radio::take();
                mix(frame);mix(slow);mix(evTime);mix(ev);mix(shots.size());mix(fx.size());mix(drop.id);
                for(auto& f:p){
                    for(auto v:{f.x,f.y,f.vx,f.vy})mix(std::bit_cast<unsigned>(v));
                    for(auto v:{f.hp,f.stress,f.super,f.stun,f.inv,f.move,f.cd,f.attack,f.wait,f.block,f.credit})mix(v);
                }
            }
            mix(winner);mix(rng());mix(n);
            if(scene!=Result||(panel==2&&!interactions)||(expected&&expected!=state))return 2;
            expected=state;
            std::cout<<hero<<','<<variant<<','<<display<<','<<panel<<','<<interactions<<','<<n<<','<<frame<<','<<winner<<','<<state<<'\n';
        }
    }
}
