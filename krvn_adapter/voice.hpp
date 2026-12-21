#pragma once
// Application datagram: uint64 sequence + uint32 sender milliseconds (big endian),
// the existing V frame encrypted with AES-256-GCM and a 16-byte tag.
// Only release a frame after TLS session binding and authentication.
struct KrvnVoiceChannel {
    uint64_t tx=0,played=0,seen=0;
    bool enabled=false,tcp=false;
    static inline uint64_t lateDrops=0,delaySamples=0,delayTotal=0,peakDelay=0;
    bool late(Uint64 now,uint64_t stamp){
        int64_t diff=int32_t(uint32_t(now)-uint32_t(stamp));
        offset=std::min(offset,diff);
        uint64_t age=uint64_t(diff-offset);
        delaySamples++;delayTotal+=age;peakDelay=std::max(peakDelay,age);
        if(age>140){++lateDrops;++dropped;return true;}
        return false;
    }
    int64_t offset=INT64_MAX;
    struct Slot {uint64_t seq;Uint64 due;string body;};
    std::deque<Slot> queue;
    static constexpr int head=12,overhead=head+16;
    static inline uint64_t sent=0,received=0,dropped=0;
    static void put(unsigned char* b,uint64_t val,int n){
        for(int i=n-1;i>=0;--i){b[i]=static_cast<unsigned char>(val);val>>=8;}
    }
    static uint64_t get(unsigned char* b,int n){
        uint64_t v=0;for(int i=0;i<n;++i)v=v*256+b[i];return v;
    }
    bool sendFrame(uint32_t peer,void* tls,const string& body){
        if(tx==UINT64_MAX||body.size()>960)return false;
        unsigned char packet[1024]{};
        put(packet,++tx,8);put(packet+8,SDL_GetTicks(),4);
        std::memcpy(packet+head,body.data(),body.size());
        if(!transport::voicePacket(tls,1,packet,int(body.size())))return false;
        auto n=int(body.size())+overhead;
        if(internet::net.send(peer,packet,n)!=n){++dropped;return false;}
        ++sent;return true;
    }
    template<class Receive>bool pump(uint32_t peer,void* tls,bool serving,Receive receive){
        if(!enabled||tcp)return true;
        auto now=SDL_GetTicks();
        for(int i=0;i<12;i++){
            unsigned char packet[1024];
            int n=internet::net.receive(peer,packet,sizeof packet);
            if(n<=0)break;
            if(n!=overhead+voice::samples+(serving?1:2)||!transport::voicePacket(tls,0,packet,n-overhead)||packet[head]!='V'){++dropped;continue;}
            auto seq=get(packet,8);
            if(seq<=played||std::any_of(queue.begin(),queue.end(),[&](const Slot& s){return s.seq==seq;})){++dropped;continue;}
            if(late(now,get(packet+8,4)))continue;
            if(queue.size()==8){played=queue.front().seq;queue.pop_front();++dropped;}
            auto at=std::find_if(queue.begin(),queue.end(),[&](const Slot& s){return s.seq>seq;});
            queue.insert(at,Slot{seq,now+35,string(reinterpret_cast<char*>(packet+head),n-overhead)});
        }
        while(!queue.empty()&&queue.front().due<=now){
            auto frame=std::move(queue.front());queue.pop_front();played=frame.seq;
            if(now-frame.due>100){++lateDrops;++dropped;continue;}
            if(!receive(frame.body))return false;
            ++received;
        }
        return true;
    }
};
