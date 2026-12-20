#pragma once
#include "audiogeraete.hpp"
// Headset audio is local to the current room. No audio enters a game snapshot.
namespace voice {
constexpr int rate=16000,samples=rate/50; // 20 ms, mono
using Frame=std::array<Sint16,samples>;
constexpr int bytes=samples*sizeof(Sint16);
constexpr SDL_AudioSpec format{SDL_AUDIO_S16,1,rate};
bool enabled=true,armed=false;
int volume=75;
SDL_AudioStream* microphone=nullptr;
uint64_t lastInput=0,errorUntil=0;
string failure;
}
#include "sprachtext.hpp"
#include "sprachaktivierung.hpp"
#include "sprachstudio.hpp"
namespace voice {
struct Channel {
    Ears ears;

    SDL_AudioStream* output=nullptr;
    uint64_t activeUntil=0,retry=0;
    bool silenced=false;
    int gain=100;
    float level()const{return volume*gain*.0001f;}
    void adjust(int d){gain=clamp(gain+d,0,100);if(output)SDL_SetAudioStreamGain(output,level());}
    void close(){
        ears={};
        if(output)SDL_DestroyAudioStream(output);
        output=nullptr;activeUntil=retry=0;
    }
    void mute();
    void reset(){close();silenced=false;gain=100;}
};
Channel players[online::endpointCount];
void Channel::mute(){
    silenced=!silenced;close();
    for(int id=0;id<online::endpointCount;id++)if(&players[id]==this)subtitles::track.forget(id);
}
bool sending(){return microphone&&(!automatic||gate.talking());}
void stop(){
    if(microphone)SDL_DestroyAudioStream(microphone);
    microphone=nullptr;armed=false;lastInput=0;gate={};processor={};reference={};
}
void changeMode(){
    stop();automatic=!automatic;errorUntil=0;
}
void reset(){
    automatic=false;subtitles::mic.forget();subtitles::mic.enabled=false;subtitles::track.forget();subtitles::track.enabled=false;
    stop();for(auto& channel:players)channel.reset();
    errorUntil=0;failure.clear();
}
void toggle(){
    enabled=!enabled;stop();subtitles::mic.forget();subtitles::track.forget();
    for(auto& channel:players)channel.close();
    errorUntil=0;
}
void cycleVolume(){
    volume=volume%100+25;
    for(auto& ch:players)if(ch.output)SDL_SetAudioStreamGain(ch.output,ch.level());
}
void error(string reason){
    failure=reason;errorUntil=SDL_GetTicks()+3500;
}
// G.711 mu-law companding. Frames can be dropped without a decoder reset.
unsigned char compressSample(int value){
    int signBit=value<0?128:0;
    int a=min(abs(value),32635)+132;
    int exponent=0;
    while(exponent<7&&a>=(256<<exponent))++exponent;
    return (unsigned char)(255^(signBit|(exponent<<4)|((a>>(exponent+3))&15)));
}
Sint16 expandSample(unsigned char u){
    int a=u^255;
    int v=(((a&15)*8+132)<<((a>>4)&7))-132;
    return Sint16(a&128?-v:v);
}
string encode(const Frame& pcm){
    string msg(1+samples,'V');
    for(int i=0;i<samples;++i)msg[1+i]=char(compressSample(pcm[i]));
    return msg;
}
void play(int id,const char* data,float pan=0,float attenuation=1,float height=0,float behind=0,bool hall=false){
    if(id<0||id>=online::endpointCount)return;
    auto& ch=players[id];
    auto now=SDL_GetTicks();
    if(settings::visible||!enabled||ch.silenced||now<ch.retry)return;
    auto fail=[&](){
        ch.close();ch.retry=now+3000;
        error("Audioausgabe prüfen");
    };
    if(!ch.output){
        auto device=settings::output.resolve(settings::headset);
        if(!device){fail();return;}
        ch.output=SDL_OpenAudioDeviceStream(device,&stereo,nullptr,nullptr);
        if(!ch.output||!SDL_SetAudioStreamGain(ch.output,ch.level())||!SDL_ResumeAudioStreamDevice(ch.output)){
            fail();return;
        }
    }
    // A small cushion at the start of speech absorbs normal packet jitter.
    int queued=SDL_GetAudioStreamQueued(ch.output);
    if(queued<0){fail();return;}
    if(queued>12*bytes)SDL_ClearAudioStream(ch.output);
    Frame pcm{};
    if(!queued&&now>=ch.activeUntil){std::array<Sint16,samples*2> silence{};SDL_PutAudioStreamData(ch.output,silence.data(),2*bytes);}
    for(int i=0;i<samples;++i)pcm[i]=expandSample((unsigned char)data[i]);
    if(mixer.echo)reference.append(pcm);
    if(ch.gain>0)subtitles::track.push(id,pcm);
    if(now>=ch.activeUntil)ch.ears={};
    auto buffer=mixer.spatial?ch.ears.render(pcm,pan,attenuation,height,behind,hall):panFrame(pcm,0,1);
    if(!SDL_PutAudioStreamData(ch.output,buffer.data(),2*bytes)){fail();return;}
    ch.activeUntil=now+240;
}
template<class Send>
void capture(bool room,bool focused,bool held,Send sendFrame){
    // After tabbing out, reconnecting or muting, require a fresh press.
    if(settings::visible||!room||!focused||!enabled){if(armed||microphone)stop();return;}
    if(!automatic){
        if(!held){if(microphone)stop();armed=true;return;}
        if(!armed)return;
    }
    auto now=SDL_GetTicks();
    if(!microphone){
        if(automatic&&now<errorUntil)return;
        auto device=settings::input.resolve(settings::mic);
        if(!device){stop();error("Mikrofon fehlt   /   Optionen");return;}
        microphone=SDL_OpenAudioDeviceStream(device,&format,nullptr,nullptr);
        if(!microphone||!SDL_ResumeAudioStreamDevice(microphone)){
            stop();error("Mikrofon prüfen");return;
        }
        errorUntil=0;lastInput=now;
    }
    int available=SDL_GetAudioStreamAvailable(microphone);
    if(available<0||now-lastInput>1800){
        stop();error("Kein Mikrofonsignal");return;
    }
    if(available>bytes*6){SDL_ClearAudioStream(microphone);gate={};lastInput=now;return;}
    Frame pcm{};
    for(int j=0;j<3&&available>=bytes;++j,available-=bytes){
        if(SDL_GetAudioStreamData(microphone,pcm.data(),bytes)!=bytes){
            stop();error("Mikrofon prüfen");return;
        }
        lastInput=now;
        if(automatic&&mixer.denoise&&!gate.talking())processor.ambient(pcm,mixer);
        processor.clean(pcm,mixer,true);
        auto send=[&](const Frame& f){
            // Only already transmitted local speech reaches the command recognizer.
            subtitles::mic.push(0,f);
            sendFrame(encode(processor.colour(f,mixer)));
        };
        if(automatic)gate.process(pcm,sensitivity,send);
        else send(pcm);
    }
}
}
