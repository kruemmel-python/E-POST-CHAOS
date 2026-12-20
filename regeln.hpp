#pragma once
#include <deque>
#include <filesystem>
enum Rule {Classic,Clocked,Teams,Collect,Practice,Targets,Chief,Tour,Survival,Cup,Night,Chair,Heist,Mole,Football,Roulette,Combo,Sandbox,Story,Zombie,Detective,Canteen,HotParcel,Dice,Forklift,Defense,Rush,Precision,Royale,Weekend,Undercover,Horror,Bowling,Executive,Lava,Endurance,Timeline,Uprising,Olympics,Hide,Cartel,Pong,SpaceShift,Trainee,Outing,Contract,CaptureCoffee,Express,Empire,Bean,Ghosts,Inventory,OfficeKart,Crumble,Council,DebugTeam,Virus,Golf,Cable,Invisible,SlowChaos,Pilot,Marathon,CompanyWar,MailAll,MovingDay,Negotiate,MadMonday,RemoteHell,PaperRoll,ParcelStack,ShiftBoss,MopRun,Theft,Interview,Brew,SecretParty,Twins,FakeSick,DeveloperWar,PunchOut,CoffeeFloor,SpyCouncil,SocketWar,PrinterExam,LunchFight,MissingMail,BossWatch,TrafficRush,DeskGames,SalaryTalk,Promotion,StackShift,TechCall,MondayLoop,Evacuate,LivingArena,RalfLab,MassCup,LastDay,RuleCount};
const string rules[]={"Feierabend","Zeitvertrag","Schichtduell","Portojagd","Einarbeitung","Express-Check","Chefvisite","Karriere","Dauerschicht",
    "Firmenpokal","Nachtschicht","Chef für einen Tag","Paket-Raubzug","Der Saboteur","Büro-Fußball",
    "Schichtroulette","Kollegen-Kombo","Chaos-Sandbox","Operation Feierabend",
    "Zombie-Nachtschicht","Wer hat den Kaffee geklaut?","König der Kantine","Das letzte Paket",
    "Würfelwahnsinn","Gabelstapler-Rennen","Verteidigt die Kantine!","Boss-Rush","Präzisionsschicht","Bürostuhl-Battle-Royale",
    "Feierabend-Royale","Der Maulwurf","Büro-Horror","Paket-Bowling","Chef gegen alle","Boden ist Kaffee","Schichtüberleben","Zeitreise",
    "Maschinenaufstand","Betriebsolympiade","Verstecken","Kaffee-Kartell","Paket-Pong","Weltraumschicht","Der letzte Azubi",
    "Der große Betriebsausflug","Kündigungs-Royale","Capture the Coffee","Der verrückte Paketdienst","Büroimperium",
    "Die letzte Kaffeebohne","Geisterschicht","Die große Inventur","Büro-Kart-Rennen","Der Boden verschwindet",
    "Chef gegen Betriebsrat","Entwickler gegen Bugs","Infektion – Montagvirus","Büro-Golf","Das perfekte Team",
    "Unsichtbare Kollegen","Zeitlupe-Chaos","Maschinenführer","Die längste Nachtschicht","Der große Firmenkrieg",
    "Allen antworten",
    "Der große Firmenumzug",
    "Betriebsrat gegen Chefetage",
    "Montagswahnsinn",
    "Homeoffice-Hölle",
    "Die letzte Toilettenpapierrolle",
    "Paket-Stapelduell",
    "Schichtmanager",
    "Der Boden ist frisch gewischt",
    "Büro-Diebstahl",
    "Das perfekte Bewerbungsgespräch",
    "Kaffee-Braumeister",
    "Die geheime Weihnachtsfeier",
    "Doppelgänger",
    "Chef, ich bin krank!",
    "Ralf gegen den Rest der Welt",
    "Feierabend-Royale",
    "Der Boden ist Kaffee",
    "Betriebsrat Undercover",
    "Die letzte Steckdose",
    "Druckerführerschein",
    "Kantinenschlacht",
    "Aktenzeichen XY",
    "Der Chef kommt!",
    "Feierabendverkehr",
    "Büro-Olympiade",
    "Gehaltsverhandlung",
    "Die letzte Gehaltserhöhung",
    "Paket-Stapelchaos",
    "IT-Notdienst",
    "Montagsschleife",
    "Die große Evakuierung",
    "TATARUS-Arena",
    "Ralfs Experimente",
    "100-Mitarbeiter-Eskalation",
    "Der letzte Arbeitstag"};
const string goals[]={
    "Der letzte Platz mit Leben gewinnt.",
    "K. o. gibt +1, Rausfliegen −1. Die meisten Punkte gewinnen.",
    "P1 und P3 gegen P2 und P4. Eigene Leute sind sicher.",
    "Sammle Marken. Wer rausfliegt, verliert die Hälfte.",
    "P1 trainiert am Dummy. T wechselt die KI, I ruft Gegenstände.",
    "P1 trifft zehn Zielbriefe, bevor die Uhr abläuft.",
    "Alle aktiven Plätze gegen den Produktionsleiter. Trefft den Stuhl!",
    "P1 besteht fünf Einsätze und stellt sich dann dem Chef.",
    "P1 gegen immer neue Kollegen. Wie viele schaffst du?",
    "Gewinne jedes Duell bis zur Pokalübergabe.",
    "Gemeinsam durch die Wellen. Jeder fünfte Gegner ist ein Boss.",
    "K. o. gegen den Chef übernimmt den Stuhl. Sammle Amtszeit!",
    "Bring das Paket zum gleichfarbigen Tor deines Teams.",
    "Aktiviert die Schalter und entlarvt den Saboteur!",
    "Schießt den Papierball ins gegnerische Tor.",
    "Alle 30 Sekunden wechseln Kräfte und Figuren.",
    "Block und Ladeschlag zusammen lösen den Teamangriff aus.",
    "Legt Größe, Tempo, Kraft und Ereignisse selbst fest.",
    "Befreit die Firma aus den Fängen von P.O.S.T.!",
    "Überlebt gemeinsam bis zum Morgen!",
    "Sichert Spuren, befragt Zeugen und stellt den Dieb.",
    "Besetzt die wandernde Zone ohne Konkurrenz.",
    "Gebt das Paket vor der Explosion weiter!",
    "Alle 20 Sekunden würfelt das Büro die Regeln neu.",
    "Drei Runden bis zur Auslieferung!",
    "Baut Anlagen und beschützt das Mittagsbuffet.",
    "Alle Bosse mit einem Vorrat an Leben.",
    "Trefft zehn bewegliche Ziele auf Zeit.",
    "16 Stühle, eine schrumpfende Arena. Bleibt im Kreis!",
    "32 Kollegen wollen das freie Wochenende. Wer bleibt übrig?",
    "Finde den Verräter, bevor der Betrieb zusammenbricht.",
    "Entkomme der Firma bei Nacht.","Wirf die Kollegen durch die Pakete.","Die Belegschaft gegen den Chef!",
    "Rette dich vor dem heißen Kaffee!","Überlebe die Wellen und wähle Verstärkungen.","Besiege dein früheres Ich.",
    "Verteidige den Betrieb gegen die Maschinen.","Zehn Disziplinen, eine Medaille.","Tarne dich als Bürogegenstand.",
    "Kontrolliere die Kaffeeversorgung.","Schick das Paket zurück!","Kämpfe in Schwerelosigkeit.","Überlebe als Azubi gegen alle!",
    "Repariert den Bus, sammelt Kollegen und rettet den Ausflug!",
    "64 Bewerber. Ein Vertrag. Bleib bis zum Schluss im Kreis!",
    "Klaut den Kaffee der Gegenseite und bringt ihn nach Hause.",
    "Fangt Pakete ab und stellt sie am richtigen Tor zu!",
    "Baut eure Abteilung aus und entscheidet die nächste Investition.",
    "Behaltet die Bohne insgesamt 60 Sekunden lang.",
    "Geister können die Maschinen der Halle bedienen.",
    "Zählt die Pakete, sortiert sie und sabotiert fremde Regale.",
    "Wählt ein Fahrzeug und fahrt drei Runden durch das Lager.",
    "Nach jedem Schritt bricht ein Stück Boden weg.",
    "Der Chef kürzt Pausen, der Betriebsrat ruft zum Streik auf.",
    "Besiegt mit Ralf die Fehler im Quellcode.",
    "Der Montagvirus breitet sich durch Berührung aus. Haltet Abstand!",
    "Bringt euer Paket mit wenigen Schlägen ins Ziel.",
    "Das Netzwerkkabel hält euer Team zusammen.",
    "Verfolgt eure Gegner an Geräuschen und Fußspuren.",
    "Jeder Treffer verlangsamt kurz die Zeit.",
    "Steuert Kampfmaschinen und zerstört die gegnerische Flotte.",
    "Erkundet gemeinsam immer neue Räume und verbessert die Ausrüstung.",
    "Erobert die Firmenkarte Abteilung für Abteilung.",
    "Schlagt Mails zurück, bevor Kopien das Postfach füllen!",
    "Trage Möbel aus dem Lager zur markierten Tür. Treffer werfen sie ab.",
    "Erobert gemeinsam die drei Verhandlungstische!",
    "Sammelt Kaffee. Jede Tasse ändert die Steuerung!",
    "Bleibe in der Videokonferenz und starte den Router bei Störungen neu.",
    "Rollt die letzte Rolle bis zu eurer Kabine!",
    "Fangt die Pakete. Schickt volle Reihen in die anderen Lager!",
    "Ordnet die Belegschaft den richtigen Arbeitsstationen zu!",
    "Weicht Ritas Maschine aus. Saubere Schuhe sammeln Punkte.",
    "Stehlt Büromaterial und meidet den Wachkegel.",
    "Beantwortet die Fragen am richtigen Pult.",
    "Mischt drei Zutaten. Der richtige Kaffee explodiert!",
    "Öffnet Geschenke mit einem Schlag im Takt.",
    "Gleiche Figur, gleiche Chancen. Wer überlebt?",
    "Schleicht euch mit einem Attest am Chef vorbei!",
    "Ein Entwickler mit zwei Mäusen gegen die ganze Belegschaft!",
    "Stempelt nach drei Aufträgen zuerst am Tor aus.",
    "Überlebt die steigende Kaffeeflut auf den Stegen!",
    "Sichert die Akten. Der Maulwurf will sie vernichten.",
    "Haltet die Stromquelle für euer Team.",
    "Repariert den blinkenden Drucker mit einem Schlag.",
    "Schleudert Essen auf Gegner und sammelt Treffer.",
    "Findet das verschollene Paket mit der passenden Nummer.",
    "Arbeitet mit Angriff. Bei Kontrolle sofort blocken!",
    "Überquert im Dienstwagen die Kontrollpunkte.",
    "Zehn Disziplinen. Holt die meisten Medaillen.",
    "Sammelt Argumente und löst sie am Pult ein.",
    "Haltet die goldene Beförderungsmappe!",
    "Balanciert die Ladung auf eurem Paketstapel.",
    "Schaltet zusammen die überhitzten Server ab.",
    "60 Sekunden. Übertrefft die erste Schicht im zweiten Durchlauf.",
    "Führt alle Kollegen gemeinsam zum Ausgang.",
    "Duell mit individuellen Reaktionen der lokalen KI.",
    "Alle 15 Sekunden wechseln die Naturgesetze.",
    "100 Rollen, ein K.-o.-Turnier. Gewinnt eure Duelle!",
    "Erfüllt die Aufträge der Schicht ohne Beschwerde."};
static_assert(std::size(rules)==RuleCount&&std::size(goals)==RuleCount);
const string stages[]={"Kuvertierhalle","Pausenraum","Servernacht","Laderampe","Drucksaal","Direktion","Werkstatt","Großraumbüro","Kantine","Parkplatz","Dachterrasse","Personalabteilung","Aufzug","Förderbandzentrum","Weihnachtsfeier","Homeoffice","TATARUS-Labor","Serverfarm","Geschäftsführung","Tiefgarage","Paketzentrum","Raucherpause","Betriebsfest","Weihnachtsmarkt","Rechenzentrum","Lohnbuchhaltung","Baustelle","Forschungsreaktor","Feierabendexpress",
    "Flughafenfrachtzentrum","Rechenzentrum unter Wasser","Kantinenküche","Hochregallager","Firmenfitnessstudio","Betriebsratssitzung",
    "Weihnachtsfeier 2.0","KR Compiler IDE","TATARUS-Dimension","Digitalisierungslabor","Paketfrachter","Die letzte Haltestelle",
    "Flughafen-Rollfeld","Verlassene Fabrik","Paket-Unterwelt","Supermarkt nach Feierabend","Ralfs Entwicklerbüro","Mondstation E-POST","Vulkanisches Rechenzentrum","Firmenhotel","Weihnachtsmarkt XXL","Schwimmendes Logistikzentrum","Bahnhof um Mitternacht","KI-Datenwelt","Die Paket-Achterbahn","Das Firmenmuseum","TATARUS – Kernwelt",
    "Postausgang",
    "Umzugsrampe",
    "Tarifrunde",
    "Kaffeerösterei",
    "Videokonferenz",
    "Waschsalon",
    "Paketpyramide",
    "Schichtleitstand",
    "Reinigungslabor",
    "Tresorraum",
    "Bewerberzimmer",
    "Rohkaffeehafen",
    "Winterball",
    "Spiegelkabinett",
    "Wartezimmer",
    "Dark Ralfs Büro",
    "AURELIS • Lichtkammer",
    "MYCELIA • Wurzelwald",
    "Roboterwerk",
    "Multicore • Verteiler",
    "Montagsmetro",
    "Küstenfiliale",
    "Konzernruine",
    "Parallelfirma",
    "Stechuhr-Halle",
    "Kaffeekessel",
    "Abstimmungssaal",
    "Stromspeicher",
    "Druckerei-West",
    "Großküche",
    "Postmuseum",
    "Chefbalkon",
    "Feierabendstau",
    "Firmentribüne",
    "Verhandlungsraum",
    "Goldkammer",
    "Stapellager",
    "Server-Katakomben",
    "Chronos-Archiv",
    "Sammelplatz",
    "Synapsenstadt",
    "Antigravitationslabor",
    "Hundertwasser-Arena",
    "Terminal Dienstag"};
constexpr int arenaCount=100;
const string taglines[]={"Richtungswechsel am Band","Kaffeetische auf Rollen","Datenlift in Bewegung","Achtung, Seitenwind!","Papierwalzen im Eilgang","Konferenztisch mit Aussicht","Deine eigene Bühne","Vorsicht, freie Bürostühle!","Achtung, Fettflecken!","Querender Lieferverkehr","Wind und Blitzschlag","Akten fallen von oben","Die Etagen wechseln","Gegenläufige Bänder","Tanzflächen mit Bass","Die Katze streift durchs Bild","Die Schwerkraft pulsiert","Server überhitzen","Der Schreibtisch fährt hoch","Spring über die Schranken","Pakete aus der Rutsche","Schirme im Sturm","Konfetti und Bass","Eis auf den Dächern","Ausfall der Klimaanlage","Die Ablage stürzt ein","Achtung, Abrissbirne","Das Feld kehrt sich um","Duck dich vor dem Tunnel",
    "Turbinen ziehen dich mit","Das Wasser steigt","Vorsicht vor den Herdplatten","Die Regale stürzen ein","Vorsicht, freie Gewichte",
    "Stimme mit deiner Position ab","Geschenke mit Zündschnur","Zeilen werden neu kompiliert","Die Physik wechselt","Digitalisierung läuft",
    "Sichere die Container","Der Bus bremst abrupt",
    "Weiche dem Düsenstrahl aus","Der Mittelsteg bricht","Die Röhre wechselt die Seite","Spring über die Einkaufswagen","Monitore verstellen die Bühne","Schwerelos durch die Kuppel","Die Kühlung versagt","Die Zimmer fahren Aufzug","Fang die Raketenpäckchen","Die Flut kommt zurück","Schnellzug auf Gleis drei","Die KI baut neue Stege","Achtung, Steilkurve","Die Exponate erwachen","Der Kern faltet den Raum",
    "Briefe steigen aus den Rohren",
    "Die Aufzüge bewegen sich gegenläufig",
    "Streit bläst alle nach außen",
    "Heiße Luft hebt dich an",
    "Fenster rutschen hin und her",
    "Die Trommel schleudert dich weiter",
    "Oben triffst du auf Paketregen",
    "Der Steg dreht sich im Kreis",
    "Rutschgefahr in der Mitte",
    "Alarm bei der roten Säule",
    "Die Pulte federn",
    "Starker Seitenwind",
    "Sterne fallen aufs Parkett",
    "Die Stege bewegen sich spiegelverkehrt",
    "Behandlung in der Mitte",
    "Die Mäuse schießen quer",
    "Lichtbögen wechseln die Seite",
    "Wurzeln wachsen aus dem Boden",
    "Greifer werfen Pakete hoch",
    "Die Kerne pulsieren",
    "Durchfahrt im Erdgeschoss",
    "Brandung trägt dich nach oben",
    "Die Galerie sinkt ab",
    "Die Welt klappt zusammen",
    "Bei Schichtende schwingt das Pendel",
    "Dampf aus der mittleren Düse",
    "Die Rednerpulte sinken nacheinander",
    "Spannungsstöße im linken Feld",
    "Papierflieger kreuzen die Halle",
    "Suppenkellen schleudern nach oben",
    "Der Paketlift pendelt diagonal",
    "Der Scheinwerfer lässt dich erstarren",
    "Der Gegenverkehr rollt von rechts",
    "Das Publikum wirft Bonbons",
    "Der Tisch zieht sich zur Mitte zusammen",
    "Die goldene Mitte lädt das Finale",
    "Stapler verschieben die Stege",
    "Kühlung drückt nach unten",
    "Rücklauf auf den äußeren Stegen",
    "Die Sirene stößt alle nach außen",
    "Impulse kreuzen die Bühne",
    "Der Hochsprung lädt dich auf",
    "Die Seiten wechseln die Höhe",
    "Bei Mitternacht beginnt ein Sternenschauer"};
static_assert(std::size(stages)==arenaCount&&std::size(taglines)==arenaCount);
const string difficultyName[]={"Azubi","Profi","Geschäftsführer","Praktikant","Fachkraft","Schichtleiter","Unkündbar","Teamleitung","Vorstand","Haus-KI","Regionalleitung","Konzernspitze","Automatik","Zentralrechner","Legende","Ralf hat den Quellcode gelesen","Zeitwächter","Parallel-Ich","Kernelmodus","Ralf Prime"};
const string missions[]={"Probezeit","Nachtschicht","Expressauftrag","Doppelschicht","Die Chefetage","Letzte Abmahnung"};
const string orders[]={"Besiege Alex","Besiege Ingo im Serverraum","Triff zehn Briefe in 45 Sekunden",
    "Schlage Lutz und Dieter im Doppel","Gewinne gegen Stefan auf dem Förderband","Zerlege den Bürostuhl!"};
struct Options {int rule=Classic,stage=0,lives=3,seconds=90,difficulty=1,frequency=1,gravity=1;bool chaos=true,music=true,hardTour=false;int eventPick=-1;bool hazards=true,expanded=false,modern=true;} opt;
void (*studioFloor)(int,float)=nullptr;
int lastBreaker=-1;
struct Records {
    int rounds=0,kos=0,chiefs=0,targetTime=0,wave=0,cups=0,stamps=0;uint64_t heroes=0;uint64_t arenas=0;uint64_t heroesHigh=0,arenasHigh=0;
} records;
using Layout=std::array<Platform,4>;
const Layout presets[]={
    {{{172,936,535},{300,227,409},{753,227,409},{531,218,292}}},
    {{{172,936,535},{268,185,428},{827,185,428},{478,324,318}}},
    {{{172,936,535},{202,244,360},{834,244,360},{534,212,405}}},
    {{{172,936,535},{216,195,425},{835,228,310},{480,274,383}}},
    {{{172,936,535},{261,286,337},{732,286,337},{547,186,435}}},
    {{{172,936,535},{218,244,399},{818,244,399},{464,352,272}}}
};
Layout workshop=presets[0];
std::array<int,4> workshopTools{}; // background, movement, trap, song
constexpr Layout moreDecks[]={
    {{{172,936,535},{216,228,405},{804,213,376},{502,248,255}}},
    {{{172,936,535},{260,182,358},{790,210,380},{462,279,438}}},
    {{{172,936,535},{200,218,419},{865,182,422},{536,208,328}}},
    {{{172,936,535},{184,246,380},{811,230,382},{503,270,240}}},
    {{{172,936,535},{272,200,395},{840,216,435},{530,230,314}}},
    {{{172,936,535},{210,198,333},{864,195,410},{494,277,244}}},
    {{{172,936,535},{177,290,429},{818,282,429},{480,305,325}}},
    {{{172,936,535},{272,166,396},{839,166,396},{499,283,265}}},
    {{{172,936,535},{202,285,359},{810,221,295},{530,247,429}}},
    {{{172,936,535},{196,220,361},{867,220,361},{525,230,220}}},
    {{{172,936,535},{270,230,419},{765,230,419},{514,230,294}}},
    {{{172,936,535},{166,213,361},{895,213,361},{480,321,388}}},
    {{{172,936,535},{238,197,412},{820,217,402},{494,240,274}}},
    {{{172,936,535},{238,246,378},{801,245,392},{540,218,305}}},
    {{{172,936,535},{330,171,384},{777,203,426},{510,262,255}}},
    {{{172,936,535},{239,258,375},{803,260,375},{510,265,215}}},
    {{{172,936,535},{183,260,422},{786,287,389},{466,261,274}}},
    {{{172,936,535},{243,244,369},{813,264,369},{535,210,221}}},
    {{{172,936,535},{277,187,438},{824,187,438},{482,316,322}}},
    {{{172,936,535},{210,202,402},{859,214,402},{462,356,264}}},
    {{{172,936,535},{214,268,377},{738,335,444},{497,215,288}}},
    {{{172,936,535},{239,191,336},{845,191,336},{490,300,419}}},
    {{{172,936,535},{239,264,417},{724,264,368},{442,231,247}}},
    {{{172,936,535},{257,260,422},{796,298,281},{515,234,337}}},
    {{{172,936,535},{216,207,313},{837,207,313},{521,238,431}}},
    {{{172,936,535},{337,218,429},{742,218,429},{462,356,267}}},
    {{{172,936,535},{214,305,402},{787,221,357},{537,219,251}}},
    {{{172,936,535},{296,233,419},{766,233,419},{511,258,283}}},
    {{{172,936,535},{224,204,421},{833,213,314},{485,315,375}}},
    {{{172,936,535},{188,222,347},{870,222,347},{530,220,440}}},
    {{{172,936,535},{306,170,295},{818,211,409},{510,211,411}}},
    {{{172,936,535},{189,184,378},{931,189,381},{516,248,263}}},
    {{{172,936,535},{228,235,414},{812,242,364},{537,190,228}}},
    {{{172,936,535},{259,215,421},{785,230,426},{515,234,396}}},
    {{{172,936,535},{178,188,324},{777,190,325},{455,212,235}}},
    {{{172,936,535},{191,205,361},{794,209,354},{462,235,296}}},
    {{{172,936,535},{204,222,398},{811,228,383},{469,258,357}}},
    {{{172,936,535},{217,239,435},{828,247,412},{476,281,235}}},
    {{{172,936,535},{230,256,352},{845,266,441},{483,304,296}}},
    {{{172,936,535},{243,273,389},{862,207,351},{490,217,357}}},
    {{{172,936,535},{256,200,426},{793,226,380},{497,240,235}}},
    {{{172,936,535},{187,217,343},{810,245,409},{504,263,296}}},
    {{{172,936,535},{200,234,380},{827,264,438},{511,286,357}}},
    {{{172,936,535},{213,251,417},{844,205,348},{518,309,235}}},
    {{{172,936,535},{226,268,334},{861,224,377},{525,222,296}}},
    {{{172,936,535},{239,195,371},{792,243,406},{532,245,357}}},
    {{{172,936,535},{252,212,408},{809,262,435},{456,268,235}}},
    {{{172,936,535},{183,229,325},{826,203,345},{463,291,296}}},
    {{{172,936,535},{196,246,362},{843,222,374},{470,314,357}}},
    {{{172,936,535},{202,171,340},{785,185,360},{483,187,230}}},
    {{{172,936,535},{225,190,365},{802,214,371},{494,210,243}}},
    {{{172,936,535},{248,209,390},{819,243,382},{505,233,256}}},
    {{{172,936,535},{271,228,415},{836,208,393},{516,256,269}}},
    {{{172,936,535},{203,247,440},{853,237,404},{527,279,282}}},
    {{{172,936,535},{226,177,362},{787,202,415},{538,302,295}}},
    {{{172,936,535},{249,196,387},{804,231,426},{549,206,308}}},
    {{{172,936,535},{272,215,412},{821,196,437},{560,229,321}}},
    {{{172,936,535},{204,234,437},{838,225,448},{486,252,334}}},
    {{{172,936,535},{227,253,359},{855,190,369},{497,275,347}}},
    {{{172,936,535},{250,183,384},{789,219,380},{508,298,360}}},
    {{{172,936,535},{273,202,409},{806,248,391},{519,202,232}}},
    {{{172,936,535},{205,221,434},{823,213,402},{530,225,245}}},
    {{{172,936,535},{228,240,356},{840,242,413},{541,248,258}}},
    {{{172,936,535},{251,259,381},{857,207,424},{552,271,271}}},
    {{{172,936,535},{274,189,406},{791,236,435},{563,294,284}}},
    {{{172,936,535},{206,208,431},{808,201,446},{489,198,297}}},
    {{{172,936,535},{229,227,353},{825,230,367},{500,221,310}}},
    {{{172,936,535},{252,246,378},{842,195,378},{511,244,323}}},
    {{{172,936,535},{275,176,403},{859,224,389},{522,267,336}}},
    {{{172,936,535},{207,195,428},{793,189,400},{533,290,349}}},
    {{{172,936,535},{230,214,350},{810,218,411},{544,194,362}}},
    {{{172,936,535},{253,233,375},{827,247,422},{555,217,234}}},
    {{{172,936,535},{276,252,400},{844,212,433},{566,240,247}}},
    {{{172,936,535},{184,186,372},{790,175,385},{465,193,228}}},
    {{{172,936,535},{197,193,381},{817,182,398},{478,212,251}}},
    {{{172,936,535},{210,200,390},{844,189,411},{491,231,274}}},
    {{{172,936,535},{223,207,399},{871,196,424},{504,250,297}}},
    {{{172,936,535},{236,214,408},{816,203,437},{517,269,239}}},
    {{{172,936,535},{249,221,417},{843,210,389},{530,199,262}}},
    {{{172,936,535},{262,228,426},{870,217,402},{543,218,285}}},
    {{{172,936,535},{194,235,435},{815,224,415},{556,237,308}}},
    {{{172,936,535},{207,242,379},{842,231,428},{569,256,250}}},
    {{{172,936,535},{220,188,388},{869,175,441},{469,275,273}}},
    {{{172,936,535},{233,195,397},{814,182,393},{482,205,296}}},
    {{{172,936,535},{246,202,406},{841,189,406},{495,224,238}}},
    {{{172,936,535},{259,209,415},{868,196,419},{508,243,261}}},
    {{{172,936,535},{191,216,424},{813,203,432},{521,262,284}}},
    {{{172,936,535},{204,223,433},{840,210,445},{534,281,307}}},
    {{{172,936,535},{217,230,377},{867,217,397},{547,211,249}}},
    {{{172,936,535},{230,237,386},{812,224,410},{560,230,272}}},
    {{{172,936,535},{243,244,395},{839,231,423},{573,249,295}}},
    {{{172,936,535},{256,190,404},{866,175,436},{473,268,237}}},
    {{{172,936,535},{188,197,413},{811,182,388},{486,198,260}}}
};
static_assert(std::size(moreDecks)+7==arenaCount);
Layout layout(int id){return id==6?workshop:id<7?presets[id]:moreDecks[id-7];}
std::filesystem::path saveFile;
bool saveFailed=false;
#include "profil.hpp"
int rule=0,stage=0,chapter=0,limit=0,trainingItem=0;
#include "modidaten.hpp"
int team(int i){return rule>=Cup?modi::side(i):rule==Teams?(assignedSquad[i]>=0?assignedSquad[i]:i%2):rule==Chief?0:opt.rule==Tour&&chapter==3?(i!=0):i;}
bool enemy(int i,int j){return j<0||team(i)!=team(j);}
bool solo(int n){return n==Practice||n==Targets||n==Tour||n==Survival;}
struct Stats {int kos=0,falls=0,hits=0,points=0,goods=0;};
struct Manager {
    float x=640,y=411,aim=640;
    int health=0,maximum=0,flash=0,cycle=0,action=0,phase=0;
};
struct Bonus {float x=0,y=0;int life=0;};
struct Progress {
    modi::State shift;
    std::array<int,3> props{};std::array<int,4> custom{};
    Stats stats[4];
    Manager chief;
    vector<Bonus> coins;
    int count=0,target=0;
    float tx=0,ty=0;
    bool dummy=true,passed=false;
} run;
bool timed(){return modi::arcadeTimed(rule)||rule==Undercover||rule==Bowling||rule==Lava||rule==Olympics||rule==Hide||rule==Cartel||rule==Pong||rule==SpaceShift||rule==Canteen||rule==Detective||rule==Dice||rule==Forklift||rule==Precision||rule==Chair||rule==Football||rule==Heist||rule==Mole||rule==Roulette||(rule==Sandbox&&run.shift.custom.infinite)||rule==Clocked||rule==Collect||rule==Targets;}
namespace modi {
int side(int i){
    if(rule>=Outing)return arcadeSide(i);
    if(coop(rule))return 0;
    if(rule==Undercover)return i==run.shift.hidden;
    if(rule==Executive||rule==Trainee||rule==Hide)return i!=run.shift.leader;
    if(sides(rule))return run.shift.team[i];
    if(rule==Mole)return i==run.shift.hidden;
    return i;
}
}
struct Snapshot {
    int frame,ev,evTime,shake;
    Fighter actors[4];
    Platform ground[4];
    vector<FX> effects;
    vector<Missile> projectiles;
    Pickup item;
    Progress progress;
};
std::deque<Snapshot> film;
int playback=-1;
void snapshot(Snapshot& a){
    a.frame=frame;a.ev=ev;a.evTime=evTime;a.shake=shake;
    std::copy_n(p,4,a.actors);std::copy_n(decks,4,a.ground);
    a.effects=fx;a.projectiles=shots;a.item=drop;a.progress=run;
}
void capture(){
    if(frame<=0 || frame%2)return;
    if(film.size()>=240)film.pop_front();
    snapshot(film.emplace_back());
}
void project(const Snapshot& a){
    frame=a.frame;ev=a.ev;evTime=a.evTime;shake=a.shake;
    std::copy_n(a.actors,4,p);std::copy_n(a.ground,4,decks);
    fx=a.effects;shots=a.projectiles;drop=a.item;run=a.progress;
}
Snapshot finalFrame;
void stopFilm(){
    if(playback>=0){project(finalFrame);playback=-1;scene=Result;}
}
void startFilm(){
    if(film.empty())return;
    autoNext=0;
    snapshot(finalFrame);
    playback=0;scene=Replay;
}
// F6 keeps the player's keyboard/gamepad assignments intact for the next local round.
int lineup(int i){
    if(!cpuShow)return mode[i];
    if(solo(opt.rule))return i?0:3;
    int total=0;for(int m:mode)total+=m!=0;
    if(opt.rule==Teams){
        if(i<2&&!mode[i]&&!mode[i+2])return 3;
    }else if(total<2&&i<2&&opt.rule!=Chief)return 3;
    if(!total&&i==0)return 3;
    return mode[i]?3:0;
}
void configure(){
    run=Progress{};film.clear();playback=-1;
    run.custom=workshopTools;
    stage=opt.stage;rule=opt.rule;limit=opt.seconds*60;
    if(rule==Tour){
        const int route[]={1,2,3,4,0,5};
        stage=route[chapter];rule=chapter==5?Chief:chapter==2?Targets:Classic;
        if(rule==Targets)limit=45*60;
    }
    if(rule>=Cup)modi::setup();
    auto d=layout(stage);std::copy_n(d.begin(),4,decks);
    if(rule==Chief){
        int n=0;for(int i=0;i<4;i++)n+=lineup(i)!=0;
        if(opt.rule==Tour)n=1;
        auto& b=run.chief;
        b.health=b.maximum=(225+85*std::array<int,16>{0,1,2,0,1,2,3,3,4,4,5,5,6,6,7,8}[clamp(opt.difficulty,0,15)])+(n-1)*155;
    }
    if(rule==Targets){
        run.tx=640;run.ty=475;
    }
}
void positionTarget(){
    int order[]={0,2,1,3,0,1,2,0,3,0};
    auto d=decks[order[run.count%10]];
    run.tx=d.x+d.w*(run.count%2?.28f:.72f);run.ty=d.y-48;
}
void setupPlayer(int i,int& m,int& k,int& hp){
    if(opt.rule==Tour){
        const int rival[]={9,4,0,6,3,0};
        if(i>0){
            m=(i==1&&chapter!=2&&chapter!=5)||(i==2&&chapter==3)?3:0;
            k=i==1?rival[chapter]:8;
        }
        hp=i==0?(chapter==4&&opt.hardTour?1:3):(chapter==3?1:2);
    }else if(rule==Practice&&i)m=i==1?3:0;
    else if(rule==Targets&&i)m=0;
    else if(rule==Survival&&i){m=i==1?3:0;hp=1;k=(run.count+slot[0]+1)%castSize;}
    if(rule==Clocked||rule==Collect||rule==Practice||rule==Targets)hp=1;
    if(cpuShow&&m)m=3;
    if(rule>=Cup)modi::spawnSeat(i,m,k,hp);
}
void shiftPlatforms(){
    auto moveDeck=[](int j,float x,float y){
        auto& d=decks[j];
        for(auto& f:p)if(f.ground==j){f.x+=x-d.x;f.y+=y-d.y;}
        if(drop.id>=0&&abs(drop.y+36-d.y)<1&&drop.x>=d.x&&drop.x<=d.x+d.w){
            drop.x+=x-d.x;drop.y+=y-d.y;
        }
        d.x=x;d.y=y;
    };
    if(!opt.hazards)return;
    float s=sin(frame*.022f);
    if(stage==1){moveDeck(1,268+94*s,428);moveDeck(2,827-94*s,428);}
    if(stage==2)moveDeck(3,534,340+105*cos(frame*.023f));
    if(stage==4)moveDeck(3,547+s*158,435);
    if(stage==20)moveDeck(3,538+91*s,315);
    if(stage==22)for(int j:{1,2})moveDeck(j,decks[j].x,375+(j==1?1:-1)*57*s);
    if(stage==26)moveDeck(3,506+126*s,265+55*cos(frame*.023f));
    if(stage>=29&&opt.hazards){
        auto base=layout(stage);
        if(stage>=41)for(int j=1;j<=3;j++){
            auto z=base[j];float a=frame*.018f+j*2.1f;
            if(stage>=56){
                float scale=40.f+6.f*((stage-56)%8);
                float rate=.012f+.002f*((stage-56)/8),wave=sin(frame*rate+j*2.08f);
                switch(stage){
                    case 57:case 73:case 78:moveDeck(j,z.x,345+120*wave);break;
                    case 60:case 69:moveDeck(j,z.x+scale*wave,z.y);break;
                    case 63:case 75:moveDeck(j,z.x+scale*cos(a),z.y+55*sin(a));break;
                    case 66:moveDeck(j,z.x,z.y-36*abs(wave));break;
                    case 82:moveDeck(j,z.x,z.y+52*max(0.f,wave));break;
                    case 86:if(j==3)moveDeck(j,z.x+117*wave,z.y+54*wave);break;
                    case 90:moveDeck(j,z.x+(640-z.x-z.w*.5f)*(.23f+.22f*s),z.y);break;
                    case 92:moveDeck(j,z.x+57*wave,z.y);break;
                    case 94:if(j<3)moveDeck(j,z.x-64*wave,z.y+23*cos(a));break;
                    case 98:if(j<3)moveDeck(j,z.x,z.y+(j==1?1:-1)*56*s);break;
                    case 79:moveDeck(j,z.x+(640-z.x-z.w*.5f)*(.38f+.36f*s),310+90*wave);break;
                }
            }
            switch(stage){
                case 42:if(j==3){
                    int n=frame%480;
                    if(n==320)for(auto& f:p)if(f.ground==j){f.ground=-1;f.vy=160;}
                    decks[j].w=n>=320&&n<437?0:z.w;
                    moveDeck(j,z.x,z.y+(n>=270&&n<320?6*sin(frame*1.1f):0));
                }break;
                case 45:moveDeck(j,z.x+54*sin(a),355+98*cos(a*.73f));break;
                case 48:moveDeck(j,z.x,341+127*sin(a));break;
                case 50:moveDeck(j,z.x+47*s,z.y+18*cos(a));break;
                case 52:{
                    int i=frame/224;float u=min(1.f,(frame%224)/70.f);
                    auto dy=[&](int v){return int((unsigned(v)*419u+j*97u)%192);};
                    moveDeck(j,z.x,245+dy(i)*(1-u)+dy(i+1)*u);
                    decks[j].w=z.w+42*sin(a);break;
                }
                case 53:moveDeck(j,z.x+111*sin(a*1.45f),350+111*cos(a*1.45f));break;
                case 55:moveDeck(j,532+332*cos(a*.67f),352+118*sin(a*.67f));break;
            }
        }
        if(stage==32)for(int j:{1,2})moveDeck(j,base[j].x,base[j].y+max(0.f,float(130*sin(frame*.024+j*3)-45)));
        if(stage==36)for(int j=1;j<4;j++)moveDeck(j,base[j].x+55*sin(frame*.022+j),base[j].y+29*cos(frame*.03+j));
        if(stage==39)for(int j=1;j<4;j++)moveDeck(j,base[j].x+75*s,base[j].y+25*cos(frame*.031+j));
        if(stage==40)moveDeck(3,base[3].x+113*s,base[3].y+5*cos(frame*.111));
    }
    if(stage==28)moveDeck(3,517,345-72*s);
    if(stage==12)for(int j:{1,2})moveDeck(j,decks[j].x,355+sin(frame*.024f+j*3.14f)*98);
    if(stage==14)moveDeck(3,499,275+sin(frame*.065f)*32);
    if(stage==18)moveDeck(3,480,368+sin(frame*.015f)*93);
    if(stage==6&&run.custom[1]){
        for(int j=1;j<=3;j++){
            auto base=workshop[j];int kind=run.custom[1];
            moveDeck(j,base.x+(kind==1||kind==3?45*s:0),base.y+(kind>=2?32*cos(frame*.023f+j):0));
        }
    }
}
void objectiveHit(int i,float x,float y,float reach,float height,int damage,int& mask);
void fall(int i);
void objectives();
void evaluate();
