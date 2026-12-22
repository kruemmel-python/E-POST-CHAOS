# Freitag – Jetzt eskaliert die ganze Welt!

[Tastenübersicht in 20 Sprachvarianten](Online210.html) · [Dauer-WM](DauerWM210.md)

## Mitspielen

1. **F5 → P** öffnet die öffentlichen Räume. **F1** zeigt die Schnellhilfe. Falls die Liste noch keinen Vermittler hat, kopiere die vom Betreiber mitgeteilte Adresse einschließlich Port und drücke **B**. Mit **Tab** wechselst du den Vermittler. Ein Vermittler führt seine eigene Liste. Eine feste Spieler-IP oder eine Routerfreigabe beim Spieler ist dafür nicht nötig.
2. **F6** lädt die Liste neu. **Q** sucht einen offenen Raum nach der Spielstärke aus dem lokalen Profil. Mit **↑ ↓** und **Enter** wählst du selbst. Ein Stern beim Namen markiert einen Favoriten, ein Stern vor der Belegung ein Passwort. Der Zeitwert neben der Spielstärke betrifft die Abfrage des Vermittlers.
3. **Z** wechselt zwischen Zuschauen und Mitspielen. Zuschauer benutzen Relay. **R** lässt direkte Verbindungen zu, wenn beide Spieler zugestimmt haben. Dabei sehen beide Gegenstellen die jeweiligen IP-Adressen. Der Vermittler kennt deine Adresse auch bei Relay.
4. **F** markiert den gewählten Namen als Favoriten. **N** filtert nach diesen Namen. Die Liste ist lokal. Namen sind nicht verifiziert. Vergleiche bei privaten Verabredungen den Kurzcode über einen vertrauten Kanal.

## Einladen

- **D** öffnet die Leitstelle. Lege vor der Veröffentlichung mit **N** einen öffentlichen Anzeigenamen und bei Bedarf mit **P** ein Raumkennwort fest. Verwende ein eigenes Spielkennwort. Zurück zur Verbindung und dann wieder **P**.
- **H** veröffentlicht den Raum auf dem gewählten Vermittler. **K** erstellt einen privaten Raum. Als Host kopierst du den Kurzcode mit **C**. Teile ihn vertraulich. Gäste wählen denselben Vermittler und fügen den Code mit **V** im Raumverzeichnis ein. Nach Ablauf des Raums muss die Gruppe einen neuen Code verwenden.
- **D → Y** steuert die Übergabe an einen Ersatzhost. Ein geeigneter verbundener Mitspieler muss verfügbar sein. Prüfe bei einem Verbindungsabbruch die Anzeige zur Wiederverbindung, bevor du den Raum verlässt.

## Fernsehen, WM und Firmenentscheidungen

Wenn alle Gäste Zuschauer sind, startet der Host mit **F7** die Übertragung, mit **7** die Dauer-WM oder mit **8** eine gemeinsame Firmenschicht. Die Schicht läuft unabhängig von privaten Spielständen. Mit **7**, **8** und **9** stimmen Zuschauer für Kaffee, Personal oder Maschinen. Die Firma rechnet alle 15 Sekunden ab. Ausgaben hängen von Budget und Kapazität ab.

**F5 → W** öffnet die zuletzt empfangene Weltrangliste. Die Wertung stammt von einem entsprechend eingerichteten Saisonserver. Der Raumvermittler führt keine eigene Weltrangliste.

## Dienst für eine Gruppe einrichten

Der Broker braucht einen erreichbaren DNS-Namen und ein passendes Zertifikat. Ein Betreiber kann eine UTF-8-Datei namens **KRVN-Broker.txt** neben die Spiel-EXE legen. Jede Zeile enthält einen Dienstnamen mit Port oder eine Adresse wie **[::1]:47935** für einen rein lokalen Test. Verteile nur geprüfte Endpunkte. Mit **B** gespeicherte Adressen im Profil haben Vorrang. Insgesamt sind 16 Einträge möglich.

Öffentliche Räume sind auf dem gemeinsamen Vermittler sichtbar, solange die Sitzung besteht. Das Spiel liefert keine Zugangsdaten zu einem zentral betriebenen Internetdienst mit. Der klassische private Einladungsweg bleibt verfügbar.

Mehr zum automatischen Sender in [Dauer-WM](DauerWM210.md).
