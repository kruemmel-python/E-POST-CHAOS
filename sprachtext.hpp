#pragma once
#include <future>
#include <sapi.h>
// Local, opt-in transcription. Only audio already routed to this listener reaches
// the recognizer. An in-memory PCM stream keeps it away from the default mic.
namespace voice::subtitles {
template<class T> struct Ref {
    T* ptr=nullptr;
    ~Ref(){if(ptr)ptr->Release();}
    T* operator->()const{return ptr;}
    bool create(REFCLSID cls){
        return SUCCEEDED(CoCreateInstance(cls,nullptr,CLSCTX_INPROC_SERVER,__uuidof(T),(void**)&ptr));
    }
};
struct Text {bool engine=false;string words;};
constexpr const wchar_t* phrases[]={L"Post bereit",L"Post warten",L"Post lauter",L"Post leiser",L"Post stumm",L"Post Untertitel"};
Text transcribe(const vector<Frame>& audio,bool controls=false){
    if(FAILED(CoInitializeEx(nullptr,COINIT_MULTITHREADED)))return {};
    struct Exit {~Exit(){CoUninitialize();}} exit;
    Ref<IStream> raw;Ref<ISpStream> stream;Ref<ISpRecognizer> engine;
    Ref<ISpRecoContext> context;Ref<ISpRecoGrammar> grammar;
    GUID wave{};WAVEFORMATEX fmt{WAVE_FORMAT_PCM,1,rate,2*rate,2,16,0};
    Frame zeros{};
    if(FAILED(CLSIDFromString(L"{C31ADBAE-527F-4ff5-A230-F62BB61FF70C}",&wave))||
       FAILED(CreateStreamOnHGlobal(nullptr,TRUE,&raw.ptr))||
       FAILED(raw->Write(audio.data(),ULONG(audio.size()*bytes),nullptr)))return {};
    for(int j=0;j<20;j++)if(FAILED(raw->Write(zeros.data(),bytes,nullptr)))return {};
    if(FAILED(raw->Seek({},STREAM_SEEK_SET,nullptr))||!stream.create(__uuidof(SpStream))||
       FAILED(stream->SetBaseStream(raw.ptr,wave,&fmt))||!engine.create(__uuidof(SpInprocRecognizer))||
       FAILED(engine->SetInput(stream.ptr,TRUE))||FAILED(engine->CreateRecoContext(&context.ptr)))return {};
    ULONGLONG interest=SPFEI(SPEI_RECOGNITION)|SPFEI(SPEI_END_SR_STREAM);
    if(FAILED(context->SetNotifyWin32Event())||FAILED(context->SetInterest(interest,interest))||
       FAILED(context->CreateGrammar(1,&grammar.ptr)))return {};
    if(controls){
        SPSTATEHANDLE root=nullptr;
        if(FAILED(grammar->GetRule(L"Post",1,SPRAF_TopLevel|SPRAF_Dynamic,TRUE,&root)))return {};
        for(auto text:phrases)
            if(FAILED(grammar->AddWordTransition(root,nullptr,text,L" ",SPWT_LEXICAL,1.f,nullptr)))return {};
        if(FAILED(grammar->Commit(0))||FAILED(grammar->SetRuleState(L"Post",nullptr,SPRS_ACTIVE)))return {};
    }else if(FAILED(grammar->LoadDictation(nullptr,SPLO_STATIC))||FAILED(grammar->SetDictationState(SPRS_ACTIVE)))return {};
    Text result{true,{}};
    auto until=GetTickCount64()+6000;
    while(GetTickCount64()<until){
        if(context->WaitForNotifyEvent(120)!=S_OK)continue;
        SPEVENT event{};ULONG n=0;
        while(context->GetEvents(1,&event,&n)==S_OK&&n){
            if(event.eEventId==SPEI_RECOGNITION&&event.lParam){
                auto* phrase=reinterpret_cast<ISpRecoResult*>(event.lParam);
                LPWSTR line=nullptr;
                SPPHRASE* parsed=nullptr;
                bool trust=!controls||(SUCCEEDED(phrase->GetPhrase(&parsed))&&parsed&&parsed->Rule.Confidence>=0);
                if(parsed)CoTaskMemFree(parsed);
                if(trust&&SUCCEEDED(phrase->GetText(0,SP_GETWHOLEPHRASE,TRUE,&line,nullptr))&&line){
                    int len=WideCharToMultiByte(CP_UTF8,0,line,-1,nullptr,0,nullptr,nullptr);
                    if(len>1&&len<=2048){
                        string text(len,0);WideCharToMultiByte(CP_UTF8,0,line,-1,text.data(),len,nullptr,nullptr);
                        text.pop_back();if(!result.words.empty())result.words+=' ';result.words+=text;
                    }
                    CoTaskMemFree(line);
                }
            }
            if(event.elParamType==SPET_LPARAM_IS_OBJECT||event.elParamType==SPET_LPARAM_IS_TOKEN){
                if(event.lParam)reinterpret_cast<IUnknown*>(event.lParam)->Release();
            }else if(event.elParamType==SPET_LPARAM_IS_STRING||event.elParamType==SPET_LPARAM_IS_POINTER)
                CoTaskMemFree(reinterpret_cast<void*>(event.lParam));
            if(event.eEventId==SPEI_END_SR_STREAM)return result;
        }
    }
    return result;
}
struct Track {
    bool enabled=false,controls=false;
    int collecting=-1,busy=-1,who=-1;
    Uint64 last=0,until=0;
    string text;
    vector<Frame> pending;
    std::future<Text> worker;
    void forget(int id=-1){
        if(id<0||id==busy)busy=-1;
        if(id<0||id==collecting){collecting=-1;pending.clear();}
        if(id<0||id==who){who=-1;text.clear();until=0;}
    }
    void push(int id,const Frame& frame){
        if(!enabled||(collecting>=0&&id!=collecting)||pending.size()>=200)return;
        collecting=id;last=SDL_GetTicks();pending.push_back(frame);
    }
    void pump(){
        if(!enabled)return;
        auto now=SDL_GetTicks();
        if(worker.valid()&&worker.wait_for(std::chrono::milliseconds(0))==std::future_status::ready){
            Text result;
            try{result=worker.get();}catch(...){}
            if(busy>=0&&!result.engine){
                text="Keine lokale Windows-Diktierfunktion verfügbar";who=-1;until=now+5000;
                enabled=false;pending.clear();collecting=-1;
            }else if(busy>=0&&!result.words.empty()){
                who=busy;text=std::move(result.words);until=now+4800;
            }
            busy=-1;
        }
        if(!worker.valid()&&collecting>=0&&(now-last>310||pending.size()>=200)){
            if(pending.size()>=8){
                busy=collecting;
                try{worker=std::async(std::launch::async,transcribe,std::move(pending),controls);}
                catch(...){busy=-1;enabled=false;text="Untertitel nicht verfügbar";who=-1;until=now+4000;}
            }
            pending.clear();collecting=-1;
        }
    }
} track,mic;
enum class Instruction {None,Ready,Wait,Louder,Quieter,Mute,Titles};
Instruction parse(string words){
    for(auto& c:words)if(c>='A'&&c<='Z')c=char(c+32);
    if(words=="post bereit")return Instruction::Ready;
    if(words=="post warten")return Instruction::Wait;
    if(words=="post lauter")return Instruction::Louder;
    if(words=="post leiser")return Instruction::Quieter;
    if(words=="post stumm")return Instruction::Mute;
    if(words=="post untertitel")return Instruction::Titles;
    return Instruction::None;
}
}
