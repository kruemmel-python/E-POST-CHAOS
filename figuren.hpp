#pragma once
struct Role { string name,job,special,quote; C color,shade; int weight,speed; };
const Role roles[]={
    {"KLAUS","KAFFEE-KLAUS","Koffein-Sprint","Erst mal 'nen Kaffee!",0xff5947,0xb4213d,98,355},
    {"TORSTEN","TECHNIKER","Schlüsselwirbel","Läuft doch wieder!",0x47caff,0x2362ba,106,275},
    {"KERSTIN","KUVERTIERUNG","Brief-Bumerang","Geht heute noch raus!",0x59e4a6,0x087b73,98,375},
    {"STEFAN","SCHICHTLEITUNG","Überstunden-Welle","Ich trag das mal ein.",0xc29aff,0x6935b7,103,310},
    {"INGO","IT-SUPPORT","Neustart","Das war vor dem Update schon so.",0x5be5fb,0x17658b,102,356},
    {"RITA","REINIGUNG","Wischsalto","Vorsicht, frisch gewischt!",0xff89bc,0xad245d,98,368},
    {"LUTZ","LOGISTIK","Paketbogen","Passt noch auf die Palette.",0xffad39,0xbe4b26,116,268},
    {"BIRGIT","BÜRO","Rundmail","Ich hab euch alle in CC gesetzt.",0x89dc63,0x128064,106,336},
    {"DIETER","DRUCKSAAL","Tonerkanone","Wer hat A3 in Fach zwei gelegt?",0xf9cb72,0x9e5936,104,295},
    {"ALEX","AZUBI","Abtauchen","Ich hol kurz den WLAN-Schlüssel.",0x99a2ff,0x5449b8,97,366},
    {"RALF","DEVELOPER","Doppelklick","Zwei Mäuse. Kein einziger Bug.",0x36efda,0x106275,101,322},
    {"HORST","HAUSMEISTER","Rohrbruch","Wasser marsch!",0x30b9ff,0x145679,108,291},
    {"DAGMAR","DATENSCHUTZ","DSGVO-Tornado","Diese Akte war nie hier.",0xc6f764,0x455b42,96,369},
    {"BERND","BETRIEBSRAT","Zwangspause","Pausen sind verbindlich!",0xf5b64a,0x824020,107,310},
    {"KARIN","KANTINE","Currywurst-Regen","Heute mit extra Schärfe.",0xff7471,0x943038,101,328},
    {"PASCAL","PRAKTIKUM","Fehlerhafte Kopie","Soll ich noch mal kopieren?",0x76ebdd,0x1e737a,94,384},
    {"SIGGI","WERKSCHUTZ","Zutritt verweigert","Einmal den Ausweis bitte.",0x578aff,0x223765,107,290},
    {"BODO","BUCHHALTUNG","Kostenexplosion","Das buche ich als Verlust.",0xe8a0fd,0x683778,102,351},
    {"PETRA","PERSONAL","Abmahnungswelle","Das kommt in die Akte!",0xff809d,0x87386d,97,352},
    {"FRED","TRANSPORT","Expresszustellung","Vorsicht an der Ladekante!",0xff973d,0x78523d,106,294},
    {"KEVIN","DIGITALISIERUNG","Automatisierung","Manuell war gestern.",0x69f2fb,0x3c4685,94,363},
    {"MONIKA","SEKRETARIAT","Terminkollision","Eine Minute hätte ich noch frei.",0xf89abb,0x94295f,97,348},
    {"UWE","PFÖRTNER","Schrankenhieb","Hier kommt auch der Chef nicht rein!",0x8abee4,0x234970,108,287},
    {"HEINZ","ELEKTRIKER","Kurzschluss","Da war doch gar kein Strom drauf!",0xffd535,0xad5712,102,316},
    {"SABINE","QUALITÄTSKONTROLLE","Reklamation","Einwandfrei beanstandet.",0x5de9b5,0x126e68,101,354},
    {"GÜNTHER","BRANDSCHUTZ","Pulverkanone","Heute löschen wir alles.",0xff6147,0x9b2b15,105,302},
    {"OLAF","FUHRPARK","Reifenwurf","Der lief schon vorher unrund.",0xfd9740,0x813420,105,291},
    {"MANDY","EMPFANG","Besucheransturm","Haben Sie einen Termin?",0xccaaff,0x7032a6,96,371},
    {"WOLFGANG","ARBEITSSCHUTZ","Sicherheitskegel","Wo ist Ihre zweite Warnweste?",0xd6f768,0x477600,105,307},
    {"RENATE","PERSONALPLANUNG","Schichttausch","Du kannst doch am Sonntag?",0x68cde4,0x106482,100,344},
    {"JENS","NETZWERKADMINISTRATOR","Paketverlust","Ich kann dich pingen!",0x6ab6fc,0x3c4a99,96,356},
    {"HERBERT","RENTNER AUF AUSHILFE","Früher war alles besser","Das haben wir damals von Hand gemacht.",0xe4c89e,0x7d4923,108,284},
    {"CHAT-BERT","FIRMEN-KI","Halluzination","Bitte laminieren Sie Ihr Passwort.",0x69f6df,0x305672,99,328},
    {"HOLGER","BETRIEBSARZT","Riesenspritze","Einmal tief ausstempeln.",0x54d9c5,0x1b7c88,100,320},
    {"GABI","LOHNBUCHHALTUNG","Taschenrechner","Der Rest ist netto.",0xff7e98,0xb34357,95,355},
    {"NORBERT","LAGERVERWALTUNG","Inventurscanner","Sie fehlen im Bestand.",0xfec554,0xb1641b,106,294},
    {"SANDRA","MARKETING","Werbebanner","Das geht steil!",0xf070dc,0x83276c,95,371},
    {"JÜRGEN","FUHRPARKLEITUNG","Radkreuz","Winterreifen sind extra.",0x609bea,0x3c458c,108,297},
    {"NICOLE","KUNDENSERVICE","Headset","Ihre Position ist 404.",0x81d6fd,0x3256ab,99,357},
    {"MANFRED","ELEKTRONIK","Lötkolben","Da ist noch Saft drauf!",0xffd246,0x946114,100,315},
    {"WALTER","NACHTWACHE","Taschenlampe","Hab da was gehört.",0xa496ef,0x483c93,102,302},
    {"ANKE","RECHTSABTEILUNG","Gesetzbuch","Hiermit widerspreche ich.",0x54b1ae,0x257778,99,343},
    {"MARCEL","MEDIENGESTALTUNG","Grafiktablett","Mehr Weißraum bitte.",0xff915c,0xac4e25,94,356},
    {"SILKE","CONTROLLING","Excel-Tabelle","Das war nicht eingeplant.",0x6adb8e,0x338351,97,348},
    {"DETLEF","BETRIEBSFEUERWEHR","Feuerwehrschlauch","Wasser marsch, Post zurück!",0xfc6445,0x9d2725,108,287},
    {"YVONNE","PERSONALENTWICKLUNG","Motivationskarten","Fallen ist Wachstum.",0xf290bd,0xa43e6a,98,364},
    {"FRANK","EXTERNER BERATER","Präsentationskoffer","Dazu habe ich eine Folie.",0x88abfc,0x3557a4,103,309},
    {"BUG-404","ENTLAUFENER PROGRAMMFEHLER","Fehlerfenster","Hier war nie ein Fehler.",0x8df962,0x267553,99,347},
    {"GÜNTER GRAFIK","MEDIENGESTALTUNG","Vektorexplosion","Sieht auch in klein gut aus!",0x4acbcc,0x194689,99,352},
    {"SANDRA SICHERHEIT","IT-SICHERHEIT","Digitale Schutzwand","Ihr Antrag auf Zugriff ist eingegangen.",0x87cbf4,0x5741a2,104,305},
    {"MEHMET MOTOR","FAHRZEUGTECHNIK","Turbolader","Der Motor war schon warm.",0xff8659,0xa62634,101,308},
    {"CLAUDIA CLOUD","CLOUD-ADMINISTRATION","Datengewitter","Heute regnet es Anhänge.",0x99adff,0x493099,96,358},
    {"BENNY BACKUP","DATENSICHERUNG","Wiederherstellung","Ich hab da noch eine Kopie.",0x62cfc0,0x266c5c,105,334},
    {"OLGA ORDNUNG","QUALITÄTSMANAGEMENT","Normierungsstrahl","Das ist drei Millimeter zu lustig.",0xffe27a,0xb35a30,102,328},
    {"TIM TICKET","HELPDESK","Ticketlawine","Schon aus und wieder eingestempelt?",0xfb8caf,0x962248,98,358},
    {"FRANZI FINANCE","CONTROLLING","Budgetkürzung","Für diesen Sprung fehlt der Beleg.",0x78dd89,0x236e63,97,361},
    {"VIKTOR VIRTUAL","VIRTUALISIERUNG","Virtuelle Doppelgänger","Einer von uns ist echt.",0xc287f6,0x4f2586,103,344},
    {"LISA LASER","DRUCKTECHNIK","Laserfeuer","Toner ist meine zweite Wahl.",0xfc607d,0x862761,96,365},
    {"RONNY ROUTER","NETZWERKTECHNIK","Verbindung unterbrochen","Nur noch ein Balken!",0x51deee,0x126996,106,326},
    {"PAULA PAUSE","PAUSENAUFSICHT","Zwangserholung","Zwei Minuten hast du noch.",0xf5af67,0x8f4435,103,313},
    {"SVEN SCHREDDER","AKTENVERNICHTUNG","Papierwirbel","Bitte vorher entklammern.",0x88c5d6,0x344672,102,296},
    {"ERWIN ENERGIE","GEBÄUDETECHNIK","Stromüberladung","Da ist noch eine Steckdose frei.",0xffcb3e,0xb2581f,101,301},
    {"JENNY JAVA","SOFTWAREENTWICKLUNG","Endlosschleife","Nur noch eine Iteration.",0xf59569,0x9f3048,102,355},
    {"GÜNNI GEWERKSCHAFT","ARBEITNEHMERVERTRETUNG","Generalstreik","Wir machen das gemeinsam!",0xff554a,0x8d2635,103,298},
    {"HERBERT HUBWAGEN","LAGERLOGISTIK","Gabelstoß","Rückwärts piepst es schöner.",0xffb12b,0x9c4022,104,302},
    {"GISELA GEHALTSABRECHNUNG","LOHNBUCHHALTUNG","Abzugsmarke","Bei mir ist sogar der Bonus netto.",0x59d8ad,0x207453,98,352},
    {"KEVIN KABELSALAT","IT-AUSHILFE","Kabelpeitsche","Irgendwer hat das Ende eingesteckt.",0xba8ffe,0x633998,99,352},
    {"BIANCA BRANDSCHUTZ","SICHERHEITSDIENST","Löschsalve","Wer hat das Wasser angezündet?",0xff6455,0x941934,102,327},
    {"HORST HAUSORDNUNG","HAUSMEISTER","Schlüsselring","Eine Tür ist auch nur eine Wand mit Griff.",0x88c8ff,0x274b8a,104,306},
    {"SANDRA SCANNER","POSTEINGANG","Barcodeblitz","Einmal stillhalten. Auch innerlich.",0xff78bc,0x9c2252,99,357},
    {"DETLEF DATENSCHUTZ","DATENSCHUTZ","Deckbalken","Meine Antwort wurde geschwärzt.",0x82afe5,0x313e58,102,329},
    {"ANDREA ABMAHNUNG","PERSONALABTEILUNG","Roter Brief","Ich habe dir das dreifach gesagt.",0xfa7e55,0x852435,99,335},
    {"FRANK FEIERABEND","STAMMBELEGSCHAFT","Fluchttür","Die Tür war schon offen, Chef.",0xe6d862,0x88632e,99,364},
    {"UDO ÜBERSTUNDEN","NACHTDIENST","Spätstempel","Ich bin morgen schon seit gestern da.",0xbc8fea,0x472f74,105,301},
    {"NICOLE NACHTSCHICHT","NACHTWACHE","Mondsichel","Wer den Mond weckt, macht Frühdienst.",0xa695fe,0x372468,101,353},
    {"EDGAR EXCEL","CONTROLLING","Zellensperre","Wer hat die Summe alphabetisch sortiert?",0x6fdc83,0x1b593a,102,317},
    {"PETER PAPIERSTAU","DRUCKERTECHNIK","Blattauswurf","Das ist kein Stau, das ist eine Schlange.",0xbecad8,0x345a7c,102,331},
    {"VANESSA VPN","HOMEOFFICE","Tunnelwechsel","Ich war kurz in der Küche. In Kanada.",0x58ebea,0x1775a1,100,358},
    {"GINA GEWERKSCHAFT","TARIFKOMMISSION","Trillerpfeife","Erst abstimmen, dann ausstempeln.",0xfa527d,0x822f66,102,311},
    {"DR. BUG","FEHLGESCHLAGENES EXPERIMENT","Ausnahmefehler","Ich bin ein dokumentiertes Verhalten.",0xb1f265,0x52609c,100,337},
    {"BERND BETRIEBSBLIND","QUALITÄTSKONTROLLE","Blinder Fleck","Abgenommen, ohne hinzusehen.",0x40cc8b,0x206645,98,316},
    {"MONIKA MAHNUNG","FORDERUNGEN","Zahlungsziel","Ich zähle bis Verzug.",0xf67060,0x7b3830,101,337},
    {"RÜDIGER RÜCKLÄUFER","RETOUREN","Umkehretikett","Empfänger leider anwesend.",0xfeb231,0x7f5918,104,318},
    {"SUSI SONDERPAUSE","PRODUKTION","Pausengong","Die Arbeit kann noch kurz warten.",0x8f92ff,0x47497f,99,339},
    {"WERNER WARTUNGSVERTRAG","TECHNIK","Serviceklappe","Ersatzteile sind leider Verschleißteile.",0x49cfda,0x24676d,102,320},
    {"OLAF OUTLOOK","VERWALTUNG","Terminserie","Bitte den Empfang der Bestätigung bestätigen.",0x739bef,0x394d77,105,341},
    {"ERIKA ESKALATION","MANAGEMENT","Dienstweg","Ich überspringe mal drei Instanzen.",0xff719a,0x7f384d,100,322},
    {"HARRY HOMEOFFICE","FERNARBEIT","Videokachel","Ich sehe euch. Hört ihr mich?",0x45e99a,0x22744d,103,343},
    {"KATJA KANTINE","GASTRONOMIE","Speiseplan","Salat ist nur Deko.",0xf0a3b2,0x785159,98,324},
    {"LOTHAR LAGERBESTAND","LOGISTIK","Hochregal","Hier steht doch noch eins.",0xf39c50,0x794e28,101,345},
    {"PETRA PASSWORT","IT-SICHERHEIT","Sperrcode","Bitte Ihr Lieblingspasswort vergessen.",0xdc71f6,0x6e387b,104,326},
    {"BODO BLAUMACHER","PERSONAL","Freistellung","Die Bescheinigung ist unterwegs.",0x68d6e0,0x346b70,99,347},
    {"HEIKE HOTLINE","KUNDENDIENST","Rückrufschleife","Ihre Wartezeit beträgt ein Quartal.",0xe59e54,0x724f2a,102,328},
    {"UWE UMLEITUNG","TRANSPORT","Einbahnstraße","Der kürzeste Weg ist gesperrt.",0xff753d,0x7f3a1e,105,349},
    {"GERD GLEITZEIT","ZEITERFASSUNG","Minutensprung","Ich war morgen schon hier.",0x7be4af,0x3d7257,100,330},
    {"INES INVENTUR","LAGER","Zählmarke","Eins fehlt. Wer von euch war das?",0xc5acff,0x62567f,103,351},
    {"MANFRED MEETING","PROJEKTLEITUNG","Folienschlacht","Ich habe nur noch 98 Punkte.",0xef6ca5,0x773652,98,332},
    {"TINA TARIFVERTRAG","BETRIEBSRAT","Verhandlungsrunde","Es wird nachverhandelt.",0x55bdff,0x2a5e7f,101,353},
    {"SABINE SONNENURLAUB","VERWALTUNG","Sonnenstich","Der nächste Flieger wartet nicht.",0xffbd40,0x7f5e20,104,334},
    {"NORBERT NEUSTART","IT-SUPPORT","Resetknopf","War die Steckdose eingeschaltet?",0xb3f05a,0x59782d,99,355}};
constexpr int castSize=sizeof(roles)/sizeof(roles[0]);
const string finals[]={"KAFFEETSUNAMI!","GENERALÜBERHOLUNG!","EXPRESSVERSAND!","SAMSTAGSARBEIT!",
    "SYSTEMFEHLER!","GRUNDREINIGUNG!","PALETTENLAWINE!","ALLEN ANTWORTEN!","ENDLOSDRUCK!","WAR ICH NICHT!","TATARUS!",
    "LAND UNTER!","LÖSCHFRIST!","STREIK!","GROSSKÜCHE!","KOPIERSCHWARM!",
    "SPERRZONE!","KASSENSTURZ!","KÜNDIGUNGSWELLE!","EILFRACHT!","KI-ÜBERNAHME!",
    "KALENDER DES GRAUENS!","ZUTRITT ENDGÜLTIG VERWEIGERT!","STROMAUSFALL!","KOMPLETTRETOURE!",
    "EVAKUIERUNG!","MASSENKARAMBOLAGE!","TAG DER OFFENEN TÜR!","GEFÄHRDUNGSBEURTEILUNG!",
    "ZWANGSWOCHENENDE!","NETZWERKZUSAMMENBRUCH!","DIE GUTE ALTE ZEIT!","DIGITALE TRANSFORMATION!",
    "KOLLEKTIVE KRANKSCHREIBUNG!","GEHALTSKÜRZUNG!","VOLLSTÄNDIGE INVENTUR!","VIRALER WAHNSINN!","DIENSTWAGENLAWINE!","ENDLOSE WARTESCHLEIFE!","ÜBERSPANNUNG!","TOTALE VERDUNKELUNG!","EINSTWEILIGE VERFÜGUNG!","PIXELKATASTROPHE!","BUDGETVERNICHTUNG!","JAHRHUNDERTFLUT!","ZWANGSTEAMBUILDING!","800-FOLIEN-PRÄSENTATION!","SYSTEMABSTURZ!",
    "KONTURENKOLLAPS!","QUARANTÄNEZONE!","VOLLGAS IM PARKHAUS!","WOLKENBRUCH!","LETZTER SICHERUNGSPUNKT!","ISO-KONTROLLE!","PRIORITÄT ROT!","HAUSHALTSSPERRE!","PARALLELBETRIEB!","VIERFARBBLITZ!","FUNKLOCH!","SCHICHT IM SCHACHT!","KONFETTIKANONE XXL!","ENERGIEWENDE!","GARBAGE COLLECTION!","TARIFRUNDE!",
    "PALETTEN-APOKALYPSE!","NETTOLOHNVERNICHTER!","KABELBRUCH IM NETZWERK!","KOMPLETT-EVAKUIERUNG!","GENERALSCHLÜSSEL DES GRAUENS!","600-DPI-VERNICHTUNG!","VOLLSTÄNDIGE SCHWÄRZUNG!","FRISTLOSE KÜNDIGUNG!","FREITAG 13 UHR!","UNENDLICHE NACHTSCHICHT!","MONDFINSTERNIS!","PIVOT-TABELLE DES TODES!","10.000 BLATT A4!","VERBINDUNG GETRENNT!","BUNDESWEITER STREIK!","UNBEHANDELTE AUSNAHME!",
    "DAS HABE ICH NOCH NIE GESEHEN!","LETZTE ZAHLUNGSAUFFORDERUNG!","ALLES ZURÜCK ZUM ABSENDER!","BEZAHLTE ZEITREISE!","GARANTIE ABGELAUFEN!","40 MILLIONEN E-MAILS!","ICH HOLE MEINEN VORGESETZTEN!","VERBINDUNG UNTERBROCHEN!","SCHNITZEL-TSUNAMI!","INVENTUR DES TODES!","PASSWORT GESTERN ABGELAUFEN!","UNBEFRISTETE KRANKHEIT!","EWIGE WARTESCHLEIFE!","VOLLSTÄNDIGE STRASSENSPERRUNG!","FREITAG AM MONTAG!","FEHLBESTAND!","ENDLOSE PRÄSENTATION!","BEZAHLTER GENERALSTREIK!","SECHS WOCHEN ABWESENHEIT!","AUS- UND WIEDER EINGESCHALTET!"};
constexpr int devId=10;
// Distinct basic reach and recovery, same three-frame windup for all.
struct Style{int reach,recovery,power;};
constexpr Style style[]={{89,22,100},{82,26,99},{99,21,106},{98,23,100},{102,20,107},
    {96,22,99},{85,25,103},{101,21,106},{91,23,103},{100,22,103},{91,23,103},
    {92,25,103},{96,21,103},{95,24,101},{97,22,101},{95,21,106},
    {87,24,102},{95,22,102},{98,22,104},{89,25,102},{97,21,105},
    {95,22,101},{88,25,103},{94,23,102},{96,21,104},{91,24,102},{90,24,102},
    {97,21,103},{93,23,101},{94,22,102},{96,21,104},{92,24,104},{94,23,102},
    {93,24,102},{100,22,105},{95,25,103},{94,21,104},{94,24,104},{101,20,106},{88,25,101},{92,23,104},{94,22,103},{99,22,105},{94,22,103},{89,25,104},{99,21,105},{93,23,102},{96,22,104},
    {96,22,103},{92,24,103},{91,24,103},{97,21,104},{94,23,102},{94,23,103},{98,21,104},{96,22,103},{96,22,103},{98,21,105},{95,23,102},{94,24,102},{91,24,103},{91,24,103},{96,22,104},{92,24,103},
    {90,25,102}, {94,23,102}, {96,22,103}, {93,24,103}, {95,23,102}, {98,21,105}, {96,22,104}, {95,22,104}, {92,24,103}, {99,23,103}, {99,21,105}, {94,22,104}, {93,23,102}, {98,21,104}, {92,24,102}, {96,22,103},
    {92,22,102},{95,23,104},{98,24,103},{94,22,102},{97,23,104},{93,24,103},{96,22,102},{92,23,104},{95,24,103},{98,22,102},{94,23,104},{97,24,103},{93,22,102},{96,23,104},{92,24,103},{95,22,102},{98,23,104},{94,24,103},{97,22,102},{93,23,104}};
constexpr const char* warning[]={"SPRINT · SPRINGEN","WIRBEL · ABSTAND","RÜCKFLUG · BLOCK","DRUCKWELLE · ROLLE",
    "STÖRUNG · SPRINGEN","SALTO · SEITWÄRTS","PAKETE · LÜCKE","RUNDMAIL · SPRUNG","FÄCHER · BLOCK",
    "SPRUNG · UMDREHEN","TATARUS · BLOCK",
    "FLUT · SPRINGEN","SCHREDDER · ABSTAND","STREIK · BLOCK","PFANNE · SPRINGEN","KOPIE · SPRINGEN",
    "SPERRZONE · ABSTAND","BILANZ · SPRINGEN","AKTEN · BLOCK","EXPRESS · SPRINGEN","DROHNEN · BLOCK",
    "KALENDER · BLOCK","SCHRANKE · ABSTAND","STROM · SPRUNG","RETOURE · BLOCK",
    "PULVER · BLOCK","REIFEN · SPRUNG","TÜREN · SPRUNG","KEGEL · LÜCKE",
    "TAUSCH · BLOCK","NETZ · BLOCK","FRÜHER · ABSTAND","BITS · BLOCK",
    "SPRITZE · ABSTAND","ZAHLEN · BLOCK","SCAN · DUCKEN","BANNER · ABSTAND","KREUZ · BLOCK","ECHO · SPRUNG","FUNKEN · ABSTAND","LICHT · BLOCK","URTEIL · ABSTAND","PIXEL · BLOCK","ZEILEN · SPRUNG","WASSER · SPRUNG","KARTEN · BLOCK","FOLIEN · ABSTAND","FEHLER · BLOCK",
    "VEKTOR · SPRUNG","SCHILD · ABSTAND","TURBO · SPRUNG","REGEN · ROLLE","KOPIE · BLOCK","NORM · SPRUNG","TICKETS · BLOCK","KÜRZUNG · ABSTAND","DOPPEL · SPRUNG","LASER · DUCKEN","PING · BLOCK","PAUSE · ABSTAND","PAPIER · ROLLE","STROM · SPRUNG","LOOP · BLOCK","STREIK · ABSTAND",
    "GABEL · SPRUNG","ABZUG · BLOCK","KABEL · ABSTAND","SCHAUM · BLOCK","SCHLÜSSEL · SPRUNG","RASTER · BLOCK","BALKEN · ABSTAND","BRIEF · BLOCK","UHR · ABSTAND","STEMPEL · ROLLE","MOND · SPRUNG","ZELLEN · ABSTAND","PAPIER · ROLLE","TUNNEL · SPRUNG","PFIFF · ABSTAND","FEHLER · BLOCK",
    "LUPE · SPRUNG","BELEG · BLOCK","RETOURE · SPRUNG","GONG · ABSTAND","SCHRAUBEN · BLOCK","POSTFACH · ROLLE","PFEIL · SPRUNG","FENSTER · BLOCK","PFANNE · SPRUNG","KISTE · ROLLE","SCHLOSS · BLOCK","BETT · SPRUNG","SCHALL · BLOCK","SCHRANKE · SPRUNG","ZEIGER · ROLLE","ZAHLEN · BLOCK","FOLIEN · SPRUNG","FAHNE · ABSTAND","SONNE · BLOCK","RESET · SPRUNG"};
static_assert(castSize==std::size(style)&&castSize==std::size(warning)&&castSize==std::size(finals));
#include "figurentalente.hpp"
#ifndef EPC_DEDICATED
inline bool actorCalm();
void pcMouse(float x,float y,C light,bool cable){
    const float t=actorCalm()?1.13f:float(::t);
    if(cable){
        float s=x<0?-1:1;
        float u=x+(15+sin(t*6+s)*4)*s,v=y-16+sin(t*5+s)*4;
        float px=x,py=y-10;
        for(Point p: {Point(x,y-19),Point(x+7*s,y-23),Point(u,v),Point(u,y+4),Point(x,y+13)}){
            line(px,py,p.x,p.y,3,ink);oval(p.x,p.y,1.5,1.5,ink);px=p.x;py=p.y;
        }
    }
    disc(x,y,10,14,light,2.4f);
    oval(x,y-1,8.5f,12,0x33394c);
    for(int s:{-1,1})oval(x+4*s,y-6,3.8f,5.7f,0xe9eff5);
    box(x-2,y-11,4,10,ink);box(x-1,y-9,2,6,light);
    poly(light,{{x-5,y+2},{x,y+5},{x+5,y+2},{x,y+9}});
}
void parcel(float x,float y,float s){
    box(x-s-2,y-s-2,2*s+4,2*s+4,ink);box(x-s,y-s,2*s,2*s,0xef9248);
    box(x-s*.22f,y-s,s*.44f,2*s,0xffd791);box(x+.05f*s,y-.8f*s,.77f*s,.63f*s,milk);
    for(int i=1;i<5;i++)box(x+i*.14f*s,y-.74f*s,1,s*.31f,ink);
}
#include "kleider.hpp"
void tool(int k,float x,float y,float a){
    const float t=actorCalm()?1.13f:float(::t);
    if(k>=11){wardrobe::prop(k,x,y,a);return;}
    if(k==4){
        box(x-11,y-28,27,34,ink);box(x-9,y-26,23,29,0x475078);
        for(int i=0;i<5;i++)for(int j=0;j<4;j++)box(x-7+j*5,y-23+i*5,3,3,i==3?gold:milk);
    }else if(k==5){
        float u=sin(a),v=-cos(a),X=x+u*26,Y=y+v*26;
        line(x-u*15,y-v*15,X,Y,7,ink);line(x-u*14,y-v*14,X,Y,3,gold);
        for(int i=-2;i<=2;i++)disc(X+i*4,Y+abs(i),4,7,i%2?pale:milk,1);
        box(X-8,Y+5,16,5,0xe93567);
    }else if(k==6)parcel(x+1,y-11,14);
    else if(k==7){
        disc(x+5,y-12,9,16,ink);box(x,y-24,10,26,0x48576c);
        disc(x-1,y-24,8,6,red);disc(x-1,y+1,8,6,red);
    }else if(k==8){
        box(x-10,y-23,24,29,ink);box(x-8,y-21,20,16,0x4a5578);
        for(int j=0;j<3;j++)box(x-8+j*7,y-14,6,9,j==0?gold:j==1?0xff39a5:0x39ccff);
    }else if(k==9){
        box(x-12,y-19,25,30,ink);box(x-10,y-17,21,26,0xf44349);
        box(x-6,y-12,14,7,milk);for(int j=0;j<4;j++)box(x-13,y-13+j*6,5,2,pale);
    }else if(k==0){
        disc(x+10,y-4,6,6,milk);oval(x+11,y-4,3,3,ink);
        box(x-11,y-17,23,24,ink); box(x-9,y-15,19,20,milk);
        box(x-9,y,19,4,0xc0ced9);box(x-5,y-10,10,7,red);
        oval(x,y-15,10,3,ink); oval(x,y-15,8,2,0x764030);
        for(int i=0;i<3;i++) {
            float p=std::fmod(t*1.6f+i*.33f,1.f);
            oval(x+sin(p*7)*4,y-19-14*p,2+p*2,3,milk,int(240*(1-p)));
        }
    } else if(k==1){
        float u=sin(a),v=-cos(a),X=x+u*31,Y=y+v*31;
        line(x-u*8,y-v*8,X,Y,12,ink);line(x-u*8,y-v*8,X,Y,7,0x93afc9);
        line(x-u*7,y-v*7,X,Y,2,milk);
        for(int s:{-1,1}){
            float j=X+s*v*9,l=Y-s*u*9;
            line(X-u*4,Y-v*4,j,l,10,ink); line(j,l,j+u*13,l+v*13,10,ink);
            line(X-u*4,Y-v*4,j,l,6,pale);line(j,l,j+u*12,l+v*12,6,pale);
        }
    } else if(k==2) {
        envelope(x-3,y-10,29,0xffd049);envelope(x+4,y-5,30);
    } else {
        box(x-11,y-24,28,37,ink); box(x-9,y-22,24,33,0xbd6e41); box(x-7,y-19,20,28,milk);
        box(x-3,y-25,12,7,ink);box(x-1,y-24,8,4,pale);
        for(int j=0;j<3;j++) box(x-4,y-13+j*6,14,2,ink);
        line(x+3,y+1,x+14,y-7,3,red);
    }
}
// Feet on the origin. Limbs, props and expression react to the simulation.
// Ralf's portrait shares the body's transform in the lobby, HUD and match.
void developerHead(C skin,bool hurt,const wardrobe::Look& look,float sway,float punch,bool pose){
    const float t=actorCalm()?1.13f:float(::t);
    auto lens=[](float x,float y,float w,float h,float r,C c){
        box(x-w+r,y-h,2*w-2*r,2*h,c);box(x-w,y-h+r,2*w,2*h-2*r,c);
        for(int i:{-1,1})for(int j:{-1,1})oval(x+i*(w-r),y+j*(h-r),r,r,c);
    };
    disc(0,-73,25,27,0xd68060,2.5);
    oval(2,-74,23,25,skin);oval(6,-80,18,18,0xffbb91);
    oval(-9,-94,6,2,0xffdab2);oval(-16,-90,2,1.4,0xffdab2);
    line(-5,-87,9,-88,1,0xef9d77);
    disc(-23,-65,5,7,skin,1.7);oval(-24,-65,2.4,4,0xbc7056);
    // Flowing locks, with pewter at the temples and warmer streaks at the tips.
    if(!look.beard)poly(ink,{{-22,-69},{22,-65},{24,-52},{18,-36},{6,-22},{-6,-15},{-16,-29},{-23,-47}});
    auto lock=[t](float x,float top,float bottom,float end,float radius,C col,float phase){
        float px=x,py=top,pw=radius;
        for(int j=1;j<=12;j++){
            float u=j/12.f,v=u*u;
            float a=x+(end-x)*v+sin(u*9+phase+t*1.1f)*2.3f*u+sin(t*3.1f)*2.6f*v;
            float y=top+u*(bottom-top),w=radius*(1-u*u*u);
            poly(col,{{px-pw,py},{px+pw,py},{a+w,y},{a-w,y}});
            px=a;py=y;pw=w;
        }
    };
    if(!look.beard)for(int i=0;i<7;i++){
        float x=-18+i*6,tip=-17-abs(i-2)*3;
        float start=-55-abs(i-4)*2.65f, end=x*.57f-5+sway*(1.f-.09f*abs(i-3));
        oval(x,start,4.7f,3,0x806454);
        lock(x,start,tip,end,5,look.hair?wardrobe::hues[look.hair-1]:i%2?0x664636:0x815b42,i);
        lock(x-1,start+1,tip-3,end-1,2.7,i==2||i==5?0x96673f:0x9b897c,i);
        lock(x-1,start+3,tip-5,end,1.2,i==2||i==5?0xffbe71:0xe8ddd0,i);
        lock(x+1.6f,start+4,tip-9,end+3,.65,0x563931,i);
    }
    oval(5,-63,16,14,skin);oval(6,-54,11,6,skin);
    oval(-9,-62,5,2.6,0xe68c69);oval(18,-63,4,2,0xe68c69);
    if(!look.glasses){line(-23,-73,-12,-72,2.2,ink);line(2,-73,10,-74,2,ink);}
    for(int j:{0,1}){
        float x=-5+j*20,y=-71-j*1.6f;
        line(x-7,y-8,x-1,y-9.3f,2.1,0x704433);
        oval(x-1,y-9.3f,1.05,1.05,0x704433);
        line(x-1,y-9.3f,x+6,y-8.6f,2.1,0x704433);
        if(!look.glasses){lens(x,y,9.3,6.3,3.5,ink);lens(x,y,8,5.1,2.6,0xffc39c);}
        if(hurt){
            line(x-4,y-3,x+4,y+3,2,ink);line(x-4,y+3,x+4,y-3,2,ink);
        }else{
            if(std::fmod(t+.31f,3.8f)<.115f){line(x-5,y,x+5,y,2,ink);continue;}
            oval(x+.2f,y,5.6,3.6,milk);oval(x+1,y,3.2,3.6,0x495956);
            oval(x+1,y,2.2,2.9,ink);oval(x+2,y-1.6f,1.1,1.1,milk);
            line(x-5,y-2.2f,x+4,y-3.2f,1.4f,0x573435);
        }
    }
    if(hurt)oval(6,-54,4,3,ink);
    else if(abs(punch)>.6f||pose){
        oval(6,-54,7,pose?4.f:3+sin(t*12),ink);
        line(1,-55,11,-55,2,milk);oval(6,-52,4,1,red);
    }
    else {oval(6,-55,8,2.4,0x823e34);oval(6,-56,8,2.1,skin);line(11,-54,14,-56,1.4,0x823e34);}
    for(int s:{-1,1}){
        poly(0x754028,{{6,-61},{6+7.f*s,-61},{6+12.f*s,-54},{6+5.f*s,-57},{6,-57}});
        line(6+s*2,-60,6+s*8,-57.7f,1.2,0xcb8d51);
    }
    oval(6,-62,4.7,3.1,0xc67355);oval(6,-63.5,4.1,3.3,0xf29a76);
    oval(5,-64.5,1.8,1,0xffceac);
}
void chatBert(const Role& role,const wardrobe::Look& look,float walk,float punch,float lift,bool hurt,bool pose,const Point* grip){
    const float t=actorCalm()?1.13f:float(::t);
    C c=role.color;float blink=std::fmod(t,3.8f)<.16f?1.f:6.f;
    float tilt=sin(t*3)*2+walk*3;
    for(int d:{-1,1}){
        float x=d*18,y=-9-6*abs(lift),a=walk*2;
        disc(x,y,10,10,0x354763);disc(x,y,5,5,c);
        line(x-4*cos(a),y-4*sin(a),x+4*cos(a),y+4*sin(a),2,milk);
    }
    line(-19,-18,19,-18,9,ink);line(0,-17,0,-52,18,ink);line(0,-17,0,-52,12,pale);
    disc(1,-34,19,14,role.shade,2);oval(2,-34,15,12,c);
    wardrobe::suit(32,look,c);
    for(int d:{-1,1}){
        float x=d*(28+(d>0?(pose?8:punch*24):0)),y=-32+sin(t*5+d)*3-lift*4;
        if(grip&&d>0){x=grip->x;y=grip->y;}
        line(d*11,-42,x,y,10,ink);line(d*11,-42,x,y,5,pale);disc(x,y,6,6,c,2);
        if(d>0&&!grip)tool(look.weapon?look.weapon-1:32,x+11,y-3,1+punch*.6f);
    }
    tr.y+=tilt*tr.s;
    line(0,-82,-8,-101,5,ink);disc(-8,-101,5,5,hurt?red:c,2);
    box(-30,-92,60,44,ink);box(-27,-89,54,38,c);box(-22,-85,44,29,0x102838);
    for(int d:{-1,1}){
        float x=d*10+2;
        if(!hurt)oval(x,-74,3.2f,blink,0x60ffe1);
        else{line(x-4,-78,x+4,-70,3,red);line(x-4,-70,x+4,-78,3,red);}
        disc(d*30,-68,4,8,role.shade);
    }
    line(-4,-63,3,-61,2,c);line(3,-61,10,-65,2,c);
    for(int j=0;j<4;j++)box(9+j*4,-54,2,2,j==int(t*4)%4?gold:ink);
    box(-19,-82+std::fmod(t*14,22.f),37,2,c,69);
    if(look.head)for(int j=0;j<look.head;j++)disc(-19+j*9,-92,6,5,look.hair?wardrobe::hues[look.hair-1]:c);
    wardrobe::extras(32,look,c);
    if(look.costume>0){box(-29,-90,57,3,c);box(-27,-51,54,3,role.shade);}
}
void actor(int k,float x,float y,float size,int dir,float walk,float punch,float lift,bool hurt=false,bool pose=false,bool away=false,int outfit=0,float raise=0,int mood=0,const Point* grip=nullptr){
    const bool calm=actorCalm();
    const float t=calm?1.13f:float(::t);
    const bool idle=!hurt&&!pose&&!away&&abs(punch)<.01f&&abs(walk)<.08f&&abs(lift)<.1f&&raise<=0&&size>=.52f;
    float phase=std::fmod(t+.57f*k,5.1f+.4f*(k%7));
    float gesture=idle&&!calm?clamp(min(phase,1.8f-phase)*2.1f,0.f,1.f):0.f;
    float glance=(k%3==0?-1.f:1.f)*gesture;
    auto f=roles[k];
    const auto& look=wardrobe::looks[k];
    wardrobe::color(f,look);
    Transform old=tr;
    tr={old.x+x,old.y+y,size,float(dir)};
    if(k==32){chatBert(f,look,walk,punch,lift,hurt,pose,grip);tr=old;return;}
    C skin[]={0xffb676,0xb97047,0xe68c58,0xffc493,0xd18c60,0xeb9561,0x99512e,0xffbd96,0xf5b576,0xc17a51,0xf7a47d,
        0xd89056,0x824227,0xffb36e,0xd38759,0xffca8f,0x914929,0xf3a063,0xffcc9d,0xd99361,0xb68762,
          0xffc28e,0xa96436,0xcb7941,0x8e532e,0xef9763,0xe3a669,0xd58354,0x784520,0xffbb79,0xb07142,0xfdac7d,0x32ddbd,
          0xeda66d,0xbd7540,0x865232,0xffbd9c,0xad6d43,0xe29d6a,0xffcd9c,0xae6842,0xd78e55,0x784520,0xffbf89,0xe7996f,0x914929,0xf2bc82,0x85ec8a,
        0xe6a16b,0xa45934,0xcb834b,0xe6a376,0x9d6242,0xf6b289,0xc7733b,0xffcea2,0xc98555,0x8a4c30,0xdd905a,0xe58d58,0x98503b,0xf4b585,0xaf6342,0xf7ae76,
    0xa66431,0xc5864d,0xffbb8a,0xf1a073,0xb47e4e,0x90482d,0xefbf86,0xe68c47,0xcd864e,0xf6c086,0x8a472f,0xfeba7c,0x965736,0xf6a462,0xcf8658,0x92dba3,
    0xedab76,0x773927,0xf3bb86,0xd98356,0xb96639,0xe98e68,0x864625,0xfac78c,0xe3945d,0xa26845,0xf6bd88,0xb17546,0xdc9551,0x9f5233,0xefc190,0x935535,0xf7965f,0xfbc892,0xca7643,0x7f4726};
    static_assert(std::size(skin)==castSize);
    C sc=skin[k],hair=k==0?0x713421:k==2?0x632441:k==5?0xa33032:k==7?0x844425:k==8?0x9898ae:0x372535;
    if(look.skin)sc=wardrobe::tones[look.skin-1];
    float bob=sin(t*(3.f+.33f*(k%7))+k)*1.3f-abs(walk)*2;
    if(idle){
        bob+=gesture*(mood==-1?4.f:-1.5f);
        if(k!=devId&&k>1)lift+=gesture*(.24f+.065f*(k%6));
    }
    if(k>=11&&!pose&&!hurt){
        float pulse=sin(t*6+k),swing=sin(t*14);
        switch(k){
            case 11:walk*=.8f;lift+=punch*.26f;break;
            case 12:punch+=.15f*pulse;bob-=3*abs(walk);break;
            case 13:walk*=.77f;punch+=.08f*abs(pulse);break;
            case 14:lift+=.24f*abs(pulse);punch+=.17f*swing;break;
            case 15:bob-=2*abs(swing);walk*=1.24f;break;
            case 16:punch+=.16f;walk*=.72f;break;
            case 17:lift+=.21f*pulse;walk*=.88f;break;
            case 18:punch+=.08f*pulse;bob+=.9f*swing;break;
            case 19:walk*=.76f;lift-=.33f;break;
            case 20:bob+=3*sin(t*4);punch+=.12f*swing;break;
            case 21:bob+=1.2f*pulse;walk*=1.14f;break;
            case 22:punch+=.14f*abs(pulse);walk*=.78f;break;
            case 23:lift+=.16f*swing;break;
            case 24:punch+=.12f*pulse;bob+=2*walk;break;
            case 25:punch+=.08f*abs(swing);walk*=.82f;break;
            case 26:lift-=.33f;walk*=.74f;break;
            case 27:walk*=1.19f;bob-=2*abs(pulse);break;
            case 28:lift+=.13f*pulse;bob+=.8f*swing;break;
            case 29:walk*=1.06f;punch+=.08f*swing;break;
            case 30:lift+=.18f*pulse;punch+=.08f*swing;break;
            case 31:walk*=.68f;bob+=3+1.4f*pulse;break;
        }
    }
    if(k>=33){
        constexpr C palette[]={0x9898ae,0x6f2524,0x733e26,0xeeb941,0x422935,0xb45820,0xd78f55,0xd9d3c4,
            0x42343e,0x233555,0x552138,0xa05d38,0xc17b24,0x88868b,0x3c214f,
            0x874223,0x391d23,0x252030,0x7a47b3,0xb69d82,0x913124,0x431d24,0x632842,0x292e53,0x7c1d58,0x582331,0xc48520,0x484960,0xb3b5bb,0x412137,0xa79a86,
    0x9f907b,0x462334,0xbc422b,0x773921,0xbfc6bf,0xdea142,0x351e24,0x3e1f29,0x702238,0xab9c89,0x424369,0x553535,0x996c24,0x3e2447,0xb42824,0x4a6781,
    0x6c3421,0xbf5511,0xfed896,0x8558ed,0x827778,0x2e354d,0xd42634,0x97652d,0x49374c,0xbe7142,0x38447b,0xd74f46,0xe0ab56,0xac6214,0x1f3231,0x6c2a15,0xd88943,0x432936,0xeab336,0x757575};
        static_assert(std::size(palette)==castSize-33);hair=palette[k-33];
    }
    if(!pose&&!hurt){
        float gait=sin(t*(4.4f+k%7*.34f)+k*.7f),air=lift;
        walk*=.92f+float(k%5)*.045f;
        punch+=.06f*gait+air*(k%5-2)*.07f;
        lift+=.085f*gait;
        if(k>=33){
            constexpr float stance[]={.09f,-.21f,-.14f,.38f,-.28f,.22f,.33f,-.16f,.19f,.32f,.11f,-.35f,.31f,-.22f,.41f,.12f,-.21f,-.38f,.37f,.09f,-.14f,.39f,.21f,.31f,-.12f,.26f,.13f,-.33f,-.23f,.25f,.42f,
    -.28f,.22f,.13f,.23f,.05f,.24f,-.21f,.31f,-.18f,.18f,.32f,.11f,-.39f,.35f,.04f,.47f,
    -0.384f,-0.160f,0.064f,0.288f,-0.288f,-0.064f,0.160f,0.384f,-0.192f,0.032f,0.256f,-0.320f,-0.096f,0.128f,0.352f,-0.224f,0.000f,0.224f,-0.352f,-0.128f};
            static_assert(std::size(stance)==castSize-33);lift+=stance[k-33];bob+=gait*(1+(k%4)*.5f);
            if(k==47)bob+=3*std::round(sin(t*8));
        }
    }
    if(k==18)hair=0x9a4332;
    if(k==15)hair=0xb97826;
    if(k==17||k==13)hair=0xacaba6;
    if(k==21||k==27)hair=0xb44d31;
    if(k==29)hair=0xe6a04b;
    if(k==31)hair=0xd4cfc5;
    if(look.hair)hair=wardrobe::hues[look.hair-1];
    struct Build {float waist,head,step,lean,arm,fall;};
    constexpr Build shape[]={
        {17,21, 7, 2, 1, 3}, {18,20, 6,-2, 4, 5}, {22,23, 8, 5, 6, 2}, {16,21, 9,-4, 3, 7},
        {21,24, 6, 2, 4, 4}, {17,20, 7,-1, 0, 6}, {16,22,10, 4,-2, 8}, {17,21, 8,-3, 2, 2},
        {18,23, 9, 1, 3, 5}, {16,20,10, 6, 5, 4}, {20,22, 6,-2, 4, 3}, {19,21, 6,-4,-1, 7},
        {20,23, 8, 3, 5, 2}, {21,22, 7, 1, 1, 6}, {16,21, 9, 3,-2, 8}, {23,24, 5,-3, 7, 5},
    {23,22,6,4,5,6}, {17,20,7,-1,0,3}, {17,21,10,4,4,4}, {21,22,7,1,3,6}, {22,22,6,2,6,4}, {16,21,9,-4,4,5}, {18,21,7,-3,4,6}, {18,22,8,3,1,4}, {19,20,10,6,5,2}, {23,24,6,5,4,6}, {16,22,8,-1,2,5}, {20,21,6,-2,4,6}, {20,22,7,4,4,4}, {17,22,9,-3,2,7}, {21,24,7,2,6,4}, {16,24,6,-4,5,8},
    {16,20,6,-5,1,3},{19,24,8,2,4,8},{22,23,10,-2,2,7},{18,22,7,5,5,6},{21,21,9,1,3,5},{17,20,6,-3,1,4},{20,24,8,4,4,3},{16,23,10,0,2,8},{19,22,7,-4,5,7},{22,21,9,3,3,6},{18,20,6,-1,1,5},{21,24,8,-5,4,4},{17,23,10,2,2,3},{20,22,7,-2,5,8},{16,21,9,5,3,7},{19,20,6,1,1,6},{22,24,8,-3,4,5},{18,23,10,4,2,4},{21,22,7,0,5,3},{17,21,9,-4,3,8}};
    static_assert(std::size(shape)==castSize-48);
    auto build=k>=48?shape[k-48]:Build{18,22,7,0,0,float(2+k%5)};
    if(k>=48){
        float pulse=sin(t*(3.3f+(k%4)*.7f)+k);
        if(hurt){
            walk=-.2f*build.step*pulse;lift=-.32f-.035f*build.fall;
            punch-=build.arm*.08f;bob+=build.fall+2*pulse;
        }else if(!pose){
            punch+=walk*build.lean*.027f;bob-=abs(walk)*build.step*.25f;
            lift+=.12f*pulse+abs(lift)*build.lean*.065f;
        }
    }
    for(int s:{-1,1}){
        float foot=s*(10+walk*build.step),fy=-6-abs(lift)*4-max(0.f,s*walk)*build.step;
        line(s*7,-26,foot,fy,14,ink);
        line(s*7,-26,foot,fy,8,0x42466a);
        disc(foot+2,fy,10,5,ink,1);box(foot-6,fy+2,17,2,milk);
    }
    tr.y+=bob*size;
    tr.x+=size*dir*(build.lean*(.4f+abs(walk)*.5f)+(hurt?-build.fall:0));
    float bx=-23-punch*5,by=-31+walk*5-lift*10;
    if(k==devId){
        bx=-35-punch*4;by=pose?-50:-34-lift*5;
        if(raise>0){bx=-36-7*raise;by-=61*raise;}
    }
    if(k==devId){bx+=gesture*13;by-=gesture*(14+5*sin(phase*7));}
    if(k==1){bx+=gesture*17;by-=gesture*20;}
    line(-12,-44,bx,by,14,ink);line(-12,-44,bx,by,9,f.shade);disc(bx,by,6,7,sc);
    disc(0,-36,build.waist,19,f.shade,3);oval(2,-39,build.waist-2,15,f.color);
    box(-16,-28,32,5,ink);box(0,-28,7,4,gold);
    if(k==1||k==2||k==6||k==8){
        box(-10,-50,5,22,milk);box(9,-50,5,22,milk);box(-16,-35,32,4,gold);
    } else if(k==3){
        poly(milk,{{-9,-52},{14,-51},{5,-31}});poly(red,{{4,-49},{9,-35},{4,-30},{1,-36}});
    } else {box(-12,-43,12,8,milk);box(-10,-41,8,3,red);}
    if(k==devId){disc(0,-36,18,19,0x252739,3);oval(2,-39,16,15,0x343649);}
    wardrobe::suit(k,look,f.color);
    if(outfit&1){
        disc(0,-36,17,17,0x243761,2);line(-13,-31,10,-47,5,0x42ebdb);
        box(-12,-27,25,4,0x42ebdb);
    }
    if(outfit&6){
        box(-11,-43,23,13,ink);box(-10,-42,21,11,outfit&4?gold:milk);
        for(int j=0;j<4;j++)box(-8+4*j,-39,2,5,ink);
    }
    float reach=pose?8:punch*30;
    float hx=24+reach+build.arm,hy=(pose?-56:-36)-punch*6-lift*9-walk*3;
    if(raise>0&&k==devId){hx=35+6*raise;hy=by;}
    if(k==0&&!look.weapon){hx-=gesture*15;hy-=gesture*5;}
    if(k==devId){hx+=gesture*9;hy-=gesture*(13-5*sin(phase*7));}
    if(grip){hx=grip->x+3;hy=grip->y-3;}
    line(12,-44,hx,hy,16,ink);line(12,-44,hx,hy,11,f.color);
    line(17,-44,hx,hy,5,f.shade);
    tr.y+=size*(hurt?-4:0);
    if(!look.head&&(k==2||k==5||k==7||k==9)){
        disc(-23,-77,14,17,hair);disc(-29+sin(t*5+walk)*2,-85+sin(t*3)*2,8,10,hair);
        line(-24,-83,-15,-69,5,gold);
    }
    if(k==devId&&!look.head)developerHead(sc,hurt,look,clamp(-walk*6.f-punch*8.f+lift*6.f+(hurt?9.f:0.f),-13.f,13.f),punch,pose);
    else{
    if(!look.head)disc(-2,-71,24,23,hair,2.5);
    disc(-22,-64,6,7,sc);
    disc(2,-68,build.head,21,sc,2.6f);
    oval(8,-66,17,15,k>=4||look.skin?sc:k==1?0xd38856:k==2?0xffab68:0xffcb92);
    }
    if(!look.head){
    if(k==4){
        for(int j=0;j<5;j++)disc(-17+j*8,-85-(j%2)*4,8,8,ink,1);
        disc(-20,-70,8,11,f.color);line(-20,-66,-12,-56,3,ink);disc(-9,-56,4,2,pale,1);
    }
    if(k==5||k==7){
        disc(-10,-91,12,10,hair);
        for(int j=0;j<4;j++)oval(-16+j*9,-84,9,6,hair);
        line(-22,-81,-11,-94,4,k==5?gold:f.color);disc(-22,-58,3,4,gold,1);
        if(k==5)poly(gold,{{-18,-87},{-36,-92},{-27,-77}});
    }
    if(k==6||k==9){
        disc(-1,-86,23,12,k==6?red:f.shade);
        box(k==6?-24:-34,-86,57,7,ink);box(k==6?-22:-32,-85,53,4,f.color);
        if(k==6){oval(5,-54,16,7,ink);oval(6,-56,8,3,milk);}
        else for(int j=0;j<3;j++)poly(hair,{{-16.f+j*9,-80},{-9.f+j*9,-74},{-3.f+j*9,-81}});
    }
    if(k==8){
        oval(1,-87,23,8,hair);disc(-20,-74,8,12,red);
        for(int j=0;j<4;j++)line(1,-89,7+j*4,-99+j,5,hair);
        oval(7,-58,12,4,hair);
    }
    if(k==0){
        for(int i=0;i<4;i++) poly(hair,{{-23.f+i*10,-81},{-29.f+i*10,-98.f-i%2*4},{-4.f+i*10,-84}});
        poly(hair,{{-21,-73},{-15,-87},{17,-88},{-3,-82}});
        oval(5,-54,11,6,hair);oval(7,-56,8,3,milk);
    }
    if(k==1){
        oval(3,-56,19,11,ink);oval(7,-56,10,4,milk);
        disc(-2,-84,24,15,gold,2.5f);box(-26,-86,50,6,0xf19623);
        box(-5,-100,9,16,ink);box(-3,-99,5,15,0xffef76);
        box(-28,-85,59,8,ink);box(-26,-83,55,4,gold);
    }
    if(k==2){
        oval(-13,-80,10,13,hair);
        disc(-2,-86,23,10,f.color); box(-24,-85,55,7,ink);box(-22,-84,51,4,f.color);
        envelope(0,-90,10);disc(-23,-60,3,3,gold,1);
    }
    if(k==3){
        poly(ink,{{-22,-70},{-25,-91},{-9,-87},{23,-99},{20,-83},{-13,-80}});
        line(-10,-85,17,-92,2,pale);
    }
    }
    wardrobe::hat(k,look,hair,sc,f.color);
    if(k!=devId||look.head){
    for(int j:{0,1}){
        float ex=-4+j*19,ey=-69-(pose?2.f:0);
        if(hurt){
            line(ex-4,ey-4,ex+4,ey+4,3,ink);line(ex+4,ey-4,ex-4,ey+4,3,ink);
        } else {
            if(k==4||k==7)disc(ex,ey,7,7,milk);
            else if(k==3) {box(ex-9,ey-7,18,14,ink);box(ex-7,ey-5,14,10,milk);}
            else oval(ex,ey,7,6,milk);
            if(!calm&&std::fmod(t+k*.51f,3.4f)<.085f)line(ex-6,ey,ex+6,ey,3,ink);
            else{
                float lookX=ex+2+glance*2,lookY=ey+gesture*(k==1?3:k%2);
                oval(lookX,lookY,3,mood==-1?3:5,ink);oval(lookX+1,lookY-2,1.3,1.3,milk);
                if(mood==-1)line(ex-6,ey-3,ex+6,ey-3,3,sc);
            }
            float tilt=pose||mood==1?-1.f:abs(punch)>.6f||mood==-2?3.4f:mood==-1?0.f:1.9f-gesture;
            line(ex-7,ey-7+(j?tilt:-tilt),ex+6,ey-7+(j?-tilt:tilt),3,ink);
        }
    }
    if(k==3){line(-23,-72,-10,-70,3,ink);box(4,-71,4,3,ink);}
    if(hurt) oval(6,-55,5,6,ink);
    else if(abs(punch)>.86f&&!pose){oval(7,-55,5,4,ink);oval(7,-53,3,1,red);}
    else if(pose){oval(6,-55,8,4,ink);line(1,-56,11,-56,3,milk);}
    else if(mood==-1)oval(6,-55,4,4,ink);
    else if(mood==-2){line(1,-54,5,-57,2,ink);line(5,-57,13,-56,2,ink);}
    else if(mood==1){line(0,-57,7,-54,3,ink);line(7,-54,15,-58,3,ink);}
    else if(k==2||k==3||k>=4) {line(1,-55,13,-57,3,ink);line(12,-56,15,-59,2,ink);}
    if(!look.beard&&!look.head&&(k==0||k==1)) {oval(2,-60,7,3,hair);oval(13,-60,7,3,hair);}
    }
    wardrobe::extras(k,look,f.color);
    if(hurt){
        float drift=sin(t*5+k);
        oval(-26,-67+5*drift,3.8,5.6,0x6eedff);
        line(-28,-83,-34,-88+4*drift,3,gold);line(-30,-76,-39,-78,3,gold);
    }else if(k>=48&&abs(walk)>.6f){
        float u=std::fmod(t*3.f+.1f*k,1.f);
        oval(-24-11*u,-70+13*u,3,4,0x81dffa,int(220*(1-u)));
    }
    int gear=look.weapon?look.weapon-1:k;
    if(k==1&&gesture>.01f){
        disc(bx+1,by,6,6,gold,2);line(bx+1,by,bx+1,by-4,2,ink);line(bx+1,by,bx+4,by+2,2,ink);
    }
    if(gear==devId&&!grip){
        if(!away&&gesture>.01f)for(int j=0;j<14;j++){
            float u=j/14.f,v=(j+1)/14.f;
            auto wire=[&](float a){return by+17+sin(a*12+phase*6)*gesture*5;};
            line(bx+(hx-bx)*u,wire(u),bx+(hx-bx)*v,wire(v),2,ink);
        }
        if(!away){
            pcMouse(bx-1,by-7,0xff426d,true);pcMouse(hx+5,hy-6,0x37ffe2,true);
        }
        disc(bx+4,by+3,5,5,sc);
    }else if(!grip)tool(gear,hx+4,hy-2,pose?.42f:.28f+punch*1.32f);
    if(k!=devId)oval(7,-63,4,3,sc);
    disc(hx-3,hy+3,6,6,sc);
    line(hx-5,hy+2,hx-1,hy+2,1.5,ink);
    tr=old;
}
#else
#include "kleider.hpp"
#endif
