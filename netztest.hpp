#pragma once
#include "netzprobe.hpp"
#include "krvn_adapter/proof.hpp"
#include "netzraumtest.hpp"
#include "netz110test.hpp"
#include "netz120test.hpp"
// Runs only on loopback. Each participant uses the production socket pump.
int networkTest(string job){
    using namespace online;
    if(job=="KRHost"||job=="KRA"||job=="KRB"||job=="KRViewer"){
        SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
        if(!SDL_Init(SDL_INIT_AUDIO))return 12;
        std::ofstream out("Netz-"+job+".txt");
        int status=internet::proof(job,out);
        out<<(status?"FAIL ":"PASS ")<<status<<std::endl;
        shutdownNet();SDL_Quit();return status;
    }
    if(job=="Campus"||job.starts_with("Rang")||(job.size()==5&&(job.starts_with("Acht")||job.starts_with("Vier"))&&job.back()>='0'&&job.back()<='7')){
        SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
        if(!SDL_Init(SDL_INIT_AUDIO))return 12;
        std::ofstream report("Netz-"+job+".txt");
        int status=job=="Campus"?campusProof(report):job.starts_with("Rang")?galleryProof(report):groupProof(job,report);
        report<<(status?"FEHLER ":"OK ")<<status<<std::endl;
        online::shutdownNet();SDL_Quit();return status;
    }
    for(string name:{"TauschHost","TauschA","TauschB","Studio","Dediziert","Dediziert8"})if(name==job){
        SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
        if(!SDL_Init(SDL_INIT_AUDIO))return 12;
        std::ofstream report("Netz-"+job+".txt");
        int status=job.starts_with("Dediziert")?serverProof(report,job=="Dediziert8"):job=="Studio"?studioProof(report):switchProof(job,report);
        report<<(status?"FEHLER ":"OK ")<<status<<std::endl;
        online::shutdownNet();SDL_Quit();return status;
    }
    for(string name:{"Raumhost","Spieler","TribuneA","TribuneB"})if(name==job){
        SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
        if(!SDL_Init(SDL_INIT_AUDIO))return 12;
        std::ofstream report("Netz-"+job+".txt");int code=roomProof(job,report);
        report<<(code?"FEHLER ":"OK ")<<code<<std::endl;
        online::shutdownNet();SDL_Quit();return code;
    }
    for(string name:{"Pruefhost","Alt","Identitaet","Manuell","Platz","Voll","Messung"})if(name==job){
        SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
        if(!SDL_Init(SDL_INIT_AUDIO))return 12;
        std::ofstream report("Netz-"+job+".txt");int code=linkProof(job,report);
        report<<(code?"FEHLER ":"OK ")<<code<<std::endl;
        online::shutdownNet();SDL_Quit();return code;
    }
    if(job!="Host"&&job!="Gast1"&&job!="Gast2"&&job!="Gast3"&&job!="Abweisung")return 7;
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
    if(!SDL_Init(SDL_INIT_AUDIO)||!SDL_GetCurrentAudioDriver()||string(SDL_GetCurrentAudioDriver())!="dummy")return 11;
    voice::Frame testTone{};
    for(int j=0;j<voice::samples;j++)testTone[j]=Sint16(3200*sin(tau*150*j/voice::rate)+1250*sin(tau*450*j/voice::rate));
    voice::SpeechGate testGate;
    bool voiceOK=false,pauseOK=false;Uint64 nextTalk=0,pauseStart=0;int talkSteps=0;
    std::ofstream out("Netz-"+job+".txt");
    bool master=job=="Host",bad=job=="Abweisung";
    if(master){
        if(!startHost(true)) {out<<message;return 8;}
        std::ofstream("Raum.tmp")<<invitation();
        out<<"Loopback bereit"<<std::endl;
    }else{
        string raw;std::ifstream("Raum.tmp")>>raw;if(!parseInvite(raw))return 9;
        if(bad)code="00000000";
        if(!join()){out<<message;return 9;}
    }
    bool miceSeen=false,done=false,sent=false,hitSeen=false,paused=false,played=false,watch=false,receivedJump=false;
    int phase=0,steps=0,seen=0;
    const int extra[]={Clocked,Teams,Collect,Chief};
    uint64_t started=SDL_GetTicks();
    while(SDL_GetTicks()-started<18000&&!done){
        online::poll();
        Keys local[4]{},guest{};
        if((scene==Pause||(scene==Round&&rule==Classic))&&inRoom()){
            ++talkSteps;
            auto now=SDL_GetTicks();
            if(now>=nextTalk){
                testGate.process(testTone,1,[](const voice::Frame& f){sendAudio(voice::encode(f));});
                nextTalk=now+20;
            }
            int me=myVoiceId();
            if(voice::players[me].output){out<<"Unerwartetes Echo"<<std::endl;break;}
            if(!voiceOK&&voice::players[(me+1)%4].output&&voice::players[(me+2)%4].output&&voice::players[(me+3)%4].output){
                voiceOK=true;out<<"Sprachchat: drei Stimmen im Kampf ohne eigenes Echo OK"<<std::endl;
            }
            if(scene==Pause){
                if(!pauseStart)pauseStart=now;
                if(!pauseOK&&voice::players[(me+1)%3].activeUntil>pauseStart+245&&
                   voice::players[(me+2)%3].activeUntil>pauseStart+245&&!voice::players[3].output){
                    pauseOK=true;out<<"Sprachchat in Pause und Freigabe P4 OK"<<std::endl;
                }
            }
        }
        if(master){
            if(phase==0&&people()==3&&slot[1]==5&&slot[2]==6&&slot[3]==7){
                opt.rule=Classic;opt.stage=6;opt.lives=1;opt.frequency=0;opt.chaos=false;
                workshop[1].w=175;startMatch();frame=2;
                // The scripted punch needs a common surface irrespective of the four-way spawn draw.
                for(int j:{0,1}){p[j].x=j?680:632;p[j].y=535;p[j].ground=0;p[j].face=j?-1:1;}
                out<<"3 Gaeste und Figurenwahl OK"<<std::endl;phase=1;
            }else if(phase==1){
                hitSeen|=p[0].stress>=12;
                receivedJump|=p[2].vy<0;
                if(hitSeen&&receivedJump&&people()==2&&p[3].mode==3){
                    out<<"Eingaben, Treffer und KI-Ersatz OK"<<std::endl;
                    scene=Pause;phase=2;steps=0;
                }
            }else if(phase==2&&++steps>70){
                scene=Round;p[2].x=-160;
                phase=3;steps=0;
            }else if(phase==3&&++steps==65){
                if(council::panel.votes[2]!=1||council::panel.who!=2)break;
                out<<"Zuschauer P3 und Stimme OK"<<std::endl;
                p[0].x=p[3].x=-160;
            }else if(phase==3&&steps>150){
                if(scene!=Result||winner!=1)break;
                out<<"Pause und Ergebnis P2 OK"<<std::endl;
                scene=Lobby;phase=4;steps=0;
            }else if(phase>=4&&phase<8&&++steps>70){
                scene=Lobby;slot[0]=devId;opt.rule=extra[phase-4];opt.stage=phase-3;startMatch();frame=10;
                if(scene!=Round)break;
                if(rule==Clocked){
                    movePlayer(0,{0,false,false,true});
                    if(!pairedMice(0))break;
                    out<<"Doppelklick Tick "<<frame<<" OK"<<std::endl;
                }
                ++phase;steps=0;
            }else if(phase==8&&++steps>70){
                scene=Lobby;opt.rule=Targets;command(SDLK_F6);frame=10;phase=9;steps=0;
            }else if(phase==9&&++steps>120){
                done=people()==0;
            }
        }else if(state==Guest){
            if(bad)break;
            if(!sent){out<<"TLS 1.3 "<<transport::protection(server.tls)<<std::endl;selectRole(seat+4);sent=true;out<<"Platz P"<<seat+1<<std::endl;}
            if(scene==Round&&rule==Classic){
                if(decks[1].w!=175||slot[seat]!=seat+4)break;
                if(!played){guest.hit=seat==1;guest.jump=seat==2;played=true;}
                hitSeen|=p[0].stress>=12;
                if(seat==2&&council::eligible(seat)){
                    guest.hit=council::panel.who!=seat;
                    if(!guest.hit)guest.move=1;
                }
                if(seat==3&&hitSeen&&voiceOK&&talkSteps>35){out<<"Ausstieg im Kampf OK"<<std::endl;done=true;}
            }
            if(scene==Pause)paused=true;
            if(scene==Result&&winner==1&&hitSeen&&paused){
                if(!desk::sheet.frozen||desk::sheet.line[1].awards[0]!=1||council::leaders()!=1)break;
                if(!watch)out<<"Abrechnung und Abstimmung P3 OK"<<std::endl;
                watch=true;
            }
            if(scene==Round&&rule==Clocked&&p[0].k==devId&&pairedMice(0)&&!miceSeen){
                miceSeen=true;out<<"Ralf und beide Maeuse OK"<<std::endl;
            }
            if(scene==Round&&watch&&!watching()&&seen<4&&rule==extra[seen]&&stage==seen+1){
                out<<"Spielbild "<<rules[rule]<<" OK"<<std::endl;seen++;
            }
            if(scene==Round&&rule==Targets&&watching()&&watch&&miceSeen&&seen==4){
                out<<"Treffer, Pause, P2-Sieg und KI-Zuschauen OK"<<std::endl;done=true;
            }
        }else if(state==Off){
            out<<message<<std::endl;done=bad&&message.find("Code")!=string::npos;break;
        }
        advance(local,guest);SDL_Delay(4);
    }
    if(!bad&&(!voiceOK||((master||seat!=3)&&!pauseOK)))done=false;
    out<<(done?"OK":"FEHLER")<<" Phase "<<phase<<" Frame "<<frame<<" Szene "<<scene<<std::endl;
    shutdownNet();SDL_Quit();return done?0:10;
}
