# E-POST CHAOS 1.4.0 · Lokale Windows-x64-Abnahme

**Geprüftes Paket** · `EPostChaos-1.4.0-Windows-x64.zip` · 46.473.304 Bytes · 55 Dateien. [Release auf GitHub](https://github.com/kruemmel-python/E-POST-CHAOS/releases/tag/v1.4.0) · [Prüfsummen](../Labor/Ergebnisse140/SHA256SUMS.txt)

| Datei | SHA-256 |
| --- | --- |
| ZIP | `b091eb7ed2920233f8cb86d27e8af6177281387e19623048ecf8a5ef1657f25f` |
| EPostChaos.exe | `4ab3bf1630a786d1a43d6278d3aaca46f434755dd2f27ed75651c13fd5f7d024` |
| EPostTatarus.dll | `ff6f1e8058c4cd23991a97dc0af2f2b0d9fc0810dc0d503551d502b5d46886fd` |
| PDF | `23e7c479d79eed6d24c17ce2ec460a84321a1a47a9d4f2c5fb673300dfe9eb72` |

## TATARUS

Die [native Spielbrücke](../Tatarus/Bruecke.cpp) instanziert 80 getrennte SyntheticOrganism-Objekte mit eigenen Startwerten und individuellen Lernspeichern. Die [Quellherkunft](../Tatarus/Herkunft.md) nennt die beiden Änderungen am Forschungscode. Alle 84 Dateien des eingebetteten Quellarchivs wurden mit den lokalen Dateien byteweise verglichen.

- Die ursprünglichen Prüfungen zum Nervensystem sowie die sechs sozialen Referenzfälle liefen erfolgreich. [SDK-Ausgabe](../Labor/Ergebnisse140/SDK.txt)
- Die DLL aus dem Spielpaket berechnete 1.250 Schritte je Person, insgesamt 100.000, in 54,0105 Sekunden. Geprüft wurden getrennte soziale Reaktionen, endliche Messwerte, aktive Synapsen, Lernen und Wiederaufnahme aller 80 Personen. Bei einer defekten jüngsten Generation wurde die ältere geladen. Bei zwei beschädigten Ständen blieb das Schreiben gesperrt. [Prüflauf](../Labor/Ergebnisse140/Organismen.txt)
- Das [Spiel mit Software-Renderer](../Labor/Ergebnisse140/Studio.txt) prüfte die Anbindung, getrennte Profile, soziale Eingaben, Teams, Doppelgänger und Rückkehr in die Firma. Das erste Teamprüfprogramm sendete das Ergebnis direkt und über den normalen Spielablauf und konnte noch ältere Ereignisse lesen. Der Nachtest wartet auf die vorherigen Reaktionen und führt die Teamwertung ausschließlich über die Spielschleife aus. Der Spielcode verbucht den Sieg für alle Teammitglieder und unterdrückt einander widersprechende Ergebnisse einer mehrfach besetzten Rolle.
- Der Fensterlauf der entpackten EXE lud das Modul ohne KR-Verzeichnis im Suchpfad. Er prüfte Pulse, Synapsen und Fortschritt aller 80 Rollen, speicherte das Testprofil und verifizierte die Datei der letzten Rolle. Die kompakte Profilsicherung und die beiden großen Organismusgenerationen werden separat verwaltet. [Umzug und Bedienung](Leben140.md)

## Funktionsprüfung

| Umfang | Ergebnis |
| --- | --- |
| KR Compiler IDE 4.3.2, C++20, Rust und SDL3 | 725 Prüfungen im Build und dieselben 725 im entpackten Paket bestanden. [Testbericht](../Labor/Ergebnisse140/Paket-Spieltests.txt) |
| Spielkern und Paket | Identische Tickspur im unabhängigen Labor und in der ausgelieferten EXE. [Kernprüfung](../Labor/Ergebnisse140/Matrix.txt) |
| Profile und Betrieb | 341 Prüfungen einschließlich älterer Datenformate bis 1.3.0, neue höchste Rollen- und Arenakennung, erneutes Speichern und Laden. [Betriebsprüfung](../Labor/Ergebnisse140/Betrieb.txt) |
| Studio, Firmenalltag und TV | 1.174 Prüfungen einschließlich aller 40 Räume, 102 Archivpositionen, 100 Plattformen einschließlich der drei Grundplattformen, 24 Großkämpfe und 231 TV-Spiele. |
| Regeln | 1.232 Kriterien, alle 121 Kapitel mit zwei und vier Computern. [Kampagnen](../Labor/Ergebnisse140/modi140.txt) |
| Modi und Bühnen | 6.400 Kombinationen, davon 317 mit regelgebundener Bühnenwahl, 15.720.779 Simulationsschritte. [Matrix](../Labor/Ergebnisse140/modi140Matrix.txt) |
| Ereignisse | 80 Arenen × 400 Ereignisse, 17.164.914 Aufrufe. Zusätzlich 174 direkte Wirkungsnachweise, 64 Aktions- und Speicherkriterien und 581 UI-Prüfungen. [Spielwelt](../Labor/Ergebnisse140/spielwelt100.txt) |
| Figuren | 18.530 Prüfungen, darunter 2.400 unterschiedliche Darstellungen. [Methodik und Balance](Figuren140.md) |
| Musik | 55 PCM-Aufnahmen aus 21 Instrumentgruppen mit Prüfsummen und Quellenangaben. 120 unterschiedliche Renderproben mit je 64 Schritten, endlichen Werten, Stereodifferenz und Spitzenwert unter 1. [Messwerte](../Labor/Ergebnisse140/Musik.csv) |
| Anleitung | 220 Seiten mit Text, 220 Lesezeichen und 751 gültige interne Sprungziele. Sichtproben von Inhaltsverzeichnis, Montag, Live-Monitor, Figurenprofil und letzter Arena. |
| Installation | Beschädigte Musikbank abgewiesen, Installation, erneute Installation, Entfernung mit Erhalt geänderter und eigener Dateien sowie Fenster- und Netzstart erfolgreich. [Paket](../Labor/Ergebnisse140/Paket.txt) |

Die Kampagnen enthalten 11, 15, 25, 30 und 40 Kapitel. Die Summe von 121 schließt den elften Abschnitt der ersten Geschichte ein. Bei der Belegschaft ergänzt Gina Gewerkschaft den bereits vorhandenen Günni. Im TV-Ligabetrieb spielen 64 Personen, 16 weitere stehen für Transfers bereit.

## Spielbalance

Der Pilot umfasste 101.120 reguläre Duelle aller 3.160 Paarungen in beiden Sitzordnungen auf 16 Stufen. Nach Korrekturen bei Vanessa, Herbert und weiteren Rollen lagen die zusammengefassten Siegquoten je Rolle zwischen 43,87 und 57,99 Prozent. Die erste Direktserie über 7.680 Duelle fiel zugunsten von Rita aus. Die [unabhängige Kontrollserie](../Labor/Ergebnisse140/Bestaetigung-Rita.csv) mit 23.040 weiteren Duellen ergab 11.488 Siege für Rita, 11.443 für Torsten und 109 Remis. Ein Gesamtnachteil für Rita war nicht nachweisbar. Auf „Praktikant“ bleibt ein Vorteil für Rita mit 861 zu 579 Siegen. Die Pilotserie deckt pro Paar und Stufe eine Arena aus den ersten sechs ab. Sie ist keine vollständige Kreuzung mit sämtlichen Bühnen.

## Bildtakt und Spielnetz

Drei Messungen unter Windows mit Direct3D 11 und VSync bei 60 Hz. Jede umfasste 780 Bilder Viererkampf, 780 mit synthetischer Sprachlast und 600 Replay-Bilder. Alle 80 Organismen liefen im Kampf und pausierten während der Wiederholung. Die aktive Bildzeit enthält Simulation, Rendering und Present. Das Warten vor der Eingabe fließt in den separat gemessenen Abstand zweier Present-Rückgaben ein.

| Lauf | Aktive Zeit P99 | Über 16,67 ms bei 2.160 Bildern | Bildabstand P99 | Present pro Sekunde |
| --- | ---: | ---: | ---: | ---: |
| [1](../Labor/Ergebnisse140/Bildtakt1.txt) | 9,48 ms | 2 | 17,14 ms | 59,97 |
| [2](../Labor/Ergebnisse140/Bildtakt2.txt) | 9,55 ms | 4 | 17,20 ms | 59,92 |
| [3](../Labor/Ergebnisse140/Bildtakt3.txt) | 10,20 ms | 5 | 17,29 ms | 59,87 |

Der höchste Abstand zweier Present-Rückgaben lag bei 52,18 ms. Eine durchgehende Obergrenze von 16,67 ms ist nicht belegt. Parallel liefen zeitweise weitere lokale Prüfungen.

Das [Spielnetz](Netzabnahme140.md) bestand 93.081 Bildprüfungen, 64 Rollback-Vergleiche, den Hostwechsel mit vier und acht Spielern, TLS mit 16 Zuschauern und Tests der Windows- und Linux-Serverkerne. Fünf lokale Verzögerungsläufe mit 0, 40, 80 und 150 ms nomineller Hin- und Rücklaufzeit sowie 80 ms mit Schwankungen lieferten jeweils 240 vollständige TLS-Antworten. Die lokale Vermittlung funktionierte mit getrennten Zugängen.

## Grenzen und Wiederholung

Die [Messprotokolle](../Labor/Ergebnisse140) stammen aus getrennten Läufen. Das [Sammelskript](../Labor/Abnahme140.ps1) bündelt die Schritte zur Wiederholung und wurde auf PowerShell-Syntax geprüft. Ein zusätzlicher Gesamtlauf dieses Skripts erfolgte nicht. Der Vierstundentest entfiel auf Wunsch. Es gab keinen Test über mehrere physische PCs, keinen Hörtest mit echten Headsets und keine öffentliche Serverbereitstellung.

Der Achtspielermodus korrigiert Sprünge, Schläge und Spezialaktionen bis acht Ticks rückwirkend. Für den Viererkampf gilt der Eingabepuffer. Gruppenplätze werden bei der Suche nicht garantiert reserviert. Online werden keine persönlichen Organismusspeicher übertragen. Die Forschungswelten sind Spielaufgaben. Nur TATARUS ist als echter Forschungskern integriert. Musik und Sprache verwenden den lokalen Sampler, Windows-Sprachausgabe und eigene Aufnahmen.
