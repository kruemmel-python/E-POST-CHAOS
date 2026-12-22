# Netzabnahme für E-POST CHAOS 1.3.0

**Stand 19. Dezember 2026 · Protokoll 11 · lokale Entwicklungsprüfung**

Die Prüfung verwendete getrennte Prozesse auf einem Entwicklungs-PC. Die Windows- und Linux-Serverkerne wurden nach der Balancekorrektur für Rita und Torsten aus demselben Quellstand neu gebaut. Die Tests unter Linux liefen in Ubuntu unter WSL.

## Ergebnisse

| Bereich | Beobachtung |
| --- | --- |
| Dedizierte Server | Windows x64 und Linux x64 bestanden jeweils 746 Netzbildprüfungen in 64 Modi und 56 Arenen. Beide verarbeiteten sieben Großkampfvarianten sowie 8 aktive TLS-Verbindungen und 16 Zuschauer gleichzeitig. Weitere Verbindungen über dem Limit wurden abgewiesen. |
| Räume und Saison | Raumverzeichnis, Passwort, Bereitschaft, Wiederaufnahme mit neuem Ticket, KI-Ersatz, Nachrücken, Turnierpläne mit 4, 8, 16, 32 und 64 Plätzen, Saisonwechsel, Ablehnung veränderter Wertungsdaten sowie laufende IP-Sperren und Stummschaltungen bestanden. Die Turnierprüfung kontrollierte den Turnierplan. |
| Windows-Spielclient | Der Testclient spielte gegen den aktualisierten Windows-Server im klassischen Raum und im Acht-Spieler-Teamkampf. Beide verwendeten die letzte Arena und die letzte spielbare Rolle. |
| Hostwechsel im Spiel | In einer Vierer- und einer Achterrunde trat ein weiterer Spieler bei laufendem Kampf bei. Nach dem erzwungenen TCP-Abbruch übernahm ein zuvor bestätigter Ersatzhost. In der Achterrunde bestätigten alle 16 Zuschauer vor und nach dem Wechsel ihre Plätze. Die KI übernahm die Figur des ausgefallenen Hosts. |
| Netzbilder | 15.759 klassische Bilder deckten 64 Modi, 64 Figuren, 56 Arenen und 15 KI-Stufen ab. Das größte war 1.909 Byte lang. Alle 250 Ereignis-IDs wurden separat geprüft. 47.469 weitere Bilder erfassten alle 392 Kombinationen aus sieben Großkampfregeln und 56 Arenen bis zum Ergebnis. |
| Archiv | 19 EPC8-, 29 EPC9- und 44 EPC10-Bilder aus früheren Spielständen ließen sich lokal in EPC11 überführen und erneut lesen. Der Netzwerkleser lehnte die alten Formate ab. Gekürzte Bilder wurden verworfen. |
| Sprache | Prüfsignale deckten Kalibrierung, Rausch- und Echoreduktion, automatische Lautstärke, vier Stimmfilter, Stereo-Laufzeit und Richtung ab. Auch die vier lokalen Signale, WAV-Durchsagen, Untertitel-Stummschaltung und der getrennte Zuschauerkanal bestanden. Windows-Diktat erkannte einen deutschsprachigen Testsatz aus 200 synthetisch erzeugten Audioframes. |
| Verzögerung und Relay | Der Entwicklungsclient erhielt bei 0, 40, 80 und 150 ms nomineller Rundlaufzeit sowie bei 80 ms mit Jitter jeweils 240 vollständige TLS-Antworten. Die separate Relay-Prüfung übertrug Daten auf 23 parallelen Gastverbindungen. Ein zusätzlicher Durchlauf verwendete echte Spielprozesse. |

Bei der Netzbildprüfung wurden zwei Lesefehler gefunden. In Arena 42 darf das oberste Podest beim Einziehen vorübergehend Breite null haben. Bei Luftkombos können Figuren oberhalb des bisherigen Höhenbereichs fliegen. Nach den Korrekturen bestand die gesamte Netzbildprüfung.

## Nachprüfen

Die wichtigsten wiederholbaren Prüfungen stehen im Projekt. Sie benötigen Python ab 3.11, OpenSSL, den jeweiligen nativen Serverkern und für die Spieletests die Windows-Version mit ihren Bibliotheken. Auf Windows muss der lokale Spielport für die Tests frei sein. Die Tests nacheinander starten.

```powershell
pwsh -NoProfile -File ./Netztest.ps1
python -B Online/Servertest.py
python -B Online/Servertest.py --spiel ./EPostChaos.exe
python -B Online/Relaytest.py
python -B Online/Relaytest.py --spiel ./EPostChaos.exe
```

Unter Linux prüft `python3 -B Online/Servertest.py` den Linux-Kern. Bedienung und Serveroptionen stehen in der [Mehrspieler-Anleitung](Mehrspieler.md).

## Grenzen

Die Tests mit Spielprozessen liefen auf Loopback. Die künstlichen Latenzen sind keine Messung realer Internetwege. Die Sprachprüfung nutzte Prüfsignale und synthetische Sprache. Verschiedene Headsets, Akustik im Raum und die Erkennung spontan gesprochener Sätze wurden nicht praktisch geprüft. Es gab keinen öffentlichen Dienst und keinen Vierstundentest.

Die Messungen mit dem Entwicklungsclient, die Archivprüfung und die Netzbildmatrix entstanden vor der abschließenden Balancekorrektur. Danach wurden beide Serverprüfungen sowie die beiden Windows-Clientverbindungen mit den neu gebauten Serverkernen wiederholt. Die Abnahme des portablen Endpakets ist ein eigener Prüfschritt.
