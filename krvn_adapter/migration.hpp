#pragma once
namespace online::internet {
// Abrupt broker departure after all clients have acknowledged the standby data.
inline int migration(string job,std::ofstream& out){
    bool original=job=="KRHost",watch=job=="KRViewer";
    bool volunteer=job=="KRA",shared=false,offered=false,switched=false;
    struct ReleaseProfile{bool opened;~ReleaseProfile(){if(opened)leben::close();}} profile{volunteer};
    if(volunteer){
        leben::open(std::filesystem::current_path()/"MigrationProfile");
        leben::Senses inputs{};
        for(int i=0;i<1500&&leben::view.state<0;i++){SDL_Delay(10);leben::feed(inputs);}
        if(leben::view.state<0||!talent::standIn)return 52;
    }
    publicRooms::hubAddress=env("EPOST_KRVN_BROKER");
    alias=job;phrase="migration-test";relayOnly=true;
    if(original){
        mode[0]=1;mode[1]=mode[2]=mode[3]=0;
        publicRooms::create(false);
        if(!host()||!v2)return 41;
    }else{
        string key;std::ifstream("private.tmp")>>key;
        watchOnly=watch;publicRooms::enter(key,true);
        if(state!=Connecting)return 42;
    }
    auto start=SDL_GetTicks();int observed=0,after=0,oldId=0;string prior;
    for(;SDL_GetTicks()-start<55000;SDL_Delay(12)){
        online::poll();
        if(state==Off){
            if(switched&&!volunteer&&after>=6)return 0;
            if(transfer.due){switched=true;continue;}
            if(retryAt)continue;
            out<<"Lost "<<message<<std::endl;return 43;
        }
        if(!ready||(!host()&&state!=Guest))continue;
        if(!shared){
            prior=roomCode;shared=true;
            if(original){
                if(claim.size()!=43||!shortValid(roomCode))return 44;
                std::ofstream("private.tmp")<<roomCode;
                out<<"READY"<<std::endl;
            }else{
                oldId=server.id;
                if(watch!=viewer)return 45;
            }
        }
        if(original){
            if(people()==2&&observerCount()==0&&nextHost>0&&scene==Lobby){
                opt.rule=Classic;opt.stage=6;opt.lives=5;opt.frequency=0;opt.chaos=false;opt.hazards=false;
                startMatch();out<<"HOST "<<nextHost<<std::endl;
            }
            if(scene==Round&&frame>140&&observerCount()==1&&after++>56){
                out<<"DROP "<<frame<<std::endl;
                net.stop();return 0;
            }
        }else if(!switched){
            if(volunteer&&successorEnabled&&!offered){
                officeKey(SDLK_Y);offered=true;if(!standby)return 46;
            }
            if(scene==Round&&nextHost>0&&frame>0){
                if(watch&&!observed)out<<"LATE VIEWER "<<frame<<std::endl;
                if((volunteer&&backup.reclaim.size()!=43)||(!volunteer&&!backup.reclaim.empty()))return 47;
                observed=frame;
            }
        }else{
            if(!observed||roomCode!=prior||host()!=volunteer)return 48;
            if(volunteer){
                if(hostDriver!=oldId||scene!=Round||mode[0]!=3)return 49;
                auto& slot0=talent::reserve[0];
                if(slot0.role!=p[0].k||slot0.round!=desk::sheet.id||!leben::view.values[p[0].k].steps)return 53;
                if(!after&&people()==2&&frame>observed+10){
                    auto expected=talent::standIn(p[0].k);
                    if(slot0.values.caution!=expected.caution||slot0.values.initiative!=expected.initiative||
                       !(slot0.values.caution+slot0.values.initiative>0))return 54;
                    out<<"TATARUS "<<slot0.values.caution<<" "<<slot0.values.initiative<<std::endl;
                }
                if(people()==2&&observerCount()==1&&frame>observed+10)after++;
                if(after>35){out<<"PROMOTED "<<oldId<<" AI 0 FRAME "<<frame<<std::endl;return 0;}
            }else if(scene==Round&&frame>observed+10){
                if(server.id!=oldId||watch!=viewer)return 50;
                if(++after==6)out<<"RESTORED "<<oldId<<" FRAME "<<frame<<std::endl;
                if(after>55)return 0;
            }
        }
        Keys local[4]{},guest{};advance(local,guest);
    }
    out<<"timeout "<<state<<" "<<scene<<" "<<frame<<" "<<nextHost<<std::endl;
    return 51;
}
}
