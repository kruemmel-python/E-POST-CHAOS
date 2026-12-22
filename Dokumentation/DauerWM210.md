# WM-Sender und gemeinsame Firma

## Als Zuschauer einsteigen

Öffne **F5 → P**, stelle die Rolle auf **Zuschauen** und aktualisiere die Liste. Wähle **TV-WM** oder den Namen eines anderen Veranstalters. Der Gastgeber muss den gleichen Vermittler verwenden. Ein Beitritt ist während des Wettkampfs möglich. **7**, **8** und **9** stimmen für die nächste Arena, **1** oder **2** tippen den Sieger vor Ablauf der ersten Halbzeit, **J** jubelt, **C** schaltet zum Tribünenkanal.

## Manuell veranstalten

Veröffentliche über **F5 → P** einen Raum. Gäste wählen Zuschauerplätze. Im Verbindungsmenü startet **7** die Dauer-WM. Es gibt 150 Gruppenspiele und 31 K.-o.-Spiele. Nach dem Finale startet die nächste WM mit Anzeige des vorigen Siegers. **F7** startet weiterhin die einmalige Serie der 100 Kampfmodi.

**8** eröffnet stattdessen eine gemeinsame Firmenschicht. Der Host steuert die Abrechnung. Die Gruppe entscheidet alle 15 Sekunden über Kaffee (7), Neueinstellungen (8) oder Maschinen (9). Pro Teilnehmer zählt die letzte Stimme. Bei Gleichstand gewinnt die niedrigere Taste. Wenn Geld fehlt, eine Grenze erreicht ist oder niemand abgestimmt hat, läuft die Produktion ohne Kauf. Mehr Personal erhöht den Durchsatz, sofern die Maschinen reichen. Kaffee verbessert die Moral. Löhne und Betriebskosten fallen auch bei niedrigem Durchsatz an.

Die Schicht übernimmt beim Start fünf Ausgangswerte der Firma des Gastgebers. Die gemeinsame Bilanz und die Produktion gelten bis zum Ende der Sitzung. Die privaten Spielstände bleiben unverändert. **Esc** öffnet für Zuschauer die Verbindungseinstellungen. Beim Host endet die Schicht.

## Automatischer WM-Sender

Ein Veranstalter kann den grafischen Spielclient unter einem eigenen Windows-Benutzerkonto starten. Er benötigt eine aktive Desktopsitzung, die vollständige Spielinstallation und einen erreichbaren KRVN-2.0-Vermittler mit vertrauenswürdigem Zertifikat. Standby unterbricht den Sendebetrieb.

```powershell
$env:EPOST_WM_AUTO = '1'
./EPostChaos.exe
```

Der Client nutzt die erste gespeicherte Vermittleradresse. Alternativ gibt die Umgebungsvariable `EPOST_KRVN_BROKER` die Adresse mit Port vor. Der Raum heißt TV-WM und arbeitet im Relay-Modus. Alle Plätze sind für Zuschauer vorgesehen. Nach Ablauf der Raumlaufzeit oder Verbindungsverlust meldet sich der laufende Client erneut an. Die offene Begegnung beginnt von vorn. Bereits beendete WM-Spiele bleiben im Arbeitsspeicher erhalten. Zuschauer suchen den neuen Raum erneut. **Esc** beendet den Marathon. Ein Prozessneustart beginnt mit der ersten Gruppe.

## Internationale Wertung

Starte einen dedizierten Server mit **--rangliste** und **--saison**. Weitere betreute regionale Saisondateien können jeweils per **--welt** eingebunden werden. Die zugehörigen Schlüssel bleiben ausschließlich auf gesicherten Servern. Der Betreiber stellt die Dateien etwa über schreibgeschützte Verzeichnisse bereit. Nur gleichnamige Saisons werden zusammengeführt. Jede Region darf nur einmal enthalten sein. Spiele mit demselben Saisonprofil zählen zusammen. Eine geänderte Datei wird frühestens nach fünf Sekunden erneut eingelesen. Fehlerhafte Aktualisierungen ersetzen keinen zuvor geprüften Stand. Neu verbundene Spieler sehen die besten acht Einträge in der Saisonansicht. **W** zeigt nach dem Trennen im Verbindungsmenü die zuletzt empfangene Tabelle bis zum Programmende. Der jeweilige Serverbetreiber bestimmt die beteiligten Regionen. KI-Ausstellungen zählen nicht zur menschlichen Saison.
