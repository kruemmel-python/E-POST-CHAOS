#pragma once
namespace online {
// Save only the local room. Campus interactions already suppress offline
// progress online, but the live route still needs a temporary room number.
int returnRoom=-1,visitPanel=0;
void syncTour(bool closing=false){
    if(visitPanel&&(closing||!inRoom()||scene!=Lobby||gross::active()||hub::panel!=visitPanel)){
        if(hub::panel==visitPanel)hub::panel=0;
        if(returnRoom>=0)hub::firm::data.roomId=returnRoom;
        returnRoom=-1;visitPanel=0;
    }
    if(!closing&&openWorld){
        openWorld=false;
        if(inRoom()&&scene==Lobby&&!gross::active()&&!visitPanel){
            visitPanel=nightTour?36:22;
            if(visitPanel==36)returnRoom=hub::firm::data.roomId;
            portal::visible=false;hub::open(visitPanel);
        }
    }
    if(!visitPanel&&inRoom())worldPosition(-1,0,0,0);
}
}
