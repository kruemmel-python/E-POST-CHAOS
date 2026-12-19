#pragma once
// Local speech activity, 20 ms per frame at 16 kHz. Only the transmit gate
// and its short lead-in buffer are shared with the audio capture path.
namespace voice {
struct SpeechGate {
    int tail=0,hits=0,level=0;
    float background=32;
    std::array<Frame,6> lead{};
    int first=0,count=0;
    bool talking()const{return tail>0;}
    bool detects(const Frame& input,int sensitivity){
        // Remove DC and low rumble, then look for a repeating vocal pitch.
        float x[samples/2],low=input[0],energy=0,peak=0;
        int crossings=0;
        for(int i=0;i<samples/2;i++){
            float v=(input[i*2]+input[i*2+1])*.5f;
            low+=.093f*(v-low);x[i]=v-low;
            energy+=x[i]*x[i];peak=max(peak,abs(x[i]));
            if(i&&(x[i]>0)!=(x[i-1]>0))++crossings;
        }
        float rms=std::sqrt(energy/(samples/2));
        level=clamp(int(4*std::log2(1+rms/35)),0,24);
        constexpr float floor[]={465,190,75},ratio[]={3.4f,2.4f,1.8f};
        float threshold=max(floor[sensitivity],background*ratio[sensitivity]);
        // A steady single tone fits a second-order oscillator almost exactly.
        float shape=0,center=0,similarity=0;
        for(int i=38;i<samples/2;i++){
            float v=x[i]+x[i-6],mid=x[i-3];
            shape+=v*v;center+=mid*mid;similarity+=v*mid;
        }
        bool tonal=similarity*similarity>.9995f*shape*center;
        bool voiced=false;
        if(!tonal&&rms>threshold&&crossings>=3&&crossings<63&&peak<rms*6.8f){
            for(int lag=18;lag<=100;++lag){
                float aa=0,bb=0,ab=0;
                for(int i=lag;i<samples/2;i++){
                    float a=x[i],b=x[i-lag];aa+=a*a;bb+=b*b;ab+=a*b;
                }
                if(ab>0&&ab*ab>.22f*aa*bb){voiced=true;break;}
            }
        }
        // Unvoiced consonants can prolong an utterance, but never start it.
        if(!voiced&&!talking())background+=.045f*(min(rms,750.f)-background);
        return voiced||(talking()&&!tonal&&rms>threshold&&crossings>=6&&crossings<65&&peak<rms*5);
    }
    template<class Send>void process(const Frame& pcm,int sensitivity,Send send){
        bool active=detects(pcm,sensitivity);
        if(talking()){
            send(pcm);tail=active?18:tail-1;return;
        }
        if(count==int(lead.size())){first=(first+1)%lead.size();--count;}
        lead[(first+count)%lead.size()]=pcm;++count;
        hits=active?hits+1:0;
        if(hits<2)return;
        tail=18;hits=0;
        while(count){send(lead[first]);first=(first+1)%lead.size();--count;}
    }
};
SpeechGate gate;
bool automatic=false;
int sensitivity=1;
}
