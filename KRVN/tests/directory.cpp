#include "../api/krvn.hpp"
#include <iostream>
#include <thread>
#include <stdexcept>
using namespace std::chrono_literals;
namespace {
void require(bool ok,const char* what){if(!ok)throw std::runtime_error(what);}
krvn::Event wait(krvn::Context& c,int type) {
 auto end=std::chrono::steady_clock::now()+12s;
 while(std::chrono::steady_clock::now()<end){
  auto ev=c.poll();
  if(ev.type==type)return ev;
  require(ev.type!=krvn::ERROR_EVENT,"unexpected error");
  std::this_thread::sleep_for(8ms);
 }
 throw std::runtime_error("timeout");
}
}
int main(int argc,char** argv)try{
 require(argc==3,"expected broker and CA");
 std::string broker=argv[1],app="test2";
 krvn::Context host,guest,search,other,next,late,hidden;
 for(auto* c:{&host,&guest,&search,&other,&next,&late,&hidden}){
  require(c->valid(),"context");
  c->ca=argv[2];c->title="Eisbahn";c->game=5;c->rating=1200;c->region="EU";c->listed=true;c->spectate=true;
 }
 require(host.create(broker,app,"pin1",false,""),"create");
 wait(host,krvn::READY);
 auto code=host.parse(host.invite()).code;
 require(code.size()==10&&host.migrationKey().size()==43,"code and key");
 other.title="Kantine";other.rating=1800;
 require(other.create(broker,app,"pin2",true,""),"other");
 wait(other,krvn::READY);
 hidden.listed=false;
 require(hidden.create(broker,app,"pin3",true,"password"),"private");
 wait(hidden,krvn::READY);
 auto rooms=[&](int rating){
  require(search.browse(broker,app,"",rating),"browse");
  wait(search,krvn::LISTED);
  auto r=search.rooms();require(r.size()==2,"room count");
  return r;
 };
 require(rooms(1600)[0].title=="Kantine","ranking 1");
 require(rooms(1250)[0].code==code,"ranking 2");
 require(guest.joinCode(broker,app,"",code),"join");
 wait(guest,krvn::READY);
 require(guest.parse(guest.invite()).pin=="pin1"&&guest.migrationKey().empty(),"verified metadata");
 require(wait(guest,krvn::CONNECTED).path=="relay","default relay");
 wait(host,krvn::CONNECTED);
 require(host.update(9,true),"update");
 std::this_thread::sleep_for(200ms);
 auto now=rooms(1200)[0];
 require(now.game==9&&now.spectatorOnly&&now.players==2,"live status");
 next.reclaimCode=code;next.reclaimKey=host.migrationKey();
 host.stop();
 wait(guest,krvn::ERROR_EVENT);
 require(next.create(broker,app,"newpin",false,""),"successor");
 wait(next,krvn::READY);
 require(next.parse(next.invite()).code==code,"same code");
 require(late.joinCode(broker,app,"",code,false),"rejoin");
 wait(late,krvn::READY);
 require(late.parse(late.invite()).pin=="newpin","rotated pin");
 require(wait(late,krvn::CONNECTED).path=="direct","direct opt-in");
 wait(next,krvn::CONNECTED);
 std::cout<<"Directory, rating, privacy, live slots, relay, succession and direct path PASS"<<std::endl;
 return 0;
}catch(std::exception const& e){std::cerr<<e.what()<<std::endl;return 1;}
