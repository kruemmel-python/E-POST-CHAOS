# Kampfschule für E-POST CHAOS 1.2.0

## Den eigenen Stil finden

Im regulären Plattformkampf lassen sich vier Plätze mit Menschen oder Computergegnern besetzen. Unter **Extras → Figureneditor → F3** stellst du Spezial und Finale für die markierte Rolle ein. Mit **↑ ↓** wählst du die Zeile, mit **← →** änderst du die Auswahl. **Esc** führt zum Editor zurück. **Enter** auf „Übernehmen“ speichert deine Auswahl im lokalen Profil. Die rechte Seite zeigt die KI-Persönlichkeit der Rolle. Unter **F2** findest du Lernoptionen und Liga.

Im **modernen Kampfsystem** hat jede der 48 Rollen einen Berufstrick, drei Alternativen, zwei Finales und eine passive Fähigkeit. Die Auswahl im Editor gilt für die lokal gespielte Rolle. Während des regulären Spiels kannst du die Technik für die laufende Partie wechseln. Das geht auch auf einem Gastplatz.

| Aktion | Eingabe |
| --- | --- |
| Nächster Berufstrick | Block + Ladeschlag + Sprung |
| Anderes Finale | Block + Ladeschlag + Sprung + Richtung |
| Aktiver Berufstrick | Spezial ohne Richtung |
| Gewähltes Finale | Spezial bei voller Leiste oder mit Stempelkarte |

Die Rettung außerhalb der Bühne hat Vorrang. Das gemeinsame Finale bleibt möglich, wenn beide Teammitglieder nah beieinander gleichzeitig Spezial mit voller Leiste drücken. Die **klassische Variante** schaltet die neuen Kombinationen, passiven Fähigkeiten, den Compiler und die Geschosskollisionen aus. Die vertrauten Techniken aus [Version 1.1.0](Figuren110.md) bleiben verfügbar. Die Hinweise gelten für den regulären Kampf. Fahrzeug- und Sondermodi haben eigene Regeln.

## Neue Techniken

Die Namen beziehen sich auf die selbst belegbaren Aktionen. Eine Richtung meint links oder rechts. Du kannst Block und Ladeschlag für eine Kombination gedrückt halten und die dritte Taste antippen.

| Technik | So nutzt du sie |
| --- | --- |
| Bodenangriff | Am Boden Schlag und Ladeschlag zusammen drücken. |
| Situationsfinisher | Dieselbe Eingabe mit mindestens 50 Punkten auf der Finalleiste gegen ein nahes Ziel ab 140 % Stress. Die Abmahnung hat eine längere Vorwarnung. |
| Luftserie | Triff in der Luft mit einem Schlag. Schlage erneut zu, sobald der erste Angriff ausläuft. Bis zu drei weitere Luftschläge sind möglich. |
| Kantenhalt | Beim Fallen direkt neben der Plattform ohne Richtung blocken. Du hältst dich bis zu 48 Simulationsschritte fest. Mit Sprung geht es zurück, mit Schlag befreist du dich. |
| Wandlauf | Neben einer Plattform Block und die Richtung zur Wand halten. Zum Absprung von der Wand weg steuern und springen. |
| Vier Wurfrichtungen | Am Boden Block + Schlag + Richtung zum Greifen. Schlag halten und mit der gewünschten Richtung loslassen. Sprung wirft hoch, Block ohne Richtung drückt nach unten. |
| Perfektes Ausweichen | Block + Richtung unmittelbar vor dem Treffer. Trifft der Angriff in den ersten drei Schritten deiner Rolle ein, kannst du nach dem Ausweichen kontern. |
| Konterduell | Treffen zwei Ladeschläge gleichzeitig aufeinander, gewinnt die um mindestens sechs Schritte länger geladene Attacke. Bei kleinerem Unterschied prallen beide zurück. |
| Geschosskollision | Feindliche Geschosse neutralisieren sich beim Aufeinanderprallen. Ein Finale durchdringt gewöhnliche Geschosse. Ralfs kabelgebundene Mäuse und seine Knotenfallen bleiben davon ausgenommen. |
| Kombobrecher | Während einer Betäubung Block + Ladeschlag + Schlag drücken. Kostet 30 Punkte Finale und braucht fünf Sekunden bis zum nächsten Einsatz. |
| Teamrettung | Block + Ladeschlag + Spezial schleudert einen nahen, abstürzenden Kollegen zurück zur Bühne. Mit Ralf und Torsten zusätzlich Schlag drücken. |
| Reparatur | Bei beschädigten Hindernissen nutzt Torsten Block + Ladeschlag + Spezial zum Reparieren. |

## Ralfs Compiler

Erfolgreiche Treffer füllen eine eigene Leiste. Ein Treffer zahlt den verursachten Stress plus vier Punkte ein, bis höchstens 100. Halte **Block + Ladeschlag**. Mit **Schlag** wählst du den nächsten Befehl, mit Richtung links und Schlag den vorherigen. **Spezial** führt ihn aus. Die Anzeige an Ralf zeigt Auswahl und Ladung. Die folgenden Bezeichnungen sind Befehlsnamen im Spiel.

| Befehl | Kosten | Wirkung |
| --- | ---: | --- |
| DEBUG | 12 | Zeigt drei Sekunden lang aktive Nahkampfzonen, Geschossbereiche und Zielpunkte. |
| REBOOT | 18 | Löscht Betäubung, Störung, Energieleck, Pixeleffekt und die Blockbelastung. |
| CTRL + Z | 25 | Nimmt binnen 3,5 Sekunden die Hälfte des letzten Treffers zurück. Die bekannte Positionsrückkehr mit Spezial und Sprung bleibt getrennt davon verfügbar. |
| COPY & PASTE | 20 | Kopiert den Berufstrick des letzten Spezialgegners oder des nächsten Gegners. |
| GARBAGE COLLECTOR | 20 | Entfernt feindliche Geschosse in der Nähe. |
| MULTITHREADING | 35 | Zwei kurzlebige Kopien unterstützen Ralfs Standardschläge für drei Sekunden mit weiteren PC-Mäusen. |
| HOTFIX | 18 | Repariert zerstörte Hindernisse der Bühne. Ist alles intakt, bleibt die Ladung erhalten. |
| MEMORY LEAK | 30 | Nahe Gegner verlieren über 2,5 Sekunden bis zu 25 Punkte ihrer Finalleiste. |
| SEGMENTATION FAULT | 30 | Versetzt die Umgebung in Pixelbewegung und stört die Spezialangriffe naher Gegner. |
| GIT REVERT | 45 | Stellt die Grundpositionen der Plattformen und die Hindernisse wieder her und beendet das laufende Ereignis. |
| KR COMPILER GODMODE | 100 | Öffnet das Build-Protokoll. Nach der Vorwarnung folgen eine Druckwelle und zwei fliegende Fehlermeldungen. Auch die neuen Treffer füllen die Leiste wieder auf. |

Die fünf Forschungsformen und die KR-IDE aus [Ralfs Entwicklungsumgebung](Figuren110.md#ralfs-entwicklungsumgebung) sind weiterhin über die bisherigen Tastenkombinationen erreichbar. Für das geheime KR-IDE-Finale muss das erste Finale gewählt sein.

## Neue Kolleginnen und Kollegen

| Figur | Abteilung | Berufstrick | Erstes Finale |
| --- | --- | --- | --- |
| Holger | Betriebsarzt | Riesenspritze | Kollektive Krankschreibung |
| Gabi | Lohnbuchhaltung | Taschenrechner | Gehaltskürzung |
| Norbert | Lagerverwaltung | Inventurscanner | Vollständige Inventur |
| Sandra | Marketing | Werbebanner | Viraler Wahnsinn |
| Jürgen | Fuhrparkleitung | Radkreuz | Dienstwagenlawine |
| Nicole | Kundenservice | Headset | Endlose Warteschleife |
| Manfred | Elektronik | Lötkolben | Überspannung |
| Walter | Nachtwache | Taschenlampe | Totale Verdunkelung |
| Anke | Rechtsabteilung | Gesetzbuch | Einstweilige Verfügung |
| Marcel | Mediengestaltung | Grafiktablett | Pixelkatastrophe |
| Silke | Controlling | Excel-Tabelle | Budgetvernichtung |
| Detlef | Betriebsfeuerwehr | Feuerwehrschlauch | Jahrhundertflut |
| Yvonne | Personalentwicklung | Motivationskarten | Zwangsteambuilding |
| Frank | Externer Berater | Präsentationskoffer | 800-Folien-Präsentation |
| BUG-404 | Entlaufener Programmfehler | Fehlerfenster | Systemabsturz |

## Alle 48 Rollen im Überblick

Die Namen des Standardangriffs und des ersten Finales stehen in der Personalakte. Die folgenden Alternativen stehen direkt zur Verfügung. Die passive Fähigkeit wirkt automatisch. Ihre genauen Werte findest du im Figureneditor unter **F3**.

| Rolle | Alternative 1 | Alternative 2 | Alternative 3 | Zweites Finale | Passiv |
| --- | --- | --- | --- | --- | --- |
| Klaus | Espressodoppio | Mokkawolke | Becherwurf | Letzte Kanne | Bohnenvorrat |
| Torsten | Kabelrolle | Ratschenhieb | Ersatzteil | Generalinspektion | Isolierung |
| Kerstin | Fensterbrief | Luftpost | Kettenbrief | Poststurm | Eilmarke |
| Stefan | Überstunden | Schichtpfiff | Vorladung | 24-Stunden-Dienst | Schichtzulage |
| Ingo | Sicherung | Absturzbericht | Routerwurf | Werkseinstellung | Fallback |
| Rita | Schaumspur | Besenfeger | Putzeimer | Frühjahrsputz | Rutschfest |
| Lutz | Sackkarrenstoß | Zustellstopp | Luftfracht | Speditionskette | Ladungsgurt |
| Birgit | Umleitung | Durchwahl | Antwortbogen | Serienbrief | Freizeichen |
| Dieter | Satzspiegel | Patronenstoß | Doppeldruck | Rotationspresse | Reservefarbe |
| Alex | Probeschwung | Spickzettel | Prüfungssprung | Zum Chef bestellt | Lernkurve |
| Ralf | Doppelfenster | Pointerstoß | Codewelle | Kernel Panic | Testabdeckung |
| Horst | Kehrbesen | Kellerflut | Schlüsselbund | Hausverbot | Hausrecht |
| Dagmar | Schwärzung | Auskunft | Datenschauer | Anonymisierung | Widerspruch |
| Bernd | Ruhezone | Protokoll | Tischklopfen | Urabstimmung | Einspruch |
| Karin | Suppentopf | Nachschlag | Salzstreuer | Mittagsansturm | Kostprobe |
| Pascal | Farbkopie | Verkleinerung | Abpausen | Endloskopie | Zweiter Versuch |
| Siggi | Kontrollgang | Sperrband | Alarmknopf | Platzverweis | Stichprobe |
| Bodo | Münzrolle | Buchungssatz | Centregen | Bilanzstichtag | Rücklage |
| Petra | Urlaubsantrag | Aktensturz | Mahnung | Abfindung | Sonderurlaub |
| Fred | Rollbrett | Frachtbrief | Laderampe | Doppelachse | Freie Fahrt |
| Kevin | Synchronisieren | Bitstrom | Smartboard | Cloudbruch | Schnellzugriff |
| Monika | Fristablauf | Notizzettel | Büroklammer | Jahresplanung | Pufferzeit |
| Uwe | Schlüsselwurf | Einlass | Ausgang | Drehkreuz | Ersatzschlüssel |
| Heinz | Phasenstoß | Blitzbogen | Sicherungskasten | Hochspannung | Ladung |
| Sabine | Prüfstempel | Freigabe | Rückruf | Serienfehler | Prüffrist |
| Günther | Löschdecke | Schaumfächer | Warnsignal | Brandmauer | Atemschutz |
| Olaf | Felgenflug | Spurwechsel | Vollbremsung | Vollgas | Bodenhaftung |
| Mandy | Rufglocke | Wartezone | Gästekarte | Empfangskomitee | Willkommensbonus |
| Wolfgang | Helmwurf | Absperrung | Schutzkreis | Nullrisiko | Sicherheitsabstand |
| Renate | Springerdienst | Wochenplan | Doppelschicht | Dienstplanlotterie | Zeitausgleich |
| Jens | Ping | Patchkabel | Portfreigabe | Serverumzug | Leitung frei |
| Herbert | Pausenbrot | Zeitlupe | Gehstockwirbel | Rentenerhöhung | Seniorenbonus |
| Chat-Bert | Prognose | Neuberechnung | Promptsalve | Antwortlawine | Kontextfenster |
| Holger | Impfpass | Stethoskop | Blitzvisite | Große Sprechstunde | Erste Hilfe |
| Gabi | Nettolohn | Sonderzahlung | Abzug | Steuerprüfung | Urlaubsgeld |
| Norbert | Bestandsliste | Barcode | Eilzählung | Lagerauflösung | Sollbestand |
| Sandra | Streuwurf | Kampagne | Messewand | Werbepause | Sendezeit |
| Jürgen | Probefahrt | Wagenheber | Parklücke | Flottenwechsel | Freikilometer |
| Nicole | Freisprechen | Rückfrage | Durchstellen | Hotline-Hölle | Musikpause |
| Manfred | Lötzinn | Lichtbogen | Widerstand | Kurzschlusskette | Reststrom |
| Walter | Rundgang | Lichtkegel | Nachtschreck | Mitternacht | Wachsamkeit |
| Anke | Eilantrag | Widerspruch | Aktenzeichen | Letzte Instanz | Fristverlängerung |
| Marcel | Pinselstrich | Druckauftrag | Filter | Neues Format | Retusche |
| Silke | Summenformel | Diagramm | Zeilenumbruch | Jahresabschluss | Hochrechnung |
| Detlef | Verteiler | Schlauchrolle | Wasserwand | Große Löschübung | Feuerfest |
| Yvonne | Workshop | Leitbild | Impulskarte | Gruppendynamik | Bonuspunkt |
| Frank | Flipchart | Stundensatz | Strategiepapier | Honorarabrechnung | Beratervertrag |
| BUG-404 | Nullzeiger | Abbruch | Ausnahme | Endlosschleife | Fehlertoleranz |

## 960 Darstellungen

Zu jedem der 48 Originale gibt es 19 zusätzliche Kostüme. Die sieben neuen Looks ergänzen die [Garderobe aus Version 1.1.0](Figuren110.md#garderobe-und-figureneditor).

| Neuer Look | Freischaltung im Profil |
| --- | --- |
| Labor | Sofort |
| Kupfer | 4 K. o. |
| Galaxie | 8 abgeschlossene Runden |
| Eiszeit | 12 K. o. |
| Punk | 12 abgeschlossene Runden |
| Roboter | 25 K. o. |
| Papierflieger | 15 abgeschlossene Runden |

Alte Editorstände mit 21 oder 33 Rollen werden beim nächsten Speichern übernommen. Neue Rollen beginnen in ihrer Originalkleidung. Kostüme und Werkzeuge verändern die Trefferzone nicht.

## KI, Gedächtnis und Trainingsliga

Die fünf neuen Stufen heißen **Regionalleitung**, **Konzernspitze**, **Automatik**, **Zentralrechner** und **Legende**. Die persönlichen Werte für Mut, Angst, Aggressivität, Schadenfreude, Teamfähigkeit, Risiko, Geduld, Rache, Lernbereitschaft und Hilfsbereitschaft beeinflussen auf diesen Stufen die Entscheidungen. Im Team achten die Figuren beispielsweise auf bedrohte Kollegen, in einem Mehrkampf zusätzlich auf gefährliche oder angeschlagene Gegner.

Klaus geht für Kaffee Umwege. Rita priorisiert die Person, die zuletzt ein Hindernis zerstört hat. Torsten repariert, wenn er Abstand zum Gegner hat. Stefan konzentriert sich auf den führenden Gegner und gibt Teamkollegen einen Grund, seinen Angreifer abzufangen. Ralf nutzt seinen Compiler abhängig von Ladung und Situation. Chat-Bert lässt sich gelegentlich zu einem überraschenden Rückwärtsmanöver hinreißen.

Unter **Extras → Figureneditor → F2** kannst du das lokale Lernen aktivieren. Es ist anfangs ausgeschaltet. Neben den bisherigen Häufigkeiten führt das Spiel pro Rolle sechs Zähler in `KI-Training.txt` im aktiven Profil.

| Zähler | Was erfasst wird |
| --- | --- |
| Siege | Gewonnene Partien, bei Teams der gemeinsame Sieg |
| Hilfe | Rettungen und Gegenangriffe zugunsten eines gerade betäubten Teammitglieds |
| Serien | Der vierte und jeder folgende Angriff derselben Art in Folge |
| Kaffeeklau | Kaffee vor einem gegnerischen Klaus in der Nähe einsammeln |
| Rückzüge | Nach einem Angriff auf dem Boden zügig vom nahen Angreifer weggehen. Das ist eine Spielbewegung, keine Einschätzung von Gefühlen. |
| Teams | Partien mit mindestens einem Teammitglied |

Mit **Lerndaten löschen** und einer zweiten Bestätigung setzt du die alten und neuen Zähler zurück. Solange das Lernen deaktiviert ist, werden keine neuen Daten hinzugefügt. Das Abschalten lässt gespeicherte Werte erhalten. Die Auswertung arbeitet mit abgeschlossenen lokalen Partien. Online-Partien, abgebrochene Spiele, Übungskämpfe, reine KI-Partien und die Trainingsliga werden nicht zum Lernen verwendet.

Eine neue Liga hat 47 Spieltage mit je 24 Partien. Bei 48 Rollen trifft jede genau einmal auf jede andere. Das ergibt **1.128 Duelle**. Eine bereits begonnene Saison aus Version 1.1.0 behält ihren Spielplan für 33 Rollen und 528 Begegnungen bis zum Saisonwechsel. Über **Neue Saison beginnen** wechselst du nach erneuter Bestätigung zum neuen Spielplan.

## Prüfung unter Windows

Nach einem aktuellen KR-Build im Projektverzeichnis mit PowerShell 7 aufrufen. Für die lange Duellreihe wird Python ab 3.10 benötigt. **Workers** legt die Zahl gleichzeitig simulierter Teilreihen fest.

```powershell
./Labor/Figuren120.ps1 -Balance -Workers 2 -Seed 2278000
```

Der erste Ausgabepfad gehört zum isolierten Prüfverzeichnis. Ohne `-Balance` laufen die sechs ausführbaren Prüfprogramme.

| Prüfprogramm | Gegenstand |
| --- | --- |
| `figurenprobe` | Grundangriffe, Treffer, Verfehlen, Blocken, alle 48 Rollen und alle 15 Stärken |
| `figuren110` | Bisherige Tastenkombinationen und Kampftechniken, fünf Eingabekanäle, Lernprofil, Ligapaarungen |
| `figuren120` | Alle 144 alternativen Spezialangriffe, 48 zweite Finales, Bewegungen, Compiler, Auswahl, Klassik, Übernahme der Liga und sechs Erinnerungswerte |
| `schicht` | Personalakten, Meisterkriterien, Lehrgang, Fortschritt, Wiederholungen und Kommentare |
| `matrix` | Simultane Angriffe, vertauschte Plätze und Verarbeitungsreihenfolge, Spiegelungen, Vorwarnung und Rücksetzung aller Grundfinales |
| `atelierprobe` | Pixelvergleich aller 960 Figurenbilder, Editor und Profilübernahme, vollständige Liga über 1.128 tatsächliche KI-Spiele, kompakter Gastdatensatz |

Der SDL-Software-Renderer erzeugt Vorschauen. Die dort verglichenen Pixeldaten unterscheiden das Aussehen der Figur. Die Prüfung umfasst keine physische Tastatur, Audioausgabe, Monitorfrequenz oder Internetverbindung.

Mit `-Balance` führt `Labor/figuren120.py` das Matrixprogramm mit vorher festgelegten Gegnerpaaren, Startwerten und Platzwechseln aus. Es prüft jede zurückgelieferte Eingabe, die tatsächlich verwendete Arena und die Spielregeln sowie Ergebnis, Zeitlimit und Vollständigkeit. Im Unterordner `Bilanz` bleiben die Aufträge und die Rohdaten erhalten. `Statistik.csv` enthält alle Einzelquoten. `RitaVergleich.csv` enthält den Paarvergleich. In beiden Dateien bedeutet Stufe −1 die Gesamtwertung.

- Im Hauptlauf trifft jedes der 1.128 Paare auf sechs klassischen Arenen und 15 KI-Stufen zweimal mit demselben Startwert und vertauschten Plätzen aufeinander. Die Einstellung verwendet drei Leben ohne Extras und Zufallsereignisse. Jede Rolle absolviert 564 Partien pro Stufe und 8.460 Partien insgesamt. Das ergibt **203.040 Duelle**.
- Die eigene Serie für Rita und Torsten umfasst **7.200 Duelle** mit den Startwerten 820001 bis 820020, allen sechs Arenen, allen 15 Stufen und beiden Platzfolgen. Eine Hälfte verwendet Standardregeln, die andere Hälfte deaktiviert Extras und Zufallsereignisse.
- Jede Siegquote teilt die Zahl der Siege durch alle Partien einschließlich Remis. Die angegebenen Extremwerte sind Beobachtungen aus dieser Serie. Sie erlauben keine Aussage über jeden einzelnen Gegner oder menschliche Spieler.

### Sieganteile im lokalen Lauf vom 19. Dezember 2026

Alle 210.240 Duelle endeten innerhalb des Simulationslimits. Die Zeile Gesamt im Hauptlauf fasst alle 15 Stufen zusammen. Bei gleich hohen oder niedrigen Werten nennt die Kurzansicht die erste Rolle in der Auswahl. Die vollständigen Tabellen stehen darunter.

| Stufe | Niedrigster Sieganteil | Höchster Sieganteil | Remis |
| --- | --- | --- | ---: |
| Praktikant | Alex 39,18 % | Marcel 60,46 % | 4 |
| Azubi | Alex 28,55 % | Norbert 58,33 % | 1 |
| Fachkraft | Petra 39,89 % | Marcel 61,88 % | 3 |
| Profi | Manfred 39,36 % | Marcel 60,28 % | 4 |
| Schichtleiter | Sabine 40,07 % | Marcel 58,69 % | 4 |
| Geschäftsführer | Manfred 41,13 % | Walter 62,77 % | 9 |
| Unkündbar | Birgit 39,01 % | Marcel 61,70 % | 6 |
| Teamleitung | Sabine 39,36 % | Marcel 60,11 % | 11 |
| Vorstand | Herbert 38,65 % | Marcel 62,77 % | 9 |
| Haus-KI | Herbert 38,48 % | Günther 62,06 % | 15 |
| Regionalleitung | Birgit 38,65 % | Chat-Bert 59,04 % | 14 |
| Konzernspitze | Birgit 38,83 % | Günther 59,22 % | 10 |
| Automatik | Birgit 40,43 % | Alex 59,93 % | 10 |
| Zentralrechner | Birgit 38,12 % | Alex 61,35 % | 15 |
| Legende | Birgit 35,82 % | Alex 64,89 % | 3 |
| Gesamt | Sabine 42,36 % | Marcel 57,94 % | 118 |

<details>
<summary>Alle 48 Rollen von Praktikant bis Teamleitung in Prozent</summary>

| Rolle | Praktikant | Azubi | Fachkraft | Profi | Schichtleiter | Geschäftsführer | Unkündbar | Teamleitung |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Klaus | 47,52 | 51,77 | 52,13 | 46,45 | 51,24 | 43,26 | 46,99 | 52,66 |
| Torsten | 44,50 | 54,08 | 46,45 | 45,92 | 51,95 | 46,63 | 56,38 | 52,48 |
| Kerstin | 51,60 | 44,86 | 49,29 | 46,99 | 49,47 | 48,76 | 45,21 | 43,26 |
| Stefan | 58,87 | 52,84 | 45,57 | 49,29 | 45,39 | 45,04 | 43,62 | 46,81 |
| Ingo | 48,76 | 43,26 | 47,34 | 42,55 | 41,84 | 46,81 | 43,97 | 43,79 |
| Rita | 46,81 | 49,11 | 47,70 | 46,63 | 50,53 | 44,15 | 51,06 | 57,09 |
| Lutz | 41,31 | 54,26 | 49,82 | 42,73 | 52,66 | 41,67 | 53,55 | 54,96 |
| Birgit | 50,53 | 49,29 | 49,82 | 48,94 | 41,84 | 48,05 | 39,01 | 41,84 |
| Dieter | 41,31 | 43,09 | 48,23 | 48,94 | 48,40 | 52,13 | 48,76 | 50,89 |
| Alex | 39,18 | 28,55 | 40,25 | 42,20 | 48,23 | 48,05 | 57,80 | 52,30 |
| Ralf | 47,70 | 49,65 | 43,26 | 54,61 | 45,04 | 59,93 | 39,54 | 42,38 |
| Horst | 47,52 | 53,90 | 51,24 | 56,74 | 49,11 | 50,71 | 46,28 | 47,16 |
| Dagmar | 54,08 | 47,70 | 50,00 | 46,10 | 47,87 | 47,16 | 51,42 | 48,76 |
| Bernd | 44,68 | 51,95 | 47,87 | 45,92 | 46,99 | 46,28 | 48,58 | 48,40 |
| Karin | 53,90 | 53,90 | 51,95 | 49,65 | 47,16 | 45,74 | 43,26 | 47,70 |
| Pascal | 42,73 | 42,02 | 48,23 | 51,06 | 52,84 | 58,51 | 51,06 | 53,55 |
| Siggi | 54,08 | 57,98 | 50,71 | 47,87 | 45,04 | 42,55 | 48,40 | 50,18 |
| Bodo | 52,84 | 48,58 | 44,68 | 49,82 | 46,81 | 49,47 | 45,21 | 47,34 |
| Petra | 46,10 | 42,55 | 39,89 | 48,58 | 45,39 | 47,16 | 50,00 | 45,39 |
| Fred | 47,70 | 55,67 | 54,79 | 51,95 | 54,61 | 51,60 | 52,84 | 59,57 |
| Kevin | 47,34 | 38,30 | 45,39 | 47,70 | 47,34 | 44,68 | 45,57 | 44,33 |
| Monika | 52,30 | 56,03 | 54,96 | 52,66 | 52,84 | 55,50 | 60,46 | 56,38 |
| Uwe | 44,15 | 53,19 | 50,35 | 49,11 | 49,82 | 45,21 | 46,81 | 46,99 |
| Heinz | 52,13 | 48,58 | 54,96 | 49,29 | 54,79 | 45,92 | 53,55 | 48,23 |
| Sabine | 45,57 | 44,86 | 44,50 | 45,92 | 40,07 | 44,68 | 43,44 | 39,36 |
| Günther | 45,74 | 46,10 | 55,67 | 53,90 | 55,67 | 56,91 | 56,38 | 56,91 |
| Olaf | 49,29 | 53,90 | 48,94 | 51,77 | 48,76 | 52,30 | 44,33 | 49,65 |
| Mandy | 50,00 | 45,57 | 50,35 | 50,35 | 45,74 | 50,71 | 48,58 | 44,50 |
| Wolfgang | 55,50 | 55,85 | 52,13 | 50,35 | 48,40 | 52,48 | 44,68 | 45,74 |
| Renate | 45,21 | 48,76 | 49,65 | 42,73 | 52,13 | 46,63 | 52,48 | 47,87 |
| Jens | 46,45 | 44,86 | 50,00 | 52,84 | 47,34 | 51,06 | 47,70 | 49,11 |
| Herbert | 52,84 | 53,01 | 45,57 | 47,87 | 46,10 | 44,86 | 44,15 | 45,57 |
| Chat-Bert | 54,79 | 53,55 | 55,85 | 59,04 | 55,85 | 57,45 | 57,62 | 58,69 |
| Holger | 49,65 | 51,42 | 45,39 | 46,81 | 48,05 | 42,91 | 46,63 | 47,34 |
| Gabi | 56,74 | 56,21 | 56,56 | 53,72 | 56,38 | 59,57 | 58,33 | 54,79 |
| Norbert | 52,13 | 58,33 | 54,79 | 52,13 | 56,03 | 54,96 | 52,13 | 51,60 |
| Sandra | 49,29 | 45,04 | 50,18 | 48,23 | 54,43 | 48,58 | 47,70 | 49,11 |
| Jürgen | 55,67 | 56,56 | 58,51 | 59,57 | 54,43 | 56,21 | 55,67 | 50,89 |
| Nicole | 59,22 | 53,55 | 54,61 | 55,50 | 53,90 | 51,60 | 48,23 | 51,42 |
| Manfred | 43,79 | 45,21 | 43,97 | 39,36 | 45,92 | 41,13 | 48,76 | 46,81 |
| Walter | 45,39 | 51,77 | 47,52 | 56,21 | 54,43 | 62,77 | 59,75 | 55,14 |
| Anke | 55,14 | 51,77 | 42,73 | 46,28 | 41,49 | 44,33 | 43,62 | 44,33 |
| Marcel | 60,46 | 57,45 | 61,88 | 60,28 | 58,69 | 61,35 | 61,70 | 60,11 |
| Silke | 50,18 | 48,94 | 53,37 | 49,47 | 53,90 | 53,55 | 55,50 | 59,04 |
| Detlef | 50,00 | 55,67 | 53,19 | 48,40 | 57,09 | 54,43 | 51,06 | 52,84 |
| Yvonne | 55,14 | 48,23 | 54,61 | 57,09 | 53,55 | 53,37 | 51,24 | 52,66 |
| Frank | 60,28 | 57,98 | 49,11 | 53,19 | 48,76 | 47,52 | 53,72 | 50,53 |
| BUG-404 | 53,19 | 44,15 | 55,50 | 56,56 | 54,96 | 54,08 | 56,21 | 51,60 |

</details>

<details>
<summary>Alle 48 Rollen von Vorstand bis Legende in Prozent</summary>

| Rolle | Vorstand | Haus-KI | Regionalleitung | Konzernspitze | Automatik | Zentralrechner | Legende | Gesamt |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Klaus | 47,87 | 46,63 | 54,61 | 51,60 | 51,24 | 48,40 | 46,99 | 49,29 |
| Torsten | 56,03 | 56,38 | 51,24 | 50,53 | 57,80 | 57,62 | 62,06 | 52,67 |
| Kerstin | 44,50 | 41,31 | 45,74 | 42,02 | 48,05 | 42,20 | 41,31 | 45,64 |
| Stefan | 45,04 | 44,33 | 49,82 | 42,02 | 43,09 | 42,91 | 50,00 | 46,97 |
| Ingo | 45,74 | 42,02 | 40,25 | 46,99 | 42,38 | 39,36 | 41,13 | 43,75 |
| Rita | 55,14 | 55,14 | 54,26 | 55,14 | 51,95 | 53,37 | 60,28 | 51,89 |
| Lutz | 56,91 | 52,84 | 55,85 | 52,30 | 58,51 | 59,57 | 57,80 | 52,32 |
| Birgit | 41,84 | 45,39 | 38,65 | 38,83 | 40,43 | 38,12 | 35,82 | 43,23 |
| Dieter | 49,47 | 53,19 | 51,06 | 53,19 | 50,00 | 46,99 | 51,95 | 49,17 |
| Alex | 52,30 | 61,35 | 53,01 | 55,14 | 59,93 | 61,35 | 64,89 | 50,97 |
| Ralf | 39,18 | 39,54 | 57,45 | 57,09 | 56,21 | 59,04 | 57,27 | 49,86 |
| Horst | 46,81 | 44,50 | 49,47 | 46,81 | 48,05 | 45,74 | 46,45 | 48,70 |
| Dagmar | 52,66 | 52,30 | 49,47 | 53,90 | 57,45 | 57,98 | 55,32 | 51,48 |
| Bernd | 50,18 | 52,48 | 49,82 | 46,28 | 48,94 | 52,13 | 50,35 | 48,72 |
| Karin | 42,73 | 47,34 | 49,29 | 44,15 | 46,63 | 45,74 | 39,89 | 47,27 |
| Pascal | 54,61 | 53,37 | 51,77 | 54,61 | 51,06 | 50,89 | 52,13 | 51,23 |
| Siggi | 46,63 | 48,76 | 49,47 | 52,48 | 48,40 | 54,26 | 54,96 | 50,12 |
| Bodo | 43,62 | 46,28 | 43,44 | 45,57 | 45,92 | 45,21 | 45,39 | 46,68 |
| Petra | 47,52 | 49,29 | 49,29 | 43,62 | 45,39 | 48,05 | 42,55 | 46,05 |
| Fred | 57,62 | 46,45 | 54,43 | 52,48 | 57,80 | 53,37 | 54,96 | 53,72 |
| Kevin | 48,05 | 51,24 | 44,15 | 50,53 | 45,74 | 44,33 | 45,39 | 46,00 |
| Monika | 53,37 | 50,18 | 52,30 | 48,23 | 48,23 | 51,24 | 51,06 | 53,05 |
| Uwe | 49,47 | 49,82 | 45,21 | 50,89 | 52,48 | 53,37 | 50,53 | 49,16 |
| Heinz | 49,65 | 52,66 | 53,19 | 48,40 | 57,45 | 56,03 | 57,62 | 52,16 |
| Sabine | 45,04 | 41,67 | 39,01 | 42,02 | 41,13 | 39,36 | 38,83 | 42,36 |
| Günther | 57,98 | 62,06 | 57,98 | 59,22 | 57,80 | 60,99 | 55,32 | 55,91 |
| Olaf | 44,50 | 47,70 | 48,05 | 50,18 | 47,34 | 45,57 | 47,70 | 48,66 |
| Mandy | 42,02 | 44,33 | 45,74 | 42,38 | 41,67 | 40,07 | 43,79 | 45,72 |
| Wolfgang | 48,05 | 48,05 | 43,44 | 48,05 | 44,33 | 45,39 | 48,58 | 48,74 |
| Renate | 51,95 | 49,29 | 48,94 | 53,01 | 56,91 | 54,79 | 48,40 | 49,92 |
| Jens | 47,16 | 47,70 | 48,94 | 45,92 | 44,68 | 48,05 | 46,45 | 47,88 |
| Herbert | 38,65 | 38,48 | 47,87 | 42,02 | 43,09 | 40,78 | 44,50 | 45,02 |
| Chat-Bert | 58,33 | 60,11 | 59,04 | 55,14 | 51,77 | 54,61 | 55,50 | 56,49 |
| Holger | 46,63 | 46,99 | 44,50 | 45,92 | 48,76 | 46,10 | 49,47 | 47,10 |
| Gabi | 59,93 | 58,51 | 54,26 | 52,13 | 54,43 | 54,96 | 54,96 | 56,10 |
| Norbert | 53,90 | 56,21 | 51,77 | 52,13 | 48,40 | 49,29 | 48,05 | 52,79 |
| Sandra | 48,40 | 47,87 | 48,23 | 48,58 | 53,72 | 50,71 | 50,53 | 49,37 |
| Jürgen | 53,37 | 49,65 | 55,32 | 53,90 | 48,94 | 51,77 | 50,35 | 54,05 |
| Nicole | 48,40 | 48,05 | 51,77 | 49,29 | 46,99 | 47,16 | 45,74 | 51,03 |
| Manfred | 47,16 | 50,35 | 46,28 | 49,29 | 53,19 | 50,71 | 51,42 | 46,89 |
| Walter | 55,14 | 57,45 | 54,08 | 57,27 | 56,56 | 53,90 | 55,14 | 54,83 |
| Anke | 43,26 | 44,15 | 44,33 | 45,74 | 44,68 | 43,97 | 45,04 | 45,39 |
| Marcel | 62,77 | 52,30 | 54,43 | 57,45 | 51,42 | 55,85 | 53,01 | 57,94 |
| Silke | 56,91 | 53,37 | 52,84 | 56,03 | 49,65 | 51,60 | 52,66 | 53,13 |
| Detlef | 53,01 | 52,13 | 50,18 | 53,72 | 49,11 | 48,23 | 43,97 | 51,54 |
| Yvonne | 53,55 | 50,89 | 53,72 | 52,13 | 46,81 | 46,28 | 46,28 | 51,70 |
| Frank | 54,61 | 53,37 | 53,72 | 52,13 | 55,32 | 54,61 | 57,80 | 53,51 |
| BUG-404 | 50,71 | 53,90 | 49,82 | 51,77 | 48,40 | 55,32 | 49,82 | 52,40 |

</details>

### Direkter Vergleich zwischen Rita und Torsten

Die beiden Figuren treffen je Stufe in 480 Partien aufeinander. Dieselben 20 Startwerte wiederholen sich über Stufen, Arenen, Platzwechsel und Regelsätze. Der Vergleich bündelt alle zu einem Startwert gehörenden Siege und bildet die Differenz zwischen Rita und Torsten. Remis tragen null bei. Der zweiseitige Permutationstest berechnet unter der Annahme vertauschbarer Vorzeichen, wie häufig bei allen 2²⁰ möglichen Vorzeichenwechseln eine mindestens so große absolute Differenz entsteht. Die Holm-Spalte berücksichtigt die 15 Einzelvergleiche gemeinsam. Für den separat betrachteten Gesamtvergleich entfällt diese Korrektur.

| Stufe | Rita | Torsten | Remis | p | p nach Holm |
| --- | ---: | ---: | ---: | ---: | ---: |
| Praktikant | 286 | 194 | 0 | 0,0023 | 0,0343 |
| Azubi | 209 | 270 | 1 | 0,0349 | 0,4890 |
| Fachkraft | 239 | 241 | 0 | 1,0000 | 1,0000 |
| Profi | 217 | 263 | 0 | 0,1758 | 1,0000 |
| Schichtleiter | 224 | 256 | 0 | 0,2958 | 1,0000 |
| Geschäftsführer | 262 | 217 | 1 | 0,1293 | 1,0000 |
| Unkündbar | 241 | 239 | 0 | 1,0000 | 1,0000 |
| Teamleitung | 238 | 239 | 3 | 1,0000 | 1,0000 |
| Vorstand | 235 | 238 | 7 | 0,9432 | 1,0000 |
| Haus-KI | 217 | 258 | 5 | 0,1728 | 1,0000 |
| Regionalleitung | 255 | 222 | 3 | 0,2510 | 1,0000 |
| Konzernspitze | 244 | 232 | 4 | 0,6663 | 1,0000 |
| Automatik | 246 | 230 | 4 | 0,5588 | 1,0000 |
| Zentralrechner | 232 | 246 | 2 | 0,7006 | 1,0000 |
| Legende | 241 | 236 | 3 | 0,8925 | 1,0000 |
| Gesamt | 3586 | 3581 | 33 | 0,9769 | — |

Standardregeln · Rita gewann 1834 Partien, Torsten 1756. 10 endeten unentschieden.

Ohne Extras und Ereignisse · Rita gewann 1752 Partien, Torsten 1825. 23 endeten unentschieden.

Über alle Stufen gewann Rita fünf Partien mehr als Torsten. Die Daten liefern mit p = 0,9769 keinen Hinweis auf einen allgemeinen Nachteil für Rita. Zwischen den Stufen gibt es deutliche Unterschiede. Auf **Azubi** gewann Rita 209 von 480 Partien, Torsten 270. Nach Berücksichtigung der 15 Vergleiche beträgt der p-Wert 0,4890. Auf **Praktikant** liegt Rita mit 286 zu 194 Siegen vorn. Dieser Vorteil bleibt auch nach der Korrektur auffällig (p = 0,0343).

### Was die Prüfung gezeigt hat

Der Hauptlauf zeigt bei **Alex** die größte Abhängigkeit von der KI-Stufe. Die Siegquote der Figur lag auf Azubi bei 28,55 %, auf Legende bei 64,89 %. Wer die Rolle zusammen mit anderen Figuren trainieren will, sollte die passende Stufe anhand der Einzelwerte wählen. Die Gesamtwerte reichen von 42,36 % bei Sabine bis 57,94 % bei Marcel. Die Reihe prüft das Duell mit der Standardausrüstung. Andere Techniken, Teamkonstellationen und der Großkampf können diese Verteilung verändern.

Die sechs Prüfprogramme liefen in einem eigenen Windows-x64-Verzeichnis. Nach dem Abgleich der Kommentarvarianten und der Compileraufladung prüft die Suite jetzt auch den Verbrauch beim Auslösen des Godmode und die neue Ladung durch seinen ersten Treffer.

| Prüfprogramm | Ergebnis am 19. Dezember 2026 |
| --- | --- |
| `figurenprobe` | 1.336 Prüfungen bestanden |
| `figuren110` | 1.336 Prüfungen bestanden |
| `figuren120` | 2.509 Prüfungen bestanden |
| `schicht` | 375 Prüfungen bestanden |
| `matrix` | 288 Prüfungen zu Plätzen, Spiegelung und Reihenfolge sowie 48 Grundfinales fehlerfrei |
| `atelierprobe` | 1.660 Prüfungen bestanden, 960 unterschiedliche Darstellungen |

Die Tabellen stammen aus dem letzten Durchlauf nach der Korrektur für gehaltene Kombinationen aus Block und Ladeschlag. In einer Stichprobe wurden für jede der 15 Stufen die ersten 24 Hauptlaufpartien wiederholt, deren Daten sich durch die Änderung gegenüber dem Vorlauf unterschieden hatten. Alle 360 Partien lieferten beim zweiten Lauf mit demselben Programm identische Ergebniszeilen.

Ein separater Test mit Ereignissen hatte auf den Arenen 34 und 36 fünf Partien am Zeitlimit gefunden. Nach der Änderung der Liefer- und Schutzeffekte endeten dieselben Partien mit den Startwerten 193830, 189766, 194115, 194145 und 194610 nach 4.759, 3.638, 3.642, 3.360 und 3.498 Schritten. Die fünf Ergebnisse wurden auf dem abschließenden Prüfstand erneut reproduziert. Ein vierstündiger Dauerlauf gehörte nicht zur Prüfung.
