#pragma once
namespace campus {
int channel=0,searchTab=0,revision=0;
bool background=false;
float worldAccumulator=0,bulletinAt=0;
std::array<string,10> history{};
int bulletins=0;
int fav[3]{-1,-1,-1};
string query;
const char* weatherNames[]={"Heiter","Regen","Schnee","Gewitter"};
const char* weekNames[]={"Montag","Dienstag","Mittwoch","Donnerstag","Freitag","Samstag","Sonntag"};
const char* topics[]={"Schichtschau","Die Kaffeekrise","Rita meldet","Die Werkstatt","Die Firmenliga","Der Wetterdienst","Das Labor","Die Personalakte","Montagsbilanz","Die Kantine"};
const char* traits[]={"Verständnis","Angriffslust","Hilfsbereitschaft","Treue","Humor","Ehrgeiz","Bequemlichkeit","Gelassenheit","Kaffeedurst","Nachtragend","Neugier","Teamgeist"};
const char* projects[]={"TATARUS","AURELIS","MYCELIA","KR Compiler IDE","Robotik","Multicore"};
const char* projectsInfo[]={"Duelle in einer digitalen Parallelwelt","Ein Wettlauf durch Lichtschranken","Halte die wachsende Zone","Weiche der endlosen Rundmail aus","Überstehe den Maschinenaufstand","Gegen die eigenen Doppelgänger"};
constexpr int destinations[]={25,31,32,33,34,35};
constexpr int labs[]={30,53,43,24,52,51};
constexpr int rulesLab[]={Classic,Targets,Canteen,MailAll,Uprising,Twins};
constexpr int managerCost[]={350,0,0,0,1500,800,1250,250,450,700};
const char* investments[]={"Personal","Stundenlohn","Pausen","Kaffeepreis","Produktionslinien","Kantine","Forschung","Kaffee auffüllen","Wartung","Betriebsausflug"};
const char* significance[]={"Mehr Personal sortiert mehr Post.","Höhere Löhne stärken die Moral.","Pausen senken Belastung und Ausstoß.","Klaus wird die Entscheidung bewerten.","Jede Linie schafft Platz für fünf Kollegen.","Gutes Essen bringt die Stimmung zurück.","Forschung erhöht die Ausbeute jeder Linie.","25 Portionen für die nächste Schicht.","Alle Störungen behoben, Torsten kann nach Hause.","Ein Tag frei für die ganze Abteilung."};
string two(int n){return (n<10?"0":"")+to_string(n);}
string timeText(){return string(weekNames[data.elapsedDays%7])+"   "+two(data.minutes/60)+":"+two(data.minutes%60);}
void report(string s){
    history[bulletins++%10]=timeText()+"   /   "+s;
    bulletinAt=t+4;
}
float trace[castSize][80]{};
int traceCount=0;
std::uint64_t lastSample=0;
int seasonId(){return data.elapsedDays/7%4;}
const char* seasonTitle[]={"Frühling","Sommer","Herbst","Winter"};
struct MoraleReport{
    int target=-1,exhausted=0,resting=0,stock=0,price=0,salary=0,breaks=0,faults=0;
} moraleReport;
namespace board {void load();void close();}
namespace roster {void plan(bool);}
void resetDay(){
    board::load();stadt::reset();
    moraleReport={};
    world={};dance=holiday=beard=zeroG=false;
    loadDiary();leben::observed=record;
    actorId=card.pic;traceCount=0;lastSample=0;focus=-1;destination=-1;
    dirty=false;clock=minute=worldAccumulator=0;speed=1;bulletins=0;bulletinAt=0;
    for(int k=0;k<castSize;k++){
        employees[k]={float(170+k*103%895),float(326+k*71%215),data.workplaceId[k]?data.workplaceId[k]-1:job(k),data.workplaceId[k]?data.need[k]:k%48};
        for(int v=0;v<12;v++)if(!data.temperament[k][v])data.temperament[k][v]=15+scramble(k*19+v+483)%81;
    }
    roster::plan(false);
    for(int k=0;k<castSize;k++)planShift(k);
    data.temperament[0][8]=100;data.temperament[5][9]=95;
    for(int& v:fav)v=-1;
    std::ifstream in(saveFile.parent_path()/"Favoriten.txt");
    for(int& v:fav)if(!(in>>v)||v<0||v>=100)v=-1;
}
// Conditions define a sustainable level, not a permanent loss every half hour.
// Use the active shift only. A depleted pantry should hurt, but not lock out recovery.
#include "wirtschaft160.hpp"
#include "personal160.hpp"
#include "bau160.hpp"
#include "dienstplan160.hpp"
#include "spiele160.hpp"
#include "vorstand160.hpp"
namespace setting::exercise {void render(int,int,float,float,float,float,float);}
#include "firma170.hpp"
int moraleTarget(int exhausted,int resting){
    const auto& d=data;
    int conditions=65+4*(d.kitchen-1)+5*(d.breaks-2)+2*(d.salary-15)
                   -3*(d.coffeePrice-1)-(d.stock?0:22);
    int strain=(18*exhausted-10*resting)/max(1,d.staff);
    return clamp(conditions+economy::moraleBonus()-strain-2*min(5,d.faults),0,100);
}
void operations(){
    auto& d=data;
    if(!d.minutes){d.elapsedDays++;d.cash=min(999999,d.cash+d.salary*8);report("Zahltag!");}
    if(d.minutes%180==0){
        constexpr int forecast[4][8]={{0,1,1,0,0,1,3,0},{0,0,0,3,0,1,0,0},{0,1,1,3,1,0,1,3},{2,2,1,0,2,0,2,2}};
        d.weather=forecast[seasonId()][scramble(d.elapsedDays*13+d.minutes/180)%8];
    }
    if(d.minutes%5==0){
        int a=scramble(1440u*d.elapsedDays+d.minutes+129)%castSize;
        for(int offset=1;offset<castSize;offset++){
            int b=(a+offset)%castSize;
            if(employees[a].room!=employees[b].room)continue;
            auto& m=leben::view.values[a];auto* q=d.temperament[a];
            int affinity=q[11]/8+q[10]/12+q[2]+q[4]/4+q[3]/5-q[1]/3-q[9]/6+int(35*m.initiative-18*m.caution);
            if(m.memory==0)affinity+=int((m.forecast-.5)*36);
            affinity-=q[8]/(d.stock?16:4);
            if(stadt::enabled())affinity+=stadt::relation(a,b);
            bool helps=int(scramble(a*83+b*1029+d.minutes+d.elapsedDays*983u)%100)<affinity;
            if(helps){d.friends[a]=b+1;d.friends[b]=a+1;if(d.enemies[a]==b+1)d.enemies[a]=0;if(d.enemies[b]==a+1)d.enemies[b]=0;}
            else{d.enemies[b]=a+1;if(d.friends[b]==a+1)d.friends[b]=0;}
            leben::signal(b,helps?epclife::Help:epclife::Dispute,a,employees[b].room);
            people::encounter(a,b,helps);stadt::meet(a,b,helps);
            report(roles[a].name+(helps?" hilft ":" streitet mit ")+roles[b].name+"   /   "+names[employees[b].room]);
            break;
        }
    }
    if(d.minutes%30==0){
        economy::beginPeriod();
        roster::plan(true);
        int workforce=0,exhausted=0,resting=0;
        for(int j=0;j<d.staff;j++){
            int k=roster::shift[j];
            auto& mind=leben::view.values[k];
            auto q=d.temperament[k];
            bool idle=economy::poached(k)||people::absent(k)||mind.distress>.72||mind.caution>q[7]*.01+.35||employees[k].need>80;
            exhausted+=idle;
            const auto& role=world.crew[k];
            if(employees[k].room==role.aim&&(role.task==DutyRest||role.task==DutyCare||role.task==DutyCoffee))++resting;
            if(!idle){
                ++d.shifts[k];
                workforce+=1+(q[0]+q[5]-q[6]>90);
            }
        }
        d.stock=max(0,d.stock-max(1,d.staff/10));
        moraleReport={moraleTarget(exhausted,resting),exhausted,resting,d.stock,d.coffeePrice,d.salary,d.breaks,d.faults};
        const int gap=moraleReport.target-d.morale;
        // Approach by a quarter of the gap, rounding away from zero even for the last point.
        d.morale+=clamp((gap+(gap>0?3:-3))/4,-6,6);
        int lines=max(0,d.machines-d.faults);
        int goods=min(lines*5,workforce)*(24-d.breaks)*(100+d.science*5)/100;
        if(!d.morale){goods=0;find(97);report("Streik! Prüfe Lohn, Pausen und Kaffeepreis.");}
        if(d.weather==3)goods=goods*3/4;
        goods=goods?economy::production(goods):0;
        if(stadt::enabled()&&stadt::zeitung::owns(9))goods+=goods/5;
        d.output=min(1000000000,d.output+goods);
        d.budget=clamp(d.budget+goods*3+d.coffeePrice*d.staff/5-d.staff*d.salary/2,0,1000000000);
        board::tick(goods);stadt::tick();
        if(scramble(d.elapsedDays*1451u+d.minutes)%20>=unsigned(14+d.breaks)){
            d.accidents++;d.faults=min(100,d.faults+1);report("Torsten sucht die Anleitung für Maschine "+to_string(d.faults));
        }else report(to_string(goods)+" Briefe in der letzten halben Stunde.");
    }
    bool unlocked[]={d.staff>20,d.staff==100,d.salary>=25,!d.coffeePrice,d.machines>=10,d.kitchen>=5,d.science>=5,d.budget>=50000,d.output>=10000,d.output>=1000000,d.breaks>=5,d.budget>=100000,d.weather==3,d.weather==2,d.minutes<60,d.minutes==360,d.friends[actorId]>0,d.enemies[actorId]>0,speed>1,d.accidents>0,d.experiments>0,d.experiments>=6,d.house>0,d.loans>0,d.cash>=1000};
    for(int i=0;i<25;i++)if(unlocked[i])find(i+72);
}
void manage(int i,int delta){
    auto& d=data;
    int* attr[]={&d.staff,&d.salary,&d.breaks,&d.coffeePrice,&d.machines,&d.kitchen,&d.science};
    const int maximum[]={100,40,6,9,20,10,10};
    const int minimum[]={1,8,0,0,1,1,0};
    if(i<7&&(*attr[i]+delta>maximum[i]||*attr[i]+delta<minimum[i])){note="Grenze erreicht";return;}
    int price=delta<0?0:managerCost[i];
    if(d.budget<price){note="Dafür fehlt das Budget.";return;}
    if(i>=7&&delta<0)return;
    d.budget-=price;
    if(i<7)*attr[i]+=delta;
    if(i==7)d.stock=min(100,d.stock+25);
    if(i==8){d.faults=0;++d.repairs;}
    if(i==9)d.morale=100;
    if(i==0)roster::plan();
    note=significance[i];report(string(investments[i])+" geändert");dirty=true;save();
}
void senses(float delta){
    const bool passive=background&&!firm::testing&&!firm::bad&&!board::protectedFile&&!online::inRoom()&&
        !panel&&scene==Round&&!testBench&&!customSession&&!gross::active()&&course::step<0;
    const bool running=passive||panel==44||panel==45||panel==48||panel==54||(panel==56&&leben::preview==2);
    if(!online::inRoom()&&running&&!(panel==45&&stadt::visible&&stadt::paused)&&!leben::freezeTrial){
        worldAccumulator+=min(.2f,delta)*(passive?1:speed);
        if(board::open)board::update();
        while(worldAccumulator>=1){elapse();worldAccumulator-=1;}
        if(dirty&&t>=board::saveAt){board::saveAt=t+15;save();}
    }
    if(!leben::service.joinable())return;
    leben::Senses inputs{};
    for(int k=0;k<castSize;k++){
        auto& e=employees[k];
        auto& s=inputs[k];
        const bool self=panel==36&&actorId==k;
        s.place=self?data.roomId:e.room;
        s.movement=self?(world.wasWalking?.85f:.11f):running||panel==36?e.moving:.03f;
        s.noise=s.place>=40?(.09f+.07f*(s.place%6)+data.weather*.09f):s.place==1?.85f:s.place==23?.65f:.15f;
        s.position=clamp((self?x:e.u)/1280.f,0.f,1.f);
        s.light=(data.minutes>=360&&data.minutes<1140?.88f:.43f)-data.weather*.055f;
        s.noise=clamp(s.noise+min(.19f,data.faults*.02f)+(s.place==data.roomId&&world.effect>0?.16f:0),0.f,1.f);
        s.impact=data.injury[k]?.26f:0.f;
        world.crew[k].contact=-1;
        if(panel==36||running){
            for(int offset=1;offset<castSize;++offset){
                int j=(k+offset)%castSize;
                if((j==actorId&&panel==36?data.roomId:employees[j].room)!=s.place)continue;
                float distance=abs((self?x:e.u)-employees[j].u)+abs((self?y:e.v)-employees[j].v);
                float proximity=clamp(1.f-distance/880,.05f,1.f);
                if(proximity>s.nearby){s.partner=j;s.nearby=proximity;}
            }
        }
        if(panel==36&&focus==k){s.nearby=1;s.partner=actorId;}
        else if(data.friends[k]&&employees[data.friends[k]-1].room==s.place){s.nearby=.65f;s.partner=data.friends[k]-1;}
        world.crew[k].contact=s.partner;
    }
    leben::feed(inputs);
    auto step=leben::view.values[0].steps;
    if(step<lastSample)traceCount=0;
    if(step&&step!=lastSample){
        for(int j=0;j<castSize;j++)trace[j][traceCount%80]=float(leben::view.values[j].pulse);
        traceCount++;lastSample=step;
    }
}
int& picked(){return searchTab==0?opt.rule:searchTab==1?slot[0]:opt.stage;}
string itemName(int k){return searchTab==0?rules[k]:searchTab==1?roles[k].name:stages[k];}
bool matches(int k){
    return finder::fold(itemName(k)+" "+language::translate(itemName(k))).find(finder::fold(query))!=string::npos||query==to_string(k+1);
}
void choose(int dir){
    for(int i=0;i<100;i++){selection=(selection+100+dir)%100;if(matches(selection))return;}
}
void searchText(string s,bool erase=false){
    if(erase){
        if(query.empty())return;
        size_t i=query.size()-1;
        while(i&&(query[i]&192)==128)--i;
        query.resize(i);
    }else if(query.size()+s.size()<=80)query+=s;
    if(!matches(selection))choose(1);
}
void extraOpen(int n){
    board::close();
    panel=n;selection=0;
    if(n==43||n==47)selection=card.pic;
    if(n==45){speed=10;stadt::visible=false;}
    if(n==48){channel=0;find(100);}
    if(n==49){searchTab=0;query.clear();selection=picked();finder::focus(true);}
}
void extraKey(SDL_Keycode k,int h,int v){
    if(panel==45&&!board::open&&k==SDLK_D){stadt::show();return;}
    if(board::open){board::key(k,h,v);return;}
    if((panel==44||panel==45||panel==48)&&k==SDLK_B){board::show();return;}
    if(panel==43||panel==45||panel==47){
        selection=(selection+castSize+h+8*v)%castSize;
        int a=selection;
        if(k==SDLK_TAB){panel=panel==43?47:43;return;}
        if(k==SDLK_S&&panel==43){if(leben::view.state<0||leben::view.state==3){note="TATARUS ist nicht schreibbereit";return;}save();leben::commit();note="Speicherung vorgemerkt";return;}
        if(panel==43&&(k==SDLK_G||k==SDLK_X||k==SDLK_C)){
            leben::signal(a,k==SDLK_G?epclife::Help:k==SDLK_C?epclife::Clarify:epclife::Dispute,devId,employees[a].room);return;
        }
        if(k==SDLK_RETURN){panel=36;start();room(employees[a].room);if(actorId==a)actorId=(a+1)%castSize;return;}
        if(k==SDLK_SPACE&&panel==45){panel=36;start();actorId=a;room(employees[a].room);}
    }
    if(panel==44){selection=(selection+10+v)%10;if(h||k==SDLK_RETURN)manage(selection,h?h:1);}
    if(panel==46){
        selection=(selection+6+h+3*v)%6;
        if(k==SDLK_RETURN||k==SDLK_F6){
            int id=selection;
            ++data.experiments;dirty=true;save();
            broadcast::duel(46,devId,79,k==SDLK_F6,labs[id],rulesLab[id]);
        }
        if(k==SDLK_TAB){int id=selection;panel=36;start();room(destinations[id]);}
    }
    if(panel==48){
        channel=(channel+h+v+10)%10;
        if(k==SDLK_RETURN){panel=40;selection=0;}
        if(k==SDLK_H&&studio::length()){panel=13;studio::supercut=true;studio::index=0;studio::playing=true;}
    }
    if(panel==44||panel==45||panel==48){
        if(k==SDLK_F6)speed=speed==1?10:speed==10?60:speed==60?100:1;
        if(k==SDLK_G){data.weather=(data.weather+1)%4;dirty=true;find(99);}
        if(k==SDLK_M){panel=44;selection=0;}
    }
    if(panel==49){
        if(k==SDLK_TAB||h){searchTab=(searchTab+3+(h?h:1))%3;selection=picked();query.clear();return;}
        if(v)choose(v);
        if(k==SDLK_DELETE){query.clear();return;}
        if(k==SDLK_F2){
            if(!matches(selection))return;
            fav[searchTab]=selection;finder::legacy(searchTab,selection);
            note="Favorit gespeichert";return;
        }
        if(k==SDLK_F3&&fav[searchTab]>=0){selection=fav[searchTab];query.clear();return;}
        if(k==SDLK_RETURN||k==SDLK_F6){
            if(!matches(selection))return;
            picked()=selection;query.clear();
            if(k==SDLK_F6){finder::focus(false);panel=0;startMatch(false,true);}
            else{searchTab=(searchTab+1)%3;selection=picked();}
        }
    }
}
void extraClick(float u,float v,int b){
    if(panel==45&&!board::open){
        if(stadt::visible){stadt::click(u,v,b);return;}
        if(u>923&&v>655){stadt::show();return;}
    }
    if(panel==49&&u>=86&&u<706&&v>=180&&v<556){
        int requested=int(v-180)/47;
        for(int i=0;i<100;i++){
            int j=(selection+i)%100;
            if(matches(j)&&!requested--){selection=j;extraKey(b==SDL_BUTTON_RIGHT?SDLK_F2:SDLK_RETURN,0,0);break;}
        }
        return;
    }
    if(board::open){board::click(u,v,b);return;}
    if((panel==44||panel==45||panel==48)&&v>657&&u<400){board::show();return;}
    if(panel==44&&v>=147&&v<557){selection=int((v-147)/41);manage(selection,b==SDL_BUTTON_RIGHT?-1:1);return;}
    if(panel==46&&u>=82&&u<1192&&v>=160&&v<500){selection=int(u-82)/370+int(v-160)/170*3;extraKey(SDLK_RETURN,0,0);return;}
    extraKey(SDLK_UNKNOWN,u<640?-1:1,0);
}
}
