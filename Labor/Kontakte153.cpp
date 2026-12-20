#include <iostream>
#include <cassert>
#include "Online/Serverkern.cpp"
#ifdef NDEBUG
#error Assertions required
#endif
void arena153(int target){
    rng.seed(153071);opt={};opt.stage=5;opt.modern=true;
    for(int i=0;i<4;i++){slot[i]=i;mode[i]=1;}
    slot[1]=target;begin();frame=1;
    gathering=true;contacts.clear();
}
int main(){
    for(int a:{0,2}){
        arena153(1);hit(1,1,7,90,false,a);hit(1,-1,7,90,false,2-a);
        hit(3,1,6,75,false,2);hit(3,1,8,90,false,-1);resolveContacts();
        assert(!p[1].credit&&p[1].last==-1&&desk::sheet.cause[1].serial==0);
        assert(p[3].credit&&p[3].last==2&&desk::sheet.cause[3].actor==2);
        p[3].inv=0;hit(3,1,7,90,false,-1);resolveContacts();
        assert(desk::sheet.cause[3].serial==0&&desk::sheet.cause[3].damage==0);
        arena153(1);p[1].guarding=true;hit(1,1,9,83,false,a);hit(1,-1,7,70,false,2-a,true);resolveContacts();
        assert(p[1].stress==7&&p[1].last==2-a);
    }
    int checked=0;
    for(int k=0;k<100;k++)if(talent::kits[k].trait==6){
        int threshold=140-6*talent::kits[k].rank;
        for(int stress:{threshold-1,threshold,threshold+1})for(bool up:{false,true}){
            arena153(k);p[1].stress=stress-12;
            hit(1,1,6,75,up,0);hit(1,-1,6,51,up,2);resolveContacts();
            auto speed=[&](int power){return knockback(stress,power*128/100,roles[k].weight);};
            int raw=speed(75),a=raw,b=speed(51);
            if(stress>=threshold){a=a*96/100;b=b*96/100;}
            assert(p[1].vx==(a-b)*(up?65:100)/100.f);
            assert(p[1].vy==-a*(up?105:59)/100.f-165);
            assert(p[1].stun==std::clamp(raw/35+5,12,44));
            ++checked;
        }
    }
    assert(checked==54);std::cout<<"Gleichstand, mehrere Ziele, Block und Wurf, 54 Mehrfachkontakte OK\n";
}
