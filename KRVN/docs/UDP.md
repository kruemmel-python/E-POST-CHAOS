# KRVN 2.0 · UDP-Pfade

## Einsatz und Vertrauen

Die Kontrollverbindung über TLS vergibt pro Paar und Versuch drei unabhängige 32-Byte-Schlüssel. Der Broker kennt alle drei. Jeweils nur ein Teilnehmer erhält sein individuelles Brokergeheimnis. Beide erhalten den gemeinsamen Direktschlüssel. Nach jedem Wechsel müssen neue Schlüssel ausgegeben werden. Ein Schlüssel darf nie für eine zweite Sitzung verwendet werden. Die UDP-Hülle schützt vor außenstehenden Dritten. Für Ende-zu-Ende-Schutz gegen den Broker muss die Anwendung ihren eigenen authentifizierten Kanal wie das gepinnte Spiel-TLS verwenden.

Getestet mit Go 1.27.0 unter Windows amd64. Die installierte Go-Standardbibliothek (BSD-3-Clause) bietet mit crypto/tls die TLS-Schicht für QUIC, aber keinen vollständigen QUIC-Transport. Im geprüften Modulcache war kein quic-go verfügbar. Diese Implementierung nutzt ausschließlich Standardbibliotheken, ohne neuen VPN-Dienst, Treiber oder Paketdownload. Es handelt sich um ein eigenes Datenprotokoll, ohne QUIC- oder STUN-Kompatibilitätsanspruch.

## Aufbau und Bindung

Alle Pakete benutzen maximal 1.200 Byte UDP-Nutzlast einschließlich 53 Byte Protokollaufwand. IP- und UDP-Header kommen hinzu. Die Grenze garantiert keine Fragmentierungsfreiheit. Das UDP-Ziel des Brokers kommt vom TLS-Kontrollkanal. Je Paar wird nur ein UDP-Socket je Seite zum Registrieren, Prüfen und Senden verwendet. DNS und Ermittlung der IP-Familie liegen vor der Entscheidungszeit.

Die HKDF-SHA-256-Ableitung verwendet leeres Salt, den jeweiligen Sitzungsschlüssel und den UTF-8-Text krvn/udp/v1/ gefolgt von up oder down für den Brokerlink und host oder guest für die direkte Senderichtung. Die ersten 32 Byte ergeben den AES-256-Schlüssel, die nächsten 16 Byte die öffentliche Zuordnungskennung. Standard-GCM mit zufälliger 96-Bit-Nonce (cipher.NewGCMWithRandomNonce) schützt jedes Paket. Pro Schlüssel endet die Ausgabe spätestens nach 2^31 Paketen. Ein neues Paar benötigt neue Schlüssel.

| Position | Inhalt |
|---|---|
| 0–15 | Kennung für Sitzung und Richtung |
| 16 | Nachrichtentyp |
| 17–24 | Big-Endian-Zähler ab 1, je Richtung und Typ |
| 25–36 | Zufallsnonce |
| 37 bis 16 Byte vor Ende | Verschlüsselte Nutzdaten |
| Letzte 16 Byte | GCM-Tag |

Bytes 0–24 sind zusätzliche authentifizierte Daten. Erst nach gültigem Tag aktualisiert der Empfänger das 512 Pakete umfassende Wiederholungsfenster je Richtung, Sitzung und Typ. TCP-Framing kommt in diesen Paketen nicht vor. Jedes UDP-Datagramm enthält genau einen Rahmen.

| Typ | Nutzdaten und Wirkung |
|---|---|
| 1 HELLO | 1.147 Byte Füllung. Der Broker merkt sich die nach erfolgreicher Authentifizierung beobachtete Quelladresse. |
| 2 CHALLENGE, 3 PROOF | 32 zufällige Byte als geschützte Rückfrage und Antwort über dieselbe Adresse. |
| 4 READY | Erst nach Bestätigung beider Adressen. Leer bei Nur Relay, sonst zulässiger Kandidat im binären Format von netip.AddrPort (IP gefolgt von Little-Endian-Port). |
| 5/6 RELAY PROBE/OK, 7/8 DIRECT PROBE/OK | 1.147 Byte mit Big-Endian-Nanosekunden seit lokalem Prüfstart und Füllung. Die Gegenstelle sendet den Wert zurück. |
| 9 SEGMENT | 8 Byte Segmentindex, Big Endian ab 0, gefolgt von 1–1.139 Datenbytes. |
| 10 RECEIPT | Bestätigter Segmentindex und nächste Leseposition als zwei Big-Endian-64-Bit-Werte. |
| 11 MESSAGE | Bis 1.147 Byte unabhängige, unzuverlässige Nachricht. |
| 12/13 PING/PONG | 8 Byte zur Erhaltung der Verbindung. |
| 14/15 FINISH/FINISHED | Index hinter dem letzten Segment als 64-Bit-Big-Endian-Wert. |

Bei Nur Relay gibt der Broker keine Adresse an den Partner aus und der Client wertet keinen Kandidaten aus. Der Broker akzeptiert als Ziel ausschließlich den registrierten Gegenpart. Bei [Änderung der UDP-Zuordnung](Verzeichnis.md) bestätigt eine neue authentisierte Challenge den Quellport. Beim Verlust des Kontrollkanals ist ein neuer Verbindungsaufbau nötig. Der Relay-Prozess begrenzt auf 1.024 Paare und je Sekunde 30.000 Pakete bzw. 21 MB pro Sender und 250.000 bzw. 175 MB insgesamt. Die Aufnahmebeschränkungen der Kontrollschicht gelten zusätzlich.

## Verbindungsverhalten

Der Handshake versucht für maximal 1.870 ms in Abständen von 100 ms den ausgewählten Pfad. Höchstens 20 Direktprüfungen pro Seite sind zulässig. Der automatische Modus prüft parallel die Relay-Strecke. Ein bestätigter Direktpfad hat Vorrang. Bleibt die Bestätigung aus, wird bei erfolgreicher Relay-Prüfung UDP-Relay gewählt. Die Kontrollschicht gleicht beide Stimmen ab und kann bei Ausfall im automatischen Modus TCP verwenden. Die 1.200-Byte-Prüfung erkennt viele MTU-Probleme, ermittelt aber keine exakte Pfad-MTU. Bei einem Fehler in laufender Übertragung ist ein neuer Verbindungsaufbau nötig. Es gibt keinen transparenten Wechsel oder laufende Kostenoptimierung zwischen Pfaden.

Ein Segmentindex benennt eine unveränderliche Folge von Bytes. Ihre Länge ist die authentifizierte Datagrammlänge abzüglich der Kopfgrößen. Wiederholungen verwenden denselben Index und frische Paketnummern. Die Warteschlange enthält bis zu 256 Segmente pro Richtung. Nur ein lückenloser Präfix wird ausgeliefert. Segmente außerhalb des Empfangsfensters erhalten keine Bestätigung. Sie werden bei freiem Platz erneut übertragen. Der Sender blockiert bei ausgeschöpftem Fenster bis zur Bestätigung oder Deadline. Der Index endet vor 2^60. Die separate Datagrammwarteschlange verwirft bei 32 wartenden Nachrichten weitere Eingänge.

Die Überlaststeuerung beginnt bei 16 Segmenten und wächst erst exponentiell, nach dem ersten Timeout additiv. Bei Verlust fällt das Fenster höchstens einmal je Verlustintervall auf 80 Prozent, mindestens sechs Segmente. Der Sender begrenzt die Ausgabe auf 24 Segmente je Durchlauf mit RTT-abhängigem Sendetakt. Die RTT-Schätzung nutzt nur nicht erneut gesendete Segmente. Der Filter gewichtet neue RTT-Werte mit 1/8 und absolute Abweichungen mit 1/4. Der Timer verwendet RTT plus fünf Abweichungen, begrenzt auf 45 ms bis 2 s. Nach 20 s ohne Bestätigung bei wartenden Segmenten oder 40 s ohne Empfang bricht die Verbindung ab. Nach 15 s Sendepause wird ein Keepalive geschickt.

CloseWrite wartet auf alle Segmentbestätigungen und ein bestätigtes Ende. Eine Schreibdeadline begrenzt dieses Warten. Close beendet die Verbindung unmittelbar und darf ausstehende Daten verwerfen. Ein Empfangs-EOF setzt voraus, dass der gesamte angekündigte Präfix gelesen wurde. Ein unvollständig empfangenes Ende führt zum Timeout statt zu einem vorgetäuschten erfolgreichen EOF.

## Lokale Prüfungen

Im Paketverzeichnis mit isolierten Go- und Temp-Verzeichnissen ausführen.

```powershell
go test -timeout 8m -parallel 4 -json -count=1 ./udp
go test -timeout 80s -count=1 -json -run 'TestD01|TestT03Blackhole' ./transport
```

Der UDP-Test verwendet reale Loopback-Sockets und prüft beide Richtungen mit bytegenauem Vergleich. Das Testprogramm simuliert die Übertragung vor dem jeweiligen ausgehenden Client-Socket mit 10 Mbit/s, 40 ms mittlerer Einwegverzögerung und ±15 ms Jitter. 3 Prozent der Pakete fallen aus, bei 1 Prozent wird eine Kopie gesendet und 2 Prozent erhalten 30 ms zusätzliche Verzögerung. Seeds 4, 42 und 2026 gelten für die erste Richtung, jeweils Seed plus eins für die Gegenrichtung. Der Stresstest nutzt 10 Prozent Ausfall und unterbricht Sekunden 1 bis 4. Betriebssystem-Scheduling und die tatsächliche Paketanzahl beeinflussen die Laufzeit. Dies ist ein Test innerhalb eines Prozesses. Die Datenschutzprüfung erfasst Direktpakete an der Sendegrenze und Kandidatenbytes der entschlüsselten READY-Nachrichten. Sie ersetzt weder eine vollständige Analyse eingebetteter Spielnachrichten noch einen Versuch über zwei Internetanschlüsse.

