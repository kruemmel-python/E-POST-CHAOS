# Netzwerk und Sprache in E-POST CHAOS 1.2.0

Lokale Prüfung am 19. Dezember 2026 mit der KR-Windows-x64-Version in einem separaten Projektverzeichnis. Für den Parallelbetrieb verwendeten Testprogramm und Verzögerungsskript TCP 49341 statt 47931. Alle Verbindungen blieben im lokalen Testaufbau. Die Messwerte stammen aus simulierten Verbindungen und sind keine Aussage zur Qualität eines Internetanschlusses.

## Ergebnis der Spieltests

- Im UI-Durchlauf waren 514 Prüfungen erfolgreich. Der vorher auffällige Sprachsender wurde korrigiert. Der Spielclient verwendet bei aktiven klassischen Plätzen wieder die tatsächliche Sitznummer.
- Bei der ersten Prüfung der Wiederaufnahme meldete der Ersatzhost einen falschen lokalen Platz. Nach der Korrektur endeten beide Wiederholungen des Versuchs erfolgreich.
- Im vollständigen KR-Durchlauf waren die vier und acht Plätze jeweils mit eigenen Spielprozessen besetzt. Die letzten Gäste übernahmen im laufenden Spiel einen KI-Platz. Der Host verlor ohne reguläres Abmeldesignal die TCP-Verbindung. Im Viererraum wurde die Verbindung bei Tick 147 getrennt und die Fortsetzung bei Tick 203 bestätigt. Im Achterraum lagen die entsprechenden Ticks bei 145 und 198. Die übrigen Gäste kehrten auf ihre ursprünglichen Plätze zurück. Die KI übernahm den bisherigen Hostplatz.
- Der Ersatzhost arbeitet mit dem letzten empfangenen Kampfstand. Die klassische Simulation verwendet gerundete Positionen. Effektpartikel, Zufallsfolgen und die lokale Wiederholungshistorie können nach der Wiederaufnahme abweichen. Ein erreichbarer, zuvor freiwillig vorbereiteter Ersatz-PC ist erforderlich.
- Die Audioprüfungen verwenden Testsignale und virtuelle Geräte. Der Einfluss konkreter Headsets und der Raumakustik bleibt offen. Alle vier persönlichen WAV-Slots wurden lokal gespeichert und wiedergegeben. Auch das Abschalten und eine beschädigte Datei wurden geprüft.
- EPC8-9-Archiv.log dokumentiert die Migration von 19 Szenen aus 1.0.0 und 29 Szenen aus 1.1.0. Updatecheck.log prüft den Versionsvergleich anhand lokaler Antworten. Es gab keine Online-Update-Abfrage und keinen Vierstundentest.

Die [Messreihen](../Labor/Ergebnisse120/) enthalten die anonymisierten Tabellen. Dateinamen mit der Endung .log beziehen sich auf die lokalen Prüfprotokolle.

## Verzögerung

Je Profil wurden 120 vollständige TLS-Antworten ohne und 120 mit Sprachlast gemessen. Die CSV-Dateien enthalten auch die Werte für den Eingabeweg. Sprachlast 1 kennzeichnet eingeschaltete Sprachübertragung. RTT81 ist das Prüfprofil 80 ms mit Jitter.

| RTT, ms | Sprachlast | N | Zustand P50, ms | P95, ms | P99, ms | Max. Warteschlange, Byte | Ausgelassene Sprachpakete |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 120 | 1,5582 | 4,0495 | 4,7269 | 555 | 0 |
| 0 | 1 | 120 | 1,4112 | 2,8391 | 2,9748 | 555 | 0 |
| 40 | 0 | 120 | 43,3182 | 44,2694 | 44,7205 | 555 | 0 |
| 40 | 1 | 120 | 43,1644 | 44,4973 | 48,0828 | 555 | 0 |
| 80 | 0 | 120 | 83,4039 | 85,4816 | 87,946 | 555 | 0 |
| 80 | 1 | 120 | 83,1232 | 85,5056 | 90,0449 | 555 | 0 |
| 150 | 0 | 120 | 153,3636 | 156,8679 | 164,4797 | 555 | 0 |
| 150 | 1 | 120 | 164,5378 | 226,205 | 296,4541 | 555 | 0 |
| 80 + Jitter | 0 | 120 | 98,1821 | 115,5549 | 167,6608 | 555 | 0 |
| 80 + Jitter | 1 | 120 | 99,5423 | 108,6634 | 177,4845 | 555 | 0 |

### Zusätzliche Messung bei 150 ms RTT

Bei der ersten Messung liefen parallel mehrere Compiler. Unter Sprachlast lag P95 bei 226,205 ms und P99 bei 296,4541 ms. Die zusätzliche Messung mit denselben Einstellungen nach den eigenen Compilerläufen ist in RTT150-Zusatz.csv dokumentiert. Ohne Sprachlast lag P95 bei 157,7878 ms und mit Sprachlast bei 154,0094 ms. Alle 240 zusätzlichen Antworten trafen ein. Der Höchststand der Versandwarteschlange lag bei 555 Byte. Es wurden keine Sprachpakete ausgelassen. Die konkrete Ursache des ersten Ausreißers ist durch diese Wiederholung allein nicht belegt.

## Spielserver und Relay

- WindowsServer.log und LinuxServer.log enthalten die nativen Prüfungen auf Windows und Ubuntu unter WSL. Server.log weist das Zusammenspiel des dedizierten Windows-Servers mit dem KR-Spielclient nach. Relay.log und RelayParallel.log prüfen die private Vermittlung.
- Die Tests für den dedizierten Server umfassen TLS-Zugang, Wiederaufnahme mit neuem Ticket, Weltpositionen, 44 Modi, 41 Bühnen, vier verschiedene Turniergrößen sowie Saisonwertung und das Erkennen veränderter Wertungsdateien.
- Die für den UI- und Verbindungsdurchlauf verwendete KR-Testkopie wurde vor der letzten Feinabstimmung der Zombie-KI gebaut. Die ergänzenden Dateien im Ordner ServerNeu belegen die nachfolgenden Prüfungen der neu gebauten Serverbibliotheken.

## SHA-256 der zuletzt geprüften Serverkerne

- EPostServer.dll  7316b388208879036a4f3d969f6445eb4ba547dc492bb29d6cd5bdc2acca908f
- libepostserver.so  1680b654e0b3b6c7bd1f3691a0be2d99f0482822885d6e7c1365b0c54d8a4afc
