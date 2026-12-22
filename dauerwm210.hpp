#pragma once
namespace online::station {
namespace schedule=hub::broadcast::marathon;
bool enabled=false,started=false;
int edition=1,previous=-1;
Uint64 retry=0;
string endpoint;
void begin(){
    enabled=internet::env("EPOST_WM_AUTO")=="1";
    if(!enabled)return;
    endpoint=internet::env("EPOST_KRVN_BROKER");
    if(endpoint.empty())endpoint=vermittlung::aktuell();
    if(!vermittlung::gueltig(endpoint)){
        enabled=false;info("Zuerst eine Brokeradresse mit Port kopieren.");return;
    }
    portal::visible=false;finder::shown=false;hub::panel=0;panel=false;scene=Lobby;
}
void tick(){
    if(!enabled)return;
    if(started&&state==Off){
        // An expired lease ends all links. Retry this fixture, not the whole bracket.
        if(schedule::net&&schedule::on){schedule::cleanup();schedule::endHost();}
        schedule::resumeCup=true;started=false;retry=SDL_GetTicks()+3000;
    }
    if(started&&host()){
        // Leaving the marathon from the keyboard always cancels unattended operation.
        if(!tv::running){enabled=false;leave();panel=true;return;}
        edition=tv::cycle;previous=tv::champion;
        return;
    }
    if(state!=Off||scene!=Lobby||SDL_GetTicks()<retry)return;
    if(portal::visible||finder::shown||hub::panel){enabled=false;schedule::resumeCup=false;return;}
    retry=SDL_GetTicks()+10000;
    phrase.clear();alias="TV-WM";panel=false;internet::relayOnly=true;watchOnly=false;
    publicRooms::hubAddress=endpoint;
    publicRooms::create(true);
    if(!host()){info(message);return;}
    tv::open(1);
    if(!tv::running){leave();return;}
    tv::cycle=edition;tv::champion=previous;started=true;
}
}
