#pragma once
namespace shiftFX {
int crates=0,coffee=0,meetings=0,healed=0;
int drops=0;
void reset(){crates=coffee=meetings=healed=drops=0;}
float crateX(int i){return 380.f+i*260;}
float hazardX(){return 1170.f-(frame%360)*4.5f;}
float bolt(){return 305.f+((frame/360)*7%5)*162;}
bool live(){return opt.hazards&&stage>=6&&course::step<0&&rule!=Practice&&rule!=DeskGames;}
void zone(float x,float y,float width,int power=9){
    for(int i=0;i<4;i++)if(active(i)&&abs(p[i].x-x)<width&&abs(p[i].y-y)<66)
        hit(i,sign(p[i].x-x),power,84,true);
}
void fly(float x,float y,float vx,float vy){
    if(shots.size()<48)shots.push_back({x,y,vx,vy,-1,125,2});
}
#include "schadensfall.hpp"
void world(){
    if(frame==1){lastBreaker=-1;reset();damage=0;}
    if(live()){
        int cycle=frame%360;extras(cycle);
        if(stage>=7){
            for(int j=0;j<3;j++){
                if(run.props[j]){--run.props[j];continue;}
                bool smashed=false;int striker=-1;
                for(int i=0;i<4;i++)if(active(i)&&p[i].attack&&abs(p[i].x-crateX(j))<76&&p[i].y>474){
                    smashed=true;striker=i;p[i].super=min(100,p[i].super+9);
                }
                if(smashed){run.props[j]=720;crates++;broken(j,striker);burst(crateX(j),501,gold,"BRUCH!",12);}
            }
        }
        if((stage==7||stage==9||stage==15||(stage==6&&run.custom[2]==1))&&cycle%30==0)zone(hazardX(),535,81);
        if(stage==8&&cycle==290){zone(830,535,140,12);burst(830,495,red,"HEISS!");}
        if(stage==10&&cycle==295){zone(bolt(),535,68,17);burst(bolt(),481,milk,"BLITZ!");}
        if((stage==11||(stage==6&&run.custom[2]==2))&&frame%92==0)fly(235+rnd(810),-8,0,410);
        if((stage==14||stage==18)&&frame%240==0)for(auto& f:p)if(f.ground==0&&!f.guarding){f.ground=-1;f.vy=-520;}
        if((stage==17||(stage==6&&run.custom[2]==3))&&cycle==280){
            zone(347,535,145);zone(934,535,145);
        }
    }
    if(evTime<=0||evTime>330||ev<4)return;
    if(ev>=30){surprise();return;}
    const bool start=evTime==330;
    if(ev==7)for(int j=1;j<=3;j++){
        float y=layout(stage)[j].y-58*sin((330-evTime)*tau/329);
        for(auto& f:p)if(f.ground==j)f.y+=y-decks[j].y;
        decks[j].y=y;
    }
    if(ev==8||ev==11){
        if(start){
            if(ev==8)++meetings;
            int n=0;
            vector<int> group;
            for(int i=0;i<4;i++)if(active(i))group.push_back(i);
            std::sort(group.begin(),group.end(),physicalLess);
            for(int i:group){
                auto& f=p[i];f.x=640+(n++-(int(group.size())-1)*.5f)*(ev==8?60:205);
                f.y=524;f.vx=f.vy=0;f.ground=-1;
            }
        }
    }
    if(ev==9&&evTime%26==0)fly(evTime%52?66:1214,245+rnd(245),evTime%52?580:-580,0);
    if(ev==10&&evTime%24==0)zone(hazardX(),535,70);
    if(ev==12&&evTime%33==0&&rule!=Collect)run.coins.push_back({260.f+rnd(748),490,175});
    if(ev==13&&evTime%60==30)drop={241.f+rnd(805),493,rnd(10),180};
    if(ev==14&&start){
        vector<int> ids;for(int i=0;i<4;i++)if(active(i))ids.push_back(i);
        if(!ids.empty()){
            std::sort(ids.begin(),ids.end(),physicalLess);
            auto& f=p[ids[rnd(int(ids.size()))]];f.inv=max(f.inv,165);burst(f.x,f.y-49,gold,"ADMIN");
        }
    }
    if(ev==19&&start){drops=0;fly(640,57,0,390);}
    if(ev==28&&start)for(auto& s:shots)if(s.kind<8)s.vx=-s.vx;
    if(ev==29&&evTime%100==10)zone(640,535,123,14);
    for(auto& f:p)if(f.hp&&!f.wait){
        if(ev==15&&f.ground==0)f.x=clamp(f.x,282.f,998.f);
        if(ev==16&&start)f.stun=max(f.stun,22);
        if(ev==20&&f.ground>=0)f.jumps=max(f.jumps,3);
        if(ev==23&&start)f.inv=max(f.inv,73);
        if(ev==24&&start)f.stress/=2;
        if(ev==25&&start)f.super=min(100,f.super+40);
        if(ev==26&&f.cd>1)--f.cd;
    }
}
void contactsTick(){
    if(chaosActive(17)&&rule!=Collect)for(auto& c:contacts)if(c.owner>=0&&run.coins.size()<20&&!p[c.victim].guarding&&!p[c.victim].inv)
        run.coins.push_back({p[c.victim].x,p[c.victim].y-33,140});
    if(chaosActive(19))for(auto& c:contacts)if(c.owner<0&&drops<12){
        for(int d:{-1,1})fly(p[c.victim].x,p[c.victim].y-115,d*260,147);
        drops+=2;
    }
    if(rule<Cup&&rule!=Collect&&!run.coins.empty()){
        for(auto& c:run.coins){
            int id=claimant(c.x,c.y,44,55);
            if(id>=0){auto& f=p[id];f.stress=max(0,f.stress-12);c.life=0;healed++;burst(c.x,c.y,gold,"-12");}
            else --c.life;
        }
        std::erase_if(run.coins,[](auto c){return c.life<=0;});
    }
}
}
