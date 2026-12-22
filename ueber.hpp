#pragma once
#include <shellapi.h>
bool biography=false,research=false;
constexpr auto gameVersion="2.1.0";
std::filesystem::path manualPath(){
    wchar_t file[32768]{};
    auto n=GetModuleFileNameW(nullptr,file,32768);
    if(!n||n>=32768)return {};
    auto dir=std::filesystem::path(file).parent_path();
    if(dir.filename()==L"KR_BUILD")dir=dir.parent_path();
    if(language::localeIndex()){
        auto path=dir/L"Handbuch"/language::localeCodes[language::localeIndex()]/L"Spielanleitung.pdf";
        std::error_code ec;
        if(std::filesystem::is_regular_file(path,ec))return path;
    }
    return dir/L"Spielanleitung.pdf";
}
void openManual(){
    auto pdf=manualPath();
    std::error_code ec;
    if(pdf.empty()||!std::filesystem::is_regular_file(pdf,ec)){
        info("Spielanleitung.pdf fehlt neben der EXE.");return;
    }
    if(INT_PTR(ShellExecuteW(nullptr,L"open",pdf.c_str(),nullptr,nullptr,SW_SHOWNORMAL))<=32)
        info("Bitte einen PDF-Reader auswählen.");
}
void drawBiography(){
    sun();
    stripe(-12,33,305,51,ink);label("F7    /    SPIELINFO",137,57,23,milk,1);
    label("E-POST CHAOS    /    "+string(gameVersion),1055,57,23,ink,1);
    if(research){
        stripe(65,118,1117,450,ink,35);
        label("RALF KRÜMMEL    /    FORSCHUNG",640,166,45,gold);
        const string names[]={"TATARUS","KR Mycelia Memory","AURELIS","Sub Quanten Gravitation"};
        const string a[]={"Wie bildet ein künstlicher Agent Erinnerungen?",
            "Ein lokales Gedächtnis für KI. Frühere Inhalte lassen",
            "Welche Muster in einer Zeitreihe erlauben Vorhersagen?",
            "Wie könnte Gravitation aus Beziehungen im Raum entstehen?"};
        const string b[]={"Ich untersuche, welche Rolle der Kontext dabei spielt.",
            "sich zusammen mit ihren Quellen wiederfinden.",
            "Ich prüfe die Modelle an zurückgehaltenen Daten.",
            "Ich untersuche diese Frage mit Computersimulationen."};
        for(int i=0;i<4;i++){
            float y=254+i*79;
            stripe(127,y-31,296,62,tags[i],8);
            label(names[i],279,y,21,ink,1,0,269);
            label(a[i],796,y-15,21,milk,1,0,664);label(b[i],796,y+12,20,pale,1,0,664);
        }
    }else{
    stripe(88,136,1070,431,ink,34);
    stripe(96,146,350,410,0x29315a,32);
    star(286,316,154,0x445187,16,t*.08f);
    disc(286,316,114,114,gold,8);
    disc(286,316,95,95,ink,3);
    actor(devId,277,449,2.38f,1,0,0,0,false,true);
    stripe(148,477,258,47,red);label("DEVELOPER",282,500,25,milk,2);
    label("RALF KRÜMMEL",789,221,77,milk,0,-3);
    label("SOFTWARE- UND SPIELEENTWICKLER",801,292,25,gold,1);
    label("Ich bin Ralf, der Entwickler von E-POST CHAOS.",796,353,23,milk,1);
    label("Von mir stammt auch die KR Compiler IDE.",796,392,23,milk,1);
    label("In meiner Forschung beschäftige ich mich mit",796,431,23,milk,1);
    label("TATARUS, KI-Gedächtnis und simulationsbasierter Physik.",796,470,22,milk,1,0,645);
    label("KR Unified Language    /    C++20    /    Rust    /    SDL3",796,527,17,pale,1);
    }
    stripe(72,599,354,62,ink);label("ESC    Schichtplan",253,629,23,milk,1);
    stripe(456,599,354,62,red);label(research?"←    Entwickler":"→    Forschung",639,629,23,milk,1);
    stripe(840,599,354,62,ink);label("F8    Handbuch",1020,629,23,milk,1);
}
