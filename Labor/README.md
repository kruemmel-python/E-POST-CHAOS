# E-POST CHAOS 0.8.2 prüfen

Die Messung verwendet den realen KR-Build für Windows x64, die vom Compiler erzeugte C++-Einheit und die statische Rust-Bibliothek mit `launch_speed`. Der Kernadapter trennt die Einheit unmittelbar vor `spiel.hpp`. Nur die Tonausgabe wird im Kern durch eine leere Funktion ersetzt. Der Produktlauf verwendet SDL und die gleiche Eingabefolge aus `spur.hpp`. Die beiden Spuren müssen für alle 900 Aufrufe bytegleich sein.

## Start mit PowerShell 7

Den Inhalt des Quellarchivs in ein eigenes Verzeichnis entpacken. Der Ordner `Labor` ist im Quellcode enthalten. Aus dem Prüfarchiv die Datei `Quellen-0.7.0.zip` neben `main.kr` legen. Die historische Quellkopie bleibt im ZIP. Keine weiteren entpackten KR-Projekte unter dem Projektstamm ablegen. Die IDE durchsucht auch Unterverzeichnisse.

```powershell
$KR = 'H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2'
pwsh -NoProfile -File .\Labor\Validieren.ps1 -KR $KR -Historie .\Quellen-0.7.0.zip
```

Im vorhandenen Arbeitsordner erkennt das Skript die Historie unter `Ergebnis/Basis` oder in Git. Zusätzlich werden Python 3.10 oder neuer, die MinGW64-Installation mit OpenSSL und ein interaktiver Windows-Desktop benötigt. Mit `-Python` und `-OpenSSL` lassen sich die Pfade wählen. Für die Messung genügen die Python-Standardmodule. ReportLab wird für die PDF-Erstellung benötigt. Eine laufende Spielinstanz im Zielordner vorher schließen.

Der Befehl erzeugt je Durchgang einen neuen Ordner unter `Ergebnis/Abnahme-*`. Code 1 bedeutet einen Fehler. Code 2 steht für eine unvollständige Referenzprüfung. Code 0 bedeutet, dass auch die automatisierten Referenzschritte vollständig durchliefen. Keiner dieser Codes bescheinigt die persönliche Einschätzung von Spielgefühl, Audioqualität oder Barrierefreiheit.

## Geprüfte Originalreferenz

Beim Start erkennt das Skript im Ordner Auftrag sowohl das vollständige EPostChaos_Codex_Auftrag_mit_Pruefstand.zip als auch EPostChaos_0.7.0_Pruefstand.zip. Im Prüfarchiv liegt das unveränderte innere ZIP in Auftrag. Bei einem separaten Quellordner entweder diesen Unterordner neben main.kr kopieren oder das ZIP mit -Pruefstand angeben.

~~~powershell
pwsh -NoProfile -File .\Labor\Validieren.ps1 -Pruefstand .\Auftrag\EPostChaos_Codex_Auftrag_mit_Pruefstand.zip
~~~

referenz.py prüft die SHA-256 des inneren Archivs vor dem Entpacken. Der erwartete Wert ist f4231797641559c316214acedb78d93c77f05a8b6ced31a55ba60cff4f905b34. Das unveränderte Originalskript läuft im eigenen Verzeichnis. Es prüft sechs Dateien. Die KR-Neumessung von 0.7.0 prüft anschließend nochmals jede Datenzeile inklusive Reihenfolge und Ausgabespalten. Beim Vergleich von Textdateien werden CRLF und LF vereinheitlicht. Ein abweichender Quellstand oder eine inhaltliche Differenz wird nicht als Übereinstimmung gezählt.

Das Archiv enthält seine eigenen C++-Ausschnitte. Der zusätzliche Windows-Vergleich verwendet getrennte KR-Builds mit der jeweiligen Rust-Funktion. Der Treiber für inputs.txt wird direkt aus dem geprüften Archiv übernommen. Der Include für den Kampfkern verweist auf die neu erzeugte KR-Einheit. Bei den übrigen Dateien stellt referenz.py nur die Spalten und Reihenfolge der tatsächlich gemessenen Fälle her. Das Feld clash in Formate entspricht den ursprünglichen Ankern. Die tatsächlichen Rechtecke stehen in der Spalte clash unter A und B, die ursprünglichen Anker dort unter raw. Die lokale Tabelle Originalgruppen.csv wurde aus den sieben Schlüsselspalten von four.csv abgeleitet. Sie enthält keine Resultate. Alle 2400 Belegungen werden bei jedem Referenzlauf kontrolliert.

## Szenarien

- `duels` und `clean` umfassen je 13.200 geordnete Paarungen mit drei Leben, Profi und Seeds 1 bis 20 auf allen sechs Arenen. Bei clean sind Items und Ereignisse aus. `intro` verwendet beide Sitzordnungen von Klaus und Torsten, Seeds 1 bis 1000 und die Kuvertierhalle.
- `career` startet jeden der sechs Einsätze separat mit Klaus auf Profi und den Seeds 1 bis 100. Siegbedingungen werden regulär ausgespielt. Die alten schnellen Integrationsprüfungen im Produkt setzen manche Ziele gezielt. Sie fließen in keine Siegquote ein.
- `mirror` umfasst je 3300 gleiche Paarungen pro Stufe, alle Arenen und Seeds 1 bis 50. Nur der mit EPOST_LAB übersetzte Kandidat kann die historischen Zeitpläne injizieren. `swap` und `sync` sind 19.800 Diagnosefälle. `Altphase/old` ist ein zusätzlicher Lauf mit ursprünglichem Versatz. decision0/1 zählen Entscheidungen, times0/1 enthalten die fortlaufenden Prüfsummen ihrer tatsächlichen Schritte. Bei der alten Version wird die Bedingung für die Kontrollpläne in einer temporären Kopie ersetzt. Der Produktivlauf der alten Version verwendet den unveränderten Ausdruck.
- `Kontrolle` verwendet den vorab bestimmten Versatz 60000 und die unabhängige Viererauswahl 60711. `Diagnose` enthält zusätzlich 26.400 einfache Skript- und Verfolgungsduelle, 900 Variationen des fünften Einsatzes und 400 Bosskämpfe. Skript und Verfolgung sind absichtlich einfache Eingabemuster. Sie können an der Zeitgrenze scheitern.
- Jede Partie bekommt eine zurückgesetzte Welt und einen eigenen Startwert. Die Grenze liegt bei 10.800 aktiven Frames und 25.000 Tickaufrufen. Sechs Prozesse bearbeiten disjunkte Schlüssel mit je 900 Sekunden Laufzeitgrenze. Ein fehlender oder doppelter Schlüssel beendet die Auswertung mit Fehler. Keine Stratifizierung nach Sieger. Zeitlupe ohne Fortschritt steht in slow. Der Countdown läuft regulär und wird nicht in die aktive Zeit eingerechnet.
- Die Ergebniszeit ist f/60. Die Wartezeit ergibt sich aus (f−eliminated)/60. raw und clash sind je Frame höchstens eins. Der Quotient verwendet die Summe aller Frames. Ein Marker gilt als sichtbar, wenn das berechnete Rechteck im Spielfeld liegt. Ein geometrischer Befund ersetzt keine Nutzerstudie. kind enthält nur das erste Ereignis. `ereignisse.cpp` zählt separat alle Auslösungen, auch spätere.
- Die Endstände enthalten unter anderem Leben, Stress, Zeitpunkt und einen laufenden Fingerabdruck der Positions-, Kampf- und Projektilentwicklung. Er ist eine Vergleichshilfe, keine vollständige Serialisierung. A und B werden außerdem byteweise über ihre Datei-Prüfsummen verglichen. Einen abweichenden Fall kann die erzeugte matrix.exe mit `Differenz.jobs Wiederholung.csv` direkt wiederholen.
- Gruppierte Daten und die beiden 11×11-Paarungstabellen stehen unter `Statistik`. ID 0 bis 10 entspricht der Reihenfolge in figuren.hpp. Bei den Gewinnquoten zählen Remis im Nenner. Zeitangaben enthalten P10, Median und P90 in Sekunden. Versuche werden als absolute Fallzahlen und deskriptive Raten berichtet. Es werden keine unabhängigen Stichproben aus einzelnen Bildern abgeleitet.
- `Last.csv` stammt vom SDL-Software-Renderer. `Praxis/Bilderzeit.csv` enthält eine zweite Messung mit Windows-Renderer, Präsentation und synthetischer Audiolast. Der zusätzliche `kernzeit.cpp` misst Windows-Threadzeit und Zyklen für 100 vollständige Zeitvertragsrunden. Die Windows-CPU-Zeit ist grob quantisiert. Nur pro Runde aggregieren.

Die Netzprobe verwendet echte Prozesse und Socketverbindungen über Loopback. Host und Gast messen mit demselben QPC-Zähler. Je 120 abwechselnde Blockeingaben mit und ohne synthetische Sprachpakete werden bis zur Hostverarbeitung und zum wieder eingelesenen Zustandsbild gemessen. Die Probe erfasst weder Monitorlatenz noch WAN-Störungen. Die Sprachproben und Raumschlüssel gehören nicht zum Ergebnisarchiv.

## Viererplätze und Bossfolgen

Das Gesamtpaket zu 0.8.1 enthält bereits die Startwerte ab 50001. Die Gruppe ab 40001 wurde für 0.8.1 verbraucht. Die Reservegruppen mit Versatz 10000 und 20000 wurden bereits bei 0.8.0 genutzt. Für die Schlusskontrolle von 0.8.2 ist der Versatz 60000 reserviert. Der Linux-Nachtest und der Windows-Zwischenlauf hatten 30000 bereits genutzt. Die vier physischen Startpunkte werden in der Produktionsfassung vor der Runde ausgelost. Historische Startpositionen werden separat zweimal über FestePlaetze.ps1 geprüft.

- Die aktuelle Fassung lost vor freien Viererrunden die vier physischen Startpunkte aus. Der Spielzustand enthält weiterhin genau dieselbe Belegung mit denselben Figuren. Der erste und der spätere Rückkehrpunkt bilden pro Partie eine Einheit. Die Zuordnung wird aus dem Rundenschlüssel mit einem eigenen Generator bestimmt. Die übrigen Zufallsziehungen bleiben davon unabhängig.
- platzprobe.cpp spielt zunächst den aktuellen Fall und vergleicht Sieger und Endzeit mit der Hauptreihe. Anschließend wiederholt es ihn mit historisch festen Start- und Rückkehrpositionen und mit umgekehrten Startpunkten bei festen Rückkehrpositionen. Die Zusatzdateien Start-A.csv und Start-Kontrolle.csv enthalten standard und reverse mit den Gewinnern dieser beiden zusätzlichen Versuche. Die Indizes 0 bis 3 bezeichnen P1 bis P4. −1 ist ein Remis. Die gesonderte Hauptreihe mit fester Zuordnung enthält auch die ursprünglichen Detailspalten im Archiv unter Nachweise/Zusatz/Fest/A/four.csv.
- vierer.py berechnet aus den Sieganteilen die vorzeichenbehaftete Differenz P1 minus P4. Das deskriptive 95-Prozent-Intervall verwendet 5000 Wiederholungen mit Zurücklegen. Alle zu einem Seed gehörenden Gruppen, Arenen und vier Rotationen bleiben zusammen. Die Zeilen je Arena betrachten nur die vier Rotationen dieser Arena je Seed. Die Intervalle dienen der Diagnose.
- bossfolge.cpp startet in definierten Positionen und vergleicht Untätigkeit mit kurzen Blockeingaben gegen zwei aufeinanderfolgende Angriffe. Der erste Angriff und die Phase werden vorgegeben. Der nächste Angriff wird regulär ermittelt. Es werden alle sechs zulässigen Folgen je Phase und Belegung verlangt.

## Zusatzproben

- Ergaenzen.ps1 startet für das Schreiben und Lesen eines synthetischen Profils zwei getrennte Prozesse. Das Skript misst außerdem je 120 TLS-Rückmeldungen mit und ohne synthetische Sprachpakete. Dabei verzögert verzoegerung.py beide Richtungen lokal um je 20 ms ab dem Empfang der Daten. Die Weiterleitung terminiert TLS nicht. Die Zeitwerte enthalten zusätzlich den Windows-Scheduler und beide Spielprozesse. Eine Internetverbindung ist dafür nicht erforderlich.
- FestePlaetze.ps1 verwendet dasselbe Programm wie die Hauptmessung mit dem Schalter für die ursprüngliche Zuordnung. Beide Detaildateien werden verglichen. Die Standardspalte in Start-A.csv enthält die getrennt wiederholten Sieger dieser festen Zuordnung.
- Der Prüfstand startet Fenster und Prozesse ohne echte Sprachaufnahme. Physische Geräte, sichtbare Latenz am Monitor und eine betreute Gruppe bleiben separate Abnahmepunkte. Ein leerer Bogen liegt im Prüfarchiv.

## Nachtest 0.8.0 und Gegenprobe 0.8.2

Nachtest.ps1 baut für die Endmessung zwei zusätzliche Programme ohne EPOST_LAB. Sie prüfen für die sechs regulären Reihen in A und Kontrolle Sieger, aktive Dauer und Ereignisstarts. Die Ereignisfolgen stehen als Zeichenketten mit führenden Nullen in Gegenprobe. Die separate Karriereprobe umfasst je Figur 100 Kämpfe gegen Stefan mit normalen Regeln, 100 mit einem Leben und 100 gegen den Chef. Sie überschneidet sich mit der Hauptreihe. Stressanstiege können auch durch Umwelteffekte entstehen.

Im entpackten Prüfarchiv vergleicht der folgende Befehl die angelieferten Prüfsummen, Originalgruppen, Szenarioschlüssel und die Windows-Messungen. Er liest das ZIP ausschließlich als Daten. Die zweite Linux-Wiederholung ist nur durch die mitgelieferten Prüfsummen belegt. Die eigenen Windows-Läufe A und B liegen vollständig vor.

```powershell
python .\Labor\nachvergleich.py .
```

## VSync und vollständige Bildabstände

Der Test verwendet dieselbe FrameClock wie die Spielschleife. Zuerst wird der Schichtplan geöffnet und dessen Zeit in Praxis.log erfasst. Der Kampf beginnt danach. Kein Kampfbild wird vorab gerendert. Die 2.160 Schritte mit den bisherigen Phasen, die drei Messabschnitte und die Grenze 1.000/60 ms bleiben erhalten. Bei einem Fehler in SDL_SetRenderVSync, beim Prüfen des Modus oder bei der Ausgabe bricht der Versuch ab.

- Praxis/Zeiten.csv enthält die bisherige Reihe all vom Beginn der Simulation bis zur Rückkehr aus SDL_RenderPresent. Sie schließt die VSync-Wartezeit in diesem Aufruf ein.
- Praxis/Bildabstand.csv erfasst zusätzlich in Nanosekunden den vollständigen Abstand zwischen zwei Rückgaben (interval_ns), die Wartezeit vor der Eingabe (pace_ns), die Ereignis- und Audioverarbeitung vor dem Tick (input_ns), die Dauer vom Tick bis zur Rückgabe (active_ns) und die darin enthaltene Präsentation (present_ns). Der erste Abstand beginnt beim Öffnen des Schichtplans. Zwischen zwei Rückgaben liegen zusätzlich Verwaltungsaufwand und Protokollierung.
- takt.py gleicht alle Schritte mit der ursprünglichen Zeitreihe ab. Praxis/Takt.csv nennt beide Verteilungen einschließlich Maxima und Überschreitungen. Die Messung endet im Prozess. Ein physischer Bildwechsel am Monitor wird nicht erfasst.
- Ein niedrigerer Wert für all allein belegt weder eine höhere Bildrate noch dauerhaft gleichmäßige Bildabstände. Die Bildschirmfrequenz bleibt unverändert. Bei einem 60-Hz-Monitor liegt bereits die nominelle Periodendauer genau auf der Grenze.

## Warnwestenprobe und Datenabgleich

Die automatische Abnahme baut weste.cpp ohne EPOST_LAB und prüft 21 Fälle. Weste.csv nennt den Zeitpunkt des ersten wirksamen Treffers. Die letzte Zeile prüft den Restschutz nach dem Wiedereinstieg. Die fünf Zeitpunkte im Vierer-Feierabend sind auch in symmetrie.hpp enthalten.

Das entpackte Prüfarchiv enthält die vollständigen Daten des Gesamtpakets. Der folgende Aufruf liest diese als Daten und vergleicht Sieger, Dauer, Zustandsfolgen und übrige Felder mit den Windows-Läufen. Er benötigt keine separate Linux-Installation.

```powershell
python .\Labor\vergleich081.py .
```

Der frühere Aufruf nachvergleich.py bezieht sich weiterhin auf 0.8.0 und 0.8.1. Die Windows-Reihen für beide Stände sind unter Nachweise/Zwischen abgelegt. Das Programm vergleich081.py vergleicht 0.8.1 und 0.8.2 mit dem neuen Paket. Die Reihen 40000 und 50000 sind Zusatzmessungen, die unabhängige Schlusskontrolle hat den Versatz 60000.

Im entpackten Prüfarchiv erzeugt der Befehl `python .\Labor\zeitverlauf.py .\Nachweise` die Abbildung aus den Rohzeiten. Er prüft dabei für alle 2.160 Schritte die Zuordnung von Szene, Effektzahl und Sprachlast zur Vorversion.
