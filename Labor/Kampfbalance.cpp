// Windows x64, C++20. No network services, files or profiles.
#include "../Online/Serverkern.cpp"
#include <iostream>
namespace {
struct Meter {
    int basic=0,skills=0,launches=0,contacts=0,returned=0,recoveries=0,safe=0,wins=0;
    bool pending=false;
} meter;
int seat;
void observe(const desk::Event& e){
    if(e.actor!=seat)return;
    if(e.effect==desk::Start){
        meter.basic+=e.move==desk::Punch;
        meter.skills+=e.move==desk::Skill;
        if(e.move==desk::Rescue){++meter.recoveries;meter.pending=true;}
    }
    if(e.effect==desk::Landed&&e.move==desk::Skill){++meter.contacts;meter.returned+=e.back;}
    if(meter.pending&&e.effect==desk::Land){++meter.safe;meter.pending=false;}
}
void setup(int hero,int rival,int arena,int seed,bool cpu){
    epc_lobby(Classic,arena,1,3,90);opt.frequency=0;opt.chaos=opt.hazards=false;
    mode[0]=cpu?3:1;mode[1]=cpu?3:2;mode[2]=mode[3]=0;cpuShow=cpu;
    slot[seat]=hero;slot[1-seat]=rival;epc_begin(seed);desk::listener=observe;meter.pending=false;
}
int action(int hero,int gap,bool special){
    seat=0;meter={};setup(hero,0,5,21,false);frame=0;
    p[0].x=320;p[1].x=float(320+gap);
    Keys input[4]{};
    input[0].hit=!special;input[0].special=special;
    tick(input);int cd=p[0].cd;
    input[0]={};
    for(int i=1;i<76;++i)tick(input);
    return cd;
}
}
int main(int argc,char** argv){
    bool focus=argc==2&&string(argv[1])=="lothar";
    for(int hero:{89,69,3,2,22}){
        if(focus&&hero!=89)continue;
        auto& character=roles[hero];auto styleData=style[hero];
        std::cout<<hero<<" "<<character.name<<" weight/speed/reach/recovery/power "<<character.weight<<" "<<character.speed<<" "<<styleData.reach<<" "<<styleData.recovery<<" "<<styleData.power<<"\n";
        for(int gap:{50,125,175,250,350,351,360,375}){
            int cd=action(hero,gap,true);
            if(hero==89&&(gap==350||gap==351||gap==360)){
                const bool expected=gap==350;
                if(canSpecial(p[0],float(gap),0,0)!=expected||bool(meter.contacts)!=expected)return 5;
            }
            std::cout<<" gap/cd/contacts/returns/stress/AI "<<gap<<" "<<cd<<" "<<meter.contacts<<" "<<meter.returned<<" "<<p[1].stress<<" "<<canSpecial(p[0],float(gap),0,0)<<"\n";
        }
        seat=0;meter={};setup(hero,0,5,21,false);frame=0;
        p[0].x=108;p[0].ground=-1;p[0].y=569;
        Keys rescue[4]{};rescue[0].special=true;rescue[0].move=1;
        for(int i=0;i<100&&!meter.safe;++i){tick(rescue);rescue[0].special=false;}
        if(!meter.safe)return 2;
        meter={};
        for(int arena:{5,68,97})for(int rival:{0,1,5,39,80,86})for(int seed:{21,913})for(seat=0;seat<2;++seat){
            setup(hero,rival,arena,seed,true);
            Keys input[4]{};
            for(int j=0;j<25000&&scene==Round&&frame<10800;++j){
                int was=frame;tick(input);
                const auto& a=p[seat];
                int move=hero>=64?hero+70:hero==22?33:hero+2;
                if(frame>0&&frame!=was&&a.move==move&&a.attack==21)++meter.launches;
                if(a.wait)meter.pending=false;
            }
            if(scene!=Result)return 3;
            meter.wins+=winner==seat;
        }
        std::cout<<" wins/72 punches skillEvents roleLaunches contacts returns recovered/attempts "<<meter.wins<<" "<<meter.basic<<" "<<meter.skills<<" "<<meter.launches<<" "<<meter.contacts<<" "<<meter.returned<<" "<<meter.safe<<"/"<<meter.recoveries<<"\n";
    }
    if(focus)return 0;
    // A stationary target in the return corridor. Do not reposition players after launch.
    int twice=0;
    for(int gap:{80,120,160,200,240,280,320}){
        action(2,gap,true);twice+=meter.contacts==2&&meter.returned==1;
        std::cout<<"Kerstin gap/contacts/returns "<<gap<<" "<<meter.contacts<<" "<<meter.returned<<"\n";
    }
    return twice==6?0:4;
}
