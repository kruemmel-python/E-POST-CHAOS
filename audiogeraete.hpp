#pragma once
#include <iomanip>
namespace settings {
bool visible=false;
struct Endpoint {
    string name;
    int ordinal=0;
    bool operator==(const Endpoint&)const=default;
    string title()const{
        if(name.empty())return "Windows-Standard";
        return name+(ordinal?" ("+to_string(ordinal+1)+")":"");
    }
};
struct Device {
    Endpoint key;
    SDL_AudioDeviceID id;
};
struct DeviceList {
    bool recording;
    vector<Device> entries;
    explicit DeviceList(bool input):recording(input){defaults();}
    void defaults(){
        entries={{Endpoint{},recording?SDL_AUDIO_DEVICE_DEFAULT_RECORDING:SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK}};
    }
    void refresh(){
        defaults();
        int n=0;
        auto list=recording?SDL_GetAudioRecordingDevices(&n):SDL_GetAudioPlaybackDevices(&n);
        for(int i=0;list&&i<n;i++){
            const char* title=SDL_GetAudioDeviceName(list[i]);
            if(!title||!*title)continue;
            Endpoint key{title};
            for(auto& d:entries)if(d.key.name==key.name)++key.ordinal;
            entries.push_back({key,list[i]});
        }
        SDL_free(list);
    }
    int index(const Endpoint& k)const{
        for(int i=0;i<int(entries.size());i++)if(entries[i].key==k)return i;
        return -1;
    }
    SDL_AudioDeviceID resolve(const Endpoint& k)const{
        int i=index(k);
        return i<0?0:entries[i].id;
    }
};
DeviceList output(false),input(true);
Endpoint headset,mic;
void reopenGameAudio();
void saveProfile();
}
