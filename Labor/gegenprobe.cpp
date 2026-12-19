#include "core.inc"
#include <iostream>
using std::cout;
#include <sstream>
int main(int argc,char** argv){
 if(argc!=3)return 1;
 std::ifstream src(argv[1]);std::ofstream out(argv[2]);
 std::string l;std::getline(src,l);
 out<<"seed,arena,group,rotation,w,f,events\n";
 int rows=0;
 while(std::getline(src,l)){
  std::replace(l.begin(),l.end(),',',' ');
  std::istringstream data(l);
  int seed,arena,level,mission,group,rot,w,f;
  std::string s;
  if(!(data>>s>>seed>>arena>>level>>mission>>slot[0]>>slot[1]>>slot[2]>>slot[3]>>group>>rot>>w>>f))return 2;
  for(int j=0;j<4;j++){mode[j]=slot[j]<0?0:3;slot[j]=max(slot[j],0);}
  rng.seed(seed);records={};cpuShow=true;chapter=mission;
  opt={};opt.stage=arena;opt.rule=s=="career"?Tour:Classic;
  opt.difficulty=level;
  if(s=="clean"){opt.frequency=0;opt.chaos=false;}
  Keys k[4]{};begin();string history;
  for(int t=0;t<25000&&scene==Round&&frame<10800;t++){
   int old=frame;tick(k);if(old!=frame&&evTime==330){
       if(ev<0||ev>=4||(!history.empty()&&history.back()==char('0'+ev)))return 4;
       history+=char('0'+ev);
   }
  }
  if(scene!=Result||winner!=w||frame!=f){std::cerr<<argv[1]<<" diff "<<rows<<"\n";return 3;}
  out<<seed<<','<<arena<<','<<group<<','<<rot<<','<<winner<<','<<frame<<','<<history<<'\n';
  ++rows;
 }
 cout<<argv[1]<<" checked "<<rows<<"\n";return 0;
}
