# E-POST CHAOS 2.0.0 · Lokale Abnahme für Windows x64

## Einstieg

Drücke **4** im Hauptmenü. Die Feierabendrunde startet mit Enter. Mit ↓ und Enter wählst du das Komplettprogramm. Über **Studio → E-POST CHAOS TV → M** gelangst du ebenfalls zur Auswahl. Die Bedienung erklären [Donnerstag](Donnerstag200.md) und das [TV-Programm](TV200.md).

## Prüfungen

| Prüfgegenstand | Beobachtung |
|---|---|
| KR Compiler IDE 4.3.2, Windows x64 | Aus entpackten Quellen gebaut. 1.031 integrierte Prüfungen bestanden. Nach dem Build wurden Handbuchlayout, englische Katalogeinträge, Dokumentationsdateien und ihre Paketlisten ergänzt. Die kompilierten Quellen entsprechen der Developer-ZIP. |
| Windows-Paket | Entpackt, in einen separaten Zielordner installiert und dort mit 1.031 bestandenen Prüfungen getestet. SHA-256 aller 168 Dateien zwischen Spielverzeichnis, entpackter und installierter Fassung verglichen. |
| TV-Marathon | 699 von 699 Sendungen in 1.054.364 beschleunigten Simulationsschritten. Keine Fehler oder Auslassungen im abschließenden Lauf. Der Laborlauf rendert den Sendungsbeginn. Die ersten fünf Partien lieferten Studiomaterial. |
| Diagnose | Die erste verschärfte Prüfung meldete 17 Mal Stillstand. Direkte Positionsänderungen, Sportaktionen und automatische Geschütze fehlten in der Erfassung. Nach Korrektur der ersten 16 Fälle und anschließend der Kantinenverteidigung lief der Katalog vollständig durch. Der Kontrollfall erkennt zwei untätige Kämpfer bei Tick 901. |
| WM | 181 Spiele unabhängig nachgerechnet, alle Tabellenplätze bestätigt. Rita gewann den Einzeltitel. Team 6 erreichte 84 Punkte aus 51 Gruppenpunkten und elf K.-o.-Siegen. Die Teamwertung beruht auf den Einzelspielen. |
| KRVN | Ein Host und drei Zuschauer über TCP sowie über Direktverbindung und Relay. Gleicher Ergebniszustand, Tipps, Abstimmung, Reaktionen, Wiedergabe und synthetischer Audiotest. Der gemischte Test wurde mit der entpackten Version wiederholt. |
| Mediathek | Echtes Highlight geladen, Export abgebrochen, erneuten Export vollständig dekodiert. 148 Bilder, 30 fps, 640 × 360 Pixel, 4,93 Sekunden, ohne Ton. |
| Control Center | 158 gesonderte Prüfungen bestanden. CSV mit Kopfzeile und 30.918 Datenzeilen. JSON mit je 100 Personen im aktuellen Stand und im Vergleichsstand. |
| Balance | Labor/Kampfbalance.cpp mit fünf Rollen zu je 72 Duellen sowie Reichweiten- und Rückkehrtests. Beobachtete Siege je 72 Duellen lagen zwischen 30 und 43. Das ist eine Stichprobe. |
| Sprachen | 20 Kataloge mit je 22.519 Schlüsseln. 20 PDF-Handbücher mit je 710 Seiten, 4.832 internen Links und 7.607 Segmenten sowie 20 Textfassungen. Alle 40 Dateien mit den installierten Ausgaben verglichen. |

## Grenzen

Die 699 Sendungen enthalten alle 100 auswählbaren Regeln, 100 Figuren und 100 Arenen. Karriere verwendet je Abschnitt eine bestehende Kampfregel. Die Ergebnisse enthalten deshalb 99 unterschiedliche interne Kampfregeln. Niederlagen bleiben Niederlagen. Die Kapitel werden einzeln gezeigt. Nicht alle Verzweigungen und Kombinationen sind damit gespielt. Bei Stationen, die ein Menü öffnen, zeigt der Rundgang den Einstieg. Die simulierte Woche ist eine begrenzte Vorführung in einer Testkopie.

Die Extremserie hat 49.500.000 nominelle Starts. Die Paar- und Indexzuordnung wurde geprüft. Diese Zahl bezeichnet keine gemessenen Kämpfe. Online laufen die 100 Kampfmodi. Die Tests fanden auf einem Rechner statt. Ein WAN-Test und eine Hörprobe mit echten Headsets stehen aus. Die Katalog- und Layoutprüfungen ersetzen keine vollständige muttersprachliche Durchsicht. Der Vierstundentest wurde wie vereinbart ausgelassen.

Die Mediathek speichert Rekorde für Kombos, Stürze und Treffer. Eigene Kategorien für sämtliche vorgeschlagenen humoristischen Höhepunkte fehlen. Die Stadt verwendet stilisierten Verkehr. Wohnungen sind Mietblöcke, Gehaltswünsche führen zu Zulagen und Insolvenz löst die Sanierung aus. Der virtuelle Sender nutzt Bildschirmtexte ohne automatische Sprachausgabe.

## Nachvollziehen

Im Prüfarchiv liegen die Arbeitsprotokolle, Tabellen, der exportierte Clip und die Bilder. Starte dort `python TVWertung200.py`, um die WM und die Indexzuordnung erneut zu prüfen. Für den Simulationslauf ist im Developer-Paket `Labor/TV200.cpp` enthalten. Verwende dafür ein separates leeres Arbeitsverzeichnis.
