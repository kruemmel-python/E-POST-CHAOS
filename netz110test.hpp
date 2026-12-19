#pragma once
int studioProof(std::ostream& out){
    using namespace voice;
    Mixer fx;Calibration cal;int sense=1;
    Frame hum{},sample{};
    for(int i=0;i<samples;i++){
        hum[i]=i%2?174:-174;
        sample[i]=Sint16(1250*sin(tau*200*i/rate));
    }
    for(int n=0;n<100;n++)if(cal.push(hum,fx,sense)!=(n==99))return 81;
    if(fx.noise!=174||sense!=1)return 82;
    Processor rec;auto quiet=hum;
    for(int i=0;i<4;i++){quiet=hum;rec.clean(quiet,fx,false);}
    if(rms(quiet)>rms(hum)*.2f)return 83;
    reference.append(sample);auto echo=sample;fx.denoise=false;
    for(auto& a:echo)a/=2;
    rec.clean(echo,fx,true);if(rms(echo)>3)return 84;
    auto leveled=rec.colour(sample,fx);
    if(rms(leveled)<=rms(sample))return 85;
    fx.level=false;fx.effect=1;
    if(rec.colour(sample,fx)==sample)return 86;
    fx.effect=2;rec={};
    int flips=0;
    for(int n=0;n<16;n++){
        auto pitched=rec.colour(sample,fx);
        if(n>3)for(int j=1;j<samples;j++)flips+=pitched[j-1]<0&&pitched[j]>=0;
    }
    if(flips<60||flips>85)return 87;
    auto stereoOut=panFrame(sample,.8f,1);
    if(std::abs(stereoOut[40])*2>=std::abs(stereoOut[41]))return 88;
    out<<"Kalibrierung, Pegel, Echo, Rauschen, Roboter, Helium und Stereo OK"<<std::endl;
    Keys k{};k.guard=k.heavy=true;
    auto keep=online::bridgeHold(k,25,true,true);
    auto released=online::bridgeHold(k,1,true,true);
    auto idle=online::bridgeHold(k,25,false,false);
    if(!keep.hit||!keep.special||keep.jump||released.hit||released.special||idle.hit||idle.special)return 113;
    out<<"Griff und Halteaktion bei kurzer Paketluecke, Loslassen und Leerlauf OK"<<std::endl;
    auto clipsPath=std::filesystem::path("Test-Aufnahmen");
    if(!std::filesystem::create_directory(clipsPath))return 154;
    saveFile=clipsPath/"Studio-Profil.txt";
    std::vector<Frame> takes(5,sample);
    for(int id=0;id<4;id++){
        if(!online::saveClip(id,takes)||online::loadClip(id)!=takes||!online::playAnnouncement(id))return 151;
        online::clearClip();
        std::ofstream(online::clipFile(id,true))<<"";
        if(online::playAnnouncement(id))return 152;
        std::ofstream(online::clipFile(id),std::ios::binary)<<"RIFF";
        if(!online::loadClip(id).empty())return 153;
        std::filesystem::remove(online::clipFile(id));
        std::filesystem::remove(online::clipFile(id,true));
    }
    saveFile.clear();std::filesystem::remove(clipsPath);
    out<<"Vier eigene WAV-Durchsagen, lokales Abspielen, Ausschalten und fehlerhafte WAV-Datei OK"<<std::endl;
    return 0;
}
int serverProof(std::ostream& out){
    using namespace online;
    string inv;std::ifstream("Server.tmp")>>inv;
    if(!parseInvite(inv)||address!="127.0.0.1"||!join())return 89;
    auto started=SDL_GetTicks();bool sent=false;int count=0;
    while(SDL_GetTicks()-started<18000){
        online::poll();
        if(state==Guest){
            if(!sent){sent=true;selectRole(castSize-1);if(!server.write(string("A")+char(1)))return 90;}
            if(scene==Round&&p[seat].k==castSize-1&&opt.stage==arenaCount-1){
                if(++count>=140&&frame>0){
                    out<<"Dedizierter Server, native Spielbilder, letzte Arena, letzte Rolle und TLS 1.3 OK"<<std::endl;
                    return 0;
                }
            }
            Keys local[4]{},action{};action.move=1;advance(local,action);
        }else if(state==Off){out<<message<<std::endl;return 91;}
        SDL_Delay(12);
    }
    return 92;
}
int switchProof(const string& job,std::ostream& out){
    using namespace online;
    bool initial=job=="TauschHost";
    string pw="Raum-Testaktion";
    if(initial){
        if(!startHost(true))return 93;
        mode[0]=1;mode[1]=mode[2]=0;mode[3]=3;
        phrase=pw;successorEnabled=true;badge[1].group=badge[2].group=2;
        assignedSquad[0]=0;assignedSquad[1]=0;assignedSquad[2]=1;
        opt.rule=Teams;opt.stage=9;
        Link invalid;
        if(admit(invalid,"EPOST10-"+code)||invalid.id!=-1)return 94;
        std::ofstream("Tausch.tmp")<<invitation();
    }else{
        string s;std::ifstream("Tausch.tmp")>>s;phrase=pw;
        if(!parseInvite(s)||address!="127.0.0.1"||!join())return 95;
    }
    auto started=SDL_GetTicks();Uint64 last=0;
    int first=-1;bool switched=false,reported=false;
    voice::Frame sample{};for(int i=0;i<voice::samples;i++)sample[i]=Sint16(2300*sin(tau*180*i/voice::rate));
    auto packet=voice::encode(sample);
    while(SDL_GetTicks()-started<25000){
        online::poll();
        if(initial){
            if(people()==2&&std::filesystem::exists("Tausch1.tmp")&&std::filesystem::exists("Tausch2.tmp")){
                if(nextHost!=1||voice::players[1].output||voice::players[2].output||!bothSides())return 96;
                pane=Pane::Office;
                if(!roomPicture("Leitstelle.png"))return 97;
                pane=Pane::Connection;
                out<<"Passwort, feste Teams, privater Gruppenkanal ohne Host und Ersatzhost-Pin OK"<<std::endl;
                closeFd(listener);
                for(auto& x:peers)x.reset(); // TCP loss, no orderly room-close notification.
                return 0;
            }
        }else if(host()){
            if(first!=1||opt.stage!=9||opt.rule!=Teams)return 98;
            if(people()==1&&std::filesystem::exists("Gewechselt.tmp")){
                out<<"Standby hat privaten Raum mit vorab bestaetigtem Zertifikat uebernommen"<<std::endl;return 0;
            }
        }else if(state==Guest){
            if(first<0)first=seat;
            if(successorEnabled&&passwordProtected&&channel!=GroupVoice&&!switched){
                if(assignedSquad[1]!=0||assignedSquad[2]!=1)return 99;
                if(first==1)officeKey(SDLK_Y);
                changeRoute(GroupVoice);
                selectRole(19+first);
            }
            if(channel==GroupVoice&&SDL_GetTicks()-last>=24){
                sendAudio(packet);last=SDL_GetTicks();
            }
            if(!reported&&nextHost==1&&voice::players[3-first].output&&opt.stage==9){
                std::ofstream("Tausch"+to_string(first)+".tmp")<<"OK";reported=true;
            }
            if(switched&&opt.stage==9&&slot[seat]==19+first){
                if(first!=2||seat!=1||!server.secure||expectedPin.empty())return 100;
                std::ofstream("Gewechselt.tmp")<<"OK";
                out<<"Zweiter Gast hat Ersatzhost automatisch via TLS erreicht"<<std::endl;
                SDL_Delay(250);return 0;
            }
        }else if(retryAt||transfer.pending)switched=true;
        else if(state==Off){out<<message<<std::endl;return 101;}
        if(host()||state==Guest){Keys controls[4]{};advance(controls,{});}
        SDL_Delay(4);
    }
    out<<"Abbruch bei "<<state<<" / "<<first<<" / "<<nextHost<<" / "<<reported<<" / "<<message<<std::endl;
    return 102;
}
