// Build with SDL3, ole32, oleaut32, uuid. Input is mono 16 kHz, S16LE, no header.
#define NOMINMAX
#include <windows.h>
#include <SDL3/SDL.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <array>
#include <string>
using std::string;
using std::vector;
namespace voice {
constexpr int rate=16000,samples=320,bytes=samples*2;
using Frame=std::array<short,samples>;
}
#include "sprachtext.hpp"
int main(int argc,char** argv){
    using namespace voice;
    using namespace subtitles;
    int hits=0;
    for(int i=1;i<argc;i++){
        std::ifstream in(argv[i],std::ios::binary);
        Frame pcm{};
        vector<Frame> data;
        while(in.read(reinterpret_cast<char*>(pcm.data()),bytes))data.push_back(pcm);
        auto result=transcribe(data,true);
        std::cout<<argv[i]<<" "<<data.size()<<" Frames, SAPI="<<result.engine<<", erkannt: "<<result.words<<std::endl;
        if(!result.engine)return 2;
        if(int(parse(result.words))==i)++hits;
    }
    return argc==7&&hits==6?0:1;
}
