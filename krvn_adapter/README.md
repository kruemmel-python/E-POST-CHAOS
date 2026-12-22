# Interneträume in E-POST CHAOS 2.1.0

## Öffentliche Suche und privater Kurzcode mit KRVN 2.0

**Online spielen → P** öffnet die Suche. Alle Teilnehmer wählen denselben erreichbaren KRVN-2.0-Vermittler. **B** speichert eine kopierte Adresse mit Port, **Tab** wechselt zwischen gespeicherten Diensten. Ein Betreiber kann Dienstadressen in `KRVN-Broker.txt` neben dem Spiel bereitstellen, eine je Zeile. Prüfe den Betreiber vor dem Beitritt. Bei Kurzcodes liefert dessen TLS-Dienst den Fingerabdruck des Hosts.

| Taste | Funktion |
|---|---|
| D, dann N oder P | Profilnamen oder Passwort aus der Zwischenablage einstellen |
| H / K | Öffentlich unter dem Profilnamen hosten oder privaten Raum für Kurzcode eröffnen |
| C im Hostfenster | Zehnstelligen Code kopieren und vertraulich weitergeben |
| V im Browser | Mit kopiertem Code beitreten |
| F6 / Q | Aktualisieren oder einem passenden offenen Raum beitreten. Die Sortierung nutzt eine Schätzung aus lokal aufgezeichneten Kämpfen |
| ↑ ↓ und Enter | Einen Raum gezielt auswählen und beitreten |
| F / N | Ausgewählten Profilnamen als Favorit markieren oder entfernen, nach markierten Namen filtern. Namen sind nicht verifiziert |
| Z | Als Zuschauer suchen. Das geht auch bei laufendem Kampf |
| R | Relay-Vorgabe ändern. Direktverbindungen machen Adressen für die Gegenstelle sichtbar. Zuschauer treten stets über den Vermittler bei |
| W im Online-Hauptfenster | Weltrangliste öffnen |
| F7 / 7 / 8 als Host | TV-Marathon, WM oder gemeinsame Firma für Zuschauer starten |

### Ausfall und Ersatzhost

Ein Gast kann sich in der Leitstelle mit **D → Y** als Ersatzhost melden. Bei mehreren Freiwilligen erhält nur der ausgewählte Nachfolger das Übernahmeticket. Stirbt der Host-Prozess, versuchen die Gäste zunächst eine Wiederverbindung. Der gewählte Nachfolger übernimmt danach beim gleichen Broker mit dem bisherigen Kurzcode und neuem Hostzertifikat. Die anderen Gäste kennen den erwarteten Fingerabdruck bereits aus der Sitzung. Die Übernahme setzt einen laufenden Broker und ein gültiges Ticket voraus. Bewusstes Schließen beendet den Raum.

Während eines Kampfs übernimmt die KI den verwaisten Platz. Wenn der Host ein geladenes TATARUS-Profil hat und der Wettbewerbsmodus deaktiviert ist, erhält der Ersatz die zum Wechselzeitpunkt erfasste Vorsicht und Initiative der Figur. Für die Kampfberechnung bleiben diese Werte konstant. Es werden keine Profile an Gäste verschickt.

`./krvn_adapter/Migration.ps1 -Game <Spielpfad> -Broker <Brokerpfad>` startet einen lokalen Test mit vier Prozessen, einem später hinzukommenden Zuschauer und einem abrupten Hostausfall. Er prüft die Übernahme des Raums, die TATARUS-Werte am Ersatzplatz sowie die Rückkehr des weiteren Spielers und des Zuschauers.

## Klassischer privater Raum mit vollständiger Einladung

1. Der Betreiber stellt den Broker mit TLS-Zertifikat bereit. Kopiere seine Adresse einschließlich Port, etwa `spiel.example.org:47935` als reines Formatbeispiel. Es gibt keinen voreingestellten öffentlichen Broker.
2. Öffne im Spiel **Online spielen**. Für ein optionales Passwort zuerst das Passwort kopieren und in der Leitstelle mit D und P setzen. Danach die Adresse erneut kopieren. Das Passwort separat an die Freunde weitergeben.
3. Drücke **I**, prüfe den Broker und bestätige mit **Enter**. **R** schaltet vor dem Verbindungsaufbau den Modus **Nur Relay** um. Er ist zunächst aktiv. Bei einer direkten Verbindung können Host und Gast ihre IP-Adressen sehen. Der Broker sieht die Quelladressen immer. Eine frühere Offenlegung lässt sich durch einen Moduswechsel nicht zurücknehmen.
4. Kopiere die vollständige Einladung mit **C** und übermittle sie vertraulich. Wer die Einladung manipulieren kann, kann auch ihren Host-Fingerabdruck austauschen.
5. Als Gast zuerst gegebenenfalls das Passwort einstellen. Die ganze Einladung kopieren, unter **Online spielen** mit **Strg+V** einfügen, Broker und Richtlinie prüfen. **Z** wählt den Zuschauerplatz. **Enter** verbindet. Der Kurzcode allein genügt im Spiel nicht.

Bei einem privaten Zertifikat die vertrauenswürdig empfangene CA-Datei per `EPOST_KRVN_CA` als PEM-Pfad im Prozess vorgeben. `EPOST_KRVN_MODE=tcp` erzwingt die TCP-Referenz. Ohne Vorgabe gilt `auto`. LAN-Verbindungen und Alt-Einladungen bleiben separat verfügbar. Ein klassischer privater Raum schaltet nie automatisch ins LAN oder auf einen Ersatzhost um.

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
