#include <iostream>
#include "Online/Serverkern.cpp"
int main(){
 std::cout<<"sport,arena,seed,level,swap,a,b,winner,points0,points1,hits0,hits1,gates0,gates1,firstHit,fxTicks,steps,touches,stalled,control0,control1,posts,gate0,gate1\n";
 for(int id=-1;id<=11;id++)for(int q=0;q<200;q++)for(int sw=0;sw<2;sw++){
   int seed=925000+q;
   rng.seed(seed);opt={};opt.rule=DeskGames;opt.stage=(q*37+13)%100;opt.difficulty=(q*7+q/20)%20;
   modi::sportPick=id;modi::preview=cpuShow=true;modi::demo={};
   for(int i=0;i<4;i++){slot[i]=(q*37+((i+sw)%2)*29)%100;mode[i]=i<2?3:0;}
   begin();Keys keys[4]{};
   int touches=0,stalled=0,idle=0,control[2]{},posts=0,gates[2]{};
   int first=-1,fxTicks=0;
   for(int j=0;j<6200&&scene==Round;j++){
      auto& field=run.shift;
      float old=field.x,v=field.vx;int lock=field.lock;
      tick(keys);
      if(frame<=0)continue;
      if(field.last>=0&&field.last<2)control[field.last]++;
      if(field.last>=0&&field.lock>lock)touches++;
      if(field.last>=0&&field.vx*v<0&&field.lock<=lock)posts++;
      idle=old==field.x?idle+1:0;stalled=std::max(stalled,idle);
      for(int i=0;i<2;i++)if(field.room.tools[i]&&!gates[i])gates[i]=frame;
      if(first<0&&(run.stats[0].hits||run.stats[1].hits))first=frame;
      if(drop.id>=0||evTime)fxTicks++;
   }
   if(scene!=Result||stage!=(q*37+13)%100||winner>1||winner< -1)return 3;
   auto& a=run.stats[0];auto& b=run.stats[1];
   auto& s=run.shift.room;
   std::cout<<id<<','<<stage<<','<<seed<<','<<opt.difficulty<<','<<sw<<','<<slot[0]<<','<<slot[1]<<','<<winner<<','<<a.points<<','<<b.points<<','<<a.hits<<','<<b.hits<<','<<s.tools[0]<<','<<s.tools[1]<<','<<first<<','<<fxTicks<<','<<frame<<','<<touches<<','<<stalled<<','<<control[0]<<','<<control[1]<<','<<posts<<','<<gates[0]<<','<<gates[1]<<'\n';
 }
}
