# E-POST CHAOS 1.1.0 · Lokale Abnahme am 19. Dezember 2026

Die Windows-x64-Fassung entstand mit der KR Compiler IDE 4.3.2, C++20, Rust und SDL3. Der Spielbuild und die UI-Prüfungen liefen unter Windows. Der zweite native Serverkern lief unter Ubuntu 24.04.1 in WSL. Die Abnahme enthält keinen Vierstundentest.

## Geprüfte Dateien

| Datei | SHA-256 |
| --- | --- |
| [EPostChaos-1.1.0-Windows-x64.zip](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v1.1.0/EPostChaos-1.1.0-Windows-x64.zip) | `3334f06f896af2b0da58029cd9038c579b064503db675edaa16aefe51b7bb3ae` |
| EPostChaos.exe · AMD64 | `369ad9c3c4b97a7c45d9bd29963dc77bb78c7310db17f5acb609eaf1884b2c4f` |
| [Spielanleitung.pdf](../Spielanleitung.pdf) · 73 Seiten | `ba0c11d5bf8e1d4fb8d5d19823e3802f3bebbd806fb86e5af03f536782b49c50` |

Das ZIP enthält 28 Dateien und hat 18.820.423 Bytes. Nach dem Entpacken wurden die enthaltenen Dateien mit der Build-Ausgabe abgeglichen. Der optionale Installer lief in einem getrennten Zielverzeichnis ohne Verknüpfung. Die portable EXE lief mit einem auf Windows-Systemordner beschränkten Suchpfad. SDL-Audio und Windows-Sprachausgabe meldeten sich im Fenstertest betriebsbereit. Die Ablaufspur der EXE war bytegleich mit der des separat gebauten Simulationsprüfstands.

## Spiel und Speicherung

| Bereich | Geprüfter Umfang und Ergebnis |
| --- | --- |
| KR-Build | 422 erfolgreiche Prüfungen. Nach dem Entpacken erneut 422, dazu Fensterstart, Pause, Rückkehr und reguläres Ende. |
| Spielwelt | 29 Arenen × 75 Ereignisse, 1.166.400 Simulationsaufrufe, keine Fehler bei Auswahl, Positionen, Stress und Projektilgrenzen. |
| Duellmatrix | 528 Paare × 29 Bühnen × beide Platzfolgen. 30.624 Duelle, zehn wechselnde KI-Stufen, kein Zeitlimit überschritten. Der zweite Lauf ergab eine bytegleiche CSV. |
| Spielmodi | 128 Spiele der bisherigen Reihe und 51 weitere Spiele mit 490 Prüfkriterien. Zusätzlich 290 Partien für zehn neue Modi auf allen Bühnen. Zwei UI-Reihen mit 321 und 221 erfolgreichen Prüfungen. |
| Kampagne II | Alle 15 Kapitel und sechs Geheimarchive mit zwei und vier KI-Plätzen. Die gemischte Gruppe erreichte ebenfalls das versteckte Ende. |
| Figuren | 706 Figurenprüfungen, 721 Technikprüfungen und 921 Editorprüfungen. 429 verschiedene Darstellungen, vollständige KI-Liga mit 528 Begegnungen. |
| Zentrale | 133 erfolgreiche Prüfungen mit altem Profil aus 0.9.0, Bühnen, Netzwerkbildern, Studio und 25 Jukebox-Titeln. |
| Firma | 125 Prüfungen einschließlich Ausweis und Stempelpass aus 1.0.0, Karten, echtem Kampfdurchlauf, Trefferkarte, Simulator, Profilwechsel, Export, Wiederherstellung, beschädigten Daten und Mods. |
| Filmarchiv | 19 alte Szenen aus Version 1.0.0 lokal eingelesen und in das neue Format übertragen. Abgeschnittene Daten und alte Netzwerkpakete wurden abgewiesen. |

Die separaten [Figurenreihen](Figuren110.md) umfassten 94.560 Duelle. Rita gewann 2.392 von 4.800 direkten Begegnungen, Torsten 2.395, 13 endeten unentschieden. Die Verteilung unterscheidet sich nach Stufe. Auf Profi gewann Rita 217 von 480 Partien, auf Praktikant 300 von 480. Das Gesamtergebnis belegt keine gleichmäßige Balance jeder einzelnen Kombination.

Bei der Integration fielen unter anderem ein doppelt eingelesener Mod-Ordner, eine zurückgesetzte Trefferstatistik, zu kurze Griffe und Spezialladungen sowie eine Falle mit irrtümlich übernommener Finalstärke auf. Nach den Korrekturen liefen die zugehörigen Prüfungen erneut. Im Statistiktest entsprachen 22 Treffer auf der Karte den 22 Kontakten im Kampf.

## Messungen mit VSync

Jeder Lauf enthält 780 Bilder ohne Sprachlast, 780 mit synthetischer Sprachlast und 600 Replay-Bilder. Die aktive Zeit umfasst Eingabe, Simulation, Zeichnen und die Wartezeit in SDL_RenderPresent. Die vor dem Einlesen der Eingabe geplante Wartephase fließt zusätzlich in den Ausgabeabstand ein.

| Messwert | Entwicklungslauf | Schlussstand A | Schlussstand B |
| --- | ---: | ---: | ---: |
| Aktive Zeit, Median in ms | 8,978 | 8,980 | 8,991 |
| Aktive Zeit, 99. Perzentil in ms | 12,805 | 10,646 | 9,673 |
| Aktive Zeit, Maximum in ms | 29,656 | 60,164 | 40,400 |
| Aktive Zeit über 16,67 ms | 3 | 3 | 5 |
| Ausgabeabstand, Median in ms | 16,666 | 16,667 | 16,668 |
| Ausgabeabstand, 99. Perzentil in ms | 19,126 | 18,031 | 17,342 |
| Present-Rückgaben pro Sekunde | 59,94 | 59,82 | 59,84 |

Die aktive Zeit blieb am 99. Perzentil in allen drei Läufen unter 16,67 ms. Einzelne Bilder überschritten die Schwelle. Der Prüfstand misst die Rückkehr aus dem Präsentationsaufruf. Eine garantierte Bildzeit oder die Latenz am physischen Bildschirm lässt sich daraus nicht ableiten.

## Netzwerk und Stimme

Die fünf lokalen Verzögerungsprofile nutzten je 120 Antworten ohne und 120 mit synthetischer Sprachlast. Das isolierte Testprogramm verwendete TCP 49289, die portable Fassung den regulären Port 47931.

| Vorgabe | P95 ohne Sprachlast in ms | P95 mit Sprachlast in ms |
| --- | ---: | ---: |
| 0 ms | 3,01 | 3,56 |
| 40 ms | 44,88 | 44,14 |
| 80 ms | 91,40 | 85,23 |
| 150 ms | 157,59 | 154,35 |
| 80 ms mit Schwankungen | 105,84 | 110,54 |

Alle 1.200 TLS-Antworten kamen an. Die größte gemessene Warteschlange umfasste 423 Byte. Es wurde kein verlorener Sprachblock gezählt. Das Relay lieferte zusätzlich 240 Antworten. Die nativen Serverkerne bestanden je 341 Netzbildprüfungen für 29 Modi und 29 Arenen. Geprüft wurden auch Raumbeitritt, Gruppensprache, Zuschauerchat, Verbindungsabbruch, KI-Ersatz, neues Wiederaufnahmeticket und Hostwechsel.

Der Ersatzhost öffnet eine neue geschützte Lobby. Die Gruppe startet die unterbrochene Partie dort neu. Die Sprachtests verwendeten virtuelle Geräte und Testsignale. Reale Headsets, Raumakustik, Internetstrecken und öffentliche Server wurden nicht praktisch geprüft. Der freiwillige Versionsvergleich wurde mit neun lokalen Antworten geprüft. Die englischen Texte wurden maschinell übersetzt und teilweise redaktionell überarbeitet. Bei zusammengesetzten Texten können deutsche Fragmente verbleiben.

## Wiederholung

[Prüfstand](../Labor/README.md) · [Windows-Build](Entwicklung.md) · [Spielmodi](Modi110.md) · [Figuren und Balance](Figuren110.md) · [Server und Sprache](Mehrspieler.md)
