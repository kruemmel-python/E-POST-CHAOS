#define main release_entry
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    using namespace online;
    if(!SDL_Init(0))return 4;
    auto canvas=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(canvas);if(!r)return 4;
    int count=0,errors=0;
    auto check=[&](bool ok,string name){++count;if(!ok){++errors;std::cout<<"FAIL "<<name<<std::endl;}};
    auto shown=[&](string text){
        // grafik.hpp concatenates face 1 with the visible string.
        for(const auto& item:cache)if(item.first.ends_with(":1"+text))return true;
        return false;
    };
    const string user="Kaffee",chat="Sprache",nickname="Frei";
    check(publicName(user)&&publicName(nickname),"valid names");
    alias=user;badge[0].name=user;shortCode="12345";
    addresses={"127.0.0.1"};roomPin=string(64,'A');code="12345678";
    string bytes=details(),invite=invitation();
    Writer table;table.byte('T');table.text(nickname);table.byte(1);
    table.text(user);table.number(4);table.number(3);table.number(9);
    check(receiveTable(table.data),"table");
    string advert="EP14";advert+=char(0);advert+=char(0);advert+=char(2);advert+="91827";
    advert+=char(0);advert+=char(1);advert+=char(3);
    directoryEntry("127.0.0.1",advert.data(),int(advert.size()),SDL_GetTicks());
    check(found.size()==1,"offer");
    saved.push_back({"127.0.0.1",nickname});
    int locales=0;
    for(int id=0;id<20;id++){
        if(!std::filesystem::exists(language::localeFolder()/(string(language::localeCodes[id])+".txt")))continue;
        ++locales;
        check(language::setLocale(id),"locale "+to_string(id));
        if(id==1)check(language::translate(user)!=user&&language::translate(chat)!=chat,"real dictionary collision");
        check(details()==bytes&&invitation()==invite,"unchanged wire bytes");
        badge[0].name.clear();
        check(receiveDetails(bytes)&&badge[0].name==user,"roundtrip nickname");
        check(receiveTable(table.data)&&season==nickname&&leaders[0].name==user,"ranked table");
        clearText();drawOffice();check(shown(user),"alias");
        clearText();inBook=true;drawDirectory();check(shown(nickname),"bookmark");
        clearText();inBook=false;drawDirectory();check(shown("LAN 91827 "+language::translate("Europa")+" 8P "+language::translate("LIVE")),"directory offer");
        clearText();tableOpen=true;drawLeague();check(shown("1    "+user)&&shown(language::translate("SAISON")+"    /    "+nickname),"standings");
        clearText();tableOpen=false;stands=true;badge[gallery(0)].name=user;drawLeague();check(shown(user),"audience");
        badge[gallery(0)].name.clear();stands=false;
        clearText();auto& sub=voice::subtitles::track;sub.who=0;sub.text=chat;sub.until=SDL_GetTicks()+5000;
        liveText();check(shown(user+"    /    "+chat),"literal chat");
        check(details()==bytes&&invitation()==invite,"wire bytes after draw");
        std::cout<<language::localeCodes[id]<<" cumulative errors "<<errors<<std::endl;
    }
    check(locales==20,"all 20 real catalogs");
    clearText();SDL_DestroyRenderer(r);SDL_DestroySurface(canvas);SDL_Quit();
    std::cout<<count<<" checks, "<<errors<<" errors, "<<locales<<" locales\n";return errors?9:0;
}
