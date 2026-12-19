#pragma once
namespace talent {
struct Kit {
    const char* arts[3];
    const char *finale,*gift;
    int trait,rank;
};
constexpr Kit kits[]={
    {{"Espressodoppio","Mokkawolke","Becherwurf"},"Letzte Kanne","Bohnenvorrat",0,1},
    {{"Kabelrolle","Ratschenhieb","Ersatzteil"},"Generalinspektion","Isolierung",1,1},
    {{"Fensterbrief","Luftpost","Kettenbrief"},"Poststurm","Eilmarke",2,1},
    {{"Überstunden","Schichtpfiff","Vorladung"},"24-Stunden-Dienst","Schichtzulage",3,1},
    {{"Sicherung","Absturzbericht","Routerwurf"},"Werkseinstellung","Fallback",4,1},
    {{"Schaumspur","Besenfeger","Putzeimer"},"Frühjahrsputz","Rutschfest",5,1},
    {{"Sackkarrenstoß","Zustellstopp","Luftfracht"},"Speditionskette","Ladungsgurt",6,1},
    {{"Umleitung","Durchwahl","Antwortbogen"},"Serienbrief","Freizeichen",7,1},
    {{"Satzspiegel","Patronenstoß","Doppeldruck"},"Rotationspresse","Reservefarbe",8,1},
    {{"Probeschwung","Spickzettel","Prüfungssprung"},"Zum Chef bestellt","Lernkurve",9,1},
    {{"Doppelfenster","Pointerstoß","Codewelle"},"Kernel Panic","Testabdeckung",10,1},
    {{"Kehrbesen","Kellerflut","Schlüsselbund"},"Hausverbot","Hausrecht",11,1},
    {{"Schwärzung","Auskunft","Datenschauer"},"Anonymisierung","Widerspruch",1,2},
    {{"Ruhezone","Protokoll","Tischklopfen"},"Urabstimmung","Einspruch",6,2},
    {{"Suppentopf","Nachschlag","Salzstreuer"},"Mittagsansturm","Kostprobe",0,2},
    {{"Farbkopie","Verkleinerung","Abpausen"},"Endloskopie","Zweiter Versuch",4,2},
    {{"Kontrollgang","Sperrband","Alarmknopf"},"Platzverweis","Stichprobe",3,2},
    {{"Münzrolle","Buchungssatz","Centregen"},"Bilanzstichtag","Rücklage",7,2},
    {{"Urlaubsantrag","Aktensturz","Mahnung"},"Abfindung","Sonderurlaub",9,2},
    {{"Rollbrett","Frachtbrief","Laderampe"},"Doppelachse","Freie Fahrt",2,2},
    {{"Synchronisieren","Bitstrom","Smartboard"},"Cloudbruch","Schnellzugriff",8,2},
    {{"Fristablauf","Notizzettel","Büroklammer"},"Jahresplanung","Pufferzeit",5,2},
    {{"Schlüsselwurf","Einlass","Ausgang"},"Drehkreuz","Ersatzschlüssel",11,2},
    {{"Phasenstoß","Blitzbogen","Sicherungskasten"},"Hochspannung","Ladung",10,2},
    {{"Prüfstempel","Freigabe","Rückruf"},"Serienfehler","Prüffrist",4,3},
    {{"Löschdecke","Schaumfächer","Warnsignal"},"Brandmauer","Atemschutz",6,3},
    {{"Felgenflug","Spurwechsel","Vollbremsung"},"Vollgas","Bodenhaftung",5,3},
    {{"Rufglocke","Wartezone","Gästekarte"},"Empfangskomitee","Willkommensbonus",0,3},
    {{"Helmwurf","Absperrung","Schutzkreis"},"Nullrisiko","Sicherheitsabstand",1,3},
    {{"Springerdienst","Wochenplan","Doppelschicht"},"Dienstplanlotterie","Zeitausgleich",9,3},
    {{"Ping","Patchkabel","Portfreigabe"},"Serverumzug","Leitung frei",2,3},
    {{"Pausenbrot","Zeitlupe","Gehstockwirbel"},"Rentenerhöhung","Seniorenbonus",3,3},
    {{"Prognose","Neuberechnung","Promptsalve"},"Antwortlawine","Kontextfenster",7,3},
    {{"Impfpass","Stethoskop","Blitzvisite"},"Große Sprechstunde","Erste Hilfe",0,4},
    {{"Nettolohn","Sonderzahlung","Abzug"},"Steuerprüfung","Urlaubsgeld",8,3},
    {{"Bestandsliste","Barcode","Eilzählung"},"Lagerauflösung","Sollbestand",11,3},
    {{"Streuwurf","Kampagne","Messewand"},"Werbepause","Sendezeit",2,4},
    {{"Probefahrt","Wagenheber","Parklücke"},"Flottenwechsel","Freikilometer",5,4},
    {{"Freisprechen","Rückfrage","Durchstellen"},"Hotline-Hölle","Musikpause",7,4},
    {{"Lötzinn","Lichtbogen","Widerstand"},"Kurzschlusskette","Reststrom",10,3},
    {{"Rundgang","Lichtkegel","Nachtschreck"},"Mitternacht","Wachsamkeit",1,4},
    {{"Eilantrag","Widerspruch","Aktenzeichen"},"Letzte Instanz","Fristverlängerung",9,4},
    {{"Pinselstrich","Druckauftrag","Filter"},"Neues Format","Retusche",4,4},
    {{"Summenformel","Diagramm","Zeilenumbruch"},"Jahresabschluss","Hochrechnung",3,4},
    {{"Verteiler","Schlauchrolle","Wasserwand"},"Große Löschübung","Feuerfest",6,4},
    {{"Workshop","Leitbild","Impulskarte"},"Gruppendynamik","Bonuspunkt",8,4},
    {{"Flipchart","Stundensatz","Strategiepapier"},"Honorarabrechnung","Beratervertrag",11,4},
    {{"Nullzeiger","Abbruch","Ausnahme"},"Endlosschleife","Fehlertoleranz",10,4}
};
static_assert(std::size(kits)==castSize);
string skill(int k,int n){return n>0&&n<=3?string(kits[k].arts[n-1]):roles[k].special;}
string ultimate(int k,int n){return n?string(kits[k].finale):finals[k];}
string passive(int k){return kits[k].gift;}
string effect(int k){
    auto info=kits[k];int a=info.rank;
    switch(info.trait){
    case 0:return "Ein Kaffee baut "+to_string(3+a)+" % Stress ab.";
    case 1:return "Nach dem Blocken sinkt die Blocklast alle "+to_string(8-a)+" Takte zusätzlich.";
    case 2:return "Bei niedrigem Stress läufst du "+to_string(a+2)+" % schneller.";
    case 3:return "Ein K. o. bringt "+to_string(8+a*2)+" Punkte Finale.";
    case 4:return "Die Auszeit nach einer Störung ist "+to_string(6+a*4)+" Takte kürzer.";
    case 5:return "An der Wand bleiben "+to_string(2+a)+" zusätzliche Klettertakte.";
    case 6:return "Ab "+to_string(140-a*6)+" % Stress hältst du mehr Rückstoß aus.";
    case 7:return "Nach perfektem Block bleiben "+to_string(2+a)+" Takte länger zum Kontern.";
    case 8:return "Extras bringen "+to_string(1+a)+" Punkte Finale.";
    case 9:return "Beim Wiedereinstieg bekommst du "+to_string(1+a*2)+" Punkte Finale.";
    case 10:return "Jeder dritte Treffer bringt "+to_string(a+2)+" Punkte Finale.";
    default:return "Ab "+to_string(110-a*5)+" % Stress laden Berufstricks schneller nach.";
    }
}
}
