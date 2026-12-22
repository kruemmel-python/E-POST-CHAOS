#pragma once
namespace talent {
struct Appraisal {float caution=0,initiative=0;};
Appraisal (*organism)(int role)=nullptr;
// Only the authoritative host samples a replacement's values, once per vacant
// seat. During resimulation the same immutable traits are used.
Appraisal (*standIn)(int role)=nullptr;
struct Reserve { int role=-1,round=-1;Appraisal values{}; } reserve[4];
constexpr const char* profiles[]={"Draufgänger","Vorsichtiger Taktiker","Konterspezialist","Fallensteller","Gegenstandssammler",
    "Teamspieler","Opportunistischer Abstauber","Rettungsspezialist","Chaotischer Unberechenbarer","Strategischer Analyst"};
int temper(int k);
int rival(int k){
    constexpr int rivals[]={5,4,6,59,54,0,2,3,57,18,47,44,32,3,0,52,22,34,9,37,62,29,16,61,53,44,37,21,50,3,58,32,10,5,17,6,42,50,54,23,11,13,48,55,25,18,63,49,
        42,47,37,53,60,51,4,43,10,8,30,3,52,23,32,46,
    6,17,30,25,22,35,7,18,3,72,40,43,8,58,63,10,
    24,65,19,59,1,7,3,77,14,35,49,33,38,26,73,89,46,78,29,4};
    static_assert(std::size(rivals)==castSize);
    return rivals[k];
}
string story(int k){
    static const char* stories[]={
        "Klaus erkennt die frisch gewischte Halle zu spät. Jetzt verteidigt er den letzten trockenen Kaffeefilter.",
        "Ingo hat den Neustartknopf beschriftet. Torsten sucht den Stecker, der dazu passt.",
        "Kerstin will alle Briefe vor der Pause versenden. Lutz hat die Briefmarken auf eine Palette gestellt.",
        "Stefan plant eine Konferenz um zwölf. Paula bringt für alle ein Kopfkissen mit.",
        "Tim hat ein Ticket für jeden Neustart eröffnet. Ingo braucht erst mal einen zweiten Monitor.",
        "Rita folgt der Kaffeespur quer durch die Halle. Heute wischt Klaus selbst.",
        "Für die neue Paketwaage fehlt ein Brief zum Eichen. Kerstin rückt keinen heraus.",
        "Birgit setzt die ganze Firma in Kopie. Nur Stefans Einladung bleibt im Entwurfsordner.",
        "Lisa will mit Licht drucken. Dieter hat gerade erst zwanzig schwarze Patronen bestellt.",
        "Petra erwartet die Ausbildungsmappe. Alex muss noch herausfinden, wer ihn ausbildet.",
        "Jeden Abend um sechs taucht derselbe Bug auf. Ralf stellt ihm beide Mäuse als Falle auf.",
        "Detlef meldet einen Wasserschaden. Horst nennt das eine gründliche Bodenreinigung.",
        "Chat-Bert hat das private Adressbuch vertont. Dagmar schwärzt jetzt auch die Noten.",
        "Stefan legt einen neuen Schichtplan vor. Bernd holt den Tarifvertrag und seine Lesebrille.",
        "Klaus verlangt Kaffee als Tagesgericht. Karin findet, dass wenigstens eine Kartoffel dazugehört.",
        "Benny verlangt ein Original für jede Sicherung. Pascal legt die Kopie noch einmal auf den Scanner.",
        "Uwe hat Siggis Dienstausweis eingezogen. Jetzt muss jemand für den Werkschutz bürgen.",
        "Gabi hat einen Cent zu viel gefunden. Bodo trägt ihn persönlich zur Bank.",
        "Die Azubimappe ist leer. Petra schickt Alex ein Erinnerungsformular mit vier Durchschlägen.",
        "Jürgen will für jeden Transport zwei Belege. Fred fährt mit der leeren Palette zurück.",
        "Jenny hat den digitalen Stempel programmiert. Kevin will ihn jetzt auf Papier testen.",
        "Monika findet ein freies Zeitfenster. Renate hat es schon für die Nachtschicht reserviert.",
        "Siggi möchte mit einem Paket durchs Drehkreuz. Uwe besteht auf einem zweiten Ausweis.",
        "Erwin meldet eine freie Steckdose. Heinz steht seit drei Tagen darin unter Spannung.",
        "Olga prüft sogar die Prüfetiketten. Sabine entdeckt einen Tippfehler im Wort einwandfrei.",
        "Detlef probt den Löschangriff. Günther hat zur Sicherheit das Wasser abgestellt.",
        "Jürgen sucht einen Satz Winterreifen. Olaf veranstaltet damit gerade ein Hallenrennen.",
        "Monika hat zwanzig Besucher gleichzeitig eingeladen. Mandy braucht eine zweite Eingangstür.",
        "Mehmet baut den Turbo ins Büro. Wolfgang fährt zum ersten Mal mit Helm zur Schicht.",
        "Stefan bestellt den Schichtplan für nächste Woche. Renate kennt den vom letzten Monat noch auswendig.",
        "Ronny liefert jedes Paket zweimal. Jens sucht den Rückweg für die Empfangsbestätigung.",
        "Chat-Bert erklärt die Hausordnung. Herbert hat das handgeschriebene Original dabei.",
        "Ralf verlangt eine kurze Antwort. Chat-Bert stellt erst einmal die Geschichte der Büroklammer vor.",
        "Rita hat den Wartebereich gewischt. Holger schreibt die nassen Schuhe vorsorglich krank.",
        "Bodo will den verschwundenen Cent zurück. Gabi findet ihn auf der Rückseite der Abrechnung.",
        "Lutz liefert eine Palette mit der Aufschrift leer. Norbert muss den Inhalt trotzdem zählen.",
        "Marcel möchte mehr Weißraum. Sandra hat ihn bereits an drei Werbekunden vermietet.",
        "Mehmet schlägt eine Probefahrt im Flur vor. Jürgen sucht das passende Kennzeichen.",
        "Tim verspricht eine kurze Wartezeit. Nicole sucht den Anfang der Warteschleife.",
        "Heinz braucht eine neue Sicherung. Manfred findet nur einen sehr überzeugenden Lötpunkt.",
        "Horst schaltet das Licht aus. Walter beginnt seine Runde mit einer verdächtig warmen Taschenlampe.",
        "Bernd legt den Tarifvertrag vor. Anke findet die Pausenregelung in den Fußnoten.",
        "Günter vergrößert das Logo. Marcel räumt die zweite Seite für den Punkt über dem i frei.",
        "Franzi hat die Formeln gesperrt. Silke legt eine zweite Tabelle neben die erste.",
        "Günther übt ohne Wasser. Detlef hat den Schlauch schon bis zur Chefetage ausgerollt.",
        "Petra bittet um ein kurzes Gespräch. Yvonne packt sicherheitshalber das Teambuilding-Seil ein.",
        "Günni fragt nach dem Stundenhonorar. Frank schlägt eine Präsentation zu dem Thema vor.",
        "Sandra hat alle Zugänge gesperrt. BUG-404 kommt über die Fehlermeldung wieder herein.",
        "Marcel will sein Logo größer. Günter hebt die ganze Bühne auf 800 Prozent.",
        "Ein Bug im Zutrittssystem kommt jeden Morgen vor ihr. Heute kontrolliert sie am Eingang.",
        "Jürgen wollte mehr Leistung im Dienstwagen. Mehmet baut den Turbo kurzerhand ins Büro.",
        "Olga möchte die Wolken normieren. Claudia verteilt den Regen lieber nach Quadratmetern.",
        "Sven hat den Ordner mit den Urlaubsanträgen erwischt. Benny trägt die Kopie persönlich zum Chef.",
        "Claudias Wolken halten keine Abstände ein. Olga beginnt mit einer Vermessung der Regentropfen.",
        "Ingo löst alles durch Neustarts. Tim will endlich wissen, wer die Ticketflut vorher speichert.",
        "Silke plant einen neuen Etat. Franzi verteidigt den einzigen ungekürzten Posten, die Kaffeekasse.",
        "Ralf braucht zwei Tester. Viktor stellt die Kopien und überlässt ihnen die Frühschicht.",
        "Dieter verbraucht alle Tonerkartuschen. Lisa druckt die nächste Abrechnung mit Licht.",
        "Jens meldet Paketverlust. Ronny folgt den Antennen bis ins Sortierzentrum.",
        "Stefan hat schon wieder die Pause gestrichen. Paula stellt seine Uhr dauerhaft auf zwölf.",
        "Benny bringt jede geschredderte Akte zurück. Sven macht aus der nächsten Kopie Luftschlangen.",
        "Heinz sucht den Kurzschluss. Erwin lädt derweil die gesamte Halle für die Nachtschicht auf.",
        "Chat-Bert hat einen Pausengenerator geschrieben. Jenny sucht den Ausgang der Endlosschleife.",
        "Frank rechnet die Pause als Beratung ab. Günni sammelt Unterschriften für einen pünktlichen Feierabend.",
    "Lutz nennt die Palette leer. Herbert besteht auf einer zweiten Leerfahrt.",
    "Bodo sucht einen Cent. Gisela gibt ihm stattdessen einen Beleg über null Euro.",
    "Jens vermisst den Anschluss. Kevin hat ihn als Schnürsenkel benutzt.",
    "Günther übt die Räumung. Bianca evakuiert vorsorglich den Sammelpunkt.",
    "Uwe hat letzte Nacht alles abgeschlossen. Horst öffnet heute direkt die Wand.",
    "Norbert will jedes Paket zählen. Sandra scannt einfach sein ganzes Regal.",
    "Birgit schickt die Gästeliste an alle. Detlef schwärzt sogar die Briefmarke.",
    "Petra kündigt eine Besprechung an. Andrea mahnt die fehlende Tagesordnung ab.",
    "Stefan plant eine Spätschicht. Frank verweist auf die Ortszeit von Tokio.",
    "Frank ist schon weg. Udo übernimmt die nächste Schicht und die davor.",
    "Walter hat die Taschenlampe vergessen. Nicole leiht ihm den halben Mond.",
    "Silke verschiebt eine Spalte. Edgar braucht drei Arbeitstage für die Rückgängig-Taste.",
    "Dieter bestellt einen größeren Drucker. Peter bestellt eine kleinere Bedienungsanleitung.",
    "Ronny sucht den Router. Vanessa ist längst über den Toaster eingewählt.",
    "Günni ruft zur Aussprache. Seine Stellvertreterin Gina bringt ein zweites Megafon.",
    "Ralf startet den Debugger. Dr. Bug fragt freundlich nach dem Passwort.",
    "Sabine findet den Fehler. Bernd findet das beanstandenswert.",
    "Gisela kürzt die Mahngebühren um die Lohnsteuer.",
    "Fred liefert sogar Rüdigers Retouren wieder aus.",
    "Paula fragt, ob Susi heute noch eine Pause von der Pause nimmt.",
    "Torsten schraubt vor Werners Abnahme den Deckel ab.",
    "Birgit setzt Olaf in Blindkopie seiner eigenen Einladung.",
    "Stefan verweist Erika konsequent an sich selbst.",
    "Vanessa trennt Harrys Tunnel, damit er zum Mittagessen kommt.",
    "Karin hält Currywurst für ein Gemüse. Katja verlangt Beweise.",
    "Norbert hat Lothar beim Zählen doppelt erfasst.",
    "Sandra hält Petras Sicherheitsfrage für zu persönlich.",
    "Holger bestellt Bodo zur Untersuchung vor der Frühschicht.",
    "Nicole verabschiedet die Anrufer vor Heikes Begrüßung.",
    "Olaf parkt im einzigen offenen Fahrstreifen.",
    "Udo bucht alle gesparten Minuten als Überstunden.",
    "Lothar hält nach jeder Zählung eine weitere Kiste hoch.",
    "Frank möchte Manfreds Tagesordnung als Jahresplan kaufen.",
    "Gina fordert eine Abstimmung über Tinas Abstimmung.",
    "Renate schickt den Schichtplan an den Strand.",
    "Ingo startet den Server genau während Norberts Update neu."};
    static_assert(std::size(stories)==castSize);
    return stories[k];
}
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
    {{"Nullzeiger","Abbruch","Ausnahme"},"Endlosschleife","Fehlertoleranz",10,4},
    {{"Knotenpunkt","Freisteller","Bézierbogen"},"Endloskurve","Rasterfang",7,5},
    {{"Passwortregen","Abschirmung","Schlüsseltausch"},"Null Vertrauen","Zwei Faktoren",1,5},
    {{"Ölspur","Drift","Pannenhilfe"},"Sechster Gang","Hubraum",6,5},
    {{"Regenschirm","Dunstkreis","Nimbus"},"Hochverfügbarkeit","Aufwind",5,5},
    {{"Archivkiste","Bandwechsel","Rollback"},"Doppelte Sicherung","Letzter Stand",9,5},
    {{"Prüfsiegel","Messlatte","Abweichung"},"Audit vor Ort","Prüfroutine",3,5},
    {{"Eskalation","Warteschritt","Rückrufbitte"},"Rückstau","Erste Antwort",4,5},
    {{"Bruttoschlag","Spesen","Etataufhebung"},"Rote Zahlen","Rückerstattung",8,5},
    {{"Snapshot","Scheinwelt","Spiegelbild"},"Virtuelles Büro","Reservekern",2,5},
    {{"Fokus","Druckbogen","Bündelung"},"Lichtgeschwindigkeit","Restwärme",10,5},
    {{"Pingschlag","Portwechsel","WLAN-Stoß"},"Totalausfall","Frequenzwechsel",11,5},
    {{"Ruhekissen","Sofawurf","Pausengong"},"Soforturlaub","Erholung",0,5},
    {{"Randbeschnitt","Streifenschnitt","Rundablage"},"Partikelschnitt","Aktenstaub",6,6},
    {{"Drehstrom","Sicherung raus","Spannungsbogen"},"Umspannwerk","Blitzableiter",1,6},
    {{"Heapwurf","Stacktrace","Lambda"},"Ausnahmezustand","Objektpool",10,6},
    {{"Transparent","Sprechchor","Trillerpfeife"},"Urabstimmung jetzt","Solidarität",7,6},
    {{"Paketgurt","Ladeluke","Leerfahrt"},"Hochregalsturz","Hublast",6,6},
    {{"Urlaubsabrechnung","Bruttoschub","Belegsturm"},"Pfändung","Rückzahlung",8,5},
    {{"Verlängerung","Kabeltrommel","Knotentrick"},"Kurzschluss im Keller","Zugentlastung",4,5},
    {{"Sammelpunkt","Sprinkler","Notrufknopf"},"Räumungsprobe","Notbeleuchtung",7,5},
    {{"Seiteneingang","Hauptschlüssel","Sperrfrist"},"Schlüsseldienst","Schließdienst",1,5},
    {{"Papiereinzug","Farbprofil","Scanfehler"},"Doppelseite","Lesekopf",2,5},
    {{"Löschfrist","Selbstauskunft","Schwarzliste"},"Auskunftssperre","Privatsphäre",1,4},
    {{"Vermerk","Verhör","Rückschein"},"Dienstgespräch","Probezeit",9,6},
    {{"Feiertag","Sonderfreitag","Fluchtroute"},"Brückentag","Gleitzeit",5,4},
    {{"Zuschlag","Schichtwechsel","Diensttausch"},"Zeitdilatation","Resturlaub",6,4},
    {{"Nachtsicht","Mondschein","Dämmerung"},"Polarnacht","Nachtkaffee",0,4},
    {{"Sverweis","Zeilensprung","Säulendiagramm"},"Kreisbezug","Feste Spalte",11,6},
    {{"Tonerfach","Einzug","Schräglage"},"Duplexstau","Papierreserve",3,5},
    {{"Fernumleitung","Funkloch","Fernzugang"},"Doppeltunnel","Roaming",2,4},
    {{"Solidaritätsmarsch","Gegenantrag","Urwahl"},"Warnstreik","Rückhalt",7,6},
    {{"Haltepunkt","Bitfehler","Rücksprung"},"Endlosrekursion","Speicherschutz",10,5},
    {{"Nacharbeit","Nullmuster","Nadelstich"},"Schlussprüfung","Gütesiegel",4,4},
    {{"Nachfrist","Inkasso","Sofortzahlung"},"Vollstreckung","Skonto",9,4},
    {{"Packstation","Umkehrporto","Rückporto"},"Annahme verweigert","Freimarke",2,4},
    {{"Pausenhof","Zeitkonto","Stechpause"},"Zeitgutschrift","Schichtfrei",7,4},
    {{"Anfahrt","Servicefenster","Nachbesserung"},"Ersatzteillager","Kulanz",0,4},
    {{"Kalendereinladung","Abwesenheitsagent","Postfachlimit"},"Postfach voll","Spamfilter",5,4},
    {{"Dringlichkeitsstufe","Vorzimmer","Causa"},"Eine Ebene höher","Weisungsrecht",10,4},
    {{"Mikro aus","Pixelwand","Wartebereich"},"Kein Signal","Offlinezeit",3,4},
    {{"Aufschlag","Küchenmagie","Hausgemacht"},"Buffet eröffnet","Tagesgericht",8,4},
    {{"Umlagerung","Schwund","Einlagerung"},"Lager geräumt","Reservefach",1,4},
    {{"Codewort","Zweiter Faktor","PIN-Brief"},"Drei Fehlversuche","Notfallcode",6,4},
    {{"Wärmflasche","Bettruhe","Schüttelfrost"},"Sechs Wochen Ruhe","Schonzeit",11,4},
    {{"Rückruf aus dem Jenseits","Weiterleiten","Besetztton"},"Bandansage","Rufbereitschaft",4,5},
    {{"Gegenverkehr","Sackgasse","Schleichweg"},"Kreisverkehr","Grüne Welle",9,5},
    {{"Minusminute","Ausgleichstag","Zeitfenster"},"Brückenschlag","Vorschuss",2,5},
    {{"Stichprobe","Wiegeschein","Korrekturposten"},"Abschreibung","Fundstück",7,5},
    {{"Beamer","Handzeichen","Sitzkreis"},"Fragestunde","Protokoll",0,5},
    {{"Mindestlohn","Schlichtung","Verhandlungspause"},"Tarifsieg","Beistand",5,5},
    {{"Gepäckband","Liegestuhl","Frühbucher"},"Sommerferien","Reisebonus",10,5},
    {{"Bootmenü","Kaltstart","Wiederanlauf"},"Haben Sie es schon einmal aus- und eingeschaltet?","Startguthaben",3,5}};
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
