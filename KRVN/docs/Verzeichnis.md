# KRVN 2.0 · Raumverzeichnis

## Ablauf für Betreiber

Ein Vermittler benötigt einen erreichbaren DNS-Namen mit passendem TLS-Zertifikat. Am Standardport 47935 werden TCP für die Kontrollverbindung und optional UDP für Direktpfade und Relay verwendet. Der Client braucht die Adresse des Vermittlers aus der Anwendungskonfiguration. Spieler benötigen keine feste Adresse. Eine Suche umfasst die öffentlichen Räume des gewählten Vermittlers und derselben Anwendungskennung. Mehrere unabhängige Vermittler führen getrennte Listen.

Bei Port 0 versucht der Broker bis zu 32 freie TCP- und UDP-Portpaare. Bei festem Port wird ein Bindungsfehler gemeldet. Die Obergrenzen bleiben bei 256 Räumen, 32 Teilnehmern pro Raum einschließlich Host, 128 Verbindungen pro Quelladresse und 1.024 Verbindungen insgesamt. Pro Quelladresse sind acht Verzeichnisabrufe pro Sekunde zulässig. Die Passwortprüfung verwendet weiter zwei parallele Worker mit je 600.000 PBKDF2-Iterationen. Bis zu 16 weitere Prüfungen warten maximal vier Sekunden.

## C++-Schnittstelle

1. Setze am Host vor dem bisherigen Aufruf von `create` den UTF-8-Namen `title` mit bis zu 64 Bytes. Ein leerer Name verwendet den alten privaten Einladungsmodus. Weitere Felder sind `region`, `rating` von 0 bis 10.000, `game` von 0 bis 9.999 und die Zuschauerkennzeichnung `spectate`. `listed` ist standardmäßig aus. `limit` zählt aktive Spieler und Zuschauer inklusive Host.
2. Nach `READY` liefert `parse(invite()).code` den zehnstelligen Kurzcode. Acht Base32-Zeichen sind zufällig, zwei sind eine Prüfsumme. Vertrauliche Runden zusätzlich mit Passwort sichern. Im alten Modus funktioniert weiterhin nur die lange Einladung.
3. Verwende einen eigenen Context für `browse(broker,app,"",rating,game)`. Der optionale Spielwert −1 zeigt alle Modi. Auf `LISTED` folgt `rooms()`. Freie Räume erscheinen vor vollen, offene vor passwortgeschützten, danach entscheidet der Abstand zur angegebenen Spielstärke. Bei Gleichstand entscheidet der Code. Spielstärke und Raumname stammen vom Host. Die Liste enthält weder Netzadressen noch Passwörter oder Hostschlüssel. Titel sind öffentliche Inhalte.
4. Über `joinCode(broker,app,pin,code,relayOnly,password)` tritt ein Gast bei. `relayOnly` ist standardmäßig aktiv. Ein leerer Pin übernimmt beim Kurzcode den vom vertrauenswürdigen Vermittler bestätigten Host-Pin. Einen separat bekannten Pin explizit setzen. Die Anwendung muss die innere TLS-Verbindung vor der Übertragung von privaten Inhalten selbst prüfen. Der Broker sieht die Netzwerkadressen und Anmeldedaten.
5. Der Host meldet den aktuellen Modus und die Verfügbarkeit von Spielplätzen über `update(game,spectatorOnly)`. Die eigentliche Platzvergabe und Beitrittsregeln bleiben in der Anwendung. Die Liste aktualisiert sich beim nächsten Abruf.
6. Nur der Host erhält `migrationKey()`. Diesen geheimen Wert ausschließlich verschlüsselt an den autorisierten Nachfolger weitergeben. Bei Trennung des Hosts kann der Nachfolger innerhalb von 90 Sekunden über `reclaimCode` und `reclaimKey` beim Erstellen denselben Code einmal neu beanspruchen. Der Broker akzeptiert nur dieselbe Anwendung. Die neue Sitzung erhält frische Zugangsdaten. Die Gäste müssen neu beitreten und den neuen Host authentisieren. Die Anwendung überträgt den Spielzustand und setzt die ursprünglichen Sichtbarkeits- und Passwortregeln erneut. Vermittlerneustart oder Überlastung des begrenzten Nachfolgespeichers können die Übernahme verhindern.

Die C-ABI behält alle bisherigen Operationsnummern. Die zusätzlichen Aufrufe sind in `api/krvn.h` definiert. Ein alter Broker unterstützt weder die neuen Felder noch die Verzeichnissuche.

## Pfadwahl und Grenzen

Nur bei beidseitiger Zustimmung und geeigneter Netzumgebung versucht das Spiel eine direkte UDP-Verbindung. Der Broker tauscht die an den authentisierten UDP-Sockets beobachteten Kandidaten aus. Im automatischen Modus folgen bei Bedarf UDP-Relay und TCP-Vermittlung. Es gibt keine vollständige [ICE-Implementierung](https://www.rfc-editor.org/rfc/rfc8445.html), keine TURN-Kompatibilität und keinen externen STUN-Dienst.

Für Diagnosewerkzeuge beantwortet der eigene UDP-Port einfache [STUN Binding Requests](https://www.rfc-editor.org/rfc/rfc8489.html) ohne Attribute mit XOR-MAPPED-ADDRESS für IPv4 und IPv6. Das Limit beträgt insgesamt 32 Diagnoseanfragen pro Sekunde. Diese Antworten bestimmen keine Spielpfade.

Bei ausbleibender Bestätigung oder längerer Funkstille prüft der UDP-Client die Zuordnung erneut. Der Vermittler verlangt bei einem neuen Quellport eine authentisierte Bestätigung über die neue Adresse, bevor diese die bisherige ersetzt. Direkte Verbindungen erhalten die aktualisierte Gegenadresse. Bei erzwungenem Relay bleibt der Kandidat verborgen. Die laufende TCP-Kontrollverbindung muss erhalten bleiben. Ein vollständiger Wechsel des Internetzugangs kann den Sitzungsaufbau erneut erfordern.

## Lokale Prüfung

Für die C++-Prüfung im Ordner KRVN mit der Toolchain im Suchpfad und den gebauten Dateien in `bin` unter Windows:

```powershell
g++ -std=c++20 -Wall -Wextra -Werror -static tests/directory.cpp -o bin/directory.exe
python tests/directory.py bin
go test -count=1 ./udp ./transport
```

Unter Linux `g++ -std=c++20 -Wall -Wextra -Werror -DKRVN_DYNAMIC tests/directory.cpp -ldl -o bin/directory` und `python3 tests/directory.py bin` verwenden. Die Tests starten einen echten Broker mit temporärem Zertifikat. Sie prüfen keine öffentlichen WAN-Anschlüsse.
