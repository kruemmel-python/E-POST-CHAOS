# Öffentliche Räume ohne feste Spieler-IP

**Ursprünglicher Entwurf vor 2.1.0.** Den Stand der Umsetzung und die Grenzen erklären [KRVN 2.0](../KRVN/docs/Verzeichnis.md) und die [Spielintegration](../krvn_adapter/README.md). Version 2.0.0 verwendet für private Interneträume den [KRVN-Broker](../KRVN/docs/Broker.md). Der [experimentelle Branch](https://github.com/kruemmel-python/E-POST-CHAOS/tree/f952f23/krvn_adapter) tauscht pro Gast zwei kurzlebige Codes über einen privaten Kanal aus. Diese Codes enthalten Adressdaten und gehören nicht in öffentliche Raumlisten.

## Was Spieler sehen

1. **Online → Öffentlich → Raum eröffnen**. Modus, Sprache, freie Plätze, Zuschauer und optionales Passwort wählen.
2. **Raum finden**. Gäste sehen Titel, Spielversion, Region, Modus und Belegung. Ein Klick reserviert einen Platz. Wer privat spielen will, teilt einen kurzlebigen Raumcode.
3. **Verbindung** zeigt „Vermittelt“, „Direkt“ oder „Neu verbinden“. Öffentliche Spiele beginnen mit IP-Schutz über Relay. Direkte Verbindungen erfordern das Einverständnis beider Seiten, da beide die Gegenadresse erfahren. Zuschauer bleiben auf dem Relay.
4. Eine Person leitet die Simulation. Die Adresse dieses Rechners muss niemand eintippen. Scheidet die Leitung aus, übernimmt ein geeigneter Mitspieler nach bestätigtem Stand. Ohne gemeinsamen Stand pausiert die Partie für die Wiederverbindung.

## Technische Schritte

- Mehrere erreichbare Vermittler per DNS unter stabilen Dienstnamen bekannt machen. Die Serveradressen dürfen wechseln. Eigene Broker bleiben konfigurierbar. Ohne einen bekannten Treffpunkt oder einen externen Austausch von Einladungen können fremde Clients einander nicht zuverlässig finden.
- Am Broker eine moderierbare Raumliste mit kurzen Belegungsfristen, Versionsprüfung, Drosselung und Sperrfunktion ergänzen. Keine IPs, Verbindungscodes, Zugangsdaten oder privaten Stimmen in der Liste. Verbindungen authentisieren und verschlüsseln. Eintritt nur mit kurzlebigem, einmaligem Ticket für Raum, Rolle und Sitzung.
- Nach Freigabe den Kandidatenaustausch des Prototyps über den Vermittler führen. IPv6 und UDP-Pfade nach dem [ICE-Verfahren](https://www.rfc-editor.org/rfc/rfc8445.html) testen. [STUN](https://www.rfc-editor.org/rfc/rfc8489.html) hilft, die externe Zuordnung zu ermitteln. Bei restriktivem NAT oder gesperrtem UDP den vorhandenen KRVN-Relaypfad nutzen. [TURN](https://www.rfc-editor.org/rfc/rfc8656.html) ist eine standardisierte Alternative. KRVN ist kein TURN-Server.
- Die bestehende Sternstruktur für Kampf und Rückrechnung beibehalten. Bei Adresswechsel neue Pfade prüfen. Für Leitungswechsel Spielzustand und bestätigte Eingaben sichern, eine eindeutige Sitzungsnummer vergeben und abweichende Zustände erkennen. Sprachchat und TV-Zuschauer getrennt begrenzen.

## Abnahme vor Freigabe

Mit unabhängigen Anschlüssen und echten Endgeräten prüfen. Jeweils IPv4, IPv6, Heimrouter, Mobilfunk mit CGNAT, UDP-Sperre, WLAN-Wechsel, ausgeschalteten Vermittler und Host-Abbruch abdecken. Verbindungszeit, Direktquote, Datenvolumen und Latenz getrennt messen. Im Relay-Modus dürfen sich Gäste auch durch die Signalisierung keine direkten IPs mitteilen. Abgelaufene Einladungen, doppelte Beitritte und blockierte Nutzer abweisen. Nach einem Leitungswechsel müssen alle verbleibenden Clients denselben Spielstand bestätigen.
