#include "core.inc"
#include <iostream>
int main(int argc,char** argv){
    if(argc!=2)return 2;
    saveFile="Probe.txt";
    if(string(argv[1])=="schreiben"){
        if(std::filesystem::exists(saveFile))return 3;
        records={};progress={};chapter=0;cpuShow=false;mode[0]=1;mode[1]=3;
        slot[0]=10;opt={};opt.difficulty=2;opt.gravity=2;opt.chaos=false;opt.hardTour=true;opt.rule=Tour;
        plans[3]={"Spätschicht",presets[2]};selectedPlan=3;workshop=presets[2];
        begin();frame=5;
        // A persistence fixture only. Do not mix this forced finish into the career statistics.
        p[1].hp=1;p[1].x=-160;Keys input[4]{};tick(input);
        if(scene!=Result||!run.passed||saveFailed||!std::filesystem::exists(saveFile))return 4;
        std::cout<<"Gespeichert durch evaluate nach Testabschluss\n";
    }else if(string(argv[1])=="lesen"){
        readBook();
        if(corrupt||saveFailed||records.rounds!=1||records.heroes!=(1<<10)||records.arenas!=2)return 5;
        if(progress.next!=1||progress.hero!=10||progress.rules.difficulty!=2||progress.rules.gravity!=2||
           progress.rules.chaos||!progress.rules.hardTour)return 6;
        if(selectedPlan!=3||plans[3].name!="Spätschicht"||workshop[1].x!=presets[2][1].x)return 7;
        chapter=progress.next;opt=progress.rules;slot[0]=progress.hero;mode[0]=1;begin();
        if(stage!=2||p[0].k!=10||p[1].k!=4||records.rounds!=1)return 8;
        std::cout<<"Neuer Prozess: Figur, Folgeeinsatz, Regeln, Werkstatt, Abzeichen und Rundenzahl OK\n";
    }else return 9;
    return 0;
}
