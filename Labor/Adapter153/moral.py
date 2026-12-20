from pathlib import Path
import subprocess,sys
here=Path(__file__).resolve().parent
src=Path(sys.argv[1]).resolve()
obj=here/'obj'
obj.mkdir(exist_ok=True)
(here/'logs').mkdir(exist_ok=True)
h=(src/'schichtleben.hpp').read_text()
ledger=(src/'betrieb.hpp').read_text()
fn=h[h.index('int moraleTarget('):h.index('void operations()')]
step=h[h.index('moraleReport={moraleTarget'):h.index('int lines=max(')]
struct=ledger[ledger.index('struct Ledger {'):ledger.index('} data;')+7]
(obj/'moral.cpp').write_text('''#include <iostream>
#include <algorithm>
#include <cmath>
using std::min;using std::max;using std::clamp;
constexpr int castSize=100,size=1500;
'''+struct+h[h.index('struct MoraleReport'):h.index('void resetDay()')]+fn+'''
void advance(int exhausted,int resting){
 auto& d=data;
'''+step+'''
}
int main(){
 auto& d=data;
 std::cout<<"salary,breaks,price,stock,faults,exhausted,resting,target,from0,from100,first0,first100\\n";
 for(int salary:{8,15,20,40})for(int breaks:{0,2,3,6})for(int price:{0,1,9})
 for(int stock:{0,8})for(int faults:{0,3,5,8})
 for(int exhausted:{0,10,20})for(int resting:{0,10,20}){
   if(exhausted+resting>d.staff) continue;
   d.salary=salary;d.breaks=breaks;d.coffeePrice=price;d.stock=stock;d.faults=faults;
   const int goal=moraleTarget(exhausted,resting);
   if(goal<0||goal>100)return 1;
   int count[2]{},first[2]{};
   for(int j:{0,1}){
     d.morale=100*j;
     for(int t=1;t<=48;t++){
       int prev=d.morale;
       advance(exhausted,resting);
       if(t==1)first[j]=d.morale;
       if(abs(prev-d.morale)>6||d.morale<min(prev,goal)||d.morale>max(prev,goal))return 2;
       if(d.morale==goal&&!count[j])count[j]=t;
     }
     if(d.morale!=goal)return 3;
   }
   std::cout<<salary<<','<<breaks<<','<<price<<','<<stock<<','<<faults<<','<<exhausted<<','<<resting<<','<<goal<<','<<count[0]<<','<<count[1]<<','<<first[0]<<','<<first[1]<<'\\n';
 }
}
''')
subprocess.run(['g++','-std=c++20','-O2','-Wall','-Wextra','-Werror',obj/'moral.cpp','-o',obj/'moral'],check=True)
with (here/'logs/Moral.csv').open('w') as f:subprocess.run([obj/'moral'],stdout=f,check=True)
