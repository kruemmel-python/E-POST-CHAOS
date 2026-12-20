#pragma once
namespace campus {
int station=0,compareId=1,offset=0,seed=17,subject=0;
string draftLine;
std::atomic<int> trialState{0};
epclife::Trial outcomes;
std::jthread researcher;
void startTrial(){
    if(trialState==1||online::inRoom())return;
    auto base=SDL_GetBasePath();if(!base)return;
    auto path=leben::Path(reinterpret_cast<const char8_t*>(base))/"EPostTatarus.dll";
    trialState=1;
    researcher=std::jthread([path,number=seed,id=subject]{
        HMODULE h=LoadLibraryExW(path.c_str(),nullptr,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
        if(!h){trialState=-1;return;}
        auto experiment=leben::resolve<epclife::Experiment>(h,"epcExperiment");
        bool ok=experiment&&experiment(number,id,&outcomes)==0;
        FreeLibrary(h);trialState=ok?2:-1;
    });
}
void exportLab(){
    bool trial=panel==52;
    if(trial&&trialState!=2){note="Experiment zuerst abschließen";return;}
    std::ofstream f(saveFile.parent_path()/(trial?"Zeitlinien.csv":panel==51?"Lebenslauf.csv":"Neurozentrum.csv"));
    if(trial){
        f<<"seed,subject,arm,day,goods,help,conflict,points,changed,pulse,initiative\n";
        for(int arm:{0,1})for(int day=0;day<10;day++){
            auto& x=outcomes.days[arm][day];
            f<<seed<<","<<subject<<","<<arm<<","<<day+1<<","<<x.goods<<","<<x.allies<<","<<x.conflicts<<","<<x.points<<","<<x.affected<<","<<x.pulse<<","<<x.initiative<<"\n";
        }
    }else if(panel==51){
        f<<"person,day,minute,event,partner,place\n";
        for(int i=0;i<castSize;i++)for(auto m:diary[i])f<<i<<","<<m.day<<","<<m.time<<","<<m.kind<<","<<m.peer<<","<<m.place<<"\n";
    }else{
        f<<"person,step,pulse,respiration,oxygen,threat,safety,initiative,caution,memory,forecast,spikes,synapses\n";
        for(int i=0;i<castSize;i++){
            auto& x=leben::view.values[i];
            f<<i<<","<<x.steps<<","<<x.pulse<<","<<x.respiration<<","<<x.oxygen<<","<<x.threat<<","<<x.safety<<","<<x.initiative<<","<<x.caution<<","<<x.memory<<","<<x.forecast<<","<<x.spikes<<","<<x.synapses<<"\n";
        }
    }
    f.close();note=f?"CSV im Profil gespeichert":"Schreibfehler";
}
struct Club {int team[4]{0,1,5,devId},training[4]{},season=1,games=0,points=0,credits=20,champions=0;};
Club club;
bool sportBad=false;
int discipline=-1,candidate=8;
void loadClub(){
    club={};sportBad=false;std::ifstream f(saveFile.parent_path()/"Sport.txt");
    if(!f)return;
    Club tmp;string magic;
    if(!(f>>magic>>tmp.season>>tmp.games>>tmp.points>>tmp.credits>>tmp.champions)||magic!="SPORT_1"||tmp.season<1||tmp.season>1000000||unsigned(tmp.games)>11||unsigned(tmp.points)>36||unsigned(tmp.credits)>9999||unsigned(tmp.champions)>1000000){sportBad=true;return;}
    for(int i=0;i<4;i++)if(!(f>>tmp.team[i]>>tmp.training[i])||unsigned(tmp.team[i])>=castSize||unsigned(tmp.training[i])>5){sportBad=true;return;}
    club=tmp;
}
void saveClub(){
    if(sportBad||online::inRoom())return;
    auto file=saveFile.parent_path()/"Sport.txt",tmp=file;tmp+=".neu";
    std::ofstream f(tmp);f<<"SPORT_1 "<<club.season<<" "<<club.games<<" "<<club.points<<" "<<club.credits<<" "<<club.champions<<"\n";
    for(int i=0;i<4;i++)f<<club.team[i]<<" "<<club.training[i]<<"\n";
    f.close();if(!f||!MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))note="Sportakte nicht gespeichert";
}
string finishSport(int result){
    club.points+=result==0?3:result<0?1:0;club.credits=min(9999,club.credits+(result==0?6:3));
    string text=result==0?"Sieg • 3 Punkte":result<0?"Remis • 1 Punkt":"Auswärts verloren";
    if(++club.games==12){
        bool title=club.points>=24;club.champions+=title;
        text=(title?"Pokal gewonnen!   ":"Saison beendet   ")+to_string(club.points)+" / 36";
        ++club.season;club.games=club.points=0;
    }
    if(discipline==11&&!firm::testing&&!online::inRoom()&&!board::protectedFile){
        auto& e=economy::state;
        for(int i:{2,3,4})if(e.fleet[i]&&e.wear[i]<100){
            e.wear[i]=min(100,e.wear[i]+(result==0?4:12));
            if(result==0)economy::post(8,3500);
            text+=result==0?"   /   Werbung +3.500 €":"   /   Fahrzeugverschleiß +12";
            dirty=true;save();break;
        }
    }
    saveClub();return text;
}
const char* shows[]={"Geisterstunde","Guten Morgen","Frühschicht","Klaus kocht Kaffee","Produktion live","Kantinenfunk","Ralf erklärt","Feierabend!","Firmenliga","K. o. des Tages","Das große Turnier","Nachtschicht"};
constexpr int times[]={0,360,420,540,600,720,780,900,1020,1140,1215,1320};
int currentShow(){int i=11;while(i&&times[i]>data.minutes)--i;return i;}
void futureOpen(int n){
    panel=n;selection=0;offset=0;draftLine.clear();
    if(n==50||n==51||n==55)selection=card.pic;
    if(n==50){leben::watched=selection;find(249);}
    if(n==53)loadClub();
    if(n==54)selection=currentShow();
}
void futureKey(SDL_Keycode k,int h,int v){
    if(online::inRoom())return;
    bool ok=k==SDLK_RETURN,bots=k==SDLK_F6;
    if(panel<=52&&k==SDLK_E){exportLab();return;}
    if(panel==50){
        selection=(selection+100+h)%100;leben::watched=selection;
        station=(station+10+v+(k==SDLK_TAB))%10;
        if(k==SDLK_C)compareId=selection;
        if(k==SDLK_V)leben::competitive=!leben::competitive;
        if(k==SDLK_G||k==SDLK_X)leben::signal(selection,k==SDLK_G?epclife::Help:epclife::Dispute,devId,employees[selection].room);
        if(selection==devId)find(247);
        if(ok){leben::watched=-1;panel=43;}
    }else if(panel==51){
        selection=(selection+100+h)%100;offset=h?0:clamp(offset+v*8,0,max(0,int(diary[selection].size())-1)/8*8);
        if(ok){panel=36;start();room(employees[selection].room);}
    }else if(panel==52&&trialState!=1){
        if(h||v){seed=(10000+seed+h)%10000;subject=(subject+100+v)%100;trialState=0;}
        if(ok||bots){startTrial();find(248);}
    }else if(panel==53){
        if(sportBad){note="Sportakte beschädigt • Original geschützt";return;}
        selection=(selection+4+v)%4;discipline=(discipline+14+h)%13-1;
        if(k==SDLK_TAB)candidate=(candidate+1)%100;
        if(k==SDLK_G&&club.credits>=2&&club.training[selection]<5){club.credits-=2;++club.training[selection];saveClub();}
        if(k==SDLK_T&&club.credits>=5&&std::find(club.team,club.team+4,candidate)==club.team+4){
            club.credits-=5;club.team[selection]=candidate;club.training[selection]=0;saveClub();
        }
        if(ok||bots){
            int id=club.team[selection],other=(id+1+(club.games*17+club.season)%99)%100;
            modi::sportPick=discipline;
            broadcast::duel(53,id,other,bots,89,DeskGames);
            p[0].super+=club.training[selection]*8;p[0].inv+=club.training[selection]*4;
        }
    }else if(panel==54){
        selection=(selection+12+v)%12;
        if(h)speed=h>0?(speed==1?10:speed==10?60:speed==60?100:1):(speed==1?100:speed==100?60:speed==60?10:1);
        if(k==SDLK_TAB)selection=currentShow();
        if(ok||bots){
            int show=bots?currentShow():selection;
            if(show==8||show==10){panel=29;broadcast::start(bots);return;}
            int programs[]={96,80,92,81,84,85,97,95,89,99,98,94};
            int left=show==6?devId:show==3?0:data.scorer;
            broadcast::duel(54,left,(left+show+1)%100,true,80+show,programs[show]);
        }
    }else if(panel==55){
        if(h){selection=(selection+100+h)%100;draftLine.clear();}
        auto& plan=cityPlan[selection];
        if(v)plan.target=(100+plan.target+v)%100;
        if(k==SDLK_TAB)plan.hour=plan.hour==22?6:plan.hour<6?6:plan.hour+1;
        if(k==SDLK_DELETE){plan={};draftLine.clear();}
        if(k==SDLK_BACKSPACE&&!draftLine.empty())draftLine.pop_back();
        if(draftLine.size()<60){
            if(k>=SDLK_A&&k<=SDLK_Z)draftLine+=char('A'+k-SDLK_A);
            if(k>=SDLK_0&&k<=SDLK_9)draftLine+=char('0'+k-SDLK_0);
            if(k==SDLK_SPACE)draftLine+=" ";
        }
        if(ok){if(!draftLine.empty())plan.message=draftLine;draftLine.clear();writing=true;saveDiary();if(!writing)note="Stadtplan gespeichert";}
        if(v||k==SDLK_TAB||k==SDLK_DELETE)writing=true;
    }
}
void futureClick(float u,float v,int b){
    if(panel==50&&u<350&&v>=125&&v<565){station=int(v-125)/44;return;}
    if(panel==54&&v>=126&&v<534){selection=int(v-126)/34;return;}
    if(v>548)futureKey(b==SDL_BUTTON_RIGHT?SDLK_F6:SDLK_RETURN,0,0);
    else futureKey(SDLK_UNKNOWN,u<640?-1:1,0);
}
void futureDraw(){
    constexpr C mint=0x5ef2c1,navy=0x19314d,blue=0x253e59;
    auto txt=[](string s,int x,int y,int size=20,C color=milk,int width=1080){label(s,x,y,size,color,1,0,width);};
    stripe(1045,30,180,51,red);txt("ESC   Zurück",1135,55);
    txt(portal::entries[7][panel-50],389,60,37,gold,650);
    txt(timeText(),879,53,18);txt(note,640,684,18,mint,1170);
    auto help=[&](string s){txt(s,640,621,18,gold,1170);};
    if(panel==50){
        const char* stations[]={"Neuronennetz","Synapsen","Kreislauf","Atmung","Stoffwechsel","NERVUS","Soziale Signale","Gedächtnis","Handlungsimpulse","Vergleich"};
        for(int i=0;i<10;i++){int y=125+i*44;stripe(69,y,270,40,i==station?gold:navy);txt(stations[i],204,y+20,19,i==station?ink:milk);}
        auto& m=leben::view.values[selection];auto& n=leben::view.net;
        txt(roles[selection].name+"   /   "+to_string(m.steps)+" Schritte"+(leben::competitive?"   •   pausiert":""),783,137,24,mint);
        if(leben::view.state<0)txt("Noch keine Messdaten",780,340);
        else if(station<=1){
            if(n.id==selection&&n.nodes){
                auto px=[&](int i){return 778+int((i%2?316:191)*cos(6.283185*i/n.nodes));};
                auto py=[&](int i){return 340+int((i%2?166:93)*sin(6.283185*i/n.nodes));};
                for(int i=0;i<n.links;i++){
                    int a=n.pre[i],b=n.post[i];line(px(a),py(a),px(b),py(b),1,station==0?blue:n.weight[i]>0?0x296f79:0x9b495e);
                }
                for(int i=0;i<n.nodes;i++)oval(px(i),py(i),5,5,n.rate[i]>1?gold:n.voltage[i]>-55?red:mint);
                txt(to_string(n.nodes)+" Neuronen   /   "+to_string(n.links)+" aktive Verbindungen im Ausschnitt   /   "+to_string(m.synapses)+" insgesamt",778,551,17,pale,835);
            }else txt("Messung wird geladen",780,340);
        }else{
            int y=218;
            auto meter=[&](string name,double v,double maximum=1.){
                txt(name,566,y,20,milk,310);box(746,y-6,295,12,blue);
                box(746,y-6,float(295*clamp(v/maximum,0.,1.)),12,mint);txt(unit(v),1120,y,20,gold);y+=67;
            };
            switch(station){
                case 2:meter("Puls",m.pulse,160);meter("Druck",m.pressure,170);meter("Fluss",m.flow,10);break;
                case 3:meter("Atemfrequenz",m.respiration,40);meter("Sauerstoff",m.oxygen);break;
                case 4:meter("Energie",m.energy);meter("Glukose",m.glucose,10);meter("Filtration",m.filtration,150);meter("Stoffwechsel",m.metabolism,150);break;
                case 5:meter("Sympathikus",m.sympathetic);meter("Reflex",m.reflex);meter("Belastung",m.distress);break;
                case 6:meter("Sicherheit",m.safety);meter("Bedrohung",m.threat);meter("Begegnungen",m.interactions,100);break;
                case 7:meter("Beobachtungen",m.samples,50);meter("Archivierte Episoden",m.episodes,100);meter("Prognose",m.forecast);meter("Neuheit",m.novelty);break;
                case 8:meter("Vorsicht",m.caution);meter("Initiative",m.initiative);break;
                case 9:{auto& other=leben::view.values[compareId];meter("Puls",m.pulse,160);meter(roles[compareId].name,other.pulse,160);meter("Initiative",m.initiative);meter(roles[compareId].name,other.initiative);break;}
            }
        }
        help("← → Person   /   ↑ ↓ Station   /   C Vergleich merken   /   G + X Soziales   /   V Pause   /   E CSV   /   Enter Monitor");
    }else if(panel==51){
        const char* actions[]={"","Hilfe","Streit","Klärung","Erfolg","Niederlage","Treffer","Rettung","Lob","Gespräch","Stadtaktion"};
        auto& list=diary[selection];txt(roles[selection].name+"   /   "+to_string(list.size())+" von 64 Einträgen",640,132,27,mint);
        if(list.empty())txt("Ein Gespräch auf dem Campus eröffnet die Chronik.",640,348);
        for(int i=0;i<8&&i+offset<int(list.size());i++){
            auto m=list[list.size()-1-i-offset];int y=189+i*49;box(91,y-21,1098,43,i%2?navy:blue);
            txt("Tag "+to_string(m.day+1)+"   "+two(m.time/60)+":"+two(m.time%60),226,y,17,pale);
            txt(actions[m.kind],462,y,20,gold);txt(m.peer>=0?roles[m.peer].name:"–",710,y,19,milk,249);
            txt(m.place>=100?stages[m.place-100]:names[m.place],1009,y,18,mint,312);
        }
        help("← → Person   /   ↑ ↓ Blättern   /   Enter Besuchen   /   E Alle Biografien als CSV");
    }else if(panel==52){
        txt("Eine Tasse mehr für "+roles[subject].name+"    /    Startwert "+to_string(seed),640,135,26,mint);
        if(trialState==2){
            txt("Tag              Briefe A / B                Hilfe A / B                 Punkte A / B                Puls B − A           Antriebswerte Δ",640,186,18,pale);
            for(int i=0;i<10;i++){
                auto a=outcomes.days[0][i],b=outcomes.days[1][i];int y=226+i*34;
                auto pair=[](int x,int y){return to_string(x)+" / "+to_string(y);};
                box(84,y-15,1112,31,i%2?blue:navy);txt(to_string(i+1),127,y,16);
                txt(pair(a.goods,b.goods),300,y,18);txt(pair(a.allies,b.allies),505,y,18);txt(pair(a.points,b.points),704,y,18);
                char delta[48];
                double change=b.pulse-a.pulse;
                std::snprintf(delta,sizeof delta,"%+.5f",abs(change)<.000005?0.:change);
                txt(delta,902,y,17);box(1018,y-7,b.affected*1.14f,14,mint);txt(to_string(b.affected),1156,y,16,gold);
            }
        }else{
            txt(trialState<0?"Experiment fehlgeschlagen":trialState==1?"Beide Firmen simulieren zehn Schichten …":"Zwei neue Firmen mit je 100 TATARUS-Organismen",640,286,29);
            txt("Nur Firma B spendiert am ersten Tag einen Extra-Kaffee.",640,350,21,gold);
            txt("Ein Messschritt pro Person und Schicht. Die Originalprofile bleiben unberührt.",640,391,18,pale);
        }
        help("← → Startwert   /   ↑ ↓ Person   /   Enter Vergleich starten   /   E CSV");
    }else if(panel==53){
        txt("Saison "+to_string(club.season)+"    /    "+to_string(club.games)+" von 12    /    "+to_string(club.points)+" Punkte    /    "+to_string(club.champions)+" Pokale",640,147,25,mint);
        for(int i=0;i<4;i++){
            int y=207+i*56;stripe(117,y,655,49,i==selection?gold:navy);
            txt(roles[club.team[i]].name+"   •   Training "+to_string(club.training[i])+" / 5",444,y+24,22,i==selection?ink:milk);
        }
        actor(candidate,986,366,1.58f,-1,1,0,0);txt(roles[candidate].name,986,399,19);
        txt(to_string(club.credits)+" Credits   /   Pokal ab 24 Punkten",640,482,20,pale);
        txt(discipline<0?"Zehnkampf":modi::sportNames[discipline],640,538,29,gold);
        help("↑ ↓ Kader   /   ← → Sport   /   Tab Kandidat   /   T Wechsel (5)   /   G Training (2)   /   Enter Spiel   /   F6 KI");
    }else if(panel==54){
        for(int i=0;i<12;i++){
            int y=126+i*34;stripe(80,y,590,31,i==selection?gold:navy);
            txt(two(times[i]/60)+":"+two(times[i]%60)+"    "+shows[i]+(i==currentShow()?"    • LIVE":""),375,y+16,18,i==selection?ink:milk);
        }
        txt("JETZT    /    "+to_string(speed)+"×",947,171,20,gold);txt(shows[currentShow()],947,219,28,mint,465);
        actor(currentShow()==6?devId:currentShow()==3?0:data.scorer,940,407,1.76f,-1,1,1,0);
        txt(bulletins?history[(bulletins-1)%10]:"Die Schicht beginnt",945,491,18,milk,470);
        help("↑ ↓ Programm   /   Tab Jetzt   /   ← → Tempo   /   Enter Sendung spielen   /   F6 Live");
    }else if(panel==55){
        auto& plan=cityPlan[selection];
        txt(roles[selection].name,640,165,31,gold);
        txt((plan.hour<0?string("Kein Termin"):two(plan.hour)+":00")+"    /    "+names[plan.target],640,249,26,mint);
        txt(plan.message.empty()?speech(selection):plan.message,640,322,21,pale);
        box(113,381,1054,64,navy);txt(draftLine.empty()?"Neuen Dialog eintippen …":draftLine,640,413,23);
        txt("Der Termin gilt täglich für eine Stunde. Medizinische Pausen haben Vorrang.",640,509,18,pale);
        help("← → Person   /   ↑ ↓ Ziel   /   Tab Stunde   /   Enter Speichern   /   Entf Löschen");
    }
}
}
