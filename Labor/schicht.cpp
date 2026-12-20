#include "core.inc"
#include <iostream>
using namespace desk;
int fails=0,total=0;
void proof(bool good,string name){
    ++total;
    if(!good)++fails;
    std::cout<<(good?"OK ":"FEHLER ")<<name<<"\n";
}
void match(int k=0){
    opt={};opt.stage=5;opt.frequency=0;opt.chaos=false;opt.lives=1;
    mode[0]=1;mode[1]=2;mode[2]=mode[3]=0;slot[0]=k;slot[1]=1;
    begin();frame=0;p[0].x=604;p[1].x=650;
}
void steps(int n,Keys a={},Keys b={}){
    Keys input[]={a,b,{},{}};
    while(n-->0)tick(input);
}
int main(){
    match();
    steps(4,{0,false,true},{0,false,false,false,true});
    proof(sheet.line[1].blocks==1&&!sheet.line[0].entry,"Ein Block, kein Schaden");
    steps(4,{},{0,false,true});
    proof(sheet.line[1].counters==1&&sheet.line[1].entry,"Konter");
    match();p[1].inv=44;steps(18,{0,false,true});
    proof(!sheet.line[0].entry,"Schutz");
    match();steps(60);proof(sheet.line[0].awards[2]==60,"60 freie Ticks");
    p[0].stress=177;steps(59);proof(!sheet.line[0].awards[1],"59 zu kurz");
    steps(1);proof(sheet.line[0].awards[1]==177,"60 gehalten");
    match(4);p[0].stress=151;steps(1);p[1].y=726;steps(1);
    proof(sheet.frozen&&sheet.line[0].master&&sheet.decisive==-1,"Ende ohne Fremdzurechnung");
    Keys jump{0,true},punch{0,false,true},special{0,false,false,true},guard{0,false,false,false,true};
    // Real movement precedes collision resolution. Cover both directions and the last pixel.
    for(int dir:{-1,1}){
        match(5);p[0].face=dir;p[1].x=p[0].x+dir*118;
        steps(1,special);
        proof(p[1].stress==16&&p[1].vy==-knockback(16,124*128/100,roles[1].weight)*105/100.f-165,
              "Wischsalto trifft im neuen Bogen mit vollem Impuls");
        steps(20);
        proof(run.stats[0].hits==1,"Wischsalto trifft pro Ziel nur einmal");
        match(5);p[0].face=dir;p[1].x=p[0].x+dir*126;
        steps(1,special);
        proof(!p[1].stress,"Wischsalto außerhalb des Bogens");
        match(5);p[0].face=dir;p[1].x=p[0].x+dir*118;
        steps(1,special,guard);
        proof(!p[1].stress&&sheet.line[1].blocks==1,"Wischsalto bleibt blockbar");
    }
    match(1);p[1].k=0;p[1].x=p[0].x+106;
    steps(1,special);
    proof(!p[1].stress,"Schlüsselwirbel reicht nicht über 105 Pixel");
    match(1);p[1].k=0;p[1].x=p[0].x+105;
    steps(1,special);
    proof(p[1].stress==19,"Schlüsselwirbel behält seinen Schaden am Rand");
    proof(canSpecial(p[0],104,0,0)&&!canSpecial(p[0],106,0,0),"Wirbel mit passender KI-Reichweite");
    match(5);
    proof(canSpecial(p[0],117,0,0)&&!canSpecial(p[0],119,0,0)&&!canSpecial(p[0],100,36,0),
          "Wischsalto mit passender KI-Reichweite und Höhenprüfung");
    int before=records.rounds;
    for(int j=0;j<8;j++){
        book.station=j;course::enter(1);steps(18,guard);
        proof(!course::passed,"Fehlversuch "+to_string(j+1));
        course::restart();proof(!course::delay&&course::step==j,"Neustart");
        course::stop();proof(scene==Lobby&&opt.stage==5,"Abbruch");
        rng.seed(1297);course::enter(1);
        for(int n=0;n<12000&&!course::delay;n++){
            Keys k;
            if(j==0){k.move=n<17?-1:0;k.jump=n==5;}
            if(j==1)k.jump=n==0||n==22;
            if(j==2&&!n)k=punch;
            if(j==3&&n>37)k=guard;
            if(j==4&&!n){k=guard;k.hit=true;}
            if(j==5&&frame>=0){k.move=1;k.special=frame==0;}
            if(j==6&&(frame==0||frame==23))k=special;
            if(j==7&&frame>=0){
                auto& f=p[0];float dx=p[1].x-f.x;
                k.move=sign(dx);k.jump=f.ground>=0&&p[1].y<f.y-70;
                k.hit=abs(dx)<90&&!f.cd;k.special=(f.ground<0&&f.y>=528)||(!f.cd&&abs(dx)>92&&abs(dx)<169);
            }
            steps(1,k);
        }
        proof(course::passed&&book.station==j+1&&before==records.rounds,"Lernziel "+to_string(j+1));course::stop();
    }
    for(int k=0;k<castSize;k++){
        match(k);steps(3,punch);proof(!sheet.line[0].entry,"Schlag zu früh "+to_string(k));
        steps(1);proof(sheet.line[0].entry,"Schlag "+to_string(k));
        match(k);p[1].x=1101;steps(1,special);
        proof(!sheet.line[0].tech&&!sheet.line[0].master,"Verfehlt "+to_string(k));
        match(k);mode[2]=4;mode[3]=5;begin();frame=0;
        for(int j=0;j<4;j++){p[j].ground=0;p[j].y=535;p[j].x=600+j*27.f;p[j].face=j?-1:1;}
        switch(k){
            case 3:p[0].stress=100;break;
            case 7:p[1].stress=100;break;
            case 8:steps(4,guard,punch);steps(32);break;
            case 11:p[0].stress=100;break;
            case 12:steps(4,guard,punch);steps(32);break;
            case 15:p[1].stress=100;break;
            case 18:steps(4,guard,punch);steps(32);break;
            case 19:p[0].stress=100;break;
            case 21:p[1].stress=75;break;
            case 23:p[0].stress=100;break;
            case 25:steps(4,guard,punch);steps(32);break;
            case 26:p[1].stress=90;break;
            case 27:steps(4,punch);steps(32);break;
            case 32:steps(4,guard,punch);steps(32);break;
            case 33:p[0].stress=75;break;
            case 34:p[1].stress=90;break;
            case 35:steps(4,punch);steps(32);break;
            case 36:steps(4,guard,punch);steps(32);break;
            case 37:p[1].stress=75;break;
            case 38:p[0].stress=90;break;
            case 39:steps(4,guard,punch);steps(32);break;
            case 40:steps(4,punch);steps(32);break;
            case 41:steps(4,guard,punch);steps(32);break;
            case 42:p[1].stress=90;break;
            case 43:steps(4,punch);steps(32);break;
            case 44:p[0].stress=60;break;
            case 45:p[1].stress=75;break;
            case 46:steps(4,guard,punch);steps(32);break;
            case 47:p[0].stress=100;break;
            case 48:steps(4,punch);steps(32);break;
            case 49:steps(4,guard,punch);steps(32);break;
            case 50:p[1].stress=90;break;
            case 51:p[0].stress=100;break;
            case 52:steps(4,punch);steps(32);break;
            case 53:p[1].stress=75;break;
            case 54:p[0].stress=90;break;
            case 55:steps(4,punch);steps(32);break;
            case 56:steps(4,guard,punch);steps(32);break;
            case 57:steps(4,punch);steps(32);break;
            case 58:p[1].stress=90;break;
            case 59:steps(4,guard,punch);steps(32);break;
            case 60:p[0].stress=60;break;
            case 61:steps(4,guard,punch);steps(32);break;
            case 62:p[1].stress=90;break;
            case 63:steps(4,punch);steps(32);break;
            case 64:p[0].stress=60;break;
            case 65:steps(4,guard,punch);steps(32);break;
            case 66:steps(4,punch);steps(32);break;
            case 67:steps(4,guard,punch);steps(32);break;
            case 68:p[1].stress=60;break;
            case 69:steps(4,punch);steps(32);break;
            case 70:p[0].stress=90;break;
            case 71:steps(4,guard,punch);steps(32);break;
            case 72:steps(4,punch);steps(32);break;
            case 73:p[1].stress=75;break;
            case 74:steps(4,punch);steps(32);break;
            case 75:p[0].stress=100;break;
            case 76:steps(4,guard,punch);steps(32);break;
            case 77:steps(4,punch);steps(32);break;
            case 78:p[1].stress=90;break;
            case 79:p[0].stress=100;break;
            case 80:p[0].stress=60;break;
            case 81:steps(4,punch);steps(32);break;
            case 82:p[1].stress=90;break;
            case 83:steps(4,guard,punch);steps(32);break;
            case 84:steps(4,punch);steps(32);break;
            case 85:p[0].stress=75;break;
            case 86:p[1].stress=90;break;
            case 87:steps(4,guard,punch);steps(32);break;
            case 88:steps(4,punch);steps(32);break;
            case 89:steps(4,punch);steps(32);break;
            case 90:steps(4,guard,punch);steps(32);break;
            case 91:p[0].stress=100;break;
            case 92:p[1].stress=60;break;
            case 93:steps(4,punch);steps(32);break;
            case 94:p[0].stress=90;break;
            case 95:p[1].stress=100;break;
            case 96:steps(4,punch);steps(32);break;
            case 97:steps(4,punch);steps(32);break;
            case 98:p[1].stress=90;break;
            case 99:p[0].stress=100;break;
            default:break;
        }
        for(int j=0;j<4;j++){p[j].ground=0;p[j].y=535;p[j].x=600+j*27.f;p[j].face=j?-1:1;p[j].vx=p[j].vy=0;}
        if(k==7)p[2].x=553;
        if(k==9||k==13||k==16||k==22||k==24||k==29){
            p[1].x=677;steps(4,guard,punch);
        }
        if(k==6)p[1].x=955;
        if(k==17||k==31)p[1].stress=100;
        if(k==10){p[1].x=519;p[2].x=681;p[3].x=1050;}
        if(k==2){p[0].x=1050;p[0].face=-1;p[1].x=770;p[1].stress=235;p[2].x=253;p[3].x=340;}
        for(int n=0;n<142;n++){
            Keys keys[4]{};
            if(!n)keys[0]=special;
            if((k==2&&n==0)||(k==10&&n==0))keys[1]=keys[2]=jump;
            if((k==6&&n==38)||((k==14||k==20||k==28||k==30)&&n==0))keys[1]=jump;
            tick(keys);
        }
        proof(sheet.line[0].tech,"Technik "+to_string(k));
        if(k==1){
            match(1);p[1].k=0;
            for(int j=0;j<5;j++){
                steps(4,guard,punch);
                if(j==3)proof(!sheet.line[0].master,"Vier Blocks");
                steps(23);
            }
        }
        if(k==4){match(4);p[0].stress=150;steps(1);p[1].x=-100;steps(1);proof(!sheet.line[0].master,"150 exakt");continue;}
        proof(sheet.line[0].master,"Meister "+to_string(k));
    }
    match();int id=sheet.id;
    proof(!council::accept(0,id,1,1),"Aktiver Platz gesperrt");
    mode[2]=4;mode[3]=5;begin();frame=7;id=sheet.id;p[2].hp=p[3].hp=0;
    proof(council::accept(2,id,1,1)&&!council::accept(3,id,1,1),"Gruppenlimit");
    frame+=180;
    proof(!council::accept(2,id,1,1)&&!council::accept(2,id-1,2,1),"Duplikat und alte Runde");
    proof(council::accept(2,id,3,6)&&council::accept(3,id,3,7)&&council::leaders()==33,"Gleichstand");
    begin();proof(!council::leaders(),"Revanche");
    match();frame=1;
    auto matchesTopic=[](const radio::Message& m,radio::Topic topic){
        constexpr int primary=int(std::size(radio::lines[0]));
        constexpr int stems=primary+int(std::size(radio::extra[0]));
        constexpr int block=stems*int(std::size(radio::aside[0]));
        constexpr int variants=block*(1+int(std::size(radio::dispatches[0])));
        static_assert(variants==192);
        if(m.id<0||m.id/variants!=topic)return false;
        int n=m.id%variants,stem=n%stems;
        string first=stem<primary?string(radio::lines[topic][stem]):radio::extra[topic][stem-primary];
        string intro=n>=block?radio::dispatches[topic][n/block-1]+" ":"";
        return m.text==intro+first+" "+radio::aside[topic][n%block/stems];
    };
    for(int id=0;id<radio::TopicCount;id++){
        vector<string> messages;
        for(int variant=0;variant<192;variant++){
            auto text=radio::commentary(id,variant);
            if(std::find(messages.begin(),messages.end(),text)==messages.end()&&
               matchesTopic({text,1,1,id*192+variant},radio::Topic(id)))messages.push_back(text);
        }
        proof(messages.size()==192,"Alle Kommentarvarianten, Thema "+to_string(id));
    }
    radio::clear();radio::joke(radio::Stress);radio::add("WARNUNG",3,10);
    proof(radio::take().text=="WARNUNG","Warnung zuerst");
    proof(radio::take().id>=0,"Witz vorhanden");
    for(int j=0;j<100000;j++)radio::joke(radio::Topic(j%5));
    proof(radio::take().text.empty()&&radio::queue.size()==6,"Witzflut bleibt begrenzt");
    radio::clear();frame=480;radio::joke(radio::Bug);
    proof(radio::take().text.empty(),"479 Ticks gesperrt");
    frame++;proof(radio::take().id>=0,"480 Ticks frei");
    radio::reset();p[0].stress=199;sample();proof(radio::take().text.empty(),"199 Prozent");
    p[0].stress=200;sample();proof(matchesTopic(radio::take(),radio::Stress),"200 Prozent");
    radio::clear();sample();proof(radio::take().text.empty(),"Kein Wiederholen am Grenzwert");
    opt.rule=Teams;radio::reset();radio::joke(radio::Bug);proof(radio::take().text.empty(),"Team ohne Einzelwitz");
    for(int age:{45,46}){
        match();frame=1;p[1].guarding=true;hit(1,1,12,120,false,0);
        frame+=age;hit(0,1,12,120,false,1);p[0].inv=0;hit(0,1,12,120,false,1);
        proof(sheet.line[1].counters==(age==45),"Kontergrenze "+to_string(age));
    }
    for(int game:{int(Teams),int(Chief),int(Collect),int(Clocked)}){
        match();opt.rule=game;mode[2]=4;mode[3]=5;begin();frame=limit;
        if(game==Teams)p[1].hp=p[3].hp=0;
        if(game==Chief)run.chief.health=0;
        run.stats[2].points=3;evaluate();
        proof(sheet.frozen&&sheet.line[2].awards[0]&&sheet.line[0].awards[0]==(game==Teams||game==Chief),"Monat "+rules[game]);
    }
    match();p[0].hp=p[1].hp=0;evaluate();
    proof(!sheet.line[0].awards[0]&&!sheet.line[1].awards[0],"Gleichstand");
    match();steps(18,punch);p[1].hp=0;evaluate();auto rounds=records.rounds;evaluate();startFilm();steps(99);stopFilm();
    proof(records.rounds==rounds&&sheet.frozen,"Replay ohne Buchung");
    // Controlled near misses: one fighter less, no return, no air contact or no previous block.
    for(int k:{0,2,3,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99}){
        match(k);
        if(k==0||k==5){mode[2]=4;begin();frame=0;}
        for(int i=0;i<3;i++){p[i].x=600+i*31.f;p[i].y=535;p[i].ground=0;p[i].face=i?-1:1;}
        if(k==6)p[1].x=955;
        if(k==9)p[1].x=684;
        if(k==10)p[1].x=519;
        if(k==2)p[1].x=766;
        steps(1,special,k==10?jump:Keys{});steps(113);
        proof(sheet.line[0].tech&&!sheet.line[0].master,"Wirksame Technik unter Meistergrenze "+roles[k].name);
    }
    match(1);p[1].k=0;
    for(int j=0;j<6;j++){steps(4,j==3?Keys{}:guard,punch);steps(25);}
    proof(!sheet.line[0].master,"Schaden bricht Blockserie");
    match(5);p[1].k=5;steps(4,punch);p[1].hp=0;evaluate();
    proof(!sheet.line[1].entry&&sheet.line[0].entry,"Gleiche Figuren getrennt");
    for(int bad:{0,3,8}){
        match(2);p[0].mode=bad;p[1].mode=3;book={};sheet.line[0].entry=true;p[1].hp=0;evaluate();
        proof(book.earned[2]==0,"Kein lokaler Fortschritt "+to_string(bad));
    }
    match();frame=1;
    radio::reset();radio::joke(radio::Out);frame=182;
    proof(radio::take().text.empty(),"Abgelaufene Durchsage");
    radio::reset();radio::joke(radio::Out);winner=1;p[1].k=10;radio::result("Ende");
    proof(matchesTopic(radio::take(),radio::Win),"Ergebnis überholt Kommentar");
    return fails>0;
}
