#include <iostream>
#include "Online/Serverkern.cpp"
int main(){
    int errors=0;
    for(int id=-1;id<12;id++){
        int none=0,all=0,noJump=0,damage=0,goals=0,wrong=0;
        for(int q=0;q<24;q++){
            rng.seed(3171+q);opt={};opt.rule=DeskGames;opt.stage=q%2?89:q*4;opt.difficulty=q%20;
            modi::sportPick=id;modi::preview=cpuShow=true;modi::demo={};
            for(int i=0;i<4;i++){slot[i]=(q*4+i)%100;mode[i]=i<2+q%3?3:0;}
            begin();Keys keys[4]{};int mask=0;
            int jumps[4]{};
            for(int j=0;j<6000&&scene==Round;j++){
                tick(keys);
                if(frame<1)continue;
                mask|=1<<modi::sportId();
                if(id==8)for(int i=0;i<4;i++)if(active(i)&&abs(p[i].x-640)<30&&p[i].y<=490)jumps[i]++;
                if(drop.id>=0||evTime)wrong++;
            }
            int points=0;
            for(int i=0;i<4;i++)if(p[i].mode){
                points+=run.stats[i].points;
                if(id==8&&!jumps[i])noJump++;
                if(id>=0&&id!=11&&run.stats[i].hits)damage++;
                if(id==9&&run.stats[i].points%3)wrong++;
            }
            if(scene!=Result||std::popcount(unsigned(mask))!=(id<0?10:1))wrong++;
            none+=!points;all+=points;goals+=points>0;
        }
        std::cout<<id<<" scored="<<goals<<" sum="<<all<<" noJump="<<noJump<<" damage="<<damage<<" wrong="<<wrong<<std::endl;
        errors+=none+noJump+damage+wrong;
    }
    for(int id=0;id<12;id++){
        opt={};opt.stage=89;opt.rule=DeskGames;modi::sportPick=id;
        modi::preview=true;cpuShow=false;modi::demo={};
        for(int i=0;i<4;i++){slot[i]=i;mode[i]=i<2?i+1:0;}
        begin();frame=1;
        auto& d=run.shift;auto& s=d.room;
        auto press=[&](bool hit,bool jump=false){
            Keys k[4]{};k[0].hit=hit;k[0].jump=jump;
            modi::inputs(k);
            if(id!=11&&k[0].hit)++errors;
        };
        bool ok=false;
        if(modi::hasBall(id)){
            p[0].x=240;p[1].x=962;press(true);
            ok=d.last<0;
            p[0].x=600;
            if(id==9){press(true);ok&=d.last<0;}
            press(true,id==9);
            for(int t=0;t<100&&!s.cash[0];t++){++frame;modi::tuesdayTick();}
            ok&=s.cash[0]==(id==9?3:1);
        }else if(id==1||id==2){
            p[0].x=315;press(false);
            ok=s.cash[0]==(id==1?2:0);
            if(id==2)press(true);
            for(int t=0;t<12;t++){++frame;modi::tuesdayTick();}
            p[0].x=965;press(true);ok&=s.cash[0]==5;
        }else if(id==5||id==7){
            frame=id==5?80:57;press(true);int value=s.cash[0];
            for(int j=0;j<90;j++){++frame;modi::tuesdayTick();press(true);}
            ok=value==10&&s.cash[0]==value;
            if(id==5){
                press(false);frame=240;
                Keys both[4]{};both[0].hit=both[1].hit=true;
                modi::inputs(both);
                ok&=s.cash[0]==value+12&&s.cash[1]==12;
            }
        }else if(id==8){
            p[0].x=315;press(false);
            for(int t=0;t<12;t++){++frame;modi::tuesdayTick();}
            p[0].x=640;modi::tuesdayTick();
            ok=p[0].stun>0&&p[0].x<540&&s.cash[0]==1;
            p[0].stun=s.cool[0]=0;p[0].x=965;press(false);
            ok&=s.cash[0]==1;
            p[0].x=640;p[0].y=395;modi::tuesdayTick();
            p[0].x=965;p[0].y=535;press(false);ok&=s.cash[0]==3;
        }else if(id==11){
            p[0].x=580;p[1].x=650;p[0].face=1;
            Keys keys[4]{};keys[0].hit=true;
            for(int t=0;t<10;t++)tick(keys);
            ok=run.stats[0].hits==1&&p[1].stress>0&&s.cash[0]==1;
        }else{
            int target=id==3?100:id==4?70:90;
            for(int j=0;j<(id==6?target:target/2);j++)press(true);
            press(false,id!=3);ok=s.cash[0]==target+(id==3?0:20);
            press(true);ok&=s.tail[0]==0;
        }
        if(!ok){++errors;std::cout<<"Input failed "<<id<<" score="<<s.cash[0]<<std::endl;}
    }
    std::cout<<"Errors "<<errors<<std::endl;
    return errors?1:0;
}
