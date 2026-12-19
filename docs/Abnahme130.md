[Zurück zum Projekt](../README.md) · [Prüfstand](../Labor/README.md) · [Messdaten und Protokolle](../Labor/Ergebnisse130)

# Abnahme von E-POST CHAOS 1.3.0

Am 19. Dezember 2026 unter Windows x64 mit der KR Compiler IDE 4.3.2 geprüft. Die Prüfungen liefen mit eigenen Verzeichnissen und Testprofilen. Der Vierstundenlauf wurde auf Wunsch ausgelassen.

## Ergebnisse

| Bereich | Ergebnis |
| --- | --- |
| Windows-Spiel | Der KR-Build und die strikte C++20-Prüfung mit `-Wall -Wextra -Werror` waren erfolgreich. 627 integrierte Prüfungen bestanden im Build und erneut nach dem Entpacken. |
| Installation | Alle 42 Dateien im ZIP stimmen mit dem freigegebenen Ordner überein. Das Spiel startete mit Windows-Systemordnern im Suchpfad. Fenster, SDL und SAPI funktionierten. Installation, Aktualisierung und Deinstallation erhielten eigene und geänderte Dateien. Die Installation wies eine absichtlich beschädigte Kopie der Musikbank ab. |
| Profile und Steuerung | 262 positive Prüfungen mit dem Testprofil aus 0.9.0. Weitere 288 Prüfungen mit den Testdaten aus 1.0.0 und 1.2.0. Beim alten Kartenversuch belegte der Test die reservierten Plätze 192 bis 299. Der korrigierte Aufbau prüft die tatsächlichen Serien 0 bis 191 und 300 bis 363 sowie die Zuordnung aller 64 Nachtakten. |
| [Campus, Studio und Liga](Studio130.md) | 914 Prüfungen mit Testdaten aus 1.1.0. Darunter eine geführte Tour durch alle 20 Räume, gespeicherte Beziehungen, Forschung, Regie, Plattformen, Mod-Export, Import, beschädigte Sicherungen, 24 Achterkämpfe und eine Saison über 231 Spiele. |
| [Kampagnen und Modi](Modi130.md) | 902 Kriterien, 47 gezielte Aktionen, 514 Oberflächenprüfungen und 106 Bildschirmaufnahmen. Die Kombinationen aus 64 Modi und 56 Arenen ergaben 3.584 Fälle mit 9.699.746 Simulationsschritten. Der Prüfstand berücksichtigt feste Bühnen, offene Trainings und gescheiterte Spielaufträge. |
| Spielwelt | 56 Arenen und 250 Ereignistypen in 14.000 Kombinationen, 7.508.854 Aufrufe, keine Fehler. |
| Chaos mit Extras | 225.792 Duelle, alle 2.016 Rollenpaare pro Arena in beiden Sitzfolgen. 112.945 Siege auf Platz 1, 112.667 auf Platz 2, 180 Remis. Median 1.807 Simulationsschritte. Alle 250 ersten Ereignisse traten auf. Eine zweite Simulation lieferte bytegleiche CSV-Dateien. |
| [Figuren](Figuren130.md) | 1.832 Prüfungen der Grundmechanik sowie 2.248, 3.325 und 2.455 Prüfungen der Erweiterungen. 471 positive Schichtprüfungen. Die Atelierprobe bestätigte 1.600 unterschiedliche Darstellungen und bestand 2.524 Prüfungen. |
| [Musik](../assets/Orchester.json) | 55 Aufnahmen in 21 Instrumentgruppen mit einzeln geprüften PCM-Prüfsummen. Der Test erzeugte für alle 100 Titel unterschiedliche, endliche Stereosignale ohne digitale Übersteuerung. Die Aufnahmequalität wurde technisch geprüft. Für den persönlichen Höreindruck steht die Jukebox zur Verfügung. |
| [Netz und Sprache](Netzabnahme130.md) | Serverkerne für Windows und Linux unter WSL. Je 746 Netzbilder, sieben Großkampfvarianten, acht aktive Plätze und 16 Zuschauer. Das portable Paket bestand auch den Hostwechsel mit vier und acht Spielern, KI-Ersatz, Nachrücken und den Zuschauertest. Der fertige Windows-Client bestand die Relay-Prüfung und erhielt bei 0, 40, 80 und 150 ms nomineller Rundlaufzeit sowie bei 80 ms mit Jitter jeweils 240 vollständige TLS-Antworten. |

## Balance und Grenzen

Die [551.520 Duelle und beiden zusätzlichen Kontrollreihen](Figuren130.md) messen das Verhalten der KI. Im direkten Hauptvergleich stehen 3.578 Siege für Rita, 3.590 für Torsten und 32 Remis. Die unabhängige Kontrolle über 36.000 Duelle zeigt keinen statistisch nachweisbaren Gesamtnachteil für Rita. In der Aufschlüsselung nach KI-Stufe bestehen Unterschiede. Torsten war auf Azubi, Vorstand und Zentralrechner im Vorteil, Rita auf Praktikant. Auch andere Figuren reagieren unterschiedlich auf die Schwierigkeit. Alex erreicht 41,36 % auf Azubi und 65,61 % auf Legende.

Die Netztests verwendeten getrennte lokale Prozesse, künstliche Verzögerungen und Prüfsignale. Die Ergebnisse erlauben keine Aussage über konkrete Internetanschlüsse oder die Sprachqualität verschiedener physischer Headsets. Die Anleitung wurde auf 156 Seiten erzeugt und anhand gerenderter Stichproben kontrolliert.

## Bildtakt mit VSync

Jeder Lauf enthält 780 Bilder ohne Sprachlast, 780 mit Sprachlast und 600 im Replay. VSync 1 blieb bis zum letzten Bild aktiv. Die aktive Zeit umfasst Simulation, Zeichnen und Präsentationsaufruf. Der vollständige Abstand enthält zusätzlich Eingabe und das Warten auf den vorgesehenen Zeitpunkt.

| Messwert | Lauf 1 | Lauf 2 | Lauf 3 |
| --- | ---: | ---: | ---: |
| Aktive Zeit, Median in ms | 8,960 | 8,956 | 8,963 |
| Aktive Zeit, P99 in ms | 9,450 | 9,540 | 9,499 |
| Aktive Zeit, Maximum in ms | 24,474 | 30,360 | 22,102 |
| Aktive Zeit über 16,67 ms, Bilder | 2 | 3 | 2 |
| Bildabstand, Median in ms | 16,667 | 16,666 | 16,667 |
| Bildabstand, P99 in ms | 17,104 | 17,132 | 17,152 |
| Bildabstand, Maximum in ms | 32,342 | 38,038 | 29,959 |
| Präsentationsaufrufe pro Sekunde | 59,972 | 59,932 | 59,978 |

In 7 von 6.480 Bildern dauerte die aktive Verarbeitung mehr als eine 60-Hz-Periode. Die P99-Werte der aktiven Verarbeitung blieben unter 16,67 ms. Die vollständigen Bildabstände lagen im Median nahe 16,67 ms und im 99. Perzentil darüber. Ein durchgängiges Maximum von 16,67 ms ist damit nicht belegt.

## Durchführung

Die Prüfungen liefen in getrennten Gruppen. Nach einem App-Update wurden unterbrochene Builds neu gestartet und fehlende oder unvollständige Simulationsblöcke nachgerechnet. Die Auswertung prüfte die vollständigen Auftragslisten. Die beiden Oberflächenprüfungen für Betrieb und Studio liefen ohne Compileroptimierung. Das ausgelieferte Spiel wurde mit der KR-Toolchain neu gebaut. Die ersten beiden Bildmessungen überschnitten sich teilweise mit anderen lokalen Prüfungen. Die dritte Messung lief nach der Paketprüfung.

Die [Prüfsummen](../Labor/Ergebnisse130/SHA256SUMS.txt) beziehen sich auf das tatsächlich geprüfte ZIP und die PDF-Datei. Die Spielsimulation des entpackten Pakets und die fensterlose Referenz erzeugten dieselbe Ablaufdatei.
