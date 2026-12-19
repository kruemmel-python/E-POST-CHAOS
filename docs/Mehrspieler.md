[← Zurück zu E-POST CHAOS](../README.md) · [Spielanleitung](../Spielanleitung.pdf)

# Mehrspieler und Sprachchat

Zwei Personen können sich eine Tastatur teilen. Für eine Runde zu viert könnt ihr zusätzliche Gamepads anschließen oder bis zu drei weitere PCs über das Netzwerk verbinden. Insgesamt stehen vier Plätze zur Verfügung.

## An einem PC

1. Wähle im Schichtplan mit **←** und **→** einen Platz aus.
2. Drücke die **Leertaste**, bis das gewünschte Gerät, **Computer** oder **Aus** erscheint. Mit der Maus kannst du die Pfeile neben dem Gerätenamen verwenden.
3. Wähle mit **↑** und **↓** eine Figur oder klicke auf ihr Porträt.
4. Öffne mit **F2** die Spielregeln. **Enter** bringt dich zurück zum Schichtplan. Ein zweites **Enter** startet die Runde.

![Schichtplan mit Ralf auf Tastatur 1, Torsten als Computergegner und zwei freien Plätzen](images/schichtplan.png)

Für ein gemeinsames Spiel gegen den Chef wählt ihr **Chefvisite**. Beim **Schichtduell** gehören P1 und P3 zusammen, ebenso P2 und P4.

### Tasten anpassen

Öffne mit **F12** die Tastenbelegung im Schichtplan oder in der Pause. Wähle ein Feld und drücke die gewünschte Taste. Bei einer Doppelbelegung tauschen die Aktionen ihre Tasten. Die beiden Tastaturplätze haben eigene Kampftasten. Alle Gamepads teilen sich eine Belegung. Stick und Steuerkreuz bleiben fest belegt. Die Kürzel für Menüs und Training sind reserviert.

**F2** speichert. **Entf** lädt die Standardtasten zur Bestätigung. **Esc** bricht die aktuelle Eingabe ab oder verwirft den Entwurf. Mit **F1** siehst du die gespeicherten Kampftasten.

## Über mehrere PCs

> [!IMPORTANT]
> TLS 1.3 schützt den Verbindungsaufbau und die Übertragung von Raumcode, Spiel und Sprache. Der Host verarbeitet alle Stimmen. Verwendet ein vertrauenswürdiges LAN oder ein gemeinsames privates VPN. Teilt Adresse und Raumcode nur mit euren Mitspielern.

Alle PCs sollten dieselbe Spielversion verwenden. Der Host benötigt eine für die Gäste erreichbare IPv4-Adresse und TCP-Port `47931`. Das Spiel öffnet keine Routerfreigaben und ändert keine Firewallregeln.

### Als Host

1. Stelle die vorgesehenen Gastplätze P2 bis P4 auf **Aus** oder **Computer**.
2. Öffne mit **F5** das Online-Menü und drücke **H**. Bei mehreren IPv4-Adressen wähle die des gemeinsamen Netzes.
3. Mit → wählst du die Adresse. **C** kopiert die Einladung samt Ziel, Port, Code und SHA-256-Fingerabdruck. Teile sie vertraulich und entferne sie anschließend aus deiner Zwischenablage. Kehre mit **Esc** in den Schichtplan zurück. Der Raum bleibt geöffnet.
4. Warte, bis alle Gäste ihre Figur gewählt haben. Stelle mit **F2** die Regeln ein und starte die Partie im Schichtplan mit **Enter**.

### Als Gast

1. Öffne **F5** und füge die vertraulich erhaltene Einladung mit **Strg + V** ein. Prüfe die angezeigte IPv4 und drücke Enter. Bei einem neuen Raum brauchst du eine neue Einladung.
2. Alternativ drückst du **B**, gibst die IPv4 und den Raumcode jeweils mit Enter ein. Vergleiche alle 64 Zeichen des angezeigten Fingerabdrucks über einen unabhängigen Kanal mit dem Host. Nur bei vollständiger Übereinstimmung mit **J** bestätigen, sonst Esc. Nach fünf Fehlversuchen sperrt der Raum weitere Anmeldungen bis der älteste Versuch 30 Sekunden zurückliegt.
3. Wähle deine Figur über die Porträtleiste oder mit **↑** und **↓**. Auch auf P2, P3 oder P4 verwendest du an deinem PC **Tastatur 1** oder **Gamepad 1**.

Der Host steuert Pause, Revanche und Wiederholung. Bei **Einarbeitung**, **Express-Check**, **Karriere**, **Dauerschicht** und beim Computerstart über **F6** schauen Gäste zu. Der Stempelpass wertet nur menschliche Spieler am Host-PC aus.

Als Gast steigst du über **F5 → Verlassen** aus. In einer laufenden Partie übernimmt der Computer deinen Platz. Für den Wiedereinstieg wartet ihr auf den Schichtplan. Der Host beendet die Sitzung mit **F5 → Raum schließen**.

## Headset einrichten

Öffne mit **O** die Einstellungen. Klicke unter **Headset** auf die Geräte für Ausgabe und Aufnahme. **Windows-Standard** folgt der jeweiligen Systemauswahl. **F5** aktualisiert in diesem Menü die Geräteliste.

![Lokaler Mikrofontest mit erkanntem Sprachsignal und Pegelanzeige](images/headset.png)

| Taste in den Einstellungen | Funktion |
| --- | --- |
| **K** | Zwei Testtöne über das ausgewählte Ausgabegerät abspielen |
| **T** | Sprachaktivierung bis zu sechs Sekunden lang prüfen oder den Test vorzeitig beenden |
| **P** | Die erkannten Abschnitte lokal anhören |
| **Tab** | Zwischen Headset und Spieloptionen wechseln |
| **F2** | Änderungen speichern |
| **Esc** | Auswahl schließen oder Änderungen verwerfen |

Der Test funktioniert offline. Während der Einstellungen pausiert dein Sprachchat. Die Probe bleibt im Arbeitsspeicher und wird beim Schließen des Menüs gelöscht. Das ausgewählte Ausgabegerät spielt Stimmen, Musik und Effekte ab. Windows-Durchsagen verwenden die Windows-Standardausgabe.

## Im Raum sprechen

Alle verbundenen PCs teilen sich einen Sprachkanal, auch beim Zuschauen und in der Pause. Jeder PC hat eine gemeinsame Sprechtaste.

| Bedienung | Wirkung |
| --- | --- |
| **C** oder **LT** halten | Sprechen mit der Standardbelegung. Loslassen schließt das Mikrofon. |
| **5** im Online-Menü | Zwischen Sprechtaste und automatischer Sprachaktivierung wechseln |
| **6** im Online-Menü | Empfindlichkeit niedrig, mittel oder hoch einstellen |
| **F9** | Sprachchat für den eigenen PC ein- oder ausschalten |
| **F10** | Stimmenlautstärke in vier Stufen ändern |
| Klick auf einen anderen Platz im Online-Menü | Diese Stimme für dich stummschalten oder wieder freigeben |

**AUTO / Mikrofon bereit** bedeutet, dass dein PC das Signal lokal prüft. **DU SENDEST** zeigt eine laufende Übertragung an. Auch andere Stimmen und laute Geräusche können die Automatik auslösen. Beim Fensterwechsel stoppt die Aufnahme. Bei der Rückkehr wird die Automatik wieder aktiv. Beim Verlassen des Raums kehrt das Spiel zur Sprechtaste zurück.

## Häufige Probleme

| Symptom | Was hilft |
| --- | --- |
| Raum nicht erreichbar | Spielversion, Adresse, Code und freie Plätze prüfen. Der Host muss im Schichtplan sein. `127.0.0.1` verbindet nur Instanzen auf demselben PC. |
| Gast kann nur zuschauen | Einen der fünf Mehrspielermodi wählen und mit **Enter** starten. |
| Am Gast-PC reagiert die falsche Tastatur | Unabhängig von der Platznummer die Belegung für Tastatur 1 verwenden. |
| Mikrofon fehlt | Gerät anschließen, in den Einstellungen **F5** drücken und die Auswahl prüfen. Bei Bedarf in Windows den Mikrofonzugriff für Desktop-Apps prüfen. |
| Sprache löst zu selten oder zu oft aus | Den lokalen Test starten. Bei leiser Stimme die Empfindlichkeit erhöhen, bei Störgeräuschen senken. |
| Effekte hörbar, Stimmen stumm | **F9**, Stimmenlautstärke und individuelle Stummschaltung prüfen. **M** und **V** steuern Spielton und Durchsagen separat. |

## Betriebsrat ab Version 0.9.0

Alle PCs brauchen Protokoll 7 und eine neue Einladung. Die TLS- und Fingerabdruckprüfung bleibt bestehen.
Wer im Feierabend, Schichtduell oder der Chefvisite sein letztes Leben verliert, darf mit den eigenen Tasten reagieren.
Angriff applaudiert. Spezial, Sprung, Ladeschlag und Block wählen vier feste Sprüche. Links oder rechts ändert die Stimme für die nächste Standardarena.
Es gilt eine Reaktion pro Person in 180 Spielschritten und insgesamt eine in 65 Schritten. Der Host prüft Platz, Runde und Aktionsnummer.
F3 oder Y übernimmt am Ende einen Vorschlag. Bei Gleichstand wechselt jede Betätigung zum nächsten Spitzenreiter.
Enter bleibt die sofortige Revanche. Unter **O → Effekte → Betriebsrat** schaltest du Reaktionen lokal aus.

Die geteilte lokale Akte gilt für die hier spielenden Menschen. Gastgeräte erhalten keine Akten, Profile oder Sprachaufnahmen für die Statistik.
