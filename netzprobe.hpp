#pragma once
// Isolated processes on loopback. Only machine-monotonic timestamps are exported.
int linkProof(string job,std::ostream& out){
    using namespace online;
    auto now=[](){LARGE_INTEGER t;QueryPerformanceCounter(&t);return t.QuadPart;};
    LARGE_INTEGER hz;QueryPerformanceFrequency(&hz);
    bool serving=job=="Pruefhost";
    if(serving){
        if(!startHost(true))return 21;
        std::ofstream("Vorher.tmp")<<invitation();
        leave();
        if(!startHost(true))return 22;
        mode[2]=mode[3]=1;
        std::ofstream("Aktuell.tmp")<<invitation();
    }else{
        string s;std::ifstream(job=="Alt"?"Vorher.tmp":"Aktuell.tmp")>>s;
        if(!parseInvite(s))return 23;
        if(job=="Identitaet")expectedPin[2]=expectedPin[2]=='A'?'B':'A';
        if(job=="Manuell")expectedPin.clear();
        if(!join())return 24;
    }
    std::ofstream trace;
    if(serving||job=="Messung"){
        trace.open(serving?"Host.csv":"Gast.csv");
        trace<<"voice,n,clock,ticks_per_second,queue,lost,work_us\n";
    }
    bool compared=false,had=false,blocked=false;
    int count=0;Uint64 beginTime=SDL_GetTicks(),last=0;
    voice::Frame sample{};for(int n=0;n<voice::samples;n++)sample[n]=Sint16(3300*sin(2*tau*n/80));
    auto soundFrame=voice::encode(sample);
    while(SDL_GetTicks()-beginTime<40000){
        auto start=now();online::poll();
        if(serving){
            if(std::filesystem::exists("Ende.tmp"))return count==240?0:25;
            if(people())had=true;
            if(scene==Lobby&&people()&&std::filesystem::exists("Messen.tmp")){
                opt={};cpuShow=false;begin();frame=0;
                for(auto& peer:peers)if(peer.id==1&&!peer.write(makeView()))return 36;
            }
            if(had&&!people()){had=false;out<<"Gast getrennt, Lobby offen\n";}
            for(auto& peer:peers)if(peer.id==1&&peer.keys.guard!=(count%2!=0)&&count<240){
                auto arrival=now();
                if(count>=120)peer.write(soundFrame+char(0));
                frame=count+1;p[1].guarding=peer.keys.guard;
                State old=scene;scene=Round;
                if(!peer.write(makeView()))return 26;
                scene=old;
                trace<<(count>=120)<<','<<count<<','<<arrival<<','<<hz.QuadPart<<','<<peer.peakQueue<<','<<peer.audioLost<<','<<(now()-start)*1000000/hz.QuadPart<<'\n';
                count++;
            }
        }else{
            if(state==Off){
                out<<message<<"\n";
                if(job=="Alt"||job=="Identitaet")return message.find("Hostidentität")!=string::npos?0:27;
                if(job=="Voll")return message.find("freie Plätze")!=string::npos?0:28;
                return 29;
            }
            if(!comparePin.empty()&&!verified){
                if(job!="Manuell")return 30;
                string inv;std::ifstream("Aktuell.tmp")>>inv;
                if(comparePin!=inv.substr(inv.size()-64))return 31;
                compared=true;verified=true;
            }
            if(state==Guest){
                if(job=="Manuell"){if(!compared)return 32;out<<"Manueller Vergleich vor Beitritt OK\n";return 0;}
                if(job=="Platz"){
                    if(!last){last=1;std::ofstream("Besetzt.tmp")<<"1";}
                    if(std::filesystem::exists("Weiter.tmp"))return 0;
                }else if(job=="Messung"){
                    auto ms=SDL_GetTicks();
                    if(blocked&&frame==count+1&&p[1].guarding==(count%2==0)){
                        auto response=now();trace<<(count>=120)<<','<<count<<','<<response<<','<<hz.QuadPart<<','<<server.peakQueue<<','<<server.audioLost<<','<<(response-start)*1000000/hz.QuadPart<<'\n';
                        count++;blocked=false;
                        if(count==240){out<<"240 Antworten TLS 1.3 "<<transport::protection(server.tls)<<"\n";return 0;}
                    }
                    if(scene==Round&&!blocked&&ms-last>=20){
                        Keys k{};k.guard=count%2==0;
                        if(count>=120)sendAudio(soundFrame);
                        auto sendTime=now();
                        if(!server.write(string("K")+char(pack(k))))return 33;
                        trace<<(count>=120)<<','<<count<<','<<sendTime<<','<<hz.QuadPart<<','<<server.peakQueue<<','<<server.audioLost<<",0\n";
                        last=ms;blocked=true;
                    }
                }else return 34;
            }
        }
        SDL_Delay(1);
    }
    return 35;
}
