# E-POST CHAOS 1.5.0 · Lokale Abnahme für Windows x64

Das lokale Paket EPostChaos-1.5.0-Windows-x64.zip enthält 61 Dateien und hat 59.138.631 Bytes. Die [SHA-256-Prüfsummen](../Labor/Ergebnisse150/SHA256SUMS.txt) beziehen sich auf das geprüfte Archiv, den Spielclient, TATARUS, die Anleitung und beide Server. Der Auftrag umfasste keinen Vierstundentest und keine Veröffentlichung.

## Build und Wiederholung

KR Compiler IDE 4.3.2 erzeugte die Windows-x64-EXE aus dem KR-Projekt mit C++20 und Rust. Die Prüfungen liefen als einzelne Jobs mit getrennten Testprofilen. [Abnahme150.ps1](../Labor/Abnahme150.ps1) bündelt die wiederholbaren Kernprüfungen. [Einzelne Sonderprüfungen](../Labor/README.md) benötigen zusätzliche Testdaten oder eine Windows-Stimme.

| Prüfung | Ergebnis |
| --- | --- |
| [Spielclient](../Labor/Ergebnisse150/Spiel.txt) | 847 bestandene Prüfungen. Die Simulation der entpackten EXE und der unabhängige [Laborlauf](../Labor/Ergebnisse150/Matrix.txt) lieferten dieselbe Ablaufdatei. |
| [Paket](../Labor/Ergebnisse150/Fenster.txt) | Alle 61 Dateien byteweise verglichen. Installation, erneute Installation, Schutz fremder und veränderter Dateien bei Deinstallation, Ablehnung einer defekten Musikbank und Start mit reduziertem Suchpfad bestanden. libiconv-2.dll liegt neben der EXE. |
| [Betrieb](../Labor/Ergebnisse150/Betrieb.txt) | 404 Prüfungen einschließlich alter Spielstände und der höchsten Figuren- und Bühnenkennung bestanden. Für die neuen Rollen musste die Testvorbereitung die Karten 800 bis 879 ergänzen. |
| [Stadt, Menü und Studio](../Labor/Ergebnisse150/Studio.txt) | 1.637 Prüfungen bestanden. Eine laufende Route unterbrach anfangs den Direktbesuch von Ort 64. Direktbesuche beenden nun die alte Navigation. Der Wiederholungslauf prüfte jeden der 100 Orte und beim Mod-Import auch Kostüm 39, Waffe 100, Kulisse 93 und Ereignis 599. |
| [Modi und Bühnen](../Labor/Ergebnisse150/modi150Matrix.txt) | 10.000 Paarungen und 23.821.515 Simulationsschritte ohne Fehler. 397 Mal bestimmt die Regel eine andere Arena als die vorausgewählte. |
| [Ereignisse](../Labor/Ergebnisse150/spielwelt100.txt) | 60.000 Kombinationen aus Arena und Ereignis bis zum ersten Ereignisfenster, 32.187.488 Aufrufe. Zusätzlich 394 [direkte Effektprüfungen](../Labor/Ergebnisse150/modi150Effekte.txt). Die 200 hinzugekommenen Einträge bestehen aus 40 Effekten mit je fünf Varianten. |
| [Kampagnen](../Labor/Ergebnisse150/modi150.txt) | 1.738 Kriterien bestanden, sechs Bücher mit insgesamt 181 Kapiteln jeweils mit zwei und vier Computerfiguren abgeschlossen. Acht Endvarianten an der Speicherlogik geprüft. Die Zweitlinie kopiert den Fortschritt von Buch VI. |
| [Sport](../Labor/Ergebnisse150/modi150Aktionen.txt) | Nach Korrektur des Basketball-Sprungwurfs erzielten alle 24 Basketballspiele Punkte. 764 Aktionskriterien, 312 CPU-Runden in zwölf Disziplinen und Zehnkampf sowie 923 [Oberflächenprüfungen](../Labor/Ergebnisse150/modi150UI.txt) bestanden. |
| [Ton](../Labor/Ergebnisse150/Messreihe.csv) | 55 Aufnahmen aus 21 Instrumentgruppen geprüft, 150 Arrangements gerendert. FFmpeg-Import mit je einer lokal erzeugten WAV-, MP3- und OGG-Probe ausgeführt. Die Jukebox bietet lokale Musikplätze. Für eigene Musik ist FFmpeg im Suchpfad erforderlich. |
| Handbuch | 350 Seiten mit 1.145 geprüften internen Sprungzielen. Sichtprüfung ausgewählter Seiten nach dem Rendern. Die Stadtseiten verwenden Spielansichten und geben jeweils die Anschlussroute an. |

## TATARUS

Die [Referenztests](../Labor/Ergebnisse150/SDK.txt) decken das Nervensystem und sechs soziale Fälle ab. Die [Prüfung der Paket-DLL](../Labor/Ergebnisse150/Organismen.txt) führte 125.000 Schritte in 84,3451 Sekunden aus. Die Messung lief teilweise gleichzeitig mit weiteren Jobs. Der Test umfasst 100 individuelle Netze, die Wiederaufnahme aller Personen und die Rückfalllogik bei beschädigten Speicherständen. Alle 85 Dateien im mitgelieferten Quellarchiv entsprachen dem lokalen Ordner.

Die [Übernahme](../Labor/Ergebnisse150/Zeitlinien.txt) setzte 80 bestehende Personen aus einem kopierten 1.4-Testprofil fort und initialisierte 20 weitere. Alle 100 konnten erneut geladen werden. Die [Sicherungsprobe](../Labor/Ergebnisse150/Archiv.txt) prüfte zwei Generationen mit jeweils 100 Archiven, Biografie und Sportakte einschließlich fehlender Dateien, konkurrierendem Zugriff und einem Schreibfehler.

Der [Kaffeeversuch](../Labor/Ergebnisse150/Ablauf.csv) verwendet zwei unabhängige neue Populationen. Bei zweimaligem Aufruf mit Startwert 17 und Klaus stimmten die Reihen überein. Je Schicht wird ein Modellschritt pro Person berechnet. Die sozialen und physiologischen Messwerte stammen aus TATARUS. Der zusätzliche Kaffee und seine Auswirkungen auf die Schichtleistung sind [Spielregeln](Leben150.md). Es handelt sich um synthetische Organismen.

## Kampf und Balance

Die Figurentests [110](../Labor/Ergebnisse150/Figuren110.txt), [120](../Labor/Ergebnisse150/Figuren120.txt), [130](../Labor/Ergebnisse150/Figuren130.txt) und [150 einschließlich 140](../Labor/Ergebnisse150/Figuren150.txt) bestanden mit 5.218, 5.161, 7.951 und 2.168 Prüfungen. Hinzu kommen 3.048 [weitere Prüfungen](../Labor/Ergebnisse150/Figurenprobe.txt) und 5.414 [Atelierprüfungen](../Labor/Ergebnisse150/Atelier.txt) mit 4.000 unterschiedlichen Darstellungen.

Der Pilot mit 207.600 Duellen lief vor den letzten Reichweitenkorrekturen. Zwei Fernfinales trafen im ersten Distanztest zu weit, zwei weitere im gespiegelten Aufbau. Nach der Korrektur bestand die Matrix. Die vier betroffenen Rollen wurden in 15.600 [gezielten Duellen](../Labor/Ergebnisse150/Reichweite.csv) nachgeprüft. Die Sieganteile reichen dabei von 38,28 bis 60,38 Prozent. Eine vollständige Ausgewogenheit ist offen.

Im separaten [Rita-Vergleich](../Labor/Ergebnisse150/Rita.csv) mit 28.800 Duellen gewann Rita 14.378 Mal, Torsten 14.285 Mal, 137 Duelle endeten unentschieden. Die gepaarte Gesamtauswertung ergibt p = 0,785. Nach Holm-Korrektur blieben zwei stufenspezifische Unterschiede. Auf Azubi gewann Torsten mit 807 zu 632, auf Praktikant Rita mit 851 zu 588.

## Netz und Audio

Die [Paketprobe](../Labor/Ergebnisse150/Paketnetz.txt) umfasst Hostwechsel, Wiedereintritt, Sprachübertragung, acht aktive Plätze und 24 Zuschauer auf dem lokalen Rechner. Beim ersten Anlauf belegte die parallel gestartete Verzögerungsprobe den TCP-Port 47931. Der vollständige Paketlauf nach Freigabe des Ports bestand. [Relay](../Labor/Ergebnisse150/Relay.txt) und [fünf Verzögerungsläufe](../Labor/Ergebnisse150/Antworten.txt) lieferten je 240 vollständige TLS-Antworten. Die nominellen Rundlaufzeiten betrugen 0, 40, 80 und 150 ms sowie 80 ms mit Schwankungen.

Das [Netzlabor](../Labor/Ergebnisse150/Netz.txt) bestätigte 116.006 Netzwerkbilder und 204 bitgleiche Rückrechnungen. Rollback gilt für alle acht Großkampfvarianten sowie Klassik, Zeit und Teams. Weitere Vierermodi nutzen den Eingabepuffer. Der [Server](../Labor/Ergebnisse150/Server.txt) wurde nativ für Windows und Linux geprüft. Beim Linux-Bau kopierte ein Zwischenschritt vorübergehend einen älteren Quellstand ins Arbeitsverzeichnis. Nach Dateivergleich, Prüfung der zwischenzeitlichen Änderungen und dem isolierten Neubau der Server war kein Änderungsverlust erkennbar.

Die [Sprachprüfung](Netzabnahme150.md) verwendete synthetische Sprache über die lokale Windows-Erkennung. Internetverbindungen, physische Headsets, unabhängige Endgeräte und der Einsatz in lauter Umgebung wurden nicht geprüft. Die englischen Ergänzungen wurden maschinell übersetzt und nur teilweise redaktionell geprüft.

## Bildzeiten mit VSync

Jeder Lauf enthält 2.160 Bilder einschließlich Sprachlast und Replay. Die Zeiten messen die Rückkehr der Ausgabe im Programm. Einzelne Intervalle überschritten 16,67 ms. Eine durchgängige Obergrenze von 16,67 ms ist nicht nachgewiesen.

| Lauf | Ausgaben pro Sekunde | Aktive Zeit p99 | Intervall p99 | Längstes Intervall |
| --- | ---: | ---: | ---: | ---: |
| [1](../Labor/Ergebnisse150/Messung1.txt) | 59,9035 | 10,46 ms | 17,34 ms | 57,67 ms |
| [2](../Labor/Ergebnisse150/Messung2.txt) | 59,9604 | 10,88 ms | 17,85 ms | 42,47 ms |
| [3](../Labor/Ergebnisse150/Messung3.txt) | 59,9344 | 12,51 ms | 19,73 ms | 35,72 ms |
