# Kampfschule für E-POST CHAOS 1.3.0

## Schnellstart

Für einen ersten Versuch im modernen Kampfsystem eignet sich ein lokales Duell. Unter **Extras → Figureneditor → F3** wählst du einen Berufstrick, ein Finale und einen KI-Stil. Die vierte Zeile bietet den zur Figur gehörenden Stil oder einen von zehn frei wählbaren Stilen. Über **F5** liest du die Geschichte und erfährst, mit wem ein gemeinsames Finale möglich ist. **Esc** führt zum Editor zurück. Mit **Übernehmen** speicherst du deine Wahl im Profil.

Die Hinweise beziehen sich auf die regulären Plattformkämpfe mit bis zu vier Plätzen. Sondermodi wie Fahrzeugrennen, die Großkämpfe und das klassische Kampfsystem verwenden eigene Regeln. Die [bereits verfügbaren Techniken](Figuren120.md#neue-techniken) bleiben über ihre gewohnten Eingaben erreichbar. Die Begriffe „Schlag“, „Ladeschlag“ und „Block“ bezeichnen die selbst belegbaren Aktionen.

## Was während des Kampfes möglich ist

| Ziel | So klappt es |
| --- | --- |
| Perfekt ausweichen | Block und eine Richtung kurz vor dem Treffer drücken. Bei einem Treffer in den ersten drei Schritten deiner Rolle öffnet sich ein Konterfenster. |
| Kontern | Nach dem Block oder dem perfekten Ausweichen loslassen und Schlag antippen. Eine frühe Antwort trifft härter. Jede Rolle setzt ihr Werkzeug in Szene. |
| Rollenangriff | Während der letzten zehn Schritte einer Rolle Schlag drücken. So endet die Rolle mit einem Vorstoß. |
| Angriffe in der Luft verbinden | Mit einem Schlag in der Luft beginnen und kurz vor Ende der Erholungszeit erneut schlagen. Sprung, Block und Richtung steuern den ersten Schlag. |
| Von einer Wand abprallen | Beim Stoß gegen eine Plattformkante Sprung und die Richtung von der Wand weg drücken. Das funktioniert auch während der Betäubung. |
| Greifen und losreißen | Mit Block, Richtung und Schlag zugreifen. Wer festgehalten wird, kann nach dem ersten Schritt bis zum Wurf mit **Sprung und Schlag** entkommen. |
| Durch eine Plattform fallen | Auf einer oberen Etage Block und Sprung zusammen drücken. Die Figur fällt ein kurzes Stück durch die Plattform. |
| Einen Kollegen retten | Bei einem Absturz in Reichweite Block, Ladeschlag und Spezial kombinieren. Mit Ralf und Torsten zusätzlich Schlag drücken. |
| Werfen und fangen | Bei einem nahen Geschoss Block ohne Richtung halten und Schlag antippen. Ein goldener Kreis zeigt den Fang. Mit dem nächsten Schlag wirfst du das Geschoss zurück. |
| Reflektieren | Block und Ladeschlag zum ersten Kontakt halten. Die ersten drei Schritte des Blocks können Geschosse umlenken. Weder Fangen noch Reflektieren funktioniert bei Fallen, Umgebungsgefahren, Finales und kabelgebundenen Mäusen. |
| Spezial laden | Spezial und Ladeschlag zusammen halten, dann loslassen. Mit Ralf zusätzlich die Richtung wählen. Treffen zwei etwa gleich stark geladene Spezialschläge gleichzeitig aufeinander, prallen beide zurück. |
| Paketkombination | Bei zerstörten Paketen auf der Hauptplattform Schlag und Ladeschlag kombinieren. Der Bodenangriff schleudert zwei Bruchstücke weg. |
| Erschöpfung vermeiden | Zu langes Blocken oder mehrere Treffer in die Deckung führen zum Guardbreak. Danach muss sich die Figur kurz erholen, bevor sie erneut blocken kann. |

## Ralfs Entwicklungsumgebung

Mit jedem Treffer füllt Ralf seinen Compiler. **Block und Ladeschlag** halten und mit **Schlag** durch die Befehle wechseln. Mit Richtung links geht es rückwärts. **Spezial** startet den angezeigten Befehl. Die [ersten elf Befehle](Figuren120.md#ralfs-compiler) sind weiterhin vorhanden.

| Neuer Befehl | Kosten | Wirkung |
| --- | ---: | --- |
| Doppelklick Deluxe | 24 | Zwei Mäuse fliegen mit eigenen Geschwindigkeiten und Höhen in entgegengesetzte Richtungen. Danach folgt ein versetzter Rückflug. |
| Git Branch | 12 | Der erste Aufruf markiert eine Position für sechs Sekunden. Ein weiterer Aufruf tauscht Ralfs Standort mit der Markierung und erneuert die Zeit. |
| Drag & Drop | 25 | Zieht getroffene Gegner auf die andere Seite von Ralf. Der Griff über Spezial und Block bleibt separat verfügbar. |
| Taskmanager | 30 | Unterbricht einen nahen Angriff und verzögert den nächsten Trick. |
| Reality Rebuild | 100 | Öffnet die KR Compiler IDE. Ralf hebt beide Mäuse. Nach 69 Simulationsschritten folgt eine einzelne Druckwelle. Die Markierung zeigt die Reichweite. Rolle, Block oder Abstand schützen davor. |

**Hotfix** schließt zusätzlich ausgebrochene Plattformteile. **Memory Leak** überträgt bis zu 25 vorhandene Punkte vom gegnerischen Finalbalken auf Ralfs eigenen. **Multithreading** lässt die beiden Kopien auch bei aufgeladenen Schlägen, Seitwärtsangriffen und Kontern angreifen. Die [ursprünglichen Kombinationen](Figuren110.md#ralfs-entwicklungsumgebung) erlauben unter anderem das Kopieren eines gegnerischen Spezialangriffs, die Rückkehr zur vorherigen Position und den Bluescreen.

## 16 neue Rollen

| Rolle | Abteilung | Berufstrick | Finale | Rivale |
| --- | --- | --- | --- | --- |
| Günter Grafik | Mediengestaltung | Vektorexplosion | Konturenkollaps | Marcel |
| Sandra Sicherheit | IT-Sicherheit | Digitale Schutzwand | Quarantänezone | BUG-404 |
| Mehmet Motor | Fahrzeugtechnik | Turbolader | Vollgas im Parkhaus | Jürgen |
| Claudia Cloud | Cloud-Administration | Datengewitter | Wolkenbruch | Olga Ordnung |
| Benny Backup | Datensicherung | Wiederherstellung | Letzter Sicherungspunkt | Sven Schredder |
| Olga Ordnung | Qualitätsmanagement | Normierungsstrahl | ISO-Kontrolle | Claudia Cloud |
| Tim Ticket | Helpdesk | Ticketlawine | Priorität Rot | Ingo |
| Franzi Finance | Controlling | Budgetkürzung | Haushaltssperre | Silke |
| Viktor Virtual | Virtualisierung | Virtuelle Doppelgänger | Parallelbetrieb | Ralf |
| Lisa Laser | Drucktechnik | Laserfeuer | Vierfarbblitz | Dieter |
| Ronny Router | Netzwerktechnik | Verbindung unterbrochen | Funkloch | Jens |
| Paula Pause | Pausenaufsicht | Zwangserholung | Schicht im Schacht | Stefan |
| Sven Schredder | Aktenvernichtung | Papierwirbel | Konfettikanone XXL | Benny Backup |
| Erwin Energie | Gebäudetechnik | Stromüberladung | Energiewende | Heinz |
| Jenny Java | Softwareentwicklung | Endlosschleife | Garbage Collection | Chat-Bert |
| Günni Gewerkschaft | Arbeitnehmervertretung | Generalstreik | Tarifrunde | Frank |

| Rolle | Drei zusätzliche Berufstricks | Zweites Finale | Passive Fähigkeit |
| --- | --- | --- | --- |
| Günter Grafik | Knotenpunkt · Freisteller · Bézierbogen | Endloskurve | Rasterfang |
| Sandra Sicherheit | Passwortregen · Abschirmung · Schlüsseltausch | Null Vertrauen | Zwei Faktoren |
| Mehmet Motor | Ölspur · Drift · Pannenhilfe | Sechster Gang | Hubraum |
| Claudia Cloud | Regenschirm · Dunstkreis · Nimbus | Hochverfügbarkeit | Aufwind |
| Benny Backup | Archivkiste · Bandwechsel · Rollback | Doppelte Sicherung | Letzter Stand |
| Olga Ordnung | Prüfsiegel · Messlatte · Abweichung | Audit vor Ort | Prüfroutine |
| Tim Ticket | Eskalation · Warteschritt · Rückrufbitte | Rückstau | Erste Antwort |
| Franzi Finance | Bruttoschlag · Spesen · Etataufhebung | Rote Zahlen | Rückerstattung |
| Viktor Virtual | Snapshot · Scheinwelt · Spiegelbild | Virtuelles Büro | Reservekern |
| Lisa Laser | Fokus · Druckbogen · Bündelung | Lichtgeschwindigkeit | Restwärme |
| Ronny Router | Pingschlag · Portwechsel · WLAN-Stoß | Totalausfall | Frequenzwechsel |
| Paula Pause | Ruhekissen · Sofawurf · Pausengong | Soforturlaub | Erholung |
| Sven Schredder | Randbeschnitt · Streifenschnitt · Rundablage | Partikelschnitt | Aktenstaub |
| Erwin Energie | Drehstrom · Sicherung raus · Spannungsbogen | Umspannwerk | Blitzableiter |
| Jenny Java | Heapwurf · Stacktrace · Lambda | Ausnahmezustand | Objektpool |
| Günni Gewerkschaft | Transparent · Sprechchor · Trillerpfeife | Urabstimmung jetzt | Solidarität |

### 1.600 Darstellungen

Zu jedem der 64 Originale gehören 24 weitere Kostüme. Die neuen Looks ergänzen die [bisherige Garderobe](Figuren120.md#960-darstellungen). Für **Tiefsee** gibt es keine Voraussetzung, für **Rennteam** sechs abgeschlossene Runden, für **Mondbasis** 18 K. o., für **Varieté** 20 abgeschlossene Runden und für **Forstdienst** 35 K. o. Der Editor übernimmt vorhandene Figurenstände mit 21, 33 und 48 Rollen. Die neuen Figuren starten mit ihrer Originalkleidung.

## Die 50 Teamangriffe

Beide Figuren benötigen eine volle Finalleiste und müssen nah beieinander sein. Löst gemeinsam Spezial aus. Ein spielbereiter KI-Partner kann auf den Aufruf reagieren. Beide Leisten werden verbraucht. Ist eine andere Kombination gewählt, bleibt die Doppelschicht verfügbar. Die Tabelle nennt die Angriffsmuster. Reichweite, Wirkung und Flugbahnen sind je nach Duo verschieden.

| Paar | Angriff | Muster |
| --- | --- | --- |
| Ralf + Torsten | Systemüberlastung | Versetzte Druckwellen |
| Rita + Klaus | Koffein-Wisch-Tsunami | Wachsende Welle mit Geschoss |
| Stefan + Birgit | Unendliche Überstunden | Verzögerter Folgeangriff |
| Ralf + Chat-Bert | Künstliche Inkompetenz | Streuschuss und Nahschlag |
| Ingo + Torsten | Neustart mit Gewalt | Versetzte Druckwellen |
| Rita + Dieter | Hochdruck-Toner-Reinigung | Gegenläufige Fächer |
| Klaus + Karin | Frühstück der Vernichtung | Geschossregen |
| Ralf + BUG-404 | Unbehandelte Ausnahme | Einwärts gerichtete Geschosse |
| Günter Grafik + Marcel | Vektortapete | Gegenläufige Fächer |
| Sandra Sicherheit + Dagmar | Datenschutzkuppel | Schutz und Gegenstoß |
| Mehmet Motor + Jürgen | Dienstwagenrakete | Gemeinsamer Ansturm |
| Claudia Cloud + Jens | Gewitter im Rechenzentrum | Geschossregen |
| Benny Backup + Pascal | Doppelte Ablage | Verzögerter Folgeangriff |
| Olga Ordnung + Sabine | DIN-Schock | Versetzte Druckwellen |
| Tim Ticket + Nicole | Hotline unter Papier | Geschossregen |
| Franzi Finance + Silke | Haushaltsloch | Einwärts gerichtete Geschosse |
| Viktor Virtual + Kevin | Kopierarmee | Streuschuss und Nahschlag |
| Lisa Laser + Dieter | Laser-Toner-Fusion | Wachsende Welle mit Geschoss |
| Ronny Router + Jens | Verlorene Pakete | Einwärts gerichtete Geschosse |
| Paula Pause + Bernd | Pausenkorridor | Schutz und Gegenstoß |
| Sven Schredder + Dagmar | Aktenstaub | Wachsende Welle mit Geschoss |
| Erwin Energie + Heinz | Phasenverschiebung | Gegenläufige Fächer |
| Jenny Java + Ralf | Rekursive Pause | Verzögerter Folgeangriff |
| Günni Gewerkschaft + Bernd | Tarifgewitter | Entlastung und Aufwärtsschlag |
| Kerstin + Lutz | Völlig überfrankiert | Geschossregen |
| Alex + Pascal | Probezeit mal zwei | Streuschuss und Nahschlag |
| Horst + Günther | Wasser gegen Pulver | Wachsende Welle mit Geschoss |
| Siggi + Uwe | Doppelte Einlasskontrolle | Schutz und Gegenstoß |
| Bodo + Gabi | Verlustvortrag | Einwärts gerichtete Geschosse |
| Petra + Renate | Personalroulette | Verzögerter Folgeangriff |
| Fred + Olaf | Reifenexpress | Gemeinsamer Ansturm |
| Monika + Mandy | Besuchertermine | Geschossregen |
| Wolfgang + Anke | Sicherheitsparagraf | Schutz und Gegenstoß |
| Herbert + Holger | Gesundheitskur | Entlastung und Aufwärtsschlag |
| Norbert + Lutz | Lager räumen | Gemeinsamer Ansturm |
| Sandra + Yvonne | Gute Laune auf Rezept | Gegenläufige Fächer |
| Manfred + Detlef | Wasserkurzschluss | Versetzte Druckwellen |
| Walter + Horst | Nacht im Keller | Einwärts gerichtete Geschosse |
| Frank + Stefan | Jour fixe für immer | Verzögerter Folgeangriff |
| BUG-404 + Chat-Bert | Fehler mit Überzeugung | Streuschuss und Nahschlag |
| Sandra Sicherheit + Ronny Router | Router hinter Glas | Schutz und Gegenstoß |
| Mehmet Motor + Erwin Energie | Elektroantrieb | Gemeinsamer Ansturm |
| Claudia Cloud + Viktor Virtual | Wolkenkopien | Streuschuss und Nahschlag |
| Benny Backup + Sven Schredder | Archiv zum Mitnehmen | Verzögerter Folgeangriff |
| Olga Ordnung + Franzi Finance | Rundungsfehler | Einwärts gerichtete Geschosse |
| Tim Ticket + Paula Pause | Ticket auf Eis | Entlastung und Aufwärtsschlag |
| Lisa Laser + Günter Grafik | Vollfarbstrahl | Gegenläufige Fächer |
| Jenny Java + Klaus | Java extra stark | Geschossregen |
| Günni Gewerkschaft + Paula Pause | Gesetzliche Ruhezeit | Entlastung und Aufwärtsschlag |
| Rita + Detlef | Flur unter Wasser | Wachsende Welle mit Geschoss |

## KI und Training

Im modernen Kampf sind die zehn Stile ab Teamleitung aktiv. Die zusätzliche Gewichtung der zehn Charaktereigenschaften beginnt bei Regionalleitung.

| Stil | Beobachtbares Verhalten |
| --- | --- |
| Draufgänger | Überbrückt eine Lücke mit einem schnellen Seitwärtstrick. |
| Vorsichtiger Taktiker | Blockt einen erkennbaren Angriff frühzeitig. |
| Konterspezialist | Nutzt das Antwortfenster nach einem gegnerischen Angriff. |
| Fallensteller | Lädt eine Attacke für den heranlaufenden Gegner auf. |
| Gegenstandssammler | Nimmt auch für entferntere Gegenstände einen Umweg in Kauf. |
| Teamspieler | Schützt betäubte Kollegen und nutzt offene Treffergelegenheiten. |
| Opportunistischer Abstauber | Sucht bei hohem gegnerischem Stress einen Abschluss am Boden. |
| Rettungsspezialist | Hilft abstürzenden Kollegen und rollt an gefährlichen Kanten zur Mitte. |
| Chaotischer Unberechenbarer | Streut Vorwärts- und Rückwärtssprünge ein. |
| Strategischer Analyst | Blockt schwere Angriffe und greift dauernd blockende Gegner. |

Das freiwillige Lernen bleibt unter **Figureneditor → F2** lokal ein- und ausschaltbar. Es berücksichtigt abgeschlossene Partien mit Menschen. Zusätzliche Zähler in `KI-Training.txt` erfassen die Zeit auf hohen und niedrigen Plattformen, die Nähe zu Gegnern, erhaltene Hilfe, Rettungen und erfolgreiche Konter. Für die eigenen KI-Rollen merkt sich das Spiel, welche Angriffstypen sie häufig trafen und wie oft sie während eines Angriffs getroffen wurden. Daraus folgen beispielsweise frühere Sprünge, ein gezielter Griff gegen konternde Gegner und häufigere Ausweichbewegungen gegen Würfe. Es werden nur Summen gespeichert. Die Option **Lerndaten löschen** setzt auch die neuen Werte nach einer zweiten Bestätigung zurück.

Eine neue Liga hat 63 Spieltage mit je 32 Begegnungen, insgesamt 2.016 Duelle. Begonnene Saisons mit 33 oder 48 Figuren behalten ihren Spielplan. Die Einstellung **Neue Saison beginnen** wechselt nach Bestätigung auf den neuen Plan.

Am Ergebnisbildschirm zeigt **F4** für jeden Platz Treffer, zugefügten und erhaltenen Stress, Blocks, Konter und die längste Serie. Die konkrete Empfehlung hängt unter anderem von Erschöpfung, Abstürzen, wiederholten Spezialattacken und der Trefferzahl ab. Dafür muss das Lernen nicht aktiviert sein.

## Prüfung unter Windows x64

Nach dem regulären KR-Build im Projektverzeichnis mit PowerShell 7 aufrufen. Für die Duellreihe wird Python 3.10 oder höher benötigt. Die Option `-Workers` gibt die Zahl paralleler Simulationsprozesse an. Die Programme selbst werden nacheinander gebaut.

```powershell
./Labor/Figuren130.ps1 -Balance -Workers 4 -Seed 2278000
```

Der erste Ausgabepfad gehört zum isolierten Prüfverzeichnis. Ohne `-Balance` werden die sieben Einzelprogramme gebaut und geprüft. Sie verwenden die Spielimplementierung und den von KR erzeugten Rechenkern.

| Prüfprogramm | Gegenstand |
| --- | --- |
| `figurenprobe` | Spezialangriffe aller Berufe, Treffer, Verfehlen, Blocken und KI-Duelle auf 15 Stufen |
| `figuren110` | Vorhandene Tastenkombinationen, fünf Eingabekanäle, Lernprofil und 2.016 unterschiedliche Ligapaarungen |
| `figuren120` | 192 alternative Spezialangriffe, 64 zweite Finales, Bewegungen, Compiler, Klassik und Übernahme der Liga |
| `figuren130` | 50 Teamangriffe in beiden Richtungen mit vertauschten Plätzen und mit oder ohne Block, Griffbefreiung, Rollenangriff, Fangen, Reflexion, Wandabstoß, Dauerblock, Paketkombination, Ralfs neue Befehle und lokales Gedächtnis |
| `schicht` | Personalakten, Meisterkriterien, Lehrgang, Fortschritt, Wiederholungen und Kommentare |
| `matrix` | Simultane Angriffe, vertauschte Plätze und Verarbeitungsreihenfolge, Spiegelungen, Vorwarnung und Rücksetzung aller Grundfinales, Startpositionen |
| `atelierprobe` | SDL-Software-Renderer, Bildunterschiede aller 1.600 Kombinationen, Editor, Migration von 21, 33 und 48 Figuren, komplette KI-Liga mit 2.016 Begegnungen, Traineransicht |

### Auswahl und Größe der Duellreihe

`Labor/figuren130.py` verwendet dieselbe `matrix.exe` für alle Runden. Vor der Auswertung werden zurückgelieferte Eingabeparameter, Arena, Regeln, Leben, Ergebnis, Zeitlimit und Anzahl der Partien geprüft. Ein vorzeitiger Abbruch oder eine abweichende Zeile führt zu einem Fehler. Die Aufträge und Ergebnisse liegen in `Bilanz`, die Einzelquoten in `Statistik.csv` und der direkte Vergleich in `RitaVergleich.csv`. Die Stufe −1 bedeutet jeweils Gesamtwertung. Über `python Labor/figuren130.py PFAD_ZUM_PRÜFVERZEICHNIS --auswerten` lassen sich die vorhandenen Daten mit dem Standardstartwert erneut auswerten.

- **544.320 Duelle im Hauptlauf** ergeben sich aus 2.016 unterschiedlichen Paaren, neun Arenen (Interne Nummern 0 bis 8), 15 KI-Stufen und zwei Sitzfolgen mit gleichem Startwert. Jede Rolle absolviert 1.134 Partien je Stufe und 17.010 Partien insgesamt. Der reguläre Kampf verwendet drei Leben. Zufallsereignisse und Extras sind ausgeschaltet. Die Gefahren der jeweiligen Arena bleiben aktiv.
- **7.200 Duelle zwischen Rita und Torsten** verwenden je Stufe die Startwerte 820001 bis 820020, alle sechs klassischen Arenen und beide Platzfolgen. Eine Hälfte verwendet Standardregeln, die andere deaktiviert Extras und Zufallsereignisse.
- **551.520 Duelle insgesamt** zählen nur die beiden Hauptserien. Die drei vorherigen Stichproben mit je 60.480 Begegnungen zur Anpassung der Figuren fließen in diese Bilanz nicht ein. Auch die Editorliga und die einzelnen Mechanikprüfungen zählen separat.
- Die Siegquote bezieht Remis in den Nenner ein. Die Ergebnisse beziehen sich auf die Standardrollen und die getesteten Arenen, die angegebenen Regeln und die tatsächlichen Entscheidungen der KI. Daraus lässt sich keine allgemeine Gleichstärke im Duell zwischen Menschen oder in Teamspielen ableiten. Die Tests enthalten keinen vierstündigen Dauerlauf und keine Prüfung an physischen Eingabegeräten.

### Sieganteile im lokalen Lauf vom 19. Dezember 2026

Alle 551.520 Duelle endeten innerhalb des Simulationslimits. Die Zeile Gesamt im Hauptlauf fasst alle 15 Stufen zusammen. Bei gleich hohen oder niedrigen Werten nennt die Kurzansicht die erste Rolle in der Auswahl. Die vollständigen Tabellen stehen darunter.

| Stufe | Niedrigster Sieganteil | Höchster Sieganteil | Remis |
| --- | --- | --- | ---: |
| Praktikant | Dieter 39,07 % | Jenny Java 59,44 % | 4 |
| Azubi | Petra 38,89 % | Siggi 58,20 % | 8 |
| Fachkraft | Petra 41,18 % | Gabi 57,23 % | 10 |
| Profi | Anke 41,36 % | Jürgen 58,47 % | 9 |
| Schichtleiter | Ralf 42,59 % | Claudia Cloud 59,35 % | 11 |
| Geschäftsführer | Manfred 37,48 % | Ronny Router 60,32 % | 28 |
| Unkündbar | Ralf 38,54 % | Claudia Cloud 61,99 % | 19 |
| Teamleitung | Ralf 39,51 % | Rita 61,64 % | 20 |
| Vorstand | Ralf 37,57 % | Rita 57,50 % | 33 |
| Haus-KI | Herbert 40,04 % | Silke 62,79 % | 19 |
| Regionalleitung | Wolfgang 43,21 % | Ralf 61,20 % | 18 |
| Konzernspitze | Herbert 40,92 % | Ralf 60,05 % | 18 |
| Automatik | Ingo 41,27 % | Ralf 60,41 % | 26 |
| Zentralrechner | Herbert 40,12 % | Alex 60,76 % | 23 |
| Legende | Kerstin 38,98 % | Alex 65,61 % | 26 |
| Gesamt | Kerstin 44,14 % | Claudia Cloud 55,70 % | 272 |

<details>
<summary>Alle 64 Rollen ab Praktikant in Prozent</summary>

| Rolle | Praktikant | Azubi | Fachkraft | Profi | Schichtleiter | Geschäftsführer | Unkündbar | Teamleitung |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Klaus | 50,44 | 47,88 | 53,26 | 47,97 | 49,74 | 41,98 | 46,56 | 48,77 |
| Torsten | 44,18 | 52,47 | 46,74 | 44,80 | 49,21 | 45,94 | 52,12 | 53,17 |
| Kerstin | 48,32 | 44,89 | 49,74 | 46,38 | 42,95 | 46,83 | 42,68 | 44,00 |
| Stefan | 55,56 | 55,11 | 50,53 | 48,24 | 49,03 | 42,50 | 43,12 | 44,80 |
| Ingo | 48,94 | 41,98 | 51,50 | 50,35 | 46,30 | 53,00 | 48,50 | 46,30 |
| Rita | 53,53 | 48,06 | 49,38 | 51,50 | 46,03 | 50,00 | 51,41 | 61,64 |
| Lutz | 43,39 | 51,23 | 54,14 | 45,50 | 50,62 | 45,94 | 52,29 | 51,06 |
| Birgit | 56,61 | 53,79 | 49,65 | 52,73 | 50,09 | 52,73 | 48,32 | 49,12 |
| Dieter | 39,07 | 42,24 | 45,86 | 47,09 | 50,53 | 47,53 | 51,76 | 50,71 |
| Alex | 44,71 | 41,36 | 44,80 | 47,27 | 52,47 | 42,33 | 58,47 | 50,00 |
| Ralf | 41,80 | 49,56 | 42,59 | 54,94 | 42,59 | 59,96 | 38,54 | 39,51 |
| Horst | 46,83 | 51,76 | 51,15 | 49,21 | 47,00 | 49,56 | 47,71 | 46,65 |
| Dagmar | 52,65 | 44,89 | 50,79 | 49,91 | 50,26 | 49,74 | 51,85 | 53,88 |
| Bernd | 43,92 | 52,38 | 44,97 | 47,62 | 47,88 | 43,03 | 46,30 | 48,15 |
| Karin | 56,17 | 52,91 | 47,18 | 52,29 | 47,53 | 45,94 | 43,83 | 47,18 |
| Pascal | 45,50 | 40,30 | 47,53 | 49,56 | 52,82 | 54,14 | 53,79 | 53,97 |
| Siggi | 51,50 | 58,20 | 48,59 | 49,03 | 49,38 | 44,09 | 46,30 | 47,62 |
| Bodo | 53,62 | 51,23 | 52,56 | 50,79 | 49,56 | 50,35 | 48,85 | 48,59 |
| Petra | 44,97 | 38,89 | 41,18 | 50,00 | 44,62 | 51,76 | 49,21 | 47,62 |
| Fred | 46,65 | 56,35 | 53,26 | 54,06 | 52,56 | 47,53 | 50,88 | 52,91 |
| Kevin | 45,24 | 42,68 | 42,06 | 44,44 | 46,47 | 48,15 | 48,85 | 48,06 |
| Monika | 52,38 | 51,41 | 51,94 | 52,56 | 51,32 | 51,15 | 54,06 | 48,41 |
| Uwe | 49,29 | 56,61 | 47,00 | 48,41 | 47,00 | 46,21 | 46,74 | 47,44 |
| Heinz | 49,38 | 53,09 | 50,97 | 47,00 | 50,88 | 48,85 | 51,32 | 56,00 |
| Sabine | 55,82 | 51,85 | 46,91 | 53,26 | 47,00 | 52,12 | 46,47 | 49,03 |
| Günther | 45,68 | 43,30 | 53,26 | 51,41 | 54,32 | 56,35 | 57,58 | 57,50 |
| Olaf | 49,12 | 52,12 | 50,35 | 51,85 | 50,53 | 48,32 | 46,74 | 50,35 |
| Mandy | 49,38 | 46,74 | 47,80 | 46,83 | 49,12 | 50,00 | 45,77 | 44,18 |
| Wolfgang | 54,41 | 53,70 | 48,85 | 53,62 | 45,68 | 50,26 | 45,50 | 48,15 |
| Renate | 48,59 | 51,76 | 49,21 | 45,24 | 51,76 | 43,83 | 49,21 | 48,68 |
| Jens | 47,35 | 43,21 | 49,65 | 51,59 | 47,27 | 51,76 | 49,91 | 45,15 |
| Herbert | 55,91 | 54,59 | 46,65 | 45,86 | 44,44 | 44,44 | 41,18 | 46,30 |
| Chat-Bert | 46,91 | 46,21 | 52,82 | 53,53 | 54,94 | 56,44 | 53,35 | 51,23 |
| Holger | 47,44 | 50,09 | 42,15 | 44,71 | 49,65 | 45,41 | 48,32 | 46,47 |
| Gabi | 57,50 | 53,09 | 57,23 | 53,79 | 54,41 | 56,26 | 54,14 | 54,32 |
| Norbert | 55,29 | 57,14 | 57,23 | 54,67 | 52,65 | 55,20 | 50,44 | 51,68 |
| Sandra | 50,53 | 46,21 | 44,36 | 44,71 | 47,62 | 47,27 | 50,09 | 51,41 |
| Jürgen | 51,50 | 54,85 | 56,17 | 58,47 | 55,64 | 56,70 | 50,88 | 55,47 |
| Nicole | 56,97 | 51,76 | 52,20 | 55,82 | 49,38 | 51,15 | 49,91 | 50,79 |
| Manfred | 42,59 | 49,82 | 45,94 | 42,06 | 48,50 | 37,48 | 48,15 | 45,59 |
| Walter | 46,47 | 47,97 | 45,50 | 52,91 | 48,68 | 58,38 | 54,67 | 50,71 |
| Anke | 51,85 | 51,15 | 44,80 | 41,36 | 44,71 | 42,24 | 41,98 | 44,36 |
| Marcel | 53,79 | 51,94 | 56,88 | 57,14 | 55,29 | 57,41 | 57,58 | 54,50 |
| Silke | 47,35 | 47,62 | 51,50 | 48,50 | 53,70 | 55,11 | 56,70 | 55,82 |
| Detlef | 48,68 | 53,70 | 52,65 | 52,20 | 52,38 | 54,59 | 50,62 | 48,59 |
| Yvonne | 51,94 | 50,26 | 56,26 | 53,53 | 52,20 | 53,88 | 52,82 | 50,88 |
| Frank | 53,17 | 55,82 | 49,12 | 50,44 | 51,59 | 48,77 | 52,03 | 49,82 |
| BUG-404 | 50,79 | 46,91 | 50,97 | 54,50 | 52,91 | 55,11 | 52,91 | 50,71 |
| Günter Grafik | 47,18 | 44,80 | 51,94 | 49,56 | 51,15 | 53,97 | 50,09 | 51,15 |
| Sandra Sicherheit | 48,15 | 52,12 | 46,83 | 48,24 | 51,06 | 45,06 | 55,03 | 50,26 |
| Mehmet Motor | 48,15 | 51,68 | 50,35 | 46,21 | 53,44 | 43,74 | 52,29 | 51,23 |
| Claudia Cloud | 53,53 | 50,44 | 56,70 | 54,85 | 59,35 | 56,00 | 61,99 | 54,85 |
| Benny Backup | 50,44 | 54,50 | 55,03 | 51,94 | 47,97 | 50,62 | 43,83 | 47,00 |
| Olga Ordnung | 49,29 | 54,67 | 50,88 | 51,59 | 48,85 | 51,15 | 48,15 | 47,09 |
| Tim Ticket | 46,03 | 39,15 | 47,71 | 50,88 | 52,20 | 58,20 | 52,20 | 49,65 |
| Franzi Finance | 56,17 | 50,09 | 52,56 | 52,65 | 49,03 | 51,50 | 53,35 | 49,12 |
| Viktor Virtual | 48,06 | 52,47 | 46,83 | 47,00 | 47,44 | 45,59 | 44,18 | 50,88 |
| Lisa Laser | 52,82 | 44,36 | 52,73 | 49,38 | 48,32 | 47,97 | 47,80 | 47,27 |
| Ronny Router | 53,09 | 53,17 | 53,97 | 56,88 | 50,97 | 60,32 | 53,53 | 50,88 |
| Paula Pause | 50,62 | 51,85 | 47,00 | 44,27 | 50,26 | 45,24 | 52,29 | 48,94 |
| Sven Schredder | 49,91 | 52,12 | 49,47 | 45,50 | 51,68 | 43,83 | 51,41 | 55,91 |
| Erwin Energie | 48,68 | 51,41 | 53,70 | 52,12 | 53,70 | 53,97 | 51,94 | 54,41 |
| Jenny Java | 59,44 | 51,41 | 53,35 | 50,44 | 46,38 | 50,18 | 45,77 | 47,27 |
| Günni Gewerkschaft | 54,41 | 53,97 | 54,23 | 48,06 | 56,00 | 52,47 | 54,06 | 55,11 |

</details>


<details>
<summary>Alle 64 Rollen ab Vorstand in Prozent</summary>

| Rolle | Vorstand | Haus-KI | Regionalleitung | Konzernspitze | Automatik | Zentralrechner | Legende | Gesamt |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Klaus | 46,56 | 44,44 | 48,85 | 45,06 | 51,23 | 49,56 | 48,50 | 48,05 |
| Torsten | 53,26 | 53,79 | 48,41 | 52,20 | 51,23 | 49,38 | 53,26 | 50,01 |
| Kerstin | 44,27 | 41,18 | 43,65 | 43,39 | 42,59 | 42,33 | 38,98 | 44,14 |
| Stefan | 44,44 | 43,83 | 46,03 | 41,71 | 45,41 | 45,68 | 45,86 | 46,79 |
| Ingo | 43,83 | 44,80 | 45,68 | 46,12 | 41,27 | 41,01 | 43,56 | 46,21 |
| Rita | 57,50 | 57,85 | 59,08 | 56,35 | 58,11 | 56,00 | 65,43 | 54,79 |
| Lutz | 55,38 | 50,18 | 50,97 | 51,06 | 55,56 | 56,88 | 55,29 | 51,30 |
| Birgit | 45,41 | 46,83 | 45,33 | 46,21 | 45,77 | 43,74 | 41,18 | 48,50 |
| Dieter | 49,65 | 54,67 | 50,71 | 49,47 | 46,56 | 53,00 | 49,74 | 48,57 |
| Alex | 53,97 | 60,93 | 52,20 | 54,76 | 57,58 | 60,76 | 65,61 | 52,48 |
| Ralf | 37,57 | 42,06 | 61,20 | 60,05 | 60,41 | 58,73 | 58,47 | 49,86 |
| Horst | 47,62 | 44,71 | 46,47 | 45,24 | 47,35 | 48,24 | 44,80 | 47,62 |
| Dagmar | 56,35 | 55,03 | 50,53 | 54,32 | 55,47 | 55,91 | 55,11 | 52,45 |
| Bernd | 46,03 | 46,56 | 48,50 | 48,77 | 49,38 | 52,20 | 50,35 | 47,74 |
| Karin | 47,88 | 41,98 | 46,47 | 44,62 | 44,71 | 46,38 | 42,95 | 47,20 |
| Pascal | 52,56 | 55,56 | 52,03 | 50,35 | 49,65 | 52,20 | 53,88 | 50,92 |
| Siggi | 49,91 | 49,29 | 51,06 | 51,50 | 52,12 | 51,32 | 53,09 | 50,20 |
| Bodo | 49,74 | 51,06 | 47,09 | 46,12 | 47,71 | 47,09 | 48,15 | 49,50 |
| Petra | 47,88 | 47,71 | 49,82 | 47,80 | 47,35 | 46,65 | 48,94 | 46,96 |
| Fred | 56,00 | 50,79 | 52,29 | 53,79 | 54,14 | 54,50 | 51,06 | 52,45 |
| Kevin | 47,97 | 49,65 | 45,33 | 48,59 | 44,09 | 47,09 | 48,50 | 46,48 |
| Monika | 47,18 | 49,38 | 47,97 | 44,89 | 45,94 | 46,47 | 45,06 | 49,34 |
| Uwe | 52,20 | 51,15 | 49,38 | 49,56 | 50,79 | 47,18 | 48,59 | 49,17 |
| Heinz | 56,70 | 55,20 | 54,85 | 55,29 | 57,05 | 58,73 | 61,46 | 53,79 |
| Sabine | 48,41 | 46,03 | 48,85 | 47,88 | 46,91 | 45,77 | 44,89 | 48,75 |
| Günther | 56,08 | 57,85 | 57,76 | 56,97 | 56,00 | 56,79 | 54,32 | 54,34 |
| Olaf | 48,06 | 46,91 | 48,15 | 47,18 | 45,24 | 48,68 | 45,86 | 48,63 |
| Mandy | 46,38 | 48,06 | 44,97 | 43,92 | 41,89 | 42,68 | 42,50 | 46,01 |
| Wolfgang | 47,53 | 47,62 | 43,21 | 45,15 | 45,68 | 45,41 | 44,71 | 47,97 |
| Renate | 45,68 | 43,56 | 46,56 | 45,77 | 47,53 | 44,18 | 47,53 | 47,27 |
| Jens | 45,86 | 47,88 | 45,68 | 45,41 | 42,06 | 42,42 | 43,12 | 46,55 |
| Herbert | 43,03 | 40,04 | 45,33 | 40,92 | 46,83 | 40,12 | 44,09 | 45,31 |
| Chat-Bert | 51,85 | 56,26 | 51,94 | 51,76 | 52,38 | 53,44 | 54,85 | 52,53 |
| Holger | 46,47 | 47,00 | 46,30 | 48,59 | 48,50 | 50,09 | 47,35 | 47,24 |
| Gabi | 52,38 | 51,76 | 54,41 | 56,44 | 49,47 | 53,35 | 51,06 | 53,97 |
| Norbert | 50,00 | 51,32 | 50,09 | 52,82 | 49,38 | 49,74 | 49,47 | 52,48 |
| Sandra | 50,88 | 48,94 | 46,65 | 50,71 | 52,20 | 52,29 | 49,03 | 48,86 |
| Jürgen | 52,82 | 53,79 | 56,17 | 56,70 | 52,20 | 52,47 | 51,15 | 54,33 |
| Nicole | 52,20 | 49,91 | 50,53 | 47,53 | 48,50 | 45,06 | 45,41 | 50,48 |
| Manfred | 46,12 | 44,53 | 47,09 | 48,94 | 54,50 | 52,38 | 49,91 | 46,91 |
| Walter | 54,32 | 52,82 | 48,68 | 53,17 | 51,32 | 49,47 | 50,35 | 51,03 |
| Anke | 43,03 | 43,21 | 46,21 | 46,83 | 47,18 | 44,71 | 46,03 | 45,31 |
| Marcel | 53,35 | 56,17 | 57,05 | 51,94 | 52,65 | 51,76 | 53,26 | 54,71 |
| Silke | 52,82 | 62,79 | 52,82 | 52,56 | 50,79 | 54,50 | 55,56 | 53,21 |
| Detlef | 48,94 | 47,62 | 48,06 | 48,15 | 50,62 | 46,65 | 49,21 | 50,18 |
| Yvonne | 53,26 | 49,91 | 50,62 | 50,88 | 51,32 | 47,71 | 46,12 | 51,44 |
| Frank | 50,18 | 53,53 | 48,15 | 52,65 | 53,17 | 54,32 | 57,76 | 52,03 |
| BUG-404 | 53,79 | 56,53 | 54,06 | 53,53 | 51,41 | 53,97 | 54,94 | 52,87 |
| Günter Grafik | 49,74 | 51,23 | 52,38 | 48,50 | 46,21 | 47,80 | 48,15 | 49,59 |
| Sandra Sicherheit | 52,03 | 52,29 | 50,44 | 52,12 | 53,97 | 57,05 | 56,61 | 51,42 |
| Mehmet Motor | 50,88 | 49,56 | 52,12 | 52,38 | 55,11 | 52,65 | 52,73 | 50,83 |
| Claudia Cloud | 55,29 | 55,73 | 53,88 | 56,17 | 56,08 | 57,05 | 53,53 | 55,70 |
| Benny Backup | 45,24 | 46,30 | 45,77 | 46,12 | 46,38 | 42,33 | 43,65 | 47,81 |
| Olga Ordnung | 47,44 | 49,12 | 47,44 | 47,71 | 47,88 | 45,41 | 44,44 | 48,74 |
| Tim Ticket | 53,26 | 51,23 | 49,38 | 50,79 | 45,77 | 49,29 | 50,53 | 49,75 |
| Franzi Finance | 49,91 | 50,18 | 49,29 | 46,03 | 48,32 | 47,00 | 50,26 | 50,36 |
| Viktor Virtual | 47,09 | 48,41 | 49,82 | 48,15 | 48,24 | 48,77 | 46,38 | 47,95 |
| Lisa Laser | 47,35 | 45,50 | 47,80 | 49,74 | 45,50 | 48,41 | 44,53 | 47,97 |
| Ronny Router | 52,82 | 50,71 | 51,68 | 51,59 | 49,56 | 46,74 | 48,41 | 52,29 |
| Paula Pause | 50,79 | 53,97 | 54,94 | 55,64 | 55,64 | 55,82 | 56,35 | 51,58 |
| Sven Schredder | 54,50 | 50,18 | 54,32 | 54,67 | 55,03 | 56,70 | 52,12 | 51,82 |
| Erwin Energie | 54,50 | 55,03 | 54,67 | 53,17 | 49,82 | 50,97 | 54,94 | 52,87 |
| Jenny Java | 46,38 | 43,12 | 47,53 | 47,18 | 47,00 | 45,50 | 44,09 | 48,34 |
| Günni Gewerkschaft | 56,53 | 53,09 | 53,70 | 54,85 | 57,94 | 57,50 | 54,67 | 54,44 |

</details>

### Direkter Vergleich zwischen Rita und Torsten

Die beiden Figuren treffen je Stufe in 480 Partien aufeinander. Dieselben 20 Startwerte wiederholen sich über Stufen, Arenen, Platzwechsel und Regelsätze. Der Vergleich bündelt alle zu einem Startwert gehörenden Siege und bildet die Differenz zwischen Rita und Torsten. Remis tragen null bei. Der zweiseitige Permutationstest berechnet unter der Annahme vertauschbarer Vorzeichen, wie häufig bei allen 2²⁰ möglichen Vorzeichenwechseln eine mindestens so große absolute Differenz entsteht. Die Holm-Spalte berücksichtigt die 15 Einzelvergleiche gemeinsam. Für den separat betrachteten Gesamtvergleich entfällt diese Korrektur.

| Stufe | Rita | Torsten | Remis | p | p nach Holm |
| --- | ---: | ---: | ---: | ---: | ---: |
| Praktikant | 259 | 221 | 0 | 0,1287 | 1,0000 |
| Azubi | 230 | 250 | 0 | 0,4929 | 1,0000 |
| Fachkraft | 251 | 229 | 0 | 0,4308 | 1,0000 |
| Profi | 223 | 256 | 1 | 0,2025 | 1,0000 |
| Schichtleiter | 219 | 260 | 1 | 0,0200 | 0,2994 |
| Geschäftsführer | 238 | 242 | 0 | 0,9194 | 1,0000 |
| Unkündbar | 248 | 231 | 1 | 0,6815 | 1,0000 |
| Teamleitung | 246 | 232 | 2 | 0,6137 | 1,0000 |
| Vorstand | 229 | 244 | 7 | 0,5910 | 1,0000 |
| Haus-KI | 225 | 250 | 5 | 0,5045 | 1,0000 |
| Regionalleitung | 246 | 232 | 2 | 0,6962 | 1,0000 |
| Konzernspitze | 245 | 232 | 3 | 0,6745 | 1,0000 |
| Automatik | 242 | 234 | 4 | 0,7958 | 1,0000 |
| Zentralrechner | 227 | 248 | 5 | 0,4796 | 1,0000 |
| Legende | 250 | 229 | 1 | 0,5290 | 1,0000 |
| Gesamt | 3578 | 3590 | 32 | 0,9437 | — |

Standardregeln · Rita gewann 1810 Partien, Torsten 1780. 10 endeten unentschieden.

Ohne Extras und Ereignisse · Rita gewann 1768 Partien, Torsten 1810. 22 endeten unentschieden.

### Zusätzliche Kontrollreihen

Ritas Gewicht stieg von 96 auf 98. Torstens KI gewichtet Umwege für Extras geringer, damit er als langsamer Verteidiger bei Gefahr schneller reagiert. Beide Änderungen gelten unabhängig vom Gegenüber und von der KI-Stufe. Der frühere Lauf hatte ohne Extras einen Nachteil für Rita gezeigt. Die Reihen unten prüfen den korrigierten Stand mit den ursprünglichen und mit unabhängigen Startwerten.

| Erster Startwert | Regeln | Rita | Torsten | Remis | p |
| ---: | --- | ---: | ---: | ---: | ---: |
| 1060001 | Standard | 9103 | 8821 | 76 | 0,1024 |
| 1060001 | Ohne Extras | 8943 | 8956 | 101 | 0,9453 |
| 1060001 | Gesamt | 18046 | 17777 | 177 | 0,3290 |
| 1420001 | Standard | 8930 | 8983 | 87 | 0,7933 |
| 1420001 | Ohne Extras | 8874 | 9042 | 84 | 0,3053 |
| 1420001 | Gesamt | 17804 | 18025 | 171 | 0,4398 |

Jede Reihe umfasst 100 Startwerte und 36.000 Duelle. Die unabhängige Reihe ab 1420001 zeigt über alle Stufen keinen statistisch nachweisbaren Gesamtnachteil für Rita. In der zusätzlichen Auswertung pro KI-Stufe bleiben nach Holm-Korrektur Unterschiede. Azubi zugunsten von Torsten, Praktikant zugunsten von Rita, Vorstand zugunsten von Torsten, Zentralrechner zugunsten von Torsten.

Zur Wiederholung nach dem Matrixbau im Projektverzeichnis jeweils den Pfad zur erzeugten matrix.exe über ihren Ordner angeben.

```powershell
python Labor/figuren130direkt.py $Ordner --seed 1060001
python Labor/figuren130direkt.py $Ordner --seed 1420001
```
