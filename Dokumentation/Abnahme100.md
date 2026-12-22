# E-POST CHAOS 1.0.0 · Lokale Abnahme

**19. Dezember 2026 · Windows x64 · KR Compiler IDE 4.3.2**

Das geprüfte Paket heißt `EPostChaos-1.0.0-Windows-x64.zip` und enthält 17 Dateien. Der SHA-256-Wert des ZIP lautet `f3a4f50b0415c975a581545065798f076abf469f1c8d85af5e650a9e63a34321`. Die EXE hat den Maschinentyp AMD64 und den SHA-256-Wert `3b905aab533469ba63b870e9d594f082f7d5cdac68dd4c2d37d571411f929291`.

Entpacke das Archiv vollständig. Starte `EPostChaos.exe` und wähle **Schnellspiel → Enter** für die erste Runde. Alternativ kopiert das enthaltene Skript `Installieren.ps1` die Dateien unter das lokale Benutzerprofil und legt eine Verknüpfung an. Für den Test wurde das Installationsziel umgeleitet und die Verknüpfung ausgelassen. Es wurde kein bestehendes Benutzerprofil für die Tests verwendet.

## Prüfungen

| Bereich | Ergebnis |
| --- | --- |
| KR-Build | Windows-Build und strenge C++20-Prüfung mit `-Wall -Wextra -Werror` bestanden |
| Produkt und Paket | 354 erfolgreiche Prüfungen im Build und dieselben 354 nochmals aus dem entpackten ZIP. Start mit reduziertem Suchpfad, Hauptmenü, Kampf, Pause, Rückkehr und Beenden erfolgreich. SDL und SAPI initialisiert. Alle 17 Dateien bytegleich. |
| Spielkern | Unabhängig erzeugte Spuren von Labor und entpacktem Spiel übereinstimmend |
| Kampagne und Modi | 118 vollständige Spiele und 195 UI-Prüfungen. Alle 19 Modi per F6, zehn Kapitel, Ralf-Epilog, 30 Wellen und Turniere mit 4, 8, 16 und 32 Teilnehmenden. |
| Figuren | 331 Kampfprüfungen, 205 Schichtprüfungen und 421 Editorprüfungen. Alle 168 Darstellungen der 21 Rollen mit jeweils acht Varianten waren im Pixelvergleich verschieden. |
| Spielwelt | Alle 570 Kombinationen aus 19 Arenen und 30 Ereignissen. 305.612 Simulationsaufrufe. Geprüft wurden unter anderem Auswahl, Positionen, Stress und Projektilgrenzen. |
| Rollen und Schauplätze | 7.980 Duelle aus 210 Paaren, beiden Platzfolgen und 19 Arenen. 7.980 Wiederholungen mit byteidentischen Ergebnisdateien einschließlich der Zustandsprüfwerte. Kein Zeitlimit erreicht. |
| Profile und Studio | 82 Prüfungen einschließlich Bildspeicherung. Import einer vom 0.9.0-Testprogramm erzeugten Datei, Sicherung, Profiltrennung, Arenaimport, beschädigte Daten, 900 Replay-Bilder, Ultrabreit in 2560 × 1080 und Audioausgabe in den virtuellen Stream für alle zehn Titel. |
| Video | Acht Sekunden AVI ohne Ton. FFprobe erkannte 240 Bilder mit 640 × 360 Pixeln. FFmpeg dekodierte den vollständigen Stream fehlerfrei. |
| Handbuch | 51 Seiten, interne Navigation, neue Abbildungen aus dem Spiel. Die Erstellung meldete keine Textüberläufe. |

Bei der Integration mussten unter anderem der Mausklick auf Ralfs verschobenes Porträt, die Vorwarnung von TATARUS, die Figur nach einem Sturz im Schichtroulette und die Testinitialisierung der LAN-Anzeige korrigiert werden. Die zugehörigen Prüfungen wurden wiederholt.

## Balance

In einer getrennten [Balanceprüfung](Figuren100.md) endeten 47.400 Duelle innerhalb des Zeitlimits. In den 17.640 Duellen mit dem gesamten Kader lagen die Sieganteile je Rolle zwischen 42,02 und 56,31 Prozent. Ralf gewann genau 50 Prozent. Dieser Lauf nutzte die sechs klassischen Arenen. Die später ergänzte Reichweitenskalierung ist auf die Sandbox begrenzt.

Im Direktvergleich über sieben Stufen gewann Rita 1.772 von 3.360 Partien, Torsten 1.585. Drei endeten unentschieden. Die kleineren Vergleiche auf der Stufe Profi ergaben 114 und 116 Siege für Rita aus jeweils 240 Duellen. Aus den Messungen lässt sich keine Gleichheit auf jeder Stufe oder für menschliche Spieler ableiten.

## Bildausgabe bei 60 Hz

Zwei Läufe mit jeweils 2.160 Bildern, vier Figuren, Sprachlast und Replay. VSync blieb bis zum letzten Bild aktiv. Die aktive Zeit beginnt nach der geplanten Wartephase und enthält Eingabe, Simulation, Darstellung und die Wartezeit in SDL_RenderPresent. Der Abstand zweier Rückgaben umfasst auch die geplante Wartephase.

| Messung | Lauf 1 | Lauf 2 |
| --- | ---: | ---: |
| Aktive Zeit, Median | 9,00 ms | 8,99 ms |
| Aktive Zeit, 99. Perzentil | 9,64 ms | 9,37 ms |
| Aktive Zeit, Maximum | 19,22 ms | 10,82 ms |
| Aktive Zeit über 16,67 ms | 1 | 0 |
| Ausgabeabstand, Median | 16,66 ms | 16,66 ms |
| Ausgabeabstand, 99. Perzentil | 17,28 ms | 17,02 ms |
| Ausgabeabstand, Maximum | 26,89 ms | 18,51 ms |
| Rückgaben pro Sekunde | 60,003 | 60,015 |

Das 99. Perzentil der aktiven Zeit liegt in beiden Läufen unter 16,67 ms. Eine durchgängige Obergrenze von 16,67 ms für jedes einzelne Bild ist nicht belegt.

## Netzwerk

Getrennte Windows-Prozesse auf demselben PC prüften die lokale Verbindung, drei Gäste, Sprachausgabe ohne eigenes Echo, zwei Zuschauer, alle 19 Modi, LAN-Anzeige per UDP, Abstimmung, Sperren, KI-Ersatz und Wiederverbindung auf demselben Platz. Über das separat gestartete private Relay kamen 240 vollständige TLS-Antworten an.

Die folgenden fünf lokalen Versuche umfassten jeweils 120 Antworten ohne und 120 mit synthetischer Sprachlast. Die Tabelle zeigt die Zeit vom Senden der Eingabe bis zum Empfang des zugehörigen Zustands. In den Protokollen wurde kein verlorener Audioblock gezählt.

| Zusätzliche Laufzeit insgesamt | Median ohne Sprache | Median mit Sprache | 95. Perzentil mit Sprache |
| --- | ---: | ---: | ---: |
| 0 ms | 1,54 ms | 1,43 ms | 2,93 ms |
| 40 ms | 42,96 ms | 48,23 ms | 53,78 ms |
| 80 ms | 82,90 ms | 92,54 ms | 101,49 ms |
| 150 ms | 152,98 ms | 153,41 ms | 166,14 ms |
| 80 ms mit Schwankungen | 95,02 ms | 100,07 ms | 114,88 ms |

## Grenzen und Wiederholung

Die Prüfungen liefen mit isolierten Verzeichnissen und mehreren getrennten Testaufrufen. [Labor/Abnahme100.ps1](../Labor/Abnahme100.ps1) bündelt die wichtigsten Schritte für künftige Wiederholungen. Die beiden historischen 13.200er-Reihen und der externe Videodecoder sind zusätzliche Einzelprüfungen. Der gebündelte Aufruf wurde nicht noch einmal als Ganzes durchlaufen.

Ein Vierstundentest war ausgeschlossen. Nicht geprüft wurden physische Headsets und Controller, Spielgefühl mit menschlichen Gruppen, getrennte PCs, öffentliches Internet und echte 75-, 120- oder 144-Hz-Monitore. Die Update-Schaltfläche öffnet die GitHub-Releases im Browser. Das private Relay benötigt einen eigenen Server. Es wurde kein öffentlicher Dienst bereitgestellt.
