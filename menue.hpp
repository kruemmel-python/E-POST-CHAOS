int trainerRound=-1;
#pragma once
int cursor=0,page=0;
bool help=false,muted=false,quit=false,full=false;
bool ownClips=true;
SDL_Window* win;
SDL_Gamepad* pads[4]{};
string notice;
float until=0;
void info(string s){notice=s;until=t+2;}
#include "konfiguration.hpp"
#include "tasten.hpp"
namespace hub::broadcast::marathon {void host();}
#include "vermittlung210.hpp"
#include "netz.hpp"
#include "personal.hpp"
#include "halle.hpp"
#include "schichtbuch.hpp"
#include "online_menue.hpp"
#include "einstellungen.hpp"
void sun();
#include "ueber.hpp"
void changeMode(int i,int dir){
    if(mode[i]==online::remote)return;
    do{
        mode[i]=(mode[i]+8+dir)%8;
        if(mode[i]==0||mode[i]==3)break;
        if(mode[i]>=4&&!pads[mode[i]-4])continue;
        int n=0;for(int m:mode)n+=m==mode[i];
        if(n==1)break;
    }while(true);
    tone(360,510,.06f);
}
bool restartAsk=false;
namespace finder {
    void remember();
    void load(std::filesystem::path dir);
    string fold(const string&);
    void legacy(int category,int id);
    void focus(bool);
}
namespace modi{bool prepare(bool,bool);}
namespace combatlab {void applyStyles();}
void startMatch(bool again=false,bool automatic=false,bool resume=false){
    if(online::client())return;
    if(online::host()&&!again&&!automatic&&!online::startAllowed())return;
    if(!again)cpuShow=automatic;
    if(modi::prepare(again,automatic))return;
    int n=0;
    for(int i=0;i<4;i++){
        if(solo(opt.rule)&&i>0)continue;
        int m=lineup(i);
        n+=m!=0;
        if(m>=4&&m<=7&&!pads[m-4]){info("Gamepad fehlt. Bitte Steuerung ändern.");return;}
    }
    if(opt.rule<Cup){
    if(solo(opt.rule)&&!lineup(0)){info("P1 aktivieren oder F6 für KI drücken.");return;}
    if(opt.rule==Teams&&!online::bothSides()){info("Bitte beide Teams besetzen.");return;}
    if(n<(solo(opt.rule)||opt.rule==Chief?1:2)){info("Bitte weitere Plätze aktivieren!");return;}
    }
    if(!again&&opt.rule==Tour&&!automatic&&mode[0]!=3&&progress.next&&!resume){
        restartAsk=true;return;
    }
    if(!resume){
        if(!again)chapter=0;
        else if(run.passed&&opt.rule==Tour)chapter=(chapter+1)%6;
    }
    until=0;begin();finder::remember();combatlab::applyStyles();
}
#include "modusmenue.hpp"
#include "schichtstart.hpp"
#include "atelier.hpp"
#include "zentrale.hpp"
#include "achtkampf.hpp"
#include "navigator.hpp"
#include "combatlab170.hpp"
#include "mittwoch.hpp"
namespace online { void largeHUD(); bool playAnnouncement(int); }
void choice(int d){
    slot[cursor]=(slot[cursor]+castSize+d)%castSize;tone(530,720,.055f);
}
void command(SDL_Keycode k){
    if(online::tv::key(k))return;
    if(hub::broadcast::marathon::key(k))return;
    if(wed::key(k)||combatlab::key(k))return;
    finder::resume();
    if(finder::shown){finder::key(k);return;}
    if(portal::visible&&!portal::device&&k==SDLK_F1){finder::open();return;}
    if(hub::panel==49){hub::key(k);return;}
    if(scene==Round&&!online::inRoom()&&(k==SDLK_ESCAPE||k==SDLK_P||k==SDLK_F1))edge::reset();
    if(bindings::visible){bindings::key(k);return;}
    if(portal::visible&&portal::testing){portal::key(k);return;}
    if(gross::active()&&!online::panel){
        if(k==SDLK_ESCAPE){
            if(online::inRoom())online::stopLarge();
            else{gross::stop();hub::open(35);}
        }else if(k==SDLK_F5&&online::inRoom())online::show();
        else online::cameraKey(k);
        return;
    }
    if(hub::broadcast::key(k)||hub::mods::key(k))return;
    if(atelier::leagueKey(k))return;
    if(testBench){
        if(k==SDLK_ESCAPE||scene==Result){scene=Lobby;page=2;opt=priorRules;std::copy_n(priorModes,4,mode);testBench=false;}
        return;
    }
    if(modi::visible){modi::key(k);return;}
    if(atelier::visible){atelier::key(k);return;}
    if(hub::panel){hub::key(k);return;}
    if(portal::visible&&k==SDLK_M&&portal::keys.ends_with("AD")){portal::key(k);return;}
    if(portal::visible&&k!=SDLK_F11&&k!=SDLK_M&&k!=SDLK_V){portal::key(k);return;}
    if(scene==Lobby&&page==2&&naming){planKey(k);return;}
    if(restartAsk){
        if(k==SDLK_ESCAPE)restartAsk=false;
        if(k==SDLK_N){
            auto old=progress;progress={};saveBook();restartAsk=false;
            if(saveFailed){progress=old;info("Spielstand konnte nicht gespeichert werden");return;}
            startMatch();
        }else if(k==SDLK_RETURN||k==SDLK_R){
            bool music=opt.music;opt=progress.rules;opt.music=music;
            slot[0]=progress.hero;chapter=min(5,progress.next-int(k==SDLK_R));
            restartAsk=false;startMatch(false,false,true);
        }
        return;
    }
    if(settings::visible){settings::key(k);return;}
    if(k==SDLK_O&&!(online::inRoom()&&bindings::current[bindings::talk]==SDL_SCANCODE_O)&&!help&&!biography&&(online::panel||scene==Pause||(scene==Lobby&&!page))){
        settings::open();return;
    }
    if(k==SDLK_F12&&!online::panel&&!help&&!biography&&((scene==Lobby&&page==0)||scene==Pause)){
        voice::stop();bindings::open();return;
    }
    if(personnel::opened){personnel::key(k);return;}
    if(course::step>=0&&!help){
        if(scene==Pause&&(k==SDLK_Q||k==SDLK_BACKSPACE)){course::stop();return;}
        if(k==SDLK_TAB){course::next();return;}
        if(k==SDLK_R){course::restart();return;}
        if(k==SDLK_I||k==SDLK_T)return;
    }
    if(scene==Result&&!online::panel&&!help){
        if(k==SDLK_TAB||k==SDLK_SPACE){
            personnel::detail=personnel::detail==desk::sheet.id?-1:desk::sheet.id;return;
        }
        if(k==SDLK_F4){trainerRound=trainerRound==desk::sheet.id?-1:desk::sheet.id;return;}
        if(k==SDLK_F3&&!online::client()&&council::leaders()){
            int votes=council::leaders();
            for(int j=1;j<=6;j++)if(votes&(1<<((opt.stage+j)%6))){opt.stage=(opt.stage+j)%6;break;}
            info("Nächste Runde   /   "+stages[opt.stage]);return;
        }
    }
    if(scene==Lobby&&!online::panel&&!help&&!biography&&!online::client()){
        if(page==3&&k==SDLK_SPACE){personnel::opened=true;personnel::hero=slot[cursor];return;}
        if((!page||page==1)&&k==SDLK_F9&&!online::inRoom()){
            int m=mode[0];if(!m||m==3||m==8)m=1;
            if(m>=4&&!pads[m-4]){info("Pad fehlt. Wähle eine Tastatur für P1.");return;}
            openPage(0);course::enter(m);return;
        }
    }
    if(online::inRoom()&&(!online::viewer||online::audienceOn())){
        if(k==SDLK_F9){voice::toggle();return;}
        if(k==SDLK_F10){voice::cycleVolume();info("Sprachlautstärke   "+to_string(voice::volume)+" %");return;}
    }
    if(online::panel){online::key(k);return;}
    if(online::cameraKey(k))return;
    if(k==SDLK_V){ownClips=!ownClips;info(ownClips?"Eigene Ansagen an":"Eigene Ansagen aus");return;}
    if(k==SDLK_M){muted=!muted;info(muted?"Ton aus":"Ton an");return;}
    if(k==SDLK_F11){full=!full;SDL_SetWindowFullscreen(win,full);return;}
    if(help){help=false;return;}
    if(scene==Lobby&&page==0){
        if(k==SDLK_F8){openManual();return;}
        if(k==SDLK_F7){biography=!biography;research=false;until=0;return;}
        if(biography){
            if(k==SDLK_LEFT||k==SDLK_RIGHT)research=!research;
            if(k==SDLK_RETURN||k==SDLK_ESCAPE||k==SDLK_BACKSPACE)biography=false;
            return;
        }
    }
    if(k==SDLK_F5&&(scene==Lobby||online::inRoom())){online::show();return;}
    if(online::client()){
        if(k==SDLK_ESCAPE)online::show();
        else if(scene==Lobby&&(k==SDLK_UP||k==SDLK_DOWN)&&online::seat>0)
            online::selectRole((slot[online::seat]+castSize+(k==SDLK_UP?1:-1))%castSize);
        return;
    }
    if(scene==Replay){if(k==SDLK_ESCAPE||k==SDLK_RETURN||k==SDLK_R)stopFilm();return;}
    if(scene==Lobby){
        if(k==SDLK_F10&&portal::enabled&&!online::inRoom()){openPage(0);portal::enter();return;}
        if(k==SDLK_F6){openPage(0);startMatch(false,true);return;}
        if(k==SDLK_TAB){openPage((page+1)%4);return;}
        if(k==SDLK_F2||k==SDLK_F3||k==SDLK_F4){openPage(k==SDLK_F2?1:k==SDLK_F3?2:3);return;}
        if(page){if(k==SDLK_F1)openPage(0);else pageKey(k);return;}
    }
    if(k==SDLK_F1){if(scene==Round)scene=Pause;help=true;return;}
    if(scene==Lobby){
        switch(k){
            case SDLK_LEFT:case SDLK_A:cursor=(cursor+3)%4;break;
            case SDLK_RIGHT:case SDLK_D:cursor=(cursor+1)%4;break;
            case SDLK_UP:case SDLK_W:choice(1);break;
            case SDLK_DOWN:case SDLK_S:choice(-1);break;
            case SDLK_SPACE:changeMode(cursor,1);break;
            case SDLK_RETURN:startMatch();break;
            case SDLK_B:if(opt.rule==Story)modi::switchBook();break;
            case SDLK_ESCAPE:if(online::host())online::show();else if(portal::enabled)portal::enter();else quit=true;break;
        }
    }else if(scene==Round){
        if(k==SDLK_ESCAPE||k==SDLK_P)scene=Pause;
        if(rule==Practice){
            if(k==SDLK_T)run.dummy=!run.dummy;
            if(k==SDLK_R)begin();
            if(k==SDLK_I){drop.id=trainingItem++%10;collect(0);}
        }
    }
    else if(scene==Pause){
        if(k==SDLK_ESCAPE||k==SDLK_P||k==SDLK_RETURN)scene=Round;
        if(k==SDLK_Q||k==SDLK_BACKSPACE)scene=Lobby;
    }else{
        if(k==SDLK_RETURN)startMatch(true);
        if(k==SDLK_R)startFilm();
        if(k==SDLK_ESCAPE||k==SDLK_BACKSPACE)scene=Lobby;
    }
}
void portal::printer(){auto& n=hub::firm::data.press;if(n<100){if(++n==100)reveal("Drucker im Labor freigeschaltet!");if(n%10==0)hub::firm::store();}}
void portal::reward(){wardrobe::hacker=true;hub::firm::data.hacker=1;hub::firm::store();}
void portal::dispatch(int n){
    if(n==tutorial){
        if(!device){device=available(mode[0])?mode[0]:1;choosing=false;station=0;return;}
        if(!available(device)){device=1;return;}
        visible=false;openPage(0);course::enter(device,true,station);choosing=false;device=0;return;
    }
    visible=false;openPage(0);
    switch(n){
        case 0:break;
        case 1:case 2:case 3:opt.rule=n==1?Story:n==2?Cup:Night;startMatch();break;
        case 4:command(SDLK_F5);break;
        case 5:command(SDLK_F2);break;
        case 6:command(SDLK_F9);break;
        case 7:command(SDLK_F4);command(SDLK_SPACE);break;
        case 11:atelier::enter();break;
        case 12:command(SDLK_F3);break;
        case 14:command(SDLK_O);break;
        case 15:command(SDLK_F12);break;
        case 18:command(SDLK_F8);enter();break;
        case 19:command(SDLK_F7);break;
        case 20:quit=true;break;
        case 60:hub::open(29);hub::broadcast::marathon::key(SDLK_M);break;
        case 56:opt.rule=Classic;break;
        case 57:opt.rule=Story;startMatch();break;
        case 58:hub::open(56);hub::campus::control::ritaStart();break;
        case 36:modi::workdayStart(false);break;
        default:hub::open(n>=21?n+1:n);if(n==26&&keys.ends_with("KR"))hub::firm::side=1;break;
    }
}
void click(float x,float y,int button){
    SDL_RenderCoordinatesFromWindow(r,x,y,&x,&y);
    if(hub::broadcast::marathon::on){if(y<90)command(SDLK_ESCAPE);else if(scene==Result)command(SDLK_RETURN);return;}
    if(wed::click(x,y,button)||combatlab::click(x,y,button))return;
    finder::resume();
    if(finder::shown){finder::click(x,y,button);return;}
    if(portal::visible&&!portal::device&&x>=610&&x<1240&&y>=628&&y<660){finder::open();return;}
    if(gross::active()&&!online::panel){if(y<100&&x>950)command(SDLK_ESCAPE);return;}
    if(hub::broadcast::active()){command(y<80?SDLK_ESCAPE:scene==Result?SDLK_RETURN:x<640?SDLK_1:SDLK_2);return;}
    if(testBench){if(scene==Result||scene==Pause||y<55)command(SDLK_ESCAPE);return;}
    if(personnel::opened)return;
    if(modi::visible){modi::click(x,y);return;}
    if(atelier::visible){atelier::click(x,y,button);return;}
    if(hub::panel){hub::click(x,y,button);return;}
    if(bindings::visible){bindings::click(x,y);return;}
    if(portal::visible){portal::point(x,y,true);return;}
    if(scene==Result&&!online::panel&&!help){
        if(y>=610&&y<=647&&x>=415&&x<865){command(SDLK_TAB);return;}
        if(personnel::detail==desk::sheet.id){command(SDLK_TAB);return;}
        if(y>=677&&council::leaders()){command(SDLK_F3);return;}
    }
    if(scene==Lobby&&!help&&!page&&!online::inRoom()&&!settings::visible&&!bindings::visible&&!biography&&!online::panel&&x>428&&x<843&&y>=126&&y<165){command(SDLK_F9);return;}
    if(settings::visible){settings::click(x,y);return;}
    if(!help&&!biography&&((online::panel&&x>796&&x<1035&&y>=22&&y<=75)||
        (!online::panel&&scene==Lobby&&!page&&x>1040&&y>=16&&y<=72)||
        (!online::panel&&scene==Pause&&x>=465&&x<=815&&y>=330&&y<385))){
        settings::open();return;
    }
    if(!online::panel&&!help&&!biography&&scene==Lobby&&!page&&x>=1000&&y>=582&&y<615){command(SDLK_F12);return;}
    if(restartAsk){
        if(x>335&&x<945){
            if(y>=310&&y<368)command(SDLK_RETURN);
            if(y>=376&&y<434)command(SDLK_R);
            if(y>=456&&y<509)command(SDLK_N);
            if(y>=524&&y<580)command(SDLK_ESCAPE);
        }
        return;
    }
    if(online::panel){online::mouse(x,y);return;}
    if(help){help=false;return;}
    if(scene==Lobby&&page==0){
        if(biography){
            if(y>=596&&y<=666){
                if(x>=70&&x<=435)command(SDLK_ESCAPE);
                if(x>=454&&x<=821)command(SDLK_RIGHT);
                if(x>=838&&x<=1205)command(SDLK_F8);
            }
            return;
        }
        if(y>=134&&y<=179){
            if(x<231){command(SDLK_F7);return;}
            if(x>1040){command(SDLK_F8);return;}
        }
    }
    if(scene==Lobby&&page==0&&y>=77&&y<=132){
        if(x<245){command(SDLK_F5);return;}
        if(x>1030&&!online::client()){command(SDLK_F6);return;}
    }
    if(online::client()){
        if(scene==Lobby&&y>=553&&y<=615&&x>=288&&x<992&&online::seat>0&&online::seat<4&&!online::watching())
            online::selectRole(heroGallery::selectAt(slot[online::seat],x));
        else if(y>615||y<75)online::show();
        return;
    }
    if(scene==Lobby){
        if(page){extraClick(x,y,button);return;}
        if(y<85&&x<247){openPage(1);return;}
        if(y>=553&&y<=615&&x>=288&&x<992){
            if(mode[cursor]!=online::remote){slot[cursor]=heroGallery::selectAt(slot[cursor],x);tone(530,720,.055f);}
        }else if(y>182&&y<553&&x>=40&&x<1240){
            cursor=int(x-40)/300;
            int dir=button==SDL_BUTTON_RIGHT||x-48-cursor*300<70?-1:1;
            if(y>=481)changeMode(cursor,dir);else choice(dir);
        }else if(y>615&&x>=795)startMatch();
        else if(y>=553&&y<=615&&x>974)command(y>584?SDLK_V:SDLK_SPACE);
        else if(opt.rule==Story&&y>=626&&y<664&&x>=636&&x<771)modi::switchBook();
        else if(y>663&&x<260)command(SDLK_F10);
        else if(y>661&&x>260)openPage(x<520?2:3);
        else if(y>615&&x>260)openPage(1);
        else if(y>615)help=true;

    }else if(scene==Round&&y<50&&x>1060)scene=Pause;
    else if(scene==Replay)stopFilm();
    else if(scene==Result){
        if(y>620&&x<695)startFilm();
        else if(y>620)scene=Lobby;
        else startMatch(true);
    }
    else if(scene==Pause){
        if(y>492&&y<539){command(SDLK_F12);return;}
        if(y>540)scene=Lobby;else command(SDLK_RETURN);
    }
}
void sun(){
    box(0,0,1280,720,gold);
    for(int j=0;j<24;j++){
        float a=j*tau/24+.03f*sin(t*.4f);
        poly(0xffb917,{{640,372},{640+990*cos(a),372+990*sin(a)},{640+990*cos(a+.13f),372+990*sin(a+.13f)}});
    }
    for(int j=0;j<21;j++)for(int i=0;i<11;i++)for(int s:{0,1}){
        float x=j*14+i%2*7;
        oval(s?1280-x:x,i*14,4-j*.18f,4-j*.18f,ink,55);
    }
}
void lobby(){
    if(restartAsk){
        sun();stripe(136,114,1000,496,ink,10);
        poster("KARRIERE",640,187,68,gold,-3,3);
        label(roles[progress.hero].name+"   /   "+difficultyName[progress.rules.difficulty]+(progress.rules.hardTour?"   /   1 LEBEN":""),640,265,24,pale);
        label("ENTER   Weiter mit "+missions[min(5,progress.next)],640,339,31,gold);
        label("R   Wiederholen   /   "+missions[progress.next-1],640,406,24,milk);
        label("N   Fortschritt löschen und neu starten",640,484,22,red);
        label("ESC   Abbrechen",640,554,20,milk);return;
    }
    if(biography){drawBiography();return;}
    if(page==1){optionsPage();return;}
    if(page==2){builder();return;}
    if(page==3){passport();return;}
    sun();
    stripe(-24,22,222,40,ink);label("TAB   MENÜ",90,42,16,milk,1);
    stripe(1048,22,260,40,ink);label("O   EINSTELLUNGEN",1166,42,17,milk,1);
    stripe(-24,80,252,48,ink);
    label(online::host()?"F5   HOST  +"+to_string(online::people()):online::client()?"F5   VERBUNDEN":"F5   ONLINE",111,104,20,gold,1);
    stripe(1044,80,266,48,ink);
    stripe(-24,136,242,40,ink);label("F7   INFO",104,156,18,milk,1);
    stripe(1054,136,256,40,ink);label("F8   HANDBUCH",1166,156,18,milk,1);
    label(online::client()?(online::watching()?"ZUSCHAUER":"DU  •  P"+to_string(online::seat+1)):"F6   NUR COMPUTER",1166,104,19,gold,1);
    for(int j=0;j<3;j++){
        stripe(271+j*20,54+j*16,89-j*15,9,ink);
        stripe(931,54+j*16,90-j*13,9,ink);
    }
    poster("E-POST",487,71,97,milk,-4,6);
    poster("CHAOS",794,65,108,red,-4,6);
    stripe(428,126,415,39,ink,11);
    if(online::inRoom())online::voiceBar(640,145,396);
    else label(book.station==8?"F9 / BACK   ERSTER ARBEITSTAG":"F9 / BACK   LERNEN   •   STATION "+to_string(book.station+1),640,145,17,milk,2);
    int activeSeat=online::client()&&!online::watching()&&online::seat>0&&online::seat<4?online::seat:cursor;
    for(int i=0;i<4;i++){
        float x=48+300*i,y=198+(activeSeat==i?-7:0);
        auto role=roles[slot[i]];
        C c=role.color;
        if(i==activeSeat)box(x-5,y-5,294,358,milk);
        box(x+6,y+7,283,348,ink);box(x,y,284,348,ink);
        box(x+6,y+6,272,216,c);
        poly(role.shade,{{x+6,y+200},{x+278,y+60},{x+278,y+222},{x+6,y+222}});
        for(int j=0;j<5;j++)line(x+8,y+119+j*17,x+273,y+23+j*16,5,milk);
        star(x+139,y+145,102,role.shade,12,t*.09f);
        for(int j=0;j<6;j++)for(int h=0;h<6;h++)oval(x+259-j*11,y+17+h*11,3-j*.4f,3-j*.4f,ink,91);
        actor(slot[i],x+131,y+229,2.08f,1,0,0,0,false,true);
        stripe(x,y,69,41,ink,9);label("P"+to_string(i+1),x+35,y+19,26,tags[i],2);
        if(!mode[i]||(solo(opt.rule)&&i>0))box(x+6,y+6,272,216,ink,178);
        poly(ink,{{x,y+215},{x+284,y+195},{x+284,y+300},{x,y+300}});
        label(wardrobe::nameFor(slot[i]),x+142,y+217,43,milk,0,-3,241);
        label(role.job+"   /   "+role.special,x+142,y+263,15,c,1,0,251);
        box(x+7,y+287,270,54,mode[i]?milk:0x343451);
        label(solo(opt.rule)&&i>0?"Solo":modes[mode[i]],x+142,y+313,23,mode[i]?ink:pale,1);
        C a=mode[i]?ink:pale;
        for(int s:{-1,1}){
            float cx=x+142+s*108;
            line(cx-s*4,y+304,cx+s*4,y+313,4,a);line(cx+s*4,y+313,cx-s*4,y+322,4,a);
        }
        if(activeSeat==i)poly(ink,{{x+131,y-20},{x+153,y-20},{x+142,y-9}});
    }
    label(online::viewer?"Tribüne":online::client()?"Du bist P"+to_string(online::seat+1):"← →   Platz wählen",153,570,19,ink,1);
    label("↑ ↓   Figur wählen",153,595,19,ink,1);
    heroGallery::gallery(activeSeat);
    label(online::viewer?"Passiv":online::client()?"Tastatur 1 / Pad 1":"Leertaste   Steuerung",1118,570,18,ink,1);
    stripe(1017,583,202,29,ink,7);label("F12   Tasten",1121,596,17,gold,1);
    box(0,615,1280,105,ink);
    if(online::client()){
        label(rules[opt.rule]+"   /   "+stages[opt.stage],318,666,25,gold,1);
        label(online::watching()?"Du schaust zu":"Der Host startet die Schicht",895,666,26,milk,1);return;
    }
    label("F1   Spielhilfe",132,649,23,milk,1);label("F10   Hauptmenü",129,684,18,pale,1);
    stripe(264,626,502,78,0x303451);
    string match=opt.rule==Story?modi::bookTitle():rules[opt.rule];
    if(opt.rule==Story){
        label("F2   "+match,454,647,21,gold,1,0,335);
        stripe(637,631,119,30,gold,6);label("B   Wechsel",700,646,16,ink,1);
    }else{
        string place=opt.rule==Tour?"6 Einsätze":stages[opt.stage];
        label("F2   "+match+"   /   "+place,520,647,22,gold,1,0,461);
    }
    label("F3   Werkstatt      F4   Stempelpass",520,683,17,milk,1);
    stripe(813,639,404,65,0xac2e36,15);stripe(806,630,404,65,red,15);
    label("ENTER   SCHICHT STARTEN",1016,661,29,milk,2);
}
void overlay(){
    box(0,0,1280,720,ink,195);
    if(help){
        stripe(190,78,881,561,ink,23);stripe(226,85,805,75,gold);
        label("KURZE EINWEISUNG",640,121,47,ink);
        label("Treffer erhöhen den Stress. Je höher der Wert, desto weiter fliegst du!",640,205,21,milk,1);
        label("Ladeschlag halten und loslassen. Block + Angriff wirft Gegner hinter dich.",640,240,19,pale,1);
        const string titles[]={"Aktion","Tastatur 1","Tastatur 2","Gamepad"};
        for(int i=0;i<4;i++)label(titles[i],330+206*i,279,19,gold,1);
        for(int j=0;j<7;j++){
            label(bindings::actions[j],330,312+31*j,18,milk,1);
            for(int i=0;i<3;i++){
                int id=bindings::index(i,j);
                label(id<0?"Stick / Kreuz":bindings::caption(id),536+206*i,312+31*j,18,milk,1,0,188);
            }
        }
        label("Zweimal springen. Block + Sprung fällt durch. Spezial rettet am Rand.",640,548,19,gold,1);
        label(language::english?"Perfect block: release guard, then attack. F12 opens combat options in pause.":"Perfekter Block • Block lösen, dann Angriff. F12 öffnet in der Pause die Kampfhilfen.",640,574,17,pale,1,0,825);
        label("Volle gelbe Leiste + Spezial = Finale       /       ESC   Zurück",640,600,22,milk,1);
    }else if(scene==Result){
        if(personnel::detail==desk::sheet.id)personnel::awards();
        else resultScreen();
    } else {
        poster("KAFFEEPAUSE",640,270,96,gold,-5,6);
        stripe(468,333,334,47,ink);label("O   Einstellungen",640,355,22,gold,1);
        if(online::client()){label("Der Host hat pausiert.    F5   Online-Raum",640,407,24,milk,1);return;}
        label("ESC   Weiterspielen",640,407,28,milk,1);
        label("F1   Spielhilfe        M   Ton        F11   Vollbild",640,473,21,pale,1);
        label("F12   Tastenbelegung",640,514,20,gold,1);
        if(course::step>=0)label("R / X   Station wiederholen",640,611,20,milk,1);
        label(course::step>=0?"Q / B   Zum Schichtplan":"Q   Zum Schichtplan",640,567,21,gold,1);
    }
}
void render(){
    SDL_SetRenderDrawColor(r,20,22,43,255);SDL_RenderClear(r);
    if(cache.size()>480)clearText();
    if(gross::active()&&!online::panel){gross::draw();if(online::inRoom())online::largeHUD();flush();return;}
    if(modi::visible){modi::draw();flush();return;}
    if(atelier::visible){atelier::draw();flush();return;}
    if(hub::panel==70){wed::draw();flush();return;}
    if(hub::panel){hub::draw();flush();return;}
    if(bindings::visible){bindings::draw();flush();return;}
    if(finder::shown){finder::draw();flush();return;}
    if(portal::visible){portal::draw();flush();return;}
    if(settings::visible){settings::draw();flush();return;}
    if(personnel::opened){personnel::draw();flush();return;}
    if(scene==Lobby)lobby();else drawRound();
    hub::cinema::show();hub::mods::draw();online::speechHUD();
    if(scene==Round&&course::step>=0)trainingHint();
    if(help||scene==Pause||scene==Result)overlay();
    if(scene==Result&&!help){if(trainerRound==desk::sheet.id)trainer::draw();else label("F4  KI-Trainer",1164,653,16,gold,1);}
    hub::broadcast::overlay();hub::toast();online::tv::draw();
    if(online::panel)online::draw();
    else if(t<until&&page==0&&scene==Round){
        if(evTime<=205&&rule!=Chief&&course::step<0){
            auto positions=markers();bool free=true;
            for(int i=0;i<4;i++)if(active(i)&&positions[i].y<90&&abs(positions[i].x-640)<339)free=false;
            if(free){box(335,42,610,30,ink);label(notice,640,56,18,gold,1,0,580);}
        }
    }
    else if(t<until&&page==0){
        stripe(379,539,510,62,ink);label(notice,640,569,21,gold,1);
    }
    if(online::inRoom()&&(!online::viewer||online::audienceOn())&&!online::panel&&(scene!=Lobby||help||page||biography)){
        if(scene!=Lobby&&!help&&scene!=Result)online::voiceBar(165,61,305);
        else if(online::voiceActive())online::voiceBar(640,18,390);
    }
    flush();
}
