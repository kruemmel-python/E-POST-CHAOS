#include "core.inc"
#include <iostream>

int main(){
    int tests=0,fails=0;
    auto check=[&](bool ok,const string& name){
        ++tests;
        if(!ok){++fails;std::cerr<<"FEHLER "<<name<<"\n";}
    };
    auto prepare=[&](int k=devId,int d=1){
        rng.seed(7261);opt={};opt.stage=5;opt.frequency=0;opt.chaos=false;opt.difficulty=d;
        mode[0]=1;mode[1]=2;mode[2]=mode[3]=0;slot[0]=k;slot[1]=1;
        begin();frame=0;
        for(int i=0;i<2;++i){
            p[i].x=604+i*72;p[i].y=535;p[i].vx=p[i].vy=0;p[i].ground=0;p[i].face=i?-1:1;
        }
    };
    auto play=[](int n,Keys a={},Keys b={}){Keys k[]={a,b,{},{}};while(n-->0)tick(k);};
    Keys pull{1,false,false,true,true},counter{0,false,false,true,true},undo{0,true,false,true},
         manager{1,false,true,true},blue{0,false,false,true,false,true},compile{0,false,true,true},
         special{0,false,false,true},punch{0,false,true},block{0,false,false,false,true};
    prepare();p[1].x=752;play(1,pull);play(3);
    check(p[0].move==technique::Drag&&p[1].vx<0&&p[1].stress==11,"Drag zieht vorwärts");
    prepare();p[1].x=519;play(1,pull);play(12);check(!p[1].stress,"Drag trifft nicht hinter dem Rücken");
    prepare();play(1,pull,block);play(11,{},block);check(!p[1].stress&&desk::sheet.line[1].blocks==1,"Drag blockbar");
    prepare();play(1,counter,punch);play(4);
    check(p[0].move==technique::Right&&p[0].stress==0&&p[1].stress==19&&desk::sheet.line[0].counters==1,"Rechtsklick kontert");
    prepare();play(1,counter);play(21);check(!p[1].stress&&!p[0].attack,"Rechtsklick benötigt eingehenden Treffer");
    prepare();play(1,undo);check(!p[0].move&&p[0].x==604,"Kein Rücksprung vor drei Sekunden");
    prepare();play(18,{-1});play(162);
    float old=p[0].x;
    p[0].stress=110;p[0].super=44;
    play(1,undo);
    check(p[0].move==technique::Undo&&old!=p[0].x&&p[0].x==604&&p[0].stress==110&&p[0].super==44,"Strg+Z setzt nur die Position zurück");
    spawn(0,false);play(1,undo);
    check(p[0].move!=technique::Undo,"Kein Rücksprung vor Respawn");
    prepare();play(1,manager);play(4);check(p[1].glitch>0&&p[1].stress==11,"Taskmanager sperrt Spezial");
    play(40);play(1,{},special);check(p[1].glitch&&!p[1].attack,"Sperre hält");
    play(52);play(1,{},special);check(!p[1].glitch&&p[1].attack,"Sperre endet");
    prepare();play(1,blue);play(7);check(!p[1].stress,"Bluescreen Vorlauf");
    play(1);check(p[1].stress==17&&p[1].vy<0,"Bluescreen hebt an");
    prepare();play(1,compile);check(shots.size()==3&&p[0].move==technique::Compile,"Compilerfehler erzeugt drei Codefragmente");
    play(45);check(run.stats[0].hits==1&&shots.empty(),"Compilerfehler trifft ein Ziel nur einmal");
    prepare();p[0].super=100;play(1,compile);play(17);
    check(p[0].move==6&&!p[1].stress&&shots.size()==2,"TATARUS vor Codefragmenten mit Warnung");
    play(1);check(p[1].stress==14&&p[0].super==14&&run.stats[0].hits==1,"TATARUS Schockwelle");
    prepare();p[0].super=100;play(1,counter);check(p[0].move==6,"Finale vor Konter");
    prepare();p[0].super=100;play(1,blue);check(p[0].move==6&&!p[0].charge,"Finale vor Bluescreen");
    prepare();p[0].ground=-1;p[0].x=157;p[0].super=100;play(1,undo);
    check(p[0].move==2&&p[0].super==100&&!p[0].rescue,"Rettung vor Rücksprung und Finale");
    for(int k=11;k<castSize;++k)for(int side:{1,-1})for(bool reverse:{true,false}){
        reverseOrder=reverse;
        auto aim=[&]{prepare(k);p[0].face=side;p[1].x=p[0].x+side*72;};
        aim();play(1,special);
        check(p[0].move==k+(k>=64?70:k>=48?54:k>=33?31:k>=21?11:5),roles[k].name+" Bewegungs-ID");
        play(65);check(run.stats[0].hits==1&&desk::sheet.line[0].tech&&shots.empty(),roles[k].name+" Angriff");
        aim();play(1,special,block);play(64,{},block);
        check(!p[1].stress&&desk::sheet.line[1].blocks==1,roles[k].name+" Block");
        aim();p[1].x=side>0?1090:182;p[0].x=side>0?182:1090;
        play(1,special);play(78);check(!p[1].stress,roles[k].name+" Reichweite");
    }
    reverseOrder=false;
    Habit h;h.observe(1,7);h.observe(1,8);h.observe(0,13);h.observe(14,32);check(h.repeats==2,"Ausholen nur einmal zählen");
    h.observe(0,238);check(!h.repeats,"Muster vergessen");
    prepare(devId,6);p[1].x=970;
    shots={{700,487,-750,0,1,35,3}};
    bool guarded=false;
    for(int j=0;j<20;j++){frame=p[0].nextThink;guarded|=bot(0).guard;}
    check(guarded,"Unkündbar erkennt sichtbares Projektil");
    shots[0].owner=0;
    guarded=false;
    for(int j=0;j<20;j++){frame=p[0].nextThink;guarded|=bot(0).guard;}
    check(!guarded,"Keine Abwehr eigener Projektile");
    for(int d:{3,0,4,1,5,2,6,7,8,9,10,11,12,13,14,15}){
        int complete=0,steps=0,hits=0;
        for(int k=0;k<castSize;k++){
            prepare(k,d);mode[0]=mode[1]=3;slot[1]=(k+8)%castSize;
            begin();labActions={};
            for(int j=0;scene==Round&&j<13000;j++){play(1);steps++;}
            complete+=scene==Result;hits+=run.stats[0].hits+run.stats[1].hits;
            check(scene==Result&&labActions[0]&&labActions[1],difficultyName[d]+" fertig "+roles[k].name);
        }
        std::cout<<difficultyName[d]<<" "<<complete<<" Duelle, "<<steps<<" Simulationsaufrufe, "<<hits<<" Treffer\n";
    }
    std::cout<<tests<<" Pruefungen, "<<fails<<" Fehler\n";
    return fails?1:0;
}
