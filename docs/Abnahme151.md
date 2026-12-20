# Windows-Abnahme 1.5.1

Stand 20. Dezember 2026. Lokal gebaut mit KR Compiler IDE 4.3.2 für Windows x64. Das geprüfte Archiv EPostChaos-1.5.1-Windows-x64.zip umfasst 58.673.198 Bytes. [SHA-256-Prüfsummen](../Labor/Ergebnisse151/SHA256SUMS.txt) und [Bedienung](Control151.md) liegen im Projekt.

## Was geprüft wurde

| Bereich | Ergebnis |
| --- | --- |
| [Control Center](../Labor/Ergebnisse151/Control.txt) | 161 Prüfungen bestanden. 100 Personen auswählbar, 1.440 simulierte Firmenminuten, 11.011 Planentscheidungen und 1.140 Arbeitsvorgänge im letzten Lauf. Die Anzahl variiert mit dem Zustand der Simulation. |
| [Rundgang und Studio](../Labor/Ergebnisse151/Studio.txt) | 1.637 Prüfungen bestanden. Dazu gehören die Darstellung aller 100 Orte und ältere Profile. Die Personalabteilung und der Betriebsrat wurden zusätzlich anhand gerenderter Bilder kontrolliert. |
| [Kampagne und Sport](../Labor/Ergebnisse151/Kampagne.txt) | 923 Prüfungen mit zwölf Sportdisziplinen und Dialogtexten bestanden. |
| [Spiel](../Labor/Ergebnisse151/Spiel.txt) und [Kern](../Labor/Ergebnisse151/Kern.txt) | 847 integrierte Prüfungen bestanden. Die Kampfaufzeichnung des Produkts und die unabhängig erzeugte Prüfspur sind bytegleich. |
| [Geräte](../Labor/Ergebnisse151/Geraete.txt) und [Audio](../Labor/Ergebnisse151/Audio.txt) | 60 Prüfungen mit virtuellen Eingabegeräten und SDL-Testausgabe bestanden. Die entpackte Windows-Version öffnet beide SDL-Ausgabeströme. Die alten Aufrufe für Windows-Sprachsynthese wurden entfernt. Die vorher in der EXE nachweisbaren Zeichenfolgen für SpVoice, SpObjectTokenCategory und die Tonhöhensteuerung fehlen. |
| [TATARUS](../Labor/Ergebnisse151/Organismen.txt) | 125.000 Schritte in 84,93 Sekunden, 100 eigene Netze, 88 unterschiedliche Pulswerte am Ende. Lob an jede Kopie erreichte nur diese. Nach der Rückkehr stimmten Spannung, Rate und Energie aller 9.600 ausgelesenen Neuronen sowie Gewicht und Nutzung aller vom Inspektor gelieferten Verbindungen exakt mit den Werten davor überein. Speichern, Laden und Rückfall auf eine intakte Generation bestanden. |
| [Modelltests](../Labor/Ergebnisse151/SDK.txt) | NERVUS und sechs soziale Referenzfälle bestanden. |
| [Netzwerk](../Labor/Ergebnisse151/Netz.txt) | Lokale Prozesse mit 240 TLS-Antworten, acht aktiven Plätzen und 24 Zuschauern. Sprachübertragung in Kampf und Pause, drei Stimmen ohne eigenes Echo, Geräuschfilter und vier eigene WAV-Aufnahmen bestanden. |
| [Paket](../Labor/Ergebnisse151/Fenster.txt) | 62 Dateien mit der lokalen Version verglichen, 85 Dateien im beiliegenden TATARUS-Quellarchiv geprüft. Installation, Wiederholung, Erhalt eigener Dateien bei der Deinstallation, Ablehnung einer defekten Musikbank und Start mit reduziertem Suchpfad bestanden. |
| Anleitung | 354 Seiten und 1.157 interne Linkziele geprüft. Bildkontrolle anhand von zwölf Seiten, einschließlich der vier neuen Übungen. |

## Fehler und Nachprüfungen

- Vor dem ersten Speichern konnte ein direkt aufgerufener TATARUS-Dienst die Kopie ohne bestehenden Profilordner nicht anlegen. Der Dienst erstellt den Ordner nun selbst. Lasttest und Paketprüfung liefen anschließend mit der korrigierten Bibliothek erneut vollständig durch. Der Prüfprozess räumt die Arbeitsthreads auch bei vorzeitigem Abbruch auf.
- Der ältere Gerätetest erzeugte eine ungültige Kombination aus der Kennung von Version 2 und elf Statistikfeldern der Version 9. Er prüft jetzt die Ablehnung dieser Mischform sowie die erfolgreiche Migration mit den ursprünglichen neun Feldern.
- Die Namensprobe erwartete für Günther eine falsche feste Position. Sie vergleicht jetzt den ausgewählten Namen bei Eingabe von „guenther“ und „Günther“. Beide Schreibweisen bestanden.
- Eine zweite Meldung wartet auf das Ende der Anzeigezeit der ersten. Eigene lokale Clips lassen sich mit V schalten. Der Test kontrolliert zusätzlich den unveränderten Sprachchat und Musik mit ein- und ausgeblendetem Liedtext.

## Messgrenzen

Der [VSync-Lauf](../Labor/Ergebnisse151/Takt.csv) mit 2.160 Bildern erreichte im Mittel 59,84 Bildausgaben pro Sekunde. Die [aktive Zeit](../Labor/Ergebnisse151/Zeiten.csv) einschließlich der Rückkehr aus Present lag im 99. Perzentil bei 10,76 ms. Sechs Bilder überschritten aktiv 16,67 ms. Der gemessene Abstand zwischen Ausgaben lag im Median bei 16,666 ms und im Maximum bei 65,29 ms. Die Messung lief parallel zu weiteren Prüfungen und vor der Korrektur der Ordnererstellung. Ein garantiertes Zeitlimit pro Bild ist damit nicht belegt.

Die Netzwerk- und Tonprüfungen nutzen lokale Prozesse und Testsignale. Ein Hörtest mit mehreren physischen Headsets an getrennten PCs, ein Vierstundenlauf und eine Veröffentlichung auf GitHub gehörten nicht zu dieser Abnahme.
