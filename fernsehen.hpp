#pragma once
namespace campus {string finishSport(int);namespace stadt {string finishDuel(int,int,int);}}
namespace campus::stadt::zeitung {void match(int,int);}
namespace broadcast {
namespace marathon {
extern bool on;void trophy(int,float,float);bool key(SDL_Keycode);bool click(float,float);bool draw();void overlay();void advance();void host();bool selfTest();
}
using firm::data;
int a=0,b=1,pick=-1,returnTo=0,oldRole[4],oldMode[4],lastMatch=-1;
bool continuous=false,oldCPU=false,played=false,half=false,classic=false;
float at=0;
Options saved;
string report;
bool active(){return returnTo!=0;}
bool live(){return returnTo==29||returnTo==30;}
int regular(){return data.division==6?120:224;}
void fixture(){
    int n=data.match;
    if(n>=regular()){int j=n<regular()+4?n-regular():n<regular()+6?n-regular()-4:0;a=data.cups[j*2];b=data.cups[j*2+1];return;}
    int q=data.division,m=q-1,base=n%8*q,j=n/8,round=j/(q/2),pair=j%(q/2);
    a=data.order[base+(pair?(round+pair)%m:m)];
    b=data.order[base+(round+m-pair)%m];
}
int prediction(){return clamp(50+(data.points[a]-data.points[b])*3+int((data.wins[a]-data.wins[b])*0.2),12,88);}
void settle(int result,int diff){
    auto& d=data;int n=d.match;
    int win=result==0?a:result==1?b:diff>0?a:diff<0?b:min(a,b);
    bool tie=result<0&&n<regular();
    report=tie?"Punkteteilung":roles[win].name+(result<0?" gewinnt nach Feinwertung":" holt den Sieg");
    for(int& left:d.injury)if(left)--left;
    if(!tie){
        d.scorer=win;d.flop=a==win?b:a;
        d.headlines[d.roundsTV++%12]=win*castSize+d.flop;
        if(abs(diff)>10)d.injury[d.flop]=3;
    }
    if(pick>=0){++d.votes;d.tips+=!tie&&(pick==0?a:b)==win;pick=-1;}
    if(n<regular()){
        d.points[a]+=tie?1:win==a?3:0;d.points[b]+=tie?1:win==b?3:0;
        d.balance[a]+=max(0,diff);d.balance[b]+=max(0,-diff);
        if(n==regular()-1)for(int j=0;j<8;j++){
            auto first=d.order+d.division*j;
            std::stable_sort(first,first+d.division,[&](int x,int y){return d.points[x]!=d.points[y]?d.points[x]>d.points[y]:d.balance[x]>d.balance[y];});
            d.cups[j]=*first;
        }
    }else d.cups[n<regular()+4?n-regular():n<regular()+6?n-regular()-4:0]=win;
    if(++d.match==regular()+7){
        int id=(d.seasonNo-1)%12;
        d.champions[id]=d.order[0];d.trophies[id]=win;
        report="Meister  "+roles[d.order[0]].name+"     /     Pokal  "+roles[win].name;
        for(int j=d.division;j<8*d.division;j+=d.division)std::swap(d.order[j-1],d.order[j]);
        ++d.seasonNo;d.match=0;
        std::fill_n(d.points,castSize,0);std::fill_n(d.balance,castSize,0);d.division=8;
    }
    if(!firm::store())report+="   /   Speicherfehler";
}
void keep(int back){
    saved=opt;oldCPU=cpuShow;returnTo=back;
    std::copy_n(mode,4,oldMode);std::copy_n(slot,4,oldRole);
    portal::visible=false;panel=0;page=0;played=half=false;
}
void duel(int back,int left,int right,bool bots,int venue,int experiment=-1){
    if(online::inRoom())return;
    keep(back);a=left;b=right;cpuShow=bots;
    mode[0]=bots?3:1;mode[1]=3;mode[2]=mode[3]=0;slot[0]=a;slot[1]=b;
    opt={};opt.stage=venue;opt.rule=live()?Clocked:Classic;opt.difficulty=live()?8:6;
    opt.music=saved.music;opt.seconds=30;opt.hazards=opt.chaos=live();opt.expanded=live();
    if(back==34&&classic){opt.modern=false;opt.difficulty=1;}
    if(back==31&&selection==3)opt.difficulty=11;
    if(experiment>=0){opt.rule=experiment;opt.chaos=true;opt.expanded=true;opt.hazards=true;}
    begin();
    if(live())for(int i:{0,1})if(data.injury[p[i].k])p[i].stress=12;
    if(back==31&&!bots&&selection!=3){
        auto s=data.skills[a];p[0].super=s[0]*5;p[0].inv+=s[1]*9;
        if(s[2]){p[0].buff=1;p[0].btime=60*s[2];}
    }
}
void start(bool loop){
    fixture();continuous=loop;duel(panel?panel:29,a,b,true,(data.match*13+data.seasonNo)%arenaCount);
}
void leave(){
    if(!active())return;
    if(scene==Replay)stopFilm();
    autoNext=0;scene=Lobby;panel=returnTo;returnTo=0;
    opt=saved;cpuShow=oldCPU;std::copy_n(oldMode,4,mode);std::copy_n(oldRole,4,slot);
    note=report;
}
bool key(SDL_Keycode k){
    if(marathon::key(k))return true;
    if(!active())return false;
    if(k==SDLK_ESCAPE||k==SDLK_BACKSPACE){leave();return true;}
    if(live()){
        if(!played&&frame<limit/2&&(k==SDLK_1||k==SDLK_2))pick=k==SDLK_1?0:1;
        if(k==SDLK_SPACE)continuous=!continuous;
        if(k==SDLK_R&&scene==Result)startFilm();
        if(k==SDLK_RETURN&&played){bool go=continuous;leave();start(go);}
    }else if(scene==Result&&k==SDLK_RETURN)leave();
    else if(k==SDLK_RETURN&&scene==Pause)scene=Round;
    return true;
}
void tick(){
    if(!active())return;
    autoNext=0;
    if(live()&&frame==limit-1&&limit==opt.seconds*60&&run.stats[0].points==run.stats[1].points){
        limit+=600;radio::add("Gleichstand! Zehn Sekunden Verlängerung.",4,164);
    }
    if(live()&&!half&&frame>=limit/2){
        half=true;
        radio::add("Halbzeit. "+roles[a].name+" mit "+to_string(run.stats[0].hits)+" Treffern. "+roles[b].name+" mit "+to_string(run.stats[1].hits)+".",3,186);
    }
    if(scene!=Result)return;
    if(!played){
        played=true;at=t;lastMatch=desk::sheet.id;
        if(live()){
            int diff=run.stats[0].hits-run.stats[1].hits;
            if(winner==0||winner==1)campus::stadt::zeitung::match(winner?b:a,winner?a:b);
            settle(winner,diff);startFilm();
        }else if(returnTo==45){report=campus::stadt::finishDuel(a,b,winner);}
        else if(returnTo==53){report=campus::finishSport(winner);}
        else if(returnTo==31&&!cpuShow&&winner==0&&selection==3&&data.experience[a]>=9900){
            data.exam[a]=1;report="Meisterprüfung bestanden";firm::store();
        }else report=winner==0?"Auftrag geschafft":"Noch einmal?";
    }else if(live()&&continuous&&t-at>11){leave();start(true);}
}
void overlay(){
    if(!active())return;
    if(returnTo==201){marathon::overlay();return;}
    if(scene==Result){stripe(178,621,924,72,ink);label(report,640,641,22,gold,1,0,878);label(live()?"Enter   Nächste Begegnung     /     R   Wiederholung     /     Esc   Ende":"Enter   Zurück",640,673,18,milk,1);return;}
    if(!live())return;
    stripe(16,87,278,37,red);
    label(scene==Replay?"TV   /   WIEDERHOLUNG":"TV    ●    "+string(continuous?"DAUERSENDUNG":"LIVE"),156,105,19,milk,1);
    bool mid=frame>=limit/2&&frame<limit/2+228;
    string s=mid?"Halbzeit   •   Treffer "+to_string(run.stats[0].hits)+" – "+to_string(run.stats[1].hits):
        frame<limit/2?"Tipp   1 / 2      "+(pick<0?string("offen"):roles[pick?b:a].name):"Leertaste   Automatik     /     Esc   Ende";
    stripe(354,566,570,38,ink);label(s,640,585,19,gold,1);
}
void draw(){
    if(panel==29&&marathon::draw())return;
    auto& d=data;fixture();
    string s="Saison "+to_string(d.seasonNo)+"   /   "+(d.match>=regular()?"Pokal "+to_string(d.match-regular()+1)+" von 7":"Liga "+to_string(d.match%8+1)+"   •   Spiel "+to_string(d.match/8+1)+"/"+to_string(regular()/8));
    label(s,812,60,21,pale,1,0,407);
    if(panel==29){
        if(d.seasonNo>1)label("Firmennews   /   Pokalsieg für "+roles[d.trophies[(d.seasonNo-2)%12]].name,640,108,18,gold,1);
        else if(d.match)label("Firmennews   /   "+to_string(d.match)+" Entscheidungen seit Saisonbeginn",640,108,18,gold,1);
        for(int j:{0,1}){
            int k=j?b:a,x=333+614*j;
            stripe(x-267,138,534,328,roles[k].shade);stripe(x-253,147,506,307,ink);
            actor(k,x,379,2.1f,j?-1:1,0,0,0,false,true);
            label(roles[k].name,x,414,33,roles[k].color);
            label("Tipp "+to_string(j+1)+"   /   "+to_string(j?100-prediction():prediction())+" %   •   "+to_string(d.points[k])+" Pkt.",x,500,24,pick==j?gold:milk,1);
        }
        disc(640,290,51,51,ink);poster("VS",640,288,49,gold);
        label("Richtig getippt   "+to_string(d.tips)+" / "+to_string(d.votes)+"     •     Highlights   "+to_string(studio::tape.cuts.size()),640,548,19,pale,1);
        stripe(418,564,444,34,gold);label("M    /    "+language::translate("KI-Marathon"),640,581,21,ink,1);
        label("1 / 2   Tipp     •     Enter   Live     •     F6   Dauersendung     •     Tab   Tabelle     •     H   Highlights",640,618,21,gold,1,0,1164);
    }else{
        int div=firm::side;
        label("LIGA "+to_string(div+1)+"   /   PUNKTE",328,148,28,gold);
        label("ARCHIV   /   MEISTER + POKAL",921,148,25,pale);
        int order[8];std::copy_n(d.order+d.division*div,d.division,order);
        std::stable_sort(order,order+d.division,[&](int x,int y){return d.points[x]!=d.points[y]?d.points[x]>d.points[y]:d.balance[x]>d.balance[y];});
        for(int j=0;j<d.division;j++){
            int k=order[j],y=165+52*j;
            stripe(98,y,470,48,j==0?0x175c59:j==d.division-1?0x71354d:0x2a3952);
            label(to_string(j+1)+"    "+roles[k].name,286,y+26,22,milk,1);label(to_string(d.points[k]),487,y+26,24,gold);
            int i=d.seasonNo-2-j;if(i>=0)label(to_string(i+1)+"   "+roles[d.champions[i%12]].name+"  /  "+roles[d.trophies[i%12]].name,917,y+27,21,pale,1,0,532);
        }
        if(d.seasonNo==1)label("Nach dem ersten Pokalfinale",917,350,21,pale,1);
        label("← →   Liga    /    Enter   Nächstes Spiel    /    F6   Automatisch    /    Tab   Studio",640,619,21,gold,1);
    }
}
}