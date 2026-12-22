# Internetraum in E-POST CHAOS 1.9.0

## P2P ohne Broker · experimentell

Beide PCs brauchen den Spielbuild und die KRVN-Bibliothek dieses Branches. Die veröffentlichte Version 1.9.0 kennt diese Codes noch nicht. In der Verbindungsansicht ist P für P2P reserviert. In der Leitstelle bleibt P die Passwortfunktion.

1. Host öffnet **F5 → P → Enter**. Das bestätigt die direkte IP-Verbindung. Mit **C** die Einladung kopieren oder mit **Q** den QR-Code zeigen. Q schließt die Ansicht wieder.
2. Der Gast kopiert den vollständigen Text mit dem Präfix `KRVNP1.` und drückt im Online-Menü **Strg+V → Enter**. Mit **C** oder **Q** die Antwort an den Host zurückgeben. Sie beginnt mit `KRVNA1.`.
3. Der Host fügt diese Antwort mit **Strg+V** im offenen P2P-Raum ein. Für jeden weiteren Gast eine neue Einladung kopieren. Pro Einladung ist nur eine gültige Antwort möglich. Nach drei Minuten verfällt sie. Die Uhrzeit beider PCs sollte stimmen.
4. Zum Scannen einen externen QR-Leser verwenden und den erkannten Text in die Zwischenablage des Ziel-PCs übertragen. Das Spiel öffnet keine Kamera. Die QR-Codes enthalten dieselben vertraulichen Daten wie die Textcodes.

Beide Seiten teilen IP-Adressen und Ports. Nur mit vertrauten Personen und über einen authentifizierten privaten Kanal nutzen. Keine Codes in öffentliche Chats, Streams oder Fehlerberichte stellen. Der bisherige Broker-Modus mit „Nur Relay“ bleibt separat verfügbar. P2P umgeht diese Voreinstellung ausschließlich nach expliziter Wahl und Bestätigung. Bei Verbindungsverlust eine neue Einladung verwenden.

### Erreichbarkeit und Tests

KRVN versucht mit demselben UDP-Socket bis zu fünf Adressen pro Seite. Ohne Zusatzkonfiguration nutzt es lokale IPv4- und globale IPv6-Adressen. DS-Lite kann über IPv6 funktionieren, sofern beide Anschlüsse einen gemeinsamen UDP-Pfad zulassen. Je nach Netz kann eine Firewallfreigabe erforderlich sein. Es gibt keine automatische Änderung von Router oder Firewall.

Für IPv4 hinter NAT kann jede Seite vor dem Start die Umgebungsvariable `EPOST_P2P_STUN` auf den DNS-Namen oder die IPv4-Adresse eines vertrauenswürdigen STUN-Dienstes einschließlich Port setzen. Das ist optional. Der Dienst sieht bei der Abfrage die Quelladresse. Unterstützt wird STUN Binding mit XOR-MAPPED-ADDRESS für IPv4. Dies ist kein vollständiger ICE-Stack. Bei portabhängiger NAT-Zuordnung, gesperrtem UDP oder fehlender gemeinsamer IP-Familie kann die Direktverbindung scheitern. Dann separat mit **I** einen erreichbaren KRVN-Broker wählen und eine neue Einladung teilen.

Zum Bauen die bestehende Bauen.ps1 mit der KR-Toolchain und lokalem OpenSSL verwenden. Keine alte KRVN.dll über -KrvnBin einsetzen. Die automatische Erstellung baut den Client neu. Für die Netzwerkprüfungen im Verzeichnis KRVN `go test -race -count=1 -parallel 4 -timeout 8m ./udp ./transport ./qr` ausführen. Der C++20-Test tests/pair.cpp prüft die ABI mit der neu gebauten Bibliothek und benötigt eine nutzbare Netzwerkschnittstelle. Für den realen Abnahmetest zwei getrennte Anschlüsse verwenden, eine Runde mit Sprachchat spielen und die Fälle abgelaufene Einladung, wiederverwendete Antwort und gesperrtes UDP prüfen.

## Spielen mit Broker

1. Der Betreiber stellt den Broker mit TLS-Zertifikat bereit. Kopiere seine Adresse einschließlich Port, etwa `spiel.example.org:47935` als reines Formatbeispiel. Es gibt keinen voreingestellten öffentlichen Broker.
2. Öffne im Spiel **Online spielen**. Für ein optionales Passwort zuerst das Passwort kopieren und in der Leitstelle mit D und P setzen. Danach die Adresse erneut kopieren. Das Passwort separat an die Freunde weitergeben.
3. Drücke **I**, prüfe den Broker und bestätige mit **Enter**. **R** schaltet vor dem Verbindungsaufbau den Modus **Nur Relay** um. Er ist zunächst aktiv. Bei einer direkten Verbindung können Host und Gast ihre IP-Adressen sehen. Der Broker sieht die Quelladressen immer. Eine frühere Offenlegung lässt sich durch einen Moduswechsel nicht zurücknehmen.
4. Kopiere die vollständige Einladung mit **C** und übermittle sie vertraulich. Wer die Einladung manipulieren kann, kann auch ihren Host-Fingerabdruck austauschen.
5. Als Gast zuerst gegebenenfalls das Passwort einstellen. Die ganze Einladung kopieren, unter **Online spielen** mit **Strg+V** einfügen, Broker und Richtlinie prüfen. **Z** wählt den Zuschauerplatz. **Enter** verbindet. Der Kurzcode allein genügt im Spiel nicht.

Bei einem privaten Zertifikat die vertrauenswürdig empfangene CA-Datei per `EPOST_KRVN_CA` als PEM-Pfad im Prozess vorgeben. `EPOST_KRVN_MODE=tcp` erzwingt die TCP-Referenz. Ohne Vorgabe gilt `auto`. LAN-Verbindungen und Alt-Einladungen bleiben separat verfügbar. Eine KRVN-Sitzung schaltet nie automatisch ins LAN oder auf einen Ersatzhost um.

## Datenfluss und Schutz

Die Spielintegration verwendet die nicht blockierenden Stream-Operationen der KRVN-ABI über ein OpenSSL-BIO in EPostTLS. Der Broker kann die äußere TLS-Verbindung lesen. Der Spielkanal nutzt zusätzlich TLS 1.3 bis zum Host mit dem SHA-256-Fingerabdruck aus der Einladung. Es gibt keinen lokalen TCP-Adapter und keine lokale Gegenstelle, der allein aufgrund einer IP-Adresse vertraut würde. Der logische Peer dient der Zuordnung, das über Spiel-TLS übertragene Rückkehrticket der Wiederaufnahme. Bei einer Unterbrechung wird der Stream verworfen und eine neue TLS-Verbindung mit demselben Pin aufgebaut. Die Wiederaufnahme verlangt einen gültigen Platz und ein nicht abgelaufenes Ticket. Die Spielreservierung läuft nach 20 Sekunden aus. Bei fünf erfolglosen Versuchen endet die automatische Wiederaufnahme früher.

Nur für KRVN verhandeln Gast und Host die Fähigkeit `KRVN-VOICE-1` über Spiel-TLS. Bei TCP reisen Sprachdaten mit Zeitstempel im TLS-Strom. Ein Rückstau bei Spielpaketen kann Sprachframes verzögern. Bei UDP kostet ein Sprachdatagramm zusätzlich zum V-Paket 28 Byte. Die ersten zwölf Bytes enthalten Sequenznummer und Senderzeit in Netzwerk-Byte-Reihenfolge. Sie dienen als Nonce und authentifizierte Zusatzdaten für AES-256-GCM. Der Authentifizierungstag ist 16 Byte lang. OpenSSL liefert die Richtungsschlüssel per TLS-Exporter je Sitzung und Richtung. Der Host entschlüsselt die Frames, prüft die Kanalberechtigung und verschlüsselt für jeden Empfänger neu. Der Spielhost kann daher die Sprachdaten hören. Der Relay-Betreiber hat keinen Zugriff auf die inneren Sitzungsschlüssel.

Der UDP-Empfänger hält höchstens acht Frames für eine Sortierung von 35 ms. Er verwirft Wiederholungen und überalterte Frames. Die relative Verspätung ist die Abweichung vom niedrigsten beobachteten Zeitversatz zwischen Sender und Empfänger. Die Grenze liegt bei 140 ms. Diese Messung ermittelt keine absolute Einweg-Latenz. Der erste Frame pro Verbindung dient als Referenz.

## Lokale Prüfung

PowerShell und OpenSSL werden nur bei der folgenden Entwicklerprüfung benötigt. Der Prüfstand startet einen temporären Broker und vier getrennte Spielprozesse. Zertifikat, Schlüssel und Einladung werden beim Verlassen des Skripts entfernt. Jeder Lauf erzeugt ein eigenes Verzeichnis mit Einzelprotokollen. Die Audioausgabe nutzt SDL-Dummy und einen synthetischen Testton. Die Prüfung trifft keine Aussage über die hörbare Qualität auf echter Headset-Hardware.

```powershell
$game = (Resolve-Path .\EPostChaos.exe).Path
$broker = 'H:\KRVN_Work\bin\broker.exe'
.\krvn_adapter\Test.ps1 -Game $game -Broker $broker
.\krvn_adapter\Test.ps1 -Game $game -Broker $broker -Mixed
.\krvn_adapter\Test.ps1 -Game $game -Broker $broker -Cancel -Mixed
.\krvn_adapter\Test.ps1 -Game $game -Broker $broker -Stress
.\krvn_adapter\Test.ps1 -Game $game -Broker $broker -Stress -Mixed
```

Der Host prüft vor Kampfbeginn, dass es keinen LAN-Listener, kein Suchsignal, keine Alt-Einladung und keine Adressweitergabe an den Ersatzhost gibt. Er untersucht die erzeugten Lobby-, Detail- und Spielbildnachrichten auf die lokale Testadresse, die Brokerangabe und die Einladung. Diese Prüfung ergänzt die Netzwerkprüfung auf Transportebene. Sie ersetzt keinen Paketmitschnitt.

Die vier Prozesse vergleichen den bestätigten Ergebnistick, Sieger, Leben und Stress der drei Kämpfer. Der Host muss mindestens eine erfolgreiche Rollback-Korrektur und die Rückkehr auf den reservierten Platz beobachten. Im Stressversuch sendet er zusätzliche echte Spielbilder an einen Gast, dessen Spielpumpe 410 ms pausiert. Das Protokoll nennt die Zusatzbytes, den Spitzenwert der ausgehenden Spielwarteschlange und die gemessenen relativen Verspätungen. Der langsame Gast muss verspätete Frames verwerfen und das gleiche Ergebnis erreichen.
