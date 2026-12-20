#include "core.inc"
#include "netzbild.hpp"
#include "gross.hpp"
#include "netzrollback.hpp"

int main(){
    static_assert(castSize==100&&RuleCount==100&&arenaCount==100&&std::size(events)==600&&std::size(difficultyName)==20);
    using namespace online;
    for(int q:gross::variants)for(int late=1;late<=12;late++){
        int heroes[8]{};bool humans[8]{};std::fill_n(humans,8,true);humans[1]=false;
        auto scenario=[&](bool onTime){
            rng.seed(6237);gross::begin(heroes,humans,q,6,3,30);
            for(int t=1;t<96+late;t++){
                Keys keys[8]{};keys[2].jump=onTime&&t==96;
                gross::rememberTick(keys);
            }
            Writer result;gross::write(result);return result.data;
        };
        auto expected=scenario(true);
        if(scenario(false)==expected){std::cout<<"Fehlende Testwirkung bei "<<q<<" T="<<late<<std::endl;return 8;}
        Keys action{};action.jump=true;
        if(gross::rewindAction(2,87,action)||gross::rewindAction(1,96,action)||!gross::rewindAction(2,96,action)||gross::rewindAction(2,96,action))return 9;
        Writer corrected;gross::write(corrected);
        if(corrected.data!=expected){
            std::cout<<"Fehler nach Rollback Q="<<q<<" T="<<late<<std::endl;
            for(size_t n=0;n<expected.size();n++)if(expected[n]!=corrected.data[n])std::cout<<n<<" erwartet "<<int((unsigned char)expected[n])<<" ist "<<int((unsigned char)corrected.data[n])<<std::endl;
            return 10;
        }
        gross::human(2,false);gross::human(2,true);
        if(gross::rewindAction(2,95+late,action))return 11;
        gross::stop();
    }
    std::cout<<"96 Rollbacks bei 1 bis 12 Ticks Verspaetung bitgleich. Alte, doppelte und KI-Eingaben zurueckgewiesen."<<std::endl;
    for(int q:{Classic,Clocked,Teams})for(int late=1;late<=rollback::window;late++)for(int style=0;style<3;style++){
        Keys action{};action.jump=style==0;action.move=style==1;action.guard=style==2;
        auto scenario=[&](bool onTime){
            scene=Lobby;desk::nextRound=0;cpuShow=false;opt={};opt.rule=q;opt.stage=99;
            for(int i=0;i<4;i++){mode[i]=i?remote:3;slot[i]=96+i;}
            rng.seed(6237);begin();frame=0;
            for(int j=1;j<10+late;j++){
                Keys keys[4]{};
                if(onTime&&j>=10&&(style||j==10))keys[1]=action;
                rollback::step(keys);
            }
            return makeView();
        };
        auto expected=scenario(true);
        if(scenario(false)==expected){std::cout<<"Fehlende Testwirkung bei "<<q<<" T="<<late<<" Stil "<<style<<std::endl;return 12;}
        int round=desk::sheet.id;
        if(rollback::change(1,0,round,action)||rollback::change(1,10,round+1,action)||
           rollback::change(0,10,round,action)||!rollback::change(1,10,round,action)||
           rollback::change(1,10,round,action)||makeView()!=expected){
            std::cout<<"Fehler Vierer bei "<<q<<" T="<<late<<" Stil "<<style<<" frame="<<frame<<" valid="<<rollback::valid<<std::endl;return 13;
        }
    }
    std::cout<<"108 Vierer-Rollbacks bitgleich in Klassik, Zeit und Teams. Sprung, Richtungswechsel, Schild."<<std::endl;
    unsigned covered=0,largest=0,active=0,teams=0;
    for(int q:gross::variants)for(int a=0;a<arenaCount;a++){
        bool humans[8]{};int heroes[8]{};for(int i=0;i<8;i++)heroes[i]=(a+q+i)%castSize;
        gross::begin(heroes,humans,q,a,3,30);
        Keys keys[8]{};
        for(int j=0;j<1900&&!gross::winnerMask();j++){
            gross::tick(keys);
            if(j%15==0||gross::winnerMask()){
                Writer w;gross::write(w);Reader in{w.data};
                if(!gross::read(in)||gross::state.clock!=j+1||gross::state.stage!=a||gross::state.kind!=q){std::cout<<"Fehler acht "<<q<<" Arena "<<a<<" Frame "<<j<<std::endl;return 3;}
                if(j==0){
                    w.data.pop_back();Reader shortPacket{w.data};
                    if(gross::read(shortPacket))return 4;
                }
                ++active;
            }
        }
        if(!gross::winnerMask())return 5;
        if(q==DeveloperWar&&(gross::state.seats[0].k!=devId||gross::sideMask(1)!=254||gross::sideMask(0)!=1))return 6;
        teams+=gross::sided();
        gross::stop();
    }
    std::cout<<active<<" Bilder mit acht Plaetzen, 8 Varianten in 100 Arenen, "<<teams<<" Teams, Enden und Teilpakete geprueft."<<std::endl;
    for(int q=0;q<RuleCount;q++){
        int id=q%RuleCount;
        cpuShow=true;opt={};opt.rule=id;opt.stage=q%arenaCount;opt.difficulty=q%20;opt.modern=true;
        for(int i=0;i<4;i++){mode[i]=3;slot[i]=(q+i)%castSize;}
        rng.seed(123456+q);begin();Keys k[4]{};
        std::vector<string> packets;
        for(int j=0;j<1800&&scene==Round;j++){
            tick(k);
            if(j%6==0||scene!=Round){
                packets.push_back(makeView(2));
                largest=std::max(largest,unsigned(packets.back().size()));
            }
        }
        for(const auto& packet:packets){
            if(packet.size()>16384||!receiveView(packet)){
                std::cout<<"Fehler Modus "<<id<<" Rolle "<<q<<" Nach Tick "<<frame<<" Pakete "<<covered<<" Laenge "<<packet.size()<<std::endl;
                return 1;
            }
            ++covered;
        }
    }
    cpuShow=false;opt={};opt.rule=SpyCouncil;opt.modern=true;
    for(int i=0;i<4;i++){mode[i]=i?remote:1;slot[i]=i;}
    begin();run.shift.hidden=1;
    auto spy=makeView(1),worker=makeView(2),auditor=makeView(31);
    if(!receiveView(spy)||run.shift.hidden!=1||!receiveView(worker)||run.shift.hidden!=4||
       !receiveView(auditor)||run.shift.hidden!=4)return 14;
    std::cout<<"Geheimrolle nur auf zugewiesenem Platz sichtbar."<<std::endl;
    cpuShow=true;opt={};opt.rule=Classic;opt.modern=true;begin();
    for(int i=0;i<600;i++){
        ev=i;evTime=100;auto packet=makeView();ev=-1;
        if(!receiveView(packet)||ev!=i)return 2;
        if(i==599){
            ev=600;auto bad=makeView();ev=-1;
            if(receiveView(bad))return 7;
        }
    }
    std::cout<<covered<<" native Netzwerkbilder fuer alle "<<RuleCount<<" Modi, "<<castSize<<" Figuren, "<<arenaCount<<" Arenen und 20 KI-Stufen, groesstes Paket "<<largest<<" Bytes. Alle 600 IDs geprueft.\n";
}
