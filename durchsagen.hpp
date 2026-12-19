#pragma once
#include <sapi.h>
// Local Windows synthesis. The simulation only queues one current line.
struct Speaker {
    ISpVoice* voice=nullptr;
    bool initialized=false,enabled=false,en=false;
    void open(){
        en=language::english;
        initialized=SUCCEEDED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED));
        CLSID cls{};
        if(FAILED(CLSIDFromProgID(L"SAPI.SpVoice",&cls)))return;
        if(FAILED(CoCreateInstance(cls,nullptr,CLSCTX_INPROC_SERVER,__uuidof(ISpVoice),(void**)&voice)))return;
        // Prefer a German desktop voice when installed.
        if(SUCCEEDED(CLSIDFromProgID(L"SAPI.SpObjectTokenCategory",&cls))){
            ISpObjectTokenCategory* cat=nullptr;
            if(SUCCEEDED(CoCreateInstance(cls,nullptr,CLSCTX_INPROC_SERVER,__uuidof(ISpObjectTokenCategory),(void**)&cat))){
                IEnumSpObjectTokens* list=nullptr;
                if(SUCCEEDED(cat->SetId(SPCAT_VOICES,FALSE))&&SUCCEEDED(cat->EnumTokens(language::english?L"Language=409":L"Language=407",nullptr,&list))){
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
        if(en!=language::english){
            if(voice){voice->Release();voice=nullptr;}
            if(initialized)CoUninitialize();
            open();
        }
        static int story=0;
        if(story!=storySerial){
            story=storySerial;
            if(voice&&speech&&!muted&&!online::voiceActive()&&!storySpeech.empty()){
                wchar_t text[1024]{};voice->SetRate(1);voice->SetVolume(WORD(viewOptions.value[8]*10));
                if(MultiByteToWideChar(CP_UTF8,0,language::translate(storySpeech).c_str(),-1,text,1024))
                    voice->Speak(text,SPF_ASYNC|SPF_PURGEBEFORESPEAK|SPF_IS_NOT_XML,nullptr);
                enabled=false;return;
            }
        }
        bool live=(scene==Round||scene==Result)&&!settings::visible&&!online::voiceActive();
        bool on=live&&speech&&!muted;
        if(voice&&enabled&&!on)voice->Speak(nullptr,SPF_ASYNC|SPF_PURGEBEFORESPEAK,nullptr);
        enabled=on;
        if(scene==Lobby||scene==Replay)radio::clear();
        if(!live)return;
        if(frame>radio::until)radio::caption.clear();
        bool urgent=false;
        for(auto& q:radio::queue)urgent|=q.priority>=3&&q.end>=frame;
        if(!urgent&&!radio::caption.empty())return;
        if(voice&&on&&!urgent&&voice->WaitUntilDone(0)==S_FALSE)return;
        auto m=radio::take();
        if(voice&&on&&!m.text.empty()){
            wchar_t line[300]{};
            const int speed[]={broadcaster?4:1,-2,4,7};
            voice->SetRate(speed[atelier::voiceChoice()]+(winner>=0?p[winner].k:p[0].k)%5-2);
            voice->SetVolume(WORD(viewOptions.value[8]*10));
            if(MultiByteToWideChar(CP_UTF8,0,language::translate(m.text).c_str(),-1,line,300))
                voice->Speak(line,SPF_ASYNC|(urgent?SPF_PURGEBEFORESPEAK:0)|SPF_IS_NOT_XML,nullptr);
        }
        if(m.priority>=3)for(auto& q:radio::queue)if(q.priority<=m.priority)q.priority=0;
    }
    ~Speaker(){
        if(voice){voice->Speak(nullptr,SPF_ASYNC|SPF_PURGEBEFORESPEAK,nullptr);voice->Release();}
        if(initialized)CoUninitialize();
    }
};
