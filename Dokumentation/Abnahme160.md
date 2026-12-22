# E-POST CHAOS 1.6.0 · Lokaler Prüfbericht

Die Windows-x64-Fassung entstand mit der KR Compiler IDE 4.3.2, C++20 und Rust. Das portable Archiv enthält die Windows- und Linux-Serverkerne, die Musikbank und die Anleitung. Das entpackte Archiv wurde mit einem eigenen Testprofil geprüft.

## Aktualisierung des Releases mit Kampftutorial

- Das entpackte Windows-Archiv enthält 69 Dateien. Der integrierte Spieltest lief mit einem separaten Profil erfolgreich durch und meldete 874 bestandene Prüfungen.
- Das bereinigte Entwicklerprojekt enthält 279 Dateien. Der Build mit der KR Compiler IDE, die strikte C++20-Prüfung und alle 874 integrierten Prüfungen bestanden. Der Inhalt der ZIP wurde dateiweise mit dem getesteten Projekt verglichen.
- Die neuen Tests prüfen die Gerätewahl, das Speichern und Verwerfen von Belegungen, den Eingabetest, die elf Übungen mit simulierten Eingaben und den Start des Abschlusskampfs. Ein physischer Controller wurde für diese Aktualisierung nicht geprüft.
- Das Handbuch umfasst 657 Seiten mit 4.478 geprüften internen Links. Die Seiten 643 bis 657 zeigen die Gerätewahl, den Eingabetest und die zwölf Stationen. Die ursprünglichen Seitenzahlen bleiben erhalten.

## Ergebnisse der ursprünglichen Abnahme

| Prüfung | Beobachtung |
| --- | --- |
| Bauen.ps1 mit Test | 847 OK-Meldungen. Exe und strikte C++20-Prüfung mit Warnungen als Fehler erfolgreich. |
| Labor/Konzern160.ps1 mit Python | 1.927 erfolgreiche Prüfungen, kein Fehler. Je ein Spielbild für alle 20 Bereiche, die Karte und die zehn Minispiele. |
| Zeitverlauf | 730 simulierte Tage in Einzelschritten, je 1.440 Firmenminuten. Bereichsgrenzen, regelmäßige Speicherproben und Urlaubsentscheid geprüft. Keine Echtzeitmessung. |
| Spielstand | Erstkopie eines erzeugten Profils im bisherigen Format, Schreiben, Neuladen, Archivierung, Erkennen einer beschädigten Erweiterung und Rücknahme von Teständerungen. |
| Vorstand | Drei lokale HTTP-Rollen über den Browserdienst lösten Kreditaufnahme, Fahrzeugkauf und Zulage im Spielkern aus. Ungültige Rollen, veraltete Daten und konkurrierende Eingaben wurden separat geprüft. |
| Wirtschaft | Eigenständige Tests mit acht Strategien über jeweils drei virtuelle Jahre bei vorgegebenen Organismuswerten. |
| Personal | Eigenständige Simulation über 1.095 Tage, 260 Kombinationen und 200 CPU-Runden. Die zehn Bürospiele liefen auch in der integrierten Prüfung. |
| Regression | Moral, Sportmanager, Control Center, Studio, UI, Schicht und Kampfmatrix mit Exitcode 0. Darunter 170 Prüfungen des Control Centers, 1.637 Studioprüfungen und 967 UI-Prüfungen. |
| Server | Beide neu gebauten Serverkerne lokal unter Windows und Ubuntu in WSL geprüft. TLS, acht Spieler und 24 Zuschauer, Wiederverbindung, Rücknahme verspäteter Eingaben und 32 Campuspositionen. |
| Portabel | 69 Dateien nach dem Entpacken bytegleich. Defekte Musikbank abgelehnt. Installation, Aktualisierung, Deinstallation mit Erhalt geänderter Daten, Spielfenster, SDL-Audio, 100 aktive Organismen und Netzwerk erfolgreich. 240 TLS-Antworten. Die Produktspur stimmt bytegenau mit der Referenz aus dem separat kompilierten Kampfkern überein. |
| Handbuch | 642 Seiten und 4.399 interne Verweise. 100 Personalakten, 300 Registereinträge und die Verlinkung der neuen Kapitel geprüft. |

Die Prüfungen liefen während der Entwicklung in mehreren Schritten. Auf dem fertigen Paket wurden die eingebauten Tests, die Fenster- und Netztests sowie der Spurenvergleich wiederholt. Die zweijährige Firmenprobe steuert den Simulationskern direkt mit einem Testprofil. Sie ersetzt keinen zweijährigen Betrieb des TATARUS-Dienstes. Der Fenstertest prüft dessen Start und die Aktivität aller 100 Organismen.

## Nachprüfung der Campus-Autonomie

Der Prüfstand bildet den Rückstand von 20 gebuchten Kräften bei 26 erforderlichen Stellen mit verschlissenen Gebäuden nach. Alle sieben Strategien erhöhten die Schicht um sechs Kräfte, besetzten die Gebäude und reparierten sie bei freigegebener Wartung. Der manuelle Modus blieb unverändert. Geprüft wurden auch Urlaub, feste Abteilungswahl, Bewegung zum Arbeitsplatz, Budgetgrenzen, aus- und eingeschaltete Wartung, Vollausbau mit 48 Kräften und der Erhalt einer größeren Schicht.

Die erste Prüfung des Mitternachtswechsels hatte nur den Preis der Einstellung angesetzt. Die aktive Kaffeeautomatik kaufte zudem 93 Portionen zu je 3 €. Der Nachtest prüft 350 € für die Stelle, 279 € für die Auffüllung und einen vollen Vorrat. Alle Prüfungen bestanden.

Eine separate Probe mit Labor/CampusProfil160.cpp lud eine Kopie eines vorhandenen 1.6.0-Profils. Bei unveränderter Gewinnstrategie stieg die Besetzung innerhalb von 30 Firmenminuten von 20 auf 26 bei 26 benötigten Stellen. Der Verschleiß der Produktion sank von 100 auf 0 Prozent. Die Betriebskosten stiegen von 0 auf 398 € pro halber Stunde. Diese Werte wurden nach erneutem Laden bestätigt. Die Prüfsummen der beiden Originaldateien blieben unverändert.

## Grenzen

- [Bernd und Lothar](Balance160.md) liegen nach der Anpassung näher zusammen. Bernd gewinnt im direkten Vergleich 579 von 1.600 Kämpfen. Der Vorteil für Lothar bleibt messbar.
- Kein Vierstundentest. Keine unabhängige Prüfung auf einem zweiten physischen PC, mit tatsächlichen Headsets oder allen Controllertypen. Die höchste Tempostufe ist ein Sollwert.
- Die Konzernzentrale ist deutschsprachig. Der Campus hat zwölf vorgegebene Bauplätze. Die Weltkarte ist ein Streckenschema. Generierte Nachrichten kombinieren 26 situative Anlässe und zehn Reaktionen. Automatik und Urlaubsentscheid folgen Spielregeln mit Eingaben der Organismen. Ein frei lernender Vorstand, frei platzierbare Gebäude oder eine moderierte Fernsehshow sind nicht enthalten.
- Die zehn Managementspiele sind Kurzaufgaben. Das Vorstandsduell ist ein Reaktionsspiel. Gemeinsame Leitung setzt einen separat gestarteten Python-Dienst voraus. Es gibt keine automatische öffentliche Lobby dafür.
- Die neuen Szenarien nutzen die laufende Firma. Sie sind keine eigenständigen Storykampagnen. Der Sandbox-Kontostand und eingegangene Schulden bleiben bei einem Wechsel bestehen.

[Bedienung](Konzern160.md) · [Wirtschaft](Wirtschaft160.md) · [Personal](Personal160.md) · [Bau](Bau160.md) · [Mitverwaltung](Vorstand160.md)
