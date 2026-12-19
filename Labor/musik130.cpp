#include <algorithm>
#include <vector>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <cmath>
#include <set>
using namespace std;
const char* SDL_GetBasePath(){return "";}
void SDL_Log(const char*){}
#include "../orchester.hpp"
int main(int argc,char** argv){
    using namespace band;
    if(argc!=2||!band::mix.load(argv[1]))return 1;
    ofstream test("Probe.f32",ios::binary);
    set<size_t> seen;
    cout<<"id,rms,peak,stereo,frames\n";
    for(int key=0;key<int(std::size(tempo));key++){
        band::mix.reset();
        double peak=0,sum=0,stereo=0,total=0;
        size_t id=0;
        for(int step=0;step<64;step++){
            bool heavy=step>=32;
            int n=44100*30/(tempo[key]+22*heavy);
            int root=bass[key][step/8%4]+key%5-3;
            band::mix.arrange(key,step,n,root,lead[key][step%8],heavy,false);
            auto v=band::mix.render(n,.47f);
            if(key==0)test.write((char*)v.data(),v.size()*4);
            for(size_t i=0;i<v.size();i++){
                float a=v[i];if(!isfinite(a)||abs(a)>=1)return 2;
                sum+=double(a)*a;peak=max(peak,abs(double(a)));
                stereo+=abs(a-v[i^1]);total++;
                if(i%128==0)id=id*31+size_t((1+a)*100000);
            }
        }
        cout<<key<<","<<sqrt(sum/total)<<","<<peak<<","<<stereo/total<<","<<total/2<<"\n";
        if(!seen.insert(id).second||sqrt(sum/total)<.004||stereo/total<.0005)return 3;
    }
}
