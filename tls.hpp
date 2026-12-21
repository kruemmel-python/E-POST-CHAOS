#pragma once
namespace transport {
int (*newRoom)(int,char*)=nullptr;
void (*endRoom)()=nullptr;
int (*reserveRoom)(char*)=nullptr;
int (*changeRoom)(int)=nullptr;
void* (*makeLink)(unsigned long long,int,const char*)=nullptr;
using ReadStream=int(*)(void*,char*,int);
using WriteStream=int(*)(void*,const char*,int);
void* (*makeStream)(void*,ReadStream,WriteStream,int,const char*)=nullptr;
void (*releaseLink)(void*)=nullptr;
int (*handshake)(void*,char*,int)=nullptr;
int (*voicePacket)(void*,int,unsigned char*,int)=nullptr;
int (*pull)(void*,char*,int)=nullptr;
int (*push)(void*,const char*,int)=nullptr;
const char* (*protection)(void*)=nullptr;
template<class F>bool bindFunction(HMODULE lib,F& f,const char* name){
    FARPROC addr=GetProcAddress(lib,name);static_assert(sizeof(f)==sizeof(addr));
    std::memcpy(&f,&addr,sizeof(addr));return f!=nullptr;
}
bool load(){
    static auto dll=LoadLibraryExW(L"EPostTLS.dll",nullptr,LOAD_LIBRARY_SEARCH_APPLICATION_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
    if(dll)bindFunction(dll,voicePacket,"voicePacket");
    if(dll)bindFunction(dll,makeStream,"makeStream");
    return dll&&bindFunction(dll,newRoom,"newRoom")&&bindFunction(dll,reserveRoom,"reserveRoom")&&bindFunction(dll,changeRoom,"changeRoom")&&bindFunction(dll,endRoom,"endRoom")&&
        bindFunction(dll,makeLink,"makeLink")&&bindFunction(dll,releaseLink,"releaseLink")&&
        bindFunction(dll,handshake,"handshake")&&bindFunction(dll,pull,"pull")&&
        bindFunction(dll,push,"push")&&bindFunction(dll,protection,"protection");
}
}
