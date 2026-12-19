#pragma once
#include <sapi.h>
// Local Windows synthesis. The simulation only queues one current line.
struct Speaker {
    ISpVoice* voice=nullptr;
    bool initialized=false,enabled=false;
    void open(){
        initialized=SUCCEEDED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
        CLSID cls{};
        if(FAILED(CLSIDFromProgID(L"SAPI.SpVoice",&cls)))return;
        if(FAILED(CoCreateInstance(cls,nullptr,CLSCTX_INPROC_SERVER,__uuidof(ISpVoice),(void**)&voice)))return;
        // Prefer a German desktop voice when installed.
        if(SUCCEEDED(CLSIDFromProgID(L"SAPI.SpObjectTokenCategory",&cls))){
            ISpObjectTokenCategory* cat=nullptr;
            if(SUCCEEDED(CoCreateInstance(cls,nullptr,CLSCTX_INPROC_SERVER,__uuidof(ISpObjectTokenCategory),(void**)&cat))){
                IEnumSpObjectTokens* list=nullptr;
                if(SUCCEEDED(cat->SetId(SPCAT_VOICES,FALSE))&&SUCCEEDED(cat->EnumTokens(L"Language=407",nullptr,&list))){
                    ISpObjectToken* token=nullptr;
                    if(list->Next(1,&token,nullptr)==S_OK&&token){voice->SetVoice(token);token->Release();}
                    list->Release();
                }
                cat->Release();
            }
        }
        voice->SetRate(2);voice->SetVolume(77);
    }
    void update(){
        bool on=!settings::visible&&speech&&!muted&&scene!=Replay;
        if(voice&&enabled&&!on)voice->Speak(nullptr,SPF_ASYNC|SPF_PURGEBEFORESPEAK,nullptr);
        enabled=on;
        if(voice&&on&&!announcement.empty()){
            wchar_t line[300]{};
            if(MultiByteToWideChar(CP_UTF8,0,announcement.c_str(),-1,line,300))
                voice->Speak(line,SPF_ASYNC|SPF_PURGEBEFORESPEAK|SPF_IS_NOT_XML,nullptr);
        }
        announcement.clear();
    }
    ~Speaker(){
        if(voice){voice->Speak(nullptr,SPF_ASYNC|SPF_PURGEBEFORESPEAK,nullptr);voice->Release();}
        if(initialized)CoUninitialize();
    }
};
