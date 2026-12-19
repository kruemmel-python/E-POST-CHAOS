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

### Gemeinsam in den Raum

Mit **F5** erreichst du das Online-Menü. Über **L** oder die **Leertaste** öffnest du vor dem Beitritt den Serverbrowser und danach die Raumübersicht. **Esc** führt jeweils eine Ebene zurück.

| Aufgabe | So geht es |
| --- | --- |
| Lokale und entfernte Spieler mischen | Am Host weitere Tastaturen oder Gamepads zuerst zuweisen. Gäste besetzen nur freie oder KI-Plätze auf P2 bis P4. Auf jedem Gast-PC spielt eine Person. |
| Privaten Raum einrichten | **H** startet den Host privat. Teile die Einladung nur mit deiner Gruppe. |
| LAN-Raum freigeben | Als Host im Schichtplan **F5 → L → P** und die Warnung mit **P** bestätigen. Ein weiteres **P** schließt den freien Zugang. Bereits verbundene PCs bleiben im Raum. |
| Im LAN suchen | **F5 → L**, mit **↑ ↓** auswählen, **Enter** drücken und den Fingerabdruck mit dem Host vergleichen. |
| Freunde speichern | **F** speichert die ausgewählte IPv4-Adresse. Im Browser übernimmt **N** einen kurzen Spitznamen aus der Zwischenablage. **Tab** wechselt zwischen LAN und Freunden, **Entf** entfernt einen Favoriten. |
| Zuschauen | Vor dem Beitritt mit **Z** auf „Zuschauen“ stellen. Zwei Plätze auf der Tribüne bleiben auch bei voller Besetzung frei. Die Tribüne sieht das Spiel und die Raumübersicht. Eingaben, Abstimmungen und Sprache sind dort abgeschaltet. |

**Wichtig bei der Freigabe.** LAN-Räume senden im Schichtplan über UDP-Port `47932` eine lokale Anzeige mit Modus, Arena und freien Spielerplätzen. Die Anzeige enthält weder Code noch Fingerabdruck. Während der Freigabe kann **jeder mit Netzwerkzugang zum Host** ohne Code beitreten. Nutze das nur in einem vertrauten Netz. Der Serverbrowser selbst sendet keine Suchanfragen. In getrennten WLANs, Gastnetzen und vielen VPNs funktioniert die automatische Suche eventuell nicht. In diesem Fall hilft eine private Einladung.

Bis zu 20 Adressen und lokale Spitznamen liegen in `Kontakte.txt` neben dem Stempelpass. Das ist eine Favoritenliste ohne Konten und Präsenzstatus. Für private Räume brauchst du weiterhin den aktuellen Code oder eine Einladung. Die gespeicherte Adresse bestätigt keine Identität.

### Figuren, Start und Abstimmung

Die Übersicht **F5 → L** zeigt die gewählten Figuren, den Status pro Platz und die letzte gemessene Hin- und Rücklaufzeit zum Host in Millisekunden. Über 150 ms erscheint die Zeit rot. Die Messung umfasst die Verarbeitung auf beiden PCs und ersetzt keine Messung der gesamten Eingabeverzögerung.

- **R** schaltet beim Host die Bereitpflicht ein. Gäste melden sich im Raum mit **R** oder **Enter** bereit. Figurenwechsel und Rundenstart löschen die Bereitschaft. Solo-, Pokal- und reine KI-Runden bleiben auch mit Gästen startbar.
- **Q** und **E** oder **Tab** wechseln die Stimme durch alle Arenen und die Enthaltung. Jeder angeschlossene Spieler-PC hat eine Stimme. Beim Host übernimmt **Enter** in der Übersicht den eindeutigen Sieger. Bei Gleichstand bleibt die bisherige Arena gewählt.
- **Esc** zweimal bringt den Host zum Schichtplan zurück. Dort startet **Enter** die Runde. Die eigentliche Arena kann vom Modus vorgegeben sein.
- Der Host steuert Pause, Revanche und Wiederholung. Bei **Einarbeitung**, **Express-Check**, **Karriere**, **Dauerschicht**, **Firmenpokal** und beim Computerstart über **F6** schauen Gäste zu. Der Stempelpass wertet nur menschliche Spieler am Host-PC aus.

### Abbruch und Wiederverbindung

Bei einem Verbindungsabbruch während einer aktiv gespielten Runde übernimmt die KI. Für zwölf Sekunden hält der Host den Platz derselben Runde für die Wiederverbindung frei. Das Spiel versucht bis zu dreimal, den zuvor bestätigten Host zu erreichen. Der Zugangsschlüssel bleibt im Arbeitsspeicher. **Esc** bricht ab. Dauert die Unterbrechung länger, wartet ihr auf den nächsten Schichtplan und tretet erneut bei.

Mit **F5 → Verlassen** steigst du bewusst aus. Der Host beendet die Sitzung mit **F5 → Raum schließen**. Beim Ausstieg gibt es keine automatische Rückkehr. Ein Ausfall des Hosts beendet den Raum.

### Stummschalten, sperren und melden

Wähle unter **F5 → L** mit **← →** einen Platz. **S** schaltet die Stimme für dich stumm. Der Host kann mit **B** und einer zweiten Bestätigung die Netzwerkadresse des Platzes für die aktuelle Sitzung sperren. **7** und **8** wählen die beiden Tribünenplätze zum Sperren. Eine Sperre gilt für alle Verbindungen derselben IP, auch bei gemeinsamem Internetzugang oder Relay. Der Host kann den Raum schließen und mit einer neuen privaten Einladung starten.

**M** schreibt einen lokalen Eintrag in `Meldungen.txt` neben dem Spielstand. Er enthält Uhrzeit in UTC, Platz, Figur, Modus, Arena, Szene und Frame. Ergänze vor einer Weitergabe selbst, was passiert ist. Das Spiel sendet keine Meldung an Dritte und speichert darin weder Sprachaufnahmen noch Einladungen oder IP-Adressen.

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

Jeder Spieler-PC hat eine gemeinsame Sprechtaste. In der Pause bleibt der Raumkanal aktiv. Die Tribüne hat keinen Sprachchat. Der Host vermittelt die Sprachdaten. Über **F5 → L** wählst du mit **← →** einen Platz und passt mit **↑ ↓** die einzelne Stimme in Zehnerschritten an. **T** wechselt zwischen Raum- und Teamkanal. Sobald eine Seite den Teamkanal nutzt, hören sich beide nur in derselben Mannschaft im Schichtduell, Paket-Raubzug, Büro-Fußball oder Kollegen-Kombo. Außerhalb dieser Teamspiele pausiert der Teamkanal.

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
| Gast kann nur zuschauen | Im Schichtplan als Spieler statt Zuschauer beitreten und einen gemeinsamen Modus mit **Enter** starten. |
| Am Gast-PC reagiert die falsche Tastatur | Unabhängig von der Platznummer die Belegung für Tastatur 1 verwenden. |
| Mikrofon fehlt | Gerät anschließen, in den Einstellungen **F5** drücken und die Auswahl prüfen. Bei Bedarf in Windows den Mikrofonzugriff für Desktop-Apps prüfen. |
| Sprache löst zu selten oder zu oft aus | Den lokalen Test starten. Bei leiser Stimme die Empfindlichkeit erhöhen, bei Störgeräuschen senken. |
| Effekte hörbar, Stimmen stumm | **F9**, Stimmenlautstärke und individuelle Stummschaltung prüfen. **M** und **V** steuern Spielton und Durchsagen separat. |

## Betriebsrat

Alle PCs brauchen Protokoll 8 und eine neue Einladung. Die TLS- und Fingerabdruckprüfung bleibt bestehen.
Wer im Feierabend, Schichtduell oder der Chefvisite sein letztes Leben verliert, darf mit den eigenen Tasten reagieren.
Angriff applaudiert. Spezial, Sprung, Ladeschlag und Block wählen vier feste Sprüche. Links oder rechts ändert die Stimme für die nächste Standardarena.
Es gilt eine Reaktion pro Person in 180 Spielschritten und insgesamt eine in 65 Schritten. Der Host prüft Platz, Runde und Aktionsnummer.
F3 oder Y übernimmt am Ende einen Vorschlag. Bei Gleichstand wechselt jede Betätigung zum nächsten Spitzenreiter.
Enter bleibt die sofortige Revanche. Unter **O → Effekte → Betriebsrat** schaltest du Reaktionen lokal aus.

Die geteilte lokale Akte gilt für die hier spielenden Menschen. Gastgeräte erhalten keine Akten, Profile oder Sprachaufnahmen für die Statistik.

## Optionales Relay für private Gruppen

Die [Vermittlung](../Online/Relay.py) ist ein separat gestartetes Python-Programm. Sie benötigt Python 3.11 oder neuer mit TLS 1.3 und keine zusätzlichen Pakete. Es gibt keinen zentralen Dienst. Ein Gruppenmitglied betreibt für **einen Raum** einen erreichbaren Server mit gültigem TLS-Zertifikat und privatem Schlüssel. Der Host-PC und die Gast-PCs verbinden sich ausgehend dorthin. Die Spielverbindung mit dem Fingerabdruck des Hosts bleibt im Tunnel erhalten.

1. Erzeuge auf dem Server in einem geschützten Verzeichnis neue Zugänge und starte den Dienst. Die Bindeadresse muss zum Server passen. Erlaube eingehendes TCP auf Port `47933` nur für eure Gruppe. Ohne `--bind` lauscht das Programm ausschließlich lokal.

   ```powershell
   python Online/Relay.py zugang Raum
   python Online/Relay.py dienst Raum fullchain.pem privkey.pem --bind 0.0.0.0
   ```

2. Übermittle dem Host vertraulich nur `Host.txt`, den Gästen jeweils nur `Gast.txt`. Der private Zertifikatsschlüssel bleibt auf dem Server. Verwende den zum Zertifikat passenden Servernamen anstelle von `relay.example.org`. Bei einer privaten Zertifizierungsstelle gib zusätzlich `--ca ca.pem` an.
3. Der Host startet seine Brücke und öffnet im Spiel mit **F5 → H** einen privaten Raum. **K** kopiert eine spezielle Einladung mit Ziel `127.0.0.1` und dem Fingerabdruck des Hosts. Teile sie nur mit den Gästen.

   ```powershell
   python Online/Relay.py host relay.example.org Host.txt
   ```

4. Auf jedem Gast-PC muss TCP-Port `47931` lokal frei sein. Starte die Gast-Brücke, lasse sie laufen und tritt im Spiel mit **F5 → Strg + V → Enter** über die Relay-Einladung bei.

   ```powershell
   python Online/Relay.py gast relay.example.org Gast.txt
   ```

5. Nach der Runde beendest du die Brücken und den Dienst mit **Strg + C**. Bewahre die Zugangsdateien außerhalb von Quellcode, Cloud-Ordnern und Release-Paketen auf. Starte für eine neue Gruppe einen neuen Dienst mit frischen Zugangsdateien. Bei einer kompromittierten Datei beende den Dienst sofort.

Die Vermittlung koppelt maximal fünf Gastverbindungen an das lokale Spiel des Hosts. Der Betreiber sieht Netzwerkadressen, Zeit und Datenvolumen. Beim Host erscheinen alle vermittelten Gäste unter derselben lokalen Adresse. Eine IP-Sperre kann deshalb alle über diese Brücke trennen. Die LAN-Suche wird nicht weitergeleitet.

Zum lokalen Prüfen auf einem Entwicklungs-PC mit OpenSSL und Python dient `python Online/Relaytest.py`. Mit `--spiel .\EPostChaos.exe` laufen zusätzlich integrierte Spielprozesse über die Brücke. Dabei werden nur Loopback-Adressen verwendet.
