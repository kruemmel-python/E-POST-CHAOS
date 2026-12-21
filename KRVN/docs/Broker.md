# Eigenen KRVN-Broker betreiben

Der Betreiber benötigt eine eigene, erreichbare Adresse und ein gültiges Zertifikat mit dem passenden DNS-Namen oder der passenden IP im Subject Alternative Name. Der Dienst arbeitet im Benutzerkontext. Die KR-Anwendung und der Netzwerk-Kern gehören in dasselbe Verzeichnis. Kein privater Schlüssel gehört in das Programmpaket.

## Start

Unter Windows liegen `KrvnBroker.exe` und `KrvnBrokerCore.dll` zusammen. Für einen lokalen Test mit einem vorbereiteten Testzertifikat für 127.0.0.1 und separat vertrauter CA:

```powershell
.\KrvnBroker.exe -listen 127.0.0.1:47935 -cert .\cert.pem -key .\key.pem -limit 8 -ttl 2h
```

Unter Linux gehören `KrvnBroker` und `libkrvnbroker.so` zusammen. Dieses Beispiel bindet alle IPv4-Schnittstellen. Es setzt ein eigenes Zertifikat und einen vom Betreiber autorisierten Dienst voraus.

```sh
./KrvnBroker -listen 0.0.0.0:47935 -udp 0.0.0.0:47935 -cert /etc/krvn/fullchain.pem -key /etc/krvn/privkey.pem -limit 32 -ttl 2h
```

Ein erfolgreicher Start meldet die tatsächlich gebundenen Adressen mit READY. Bei Bindung an Port 0 weist das Betriebssystem einen freien Port zu. Verwende als Brokeradresse im Client immer den konkreten zertifizierten Namen mit dem zutreffenden TCP-Port. Eine Wildcard wie 0.0.0.0 ist keine Einladung. Eine Neuinstallation startet keinen öffentlichen Dienst automatisch.

| Option | Wirkung |
|---|---|
| `-listen` | TCP für TLS-Steuerung und TLS-Relay, standardmäßig :47935 |
| `-udp` | Standard ist dieselbe lokale Adresse und Portnummer. `off` deaktiviert UDP |
| `-cert`, `-key` | Öffentliche Zertifikatskette und passender privater Schlüssel in getrennten PEM-Dateien |
| `-limit` | 2 bis 32 Teilnehmer einschließlich Host, kann durch den Raum weiter begrenzt werden |
| `-ttl` | 1 Sekunde bis 24 Stunden, ab Raumerstellung, einschließlich aktiver Spiele |

TCP und UDP müssen am Betreiberstandort erreichbar sein, sofern beide genutzt werden. Die Software legt keine Firewallregeln an. Für eine andere TCP-Portnummer etwa 443 muss der Betreiber einen freien, zulässigen Endpunkt bereitstellen. Die Vermittlung ist kein HTTP-Dienst. Ein gewöhnlicher Webproxy versteht die Binärframes nicht. Ein reiner TCP-Modus nimmt weiter ausgehende Verbindungen der Spieler entgegen. Er bietet keine Garantie, dass restriktive Netze das Protokoll zulassen.

## Betrieb und Aktualisierung

1. Verwende ein eigenes Konto mit Leserechten für Zertifikatskette und Schlüssel. Beschränke die Schlüsseldatei auf den Betriebskontext. Verteile nur öffentliches CA-Material an ausdrücklich konfigurierte Testclients.
2. Prüfe getrennt die Erreichbarkeit von TCP und UDP über tatsächlich unabhängige Anschlüsse. Aktiviere Nur Relay vor dem Erstellen oder Beitreten, wenn die jeweils andere Seite keine Kandidaten erfahren darf. Bereits preisgegebene Adressen können nicht zurückgenommen werden.
3. Überwache Laufzeit, Speicher und Bandbreite des Prozesses. Die festen Grenzen und die Nachrichten stehen in [Transport.md](Transport.md). Die Stop-Meldung zählt die vermittelten TCP-Nutzbytes beider Richtungen ohne äußere TLS- und Kontrollbytes.
4. Informiere Nutzer vor Wartung und warte nach Möglichkeit auf reguläres Spielende. Beende den Vordergrunddienst mit Strg+C oder unter Linux mit SIGTERM. Der Kern schließt Listener und Sitzungen und wartet auf die Worker. Es gibt keinen persistenten Raumzustand.
5. Ersetze bei einem Update immer Starter und Netzwerk-Kern zusammen. Zertifikate liest der Broker beim Start. Prüfe nach Erneuerung die Hostnamenprüfung und eine vollständige Testeinladung. Für ein Rollback die vorherige Programmversion zusammen mit ihrem Kern starten. Nach jedem Neustart sind neue Räume und Einladungen erforderlich.

Die lokale Funktionsprüfung ersetzt keinen Internet-Feldversuch. Veröffentliche weder Protokolle mit Zugangsdaten noch vollständige Einladungen. Verwalte die öffentliche DNS-Zuordnung, Zertifikatslaufzeit und externen Endpunkte selbst.
