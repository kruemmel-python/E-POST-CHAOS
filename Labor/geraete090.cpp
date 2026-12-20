#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
#include <iostream>
int main(){
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER,"dummy",SDL_HINT_OVERRIDE);
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");
    if(!SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_GAMEPAD))return 2;
    if(!SDL_CreateWindowAndRenderer("E-POST Labor",640,360,SDL_WINDOW_HIDDEN|SDL_WINDOW_RESIZABLE,&win,&r))return 3;
    SDL_SetRenderLogicalPresentation(r,1280,720,SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    int errors=0;
    std::ofstream out("Geraete.log");
    auto verify=[&](bool ok,string name){out<<(ok?"OK ":"FEHLER ")<<name<<std::endl;if(!ok)++errors;};
    auto shot=[&](string name){
        render();auto surface=SDL_RenderReadPixels(r,nullptr);
        verify(surface&&SDL_SavePNG(surface,(name+".png").c_str()),name);
        SDL_DestroySurface(surface);SDL_RenderPresent(r);
    };
    SDL_VirtualJoystickDesc desc{};SDL_INIT_INTERFACE(&desc);
    desc.type=SDL_JOYSTICK_TYPE_GAMEPAD;desc.naxes=SDL_GAMEPAD_AXIS_COUNT;desc.nbuttons=SDL_GAMEPAD_BUTTON_COUNT;
    SDL_JoystickID ids[4]{};
    for(int j=0;j<4;j++){
        mode[j]=j+4;ids[j]=SDL_AttachVirtualJoystick(&desc);padChange(ids[j],true);
        if(!pads[j])return 4;
    }
    for(int j=0;j<4;j++){
        auto stick=SDL_GetGamepadJoystick(pads[j]);
        SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_WEST,true);SDL_UpdateGamepads();
        for(int i=0;i<4;i++)verify(readControls(4+i).hit==(i==j),"Pad "+to_string(j)+" isoliert von Platz "+to_string(i));
        SDL_SetJoystickVirtualButton(stick,SDL_GAMEPAD_BUTTON_WEST,false);SDL_UpdateGamepads();
    }
    std::swap(bindings::current[16],bindings::current[17]);
    command(SDLK_F9);verify(course::step==0&&mode[0]==4,"Kurs am Pad");
    padChange(ids[0],false);SDL_DetachVirtualJoystick(ids[0]);verify(scene==Pause,"Getrennt im Kurs");
    command(SDLK_Q);command(SDLK_F9);verify(scene==Lobby&&course::step<0,"Fehlendes Pad abgewiesen");
    ids[0]=SDL_AttachVirtualJoystick(&desc);padChange(ids[0],true);
    if(!pads[0])return 5;
    std::swap(mode[0],mode[2]);opt={};opt.stage=5;startMatch();frame=7;
    verify(scene==Round&&p[2].mode==4&&p[0].mode==6,"Platztausch und Wiederbeitritt");
    p[2].hp=0;padChange(ids[0],false);SDL_DetachVirtualJoystick(ids[0]);
    verify(scene==Round,"Trennung eines Zuschauers ohne Pause");
    ids[0]=SDL_AttachVirtualJoystick(&desc);padChange(ids[0],true);
    if(!pads[0])return 6;
    SDL_SetJoystickVirtualButton(SDL_GetGamepadJoystick(pads[0]),SDL_GAMEPAD_BUTTON_WEST,true);SDL_UpdateGamepads();
    Keys keys[4]{};
    for(int j=0;j<4;j++)keys[j]=readControls(mode[j]);
    online::advance(keys,{});
    verify(council::panel.who==2&&council::panel.kind==2,"Neubelegtes Spezial am Zuschauerplatz");
    for(int stageId=0;stageId<7;stageId++){
        for(int i=0;i<4;i++){slot[i]=10;mode[i]=i+4;}
        opt.stage=stageId;begin();frame=81;
        for(int i=0;i<4;i++){
            p[i].x=545+62*i;p[i].y=535;p[i].ground=0;p[i].super=100;keys[i]={0,false,false,true};
        }
        tick(keys);std::fill_n(keys,4,Keys{});
        shot("Warnung"+to_string(stageId));
        bool seen=false;
        for(int n=0;n<65;n++){
            tick(keys);
            if(!seen&&shake){shot("Kontakt"+to_string(stageId));seen=true;}
        }
        verify(seen,"Trefferbild Arena "+to_string(stageId));
        shot("Danach"+to_string(stageId));
    }
    saveFile="NurLabor.txt";
    book={};book.station=6;plans[2].name="Frühschicht";
    for(int i=0;i<11;i++)book.wear[i]=book.earned[i]=7;
    saveBook();book={};plans={};readBook();
    verify(!corrupt&&book.station==6&&plans[2].name=="Frühschicht"&&book.wear[10]==7,"Volle Akte mit Umlaut und Station");
    string line,data;
    {std::ifstream in(saveFile);while(std::getline(in,line)&&!line.starts_with("KURS "))data+=line+"\n";}
    // V2 used nine fields. The two high bitsets first appeared in V8.
    auto start=data.find('\n')+1,end=data.find('\n',start);
    std::istringstream record(data.substr(start,end-start));
    std::array<unsigned long long,11> fields{};
    for(auto& v:fields)record>>v;
    verify(bool(record)&&fields[9]==0&&fields[10]==0,"V9-Zusatzfelder im Testprofil");
    data.replace(0,12,"EPOST_BOOK_2");
    std::ofstream(saveFile)<<data<<"END\n";readBook();
    verify(corrupt,"Falsche V2-Kennung mit V9-Feldern abgelehnt");
    std::ostringstream v2;
    for(int j=0;j<9;j++)v2<<(j?" ":"")<<fields[j];
    data.replace(start,end-start,v2.str());
    std::ofstream(saveFile)<<data<<"END\n";readBook();
    verify(!corrupt&&plans[2].name=="Frühschicht"&&!book.earned[10],"V2 migriert");
    std::ofstream(saveFile)<<"EPOST_BOOK_99\n";readBook();saveBook();
    {std::ifstream in(saveFile);in>>line;verify(corrupt&&line=="EPOST_BOOK_99","Unbekannt bleibt erhalten");}
    std::ofstream(saveFile)<<string(16385,'x');readBook();saveBook();
    verify(corrupt&&std::filesystem::file_size(saveFile)==16385,"Größe begrenzt");
    settings::file="Effektprofil.txt";viewOptions.value[6]=3;viewOptions.value[8]=0;viewOptions.value[0]=0;
    settings::saveProfile();viewOptions={};settings::loadProfile();
    verify(viewOptions.value[6]==3&&!viewOptions.value[8]&&!viewOptions.value[0],"Effektprofil geladen");
    scene=Round;radio::reset();radio::add("Post",3,100);updateCaptions();
    verify(radio::caption=="Post","Untertitel ohne Stimme");
    scene=Pause;radio::add("Neu",3,120);updateCaptions();verify(radio::caption=="Post","Pause blockiert");
    scene=Replay;updateCaptions();verify(radio::caption.empty(),"Replay leert Text");
    for(int j=0;j<4;j++){padChange(ids[j],false);SDL_DetachVirtualJoystick(ids[j]);}
    clearText();SDL_DestroyRenderer(r);SDL_DestroyWindow(win);SDL_Quit();
    return errors?7:0;
}
