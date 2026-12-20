#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bit>
#include <fstream>
#include <vector>
#include <filesystem>
#include <stdexcept>
namespace speicher {
namespace fs=std::filesystem;
using Bytes=std::vector<unsigned char>;
constexpr const char* names[]={"context.tacmr","organism-body-v1.bin","personal.bin","mind/environment_map.tcm","mind/experience_core.tns","mind/identity.pms","mind/identity.tns","mind/manifest.txt","mind/sdk_state.bin"};
inline void require(bool valid){if(!valid)throw std::runtime_error("TATARUS archive");}
inline unsigned digest(const Bytes& b){
    unsigned v=2166136261u;for(auto c:b)v=(v^c)*16777619u;return v;
}
inline Bytes read(const fs::path& path){
    auto n=fs::file_size(path);
    require(n>0&&n<=134217728);
    Bytes b(n);std::ifstream in(path,std::ios::binary);
    require(bool(in.read(reinterpret_cast<char*>(b.data()),n)));return b;
}
inline void write(const fs::path& path,const Bytes& b){
    std::ofstream out(path,std::ios::binary);out.write(reinterpret_cast<const char*>(b.data()),b.size());out.close();require(bool(out));
}
inline void put(Bytes& b,unsigned n){for(int i=0;i<4;i++)b.push_back((n>>(i*8))&255);}
inline unsigned get(const Bytes& b,size_t& pos){
    require(pos+4<=b.size());unsigned n=0;for(int i=0;i<4;i++)n|=unsigned(b[pos++])<<(8*i);return n;
}
struct Cabinet{
    HMODULE h=LoadLibraryExW(L"cabinet.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    ~Cabinet(){if(h)FreeLibrary(h);}
    template<class T>T fn(const char* name){require(h);auto p=GetProcAddress(h,name);require(p);return std::bit_cast<T>(p);}
    Bytes convert(Bytes& b,bool pack,size_t n){
        using Create=BOOL (WINAPI*)(DWORD,void*,void**);
        using Run=BOOL (WINAPI*)(void*,void*,size_t,void*,size_t,size_t*);
        using Close=BOOL (WINAPI*)(void*);
        auto create=fn<Create>(pack?"CreateCompressor":"CreateDecompressor");
        auto run=fn<Run>(pack?"Compress":"Decompress");
        auto close=fn<Close>(pack?"CloseCompressor":"CloseDecompressor");
        require(n&&n<=134217728);Bytes result(n);size_t got=0;void* handle=nullptr;
        require(create(4,nullptr,&handle)!=0); // Windows XPRESS Huffman
        auto ok=run(handle,b.data(),b.size(),result.data(),result.size(),&got);
        close(handle);require(ok&&got>0&&got<=n&&(pack||got==n));result.resize(got);return result;
    }
};
struct Temp{
    fs::path path;
    explicit Temp(const fs::path& dir){
        static std::atomic<unsigned> serial{};
        path=dir/(".work-"+std::to_string(GetCurrentProcessId())+"-"+std::to_string(GetTickCount64())+"-"+std::to_string(++serial));
        require(fs::create_directory(path));fs::create_directory(path/"mind");
    }
    ~Temp(){std::error_code ec;for(auto n:names)fs::remove(path/n,ec);fs::remove(path/"mind",ec);fs::remove(path,ec);}
};
inline void pack(const fs::path& dir,const fs::path& dest){
    Bytes b;
    for(auto name:names){
        auto v=read(dir/name);put(b,unsigned(v.size()));b.insert(b.end(),v.begin(),v.end());
    }
    Bytes data;put(data,0x35435045);put(data,unsigned(b.size()));put(data,digest(b));
    auto coded=Cabinet{}.convert(b,true,b.size()*2+4096);
    data.insert(data.end(),coded.begin(),coded.end());write(dest,data);
}
inline void extract(const fs::path& src,const fs::path& dir){
    Bytes data=read(src);size_t p=0;require(get(data,p)==0x35435045);
    auto n=get(data,p),hash=get(data,p);data.erase(data.begin(),data.begin()+p);
    auto b=Cabinet{}.convert(data,false,n);require(digest(b)==hash);
    p=0;
    for(auto name:names){
        auto size=get(b,p);require(size&&p+size<=b.size());
        write(dir/name,Bytes(b.begin()+p,b.begin()+p+size));p+=size;
    }
    require(p==b.size());
}
}
