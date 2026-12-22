# Öffentlichen Vermittler bereitstellen

Wähle einen Server mit eigener Domain und gültiger Zertifikatskette. Aktualisiere die DNS-Einträge bei Adressänderungen. Der Dienst und das Spiel benötigen keine festen Adressen der Mitspieler. Direkte Verbindungen geben die Adressen der jeweiligen Gegenstellen preis. Relay bleibt die Voreinstellung.

## Server starten

Unter Linux mit systemd ab Version 247 liegen KrvnBroker und libkrvnbroker.so in /opt/krvn. Setze das Ausführungsrecht für den Broker. Lege fullchain.pem und privkey.pem in /etc/krvn mit eingeschränkten Leserechten ab. Die beiliegende krvn.service verwendet ein dynamisches Dienstkonto und liest die Zertifikate über systemd-Credentials. Kopiere die Unit nach /etc/systemd/system, lade mit systemctl daemon-reload neu und starte mit systemctl enable --now krvn.service. Prüfe journalctl -u krvn.service und READY. Starte den Dienst nach der Zertifikatserneuerung in einem Wartungsfenster neu. Laufende Räume gehen bei einem Neustart verloren.

Unter Windows starte KrvnBroker.exe im Verzeichnis der KrvnBrokerCore.dll mit den Parametern aus Broker.md. Gib am Betreiberstandort TCP und UDP 47935 für den Dienst frei, soweit vorgesehen. Bei gesperrtem UDP bleibt die TCP-Übertragung verfügbar. Verwende einen externen Testanschluss zur Prüfung der Erreichbarkeit.

## Spiel mit voreingestellter Liste verteilen

Starte Spielpaket.ps1 in PowerShell 7 mit -Spielordner für die entpackte Spielkopie und -Vermittler für die Liste aus DNS-Namen samt Port. Das Skript prüft je Adresse die TLS-Verbindung und den Zertifikatsnamen. Es prüft weder die Eigentümerschaft des Betreibers noch die KRVN-Spielprotokolle. Verifiziere die Gegenstelle separat durch einen Probelauf. Eine vorhandene Liste wird nicht überschrieben. In der Spielkopie liegt danach KRVN-Broker.txt. Gib weder private Schlüssel noch Testzertifikate weiter. F5 und P genügen dann für die Raumliste. Tab wechselt die Liste. Eigene Einträge im Spielerprofil haben Vorrang.

## Grenzen

Es gibt keine automatische Veröffentlichung auf fremden Diensten. Ein nicht erreichbarer Vermittler kann nicht durch eine neue Raumliste das laufende Spiel eines anderen Vermittlers übernehmen. Öffentliche Namen sind frei wählbar. Nutze für vertrauliche Spiele einen privaten Raum mit zusätzlichem Kennwort und einen separaten vertraulichen Weg zur Weitergabe des Kurzcodes.
