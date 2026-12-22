# E-POST CHAOS 2.1.0 · Lokale Abnahme

## Spielen

Öffne **F5 → P → F1**. Ohne voreingestellte Dienstadresse den vom Betreiber mitgeteilten DNS-Namen samt Port kopieren und im Verzeichnis **B** drücken. Private Einladungen der bisherigen Art bleiben möglich. Der Versand eines Kennworts oder Kurzcodes liegt bei den Spielern.

## Prüfergebnisse

| Prüfung | Beobachtung |
|---|---|
| KR Compiler IDE 4.3.2 und Windows x64 | 1.079 integrierte Prüfungen bestanden. Das Entwicklerpaket wurde entpackt und mit dem separat gebauten KRVN-Client und vorhandenen Serverkern kompiliert. Danach kamen die Offline-Tastenhilfe, die Verteilungsskripte und Dokumentation hinzu. Die kompilierten Spiel- und Netzwerkquellen wurden mit dem Archiv verglichen. |
| Windows-Installation | 1.079 Prüfungen bestanden. 172 Dateien aus Spielordner, entpackter und installierter Fassung per SHA-256 verglichen. |
| Linux-Spiel | 1.079 Prüfungen im entpackten Paket über Wine 9.0 unter Ubuntu 24.04 in WSL mit virtuellem Audiogerät. Die Linux-Ausgabe des Spielclients verwendet die Windows-EXE. Der Linux-Broker ist nativ. |
| Raumverzeichnis | Drei Gäste suchten einen öffentlichen, passwortgeschützten Raum über den Vermittler. Ein Kämpfer nutzte eine Direktverbindung, ein weiterer und der Zuschauer nutzten Relay. Ein Sitz wurde nach Unterbrechung wiederhergestellt. Die vier Prozesse lieferten dasselbe Ergebnis. |
| TV, WM und gemeinsame Firmenschicht | Ein Host und drei Zuschauer pro Szenario. Die TV-Tests prüften zusätzlich Tipps, Abstimmungen, Reaktionen und synthetischen Ton. Die Gruppe stimmte für eine Maschine. Nach der ersten Abrechnung meldeten alle vier Prozesse 16.918 Euro, 20 Mitarbeiter, 69 Moral, vier Vorräte, vier Maschinen und 238 sortierte Einheiten. |
| Ausfall der Leitung | Später Zuschauerbeitritt, Abbruch des Hosts in Frame 198. Mitspieler und Zuschauer ab Frame 214 wieder verbunden. Ersatzhost auf Sitz 2 und KI für den ausgefallenen Platz bis Frame 244 beobachtet. Gemessene TATARUS-Werte 0,06 und 0,095. |
| Weitere Tests | Abbruch und Wiederanmeldung sowie künstlich verzögerter Gast über gemischte Pfade bestanden. Die Regionswertung wurde mit Online/Welttest.py geprüft. |
| Dauer-WM | 181 simulierte Begegnungen und Start des nächsten Zyklus. Im getrennten Lauf mit kurzer Raumlaufzeit beobachtete ein später Gast die Übertragung. Der Sender veröffentlichte nach Ablauf einen neuen Raum. Gäste müssen dem neuen Raum erneut beitreten. |
| Vermittler | Windows und Ubuntu unter WSL. Getestet wurden unter anderem IPv6, drei parallele Kennwortanmeldungen, Verzeichnis, erzwungenes Relay, direkter Pfad, Portwechsel und 16 MiB je Richtung per TCP, direktem UDP und UDP-Relay. Der gesonderte Lasttest über 100 Zyklen endete nach rund 301 Sekunden mit null Räumen, aktiven Verbindungen und Tickets. |
| Sprache | 20 Kataloge mit je 22.570 Schlüsseln. Die Suche wurde in allen Sprachvarianten gerendert. Die deutsche und arabische Ansicht wurden visuell geprüft. Eine vollständige muttersprachliche Durchsicht steht aus. |
| Bereitstellung | Spielpaket.ps1 hat lokal mit einem temporären Zertifikat die TLS-Verbindung geprüft und eine Adressliste für den Spielordner erzeugt. |

## Im Test korrigiert

Gleichzeitige Beitritte konnten bei ausgelasteter Passwortprüfung scheitern. Die Prüfung wartet jetzt begrenzt auf freie Kapazität. Für dynamische Ports berücksichtigt der Vermittler reservierte UDP-Blöcke und prüft alternative Portpaare. Die betroffenen Szenarien wurden erneut erfolgreich getestet. Beim separaten Grafiktest fehlte das PDF im Testordner. Die Wiederholung mit PDF bestand.

## Geltungsbereich

Der Auftrag umfasst die lokale Prüfung und Auslieferung des selbst betreibbaren Vermittlers. Es wurde kein dauerhaft öffentlicher Server eingerichtet. Kein Test über unabhängige Internetanschlüsse, Mobilfunk-CGNAT oder echte WLAN-Wechsel. Das UDP-Verfahren von KRVN nutzt eigene Kandidaten und Rückfallpfade. Der STUN-Binding-Dienst dient der Diagnose. Die Implementierung bietet keine vollständige ICE- oder TURN-Interoperabilität. Ein vollständiger Wechsel des Internetzugangs kann einen erneuten Sitzungsaufbau erfordern.

Die Suche umfasst jeweils einen Vermittler. Favoriten sind lokale, unbestätigte Anzeigenamen. Die Spielstärke kommt aus dem Profil. Eine gemeinsame Firmenschicht verwendet eine eigene Sitzungsbilanz. Die Weltrangliste umfasst die vom Betreiber eingebundenen Saisondateien. Ein Ersatzhost benötigt eine zuvor erteilte Berechtigung und einen laufenden Vermittler. Die TATARUS-Werte werden bei aktiver Profilanbindung außerhalb des Wettbewerbsmodus übernommen. Sprachtests verwendeten einen synthetischen Testton. Der Vierstundentest wurde wie vereinbart ausgelassen.

Die bestehende PDF zu 2.0.0 bleibt erhalten. Die neuen Funktionen erklären Dokumentation/Freitag210.md, Dokumentation/DauerWM210.md und Dokumentation/Online210.html sowie die integrierte Hilfe. Die Serverinstallation ist in Betrieb210.md im jeweiligen Brokerpaket beschrieben.
