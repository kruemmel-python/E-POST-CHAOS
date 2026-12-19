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
        if(which>=0)for(int j=0;j<samples;j++)input[j]=sample16(input[j]-ratio*history[which][j]);
    }
} reference;
struct Processor {
    float bias=0,gain=1,gateGain=1,phase=0;
    std::array<float,640> grain{};
    int pos=0;
    void clean(Frame& pcm,const Mixer& fx,bool live){
        if(fx.echo&&live)reference.remove(pcm);
        if(fx.denoise){
            float target=clamp((rms(pcm)-max(25,fx.noise)*.95f)/max(38.f,fx.noise*1.2f),.05f,1.f);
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
            }else if(fx.effect==2){
                // Two cross-faded moving read heads preserve the frame duration.
                grain[pos]=sample;
                auto tap=[&](float f){
                    float offset=f*320;
                    int i=(pos+640-int(offset))%640;
                    return grain[i]+(grain[(i+639)%640]-grain[i])*(offset-int(offset));
                };
                float blend=.5f-.5f*std::cos(phase*tau);
                sample=blend*tap(phase)+(1-blend)*tap(phase<.5f?phase+.5f:phase-.5f);
                phase-=.48f/320;if(phase<0)phase+=1;
                pos=(pos+1)%640;
            }
            q=sample16(sample);
        }
        return pcm;
    }
} processor;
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
