#define main original_entry_point
#include "KR_BUILD/kr_cpp.cpp"
#undef main
int main(){
    using namespace hub;
    namespace c=hub::campus;
    namespace b=c::board;
    int errors=0,passed=0;
    auto check=[&](bool ok,string name){if(!ok){++errors;std::cout<<"Fehler "<<name<<std::endl;}else ++passed;};
    auto root=std::filesystem::current_path();
    if(fs::exists(root/"Firma.txt")||fs::exists(b::location()))return 3;
    if(!SDL_Init(0))return 4;
    auto surface=SDL_CreateSurface(1280,720,SDL_PIXELFORMAT_ARGB8888);
    r=SDL_CreateSoftwareRenderer(surface);
    if(!r)return 5;
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    saveFile=root/"Stempelpass.txt";portal::enabled=true;
    auto& d=firm::data;
    {
        auto& e=c::economy::state;auto& land=c::build160::state;
        for(int strategy=0;strategy<=7;strategy++){
            d=firm::Ledger{};e={};land={};c::people::state={};
            d.budget=15313039;d.staff=20;d.minutes=329;d.stock=72;d.morale=73;
            e.strategy=strategy;
            int repairs=0;
            for(int i=0;i<12;i++){
                land.level[i]=i==0?7:i==1?5:4;
                land.wear[i]=100;repairs+=c::build160::repair(i);
            }
            check(c::build160::staffNeed()==26,"26 Stellen");
            c::resetDay();
            e.strategy=strategy;
            for(int i=0;i<12;i++){land.level[i]=i==0?7:i==1?5:4;land.wear[i]=100;}
            c::elapse();
            if(!strategy){
                check(d.staff==20&&land.wear[0]==100&&!e.spent,"Manuell bleibt manuell");
                continue;
            }
            check(d.staff==26&&c::build160::placed==26&&e.spent==6*350+repairs,"Einstellung und Wartungsbudget");
            for(int i=0;i<12;i++)check(!land.wear[i]&&!c::build160::teams[i].empty(),"Besetzung und Reparatur "+to_string(i));
            bool seen[100]{};
            for(int k:c::roster::shift){check(!seen[k],"Eindeutige Schicht");seen[k]=true;}
            int was=e.spent;
            c::roster::plan(true);c::roster::service();
            check(e.spent==was&&d.staff==26,"Keine Doppelzahlung");
            int k=c::roster::shift[0];c::people::state.staff[k].leave=2;c::roster::plan();
            check(!c::roster::roomCode[k]&&c::build160::placed==26,"Urlaubsvertretung");
            k=c::roster::shift[1];c::people::state.staff[k].dept=86;c::roster::plan();
            check(!c::roster::roomCode[k]&&c::people::state.staff[k].dept==86,"Manuelle Zuordnung");
            int arrived=0;
            for(int n=0;n<120;n++){
                c::elapse();
                for(int j=0;j<100;j++)if(c::roster::roomCode[j]&&c::world.crew[j].task==c::DutyWork&&c::employees[j].room+1==c::roster::roomCode[j])++arrived;
            }
            check(arrived>0,"Arbeitsweg im Campus");
        }
        d=firm::Ledger{};e={};land={};c::people::state={};
        d.staff=1;d.budget=1000000;e.strategy=7;e.limit=350;land.level[0]=4;
        b::action(14,0,1);
        check(d.staff==2&&e.spent==350&&c::build160::placed==2,"Ausbau und Tageslimit");
        e.limit=5000;e.approval=349;c::roster::plan(true);check(d.staff==2,"Einzelgrenze");
        e.approval=350;e.reserve=d.budget;c::roster::plan(true);check(d.staff==2,"Reserve");
        e.reserve=0;d.stock=8;d.minutes=1439;land.wear[0]=99;e.autoFix=0;c::elapse();
        std::cout<<"Mitternacht: Personal "<<d.staff<<" Ausgaben "<<e.spent<<" Kaffee "<<d.stock<<" Verschleiß "<<land.wear[0]<<std::endl;
        check(d.staff==3&&e.spent==350+93*3&&d.stock==100&&land.wear[0]==100,"Mitternacht, 350 Einstellung und 279 Kaffee, Wartung aus");
        e.autoFix=1;e.approval=1000;e.limit=e.spent+649;c::roster::service();
        check(land.wear[0]==100,"Wartung am Tageslimit blockiert");
        ++e.limit;c::roster::service();
        check(land.wear[0]==0&&e.spent==e.limit,"Wartung exakt am Tageslimit");
        for(int i=0;i<12;i++)land.level[i]=c::build160::lots[i].cap;
        e.limit=50000;c::roster::plan(true);
        check(d.staff==48&&c::build160::placed==48,"Vollausbau mit 48 Kräften");
        d.staff=100;c::roster::plan(true);
        check(d.staff==100&&c::build160::placed==48,"Keine automatische Entlassung");
        d=firm::Ledger{};e={};land={};c::people::state={};c::resetDay();
    }
    d.budget=2249197;d.output=1033081;d.morale=39;d.staff=100;d.minutes=176;d.elapsedDays=5;d.stock=0;d.weather=1;
    check(firm::store(),"Profil schreiben");
    c::resetDay();
    check(fs::exists(root/"Firma.txt.vor160"),"Migrationskopie");
    c::extraOpen(45);hub::key(SDLK_B);
    check(b::open,"Öffnen");
    auto shot=[&](string name){
        c::extraDraw();flush();SDL_RenderPresent(r);
        check(SDL_SavePNG(surface,("konzern"+name+".png").c_str()),"Bild "+name);
    };
    for(int i=0;i<20;i++){
        b::selectPage(i);
        for(int j=0;j<b::count(i);j++){
            b::row=j;
            check(!b::text(i,j).empty(),"Text "+to_string(i)+" / "+to_string(j));
            b::text(i,j,true);
        }
        b::row=0;
        if(i==15)for(int j=0;j<12;j++)b::action(14,j,1);
        shot(to_string(i));
        if(i==5){hub::key(SDLK_SPACE);check(b::mapView,"Karte");shot("Welt");}
    }
    b::selectPage(17);
    for(int i=0;i<10;i++){
        b::row=i;hub::key(SDLK_F6);check(c::games160::running,"KI gestartet");
        shot("spiel"+to_string(i));
        for(int frame=0;frame<2200&&!c::games160::g.done;frame++){t+=1.f/60;b::update();}
        check(c::games160::g.done,"KI Ende");
        hub::key(SDLK_ESCAPE);check(b::open&&!c::games160::running,"Zurück");
    }
    b::selectPage(16);b::row=9;hub::key(SDLK_RETURN);hub::key(SDLK_RETURN);
    std::ofstream("Auftrag160.txt")<<"1 0 1\n";b::update();
    check(fs::exists("Vorstand.txt")&&c::economy::own(0)&&b::progress.remote==1,"Mitverwaltung");
    if(SDL_getenv("EPOST_BOARD_HTTP")){
        for(int frame=0;frame<400&&b::progress.remote<4;frame++){t+=.1f;b::update();SDL_Delay(50);}
        check(b::progress.remote==4&&c::economy::state.debt==50000&&c::economy::state.fleet[2]==1&&c::people::state.staff[0].bonus==1,"HTTP-Beschlüsse");
    }
    auto before=c::economy::state.wear[2];auto credits=d.budget;
    if(c::economy::state.fleet[2]){
        c::discipline=11;c::finishSport(0);
        check(c::economy::state.wear[2]==before+4&&d.budget==credits+3500,"Dienstwagen");
    }
    c::control::Backup old;
    int a=c::people::state.staff[0].bonus;
    b::action(9,3,1);old.restore();
    check(c::people::state.staff[0].bonus==a,"Kontrollzentrum Rücknahme");
    check(b::persist()&&firm::store(),"Speicherung");
    auto saved=d.budget;
    c::economy::state={};firm::load();c::resetDay();
    check(c::economy::own(0)&&d.budget==saved&&!b::protectedFile,"Neuladen");
    check(archive::snapshot(root/"Stand"),"Archiv");
    check(fs::exists(root/"Stand"/"Konzern160.bin"),"Archiv enthält Erweiterung");
    for(int i=0;i<11;i++){
        b::action(16,i,1);b::action(16,i,1);
        check(b::progress.mode==i,"Szenario "+to_string(i));
    }
    for(int day=0;day<730;day++){
        for(int m=0;m<1440;m++)c::elapse();
        if(day%30==0){
            std::cout<<"Tag "<<day<<" Kasse "<<d.budget<<" Moral "<<d.morale<<" Sendungen "<<d.output<<std::endl;
            check(b::persist(),"Langlauf speichern "+to_string(day));
        }
        check(d.budget>=0&&d.morale>=0&&d.morale<=100&&d.stock>=0&&d.stock<=100,"Grenzen");
    }
    check(b::progress.votes!=0,"Urlaubsentscheid");
    check(firm::store()&&b::persist(),"Endstand");
    firm::load();check(!firm::bad,"Langzeitprofil");
    std::ofstream(b::location(),std::ios::trunc)<<"defekt";
    c::resetDay();check(b::protectedFile&&!b::persist(),"Defekt geschützt");
    std::cout<<passed<<" OK, "<<errors<<" Fehler"<<std::endl;
    return errors?1:0;
}
