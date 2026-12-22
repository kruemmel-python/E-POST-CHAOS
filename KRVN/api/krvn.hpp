#pragma once
#include "krvn.h"
#include <string>
#include <charconv>
#include <vector>
#include <array>
#ifdef _WIN32
#include <windows.h>
#elif defined(KRVN_DYNAMIC)
#include <dlfcn.h>
#include <unistd.h>
#endif
namespace krvn {
enum {NONE,READY,CONNECTED,CLOSED,ERROR_EVENT,STOPPED,LISTED};
struct Room {std::string code,title,region;int game,rating,players,limit;bool locked,relayOnly,spectate,spectatorOnly;};
struct Event {int type=0;uint32_t peer=0;std::string path,error;int rtt=0;};
struct Invitation {std::string broker,pin,app,code;bool relayOnly=false;};
class Context {
 uint64_t id=0;
 static int invoke(krvn_request &r){
#ifdef _WIN32
  static auto dll=LoadLibraryExW(L"KRVN.dll",nullptr,LOAD_LIBRARY_SEARCH_APPLICATION_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
  static auto fn=dll?reinterpret_cast<decltype(&krvn_v1)>(reinterpret_cast<uintptr_t>(GetProcAddress(dll,"krvn_v1"))):nullptr;
  return fn?fn(&r):KRVN_UNSUPPORTED;
#elif defined(KRVN_DYNAMIC)
  static auto fn=[]()->decltype(&krvn_v1){
   char p[4096];auto n=readlink("/proc/self/exe",p,sizeof p);
   if(n<=0||n>=int(sizeof p))return nullptr;
   std::string file(p,n);
   auto lib=dlopen((file.substr(0,file.rfind('/')+1)+"libkrvn.so").c_str(),RTLD_NOW|RTLD_LOCAL);
   return lib?reinterpret_cast<decltype(&krvn_v1)>(dlsym(lib,"krvn_v1")):nullptr;
  }();
  return fn?fn(&r):KRVN_UNSUPPORTED;
#else
  return krvn_v1(&r);
#endif
 }
 int io(uint32_t op,uint32_t peer,void* p=nullptr,int n=0){
  if(n<0)return KRVN_INVALID;
  krvn_request r{id,op,peer,uint32_t(n),uint32_t(n),p};
  return invoke(r);
 }
 std::vector<std::string> rpc(uint32_t op,uint32_t peer,std::initializer_list<std::string> args={}){
  std::array<char,8192> b{};uint32_t len=0;
  for(auto &a:args){
   if(a.size()>=b.size()-len||a.find('\0')!=std::string::npos)return {};
   a.copy(b.data()+len,a.size());len+=uint32_t(a.size())+1;
  }
  krvn_request r{id,op,peer,len,uint32_t(b.size()),b.data()};
  int n=invoke(r);std::vector<std::string> out;
  if(n<1||n>int(b.size()))return out;
  int start=0;
  for(int i=0;i<n;++i)if(!b[i]){out.emplace_back(b.data()+start,i-start);start=i+1;}
  return out;
 }
 Event status(uint32_t op,uint32_t peer){
  auto v=rpc(op,peer);Event e;
  if(v.size()==5){
   auto num=[](const std::string& s,auto& x){std::from_chars(s.data(),s.data()+s.size(),x);};
   num(v[0],e.type);num(v[1],e.peer);e.path=v[2];e.error=v[3];num(v[4],e.rtt);
   if(e.type==CONNECTED&&op==KRVN_POLL&&io(KRVN_ACCEPT,e.peer)<1)e.type=CLOSED;
  }
  return e;
 }
public:
 std::string ca,mode="auto";int limit=32;
 Context(){krvn_request r{};r.op=KRVN_NEW;if(invoke(r)>0)id=r.handle;}
 Context(const Context&)=delete;Context& operator=(const Context&)=delete;
 ~Context(){if(id)io(KRVN_FREE,0);}
 bool valid()const{return id!=0;}
 std::string title,region,reclaimCode,reclaimKey;
 int game=0,rating=1000;
 bool listed=false,spectate=false;
 bool browse(std::string broker,std::string app,std::string pin,int strength=1000,int filter=-1){
  return !rpc(KRVN_BROWSE,0,{broker,app,pin,ca,std::to_string(strength),std::to_string(filter)}).empty();
 }
 std::vector<Room> rooms(){
  std::vector<Room> result;
  auto number=[](const std::string& s){int x=0;std::from_chars(s.data(),s.data()+s.size(),x);return x;};
  for(unsigned i=0;i<256;i++){
   auto v=rpc(KRVN_ROOM,i);if(v.size()!=11)break;
   result.push_back({v[0],v[1],v[2],number(v[3]),number(v[4]),number(v[5]),number(v[6]),v[7]=="1",v[8]=="1",v[9]=="1",v[10]=="1"});
  }
  return result;
 }
 bool update(int currentGame,bool spectatorOnly){return !rpc(KRVN_UPDATE,uint32_t(currentGame),{spectatorOnly?"1":"0"}).empty();}
 std::string migrationKey(){auto v=rpc(KRVN_SUCCESSOR,0);return v.empty()?std::string{}:v[0];}
 bool joinCode(std::string broker,std::string app,std::string pin,std::string code,bool relayOnly=true,std::string password=""){
  return !rpc(KRVN_SHORT,0,{broker,app,pin,code,relayOnly?"1":"0",password,ca,mode}).empty();
 }
 bool create(std::string broker,std::string app,std::string pin,bool relayOnly,std::string password){
  if(!title.empty()){
   if(rpc(KRVN_META,0,{title,region,std::to_string(game),std::to_string(rating),listed?"1":"0",spectate?"1":"0",pin}).empty())return false;
   if(!reclaimCode.empty()&&rpc(KRVN_RECLAIM,0,{reclaimCode,reclaimKey}).empty())return false;
  }
  return !rpc(KRVN_CREATE,0,{broker,app,pin,relayOnly?"1":"0",password,ca,mode,std::to_string(limit)}).empty();
 }
 bool join(std::string invitation,bool relayOnly,std::string password){
  return !rpc(KRVN_JOIN,0,{invitation,relayOnly?"1":"0",password,ca,mode}).empty();
 }
 Invitation parse(std::string invitation){auto v=rpc(KRVN_PARSE,0,{invitation});if(v.size()!=5)return {};return {v[0],v[1],v[2],v[3],v[4]=="1"};}
 Event poll(){return status(KRVN_POLL,0);}
 Event stats(uint32_t peer){return status(KRVN_STATS,peer);}
 std::string invite(){auto v=rpc(KRVN_INVITE,0);return v.empty()?std::string{}:v[0];}
 int read(uint32_t p,void* b,int n){return io(KRVN_READ,p,b,n);}
 int write(uint32_t p,const void* b,int n){return io(KRVN_WRITE,p,const_cast<void*>(b),n);}
 int send(uint32_t p,const void* b,int n){return io(KRVN_SEND,p,const_cast<void*>(b),n);}
 int receive(uint32_t p,void* b,int n){return io(KRVN_RECEIVE,p,b,n);}
 void disconnect(uint32_t p){io(KRVN_DISCONNECT,p);}
 void stop(){io(KRVN_STOP,0);}
};
}
