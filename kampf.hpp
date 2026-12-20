#pragma once
constexpr float dt=1.f/60;
std::mt19937 rng{17};
#ifdef EPOST_LAB
int labPlan=0,labEvents=0;
std::array<uint64_t,10> labActions{};
bool reverseOrder=false,labFixedStarts=false;
#endif
unsigned roundKey=0,paintSeed=0;
unsigned scramble(unsigned x){
    x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;return x^(x>>16);
}
int paint(int n){return int(scramble(++paintSeed)%n);}
int rnd(int n){return int(rng()%n);}
int sign(float n){return n<0?-1:1;}
enum State{Lobby,Round,Pause,Result,Replay};
State scene=Lobby;
struct Keys { int move=0; bool jump=false,hit=false,special=false,guard=false,heavy=false; };
// User preference is local. Online combat is simulated only on the authority.
int combatBuffer=5;
bool combatHints=true,combatAuthority=false;
struct PendingAction {
    Keys command{};
    int remaining=0,mode=0,role=0,kind=0;
    bool air=false,ultimate=false,counter=false,skipped=false;
};
struct Platform {float x,w,y;};
Platform decks[]={{172,936,535},{300,227,409},{753,227,409},{531,218,292}};
C tags[]={0xff5241,0x46c5ff,0x6de67b,0xffbb39};
const string items[]={"Kaffee","Pausenbrot","Warnweste","Energy-Drink","Krankenschein","Megafon","Hubwagen","Stempelkarte","Papierstapel","Feuerlöscher"};
const string events[]={"PAPIERSTAU!","SCHICHTWECHSEL!","ÜBERSTUNDEN!","FEIERABENDSPRINT!",
    "CHEF KOMMT!",
    "KAFFEE IST LEER",
    "FREITAG 15:59",
    "WINDOWS UPDATE",
    "TEAMMEETING",
    "DRUCKERSTREIK",
    "DATENSCHUTZ",
    "HOMEOFFICE",
    "WEIHNACHTSGELD",
    "INVENTUR",
    "ADMINISTRATOR",
    "BETRIEBSFERIEN",
    "MONTAGMORGEN",
    "GEHALTSVERHANDLUNG",
    "KLIMAANLAGE",
    "ANTWORTEN AN ALLE",
    "KAFFEEFLATRATE",
    "SCHWERELOS",
    "EXPRESSZUSTELLUNG",
    "SICHERHEITSÜBUNG",
    "BUCHHALTUNG",
    "SCHICHTZULAGE",
    "FRÜHSCHICHT",
    "BETRIEBSAUSFLUG",
    "RÜCKSENDUNG",
    "STEMPELALARM",
    "BÜROKLAMMERHAGEL",
    "QUERDENKER",
    "DURCHZUG",
    "PAUSENGONG",
    "KURZARBEIT",
    "DRUCKLUFT",
    "KONTOSPERRE",
    "FEUERPROBE",
    "WOCHENENDE",
    "SPESEN",
    "KABELSALAT",
    "RÜCKRUFAKTION",
    "REGALBRUCH",
    "TINTENLECK",
    "VIRENSCANNER",
    "EXPRESSLIFT",
    "VERSETZUNG",
    "LEISTUNGSPRÄMIE",
    "KUNDENSCHLANGE",
    "HITZEFREI",
    "DOPPELSCHICHT",
    "KAFFEEKASSE",
    "ABTEILUNGSWECHSEL",
    "ABGESCHOBEN",
    "NOTFALLSCHIRM",
    "SCHWERTRANSPORT",
    "BRIEFSALVE",
    "PAUSENBROT",
    "SCHREIBTISCHMAGNET",
    "SCHLUSSVERKAUF",
    "MOBILES ARBEITEN",
    "BODENWELLE",
    "RUNDLÄUFER",
    "KOPIERFEHLER",
    "ZUCKERSCHOCK",
    "SCHUTZKLEIDUNG",
    "SCHWERE AKTEN",
    "SCHREDDERTAG",
    "DATENSTAU",
    "PRÄMIENRUNDE",
    "EINSCHREIBEN",
    "LICHTSCHRANKE",
    "POSTSTREIK",
    "KANTINENSCHLUSS",
    "ABPFIFF",
"Windows Update",
"Betriebsprüfung",
"Kaffeemangel",
"Druckerstreik",
"Gehaltseingang",
"Datenschutz",
"Teammeeting",
"Homeoffice",
"Kündigungswelle",
"Falsche Auflösung",
"Entwicklerurlaub",
"Feierabendverkehr",
"Falsche Zustellung",
"Energiesparmodus",
"Kaffeeüberschwemmung",
"Tarifabschluss",
"Spontane Beförderung",
"Systemfehler",
"Ralf veröffentlicht ein Update",
"Montagmorgen",
"Luftbrücke",
"Nachtzuschlag",
"Kopierfehler",
"Rauchpause",
"Wandertag",
"Rückwärtsgang",
"Termindruck",
"Schwarzes Loch",
"Papierflieger",
"Wareneingang",
"Warenausgang",
"Buchungsstorno",
"Klimaanlage",
"Gelbe Karte",
"Lieferdrohne",
"Zugluft",
"Dienst nach Vorschrift",
"Chefetagenbonus",
"Bodenhaftung",
"Kartonfest",
"Portoerhöhung",
"Aufbruch",
"Fundbüro",
"Tütenrutsche",
"Rundruf",
"Frühstück",
"Mittagstief",
"Büroklammersturm",
"Frühschicht",
"Spätschicht",
"Wasserschaden",
"Alarmprobe",
"Tanzkurs",
"Rabattaktion",
"Paketpanik",
"Inventurlicht",
"Fahrsicherheit",
"Kaffeekränzchen",
"Paketwaage",
"Aktenvernichter",
"Betriebsausweis",
"Gerüchteküche",
"Gleitzeit",
"Überschallpost",
"Konfettikanone",
"Managementwechsel",
"Aktenaufzug",
"Übergepäck",
"Portofrei",
"Abwesenheitsnotiz",
"Paketumleitung",
"Kistenstapel",
"Stromspitze",
"Vertrauenszeit",
"Wochenende",
"Streifenpost",
"Drohnenstreik",
"Abwurfzone",
"Luftbrücke",
"Päckchenorkan",
"Schrankenalarm",
"Gabelstaplerstau",
"Wareneingang",
"Rückwärtsgang",
"Staplerparade",
"Wasserschaden",
"Nasse Socken",
"Rohrbruch",
"Beckenrand",
"Land unter",
"Tiefdruck",
"Staubsauger",
"Wirbelsturm",
"Lüftungsprobe",
"Zugluft",
"Klimmzug",
"Trampolin",
"Tanzkurs",
"Sprungfeder",
"Kängurupost",
"Teeküche",
"Ersatzteillager",
"Blitzversand",
"Erste Hilfe",
"Vorratskammer",
"Nebenkosten",
"Stromfresser",
"Akkuleck",
"Starkstrom",
"Kurzschluss",
"Pausengong",
"Heimweg",
"Erholung",
"Tarifpause",
"Freiwoche",
"Tintenfleck",
"Blinde Kopie",
"Tonernebel",
"Bildstörung",
"Schwarzweiß",
"Nachtzug",
"Rückfahrt",
"Fernverkehr",
"Güterzug",
"Geisterbahn",
"Scherenlift",
"Doppelstock",
"Bühnenprobe",
"Höhenangst",
"Wellenreiter",
"Mietrückstand",
"Rückenwind",
"Schiebung",
"Seitenkanal",
"Föhntest",
"Vertretung",
"Sekundenkleber",
"Dienstreise",
"Umzug",
"Sitzordnung",
"Frachtaufzug",
"Bodenwelle",
"Rückstoß",
"Geysir",
"Hydraulik",
"Bonuskarte",
"Risikoaufschlag",
"Provision",
"Headsetpflicht",
"Nachtprämie",
"Serverfeuer",
"Brandprobe",
"Hitzestau",
"Lavapumpe",
"Hitzeschild",
"Entmagnetisierung",
"Luftloch",
"Mondflug",
"Orbit",
"Schwebepost",
"Kaffeekasse",
"Goldreserve",
"Restbestand",
"Expresskasse",
"Bonusrunde",
"Löschanlage",
"Kühlaggregat",
"Schnellfrost",
"Eiszeit",
"Tiefkühlpost",
"Kettenbrief",
"Flipperpost",
"Panikwurf",
"Abpraller",
"Kreuzfeuer",
"Montagspost • 1",
"Montagspost • 2",
"Montagspost • 3",
"Montagspost • 4",
"Montagspost • 5",
"Putzkarussell • 1",
"Putzkarussell • 2",
"Putzkarussell • 3",
"Putzkarussell • 4",
"Putzkarussell • 5",
"Stempeluhr • 1",
"Stempeluhr • 2",
"Stempeluhr • 3",
"Stempeluhr • 4",
"Stempeluhr • 5",
"Reisekosten • 1",
"Reisekosten • 2",
"Reisekosten • 3",
"Reisekosten • 4",
"Reisekosten • 5",
"Tarifbonus • 1",
"Tarifbonus • 2",
"Tarifbonus • 3",
"Tarifbonus • 4",
"Tarifbonus • 5",
"Umzugslift • 1",
"Umzugslift • 2",
"Umzugslift • 3",
"Umzugslift • 4",
"Umzugslift • 5",
"Callcenter • 1",
"Callcenter • 2",
"Callcenter • 3",
"Callcenter • 4",
"Callcenter • 5",
"Bohnenernte • 1",
"Bohnenernte • 2",
"Bohnenernte • 3",
"Bohnenernte • 4",
"Bohnenernte • 5",
"Warteschlange • 1",
"Warteschlange • 2",
"Warteschlange • 3",
"Warteschlange • 4",
"Warteschlange • 5",
"Krankmeldung • 1",
"Krankmeldung • 2",
"Krankmeldung • 3",
"Krankmeldung • 4",
"Krankmeldung • 5",
"Datenstau • 1",
"Datenstau • 2",
"Datenstau • 3",
"Datenstau • 4",
"Datenstau • 5",
"Wurzelalarm • 1",
"Wurzelalarm • 2",
"Wurzelalarm • 3",
"Wurzelalarm • 4",
"Wurzelalarm • 5",
"Urlaubsportal • 1",
"Urlaubsportal • 2",
"Urlaubsportal • 3",
"Urlaubsportal • 4",
"Urlaubsportal • 5",
"Frühschicht • 1",
"Frühschicht • 2",
"Frühschicht • 3",
"Frühschicht • 4",
"Frühschicht • 5",
"Versandstopp • 1",
"Versandstopp • 2",
"Versandstopp • 3",
"Versandstopp • 4",
"Versandstopp • 5",
"Pausenverkürzung • 1",
"Pausenverkürzung • 2",
"Pausenverkürzung • 3",
"Pausenverkürzung • 4",
"Pausenverkürzung • 5",
"Wellenbrecher • 1",
"Wellenbrecher • 2",
"Wellenbrecher • 3",
"Wellenbrecher • 4",
"Wellenbrecher • 5",
"Multicore • 1",
"Multicore • 2",
"Multicore • 3",
"Multicore • 4",
"Multicore • 5",
"Schichtzulage • 1",
"Schichtzulage • 2",
"Schichtzulage • 3",
"Schichtzulage • 4",
"Schichtzulage • 5",
"Betriebsarzt • 1",
"Betriebsarzt • 2",
"Betriebsarzt • 3",
"Betriebsarzt • 4",
"Betriebsarzt • 5",
"Fahrstuhlmusik • 1",
"Fahrstuhlmusik • 2",
"Fahrstuhlmusik • 3",
"Fahrstuhlmusik • 4",
"Fahrstuhlmusik • 5",
"Kaffeekasse • 1",
"Kaffeekasse • 2",
"Kaffeekasse • 3",
"Kaffeekasse • 4",
"Kaffeekasse • 5",
"Druckertinte • 1",
"Druckertinte • 2",
"Druckertinte • 3",
"Druckertinte • 4",
"Druckertinte • 5",
"Eilzustellung • 1",
"Eilzustellung • 2",
"Eilzustellung • 3",
"Eilzustellung • 4",
"Eilzustellung • 5",
"Gleitzeit • 1",
"Gleitzeit • 2",
"Gleitzeit • 3",
"Gleitzeit • 4",
"Gleitzeit • 5",
"Lichttunnel • 1",
"Lichttunnel • 2",
"Lichttunnel • 3",
"Lichttunnel • 4",
"Lichttunnel • 5",
"Tonnenlast • 1",
"Tonnenlast • 2",
"Tonnenlast • 3",
"Tonnenlast • 4",
"Tonnenlast • 5",
"Betriebsausweis • 1",
"Betriebsausweis • 2",
"Betriebsausweis • 3",
"Betriebsausweis • 4",
"Betriebsausweis • 5",
"Budgetstopp • 1",
"Budgetstopp • 2",
"Budgetstopp • 3",
"Budgetstopp • 4",
"Budgetstopp • 5",
"Rücksendung • 1",
"Rücksendung • 2",
"Rücksendung • 3",
"Rücksendung • 4",
"Rücksendung • 5",
    "Pendelpost • 1",
    "Pendelpost • 2",
    "Pendelpost • 3",
    "Pendelpost • 4",
    "Pendelpost • 5",
    "Kaltstart • 1",
    "Kaltstart • 2",
    "Kaltstart • 3",
    "Kaltstart • 4",
    "Kaltstart • 5",
    "Doppelwurf • 1",
    "Doppelwurf • 2",
    "Doppelwurf • 3",
    "Doppelwurf • 4",
    "Doppelwurf • 5",
    "Aktenwirbel • 1",
    "Aktenwirbel • 2",
    "Aktenwirbel • 3",
    "Aktenwirbel • 4",
    "Aktenwirbel • 5",
    "Stempelfeld • 1",
    "Stempelfeld • 2",
    "Stempelfeld • 3",
    "Stempelfeld • 4",
    "Stempelfeld • 5",
    "Dienstleister • 1",
    "Dienstleister • 2",
    "Dienstleister • 3",
    "Dienstleister • 4",
    "Dienstleister • 5",
    "Zeitpuffer • 1",
    "Zeitpuffer • 2",
    "Zeitpuffer • 3",
    "Zeitpuffer • 4",
    "Zeitpuffer • 5",
    "Gelbe Karte • 1",
    "Gelbe Karte • 2",
    "Gelbe Karte • 3",
    "Gelbe Karte • 4",
    "Gelbe Karte • 5",
    "Rückstau • 1",
    "Rückstau • 2",
    "Rückstau • 3",
    "Rückstau • 4",
    "Rückstau • 5",
    "Koffeinfracht • 1",
    "Koffeinfracht • 2",
    "Koffeinfracht • 3",
    "Koffeinfracht • 4",
    "Koffeinfracht • 5",
    "Antrag abgelehnt • 1",
    "Antrag abgelehnt • 2",
    "Antrag abgelehnt • 3",
    "Antrag abgelehnt • 4",
    "Antrag abgelehnt • 5",
    "Tarifrunde • 1",
    "Tarifrunde • 2",
    "Tarifrunde • 3",
    "Tarifrunde • 4",
    "Tarifrunde • 5",
    "Falschlieferung • 1",
    "Falschlieferung • 2",
    "Falschlieferung • 3",
    "Falschlieferung • 4",
    "Falschlieferung • 5",
    "Ventilator • 1",
    "Ventilator • 2",
    "Ventilator • 3",
    "Ventilator • 4",
    "Ventilator • 5",
    "Taktwechsel • 1",
    "Taktwechsel • 2",
    "Taktwechsel • 3",
    "Taktwechsel • 4",
    "Taktwechsel • 5",
    "Brandschutz • 1",
    "Brandschutz • 2",
    "Brandschutz • 3",
    "Brandschutz • 4",
    "Brandschutz • 5",
    "Nervenschub • 1",
    "Nervenschub • 2",
    "Nervenschub • 3",
    "Nervenschub • 4",
    "Nervenschub • 5",
    "Schubumkehr • 1",
    "Schubumkehr • 2",
    "Schubumkehr • 3",
    "Schubumkehr • 4",
    "Schubumkehr • 5",
    "Pokalfieber • 1",
    "Pokalfieber • 2",
    "Pokalfieber • 3",
    "Pokalfieber • 4",
    "Pokalfieber • 5",
    "Dienstagsgruß • 1",
    "Dienstagsgruß • 2",
    "Dienstagsgruß • 3",
    "Dienstagsgruß • 4",
    "Dienstagsgruß • 5",
    "Nebelpost • 1",
    "Nebelpost • 2",
    "Nebelpost • 3",
    "Nebelpost • 4",
    "Nebelpost • 5",
    "Stempelbund • 1",
    "Stempelbund • 2",
    "Stempelbund • 3",
    "Stempelbund • 4",
    "Stempelbund • 5",
    "Blaulicht • 1",
    "Blaulicht • 2",
    "Blaulicht • 3",
    "Blaulicht • 4",
    "Blaulicht • 5",
    "Funkenhagel • 1",
    "Funkenhagel • 2",
    "Funkenhagel • 3",
    "Funkenhagel • 4",
    "Funkenhagel • 5",
    "Feierabendwind • 1",
    "Feierabendwind • 2",
    "Feierabendwind • 3",
    "Feierabendwind • 4",
    "Feierabendwind • 5",
    "Kehrwoche • 1",
    "Kehrwoche • 2",
    "Kehrwoche • 3",
    "Kehrwoche • 4",
    "Kehrwoche • 5",
    "Schichtzulage • 1",
    "Schichtzulage • 2",
    "Schichtzulage • 3",
    "Schichtzulage • 4",
    "Schichtzulage • 5",
    "Vorstandsbrief • 1",
    "Vorstandsbrief • 2",
    "Vorstandsbrief • 3",
    "Vorstandsbrief • 4",
    "Vorstandsbrief • 5",
    "Sitzungspause • 1",
    "Sitzungspause • 2",
    "Sitzungspause • 3",
    "Sitzungspause • 4",
    "Sitzungspause • 5",
    "Technikerteam • 1",
    "Technikerteam • 2",
    "Technikerteam • 3",
    "Technikerteam • 4",
    "Technikerteam • 5",
    "Nachtgeld • 1",
    "Nachtgeld • 2",
    "Nachtgeld • 3",
    "Nachtgeld • 4",
    "Nachtgeld • 5",
    "Aktenrutsche • 1",
    "Aktenrutsche • 2",
    "Aktenrutsche • 3",
    "Aktenrutsche • 4",
    "Aktenrutsche • 5",
    "Bestandsprüfung • 1",
    "Bestandsprüfung • 2",
    "Bestandsprüfung • 3",
    "Bestandsprüfung • 4",
    "Bestandsprüfung • 5",
    "Warmstart • 1",
    "Warmstart • 2",
    "Warmstart • 3",
    "Warmstart • 4",
    "Warmstart • 5",
    "Gegenantrag • 1",
    "Gegenantrag • 2",
    "Gegenantrag • 3",
    "Gegenantrag • 4",
    "Gegenantrag • 5",
    "Durchzug • 1",
    "Durchzug • 2",
    "Durchzug • 3",
    "Durchzug • 4",
    "Durchzug • 5",
    "Speicherfehler • 1",
    "Speicherfehler • 2",
    "Speicherfehler • 3",
    "Speicherfehler • 4",
    "Speicherfehler • 5",
    "Lautsprecher • 1",
    "Lautsprecher • 2",
    "Lautsprecher • 3",
    "Lautsprecher • 4",
    "Lautsprecher • 5",
    "Stadtfest • 1",
    "Stadtfest • 2",
    "Stadtfest • 3",
    "Stadtfest • 4",
    "Stadtfest • 5",
    "Urlaubsbonus • 1",
    "Urlaubsbonus • 2",
    "Urlaubsbonus • 3",
    "Urlaubsbonus • 4",
    "Urlaubsbonus • 5"};
const string eventInfo[]={"Achtung, Papier von oben!","Alle tauschen die Plätze","Alle bekommen 25 % Stress","55 % mehr Tempo",
    "Kurz keine neuen Angriffe",
    "Das Tempo sinkt",
    "Der Ausgang ruft!",
    "Aufzüge fahren neu hoch",
    "Alle in die Mitte!",
    "Papierflieger von beiden Seiten",
    "Spring über den Schredder",
    "Vier Schreibtische, vier Plätze",
    "Heilende Münzen aufsammeln",
    "Jede Sekunde eine Lieferung",
    "Ein Schutzschild wird verlost",
    "Die Außenplätze schließen",
    "Ein kollektives Gähnen",
    "Treffer werfen Münzen ab",
    "Die Böden frieren ein",
    "Getroffene Briefe teilen sich",
    "Zeit für einen dritten Sprung",
    "Mondschwerkraft im Büro",
    "Doppeltes Bandtempo",
    "Helme auf! Alle kurz geschützt",
    "Stresswerte werden halbiert",
    "Spezialleiste +40",
    "Alle Angriffe laden schneller",
    "Ein Windstoß zieht nach links",
    "Die Post fliegt zurück",
    "Achtung unter der Markierung!",
    "Kleine Post fällt überall",
    "Luftpost von rechts",
    "Segelwind nach rechts",
    "Wer steht, springt",
    "Leisten werden halbiert",
    "Die Mitte stößt ab",
    "Keine Lieferungen",
    "Der Boden wird heiß",
    "Langsame Erholung am Boden",
    "Gratis Energy-Drink",
    "Alle verlieren kurz den Spezialangriff",
    "Die Pakete kommen zurück",
    "Gefahr an beiden Seiten",
    "Eine dunkle Welle rollt durch",
    "Projektile werden gelöscht",
    "Hohe Sprünge von den Seiten",
    "Alle spiegeln ihre Position",
    "Stress lädt die Leiste auf",
    "Einmal in einer Reihe antreten",
    "Alle nach oben",
    "Spezialleiste verdoppelt",
    "Jede Sekunde frischer Kaffee",
    "Mittlere Plattform fährt nach unten",
    "Luftpost vom Boden",
    "Alle fallen langsamer",
    "Bodenhaftung verstärkt",
    "Drei Sendungen von links",
    "Brotlieferung aus der Mitte",
    "Sog zur Mitte",
    "Gegenstände laden schneller nach",
    "Auf dem Boden gleiten",
    "Spring über die Druckwelle",
    "Projektile werden schneller",
    "Jede Sendung kommt doppelt",
    "Alle sprinten nach außen",
    "Westen erscheinen auf den Plattformen",
    "Aktenberge stürzen paarweise ab",
    "Randbereiche gesperrt",
    "Auf Plattformen endet die Rolle",
    "Unverwundbar bei hohem Stress",
    "Brief von der nächsten Seite",
    "Achtung, Laser auf halber Höhe",
    "Keine neuen Schüsse von außen",
    "Nur die Außenplätze heilen",
    "Finale für alle!",
"Systemstopp vor dem Neustart",
"Alle Extras werden beschlagnahmt",
"Klaus stürmt auf die Mitte zu",
"Papierlawine von beiden Seiten",
"Sammle Scheine gegen Stress",
"Kennungen werden geschwärzt",
"Ab zum Konferenztisch",
"Angriffe über Videofenster",
"Alle Nebenplattformen sinken",
"Die Belegschaft im Pixelmodus",
"Hüpfende Fehlerfenster",
"Vorsicht auf der Fahrbahn",
"Tauscht die Positionen",
"Licht aus, Augen auf",
"Nur oben bleiben die Füße trocken",
"Treffer laden das Finale auf",
"Eine Person wird zum Boss",
"Die Schwerkraft dreht sich",
"Drei Störungen gleichzeitig",
"Das Stresskonto startet im Minus",
"Pakete fliegen waagerecht",
"Oben gibt es Energie",
"Doppelte Lieferungen",
"Kein Rennen auf dem Boden",
"Alle laufen nach rechts",
"Alle laufen nach links",
"Die Mitte stößt dich weg",
"Alles zieht zur Mitte",
"Sinkflug über die Bühne",
"Fracht kommt von links",
"Fracht kommt von rechts",
"Finalenergie wird halbiert",
"Auftrieb über der Mitte",
"Achtung vor den Seiten",
"Expresspakete im Tiefflug",
"Wechselwind in der Luft",
"Unten wird langsamer geschlagen",
"Die höchste Figur erhält Schutz",
"Landung leert Stress",
"Ein Paket für alle",
"Jeder Sprung kostet Nerven",
"Die unteren Plätze federn hoch",
"Das nächste Extra fällt links",
"Das nächste Extra fällt rechts",
"Der Absender sitzt in der Mitte",
"Gratis Pausenbrot",
"Nur ein Luftsprung",
"Geschosse im Gegenwind",
"Mehr Schutz am linken Rand",
"Mehr Schutz am rechten Rand",
"Nasse Füße machen langsam",
"Alle springen gleichzeitig",
"Hüpfen im Takt",
"Halbe Erholungszeit",
"Gedränge am Rand",
"Die Lampen zeigen fallende Ware",
"Wer steht bekommt Energie",
"Heiße Tassen auf der Mitte",
"Schwere Landung",
"Fliegende Pakete verschwinden",
"Wer blockt kann sich erholen",
"Stress in der Nähe anderer",
"Langsamer sinken",
"Schnelle Pakete auf Augenhöhe",
"Bunter Knall in Bodennähe",
"Die äußeren Etagen wackeln",
"Die Mitte steigt",
"Weniger Höhe beim Sprung",
"Jede Landung lädt auf",
"Pause für die Lieferungen",
"Seitenwechsel in der Luft",
"Springt über die Hindernisse",
"Pulsierender Schaden an den Seiten",
"Alle verlieren Stress",
"Freie Fahrt fürs Finale",
"Paketregen • links außen",
"Paketregen • links",
"Paketregen • Mitte",
"Paketregen • rechts",
"Paketregen • rechts außen",
"Fracht rollt über den Boden • 20 %",
"Fracht rollt über den Boden • 40 %",
"Fracht rollt über den Boden • 60 %",
"Fracht rollt über den Boden • 80 %",
"Fracht rollt über den Boden • 100 %",
"Wasser bremst am Boden • links außen",
"Wasser bremst am Boden • links",
"Wasser bremst am Boden • Mitte",
"Wasser bremst am Boden • rechts",
"Wasser bremst am Boden • rechts außen",
"Sog zum Schacht • links außen",
"Sog zum Schacht • links",
"Sog zum Schacht • Mitte",
"Sog zum Schacht • rechts",
"Sog zum Schacht • rechts außen",
"Stege katapultieren • Steg 1",
"Stege katapultieren • Steg 3",
"Stege katapultieren • Steg 2",
"Stege katapultieren • Steg 1",
"Stege katapultieren • Steg 2",
"Extra-Lieferung • links außen",
"Extra-Lieferung • links",
"Extra-Lieferung • Mitte",
"Extra-Lieferung • rechts",
"Extra-Lieferung • rechts außen",
"Finale entlädt sich • links außen",
"Finale entlädt sich • links",
"Finale entlädt sich • Mitte",
"Finale entlädt sich • rechts",
"Finale entlädt sich • rechts außen",
"Stressabbau am Automaten • links außen",
"Stressabbau am Automaten • links",
"Stressabbau am Automaten • Mitte",
"Stressabbau am Automaten • rechts",
"Stressabbau am Automaten • rechts außen",
"Pixelwolke • links außen",
"Pixelwolke • links",
"Pixelwolke • Mitte",
"Pixelwolke • rechts",
"Pixelwolke • rechts außen",
"Schnellzug trifft am Boden • 20 %",
"Schnellzug trifft am Boden • 40 %",
"Schnellzug trifft am Boden • 60 %",
"Schnellzug trifft am Boden • 80 %",
"Schnellzug trifft am Boden • 100 %",
"Fahrstuhl • Steg 1",
"Fahrstuhl • Steg 3",
"Fahrstuhl • Steg 2",
"Fahrstuhl • Steg 1",
"Fahrstuhl • Steg 2",
"Böen nach rechts • 20 %",
"Böen nach rechts • 40 %",
"Böen nach rechts • 60 %",
"Böen nach rechts • 80 %",
"Böen nach rechts • 100 %",
"Versetzung zum Schalter • links außen",
"Versetzung zum Schalter • links",
"Versetzung zum Schalter • Mitte",
"Versetzung zum Schalter • rechts",
"Versetzung zum Schalter • rechts außen",
"Druck von unten • links außen",
"Druck von unten • links",
"Druck von unten • Mitte",
"Druck von unten • rechts",
"Druck von unten • rechts außen",
"Finalbonus auf dem Steg • Steg 1",
"Finalbonus auf dem Steg • Steg 3",
"Finalbonus auf dem Steg • Steg 2",
"Finalbonus auf dem Steg • Steg 1",
"Finalbonus auf dem Steg • Steg 2",
"Heißer Boden • links außen",
"Heißer Boden • links",
"Heißer Boden • Mitte",
"Heißer Boden • rechts",
"Heißer Boden • rechts außen",
"Weniger Schwerkraft • 20 %",
"Weniger Schwerkraft • 40 %",
"Weniger Schwerkraft • 60 %",
"Weniger Schwerkraft • 80 %",
"Weniger Schwerkraft • 100 %",
"Schild am Schalter • links außen",
"Schild am Schalter • links",
"Schild am Schalter • Mitte",
"Schild am Schalter • rechts",
"Schild am Schalter • rechts außen",
"Füße frieren fest • links außen",
"Füße frieren fest • links",
"Füße frieren fest • Mitte",
"Füße frieren fest • rechts",
"Füße frieren fest • rechts außen",
"Querschläger von beiden Seiten • 20 %",
"Querschläger von beiden Seiten • 40 %",
"Querschläger von beiden Seiten • 60 %",
"Querschläger von beiden Seiten • 80 %",
"Querschläger von beiden Seiten • 100 %",
"Zwei Briefkaskaden kreuzen die Spur • Spur 1",
"Zwei Briefkaskaden kreuzen die Spur • Spur 2",
"Zwei Briefkaskaden kreuzen die Spur • Spur 3",
"Zwei Briefkaskaden kreuzen die Spur • Spur 4",
"Zwei Briefkaskaden kreuzen die Spur • Spur 5",
"Sprühnebel schiebt abwechselnd nach rechts und links • Spur 1",
"Sprühnebel schiebt abwechselnd nach rechts und links • Spur 2",
"Sprühnebel schiebt abwechselnd nach rechts und links • Spur 3",
"Sprühnebel schiebt abwechselnd nach rechts und links • Spur 4",
"Sprühnebel schiebt abwechselnd nach rechts und links • Spur 5",
"Wer im Feld springt, erhält Bonusenergie • Spur 1",
"Wer im Feld springt, erhält Bonusenergie • Spur 2",
"Wer im Feld springt, erhält Bonusenergie • Spur 3",
"Wer im Feld springt, erhält Bonusenergie • Spur 4",
"Wer im Feld springt, erhält Bonusenergie • Spur 5",
"Außerhalb der Zone sinkt die Energie • Spur 1",
"Außerhalb der Zone sinkt die Energie • Spur 2",
"Außerhalb der Zone sinkt die Energie • Spur 3",
"Außerhalb der Zone sinkt die Energie • Spur 4",
"Außerhalb der Zone sinkt die Energie • Spur 5",
"Wer blockt, bekommt Stressabzug • Spur 1",
"Wer blockt, bekommt Stressabzug • Spur 2",
"Wer blockt, bekommt Stressabzug • Spur 3",
"Wer blockt, bekommt Stressabzug • Spur 4",
"Wer blockt, bekommt Stressabzug • Spur 5",
"Kurz nach oben, dann sanft abwärts • Spur 1",
"Kurz nach oben, dann sanft abwärts • Spur 2",
"Kurz nach oben, dann sanft abwärts • Spur 3",
"Kurz nach oben, dann sanft abwärts • Spur 4",
"Kurz nach oben, dann sanft abwärts • Spur 5",
"Bleib in Bewegung, sonst folgt ein Anruf • Spur 1",
"Bleib in Bewegung, sonst folgt ein Anruf • Spur 2",
"Bleib in Bewegung, sonst folgt ein Anruf • Spur 3",
"Bleib in Bewegung, sonst folgt ein Anruf • Spur 4",
"Bleib in Bewegung, sonst folgt ein Anruf • Spur 5",
"Kaffee vom Himmel, Post von unten • Spur 1",
"Kaffee vom Himmel, Post von unten • Spur 2",
"Kaffee vom Himmel, Post von unten • Spur 3",
"Kaffee vom Himmel, Post von unten • Spur 4",
"Kaffee vom Himmel, Post von unten • Spur 5",
"Dicht an der Spur spannt sich die Schlange • Spur 1",
"Dicht an der Spur spannt sich die Schlange • Spur 2",
"Dicht an der Spur spannt sich die Schlange • Spur 3",
"Dicht an der Spur spannt sich die Schlange • Spur 4",
"Dicht an der Spur spannt sich die Schlange • Spur 5",
"In der Luft sinkt dein Stress • Spur 1",
"In der Luft sinkt dein Stress • Spur 2",
"In der Luft sinkt dein Stress • Spur 3",
"In der Luft sinkt dein Stress • Spur 4",
"In der Luft sinkt dein Stress • Spur 5",
"Geschosse verlieren im Feld Tempo • Spur 1",
"Geschosse verlieren im Feld Tempo • Spur 2",
"Geschosse verlieren im Feld Tempo • Spur 3",
"Geschosse verlieren im Feld Tempo • Spur 4",
"Geschosse verlieren im Feld Tempo • Spur 5",
"Der Boden federt im Takt • Spur 1",
"Der Boden federt im Takt • Spur 2",
"Der Boden federt im Takt • Spur 3",
"Der Boden federt im Takt • Spur 4",
"Der Boden federt im Takt • Spur 5",
"Die Spur versetzt dich auf die andere Seite • Spur 1",
"Die Spur versetzt dich auf die andere Seite • Spur 2",
"Die Spur versetzt dich auf die andere Seite • Spur 3",
"Die Spur versetzt dich auf die andere Seite • Spur 4",
"Die Spur versetzt dich auf die andere Seite • Spur 5",
"Kürzere Erholungszeit nach Schlägen • Spur 1",
"Kürzere Erholungszeit nach Schlägen • Spur 2",
"Kürzere Erholungszeit nach Schlägen • Spur 3",
"Kürzere Erholungszeit nach Schlägen • Spur 4",
"Kürzere Erholungszeit nach Schlägen • Spur 5",
"Briefe verlassen die Spur in Gegenrichtung • Spur 1",
"Briefe verlassen die Spur in Gegenrichtung • Spur 2",
"Briefe verlassen die Spur in Gegenrichtung • Spur 3",
"Briefe verlassen die Spur in Gegenrichtung • Spur 4",
"Briefe verlassen die Spur in Gegenrichtung • Spur 5",
"Die Stege ziehen dich Richtung Mitte • Spur 1",
"Die Stege ziehen dich Richtung Mitte • Spur 2",
"Die Stege ziehen dich Richtung Mitte • Spur 3",
"Die Stege ziehen dich Richtung Mitte • Spur 4",
"Die Stege ziehen dich Richtung Mitte • Spur 5",
"Fliegende Pakete prallen aus den Ecken • Spur 1",
"Fliegende Pakete prallen aus den Ecken • Spur 2",
"Fliegende Pakete prallen aus den Ecken • Spur 3",
"Fliegende Pakete prallen aus den Ecken • Spur 4",
"Fliegende Pakete prallen aus den Ecken • Spur 5",
"Links Energie, rechts Erholung • Spur 1",
"Links Energie, rechts Erholung • Spur 2",
"Links Energie, rechts Erholung • Spur 3",
"Links Energie, rechts Erholung • Spur 4",
"Links Energie, rechts Erholung • Spur 5",
"Im Feld angreifen bringt Bonusenergie • Spur 1",
"Im Feld angreifen bringt Bonusenergie • Spur 2",
"Im Feld angreifen bringt Bonusenergie • Spur 3",
"Im Feld angreifen bringt Bonusenergie • Spur 4",
"Im Feld angreifen bringt Bonusenergie • Spur 5",
"Blocken nahe der Spur spendet einen Schild • Spur 1",
"Blocken nahe der Spur spendet einen Schild • Spur 2",
"Blocken nahe der Spur spendet einen Schild • Spur 3",
"Blocken nahe der Spur spendet einen Schild • Spur 4",
"Blocken nahe der Spur spendet einen Schild • Spur 5",
"Bodenwelle zieht zur Spur • Spur 1",
"Bodenwelle zieht zur Spur • Spur 2",
"Bodenwelle zieht zur Spur • Spur 3",
"Bodenwelle zieht zur Spur • Spur 4",
"Bodenwelle zieht zur Spur • Spur 5",
"Wer nah dran ist, erhält eine Tasse • Spur 1",
"Wer nah dran ist, erhält eine Tasse • Spur 2",
"Wer nah dran ist, erhält eine Tasse • Spur 3",
"Wer nah dran ist, erhält eine Tasse • Spur 4",
"Wer nah dran ist, erhält eine Tasse • Spur 5",
"Tintenwolke verdunkelt Figuren • Spur 1",
"Tintenwolke verdunkelt Figuren • Spur 2",
"Tintenwolke verdunkelt Figuren • Spur 3",
"Tintenwolke verdunkelt Figuren • Spur 4",
"Tintenwolke verdunkelt Figuren • Spur 5",
"Geschosse beschleunigen im Feld • Spur 1",
"Geschosse beschleunigen im Feld • Spur 2",
"Geschosse beschleunigen im Feld • Spur 3",
"Geschosse beschleunigen im Feld • Spur 4",
"Geschosse beschleunigen im Feld • Spur 5",
"Im Fallen seitlich gleiten • Spur 1",
"Im Fallen seitlich gleiten • Spur 2",
"Im Fallen seitlich gleiten • Spur 3",
"Im Fallen seitlich gleiten • Spur 4",
"Im Fallen seitlich gleiten • Spur 5",
"Sternförmiger Paketstoß • Spur 1",
"Sternförmiger Paketstoß • Spur 2",
"Sternförmiger Paketstoß • Spur 3",
"Sternförmiger Paketstoß • Spur 4",
"Sternförmiger Paketstoß • Spur 5",
"Tiefdruck beschleunigt den Fall • Spur 1",
"Tiefdruck beschleunigt den Fall • Spur 2",
"Tiefdruck beschleunigt den Fall • Spur 3",
"Tiefdruck beschleunigt den Fall • Spur 4",
"Tiefdruck beschleunigt den Fall • Spur 5",
"Stege laden das Finale auf • Spur 1",
"Stege laden das Finale auf • Spur 2",
"Stege laden das Finale auf • Spur 3",
"Stege laden das Finale auf • Spur 4",
"Stege laden das Finale auf • Spur 5",
"Am Boden hebt Blocken die Bremse auf • Spur 1",
"Am Boden hebt Blocken die Bremse auf • Spur 2",
"Am Boden hebt Blocken die Bremse auf • Spur 3",
"Am Boden hebt Blocken die Bremse auf • Spur 4",
"Am Boden hebt Blocken die Bremse auf • Spur 5",
"Zwei Briefwellen kehren zur Mitte zurück • Spur 1",
"Zwei Briefwellen kehren zur Mitte zurück • Spur 2",
"Zwei Briefwellen kehren zur Mitte zurück • Spur 3",
"Zwei Briefwellen kehren zur Mitte zurück • Spur 4",
"Zwei Briefwellen kehren zur Mitte zurück • Spur 5",
    "Das Pendel feuert Briefe • 1",
    "Das Pendel feuert Briefe • 2",
    "Das Pendel feuert Briefe • 3",
    "Das Pendel feuert Briefe • 4",
    "Das Pendel feuert Briefe • 5",
    "Kühle Luft drückt nach unten • 1",
    "Kühle Luft drückt nach unten • 2",
    "Kühle Luft drückt nach unten • 3",
    "Kühle Luft drückt nach unten • 4",
    "Kühle Luft drückt nach unten • 5",
    "Gegenläufige Briefpaare • 1",
    "Gegenläufige Briefpaare • 2",
    "Gegenläufige Briefpaare • 3",
    "Gegenläufige Briefpaare • 4",
    "Gegenläufige Briefpaare • 5",
    "Die Akten kreisen um den Schacht • 1",
    "Die Akten kreisen um den Schacht • 2",
    "Die Akten kreisen um den Schacht • 3",
    "Die Akten kreisen um den Schacht • 4",
    "Die Akten kreisen um den Schacht • 5",
    "Blocken lädt das Finale • 1",
    "Blocken lädt das Finale • 2",
    "Blocken lädt das Finale • 3",
    "Blocken lädt das Finale • 4",
    "Blocken lädt das Finale • 5",
    "Neue Pakete per Express • 1",
    "Neue Pakete per Express • 2",
    "Neue Pakete per Express • 3",
    "Neue Pakete per Express • 4",
    "Neue Pakete per Express • 5",
    "Landung federt dich ab • 1",
    "Landung federt dich ab • 2",
    "Landung federt dich ab • 3",
    "Landung federt dich ab • 4",
    "Landung federt dich ab • 5",
    "Achtung vor dem gelben Blitz • 1",
    "Achtung vor dem gelben Blitz • 2",
    "Achtung vor dem gelben Blitz • 3",
    "Achtung vor dem gelben Blitz • 4",
    "Achtung vor dem gelben Blitz • 5",
    "Rutschende Post rollt zurück • 1",
    "Rutschende Post rollt zurück • 2",
    "Rutschende Post rollt zurück • 3",
    "Rutschende Post rollt zurück • 4",
    "Rutschende Post rollt zurück • 5",
    "Kaffee vom Dach • 1",
    "Kaffee vom Dach • 2",
    "Kaffee vom Dach • 3",
    "Kaffee vom Dach • 4",
    "Kaffee vom Dach • 5",
    "Euer Schutz läuft schneller ab • 1",
    "Euer Schutz läuft schneller ab • 2",
    "Euer Schutz läuft schneller ab • 3",
    "Euer Schutz läuft schneller ab • 4",
    "Euer Schutz läuft schneller ab • 5",
    "Sprungkraft aus der Mitte • 1",
    "Sprungkraft aus der Mitte • 2",
    "Sprungkraft aus der Mitte • 3",
    "Sprungkraft aus der Mitte • 4",
    "Sprungkraft aus der Mitte • 5",
    "Die Post fällt schräg • 1",
    "Die Post fällt schräg • 2",
    "Die Post fällt schräg • 3",
    "Die Post fällt schräg • 4",
    "Die Post fällt schräg • 5",
    "Wind wechselt die Richtung • 1",
    "Wind wechselt die Richtung • 2",
    "Wind wechselt die Richtung • 3",
    "Wind wechselt die Richtung • 4",
    "Wind wechselt die Richtung • 5",
    "Der mittlere Steg wippt • 1",
    "Der mittlere Steg wippt • 2",
    "Der mittlere Steg wippt • 3",
    "Der mittlere Steg wippt • 4",
    "Der mittlere Steg wippt • 5",
    "Die Sprinkler verlangsamen den Fall • 1",
    "Die Sprinkler verlangsamen den Fall • 2",
    "Die Sprinkler verlangsamen den Fall • 3",
    "Die Sprinkler verlangsamen den Fall • 4",
    "Die Sprinkler verlangsamen den Fall • 5",
    "Laufen baut Stress ab • 1",
    "Laufen baut Stress ab • 2",
    "Laufen baut Stress ab • 3",
    "Laufen baut Stress ab • 4",
    "Laufen baut Stress ab • 5",
    "Richtungswechsel im Flug • 1",
    "Richtungswechsel im Flug • 2",
    "Richtungswechsel im Flug • 3",
    "Richtungswechsel im Flug • 4",
    "Richtungswechsel im Flug • 5",
    "Eine Prämie auf dem Steg • 1",
    "Eine Prämie auf dem Steg • 2",
    "Eine Prämie auf dem Steg • 3",
    "Eine Prämie auf dem Steg • 4",
    "Eine Prämie auf dem Steg • 5",
    "Ein Fächer aus Umschlägen • 1",
    "Ein Fächer aus Umschlägen • 2",
    "Ein Fächer aus Umschlägen • 3",
    "Ein Fächer aus Umschlägen • 4",
    "Ein Fächer aus Umschlägen • 5",
    "Die Füße werden pixelig • 1",
    "Die Füße werden pixelig • 2",
    "Die Füße werden pixelig • 3",
    "Die Füße werden pixelig • 4",
    "Die Füße werden pixelig • 5",
    "Erholung im Stand • 1",
    "Erholung im Stand • 2",
    "Erholung im Stand • 3",
    "Erholung im Stand • 4",
    "Erholung im Stand • 5",
    "Freie Fahrt nach links • 1",
    "Freie Fahrt nach links • 2",
    "Freie Fahrt nach links • 3",
    "Freie Fahrt nach links • 4",
    "Freie Fahrt nach links • 5",
    "Alarm im rechten Feld • 1",
    "Alarm im rechten Feld • 2",
    "Alarm im rechten Feld • 3",
    "Alarm im rechten Feld • 4",
    "Alarm im rechten Feld • 5",
    "Starker Auftrieb am Rand • 1",
    "Starker Auftrieb am Rand • 2",
    "Starker Auftrieb am Rand • 3",
    "Starker Auftrieb am Rand • 4",
    "Starker Auftrieb am Rand • 5",
    "Ab in die Mitte • 1",
    "Ab in die Mitte • 2",
    "Ab in die Mitte • 3",
    "Ab in die Mitte • 4",
    "Ab in die Mitte • 5",
    "Schnellere Erholung beim Sprint • 1",
    "Schnellere Erholung beim Sprint • 2",
    "Schnellere Erholung beim Sprint • 3",
    "Schnellere Erholung beim Sprint • 4",
    "Schnellere Erholung beim Sprint • 5",
    "Ein Brief fällt auf den Gehweg • 1",
    "Ein Brief fällt auf den Gehweg • 2",
    "Ein Brief fällt auf den Gehweg • 3",
    "Ein Brief fällt auf den Gehweg • 4",
    "Ein Brief fällt auf den Gehweg • 5",
    "Der Boden wechselt das Tempo • 1",
    "Der Boden wechselt das Tempo • 2",
    "Der Boden wechselt das Tempo • 3",
    "Der Boden wechselt das Tempo • 4",
    "Der Boden wechselt das Tempo • 5",
    "Bonus auf der oberen Plattform • 1",
    "Bonus auf der oberen Plattform • 2",
    "Bonus auf der oberen Plattform • 3",
    "Bonus auf der oberen Plattform • 4",
    "Bonus auf der oberen Plattform • 5",
    "Wer blockt, heilt Stress • 1",
    "Wer blockt, heilt Stress • 2",
    "Wer blockt, heilt Stress • 3",
    "Wer blockt, heilt Stress • 4",
    "Wer blockt, heilt Stress • 5",
    "Seitliche Ablage unter Beschuss • 1",
    "Seitliche Ablage unter Beschuss • 2",
    "Seitliche Ablage unter Beschuss • 3",
    "Seitliche Ablage unter Beschuss • 4",
    "Seitliche Ablage unter Beschuss • 5",
    "Nicht in der Kontrollspur stehen • 1",
    "Nicht in der Kontrollspur stehen • 2",
    "Nicht in der Kontrollspur stehen • 3",
    "Nicht in der Kontrollspur stehen • 4",
    "Nicht in der Kontrollspur stehen • 5",
    "Kurzer Schutz beim Anlauf • 1",
    "Kurzer Schutz beim Anlauf • 2",
    "Kurzer Schutz beim Anlauf • 3",
    "Kurzer Schutz beim Anlauf • 4",
    "Kurzer Schutz beim Anlauf • 5",
    "Zwei Pakete aus dem Boden • 1",
    "Zwei Pakete aus dem Boden • 2",
    "Zwei Pakete aus dem Boden • 3",
    "Zwei Pakete aus dem Boden • 4",
    "Zwei Pakete aus dem Boden • 5",
    "Wind auf den Stegen • 1",
    "Wind auf den Stegen • 2",
    "Wind auf den Stegen • 3",
    "Wind auf den Stegen • 4",
    "Wind auf den Stegen • 5",
    "Teleport bei Bodenberührung • 1",
    "Teleport bei Bodenberührung • 2",
    "Teleport bei Bodenberührung • 3",
    "Teleport bei Bodenberührung • 4",
    "Teleport bei Bodenberührung • 5",
    "Bassstoß am Boden • 1",
    "Bassstoß am Boden • 2",
    "Bassstoß am Boden • 3",
    "Bassstoß am Boden • 4",
    "Bassstoß am Boden • 5",
    "Luftpost in Wellen • 1",
    "Luftpost in Wellen • 2",
    "Luftpost in Wellen • 3",
    "Luftpost in Wellen • 4",
    "Luftpost in Wellen • 5",
    "Stressabbau am linken Rand • 1",
    "Stressabbau am linken Rand • 2",
    "Stressabbau am linken Rand • 3",
    "Stressabbau am linken Rand • 4",
    "Stressabbau am linken Rand • 5"};
static_assert(std::size(events)==600&&std::size(eventInfo)==600);

const string pops[]={"ZACK!","WUMMS!","KLATSCH!","PORTO!"};
struct Fighter {
    int k=0,mode=0,hp=3,stress=0,face=1,jumps=2,ground=-1;
    float x=0,y=0,vx=0,vy=0;
    int stun=0,inv=0,wait=0,cd=0,attack=0,move=0,mask=0,roll=0,block=0,buff=-1,btime=0;
    int charge=0,strength=0,last=-1,credit=0,super=0,chain=0,combo=0,glitch=0;
    bool guarding=false,rescue=true,respawnGuard=false;
    unsigned mind=0;int nextThink=0;
    int form=0,formTime=0,ideTime=0;
    int wall=0,parry=0,held=0,shieldTime=0,debugTime=0,fieldX=0,fieldY=0;
    int stance=0,styleTime=0,joined=0,copy=-1,borrowed=-1;
    int grapple=-1,grip=0,dodge=0;
    int compiler=0,cmd=0,skillMode=0,finishMode=0,passiveId=-1;
    int wallRun=0,ledge=0,copyTime=0,pixelTime=0,debugBoxes=0,godTime=0;
    int latch=-1,climb=0,breakTime=0,assistTime=0,lastLoss=0,lastLossTick=-500;
    int drain=0,airChain=0,airClock=0,lastThreat=-1,revengeTime=0,dropDir=0;
    int tandem=0,rebuild=0,captured=0,precharge=0,bluescreen=0,branchTime=0,branchX=0,branchY=0;
    int flinch=0,fatigue=0,phasing=0,wriggle=0,drainedBy=-1,catchTime=0,burstCharge=0;
    Keys ai;
    int combatStyle=0; // 0 legacy, 1 pressure, 2 tactical. Local duels only.
    bool koFocus=false;
    int lastImpact=0;
    PendingAction intent{};
    int inputNote=0,inputFrame=-1000,inputAction=0;

};
struct Missile {float x,y,vx,vy;int owner,life,kind,mask=0;unsigned serial=0;int origin=0;};
struct FX {float x,y,vx,vy;C color;int life;string msg;};
struct Pickup {float x=0,y=0;int id=-1,life=0;} drop;
vector<Missile> shots;
vector<FX> fx;
int slot[]={0,1,2,3},mode[]={1,3,0,0}; // off, keyboard 1/2, computer, pads 1-4
string modes[]={"Aus","Tastatur 1","Tastatur 2","Computer","Pad 1","Pad 2","Pad 3","Pad 4","Online"};
Fighter p[4];
bool cpuShow=false;
int autoNext=0;
bool onlyBots(){
    return std::all_of(p,p+4,[](auto& f){return !f.mode||f.mode==3;});
}

int frame=0,winner=-1,shake=0,ev=-1,evTime=0,nextEvent=0,slow=0;
#include "regeln.hpp"
bool chaosActive(int id){return ev==id&&evTime>0&&evTime<=330;}
int belt(){if(rule==DeskGames||!opt.hazards)return 0;if(stage==20)return run.props[2]?0:2;if(chaosActive(22))return 3;return stage==0||stage==4?((frame/360)%2?-1:1)*(stage==4?2:1):0;}
bool active(int i){return p[i].hp>0 && !p[i].wait;}
int gift(const Fighter& f,int trait){
    if(!opt.modern||f.passiveId<0||f.passiveId>=castSize)return 0;
    const auto& g=talent::kits[f.passiveId];
    return g.trait==trait?g.rank:0;
}
int living(){int n=0;for(auto& f:p) n+=f.hp>0;return n;}
#include <bit>
#include "funk.hpp"
#include "ereignisse.hpp"
void tone(float from,float end,float sec,float gain=.13f);
void burst(float x,float y,C color,string msg="",int count=12){
    if(!msg.empty())fx.push_back({x,y-32,0,-70,color,48,msg});
    for(int j=0;j<count;j++){
        float a=paint(628)*.01f,v=70+paint(340);
        fx.push_back({x,y,cos(a)*v,sin(a)*v-100,j%3?color:milk,12+paint(22),""});
    }
}
std::array<int,4> spawnPoint{0,1,2,3};
void chooseSpawnPoints(){
    spawnPoint={0,1,2,3};
#ifdef EPOST_LAB
    if(labFixedStarts)return;
#endif
    if(opt.rule!=Classic&&opt.rule!=Clocked&&opt.rule!=Collect)return;
    for(int i=0;i<4;i++)if(!lineup(i))return;
    // Keep the four physical starts and their respawns together. No draws from the gameplay stream.
    std::mt19937 draw(roundKey);
    for(int j=3;j>0;--j)std::swap(spawnPoint[j],spawnPoint[std::uniform_int_distribution<int>(0,j)(draw)]);
}
// Reaction and recognition use sampled visible movement only. The first three
// levels keep the original schedules, important for existing practice replays.
constexpr int decisionPeriod[]={16,8,5,24,12,7,4,6,5,4,6,5,5,4,3,
    3,
    3,2,2,2};
constexpr unsigned shieldOdds[]={8,5,2,12,7,4,2,3,2,2,3,3,2,2,2,
    2,
    2,2,2,2};
struct Habit {
    int last=0,repeats=0,seen=-300;
    void observe(int move,int now){
        if(now-seen>180)repeats=0;
        if(!move){last=0;return;}
        if(move==last)return;
        if(move==1||move==14)repeats=min(4,repeats+1);
        else repeats=max(0,repeats-2);
        seen=now;last=move;
    }
};
Habit patterns[4][4];
struct LocationHistory {
    struct Spot {float x,y;int face,stress;};
    std::array<Spot,180> path{};
    unsigned count=0;
    void sample(const Fighter& f){path[count++%path.size()]={f.x,f.y,f.face,f.stress};}
    Spot previous()const{return path[count%path.size()];}
};
LocationHistory locations[4];
void spawn(int i,bool first){
    locations[i].count=0;
    for(int j=0;j<4;j++){patterns[i][j]={};patterns[j][i]={};}
    auto& f=p[i]; int life=first?opt.lives:f.hp,m=lineup(i),k=slot[i];
    int meter=first?0:f.super;
    int initial=life;setupPlayer(i,m,k,initial);
    bool resume=!first&&f.k==k;
    int art=resume?f.skillMode:0,finish=resume?f.finishMode:0;
    int build=resume?f.compiler:0,cmd=resume?f.cmd:0;
    int priorStyle=first?0:f.combatStyle;bool priorFocus=!first&&f.koFocus;
    f={};f.combatStyle=priorStyle;f.koFocus=priorFocus;f.k=k;f.mode=m;f.hp=m?(first?initial:life):0;f.super=meter;
    if(opt.modern){
        f.passiveId=k;
        if(!cpuShow&&m>0&&m!=3&&m!=8){
            const auto& look=wardrobe::looks[k];
            if(!resume){art=look.skillMode;finish=look.finishMode;}
            if(look.passiveId>=0)f.passiveId=look.passiveId;
        }
        f.skillMode=art;f.finishMode=finish;f.compiler=build;f.cmd=cmd;
        if(!first)if(int rank=gift(f,9))f.super=min(100,f.super+1+rank*2);
    }
    int point=spawnPoint[i];
    float start[]={384,896};
    f.x=first?(point<2?start[point]:decks[3].x+decks[3].w*(point==2?.25f:.75f)):600+point*26;
    if(first&&stage==6&&point>=2)f.x=clamp(f.x,decks[3].x+15,decks[3].x+decks[3].w-15);
    f.y=first?(point<2?535:decks[3].y):115;
    if(first&&rule==DeskGames){
        constexpr float lanes[]={384,896,510,770};
        f.x=lanes[point];f.y=535;
        int sport=run.shift.room.index;
        if(sport==11){
            // Assign lanes by a seeded draw over entrants, independent of slot order.
            // No consumption of the match RNG. Duplicate roles use distinct lanes.
            auto ticket=[](int j){return scramble(roundKey^unsigned(slot[j]+1)*2654435761u);};
            int lane=0;
            for(int j=0;j<4;j++)if(lineup(j))
                lane+=ticket(j)<ticket(i)||(ticket(j)==ticket(i)&&j<i);
            f.x=lanes[lane];
        }
        if(sport==2)f.x=640;
        if(sport==1||sport==8)f.x=lanes[point%2];
    }
    f.mind=scramble(roundKey^unsigned(f.x*32+f.y*1024+k*72331)^unsigned(frame));
    f.nextThink=max(frame,0)+1+int(f.mind%unsigned(decisionPeriod[opt.difficulty]));
    f.face=f.x>640?-1:1;f.inv=first?0:84;f.respawnGuard=!first;
    f.ground=first?(point<2||rule==DeskGames?0:3):-1;
}
bool testBench=false;
namespace academy {void start();}
int skillsUsed[4]{},coffeeCups[4]{},firstOut[4]{},maximumStress[4]{};
void begin(){
    for(int i=0;i<4;i++)skillsUsed[i]=coffeeCups[i]=firstOut[i]=maximumStress[i]=0;
    roundKey=rng();paintSeed=roundKey;
    autoNext=0;
    scene=Round;frame=-150;winner=-1;shake=evTime=slow=0;ev=-1;nextEvent=690;
    shots.clear();fx.clear();drop={};configure();chooseSpawnPoints();
    radio::reset();council::reset();radio::add(opt.rule==Tour?orders[chapter]:rule==Chief?"Achtung. Der Chef kommt!":rule==Targets?"Zehn Briefe. Die Zeit läuft!":"Alle an die Arbeit!",2,250);
    for(int i=0;i<4;i++) spawn(i,true);
    if(rule==Chief)run.chief.action=rnd(3);
    desk::reset();academy::start();
    if(rule==Practice&&onlyBots())run.dummy=false;
}
namespace technique {
constexpr int Drag=26,Right=27,Undo=28,Manager=29,Blue=30,Compile=31;
enum SkillId {Copy=44,Close,Git,Firewall,Stack,Leak,Debug,Merge,Build,IDE,
              Upper,Dive,Side,AirFront,AirUp,AirDown,Riposte,Held,Grip,Pair,
              ArtA=79,ArtB,ArtC,Encore,Tool=83,God=93,Ground,WallRun,Ledge,Free,Save,Smash,Clash,AirCombo, NewRole=102, RollCut=118, Rebuild, DoubleMouse, Relocate, Clone, Rewind, Interrupt, FreezeScreen, Branch, Beard};
}
#include "lehrgang.hpp"
#include "lernstand.hpp"
#include "figurenki.hpp"
#include "kontakte.hpp"
bool frontArc(int move,bool grab){
    return move==1||move==14||move==technique::Drag||move==technique::Manager||
           move==technique::Side||move==technique::AirFront||move==technique::Riposte||grab;
}
void wave(int i,float radius,int damage,int power,bool up=false,bool grab=false){
    if(preparing){zones.push_back({i,radius,damage,power,up,grab});return;}
    if(rule==Sandbox)radius*=.70f+.30f*run.shift.custom.scale;
    auto& f=p[i];
    bool front=frontArc(f.move,grab);
    objectiveHit(i,f.x+(front?f.face*radius*.4f:0),f.y-48,front?radius*.65f:radius,up?126:82,damage,f.mask);
    for(int j=0;j<4;j++) if(enemy(i,j) && active(j) && !(f.mask&(1<<j))){
        float dx=p[j].x-f.x,dy=p[j].y-f.y;
        if(abs(dx)<=radius && abs(dy)<(up?126:82) && (!front||dx*f.face>=-18)){
            hit(j,grab?-f.face:dx==0?f.face:sign(dx),damage,power,up,i,grab);f.mask|=1<<j;
        }
    }
}
void collect(int i){
    if(drop.id==0){coffeeCups[i]++;academy::coffee(i);}
    if(academy::tracking&&academy::human(i)&&drop.id>=0&&drop.id<10)++academy::pending[academy::Pickup+drop.id];
    run.stats[i].goods++;
    if(int rank=gift(p[i],8))p[i].super=min(100,p[i].super+1+rank);
    if(drop.id==0)if(int rank=gift(p[i],0))p[i].stress=max(0,p[i].stress-3-rank);
    auto& f=p[i];int id=drop.id;drop.id=-1;
    burst(f.x,f.y-80,gold,items[id]);tone(480,1050,.16f);
    switch(id){
        case 1:case 4:f.stress=max(0,f.stress-(id==1?20:40));break;
        case 2:f.inv=210;f.respawnGuard=false;break;
        case 5:desk::start(i,desk::Object);f.mask=0;f.move=0;wave(i,260,14,115);break;
        case 6:desk::start(i,desk::Object);f.vx=f.face*970;f.attack=26;f.move=2;f.mask=0;f.cd=44;break;
        case 8:for(int d:{-1,1})shots.push_back({f.x,f.y-45,d*570.f,0,i,72,1});break;
        case 9:f.vy=-1090;f.ground=-1;f.jumps=2;break;
        default:f.buff=id;f.btime=id==7?720:420;break;
    }
}
void eventStart(){
#ifdef EPOST_LAB
    labEvents++;
#endif
    const string lines[]={"Papierstau! Fach drei bitte öffnen.","Achtung, Schichtwechsel!","Heute machen wir länger.","Der Bus fährt gleich!"};
    radio::add(ev<4?lines[ev]:events[ev]+". "+eventInfo[ev],3,110);
    if(ev==1){
        vector<int> ids;
        for(int i=0;i<4;i++)if(active(i))ids.push_back(i);
        std::sort(ids.begin(),ids.end(),physicalLess);
        for(size_t j=1;j<ids.size();j++){
            auto &a=p[ids[j-1]],&b=p[ids[j]];
            std::swap(a.x,b.x);std::swap(a.y,b.y);a.ground=b.ground=-1;
            burst(a.x,a.y-50,gold);
        }
    } else if(ev==2) for(auto& f:p) if(f.hp)f.stress=min(999,f.stress+25);
    tone(650,225,.32f);
}
// Shared by collision, approach decisions and the visible sweep.
struct SpinAttack { int radius,damage,power; };
constexpr SpinAttack keySpin{105,19,113}, mopFlip{118,16,124};

// Projectile travel uses the same launch speeds and lifetimes as the move itself.
struct PathSpec{float speed;int life;};
constexpr float shelfSpeedScale=.84f;
constexpr PathSpec pathSpec[]={{680,15},{0,21},{630,72},{0,21},{742,55},{410,21},{460,114},{571,57},{566,39},{0,21},{735,46},
    {645,39},{0,21},{0,21},{480,54},{565,38},{0,21},{525,42},{480,36},{640,21},{615,37},
    {615,40},{0,21},{0,21},{638,47},{585,32},{630,40},{575,37},{456,45},{0,21},{643,41},{0,21},{620,43},
    {0,21},{634,38},{708,35},{0,21},{611,44},{713,44},{0,21},{659,37},{0,21},{648,40},{634,36},{670,36},{540,39},{0,21},{597,41},
    {617,34},{524,35},{680,36},{572,37},{645,38},{690,39},{592,34},{663,35},{578,36},{778,37},{628,38},{542,39},{601,34},{682,35},{599,36},{535,37},
    {580,31}, {641,40}, {564,33}, {634,36}, {702,43}, {867,28}, {533,32}, {675,40}, {632,29}, {540,35}, {632,48}, {578,32}, {579,41}, {664,32}, {551,34}, {695,41},
    {595,31},{636,36},{677,41},{718,35},{621,40},{662,34},{703,39},{606,33},{647,38},{688,32},{729,37},{632,31},{673,36},{714,41},{617,35},{658,40},{699,34},{602,39},{643,33},{684,38}};
static_assert(std::size(pathSpec)==castSize);
bool canSpecial(const Fighter& f,float dx,float dy,float vx){
    float gap=abs(dx);auto q=pathSpec[f.k];
    // Both shelf projectiles use a reduced speed. Keep the existing lead
    // heuristic, but reject targets out of reach even at the last tick.
    if(f.k==89&&gap>=42.f+max(0.f,q.speed*shelfSpeedScale-sign(dx)*vx)*q.life*dt)return false;
    switch(f.k){
        case 0:return gap<73+q.speed*q.life*dt&&f.x+sign(dx)*160>170&&f.x+sign(dx)*160<1110;
        case 1:return gap<keySpin.radius;
        case 3:return gap<14*13;
        case 5:return gap<mopFlip.radius&&dy<35;
        case 9:return abs(gap-135)<106;
        case 12:return gap<115;
        case 13:return gap<135;
        case 14:return gap<275;
        case 16:return gap<124;
        case 22:return gap<138;
        case 23:return gap<128;
        case 29:return gap<164;
        case 31:return gap<154;
        case 33:return gap<152;
        case 36:return gap<133;
        case 39:return gap<119;
        case 41:return gap<157;
        case 46:return gap<140;
        case 49:return gap<121;
        case 50:return gap<186&&f.x+sign(dx)*149>185&&f.x+sign(dx)*149<1095;
        case 51:return gap>38&&gap<221;
        case 56:return gap<126;
        case 59:return gap<169;
        case 60:return gap<118;
        case 63:return gap<161;
        case 64:return gap<177&&f.x+sign(dx)*118>186&&f.x+sign(dx)*118<1094;
        case 66:return gap<163;
        case 70:return gap<136;
        case 72:return gap>74&&gap<183;
        case 73:return gap<136;
        case 75:return gap<146;
        case 77:return gap>103&&gap<246;
        case 78:return gap<164;
        case 19:return gap<200&&f.x+sign(dx)*170>180&&f.x+sign(dx)*170<1100;
    }
    bool returns=f.k==2||f.k==devId;
    float flight=gap/max(1.f,q.speed-sign(dx)*vx);
    if(flight>min(.57f,q.life*dt/(returns?2:1)))return false;
    float height=f.k==6?-425*flight+520*flight*flight:0;
    return abs(dy-height)<(f.k==8?55+185*flight:returns?65:55);
}
Keys bot(int i){
    auto& f=p[i];float best=1e5f;int target=-1;
    if(rule==Practice&&run.dummy&&i==1)return {};
    for(int j=0;j<4;j++)if(enemy(i,j)&&active(j)){
        float d=abs(p[j].x-f.x)+abs(p[j].y-f.y);
        d-=academy::preference(i,j);
        // Stefan follows the current leader unless that would strand him offstage.
        if(f.k==3&&opt.difficulty>=7&&rule!=Collect&&rule!=Targets)
            d-=680.f*p[j].hp+112.f*run.stats[j].kos-1.6f*p[j].stress;
        if(d<best||(d==best&&target>=0&&physicalLess(j,target))){best=d;target=j;}
    }
    Keys keys;
    bool danger=f.x<187||f.x>1093||f.y>545;
    if(opt.modern&&f.k==9&&(opt.difficulty==0||opt.difficulty==3)&&f.ground>=0&&
       ((f.x<255&&f.vx< -85)||(f.x>1025&&f.vx>85))){
        keys.move=sign(640-f.x);return keys;
    }
    if(danger){
        keys.move=sign(640-f.x);
        if(f.vy>-160){keys.jump=f.jumps>0;keys.special=!keys.jump;}
        return keys;
    }
    bool boss=rule==Chief;
    if(target==-1&&!boss&&rule!=Targets&&rule!=Collect)return keys;
    if(target<0)target=i;
    auto& other=p[target];
    float dx=other.x-f.x,dy=other.y-f.y;
    if(boss){dx=run.chief.x-f.x;dy=run.chief.y+45-f.y;}
    if(rule==Targets){dx=run.tx-f.x;dy=run.ty+48-f.y;}
    if(rule==Collect)for(auto c:run.coins){
        float d=abs(c.x-f.x)+abs(c.y+45-f.y);
        if(d<best*1.5f){dx=c.x-f.x;dy=c.y+45-f.y;best=d*.6f;}
    }
    // Slow defensive play prioritises holding ground over a long
    // detour to an item. Every item remains available to every role.
    float detour=f.k==1?.25f:.73f;
    bool chase=drop.id>=0&&rule!=Targets&&(abs(drop.x-f.x)<best*detour||
        (f.k==0&&drop.id==0&&abs(drop.x-f.x)<600)||
        (opt.modern&&opt.difficulty>=7&&talent::temper(f.k)==4&&abs(drop.x-f.x)<336)||
        (academy::favorite(drop.id)&&abs(drop.x-f.x)<398));
    if(chase){dx=drop.x-f.x;dy=drop.y+38-f.y;}
    if(rule==Targets){
        if(abs(dx)>30||dx*f.face<0)keys.move=sign(dx);
        if(dy < -56 && abs(dx)<190 && f.vy>=-90)keys.jump=true;
        if(dy>80 && abs(dx)<107 && f.ground>0){keys.jump=keys.guard=true;keys.move=0;}
        if(abs(dy)<79 && abs(dx)<76 && !f.cd)keys.hit=true;
        return keys;
    }
    int level=opt.difficulty;
    // After two minutes of a stock duel, break prolonged platform loops.
    // Reconsider a moving target sooner and stop chasing distant extras.
    bool pursuit=opt.modern&&rule==Classic&&frame>=7200;
    if(pursuit&&chase){dx=other.x-f.x;dy=other.y-f.y;chase=false;}
    int period=pursuit?min(9,decisionPeriod[level]):decisionPeriod[level];
    bool think=frame>=f.nextThink;
#ifdef EPOST_LAB
    if(labPlan)think=(frame+(labPlan==2?0:labPlan==1?(1-i)*2:i*2))%period==0;
#endif
    if(think){
        auto choose=[&](unsigned channel,unsigned n){return scramble(f.mind^unsigned(frame)*0x9e3779b9U^channel)%n;};
        f.nextThink=frame+period+int(choose(7,5))-2;
#ifdef EPOST_LAB
        if(i<2){labActions[i]++;labActions[2+i]=labActions[2+i]*31+frame;}
#endif
        float gap=abs(dx),speed=roles[f.k].speed;
        bool ledge=f.x<decks[0].x+90||f.x>decks[0].x+decks[0].w-90;
        bool threatened=!boss&&other.attack&&gap<118&&abs(dy)<85;
        auto& pattern=patterns[i][target];
        if(level>=4&&!boss)pattern.observe(other.move,frame);
        f.ai={};
        if(gap>40||dx*f.face<0)f.ai.move=sign(dx);
        if(gap<240&&dy<-70&&f.vy>=-60)f.ai.jump=true;
        if(gap<145&&dy>90&&f.ground>0){f.ai.jump=f.ai.guard=true;f.ai.move=0;}
        if(f.charge){
            f.ai.heavy=!threatened&&gap>100&&f.charge<34;
            f.ai.move=sign(dx);
        }else if(!f.stun&&!f.attack&&!f.cd&&abs(dy)<(boss?125:78)){
            float travel=gap/max(speed,1.f);
            bool line=canSpecial(f,dx,dy,other.vx);
            // A blink without a punish exposes the trainee to a long recovery.
            if(opt.modern&&f.k==9)line=line&&gap<178&&!ledge;
            if(f.super==100&&gap<210)f.ai.special=true;
            else if(!boss&&other.guarding&&gap<62&&level!=0&&level!=3&&dx*f.face>=0){
                f.ai.hit=f.ai.guard=true;f.ai.move=0;
            }else if(threatened&&f.ground>=0&&choose(2,shieldOdds[level])==0){
                f.ai.guard=true;f.ai.move=0;
            }else if(!ledge&&!threatened&&f.ground>=0&&gap>86&&travel<.63f&&
                     (boss||other.stun||dx*other.vx<0)&&choose(3,4)==0)f.ai.heavy=true;
            else if(gap<style[f.k].reach+4&&choose(4,5))f.ai.hit=true;
            else if(line&&choose(5,4)==0)f.ai.special=true;
        }
        // Tactical requests obey the same cooldown, inputs and throw windows.
        // Never consult other controllers, future trajectories or queued attacks.
        if(level>=4&&!boss&&!f.charge&&!f.attack&&!f.stun&&!f.cd&&!f.roll&&abs(dy)<73&&!f.ai.jump){
            constexpr int instinct[]={0,1,2,1,3,2,0,3,3,2,1,0,2,1,3,2,1,3,1,0,3,3,1,0,1,2,0,3,1,2,3,1,3,1,3,0,2,0,3,0,1,1,2,3,0,2,1,2,2,1,0,3,2,3,3,2,2,3,3,1,0,3,2,0,
    0,3,1,2,1,3,2,1,0,2,3,2,3,0,1,2,
    0,3,2,1,0,3,2,1,0,3,2,1,0,3,2,1,0,3,2,1};
            static_assert(std::size(instinct)==castSize);
            bool predicts=pattern.repeats>=2&&frame-pattern.seen<=110&&gap<106;
            if((predicts||threatened)&&f.ground>=0&&!other.guarding&&f.block<53&&
                choose(14,level==6?3:6)<unsigned(instinct[f.k]==1?2:1)){
                f.ai={};f.ai.guard=true;
                if(f.k==devId&&threatened&&f.super<100)f.ai.special=true;
            }else if(!f.ai.hit&&!f.ai.special&&!f.ai.guard&&!f.ai.heavy){
                switch(instinct[f.k]){
                case 0:
                    if(gap<98&&choose(12,3))f.ai.hit=true;
                    break;
                case 1:
                    if(threatened&&f.ground>=0&&f.block<42){f.ai.move=0;f.ai.guard=true;}
                    else if(f.k==devId&&gap>90&&gap<194&&choose(24,4)==0)f.ai.guard=f.ai.special=true;
                    break;
                case 2:
                    if(!ledge&&gap<116&&other.attack&&f.jumps>0&&choose(21,3)==0)f.ai.jump=true;
                    else if(canSpecial(f,dx,dy,other.vx)&&choose(22,4)==0)f.ai.special=true;
                    break;
                case 3:
                    if(gap>100&&canSpecial(f,dx,dy,other.vx)&&choose(18,3)==0)f.ai.special=true;
                    if(!ledge&&gap<85&&choose(20,3)==0)f.ai.move=-sign(dx);
                    break;
                }
            }
        }
        if(level>=5&&!f.stun&&!f.attack&&!f.roll&&!f.charge&&f.ground>=0){
            // A visible, approaching projectile can be blocked even while an
            // attack is cooling down. Check neither inputs nor future launches.
            bool incoming=std::any_of(shots.begin(),shots.end(),[&](const Missile& shot){
                if(!enemy(i,shot.owner)||shot.mask&(1<<i))return false;
                float x=f.x-shot.x,y=f.y-48-shot.y;
                float distance=x*x+y*y,closing=x*shot.vx+y*shot.vy;
                if(distance>165*165||closing<=0)return false;
                float at=closing/max(1.f,shot.vx*shot.vx+shot.vy*shot.vy);
                return at<.19f&&abs(x-at*shot.vx)<44&&abs(y-at*shot.vy)<55;
            });
            bool parry=opt.modern?choose(51,5)<unsigned(level>=12?3:2):choose(51,level==6?6:3)>0;
            if(incoming&&!f.ai.jump&&f.block<58&&parry){
                f.ai={};f.ai.guard=true;
            }else if(level==6&&f.k==devId&&f.ai.special&&!f.ai.guard&&f.super<100&&!f.glitch){
                if(gap<130&&choose(52,5)==0)f.ai.heavy=true;
                else if(gap>=130&&gap<164&&choose(53,4)==0){f.ai.hit=true;f.ai.move=sign(dx);}
                else if(gap>200&&abs(dy)>36){f.ai.hit=true;f.ai.move=0;}
            }
        }
        if(!boss&&!chase&&(level>=7||f.k==31)&&target!=i){
            if(!f.stun&&!f.attack&&!f.roll&&!f.charge&&f.super<100&&!f.cd&&abs(dy)<80){
                if(f.k==1&&threatened&&f.block<58&&f.ground>=0&&choose(71,3)){
                    f.ai={};f.ai.guard=true;
                }else if(f.k==5&&gap<111&&!other.guarding&&choose(72,3)){
                    f.ai={};f.ai.special=true;
                }else if(f.k==devId&&threatened&&f.ground>=0&&choose(73,3)){
                    f.ai={};f.ai.guard=f.ai.special=true;
                }else if(f.k==9&&!ledge&&gap>96&&gap<166&&choose(74,5)==0){
                    f.ai={};f.ai.jump=true;f.ai.move=sign(dx);
                }else if(f.k==31&&!ledge&&gap>152&&gap<302&&(frame/50)%3==1){
                    f.ai={};if(threatened)f.ai.guard=true;
                }else if(level>=8&&other.guarding&&gap<=65&&f.ground>=0){
                    f.ai={};f.ai.guard=f.ai.hit=true;f.ai.move=sign(dx);
                }else if(level==9&&f.ground<0&&gap<91&&dy>41){
                    f.ai={};f.ai.hit=f.ai.guard=true;
                }
            }
            if(level>=7)academy::predict(i,target,dx,dy,ledge,choose(76,99));
            if(level>=10)academy::character(i,target,dx,dy,ledge,choose(92,10000));
            if(level>=7)academy::archetype(i,target,dx,dy,ledge,choose(99,10000));
        }
        // Alex lands behind a target. Let novice controllers estimate a
        // landing from distance alone. Faster controllers wait for a read
        // and avoid a blind blink if the target is already moving away.
        if(opt.modern&&f.k==9&&!boss&&!chase&&!ledge&&f.face*dx>0&&gap>91&&gap<177&&
           abs(dy)<56&&f.ground>=0&&!f.cd&&!f.attack&&!f.roll&&!f.charge&&!f.stun&&f.super<100){
            if(period>=7||level==2){f.ai={};f.ai.special=true;}
            else if(period<=5&&!other.attack&&other.vx*dx>=0){
                f.ai={};f.ai.move=sign(dx);
            }
        }
        if(opt.modern&&f.k==9&&!boss&&!chase&&!ledge&&f.face*dx>0&&gap>43&&gap<=91&&abs(dy)<58&&
           f.ground>=0&&!f.cd&&!f.attack&&!f.roll&&!f.charge&&!f.stun&&f.super<100&&(period>=7||level==2)){
            f.ai={};f.ai.hit=true;
        }
        // At close range, do not waste a projectile into an active guard.
        if(opt.modern&&level>=4&&!boss&&!chase&&f.ai.special&&!f.ai.guard&&f.super<100&&
           f.k!=0&&f.k!=5&&f.k!=19&&pathSpec[f.k].speed>0&&gap<style[f.k].reach&&abs(dy)<67){
            f.ai={};f.ai.hit=true;
            if(other.guarding&&gap<60&&f.ground>=0)f.ai.guard=true;
            else f.ai.move=sign(dx);
        }
        if(!chase&&!boss&&target!=i&&opt.modern){
            if(level>=15)academy::readStyle(i,target,dx,dy,ledge,choose(105,100));
            if(level>=16)academy::pressure(i,target,dx,dy,ledge,level);
            academy::respond(i,target,dx,dy,ledge,choose(106,100));
        }
        if(f.combatStyle&&!boss&&!chase&&!ledge&&target!=i&&f.ground>=0&&!f.stun&&!f.attack&&!f.roll&&abs(dy)<58&&dx*f.face>0){
            if(f.combatStyle==2&&other.attack>5&&gap<95&&f.block<28){
                f.ai={};f.ai.guard=true;
            }else if(!f.cd&&gap<style[f.k].reach&&((other.guarding&&gap<60)||f.parry>1||
                    (f.combatStyle==1&&other.cd>5))){
                f.ai={};f.ai.hit=true;f.ai.guard=other.guarding&&gap<60&&f.parry<=1;
            }
        }
        if(boss&&run.chief.cycle>105&&abs(f.x-run.chief.aim)<96)f.ai.move=sign(f.x-run.chief.aim);
    }
    keys=f.ai;f.ai.jump=f.ai.hit=f.ai.special=false;
    // Leave the stick neutral to cast the role ability once facing the target.
    if(keys.special&&!keys.hit&&!keys.guard&&!keys.jump&&!keys.heavy&&keys.move==f.face)keys.move=0;
    return keys;
}
#include "auftraege.hpp"
#include "marken.hpp"

