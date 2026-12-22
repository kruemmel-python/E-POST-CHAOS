#pragma once
#include "statistik.hpp"
#include "rundgang.hpp"
#include "erweiterungen.hpp"
#include "fernsehen.hpp"
#include "meisterschule.hpp"
#include "chaosstudio.hpp"
#include "campus.hpp"
#include "regie.hpp"
#include "schichtleben.hpp"
#include "lebensbild.hpp"
#include "dienstag.hpp"
#include "kontrollzentrum.hpp"
#include "nachtdienst.hpp"
namespace firm {
void enter(int n){
    selection=side=tech::tab=0;autoShift=false;tech::confirm=-1;note.clear();date();
    if(n==56)campus::control::openConsole();
    else if(n>=50)campus::futureOpen(n);
    else if(n>=43)campus::extraOpen(n);
    if(n==41)director::enter();
    if(n==36)campus::start();
    if(n==42){campus::autoWalk=false;campus::points=0;campus::until=t+1.44f;}
    if(n==27)mods::scan();
    if(n==32){editor::fresh();editor::drag=0;}
    if(n==30)side=data.match%8;
    if(n==22){x=dx(door)-38;y=dy(door);}
}
void key(SDL_Keycode k){
    int h=(k==SDLK_RIGHT)-(k==SDLK_LEFT),v=(k==SDLK_DOWN)-(k==SDLK_UP);
    bool ok=k==SDLK_RETURN,special=k==SDLK_SPACE,tab=k==SDLK_TAB;
    auto move=[&](int count,int delta){if(count)selection=(selection+count+delta)%count;};
    note.clear();
    if(panel==56){campus::control::key(k,h,v);return;}
    if((panel==22||panel==36)&&k==SDLK_F9){campus::control::openConsole(panel);return;}
    if(panel>=50){campus::futureKey(k,h,v);return;}
    if(panel>=43){campus::extraKey(k,h,v);return;}
    if(panel==41){director::input(k,h,v);return;}
    if(panel>=36){campus::input(k,h,v);return;}
    if(panel==32){editor::key(k);return;}
    if(panel>=29){lifeKey(k,h,v,ok,tab);return;}
    if(panel==22){
        if(k==SDLK_C){
            int target=campusSite(level,door);
            panel=36;campus::start();campus::room(target);
            return;
        }
        if(k==SDLK_Q||k==SDLK_E){elevator(k==SDLK_Q?-1:1);return;}
        if(k==SDLK_M){delivery();return;}
        if(h||v)door=(door+12+h+6*v)%12;
        if(ok||k==SDLK_F6||k==SDLK_X)room(k==SDLK_F6,k==SDLK_X);
        else if(special)speak();
        else if(tab&&!online::inRoom()){panel=26;enter(panel);}
    }else if(panel==23){
        if(h||tab){side=(side+4+h+tab)%4;selection=0;}
        if(side==1||side==3)move(side==1?castSize:arenaCount,v);
        if(ok||special)csv();
    }else if(panel==24){
        move(size,h+4*v+12*tab);
        if(ok||special){
            auto old=data;
            if(trade(selection)){
                if(store())note="Neue Karte eingeklebt!";
                else{data=old;note="Speichern fehlgeschlagen";}
            }else note=data.count[selection]?"Diese Karte hast du bereits":"Zu wenige doppelte Karten";
        }
    }else if(panel==25){
        move(4,v);auto& value=attribute(selection);
        if(h||ok||special){
            int count=min(5,rank()+1);value=(value+h+ok+special+count)%count;
            if(count==1)note="Nächster Stil ab 750 XP";
            if(!store())note="Speichern fehlgeschlagen";
        }
    }else if(panel==26){
        if(tab)side=1-side;
        if(k==SDLK_F10){panel=22;enter(panel);return;}
        move(4,v);
        if(k==SDLK_F6){autoShift=!autoShift;autoAt=t;side=0;return;}
        if(ok||special){
            autoShift=false;
            if(side)side=0;
            else turn(selection);
        }
    }else if(panel==27){
        if(tab){selection=0;mods::scan();}
        move(int(mods::packs.size()),v);
        if(ok||special||k==SDLK_F6)mods::start(selection,k==SDLK_F6);
    }else if(panel==28){
        if(tech::tab==1&&k>=SDLK_1&&k<=SDLK_3){
            for(int j=0;j<display::Total;j++)display::on[j]=k==SDLK_3||(k==SDLK_2&&j!=display::Reflections&&j!=display::Glow)||j==display::Shadows||j==display::Spotlight;
            tech::write();return;
        }
        if(tab){tech::tab=(tech::tab+1)%3;selection=0;}
        if(tab||v)tech::confirm=-1;
        move(tech::tab==1?11:7,v);
        if(h||ok||special)tech::change(h?h:1,ok||special);
    }
}
void click(float u,float v,int b){
    SDL_Keycode pick=b==SDL_BUTTON_RIGHT?SDLK_LEFT:SDLK_RETURN;
    if(panel==41){director::click(u,v,b);return;}
    if(panel==56){campus::control::click(u,v);return;}
    if(panel>=50){campus::futureClick(u,v,b);return;}
    if(panel>=43){campus::extraClick(u,v,b);return;}
    if(panel>=36){campus::click(u,v,b);return;}
    if(panel==32){editor::click(u,v,b);return;}
    if(panel>=29){
        if(panel==29&&broadcast::marathon::click(u,v))return;
        if(panel==29&&v<560){key(u<640?SDLK_1:SDLK_2);return;}
        if(panel==30&&v<560){key(u<640?SDLK_LEFT:SDLK_RIGHT);return;}
        if(panel==35&&v<560){selection=clamp(int((u-64)/286),0,3)+(v>340?4:0);key(b==SDL_BUTTON_RIGHT?SDLK_LEFT:SDLK_RIGHT);return;}
        if(v>=138&&v<548){selection=clamp(int((v-138)/67),0,panel==33?5:panel==31?4:3);if(u>591&&panel==31){key(SDLK_RIGHT);return;}}
        key(pick);return;
    }
    if(panel==22&&v>=665){key(u<640?SDLK_C:SDLK_F9);return;}
    if(panel==22&&v>108&&v<574){
        door=clamp(int((u-25)/205),0,5)+(v>349?6:0);
        x=dx(door)-38;y=dy(door);
        key(b==SDL_BUTTON_RIGHT?SDLK_SPACE:SDLK_RETURN);
    }else if(panel==23)key(v>600?SDLK_RETURN:u<640?SDLK_LEFT:SDLK_RIGHT);
    else if(panel==24){
        if(u>=71&&u<723&&v>=132&&v<603)selection=min(size-1,selection/12*12+int(u-71)/163+4*(int(v-132)/157));
        else key(v>600?SDLK_TAB:SDLK_RETURN);
    }else if(panel==25&&v>=369&&v<585){selection=int(v-369)/54;key(pick);}
    else if(panel==26){
        if(side||v>=570)key(SDLK_TAB);
        else if(u>692&&v>=266&&v<522){selection=int(v-266)/64;key(SDLK_RETURN);}
    }else if(panel==27&&v>=135&&v<575){
        int n=selection/8*8+int(v-135)/55;
        if(n<int(mods::packs.size())){selection=n;key(b==SDL_BUTTON_RIGHT?SDLK_F6:SDLK_RETURN);}
    }else if(panel==28){
        if(v>=109&&v<154){tech::tab=clamp(int(u-85)/371,0,2);selection=0;tech::confirm=-1;}
        if(u<802&&v>=171&&v<171+39*(tech::tab==1?11:7)){selection=int(v-171)/39;key(pick);}
    }
}
void draw(){
    if(panel==56){campus::control::draw();return;}
    if(panel==36){campus::drawWorld();return;}
    if(panel>=50){campus::futureDraw();return;}
    if(panel>=43){campus::extraDraw();return;}
    label(portal::entries[panel>=36?5:panel>=29?4:3][(panel-22)%7],335,60,44,gold,0,-2,610);
    stripe(1045,36,180,51,red);label("ESC   Zurück",1135,60,20,milk,1);
    if(panel==22){

        hall();
    }
    if(panel==23)stats();
    if(panel==24)cards();
    if(panel==25)career();
    if(panel==26)sim();
    if(panel==27){
        if(side){
            stripe(63,103,1145,469,0x0d2534);
            label("KR COMPILER IDE    /    MOD INSPECTOR",640,146,29,0x6affcd,1);
            label("2.1.0    •    WINDOWS x64    •    KR + C++20 + RUST",640,192,19,pale,1);
            if(!mods::packs.empty()){
                auto& pack=mods::packs[selection];
                label(pack.name,640,255,36,gold);
                label(roles[pack.hero].name+"   ›   "+pack.heroName+"      /      "+to_string(pack.bpm)+" BPM",640,309,20,milk,1);
                for(int j=0;j<4;j++){
                    auto a=pack.layout[j];box(50+.57f*a.x,267+.47f*a.y,.57f*a.w,8,0x6affcd);
                }
                for(int j=0;j<8;j++)box(747+42*j,528-pack.lead[j]*5,28,pack.lead[j]*5,firm::accents[j%5]);
            }
            label(to_string(mods::packs.size())+" OK    /    "+to_string(mods::rejected)+" Fehler",640,604,22,gold,1);
            label("↑ ↓   Auswahl     /     Tab   Neu prüfen     /     Enter   Ausführen",640,660,20,milk,1);return;
        }
        if(mods::packs.empty())label("Keine gültige .epmod im Ordner Mods",640,350,28,milk,1);
        for(int j=0;j<8;j++){
            int id=selection/8*8+j;if(id>=int(mods::packs.size()))break;
            auto& m=mods::packs[id];float v=135+j*55;
            stripe(80,v,705,49,selection==id?gold:0x303856);
            label(m.name,309,v+24,22,selection==id?ink:milk,1,0,427);
            label(m.author,650,v+24,17,selection==id?ink:milk,1,0,213);
            if(id==selection){
                actor(m.hero,1004,419,2,-1,0,1,0);label(m.heroName,1004,470,28,gold);
                label(to_string(m.chapters.size())+" Kapitel",1004,515,22,pale,1);
            }
        }
        label("Offline   /   Ohne Wertung      •      Abgewiesen   "+to_string(mods::rejected),640,595,21,pale,1);
        label("Enter   Spielen     /     F6   KI     /     Tab   Mods einlesen",640,633,19,milk,1);
    }
    if(panel==28)tech::draw();
    if(panel==41)director::draw();else if(panel>=36)campus::draw();else if(panel==32)editor::draw();else if(panel>=29)lifeDraw();
    label(!note.empty()?note:panel==22?"C   Abteilung betreten    /    F6   KI-Partie    /    X   Alternative    /    F9   Control Center":panel==23?"Daten ab 1.1.0, Archivwerte für Einsätze und Siege":"ESC   Hauptmenü",640,683,20,accents[1],1,0,1164);
}
}
