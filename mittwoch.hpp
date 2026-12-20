#pragma once
#include "pokal170.hpp"
namespace wed {
using hub::panel;
using hub::broadcast::returnTo;
namespace fs=std::filesystem;
constexpr int pageID=70;
enum Pages {Home,Story7,League,Manager,Radio,Ending};
int view=Home,row=0,choice=0,slotId=0,device=1,hero=devId,oldSport=-1;
bool locked=false,chain=false;
string notice;
string tx(string de,string en){return language::english?en:de;}
struct Account {
    int chapter=0,path=0,ending=0,ambience=1,smart=1;
    int music[arenaCount]{};
    league::Season season;
} account;
fs::path location;
void load(){
    location=saveFile.empty()?fs::path{}:saveFile.parent_path()/"Mittwoch.txt";
    hub::campus::background=false;
    account={};locked=false;chain=false;notice.clear();
    std::error_code ec;
    if(location.empty()||!fs::exists(location,ec)){locked=bool(ec);return;}
    std::ifstream in(location);
    string magic,extra;Account a;
    locked=true;
    if(!(in>>magic>>a.chapter>>a.path>>a.ending>>a.ambience>>a.smart)||magic!="EPC_WED_1"||
        unsigned(a.chapter)>60||(a.chapter==60&&!a.ending)||unsigned(a.path)>12||unsigned(a.ending)>3||unsigned(a.ambience)>1||unsigned(a.smart)>1)return;
    for(int& i:a.music)if(!(in>>i)||unsigned(i)>150)return;
    if(!a.season.read(in)||(in>>extra))return;
    account=a;locked=false;
}
bool store(){
    if(locked||location.empty()||online::inRoom()||hub::firm::testing)return false;
    auto tmp=location;tmp+=".new";
    auto& a=account;
    std::ofstream out(tmp);
    out<<"EPC_WED_1 "<<a.chapter<<" "<<a.path<<" "<<a.ending<<" "<<a.ambience<<" "<<a.smart<<"\n";
    for(int i:a.music)out<<i<<" ";
    a.season.write(out);
    out.close();
    if(!out||!MoveFileExW(tmp.c_str(),location.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        notice=tx("Schreibfehler","Write failed");chain=false;return false;
    }
    return true;
}
int musicKey(int base,bool listen){
    if(listen||hub::firm::modded)return base;
    if(panel==pageID&&view==Radio&&account.music[row])return account.music[row]-1;
    if(scene==Round&&stage>=0&&stage<arenaCount&&account.music[stage])return account.music[stage]-1;
    if(!account.smart)return base;
    if(scene==Round&&limit>0&&frame>limit-600&&frame<=limit)return 60;
    if(scene!=Lobby)return base;
    if(panel==pageID)return view==Story7?65:view==League?57:37;
    if(panel==44||panel==45||panel==48){
        auto& d=hub::firm::data;
        if(d.budget<1000)return 60;
        if(d.faults>0)return 65;
        if(hub::campus::board::open&&hub::campus::board::tab==21)return 69;
        return d.minutes%1440>=1020?53:37;
    }
    return base;
}
#include "kampagne170.hpp"
void open(){
    portal::visible=false;panel=pageID;view=Home;row=choice=0;notice.clear();chain=false;
    if(locked)notice=tx("Mittwoch.txt beschädigt • Schreibschutz","Mittwoch.txt damaged • read only");
}
void launch(bool bots){
    if(locked||online::inRoom()||returnTo)return;
    auto& s=account.season;
    int n=account.chapter;
    if(view==Story7&&n>=60){view=Ending;return;}
    int left=hero,right=enemyId(n),venue=venueId(n),kind=missionRule(n);
    oldSport=modi::sportPick;
    if(view==League){
        auto [a,b]=s.fixture();
        left=s.player(a);right=s.player(b);venue=(s.game*17+s.year*13)%arenaCount;
        int event=s.sport;
        kind=event?DeskGames:Clocked;
        if(event)modi::sportPick=event-1;
    }else if(kind==DeskGames)modi::sportPick=n/5;
    if(left==right)left=(left+1)%castSize;
    hub::broadcast::duel(pageID,left,right,bots,venue,kind);
    if(!bots)mode[0]=p[0].mode=device>=4&&!pads[device-4]?1:device;
    if(view==Story7)prepare(n);
}
void settle(){
    auto& s=account.season;
    if(view==League){
        int diff=run.stats[0].hits-run.stats[1].hits;
        s.finish(winner,diff);notice=s.news;
    }else if(view==Story7){
        int n=account.chapter;
        if(winner==0){
            if(n%5==4)account.path+=choice==0;
            if(++account.chapter==60)account.ending=account.path>=9?1:account.path>=4?2:3;
            notice=tx("Kapitel abgeschlossen","Chapter complete");
        }else notice=tx("Noch ein Versuch?","Try again?");
    }
    hub::broadcast::report=notice;
    if(!store()){notice=tx("Speichern fehlgeschlagen","Save failed");chain=false;}
}
bool scored=false;
void depart(){
    hub::broadcast::leave();modi::sportPick=oldSport;scored=false;
    if(view==Story7&&account.chapter>=60)view=Ending;
}
void advance(){
    if(returnTo==pageID){
        if(scene==Round&&view==Story7)bossTick(account.chapter);
        if(scene==Result&&!scored){scored=true;settle();}
        if(scored&&chain&&t-hub::broadcast::at>1.3f){
            depart();if(view==League&&account.season.game!=0)launch(true);else chain=false;
        }
    }else if(panel==pageID&&view==League&&league::live){
        if(!league::step(account.season))notice=tx("Partie unterbrochen • keine Buchung","Interrupted • no changes");
        else if(!league::live)notice=account.season.news;
    }
}
void section(int id){
    view=id;row=choice=slotId=0;notice.clear();
}
void navigate(int dir){
    int count=view==Home?10:view==Radio?arenaCount:view==Manager?12:1;
    if(view==League){row=(row+2+dir)%2;return;}
    row=(row+dir+count)%count;
}
bool key(SDL_Keycode k){
    if(returnTo==pageID){
        if(k==SDLK_ESCAPE||k==SDLK_BACKSPACE||(scene==Result&&k==SDLK_RETURN)){chain=false;depart();return true;}
        if(k==SDLK_P||k==SDLK_RETURN){
            if(scene==Pause)scene=Round;
            else if(scene==Round){edge::reset();scene=Pause;}
        }
        return true;
    }
    if(panel!=pageID){
        if(portal::visible&&!portal::device&&!finder::shown&&k==SDLK_N&&!portal::keys.ends_with("ADMI")){open();return true;}
        return false;
    }
    if(league::live){
        if(k==SDLK_ESCAPE)league::cancel();
        if(k==SDLK_RETURN)league::follow=!league::follow;
        if(k==SDLK_LEFT||k==SDLK_RIGHT)league::focus=(league::focus+(k==SDLK_LEFT?5:1))%6;
        return true;
    }
    if(k==SDLK_ESCAPE||k==SDLK_BACKSPACE){
        if(view!=Home)section(Home);else{panel=0;portal::enter();}return true;
    }
    int dir=(k==SDLK_LEFT?-1:k==SDLK_RIGHT?1:0);
    int delta=(k==SDLK_Q?-1:k==SDLK_E?1:0);
    bool ok=k==SDLK_RETURN,autoPlay=k==SDLK_F6,x=k==SDLK_X;
    if(k==SDLK_UP||k==SDLK_DOWN){if(!locked)notice.clear();navigate(k==SDLK_UP?-1:1);return true;}
    if(view==Home){
        if(x){hub::campus::background=!hub::campus::background;return true;}
        if(dir||delta)navigate(dir+delta);
        if(!ok&&!autoPlay)return true;
        if(row==0){panel=0;hub::open(45);hub::campus::stadt::show();}
        else if(row==1){section(account.chapter==60?Ending:Story7);if(autoPlay)launch(true);}
        else if(row==2){section(League);if(autoPlay)launch(true);}
        else if(row==3)section(Manager);
        else if(row==4){panel=0;portal::enter();combatlab::open();}
        else if(row==5||row==6||row==7){
            int tab=row==5?20:row==6?21:22;panel=0;hub::open(45);hub::campus::board::show();
            if(hub::campus::board::open)hub::campus::board::selectPage(tab);
        }else if(row==8)section(Radio);
        else if(row==9){panel=0;hub::open(56);}
        return true;
    }
    if(locked)return true;
    auto& s=account.season;
    if(view==Story7){
        if(dir)hero=(hero+dir+castSize)%castSize;
        if(delta)choice^=1;
        if(x){do{device=device==7?1:device+1;}while(device==3||(device>=4&&!pads[device-4]));}
        if(ok||autoPlay)launch(autoPlay);
    }else if(view==Ending){
        if(x){account.chapter=account.path=account.ending=0;store();section(Story7);}
    }else if(view==League){
        if(dir||delta){s.sport=(s.sport+dir+delta+13)%13;store();}
        if(x){if(s.game<30&&s.game%6==0){if(!league::start(s))notice=tx("Konferenz nicht verfügbar","Conference unavailable");}else notice=tx("Konferenz nur am Spieltagbeginn","Conference at matchday start only");}
        if(k==SDLK_SPACE||autoPlay||ok){chain=k==SDLK_SPACE;launch(!ok);}
    }else if(view==Manager){
        if(dir)slotId=(slotId+dir+5)%5;
        if(delta)choice=(choice+delta+castSize)%castSize;
        if(ok){notice=s.manage(row,slotId,choice);store();}
    }else if(view==Radio){
        int& item=account.music[row];
        if(dir||delta)item=(item+151+dir+10*delta)%151;
        if(x)account.ambience^=1;
        if(autoPlay)account.smart^=1;
        if(ok)item=0;
        if(dir||delta||ok||x||autoPlay){++hub::musicRevision;store();}
    }
    return true;
}
#include "mittwochbild.hpp"
}
