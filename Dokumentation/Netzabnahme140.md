# E-POST CHAOS 1.4.0 · Netzprüfung

## Umfang

Die Prüfung verwendet Protokoll 12 und lokale Verbindungen über die Loopback-Schnittstelle. Getestet werden die C++-Simulation, ihre binäre Darstellung und der dedizierte Python-Server. Die Geräte laufen auf demselben Rechner. Der Test belegt weder die Erreichbarkeit über das Internet noch die Sprachqualität mit einem physischen Headset. Ein vierstündiger Dauerlauf gehört auf Wunsch des Auftraggebers nicht zu dieser Abnahme.

## Nachvollziehen

Für Windows mit der KR-Werkzeugkette und bereits gebauter Rust-Bibliothek im Projektverzeichnis ausführen.

```powershell
./Labor/Kern.ps1 -Job netz140 -Out ./tmp/labor
./tmp/labor/netz140.exe
python Online/Serverbau.py
python Online/Servertest.py
python Online/Servertest.py --spiel ./EPostChaos.exe
./Netztest.ps1 -Exe ./EPostChaos.exe
```

Für den Laborlauf müssen die mitgelieferten Laufzeitbibliotheken im Ausgabeverzeichnis oder im Suchpfad liegen. Unter Linux laufen Serverbau und Servertest mit `python3`. Der Server braucht OpenSSL. Für die Kombination mit einem Spielclient muss der TCP-Port 47931 lokal frei sein. Die Tests mit unabhängigen Serverinstanzen verwenden dynamisch vergebene Ports.

## Geprüftes Verhalten

- Der abschließende optimierte Laborlauf prüfte 19.305 Viererbilder und 73.776 Achterbilder. Das größte gemessene Viererbild umfasste 1.910 Byte. Der Laborlauf rotiert Figuren, Arena, Regel und KI-Stufe über 80 Viererpartien. Das ist eine Stichprobe der Kombinationen. Alle 400 Ereignisnummern werden separat durch den Encoder und Decoder geschickt. Die ungültige Nummer 400 wird zurückgewiesen.
- Für den Acht-Spieler-Kern werden alle acht Regeln mit allen 80 Arenen bis zum Ergebnis simuliert. Der Test dekodiert regelmäßig das Spielbild, prüft zusätzlich abgeschnittene Pakete und kontrolliert im Kampf gegen Ralf dessen Figur und die beiden Teams.
- Der Rollback-Vergleich setzt für jede der acht Regeln einen Sprung einmal pünktlich und einmal um einen bis acht Spielschritte verspätet ab. Alle 64 korrigierten Zustände stimmten byteweise mit dem pünktlichen Zustand überein. Das Labor prüft zusätzlich falsche Plätze, Wiederholungen und entwertete Historie nach KI-Wechsel.
- Beim ersten Vergleich war die korrigierte Uhr einen Schritt zurück. Beim Nachspielen hatte C++ die globale Viererfunktion für veränderbare Eingabefelder ausgewählt. Jetzt wird ausdrücklich `gross::tick` aufgerufen. Anschließend bestand der Vergleich.
- Im Archivtest wurden 19 Bilder aus 1.0.0, 29 aus 1.1.0, 44 aus 1.2.0 und 64 aus 1.3.0 über den lokalen Replay-Import eingelesen. Die 156 konvertierten Bilder ließen sich erneut als Protokoll 12 lesen. Die Originalpakete wurden im Netzwerk abgelehnt. Abgeschnittene Archivbilder wurden abgelehnt.
- Der Serverprüfstand prüft den UDP-Suchdienst, TLS-Verbindung, Passwort, Abbruch, neues Wiederaufnahmeticket, KI-Übernahme, fünf Turniergrößen, Saisonwechsel, Integrität der Rangliste und Moderation. Beim Verbindungstest löste der simulierte Verlust zuerst einen Fehler beim TLS-Abbau aus. Für den absichtlichen Verbindungsverlust wird jetzt der Transport abgebrochen. Beim geordneten Abmelden liest der Client bis zum Ende.
- Der Lastfall nutzt acht gleichzeitig verbundene Spieler und 16 Zuschauer. Die 16 Bewegungsplätze werden im letzten Campusraum über eigene Verbindungen geprüft. Für Flüstern wird ein Sprachpaket direkt in der Nähe erwartet und in größerer Entfernung ausgeschlossen.
- Der Windows-Spielclient wurde gegen den dedizierten Server in beiden Betriebsarten getestet. Dabei wurden die letzte Figur, die letzte Arena, P1 im Team-Kaffee-Großkampf und TLS 1.3 bestätigt.
- Der Test `Campus` wechselte vom lokalen Entwicklerbüro in den gemeinsamen Dachgarten und prüfte die Rückkehr zum lokalen Raum nach Escape, Großkampfstart, Beenden und Trennung. Alle vier Fälle bestanden. Die laufende Suche filterte Kennwort, freien Platzbedarf, Regel und abgelaufene Einträge korrekt.

- Der Prozesslauf über `Netztest.ps1` bestand unter Windows. Im Achterraum traten acht Spieler und 16 Zuschauer an. Nach dem TCP-Abbruch bei Spielschritt 113 setzte der Ersatzhost die Partie mit denselben Gästen fort. Der frühere Host wurde durch die KI ersetzt. Auch der Viererraum bestand den Hostwechsel.

## Geprüfte Serverdateien

Beide x64-Kerne bestanden den Serverprüfstand mit 932 klassischen Netzwerkbildern und den acht Großkampfvarianten. Die Linux-Prüfung lief in Ubuntu unter WSL. Die Startwarnung von WSL über einen nicht eingebundenen GCC-Pfad auf Laufwerk G betraf die Windows-Pfadübernahme. Der Build mit dem nativen Ubuntu-Compiler und der Test endeten jeweils mit Code 0.

| Datei | SHA-256 der geprüften Binärdatei |
| --- | --- |
| `EPostServer.dll` | `4ec983b625dcf20daf096a993eec5b41ad1d24106c2c88e90b8598de6205f6d4` |
| `libepostserver.so` | `c25b0c867d9222f70692cf7f3e6bf6b2c6890538148fcea5de0c49f838c2e8ef` |

## Grenzen

Das Eingabe-Rollback gilt für Sprünge, Schläge und Spezialaktionen des Acht-Spieler-Kerns. Im klassischen Viererkampf bleibt der bisherige Eingabepuffer aktiv. Die serielle Übertragung über TLS und TCP bleibt bestehen. Eine öffentlich betriebene Vermittlung, ein zentraler Ranglistendienst und eine Reservierung aller Plätze einer Gruppe gehören nicht zum Spielpaket. Räume mit Nachrücken, Suchdienst und Saisonverwaltung laufen bei den jeweiligen Betreibern.

Der Campus teilt Position und Rollenkennung. Lokale Spielstände und persönliche TATARUS-Daten werden dafür nicht übertragen. Ein Zuschauer auf Z1 bis Z8 kann vor dem Kampf mitlaufen. Kampfberechtigung und Sprachkanal bleiben getrennt.

[Bedienung, Netzwerkaufbau und Sprachkanäle](Mehrspieler.md)
