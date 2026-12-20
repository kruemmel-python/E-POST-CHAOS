#include "Online/Serverkern.cpp"
#include <iostream>
#include <stdexcept>
namespace {
struct Wire {
    string data;
    size_t off=0;
    bool ok=true;
    int byte(int hi=255,int lo=0){
        if(off>=data.size()){ok=false;return 0;}
        unsigned char n=data[off++];
        if(n<lo||n>hi)ok=false;
        return n;
    }
    int word(){int a=byte();return a+byte()*256;}
    bool done()const{return ok&&off==data.size();}
};
int checks;
void check(bool pass,const char* why){if(!pass)throw std::runtime_error(why);++checks;}
Keys in[8]{};
void step(){gross::tick(in);}
void fresh(int kind=Classic,int buffer=5){
    int ids[]={0,1,2,3,4,5,6,7};bool humans[8];std::fill_n(humans,8,true);
    gross::begin(ids,humans,kind,0,3,30,nullptr,buffer);
    std::fill_n(in,8,Keys{});
    for(int j=0;j<89;++j)step();
}
string canonical(bool ext=true){online::Writer w;gross::write(w,ext);return w.data;}
void saveRestore(){
    auto data=canonical();
    Wire r{data};
    check(gross::read(r)&&canonical()==data,"wire roundtrip");
}
void position(){
    auto& a=gross::state.seats;
    for(int i=0;i<8;i++){a[i].x=i<2?500+45*i:900;a[i].y=535;a[i].inv=0;a[i].face=i?-1:1;}
}
}
int main(){
    auto& a=gross::state.seats;
    fresh();int count[8]{};
    for(auto& k:in)k.guard=true;
    for(int j=1;j<=430;++j){
        step();
        for(int i=0;i<8;++i){
            count[i]+=bool(a[i].shield);
            check(a[i].shield==(j<=42?j:0),"shield length");
        }
    }
    std::cout<<"Shielded per seat /430:";for(int n:count)std::cout<<" "<<n;std::cout<<std::endl;
    in[0].guard=false;step();in[0].guard=true;step();check(a[0].shield==1,"rearm");
    fresh();in[0].guard=true;
    for(int j=1;j<=41;++j)step();
    in[0].guard=false;step();check(a[0].load==40,"regen");
    in[0].guard=true;step();step();check(a[0].shield==42,"retained load");
    for(int j=0;j<30;++j){
        in[0].guard=j!=1;in[0].move=1;step();
        check(!a[0].shield,"30 unprotected steps");
        if(j==0)check(a[0].vx>0,"not stunned");
        if(j==4)saveRestore();
    }
    step();check(a[0].shield==1,"rearm after release during break");
    fresh();int blocks=0;
    for(int j=1;j<=430;++j){in[0].guard=(j%42)!=0;step();blocks+=bool(a[0].shield);}
    check(blocks<300,"repeated taps");
    std::cout<<"41+1 blocks /430: "<<blocks<<std::endl;
    fresh(Teams);position();in[0].guard=true;gross::state.team[2]=1;
    a[2].x=545;a[1].attack=a[2].attack=9;step();
    check(a[0].load==15&&!a[0].stress,"double impact");
    a[0].load=41;a[1].attack=9;step();check(a[0].load==42&&!a[0].stress,"protected last step");
    a[1].attack=9;step();check(!a[0].shield&&a[0].stress,"strike at break");
    for(int n:{0,1,5,8})for(int late:{0,1}){
        fresh(Classic,n);position();
        for(int i:{0,5}){a[i].cd=n+late+1;in[i].hit=true;}
        int starts[2]={};
        for(int j=0;j<70;++j){
            step();in[0]=in[5]={};
            for(int i=0;i<2;++i)if(a[i*5].attack==11){++starts[i];check(j==n,"timing");}
            if(!j)saveRestore();
        }
        check(starts[0]==1-late&&starts[1]==1-late,"two seats");
    }
    fresh();position();a[0].cd=2;in[0].guard=in[0].hit=in[1].guard=true;step();
    in[0]={};saveRestore();step();check(a[1].stress==13&&a[0].throwTime,"buffered throw");
    fresh();position();a[0].cd=2;in[0].guard=in[0].hit=true;step();a[1].x=650;in[0]={};step();
    check(!a[0].throwTime&&!a[0].attack,"no stale throw");
    fresh();position();in[0].guard=in[0].hit=in[1].guard=in[1].hit=true;step();
    check(a[0].stress&&a[1].stress,"simultaneous throws");
    for(int j=0;j<3;j++){
        fresh(Teams);position();in[0].guard=in[0].hit=true;
        if(!j)gross::state.team[1]=0;
        if(j==1)a[1].inv=2;
        if(j==2)a[0].face=-1;
        step();check(!a[1].stress&&!a[0].throwTime,"throw safe");
    }
    fresh();position();a[1].y=722;step();check(a[1].inv==80,"respawn");
    fresh();position();a[0].cd=2;in[0].hit=true;step();gross::cancel(0);in[0]={};step();check(!a[0].attack,"cancel");
    fresh();position();a[0].cd=2;in[0].hit=true;a[1].attack=9;step();check(!a[0].pending.ttl&&a[0].stress,"interrupt");
    fresh();position();a[0].jumps=0;in[0].jump=true;step();in[0]={};step();check(a[0].vy<0,"landing");
    fresh();position();a[0].charge=49;a[0].cd=2;in[0].special=true;step();in[0]={};a[0].charge=50;step();check(!a[0].attack,"short energy");
    fresh();position();a[0].charge=50;a[0].cd=3;in[0].hit=true;step();in[0]={};in[0].special=true;step();in[0]={};step();
    check(a[0].attack==26&&!a[0].charge,"new intent wins");
    fresh(SlowChaos);position();gross::state.clock=330;in[0].guard=in[0].hit=true;step();saveRestore();in[0]={};step();
    check(a[1].stress==13&&a[0].throwTime,"slow throw");
    fresh();position();a[0].cd=6;in[0].hit=true;step();
    check(a[0].pending.kind==gross::Jab,"pending jab");
    char wire[2048]{};
    int size=epc_mass_view_ex(wire,sizeof(wire));
    Wire publicView{string(wire,size)};
    check(gross::read(publicView)&&gross::state.extended&&!a[0].pending.ttl,"public view");
    check(epc_mass_view(wire,sizeof(wire))==size-35,"versioned extension");
    fresh();position();a[0].cd=4;in[0].hit=true;step();gross::human(0,false);gross::human(0,true);
    check(!a[0].pending.ttl,"seat change");
    fresh();position();in[0].hit=true;step();
    a[1].load=37;a[1].shield=37;in[1].guard=true;
    for(int j=0;j<3;j++){in[0]={};step();}
    check(a[1].load==42&&!a[1].stress,"impact cost");
    step();check(!a[1].shield&&a[1].broken,"impact break");
    fresh();position();a[1].shield=1;a[1].load=1;gross::human(0,false);in[1].guard=true;step();
    check(a[1].stress&&a[0].throwTime,"AI throw");
    fresh();position();a[0].charge=49;in[0].special=true;step();
    check(a[0].attack==11&&a[0].charge==49,"legacy fallback");
    fresh();position();in[0].guard=in[0].hit=true;a[1].x=500+gross::throwRange+1;step();
    check(!a[0].attack&&!a[0].throwTime,"throw range");
    Wire old{canonical(false)};check(gross::read(old)&&!gross::state.extended,"legacy");
    string invalid=canonical();invalid.pop_back();Wire cut{invalid};check(!gross::read(cut),"truncated");
    for(int kind:gross::variants){
        auto replay=[&](bool direct){
            fresh(kind);position();a[0].cd=5;in[1].guard=true;
            for(int j=0;j<6;++j){
                in[0].guard=direct;in[0].hit=direct&&j==0;
                gross::rememberTick(in);
            }
            return canonical();
        };
        string expected=replay(true);check(replay(false)!=expected,"rollback control");
        Keys k{};k.guard=k.hit=true;check(gross::rewindAction(0,90,k)&&canonical()==expected,"rollback");
        check(!gross::rewindAction(0,90,k),"double correction");
        fresh(kind);for(int i=0;i<8;++i)gross::human(i,false);
        for(int j=0;j<1900&&!gross::winnerMask();++j){step();if(j%100==0)saveRestore();}
        check(gross::winnerMask()!=0,"bot finish");
    }
    std::cout<<"OK "<<checks<<" checks, 8 variants"<<std::endl;
}
