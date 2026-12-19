#pragma once
// Local PCM files are independent of room invitations, chat streams and replays.
namespace online {
int clipIndex=0,confirmClip=-1;
const string clipLabels[]={"Matchstart","Erster K. o.","Verlängerung","Sieg"};
SDL_AudioStream* customSpeaker=nullptr;
vector<voice::Frame> radioClip;
size_t radioFrame=0;
Uint64 radioNext=0;
void clearClip(){
    if(customSpeaker)SDL_DestroyAudioStream(customSpeaker);
    customSpeaker=nullptr;radioClip.clear();radioFrame=0;
}
std::filesystem::path clipFile(int id,bool muted=false){
    return saveFile.parent_path()/("Durchsage-"+to_string(id+1)+(muted?".stumm":".wav"));
}
bool clipExists(int id,bool muted=false){
    std::error_code ec;
    return !saveFile.empty()&&std::filesystem::is_regular_file(clipFile(id,muted),ec);
}
string waveHeader(int n){
    Writer w;w.data="RIFF";w.number(n+36);w.data+="WAVEfmt ";w.number(16);w.word(1);w.word(1);
    w.number(voice::rate);w.number(voice::rate*2);w.word(2);w.word(16);w.data+="data";w.number(n);
    return w.data;
}
bool saveClip(int id,const vector<voice::Frame>& frames){
    if(id<0||id>=4||frames.empty()||frames.size()>300||saveFile.empty())return false;
    auto file=clipFile(id),tmp=file;tmp+=".tmp";
    std::ofstream out(tmp,std::ios::binary);
    out<<waveHeader(int(frames.size())*voice::bytes);
    for(auto& pcm:frames)out.write((const char*)pcm.data(),voice::bytes);
    out.close();
    return bool(out)&&MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}
vector<voice::Frame> loadClip(int id){
    if(id<0||id>=4||!clipExists(id))return {};
    std::ifstream in(clipFile(id),std::ios::binary|std::ios::ate);
    auto n=in.tellg()-std::streamoff(44);
    if(n<=0||n>300*voice::bytes||int(n)%voice::bytes)return {};
    in.seekg(0);string header(44,0);
    if(!in.read(header.data(),44)||header!=waveHeader(int(n)))return {};
    vector<voice::Frame> pcm(size_t(int(n)/voice::bytes));
    for(auto& frame:pcm)if(!in.read((char*)frame.data(),voice::bytes))return {};
    return pcm;
}
bool playAnnouncement(int id){
    if(id<0||id>=4||settings::visible||clipExists(id,true)||!viewOptions.value[8])return false;
    auto pcm=loadClip(id);if(pcm.empty())return false;
    auto device=settings::output.resolve(settings::headset);if(!device)return false;
    if(customSpeaker)SDL_DestroyAudioStream(customSpeaker);
    customSpeaker=SDL_OpenAudioDeviceStream(device,&voice::format,nullptr,nullptr);
    if(!customSpeaker||!SDL_SetAudioStreamGain(customSpeaker,viewOptions.value[8]*.1f))return false;
    for(auto& sample:pcm)if(!SDL_PutAudioStreamData(customSpeaker,sample.data(),voice::bytes))return false;
    return SDL_FlushAudioStream(customSpeaker)&&SDL_ResumeAudioStreamDevice(customSpeaker);
}
}
