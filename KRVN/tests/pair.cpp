#include "../api/krvn.hpp"
#include <cassert>
#include <chrono>
#include <thread>
#include <stdexcept>
using namespace std::chrono_literals;
template<class F> void awaitPair(F predicate){
    for(int i=0;i<500;++i){
        if(predicate())return;
        std::this_thread::sleep_for(10ms);
    }
    throw std::runtime_error("P2P timeout");
}
int main(){
    krvn::Context host,guest;
    host.mode=guest.mode="pair";
    assert(host.create("P2P","EPOST14",std::string(64,'a'),false,""));
    awaitPair([&]{return !host.invite().empty();});
    assert(host.parse(host.invite()).app=="EPOST14");
    assert(host.qr().size()==57*57);
    assert(guest.join(host.invite(),false,""));
    awaitPair([&]{return !guest.invite().empty();});
    assert(guest.qr().size()==57*57);
    assert(!host.answer("bad"));
    assert(host.answer(guest.invite()));
    awaitPair([&]{return host.poll().type==krvn::CONNECTED;});
    awaitPair([&]{return guest.poll().type==krvn::CONNECTED;});
    char data[8]{};
    assert(host.write(2,"pair",4)==4);
    awaitPair([&]{return guest.read(1,data,8)==4;});
    assert(std::string(data,4)=="pair");
    assert(guest.send(1,"voice",5)==5);
    awaitPair([&]{return host.receive(2,data,8)==5;});
    assert(std::string(data,5)=="voice");
    guest.stop();host.stop();
}
