# E-POST CHAOS 1.9.0 und KRVN 1.0 · Lokaler Prüfbericht

Windows x64, Ryzen 5 5600H, Ubuntu x64 unter WSL auf demselben Rechner. Der Ausgangsstand war 1.8.0 im Arbeitsverzeichnis mit Git-Basis 6e63853. Der separate Linux-Spielserver stammt unverändert aus dem bisherigen Paket. Die KRVN-Broker sind Neubauten.

Die fünf Minuten Last ersetzen auf ausdrücklichen Wunsch den ursprünglich längeren L01-Lauf. Die Unterbrechung des ersten Dauerlaufs wurde nicht als bestanden gewertet. Für die Schlussprüfung wurden die Einzelkommandos ausgeführt. Der kombinierte Aufruf ist als Wiederholungsskript beigefügt und wurde nicht noch einmal komplett ausgeführt. Nicht erfasste Dauern und nicht anwendbare Seeds sind im JSON null.

Je Pfad wurden zusätzlich 100 lokale 32-Byte-Anfrage-Antwort-Paare gemessen. RTT p50/p95 in µs betrugen bei direktem UDP 2042/2169 und bei UDP-Relay 2025/2333. TCP p95 lag bei 529 µs. Der Median von 0 lag unter der nutzbaren Zeitauflösung. Die Messungen umfassen die Anwendung und sind keine WAN-Latenzen. Messdaten zu Jitter, Goodput-Grundwerten, Wiederholungen und Warteschlangen liegen im Nachweisordner. Es fehlt eine vergleichende SDL-Framezeitreihe. CPU und Speicher wurden für L01 zusammen statt separat je Pfad erfasst.

Offene Funktionsgrenzen sind die statische Pfadpräferenz statt laufender Kostenbewertung mit Hysterese, kein nachgewiesener transparenter Wechsel im laufenden Stream und keine unabhängige Sicherheitsbegutachtung des eigenen UDP-Protokolls. Beim Abbruch ist eine neue, gepinnte Spielverbindung nötig. Die Rollenprüfung erfolgt im inneren Spielkanal. Der Kurzcode lässt sich allein nicht zum Beitritt verwenden. Die Bedienung ist in den Handbüchern ab Seite 699 und im [Leitfaden für Interneträume](../krvn_adapter/README.md) beschrieben.

| ID | Status | Soll | Befund |
|---|---|---|---|
| B01 | PASS | Referenz, Endbuild, Installation, KR-Binaries starten | Je 974 Spieltests. KR-Broker und Beispiel unter Windows und Ubuntu x64 gestartet. SDL OK. |
| B02 | PASS | Eigenständiger Export im Pfad mit Leerzeichen | Separat gebaut und gestartet. Kein Zugriff auf Spielquellen im Build erforderlich. Der Spielordner blieb auf dem Rechner vorhanden. |
| P01 | PASS | Codec, Einladungen, Grenzwerte und Lebensdauer | Rust-Test, Go-Protokolltests und je 32 ABI-Kontexte unter Windows und Linux. Ungültige Operationscodes werden nach Korrektur abgewiesen. |
| P02 | PASS | Beitritt, Kennwörter, Kapazität und Isolation | Zwei Räume, simultane Anfragen, ungültige CA und abweichender Pin, 32 Plätze und Ablehnung des 33. Teilnehmers. |
| T01 | PASS | 16 MiB je Richtung und Pfad | TCP, direktes UDP und UDP-Relay bytegenau in getrennten Prozessen auf beiden Plattformen. Zähler im Transporttest. TCP-Budget bremst nach Korrektur den Stream. |
| T02 | PASS | 1 MiB pro Richtung in 120 s unter Störungen | Alle sechs Durchläufe und zwei Stressläufe mit 10 % Verlust und 3 s Ausfall bestanden. Verzögerung, Verlust, Duplikate und Neuordnung im lokalen Testtransport. |
| T03 | PASS | Entscheidung bis 2 s und kontrollierter Ausfall | Direktverkehr blockiert, UDP-Relay nach rund 1,87 s. UDP komplett blockiert, TCP innerhalb des Budgets. Broker unerreichbar getestet. |
| D01 | PASS | Keine direkten Pakete oder Kandidaten bei Nur Relay | Host, Gast, beide, gemischte Lobby und Rejoin im Transporttest. Spiel prüft ausgewählte dekodierte Lobby- und Spielmeldungen und deaktivierte LAN-Ankündigung. Kein externer WAN-Mitschnitt. |
| G01 | PASS | Lobby, Kampf, Rollback, Voice und Rejoin | Vier Prozesse. Gast direkt, Gast und Zuschauer über Relay sowie TCP-Referenz. Abgleich von Tick, Sieger und Endwerten. |
| G02 | PASS | Regression und Abbruch | Host- und Join-Abbruch, Neustart, LAN, EPOST14, bisheriger TLS-Relay, Einzelspielertests und dedizierter Server lokal geprüft. |
| G03 | PASS | Sprachdaten mit langsamem Gast | 410 ms Gastpause und zusätzlicher Spielverkehr. KRB verwirft 16 verspätete Frames im Mischtest und 128 im TCP-Test. Synthetische Daten, kein Hörtest. |
| L01 | PASS | 100 Zyklen und fünf Minuten gemäß geänderter Vorgabe | 300,001 s mit vier Gästen, 28 Messungen mit 219 Handles. Peak-RSS 21.786.624 Byte. Ende ohne Räume, Tickets und aktive Verbindungen. Lauf vor der letzten Durchsatzkorrektur unterhalb der Quoten. Kurztests und Race-Detector danach bestanden. |
| L02 | BLOCKED | Neustart, WLAN-Wechsel, Ablauf und Wiederaufnahme | Broker-Neustart, Ablauf, Abbruch, erneuter Beitritt und Datenaustausch lokal geprüft. Physischer WLAN-Wechsel und NAT-Wechsel im Feld offen. |
| W01 | BLOCKED | Zwei Anschlüsse, externer Broker und Sprachchat | Keine zwei unabhängigen Anschlüsse und kein freigegebener öffentlicher Testbroker verfügbar. Keine Internetfreigabe. |

## Nachprüfung des Firmenrundgangs

Der abschließende Build erweitert die vorherigen 974 Prüfungen um sieben erfolgreiche Kontrollen einschließlich zweier Spielbilder. Der KR-Build und die frische Installation bestanden je 981 Prüfungen. Die Netzwerkversuche erfolgten vor dieser abschließenden UI-Korrektur.

Der Tresor in der alten Konzernzentrale zahlt von 00:00 bis 05:59 Uhr 50 € Nachtschichtzulage. Ab 06:00 Uhr nennt er das Zeitfenster. Eine zweite Auszahlung direkt nach der ersten ist ausgeschlossen. Die gelbe Aktion reagiert auf Enter, Nummernblock-Enter und Mausklick. In der Testkopie wurde für alle 100 Stationen geprüft, dass eine Rückmeldung oder ein Bereichswechsel erfolgt. Die Rückmeldungen sind in allen 20 Sprachvarianten vorhanden.

## Spielanleitungen 1.9.0

Alle 20 Sprachvarianten liegen als PDF und Textfassung vor. Je PDF sind 704 Seiten, 4.765 interne Links und 7.563 Textsegmente geprüft. Neue Kapitel auf Seite 699 bis 704. Die älteren Abbildungen wurden für unveränderte Spielbereiche erneut verwendet. Die neuen und geänderten Ansichten wurden aus dem 1.9.0-Build gerendert.
