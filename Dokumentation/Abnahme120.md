[Zurück zum Projekt](../README.md) · [Prüfstand](../Labor/README.md) · [Messdaten](../Labor/Ergebnisse120)

# Abnahme von E-POST CHAOS 1.2.0

Am 19. Dezember 2026 unter Windows x64 mit der KR Compiler IDE 4.3.2, SDL3 und den nativen Spielmodulen geprüft. Der Vierstundenlauf wurde auf Wunsch ausgelassen. Alle Prüfungen verwendeten eigene Verzeichnisse und Testprofile.

## Technische Prüfungen

| Bereich | Ergebnis |
| --- | --- |
| KR-Build | 514 erfolgreiche Prüfungen im finalen Windows-Build. Die separate C++20-Syntaxprüfung mit `-Wall -Wextra -Werror` bestand ebenfalls. |
| Profile, Bedienelemente und Replay | 192 positive Prüfungen mit dem 0.9.0-Testprofil, einschließlich 60 Musikstücken, AVI, Einzelbild und ultrabreiter Darstellung. 140 erfolgreiche Prüfungen mit 1.0.0-Daten. |
| [Studio](Studio120.md) | 735 Prüfungen mit den Testdateien aus 1.1.0. Darunter höchste neue IDs, Sicherheitskopie, veränderte Daten, Talentstufen, sechs Ebenen, Export und erneuter Import, ein verworfener Rücksprung, 20 Achterkämpfe und eine Saison über 127 Spiele. |
| [Kampagnen und Modi](Modi120.md) | 25 Kapitel mit wechselnder Besetzung. 516 Kriterien, 48 gezielte Aktionen und 393 Prüfungen der neuen Oberfläche. Die früheren Oberflächenprogramme bestanden mit 522 und 238 Prüfungen. Die 615 Kombinationen der 15 neuen Modi mit allen 41 Arenen erreichten eine gültige Abrechnung. |
| Arena und Ereignis | 41 × 150 Kombinationen, 3.298.792 Aufrufe, keine Fehler. |
| Chaos mit Gegenständen | 92.496 Duelle und eine bytegleiche Wiederholung. 1.128 Paare, jeweils in beiden Sitzfolgen pro Arena, über 15 rotierende KI-Stufen. 46.267 Siege auf P1, 46.153 auf P2 und 76 Unentschieden. Median 1.804 Frames. Alle 150 Ereignistypen kamen vor. |
| [Figuren](Figuren120.md) | 2.509 erweiterte Prüfungen, zwei Reihen mit je 1.336 Prüfungen, 375 Schichtprüfungen, 1.660 Atelierprüfungen und 960 visuell unterschiedliche Darstellungen. |
| [Netzwerk und Sprache](Netzabnahme120.md) | Vierer- und Achterräume, Übernahme nach Verbindungsabbruch, KI-Ersatz, Nachrücken, vier lokale Ansageplätze und 48 ältere Replay-Szenen. Außerdem 11.975 nativ erzeugte Spielbilder und alle 150 Ereignis-IDs separat geprüft. |
| Server | Die korrigierten Serverkerne für Windows und Linux unter WSL wurden mit je 44 Modi, 41 Bühnen, TLS-Wiederaufnahme, Weltposition, Turnierbaum und Saisonwertung geprüft. Die acht gleichzeitigen Kampfplätze laufen auf einem Spieler-PC. |

## Verhalten der KI

Der [Balanceversuch](Figuren120.md) umfasst 203.040 Duelle über 48 Figuren und 15 KI-Stufen sowie 7.200 direkte Vergleiche zwischen Rita und Torsten. Alle liefen innerhalb des Zeitlimits. 360 gezielt erneut simulierte Partien mit geänderten Ergebnissen gegenüber dem Vorlauf waren reproduzierbar.

Rita gewann 3.586 Partien, Torsten 3.581. 33 endeten unentschieden. In dieser Messreihe lässt sich über alle Stufen kein allgemeiner Nachteil für Rita nachweisen. Beim Praktikanten hat Rita einen statistisch erkennbaren Vorteil. Die Gesamtanteile aller Rollen reichen von 42,36 % für Sabine bis 57,94 % für Marcel. Die größte Spannweite über einzelne Stufen zeigt Alex mit 28,55 % auf Azubi und 64,89 % auf Legende. Diese Ergebnisse beschreiben die KI unter den festgelegten Bedingungen. Sie sagen wenig darüber aus, wie Menschen die Figuren einsetzen.

## Bildtakt

Drei Messreihen mit jeweils 2.160 Bildern, davon 780 ohne Sprachlast, 780 mit Sprachlast und 600 im Replay. VSync 1 blieb bis zum letzten Bild aktiv. Die aktive Zeit umfasst Simulation, Zeichnen und Präsentationsaufruf. Der vollständige Abstand enthält zusätzlich Eingabe und das Warten auf den vorgesehenen Zeitpunkt.

| Messwert | Lauf 1 | Lauf 2 | Lauf 3 |
| --- | ---: | ---: | ---: |
| Aktive Zeit P99 in ms | 12,498 | 9,570 | 11,126 |
| Aktive Zeit Maximum in ms | 23,047 | 16,886 | 17,177 |
| Aktive Zeiten über 1000/60 ms | 5 | 1 | 1 |
| Vollständiger Bildabstand P99 in ms | 19,902 | 17,112 | 18,021 |
| Rückgaben pro Sekunde | 59,957 | 60,009 | 60,003 |

Das 99. Perzentil der aktiven Zeit lag in allen drei Durchgängen unter 16,67 ms. Sieben von 6.480 Einzelbildern überschritten die Schwelle. Der Prüfstand misst den Softwareaufruf und kann die tatsächliche Latenz am Monitor nicht bestätigen. Für die Messungen lief das Praxisprogramm aus dem Quellprojekt mit ausgeblendetem Fenster. Während der Messungen waren weitere lokale Arbeiten aktiv.

## Fehler und Nachprüfungen

- Bei fünf KI-Duellen auf den Bühnen 34 und 36 wurde das Zeitlimit erreicht. Kürzerer Schutz statt wiederholter Heilung und seltenerer Nachschub beseitigten diese Fälle. Der vollständige Vergleich wurde nach den letzten Kampfanpassungen nochmals ausgeführt.
- Paket-Pong endete zuerst in allen 41 Arenen unentschieden. Nach der KI-Korrektur gab es im gezielten Nachlauf 38 Entscheidungen. In der Zombie-Nachtschicht erreichte die KI nach Beseitigung der blockierenden Gegner die Wiederbelebung rechtzeitig. Die älteren Modustests wurden erneut ausgeführt.
- Der Ersatzhost meldete nach einem Wechsel den falschen Platz. Beide Raumgrößen wurden nach der Reparatur mit laufenden Spielprozessen und einem TCP-Abbruch geprüft.
- Der erste Test der Meisterschule erwartete sofort die Energie des voll ausgebauten Zweigs. Der Prüfstand prüft nun den ersten Punkt mit fünf und den vollständigen Ausbau mit 50 Einheiten getrennt.
- Bei der ersten Paketprüfung war die Vergleichsspur älter als die letzte Änderung an den Kampfeingaben. Der Prüfstand wurde neu aus den Spielquellen gebaut und die komplette Duellreihe wiederholt. Die unabhängige Spur hat SHA-256 `7f9ca68ab1aee2f8858a4e788fd1ee802d935f2afcd65271d29d9200599228d5`.

## Testgrenzen

Der Sprachtest verwendet synthetische Signale und virtuelle Geräte. Der Netzwerkaufbau war lokal, einschließlich der simulierten Latenzprofile. Bei 150 ms RTT und Sprachlast lag P95 im ersten Versuch bei 226,21 ms und im Zusatzversuch bei 154,01 ms. Beide Ergebnisse sind in den Messdaten enthalten. Es gab keine externe Internetpartie, keine akustische Abnahme mit echten Headsets und keine Prüfung physischer Controller. Die englischen Texte wurden maschinell übersetzt und teilweise redaktionell überarbeitet. Bei zusammengesetzten Texten können deutsche Fragmente verbleiben.

## Abnahme des Windows-Pakets

Das ZIP enthält 33 einzeln mit dem Ausgabeverzeichnis verglichene Dateien. Getestet wurden die wiederholte Installation in einem separaten Benutzerordner, der Prüfmodus des Installationsdialogs und die Deinstallation mit einer bewusst geänderten Datei und einem eigenen Testdokument. Beide blieben erhalten. Die interaktive Verknüpfung im echten Startmenü wurde dabei ausgelassen.

Im entpackten Verzeichnis liefen die 514 Spielprüfungen, Fensterstart, Pause, Rückkehr und reguläres Beenden mit einem auf die Windows-Systemverzeichnisse beschränkten Suchpfad. Die Netzprüfung einschließlich laufendem Wechsel mit vier und acht Plätzen bestand ebenfalls. Die 240 Antworten des TLS-Tests und die bytegleiche Simulationsspur wurden geprüft.

| Datei | SHA-256 |
| --- | --- |
| `EPostChaos-1.2.0-Windows-x64.zip` | `30062dcde95988264d76a2e44930f1f3cf635df938892f17065389a7a8bf688f` |
| `Spielanleitung.pdf` | `a1e1981f16c42f096b62f9290d9e7b530a841e250cd8f3bbb8761d8ed7872c67` |
| `EPostChaos.exe` | `6b3b44f560ec788e87fcf379c708ebb1d4136741668059274ef85b0def3a442c` |
