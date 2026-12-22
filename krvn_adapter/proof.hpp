#pragma once
#include "migration.hpp"
namespace online::internet {
int proof(string job,std::ofstream& out){
    if(env("EPOST_KRVN_MIGRATION")=="1")return migration(job,out);
    bool directoryTest=env("EPOST_KRVN_PUBLIC")=="1";
    if(directoryTest)publicRooms::hubAddress=env("EPOST_KRVN_BROKER");
    bool tvTest=env("EPOST_KRVN_TV")=="1";
    bool master=job=="KRHost",auditor=job=="KRViewer"||(tvTest&&job!="KRHost");
    bool cancel=env("EPOST_KRVN_CANCEL")=="1";
    bool stress=env("EPOST_KRVN_STRESS")=="1";
    bool mixed=env("EPOST_KRVN_MIXED")=="1";
    relayOnly=!mixed||job=="KRB"||job=="KRViewer";
    phrase="local-proof";
    if(master){
        mode[0]=1;mode[1]=0;mode[2]=0;mode[3]=0;
        broker=env("EPOST_KRVN_BROKER");
        if(cancel){
            if(!startHost(false,"",true))return 16;
            leave();if(state!=Off||active||listener!=INVALID_SOCKET)return 17;
            phrase="local-proof";broker=env("EPOST_KRVN_BROKER");
            out<<"CANCEL HOST"<<std::endl;
        }
        if(directoryTest){
            alias="Klaus";
            publicRooms::create(true);
            if(!active)return 61;
        }else if(!startHost(false,"",true))return 1;
    }else if(directoryTest){
        publicRooms::refresh();
        while(publicRooms::pending){publicRooms::pump();SDL_Delay(10);}
        if(publicRooms::rows.size()!=1){out<<"directory "<<message<<std::endl;return 62;}
        auto row=publicRooms::rows.front();
        if(!row.locked||row.title!="Klaus"||!row.spectate||row.relayOnly==mixed)return 63;
        watchOnly=auditor;
        publicRooms::enter(row.code,row.relayOnly);
        if(!active)return 64;
        out<<"LISTED JOIN"<<std::endl;
    }else{
        string s;std::ifstream("private.tmp")>>s;
        if(!inspect(s))return 2;
        if(cancel){
            if(!join(false,true)||state!=Connecting)return 18;
            online::key(SDLK_ESCAPE);
            if(state!=Off||active||server.valid()||!ticket.empty())return 19;
            phrase="local-proof";if(!inspect(s))return 20;
            out<<"CANCEL JOIN"<<std::endl;
        }
        watchOnly=auditor;
        if(!join(false,true))return 3;
    }
    voice::Frame tone{};
    for(int j=0;j<voice::samples;j++)tone[j]=Sint16(3200*sin(tau*150*j/voice::rate));
    auto now=SDL_GetTicks(),start=now,next=now;
    bool shared=false,cut=false,resumed=false,heard=false,result=false,handshake=false;
    int previous=-1,phase=0,count=0,recovered=0;bool stalled=false;
    size_t queuePeak=0;Uint64 loadBytes=0;
    for(;SDL_GetTicks()-start<45000;SDL_Delay(12)){
        online::poll();now=SDL_GetTicks();
        if(state==Off&&!retryAt){out<<"connection lost "<<message<<std::endl;return 4;}
        if(master&&ready&&!shared){
            if(!directoryTest){
            string value=net.invite();
            if(value.empty())return 5;
            std::ofstream("private.tmp")<<value;
            }
            shared=true;out<<"READY"<<std::endl;
        }
        if(!master&&state!=Guest)continue;
        if(!master&&!handshake){
            handshake=true;previous=server.id;
            if(auditor!=viewer)return 6;
            out<<"TLS "<<transport::protection(server.tls)<<" path "<<net.stats(server.peerId).path<<" seat "<<previous<<std::endl;
        }
        Keys local[4]{},guest{};
        if(tvTest){
            int eventKind=env("EPOST_KRVN_SHOW")=="1"?1:env("EPOST_KRVN_SHOW")=="2"?2:0;
            // Real spectators, real room, production menu actions. No gameplay inputs on clients.
            if(master&&!phase&&people()==3&&observerCount()==3){
                for(auto& peer:peers)if(peer.id>0)out<<"path "<<net.stats(peer.peerId).path<<std::endl;
                online::key(eventKind==1?SDLK_7:eventKind==2?SDLK_8:SDLK_F7);
                if(!tv::running||tv::show!=eventKind||scene!=(eventKind==2?Lobby:Round))return 31;
                phase=1;
            }
            if(eventKind==2){
                if(tv::running&&tv::show==2){
                    if(!master&&phase==0){tv::key(job=="KRViewer"?SDLK_7:SDLK_9);phase=1;}
                    if(tv::shift.round==1&&tv::stats.votes[0]==1&&tv::stats.votes[2]==2)phase=2;
                    if(!result&&tv::shift.round>=2){
                        if(phase!=2||tv::shift.decision!=3||tv::shift.output<=0)return 35;
                        out<<"RESULT "<<tv::shift.round<<" "<<tv::shift.budget<<" "<<tv::shift.staff<<" "
                           <<tv::shift.morale<<" "<<tv::shift.stock<<" "<<tv::shift.machines<<" "<<tv::shift.output<<std::endl;
                        result=true;
                    }
                    if(result&&(!master||people()==0))return 0;
                }
                advance(local,guest);if(master&&phase)hub::broadcast::marathon::advance();continue;
            }
            if(tv::running&&scene==Round&&audienceEnabled&&!panel&&tv::show==eventKind){
                if(!audienceOn())tv::key(SDLK_C);
                if(now>=next){
                    sendAudio(voice::encode(tone));next=now+50;
                    if(master){
                        for(auto& peer:peers)if(audience(peer.id)&&voice::players[peer.id].output)heard=true;
                    }else if(voice::players[0].output)heard=true;
                }
                if(!master&&phase==0){
                    tv::key(job=="KRViewer"?SDLK_7:SDLK_9);
                    tv::key(SDLK_1);tv::key(SDLK_J);phase=1;
                }
                if(tv::stats.votes[0]==1&&tv::stats.votes[2]==2&&tv::stats.tips[0]==3&&tv::stats.cheers==3&&heard){
                    if(master&&tv::choice()!=3)return 32;
                    if(phase==1){out<<"TV VOTES TIPS REACTIONS VOICE OK"<<std::endl;phase=2;}
                }
            }
            if(scene==Result&&!result){
                if(phase!=2)return 33;
                out<<"RESULT "<<frame<<" "<<winner<<" "<<stage<<" "<<rule<<std::endl;
                result=true;
                if(master)next=now+400;
            }
            if(master&&result&&scene==Result&&now>=next){
                hub::broadcast::marathon::key(SDLK_R);if(scene!=Replay)return 34;
            }
            if(scene==Replay&&result){
                if(!master)return 0;
                if(people()==0)return 0;
            }
            if(master&&result&&people()==0)return 0;
            advance(local,guest);if(master&&phase)hub::broadcast::marathon::advance();continue;
        }
        if(master&&phase==0&&people()==3&&observerCount()==1){
            advertise();officeKey(SDLK_Y);
            if(beacon!=INVALID_SOCKET||listener!=INVALID_SOCKET||listed||publishOutside||successorEnabled||!invitation().empty())return 21;
            for(auto& peer:peers)if(peer.id>0){
                if(!peer.peerId||successorInfo(peer)!=string("H\0",2))return 22;
                for(auto& data:{roster(),details(),makeView(peer.id,peer.combat)})
                    if(data.find("127.0.0.1")!=string::npos||data.find(broker)!=string::npos||data.find(net.invite())!=string::npos)return 23;
            }
            out<<"PRIVATE no listener, no beacon, no standby, no endpoint in roster, details, game view"<<std::endl;
            for(auto& peer:peers)if(peer.id>0)out<<"seat "<<peer.id<<" path "<<net.stats(peer.peerId).path<<std::endl;
            opt.rule=Classic;opt.stage=6;opt.lives=1;opt.frequency=0;opt.chaos=false;opt.hazards=false;
            startMatch();phase=1;
        }
        if(scene==Round){
            ++count;
            if(!auditor&&now>=next){
                sendAudio(voice::encode(tone));next=now+20;
                for(int i=0;i<3;i++)if(i!=myVoiceId()&&voice::players[i].output)heard=true;
            }
            if(master){
                if(!claims[1].key.empty()){cut=true;out.flush();}
                if(cut&&!resumed&&mode[1]==remote&&claims[1].key.empty()){resumed=true;out<<"REJOIN"<<std::endl;}
                if(stress&&frame>=10&&frame<=65){
                    for(auto& peer:peers)if(peer.id==2){
                        auto body=makeView(peer.id,peer.combat);
                        for(int i=0;i<32&&peer.output.empty();i++){
                            if(!peer.write(body))return 12;
                            queuePeak=std::max(queuePeak,peer.peakQueue);loadBytes+=body.size();
                        }
                    }
                }
                if(resumed)++recovered;
                if(frame>220&&recovered>85&&heard&&corrections){p[1].x=p[2].x=-195;}
            }else if(!viewer){
                if(stress&&seat==2&&frame>15&&!stalled){
                    stalled=true;SDL_Delay(410);
                }
                if(seat==1&&frame>70&&!cut){
                    cut=true;server.reset();lostLink();if(!retryAt)return 7;continue;
                }
                if(cut&&!resumed){if(seat!=previous)return 8;resumed=true;out<<"REJOIN"<<std::endl;}
                if(frame>10){
                    guest.guard=(frame/10)%2;guest.hit=frame%37==0;
                    if(frame%10==0)SDL_Delay(24);
                }
            }
        }
        if(scene==Result&&!result){
            result=true;
            out<<"RESULT "<<frame<<" "<<winner;
            for(int i=0;i<3;i++)out<<" "<<p[i].hp<<" "<<p[i].stress;
            out<<std::endl<<"voice "<<heard<<" rollback "<<corrections<<" ticks "<<count<<std::endl;
            out<<"voice_datagrams "<<KrvnVoiceChannel::sent<<" "<<KrvnVoiceChannel::received<<" dropped "<<KrvnVoiceChannel::dropped<<std::endl;
            if(!auditor&&(!heard||(mixed&&(!KrvnVoiceChannel::sent||!KrvnVoiceChannel::received))))return 9;
            out<<"late "<<KrvnVoiceChannel::lateDrops<<" samples "<<KrvnVoiceChannel::delaySamples<<" variation_sum "<<KrvnVoiceChannel::delayTotal<<" variation_peak "<<KrvnVoiceChannel::peakDelay<<" load "<<loadBytes<<" peak "<<queuePeak<<std::endl;
            if(stress&&master&&(!loadBytes||!queuePeak||queuePeak>maxBody+2))return 13;
            if(stress&&!master&&previous==2&&(!stalled||!KrvnVoiceChannel::lateDrops))return 14;
            if(!master&&previous==1&&!resumed)return 15;
            if(!master)return 0;
            if(!resumed||!corrections)return 10;
        }
        if(master&&result&&people()==0)return 0;
        advance(local,guest);
    }
    out<<"timeout "<<phase<<" frame "<<frame<<" people "<<people()<<" cut "<<cut<<" resumed "<<resumed<<" voice "<<heard<<" rollback "<<corrections<<std::endl;
    return 11;
}
}
