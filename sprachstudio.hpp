#pragma once
namespace voice {
struct Mixer {
    bool denoise=true,echo=true,level=true,spatial=false,bubbles=true;
    int effect=0,noise=0;
} mixer;
constexpr SDL_AudioSpec stereo{SDL_AUDIO_S16,2,rate};
Sint16 sample16(float x){return Sint16(clamp(x,-32767.f,32767.f));}
float rms(const Frame& f){
    double e=0;
    for(float a:f)e+=a*a;
    return std::sqrt(e/samples);
}
struct Reference {
    std::array<Frame,32> history{};
    Uint64 last=0;
    int pos=0,used=0;
    void append(const Frame& pcm){
        last=SDL_GetTicks();history[pos]=pcm;pos=(pos+1)%history.size();
        used=min(int(history.size()),used+1);
    }
    void remove(Frame& input)const{
        if(!used||SDL_GetTicks()-last>460)return;
        // Project out recent speaker signals only if highly correlated. A separate
        // talker can still interrupt. The ring is RAM only and wiped on room exit.
        float a=0,best=.55f,ratio=0;
        int which=-1;
        for(int j=0;j<samples;j+=2)a+=float(input[j])*input[j];
        if(a<160000)return;
        for(int n=0;n<used;n++){
            auto& out=history[n];float b=0,c=0;
            for(int j=0;j<samples;j+=2){
                b+=float(out[j])*out[j];c+=float(out[j])*input[j];
            }
            if(b<100000||std::abs(c)>b*1.35f)continue;
            float score=c*c/(a*b);
            if(score>best){best=score;ratio=c/b;which=n;}
        }
        // The headset callback and recording clock are independent. Compare
        // unaligned 20 ms windows too. Screen with 32 samples, then verify all.
        if(used>1&&best<.992f){
            float shortPower=0;
            for(int j=0;j<samples;j+=10)shortPower+=float(input[j])*input[j];
            if(shortPower>32000){
                std::array<Sint16,2*samples> pair{};
                int offset=0;
                for(int n=1;n<min(used,13);n++){
                    int first=(pos+int(history.size())-1-n)%history.size();
                    std::copy_n(history[first].begin(),samples,pair.begin());
                    std::copy_n(history[(first+1)%history.size()].begin(),samples,pair.begin()+samples);
                    for(int lag=1;lag<samples;lag++){
                        float b=0,c=0;
                        for(int j=0;j<samples;j+=10){
                            float out=pair[lag+j];b+=out*out;c+=out*input[j];
                        }
                        if(b<18000||c*c<.48f*shortPower*b)continue;
                        b=c=0;
                        for(int j=0;j<samples;j+=2){
                            float out=pair[lag+j];b+=out*out;c+=out*input[j];
                        }
                        if(b>=100000&&std::abs(c)<=b*1.35f&&c*c>best*a*b){
                            which=first;offset=lag;best=c*c/(a*b);ratio=c/b;
                        }
                    }
                }
                if(offset){
                    for(int j=0;j<samples;j++){
                        int k=j+offset;
                        float out=history[(which+k/samples)%history.size()][k%samples];
                        input[j]=sample16(input[j]-ratio*out);
                    }
                    return;
                }
            }
        }
        if(which>=0)for(int j=0;j<samples;j++)input[j]=sample16(input[j]-ratio*history[which][j]);
    }
} reference;
struct Processor {
    float bias=0,gain=1,gateGain=1,phase=0,bed=0,radio=0;
    int observations=0;
    void ambient(const Frame& pcm,const Mixer& fx){
        float power=rms(pcm);
        // Freeze the estimate for speech onsets. Let a slowly changing noise
        // floor track a fan even after its level exceeds the original calibration.
        if(power>max({240.f,float(fx.noise*2),observations>=40?bed*1.4f:0.f}))return;
        if(!observations)bed=power;
        bed+=(power-bed)*(power<bed?.15f:.026f);
        observations=min(1000,observations+1);
    }
    std::array<float,640> grain{};
    int pos=0;
    void clean(Frame& pcm,const Mixer& fx,bool live){
        if(fx.echo&&live)reference.remove(pcm);
        if(fx.denoise){
            float baseline=observations>=40?max(bed,float(fx.noise)):float(fx.noise);
            float target=clamp((rms(pcm)-max(25.f,baseline)*.95f)/max(38.f,baseline*1.2f),.05f,1.f);
            for(auto& q:pcm){
                bias+=.022f*(q-bias);
                gateGain+=(target-gateGain)*(target>gateGain?.09f:.012f);
                q=sample16((q-bias)*gateGain);
            }
        }
    }
    Frame colour(Frame pcm,const Mixer& fx){
        float power=rms(pcm);
        if(fx.level&&power>max(120,fx.noise*2)){
            float aim=clamp(3100.f/power,.3f,3.8f);gain+=(aim-gain)*(aim<gain?.65f:.12f);
        }
        for(auto& q:pcm){
            float sample=q*(fx.level?gain:1.f);
            if(fx.effect==1){
                sample*=.24f+.88f*std::sin(phase*tau);
                phase+=63.f/rate;if(phase>=1)phase-=1;
            }else if(fx.effect==2||fx.effect==3){
                // Two cross-faded moving read heads preserve the frame duration.
                grain[pos]=sample;
                auto tap=[&](float f){
                    float offset=f*320;
                    int i=(pos+640-int(offset))%640;
                    return grain[i]+(grain[(i+639)%640]-grain[i])*(offset-int(offset));
                };
                float blend=.5f-.5f*std::cos(phase*tau);
                sample=blend*tap(phase)+(1-blend)*tap(phase<.5f?phase+.5f:phase-.5f);
                phase+=(fx.effect==2?-.48f:.28f)/320;
                if(phase<0)phase+=1;
                if(phase>=1)phase-=1;
                pos=(pos+1)%640;
            }else if(fx.effect==4){
                radio+=.64f*(sample-radio);
                sample=3200.f*std::tanh((sample-radio)*.005f);
                sample=std::round(sample/160)*160;
            }
            q=sample16(sample);
        }
        return pcm;
    }
} processor;
// Stereo pair with interaural time difference, head shadow and a height cue.
// Keep the delay line across consecutive packets from the same participant.
struct Ears {
    std::array<float,16> ring{};
    float shadow[2]{},previous=0;
    std::array<float,640> reflection{};
    int cursor=0,tap=0;
    std::array<Sint16,samples*2> render(const Frame& pcm,float pan,float gain,float height,float back,bool hall=false){
        std::array<Sint16,samples*2> output{};
        int lag=int(std::round(std::abs(pan)*10));
        for(int i=0;i<samples;i++){
            const float bounced=hall?.17f*reflection[tap]:0;
            reflection[tap]=hall?pcm[i]+bounced:0;
            tap=(tap+1)%int(reflection.size());
            ring[cursor]=pcm[i]+.22f*height*(pcm[i]-previous)+bounced;previous=pcm[i];
            for(int ear=0;ear<2;ear++){
                float shadowing=max(0.f,ear?-pan:pan);
                float source=ring[(cursor+16-(shadowing>0?lag:0))%16];
                float pass=clamp(1-.48f*shadowing-.34f*back,.15f,1.f);
                shadow[ear]+=pass*(source-shadow[ear]);
                output[2*i+ear]=sample16(gain*std::sqrt(1-shadowing)*shadow[ear]);
            }
            cursor=(cursor+1)%16;
        }
        return output;
    }
};
struct Calibration {
    std::array<float,100> noise{};
    int frames=0;
    bool push(const Frame& f,Mixer& target,int& sensitivity){
        noise[frames++]=rms(f);
        if(frames<int(noise.size()))return false;
        std::sort(noise.begin(),noise.end());
        target.noise=clamp(int(noise[65]),0,2000);
        sensitivity=target.noise<65?2:target.noise<240?1:0;
        frames=0;return true;
    }
};
std::array<Sint16,samples*2> panFrame(const Frame& pcm,float pan,float gain){
    std::array<Sint16,samples*2> output{};
    float a=gain*std::sqrt(1-max(0.f,pan)),b=gain*std::sqrt(1+min(0.f,pan));
    for(int j=0;j<samples;j++){
        output[j*2]=sample16(a*pcm[j]);output[j*2+1]=sample16(b*pcm[j]);
    }
    return output;
}
}
