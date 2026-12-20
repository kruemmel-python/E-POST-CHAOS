# Gemeinsame Geschäftsführung

Öffne in E-POST CHAOS die Konzernzentrale, starte unter Szenarien **Gemeinsame Geschäftsführung** und lasse die Zentrale geöffnet. Die Firma läuft auf dem Spielrechner. Andere Personen arbeiten über den Browser mit. Jeder sieht alle 19 übertragenen Bereiche. Für eine unabhängige Firma mit eigenem Server gibt es den [Dauerbetrieb](Wirtschaft170.md).

## Lokal ausprobieren

Starte im Projektordner mit Python ab 3.10 den Dienst. Das Argument ist der Ordner des aktiven Spielstands, in dem das Spiel die Datei `Vorstand.txt` erzeugt.

```powershell
py -3 Online/Vorstand.py "C:\Spiele\Mein Profil"
```

Öffne [den Vorstand](http://127.0.0.1:8160/) und gib einen der neun beim Start ausgegebenen Schlüssel ein. Mehrere Rollen können in separaten Tabs arbeiten. Der Dienst erzeugt bei jedem Neustart neue Schlüssel.

| Schlüssel | Änderbare Bereiche |
|---|---|
| Geschäftsführung | Alle freigegebenen Bereiche |
| Finanzen | Finanzen, Investitionen, Standorte, Konkurrenz, Zukunftsfonds, Weltmarkt |
| IT | KR Research Labs |
| Forschung | Forschung und KR Research Labs |
| Logistik | Aufträge, Fuhrpark, Standorte |
| Sport | Betriebssport |
| Betriebsrat | Betriebsrat |
| Produktion | Aufträge, Fuhrpark, Forschung, Kaffee |
| Personal | Personal, Privatleben, Betriebsrat |

Wähle oben den Bereich und bestätige eine Aktion mit den Pfeiltasten auf dem Bildschirm. Ihre Bedeutung entspricht Links und Rechts im Spiel. Die Anzeige aktualisiert sich alle drei Sekunden. Das Spiel prüft den Auftrag mit den dann aktuellen Daten und dem verfügbaren Geld. Kontrolliere das Ergebnis, bevor du den nächsten Beschluss fasst. Sprecht euch beim Wechsel der ausgewählten Person ab. Der Dienst überspringt keine wartenden Aufträge. Wenn die Spielansicht seit über 20 Sekunden ausbleibt, nimmt der Dienst keine neuen Aufträge an.

## Im privaten Netz

Verwende ein für den Hostnamen gültiges TLS-Zertifikat und den dazugehörigen privaten Schlüssel. Ersetze die Beispieladresse durch die LAN-Adresse des Spielrechners.

```powershell
py -3 Online/Vorstand.py "C:\Spiele\Mein Profil" --host 192.168.1.25 --port 8160 --cert zertifikat.pem --key schluessel.pem
```

Mitspieler öffnen im Browser die HTTPS-Adresse mit dem passenden Hostnamen und Port. Gib nur den jeweiligen Rollenschlüssel über einen geschützten Kanal weiter. Der Dienst ist für eine private Runde im vertrauenswürdigen LAN oder VPN gedacht. Beende ihn mit Strg+C. Das Spiel speichert die Firma wie gewohnt.
