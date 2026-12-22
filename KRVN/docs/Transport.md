# KRVN 2.0 · Räume und Vermittlung

## Vertrauensgrenzen

Eine Einladung ist ein Zugangsnachweis. Nur über einen vertrauenswürdigen Kanal teilen. Wer sie kennt, kann bis zum Ablauf oder Schließen des Raums beitreten, falls kein zusätzliches Passwort eingerichtet ist. Durch Neuerstellen des Raums erhält der Host ein neues Geheimnis. Jeder Beitritt einschließlich Wiederbeitritt bekommt eine neue Peer-ID und frische Transportgeheimnisse. Die kurze Kennung allein berechtigt nie zum Beitritt.

Der Betreiber authentifiziert sich mit TLS 1.3, passender DNS- oder IP-Identität und einer gültigen Zertifikatskette. Ohne explizite CA-Datei gelten die Betriebssystemwurzeln. Mit CA-Datei gelten ausschließlich die darin hinterlegten öffentlichen Vertrauensanker. Die Datei enthält keinen privaten Schlüssel. Niemals einen fremden Vertrauensanker aus einer Einladung übernehmen. Der Operator sieht Quelladressen, Anwendungskennung, Beitrittszeitpunkt, Verkehrsvolumen, Raumgeheimnis und beim Anmelden das optionale Passwort. Die Schlüsselausgabe für UDP erfolgt über den Operator. Auch die äußeren TCP/TLS-Verbindungen enden dort. Deshalb benötigt vertraulicher Anwendungsverkehr ein unabhängiges inneres Schutzprotokoll. Die Anwendung prüft die Hostidentität aus der unabhängig erhaltenen Einladung. Sie darf sie nicht durch Angaben des Brokers ersetzen.

Der Host ist Peer 1. Andere IDs werden pro Raum monoton ab 2 bis höchstens 4294967295 vergeben. Kein Peer bestimmt das Ziel über Nutzdaten oder einen freien Socketparameter. Der Broker erlaubt nur den Stern zwischen einem bestätigten Mitglied und dem Host desselben Raumes. Spielrollen wie Zuschauer überprüft die Anwendung innerhalb ihres eigenen Kanals.

## Einladung

Präfix `KRVN1.`, anschließend ungepolstertes Base64url nach RFC 4648, zusammen höchstens 1536 ASCII-Bytes. Der dekodierte UTF-8-JSON-Text hat exakt die Felder der Struktur `Invitation` in folgender Reihenfolge, ohne Leerzeichen zwischen Feldern. Die Referenzkodierung ist Go encoding/json.Marshal. Abweichungen beim erneuten Kodieren, zusätzliche Felder, doppelte Schlüssel, falsche Typen und unbekannte Versionen werden abgewiesen.

| Feld | Inhalt |
|---|---|
| Broker | DNS-Name, kanonisches IPv4 oder IPv6 in eckigen Klammern mit Doppelpunkt und dezimalem TCP-Port 1 bis 65535 |
| UDPPort | UDP-Port desselben Hosts, 1 bis 65535 |
| App, Pin | Jeweils ASCII-Buchstaben, Ziffern, Punkt, Unterstrich oder Bindestrich, 1 bis 64 bzw. 128 Stellen. Die Anwendung definiert und überprüft das konkrete Pinformat |
| Code | 5 zufällige Bytes in Base32 ohne Padding und 2 Base32-Zeichen der SHA-256-Prüfsumme der ersten acht Zeichen. Kollisionen werden im laufenden Broker ausgeschlossen |
| Token | 32 kryptographisch zufällige Bytes als 43 Base64url-Zeichen ohne Padding |
| Expiry | UTC Unixzeit in ganzen Sekunden, maximal 24 Stunden Gültigkeit. Clients tolerieren eine Minute Vorlauf bei der Prüfung der Obergrenze |
| RelayOnly | Boolesche Raumrichtlinie. Ein Gast kann sie zusätzlich lokal aktivieren |

Im privaten Modus 1.0 ist die Kurzkennung nur ein Alias. Bei explizit mit Metadaten eingerichteten [Räumen der Version 2.0](Verzeichnis.md) ist der Kurzcode zusammen mit dem konfigurierten Broker und gegebenenfalls dem Passwort ein Zugangsnachweis. Das Passwort ist nie Teil der Einladung. Nach dem Parsen müssen Anwendungen den Betreiber selbst prüfen und vor dem Verbindungsaufbau bestätigen. `Open` ist der ausdrückliche Auftrag zum Verbinden. `Parse` öffnet keine Sockets.

## TLS-Kontrollprotokoll

Jede Nachricht beginnt mit den Oktetten `4b 52 01 00` für KR, Version 1 und reserviertes Nullbyte. Es folgen ein vorzeichenloses 16-Bit-Längenfeld in Netzwerkbyteordnung und genau 1 bis 4096 Bytes UTF-8-JSON. Die Länge zählt nur den Nachrichtenkörper. Bei einer Abweichung wird der Kanal beendet. Die Version wird ausschließlich über den Header akzeptiert, ohne Downgrade. Der JSON-Körper ist kanonisch wie bei der Einladung. Reihenfolge und Typen gelten auch für ungenutzte Felder, die der Sender als Leerstring, Null bzw. false schreibt.

```json
{"Type":"ping","App":"","Mode":"","Policy":false,"Code":"","Token":"","Password":"","Limit":0,"Peer":0,"Session":"","Expiry":0}
```

Type, App, Mode, Code, Token, Password und Session sind Strings, Policy ist boolesch. Limit ist eine ganze Zahl, bei Raumerstellung 2 bis 32. Peer ist eine vorzeichenlose 32-Bit-Zahl. Expiry ist eine vorzeichenbehaftete 64-Bit-Zahl. Rollen ergeben sich ausschließlich aus der Verbindung und der Registrierung.

1. Als erste Nachricht sind `create`, `join` oder `data` erlaubt. Die ersten beiden nennen App, Mode, Policy, Password und Limit. Join nennt zusätzlich Code und Token. Eine belegte Rolle wird unter einem gemeinsamen Schloss eingetragen. Der Broker antwortet `ready` mit Peer, Code, Token und Expiry oder verweigert den Beitritt über `full`, `denied`, `path` oder `busy`.
2. Der Schnitt zwischen beiden Moduswünschen entscheidet je Gast. `tcp` erzwingt TCP, `relay` UDP-Relay, `direct` Direkt-UDP und `auto` lässt die verfügbare Wahl offen. Widersprüchliche erzwungene Modi werden abgewiesen. Sobald mindestens eine Seite Nur Relay fordert, wird Direktverkehr vor der UDP-Registrierung ausgeschlossen.
3. `offer` nennt die Gast-ID, den ausgehandelten UDP-Modus, die Richtlinie, einen frischen gemeinsamen 256-Bit-Paarschlüssel in Token und ein separates 256-Bit-Geheimnis pro Seite in Session. Adresse und Port stammen aus der Einladung. Gäste erhalten über den Kontrollkanal keine Adresse anderer Teilnehmer. Beide Seiten melden ihren Versuch über `vote` mit Gast-ID und ermitteltem Modus. Die Quelle folgt aus dem TLS-Kanal. Bis zum beidseitigen Ergebnis bleiben UDP-Daten für die Anwendung gesperrt. `commit` schaltet den gemeinsam bestätigten Pfad frei. Die UDP-Probe und das Warten auf die Stimmen einschließlich Kontrollverkehr haben getrennte Fristen. Die zweite beträgt sechs Sekunden.
4. Bei TCP oder fehlgeschlagener automatischer UDP-Auswahl vergibt `link` zwei verschiedene einmalige 256-Bit-Tickets in Token, je eines pro Kanal und Partner. Jede Seite öffnet eine weitere geprüfte TLS-Verbindung zum gleichen Broker und sendet `data` mit dem Ticket. Die Zuordnung wird atomar verbraucht. Nach beiden Anmeldungen sendet der Broker auf jedem Datenkanal einen `ok`-Frame. Anschließend beginnt dort der unveränderte bidirektionale Bytestrom. Bei Verbindungsverlust werden beide Richtungen beendet. TCP bietet hier keinen separaten Datagrammkanal.
5. Der Client sendet alle 15 Sekunden `ping`, der Broker antwortet `pong`. Die Inaktivitätsgrenze beträgt 45 Sekunden. `drop` trennt einen Gast, nur der Host oder der Gast selbst darf das auslösen. `leave`, ein Kanalende oder Ablauf entfernt die Mitgliedschaft. Der Host erhält `left` mit Gast-ID. Hostverlust beendet den Raum. Bei einem neuen Beitritt beginnt die Anwendung wieder mit ihrem vollständigen Authentisierungs- und Synchronisationsablauf. Laufende TLS-Ströme werden nicht neu verdrahtet.

## Ressourcen

Prozessweit höchstens 256 Räume und 1024 TCP-Verbindungen. Je Quell-IP 128 offene Verbindungen. Feste Einsekundenfenster begrenzen Verbindungsannahmen auf 512 global sowie 128 je IP, Registrierungen auf 48 je IP und Kontrollnachrichten auf 100 je Mitglied. Je Kontrollkanal stehen 128 ausgehende Nachrichtenplätze zur Verfügung. Die Clients halten höchstens 128 Ereignisse vor. Überlast führt zur Ablehnung oder Beendigung des betroffenen Vorgangs. Handshake und Registrierung sind auf acht Sekunden begrenzt. Die Paarung benötigt beide Datenkanäle innerhalb von zehn Sekunden.

TCP-Puffer haben je Richtung 32 KiB. Schreibzugriffe laufen nach zehn Sekunden ab. Jede Richtung darf pro Einsekundenfenster bis zu 16 MiB übertragen. Die Obergrenzen pro Quell-IP und Raum betragen jeweils 128 MiB, global 512 MiB. Sind Budgets ausgeschöpft, wartet das betroffene Paar mit maximal einem 32-KiB-Lesepuffer je Richtung auf die nächste gemeinsame Freigabe. Bleibt diese zehn Sekunden lang aus, wird die Verbindung getrennt. Dies sind Schutzgrenzen und keine Zusicherung einer Datenrate.

Passwörter sind höchstens 128 UTF-8-Bytes lang. Der Broker hält nur im Arbeitsspeicher den abgeleiteten Prüfwert mit frischem 32-Byte-Salz. Profil v1 verwendet PBKDF2-HMAC-SHA-256 mit 600000 Iterationen und 32 Byte Ergebnis. Höchstens zwei Berechnungen laufen gleichzeitig. Bis zu 16 weitere Prüfungen warten höchstens vier Sekunden. Bei Überlast folgt busy. Es gibt keinen exportierbaren Passwortprüfwert im Clientprotokoll.

## Reproduktion

Aus der Modulwurzel mit Go 1.26 oder neuer und Standardbibliothek starten. Die Tests erzeugen temporäre eigene Zertifikate ohne permanenten Systemeintrag.

```powershell
go test ./transport -run 'Test(P01|P02|T01TCP|L02)$' -count=1 -json
powershell -NoProfile -File scripts/L01.ps1
```

L01 startet zuerst 100 isolierte TCP-Brokerzyklen. Danach verbinden sich vier Gäste mit einem Host über einen neuen Broker und tauschen für fünf Minuten alle 250 ms jeweils 1024 Bytes pro Richtung aus. Jede Antwort wird bytegenau verglichen. Der Lauf verwendet im gleichen Go-Prozess getrennte Verbindungen und echte Loopback-Sockets. Speicher und Handles des Prozesses schließen Broker, Testprogramm und Clients ein. Das Windows-Skript erfasst zusätzlich alle lokalen IPv4-Loopback-TIME_WAIT-Einträge des Rechners. Fremde Prozesse können diese Zahl beeinflussen. Sie entspricht nicht der Zahl offener Handles. Für die verkürzte reine Integration ohne Lastmessung das normale go test ohne KRVN_L01 verwenden.
