# E-POST CHAOS 1.5.3 · Prüfbericht zum Windows-Release

**Gesamtabnahme OFFEN.** Die getestete Windows-Version ist spielbar. Die nachstehend benannten offenen Punkte verhindern die uneingeschränkte Freigabe. Die Veröffentlichung dokumentiert diesen Prüfstand. [Messwerte und Zusammenfassungen](../Labor/Ergebnisse153) sind im Repository verfügbar. Die vollständigen Rohdaten und der externe Auftrag bleiben im lokalen Gesamtpaket.

## Ausgangslage und Trennung der Messungen

Die Projektquellen auf main bei 34e97de4a8b38086603d2d00abc1ed44fca6c756 unterschieden sich gegenüber c291bfb96bc8c2c0a81eb47e4f52e8bc5add7a33 nur in der README. Das historische Originalarchiv wurde nicht vorausgesetzt. Für die Simulationen stammen die erforderlichen Quellen aus dem Commit. Die mitgelieferten SHA-256-Werte und die historische Auswertung wurden in einer separaten Kopie geprüft. Die 25.600 Zeilen aus Archiv140 sind ausschließlich historische Daten.

A bezeichnet das Original. B enthält nur Kontakte.patch, C nur Sport.patch, D beide Patches. E ist der integrierte 1.5.3-Kern. Die 40.000 identischen Paarungsaufträge wurden für jeden Stand neu ausgeführt. Nur für E wurden im neuen Vergleich zusätzlich Feld, Figurenproben und Viererkämpfe vollständig gemessen. In diesem Paket verweist F/binE auf die letzte Kernmessung, E/logs auf die getrennten Organismenläufe. FinalK ist die erweiterte Kernprobe. Die letzte Windows-Revision ergänzt die Beobachtungsanzeige und englische Anzeigen. Der dafür unveränderte Simulationskern wurde für die Linux-Proben verwendet. Die Pfade in der Tabelle sind relativ zu Messdaten.

| Befund | Ausgangswert | Ursache | Korrektur | Soll | Gemessener Endwert | Belegdatei | Status |
|---|---|---|---|---|---|---|---|
| Rückflug, Schutz | 20 Fehler | Neutraler Kontakt löschte Ursache, Schutz nach Impuls | kontakte.hpp setzt je Ziel zurück und reduziert vor der Summe | 85/85 | 85/85 Linux und Windows, 54 weitere Impulstests plus Gleichstand, Block, Wurf und getrennte Ziele | FinalK/logs/sonder.txt, sonderwin.txt, Kontakte153.txt | BESTANDEN |
| Duellvergleich | A/B historisch 3.100 Spuren, 858 Ausgänge | Schutz | Spitzenwert bleibt erhalten | D wie B | A/B 3.100 und 858, A/C, B/D und D/E je 0 geänderte Zeilen | vergleich.txt | BESTANDEN |
| Figuren | 100 Rollen | Regression | Matrix und Figurenprüfung | Abdeckung erhalten | 1.200 beidseitige Schläge, 2.400 Blocks, 288 Symmetrieproben, 100 Finalangriffe und 2.168 Kriterien | F/binE/logs/matrix.txt, figuren150.txt | BESTANDEN |
| Wurf | 600 Siege P1 | Sitz im Ladetakt | modisport150.hpp übernimmt Sport.patch, weitere Timingfehler verwenden den Rundenschlüssel | positive, vertauschbare Ergebnisse | 276/276/48, 240 Spiegelkontrollen, drei und vier Plätze zusätzlich permutiert | FinalK/logs/Pruefung.txt, Grenzen.txt | BESTANDEN |
| Manager | 30 perfekte Saisons | Wurfvorteil | gleicher Spielpfad für F6 | 3/1/0, 12 Spiele | 360 Simulationen, 3 Pokale. Weitere 36 echte F6-Spiele mit Training, Transfer, Neuladen und doppeltem Ergebnisaufruf | FinalK/logs/Saison.csv, Manager153/run.log | BESTANDEN |
| Derby | 11 fehlende Punkte in 6 Spielen | Wertung vor letztem Kontakt | Teil aus modidienstag.hpp in sportsCommit zusammengeführt, nach resolveContacts in simulation.hpp | zweimal Tore plus Treffer | 200/200 korrekt, beide treffen. 32 Referenzen ohne leeres Derby. Seed 824024 mit ursprünglichen Startpositionen 13 × 2 + 16 = 42 | Derby153.csv, F/binE/logs/derby.txt, FinalK/logs/Sportfeld.csv | BESTANDEN |
| Zehnkampf | letzter Schritt vor Wechsel verloren | zu früher Wechsel | idempotenter Abschluss nach Kontakt | 10 × 480 | alle 12 Starts. Letzter und vorletzter Treffer mit und ohne Tor ändern Derby-Remis zum Sieg | Grenzen.txt | BESTANDEN |
| Sitzverteilung | Druckerlauf 122/36/42 | unterschiedliche erste Wege | gespiegelte Ziele, gemeinsame Startlinie, geloste Derbybahnen | prüfen ab 5 Prozentpunkten | neuer Satz 5.200 Spiele, Derby +1,25 Prozentpunkte, 95-Prozent-Intervall −2,45 bis +4,95. Übrige 12 jeweils 0 | Bilanz.txt, Frisch.csv | BESTANDEN |
| Montag | 200 Siege durch Aussetzen | Differenz als Wertung | tuesdayEnd addiert beide Rohwerte, Anzeige getrennt | 0 Widersprüche | 300 Fälle, 0 Widersprüche, 0 Siege durch Aussetzen | FinalK/logs/eigene.txt, Grenzen.txt | BESTANDEN |
| Modi | 397 Umleitungen | festgelegte Bühne | Route, Kapitel, Raum und Sektor einzeln geprüft | 10.000 gültige Starts | 23.811.411 Schritte, 397 erklärt, 0 Fehler, 777 Aktions- und 394 Effektkriterien | Buehnen.csv, F/binE/logs/modi150Matrix.txt | BESTANDEN |
| Meisterziele | 80 identisch endende Texte und die Kopien-Variante | Mehrfachtreffer | 81 Aufgaben an Spezial, Stress oder Voraktion gebunden | Auslösbarkeit | positive und negative Spielabläufe, 687 Protokollzeilen. Individueller Speicherzyklus pro Ziel noch offen | schicht/run.log, Quellcode/docs/Meister153.tsv | OFFEN |
| Bernd und Lothar | 41,3 und 62,2 % | KI und Rollen nicht eindeutig trennbar | kontrollierte Distanzreihe statt pauschaler Werteänderung | Ursache isolieren | 1.960 und 2.961 Siege aus je 4.752 | Reichweite.csv, Bilanz.txt | OFFEN |
| Buch VI | 45 kurze Kapitel | kurze Sammel- und Aktionsziele | Daueranalyse, keine Wartezeit eingefügt | keine Soforterfolge | 45 unter 300 je Besetzung, Minimum 93 bzw. 76. Alle Bücher 1.738 Kriterien bestanden | F/binE/logs/modi150.txt | OFFEN |
| TATARUS | 100 Rollen | Sicherung und Wiederanlauf | Schnittstelle unverändert | 1.250 Schritte je Rolle | 9.600 neuronale Zustände, 100 Fortsetzungen, NERVUS und 6 Sozialtests, Wiederholung identisch | E/logs/Organismen.txt, Schichten.csv, Wiederholung.csv | BESTANDEN |
| Rita | kein Direktversuch | Einstieg fehlte | gemeinsame Deckungsentscheidung in figurenki.hpp, Testkopie | Original erhalten | 0 vor und 44 nach Streit bei 100 möglichen Zufallswerten in diesem Lauf. 170 Kriterien | Rita/run.log, Rita/RitaNachher.png | BESTANDEN |
| Moral | 38 %, 57.532 Produktion | Faktoren unsichtbar | Bericht aus letzter Berechnung | max. 6 je Schritt, max. 22 Schritte | 2.304 Kombinationen, dynamisch alle vier Geschwindigkeiten 38 % und 57.532 | F/logs/Moral.csv, moral151/run.log | BESTANDEN |
| Beobachten | Median 8,98 s | frühes Ausscheiden | öffentlicher Stress im eigenen Feld, ruhiger Modus ohne Wechsel | kein Einfluss auf Runde | 2.400 Vierer, Median 8,98 s, p90 17,05 s, 420 ab 15 s, 967 UI-Prüfungen | Bilanz.txt, UIFinal/Beobachtung.png | BESTANDEN |
| Netzwerk und Profile | ältere Stände | geänderte Regeln | Protokoll 14, ältere Aufzeichnungen als Zustandsbilder lesbar | kontrollierte Kompatibilität | Migration mit bytegleicher Sicherung, beide Server, 8 aktive und 24 Zuschauer, Relay, Rollback, KI und Rückkehr. Vollständiger Altbestand offen | F/binE/logs/Server.txt, profiltest.txt, netwin.txt | OFFEN |
| Windows und Handbuch | 1.5.2 | neue Fassung | KR Windows x64, C++20, Rust | integrierte Tests und PDF | 847 Tests, 610 Seiten, 4.209 interne Links, 100 Akten, 300 Registereinträge, 76 Praxisanleitungen | RCTest/Testbericht.txt, rcmanual.log | BESTANDEN |
| Dauer und Hardware | kein Vierstundenbeleg | Kurzprüfung | isoliertes Windows-Profil | 14.400 Sekunden | siehe RCDauer. Kein vierstündiger Mischbetrieb, keine menschliche Internetpartie | RCDauer/Dauer.csv, Prozess.csv | OFFEN |
| Auslieferung | bisheriges Paket | geänderte Dateien | neu entpackt und installiert | identische Dateien, Start und Ton | 62 Dateien, Neuinstallation, Deinstallation mit Erhalt fremder Dateien, SDL-Audio, 240 TLS-Antworten | RC/portabel.log, RC/Portabel/Netz.log | BESTANDEN |

## Einordnung

Die Kontrollserie 925000–925199 für A, D und den Zwischenstand liegt in KontrolleA.csv, KontrolleD.csv und KontrolleE.csv. Nach der Bahnänderung wurde 1025000–1025199 verwendet. Je Wettbewerb bilden beide Sitzfolgen eines Seeds einen Cluster. Das Intervall in Bilanz.txt ist der Mittelwert der paarweisen P1-Differenz plus/minus 1,96 Standardfehler. Es ist keine Aussage über alle möglichen Startbedingungen. Die alten sechs Derbyabweichungen wurden mit dem ursprünglichen physischen Aufbau in Derby153.csv reproduziert und korrigiert. Durch die neue Startvergabe liefert 824024 ohne Fixierung bei 88 gegen 17 jetzt 32 zu 32. Das ist eine andere Fahrt. Im Hockey hatten alle 232 Remis des neuen Satzes Tore. Die längste Phase ohne horizontale Puckbewegung dauerte 34 Schritte. Die Spalten zu Ballbesitz und Pfosten sind aus der letzten Berührung und Richtungswechseln abgeleitet.

Im Distanztest wurden 6.048 Konstellationen mit identischen Eingaben, sechs Gegnern, drei Stufen, beiden Regeln, beiden Seiten, mit und ohne Deckung gemessen. Ohne Deckung traf Bernd bis zur maximal getesteten Entfernung 352, Lothar bis 336. Beide verursachten 15 Schaden und waren in Schritt 53 wieder bereit. Der stärkere KI-Sieger hat hier keinen Reichweitenvorteil. Aktive Fenster, Konterchancen und die Trennung von KI- und Rollenwirkung sind weiter zu untersuchen. Es wurde kein pauschaler Ausgleich vorgenommen. Buch VI enthält keine sofortige Erfüllung in den gemessenen Läufen. Das beweist keinen Ausschluss aller überspringbaren Entscheidungen.

Bei Seed 71 an Tag 10 zeigt Petra sieben veränderte Antriebswerte und Norbert null. Beide haben eine Pulsdifferenz. Die Anzeige rundet auf fünf Nachkommastellen. Die Reiz-, Bonus- und Nullvarianten liegen in E/logs/Schichten.csv. Linux nutzt die mitgelieferte zlib-Anpassung. Diese Testarchive gehören nicht in Windows-Profile.

Bildmessung.csv dokumentiert je drei Messungen nach einem Aufwärmlauf mit 2.160 Bildern über dieselben Szenen. Die Werte summieren Simulation, Zeichnen und Präsentation. Es gab parallele Prüflast. Die Maxima des Kandidaten liegen zwischen 18,494 und 25,592 ms. Der Arbeitssatz steigt während der Szenen von etwa 69 auf 206 bis 210 MiB. Das ist kein Nachweis für langfristige Speicherstabilität. Eingabelatenz wurde nicht gemessen. Der letzte reale Kurzlauf endete regulär nach 180,009 Sekunden und 10.778 Bildern. Der separate 120-Sekunden-Vorlauf zählt nicht dazu.

## Wiederholung

Im entpackten Gesamtpaket mit Python ab 3.11 ausführen. Die Auswertung prüft alle Hashes, die innere ZIP, den EXE-Hash, beide Handbuchdateien, die Kernprobe und die Serien.

~~~text
python -B Quellcode/Labor/Paketcheck153.py
~~~

Für neue Messungen aus dem Quellordner. Die Zielverzeichnisse müssen neu sein. Die Skripte wurden in getrennten Teilaufrufen ausgeführt. Die zusammengefassten Einstiege wurden nicht noch einmal als durchgehende Prozesskette ausgeführt. Ein Fehler liefert einen von null verschiedenen Status, 2 bezeichnet bei den Bash-Einstiegen ein bereits belegtes Ziel. Die Python-Auswertung verlangt aktive Assertions.

~~~bash
bash Labor/Abnahme153.sh ../Auftrag /tmp/epc153-e
# Im Git-Checkout mit Referenzcommit
bash Labor/Basis153.sh ../Auftrag /tmp/epc153-ad
python3 Labor/Vergleich153.py /tmp/epc153-e /tmp/epc153-ad
~~~

Windows benötigt KR 4.3.2, PowerShell 7, Python mit ReportLab und pypdf sowie die OpenSSL-Bauumgebung des Projekts. Das Verzeichnis ServerBin muss EPostServer.dll und libepostserver.so aus Online/Serverbau.py enthalten. Die Messung kann mit den beigefügten geprüften Serverkernen aus dem Windows-Paket wiederholt werden.

~~~powershell
./Labor/Abnahme153.ps1 -KR $KR -Ziel H:/EPC153-Neulauf -ServerBin $ServerBin -Python $Python -Dauer 180
./Labor/Dauer.ps1 -Spiel ./EPostChaos-1.5.3 -Ziel H:/EPC153-Dauer -Sekunden 14400
~~~

Der bestehende Dauertreiber rotiert Kampf, Training und Replay. Er deckt den geforderten vierstündigen Mischbetrieb allein nicht ab. Dafür bleiben Wechsel in Sport, Campus, Testkopie, Speichern und Laden sowie Netzwerkzyklen im selben Lauf offen. Die Laborläufe sind Simulationen und lokale Clients. Die Netzprüfung war keine menschliche Internetpartie.

## Offene Praxisprüfung

1. Mit zwei bis vier Personen Feierabend starten. Aus einem laufenden Kampf ausscheiden, K.-o.-Angabe und Platzfarben vergleichen, ruhige Darstellung einschalten. Die Anzeige muss ohne Einfluss auf aktive Spieler lesbar bleiben.
2. Auf Deutsch und Englisch die Tasten 1 bis 3 sowie den Mausweg benutzen. Mit realem Gamepad und Tastatur vor, während und nach Ritas Streit abbrechen und Profil wechseln. Bei 1280 × 720 und 1920 × 1080 dürfen weder Text noch Bedienelemente abgeschnitten werden. Originaldaten müssen erhalten bleiben.
3. Im Sportmanager F6 und manuelle Eingaben vergleichen. Letzte Torfahrt, Treffer, Wurf und Ballaktion im Zehnkampf aufzeichnen. HUD, Endabrechnung, gespeicherte Wiederholung und beide Server pro Ereignis abgleichen. Für sämtliche Grenzfälle und geometrischen Spiegelungen fehlt noch dieser vollständige Vergleich.
4. Alte Aufzeichnungen und Einladungen von 1.5.2 prüfen. Eine alte Einladung darf keine laufende Sitzung mit gemischtem Protokoll erzeugen. Archivbilder müssen unverändert wiedergegeben oder mit verständlichem Fehler abgelehnt werden.
5. Mit Headsets und echten Controllern einen Raum mit acht Menschen spielen. Sprachaktivierung, Stummschalten, Trennung, Wiederbeitritt und Fokuswechsel prüfen. Stottern, verlorene Eingaben und verworfene Platzzuordnungen mit Uhrzeit und Szene festhalten.
