[← Zurück zu E-POST CHAOS](../README.md) · [Spielanleitung](../Spielanleitung.pdf)

# Mehrspieler und Sprachchat

Zwei Personen können sich eine Tastatur teilen. Für eine Runde zu viert könnt ihr zusätzliche Gamepads anschließen oder bis zu drei weitere PCs über das Netzwerk verbinden. Im Schichtplan stehen vier Plätze zur Verfügung. Das Spielnetz bietet acht Regelvarianten für bis zu acht aktive Spieler-PCs. Bis zu 24 weitere PCs können zuschauen.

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

Alle PCs müssen Spielversion 1.5.2 mit Protokoll 13 verwenden. Lokale Filmdateien aus 1.0.0, 1.1.0, 1.2.0, 1.3.0 und 1.4.0 bleiben im Replay-Studio lesbar. Der Host benötigt eine für die Gäste erreichbare IPv4-Adresse und TCP-Port `47931`. Das Spiel öffnet keine Routerfreigaben und ändert keine Firewallregeln.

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
| Zuschauen | Vor dem Beitritt mit **Z** auf „Zuschauen“ stellen. 24 Plätze auf der Tribüne bleiben auch bei voller Besetzung frei. Die Tribüne sieht das Spiel und die Raumübersicht. Kampfeingaben und Abstimmungen sind abgeschaltet. Sprache ist nur nach Freigabe und eigener Zustimmung möglich. |

**Wichtig bei der Freigabe.** LAN-Räume senden im Schichtplan über UDP-Port `47932` eine lokale Anzeige mit Modus, Arena und freien Spielerplätzen. Die Anzeige enthält weder Code noch Fingerabdruck. Während der Freigabe kann **jeder mit Netzwerkzugang zum Host** ohne Raumcode beitreten. Ein zusätzliches Passwort bleibt wirksam. Nutze das nur in einem vertrauten Netz. Bei reiner LAN-Suche lauscht der Browser passiv. Nur nach Eingabe einer Vermittlungsadresse sendet er Suchanfragen an dieses Verzeichnis. In getrennten WLANs, Gastnetzen und vielen VPNs funktioniert die automatische Suche eventuell nicht. In diesem Fall hilft eine private Einladung.

Bis zu 20 Adressen und lokale Spitznamen liegen in `Kontakte.txt` neben dem Stempelpass. Das ist eine Favoritenliste ohne Konten und Präsenzstatus. Für private Räume brauchst du weiterhin den aktuellen Code oder eine Einladung. Die gespeicherte Adresse bestätigt keine Identität.

### Figuren, Start und Abstimmung

Die Übersicht **F5 → L** zeigt die gewählten Figuren, den Status pro Platz und die letzte gemessene Hin- und Rücklaufzeit zum Host in Millisekunden. Über 150 ms erscheint die Zeit rot. Die Messung umfasst die Verarbeitung auf beiden PCs und ersetzt keine Messung der gesamten Eingabeverzögerung.

- **R** schaltet beim Host die Bereitpflicht ein. Gäste melden sich im Raum mit **R** oder **Enter** bereit. Figurenwechsel und Rundenstart löschen die Bereitschaft. Solo- und reine KI-Runden bleiben auch mit Gästen startbar.
- **Q** und **E** oder **Tab** wechseln die Stimme durch alle Arenen und die Enthaltung. Jeder angeschlossene Spieler-PC hat eine Stimme. Beim Host übernimmt **Enter** in der Übersicht den eindeutigen Sieger. Bei Gleichstand bleibt die bisherige Arena gewählt.
- **Esc** zweimal bringt den Host zum Schichtplan zurück. Dort startet **Enter** die Runde. Die eigentliche Arena kann vom Modus vorgegeben sein.
- Der Host steuert Pause, Revanche und Wiederholung. Bei **Einarbeitung**, **Express-Check**, **Karriere**, **Dauerschicht** und beim Computerstart über **F6** schauen Gäste zu. Der Stempelpass wertet nur menschliche Spieler am Host-PC aus.

### Abbruch und Wiederverbindung

Bei einem Verbindungsabbruch während einer aktiv gespielten Runde übernimmt die KI. Für zwanzig Sekunden hält der Host den Platz derselben Runde für die Wiederverbindung frei. Das Spiel versucht bis zu fünfmal, den zuvor bestätigten Host zu erreichen. Der Zugangsschlüssel bleibt im Arbeitsspeicher. **Esc** bricht ab. Dauert die Unterbrechung länger, wartet ihr auf den nächsten Schichtplan und tretet erneut bei.

Mit **F5 → Verlassen** steigst du bewusst aus. Der Host beendet die Sitzung mit **F5 → Raum schließen**. Beim Ausstieg gibt es keine automatische Rückkehr. Bei einem unerwarteten Ausfall kann ein zuvor vereinbarter Ersatzhost übernehmen.

### Stummschalten, sperren und melden

Wähle unter **F5 → L** mit **← →** einen Platz. **S** schaltet die Stimme für dich stumm. Der Host kann mit **B** und einer zweiten Bestätigung die Netzwerkadresse des Platzes für die aktuelle Sitzung sperren. Für alle 24 Zuschauerplätze öffnet **F5 → D → V → U** die Tribüne. Mit **Pfeiltasten** wählst du einen Platz, **B** sperrt ihn nach erneuter Bestätigung. Eine Sperre gilt für alle Verbindungen derselben IP, auch bei gemeinsamem Internetzugang oder Relay. Der Host kann den Raum schließen und mit einer neuen privaten Einladung starten.

**M** schreibt einen lokalen Eintrag in `Meldungen.txt` neben dem Spielstand. Er enthält Uhrzeit in UTC, Platz, Figur, Modus, Arena, Szene und Frame. Ergänze vor einer Weitergabe selbst, was passiert ist. Das Spiel sendet keine Meldung an Dritte und speichert darin weder Sprachaufnahmen noch Einladungen oder IP-Adressen.

## Spielnetz, Firmenwelt und Saison

Drücke **F5 → D → V** oder klicke in der Leitstelle auf die untere Leiste. Die obere Reihe des Spielnetzes enthält die wichtigsten Aktionen. **Tab** öffnet die Tabelle des verbundenen Saisonservers.

### Mit Freunden eine Partie finden

Im Serverbrowser startet und beendet **M** die automatische Suche. Mit **+ / −** stellst du die benötigten freien Plätze ein. **R** beschränkt die Suche auf den gewählten Modus, **A** auf die gewählte Arena, **8** auf Großkämpfe und **B** auf gespeicherte Adressen. **W** wechselt zwischen allen Phasen, Lobby und laufenden Partien. Der Treffer berücksichtigt auch die Verbindungsqualität der letzten 15 Minuten auf demselben PC. Die Messwerte stammen aus vorherigen Sitzungen und verschwinden mit dem Beenden des Spiels. Prüfe Adresse und Fingerabdruck. Mit **Enter** trittst du bei. Die Suche reserviert keine Plätze.

### Acht aktive Spieler

Im Großkampf laufen die Spielregeln in einem eigenen Acht-Spieler-Kern mit kompakten Bühnen und gemeinsamem Kampfsystem. Für vier Spieler bleiben die ausführlichen Rollenmechaniken, Story, Turnierduelle und alle 100 Modi im Schichtplan verfügbar.

| Modusnummer | Großkampf |
| --- | --- |
| 0 | Ausscheidung mit begrenzten Leben |
| 1 | K.-o.-Wertung auf Zeit |
| 2 | Teamkampf |
| 3 | Sammelwettbewerb |
| 46 | Kaffee ins eigene Lager bringen |
| 49 | Bohnen sammeln |
| 60 | Kampf mit Zeitlupenphasen |
| 79 | Ralf gegen den Rest der Welt. P1 ist Ralf, P2 bis P8 bilden das andere Team. |

Im Kampf gegen sieben startet Ralf mit der doppelten Zahl an Leben plus einem weiteren Leben, höchstens neun. Seine Spezialattacke trifft in größerem Umkreis. Er steckt Treffer besser weg und lädt seine Energie auch ohne Treffer auf. Läuft die Zeit ab, entscheidet der Anteil der verbliebenen Leben am jeweiligen Startvorrat. Bei Gleichstand gibt es ein Unentschieden.


1. Starte unter **F5 → H** einen privaten Raum. Öffne **D** und drücke **8** einmal. Die Leitstelle bietet jetzt acht Plätze für den Großkampf. Der Host spielt auf P1. Sieben weitere PCs können als Spieler und 24 als Zuschauer beitreten.
2. Teile die Einladung. Gast-PCs verwenden die erste Tastatur oder das erste Gamepad. Jeder wählt im Spielnetz mit **Q** und **E** seine Figur. Freie Plätze besetzt die KI. Im Großkampf nehmen pro PC jeweils eine Person und ein Audiokanal teil.
3. Der Host startet mit einem zweiten Druck auf **8**. Vorher wechselt der Host im Spielnetz mit **R** zwischen acht Regeln. **T** wechselt für den markierten Platz zwischen Team A, Team B und Automatik. Während des Großkampfs öffnet **F5** das Online-Menü. Mit **Esc** beendet der Host den Kampf und kehrt ins Spielnetz zurück.
4. Über **0** wechselt der Host zurück zu den vier regulären Plätzen. Zuerst verlassen Gäste auf P5 bis P8 den Raum.

**J** im Spielnetz schaltet beim Host das Nachrücken ein. Nun können Gäste während laufender Kämpfe einen freien KI-Platz mit der dort kämpfenden Figur übernehmen. Reservierte Plätze bleiben für die Wiederverbindung gesperrt. Solo-Runden und Partien mit festem Turnierplan sind für diese Funktion ausgenommen. Ein öffentlich gelisteter Host zeigt auch den laufenden Raum an, wenn er Nachrücken freigibt.

Wähle im Spielnetz mit **↑ ↓** den Platz. **S** schaltet die Stimme lokal stumm, **+ −** ändern ihren Pegel. Mit **G** weist der Host die Gruppe zu. **B** sperrt nach Bestätigung die IP-Adresse für diese Sitzung. Bei einem Relay kann eine Sperre mehrere Personen betreffen. Aktive Figuren können räumlich gehört werden. Die freie Kamera für Zuschauer funktioniert auch im Großkampf.

### Was bei verspäteten Tastendrücken passiert

Die regulären Modi Feierabend, Zeitvertrag und Schichtduell sowie alle acht Großkampfvarianten unterstützen Rollback. Bei einer geänderten Eingabe sendet der Gast die Nummer des Spielschritts. Host oder dedizierter Server können bis zu zwölf Schritte neu berechnen. Bei 60 Schritten pro Sekunde sind das maximal 200 Millisekunden. Das nächste Serverbild zeigt die Korrektur. Das gilt auch für Richtungswechsel, Schild und schwere Angriffe. Nach Platzwechseln beginnt die Aufzeichnung neu. Im Viererkampf gilt dies auch für Zeitlupen. Feststehende Ergebnisse bleiben bestehen. Die übrigen Modi nutzen den Eingabepuffer.

### Gemeinsam durch die Firmenwelt

Öffnet innerhalb desselben Raums vor dem Kampf auf jedem beteiligten Spieler-PC **F5 → D → V → W** für den Rundgang oder **F5 → D → V → 9** für den Campus mit 100 Räumen. Im Achterraum können P1 bis P8 und alle 24 Zuschauer vor dem Kampf zusammen unterwegs sein. Ihr erkennt die Gäste an P1 bis P8 und Z1 bis Z24. Die Zuschauer behalten ihre Plätze auf der Tribüne und deren getrennten Sprachkanal. Im selben Bereich erscheinen die Positionen und Figuren der anderen Teilnehmer. Übertragen werden Bereich, Position und Figur. Gespeicherte Einzelspielerfortschritte bleiben lokal. Wer den Bereich verlässt oder die Verbindung verliert, verschwindet nach kurzer Zeit. Die Firmenwelt kann auch der Ausgangspunkt für eine private Gruppe im Sprachchat sein.

### Region und Freunde

Unter **F5 → D → V → H** legt der Host die zu veröffentlichende Region fest. Im Serverbrowser **F5 → L** wechselt **G** den Filter. Mit **+** und **−** legst du fest, wie viele freie Plätze deine Gruppe braucht. **R** grenzt die Suche auf die aktuell gewählte Regel ein. **M** sucht einen offenen Raum, bis ein Treffer vorliegt oder du mit **M** abbrichst. Die Suche überspringt Räume mit Kennwort. Jede Person tritt selbst bei. Die Suche reserviert keine Plätze. Der aktuelle Modus, belegte Plätze und die gewünschte Rolle als Spieler oder Zuschauer beeinflussen die Auswahl. Bestätige erst nach Prüfung der Adresse mit **Enter**. Verfügbar sind alle Regionen, Europa, Nordamerika, Südamerika, Asien, Ozeanien und Afrika. Die Region ist eine Angabe des Betreibers. Der tatsächliche Ping wird nach dem Beitritt in der Leitstelle angezeigt. Mit **F** und **N** speicherst du einen Raum oder eine bekannte IP mit dem Namen eines Freundes. Die Liste liegt lokal. Für private Räume brauchst du weiterhin eine aktuelle Einladung oder den aktuellen Raumcode.

### Saisonwertung

Eine Saison gehört jeweils zum betreibenden dedizierten Server. Sie setzt einen Server mit aktivierter Rangliste voraus. Tritt mit einem überprüften Fingerabdruck bei und öffne im Schichtplan **F5 → D → V → Tab**.

- **I** erstellt einen zufälligen persönlichen Zugangscode und kopiert ihn in die Zwischenablage. Sichere ihn privat und leere die Zwischenablage. Mit einem weiteren **I** beginnst du eine neue Identität.
- **K** übernimmt bei einem späteren Besuch den eigenen Code aus der Zwischenablage. Er gilt als Zugang zu deiner persönlichen Wertung. Teile ihn nicht mit anderen Personen und nutze pro Betreiber einen eigenen Code.
- Die Tabelle zeigt bis zu acht Profile mit Spielen, Siegen und Punkten. Für eine Wertung müssen mindestens zwei unterschiedliche angemeldete Profile bereits zu Rundenbeginn aktiv gewesen sein. Ein Sieg bringt drei Punkte, ein Unentschieden einen. Siege der KI und bloßes Zuschauen bringen keine Punkte.
- Die Wertung entsteht im nativen Spielkern und wird vom Server gespeichert. Das Spiel überträgt keinen lokalen Punktestand. Vertrauenswürdige Serverbetreiber bleiben erforderlich. Wer die Serverdateien und den Serverprozess vollständig kontrolliert, kann auch die Rangliste ändern.

## Leitstelle und Spielerprofile

Öffne **F5 → D**. Mit **↑ ↓** wählst du eine Funktion, mit **Enter** führst du sie aus. **← →** oder ein Klick auf eine Spielerkarte wechselt den Platz für Team, Gruppe und Verbindungsdaten.

| Taste | Funktion |
| --- | --- |
| **N** | Übernimmt einen Spitznamen aus der Zwischenablage. Maximal 24 UTF-8-Bytes. Der Name erscheint im Profil des gewählten Spielers zusammen mit Figur, Team, Gruppe und Verbindungsstatus. |
| **P** | Setzt vor dem Beitritt oder beim Host ein zusätzliches Passwort aus der Zwischenablage. Erneutes **P** entfernt es. Verwende 4 bis 48 UTF-8-Bytes ohne senkrechten Strich, Zeilenumbruch oder Tabulator. |
| **R** | Übernimmt die IPv4-Adresse eines selbst betriebenen Serververzeichnisses aus der Zwischenablage. Ein weiteres **R** löscht die Auswahl. |
| **U** | Der Host kann einen bereits im LAN freigegebenen Raum nach Bestätigung auch im eingestellten öffentlichen Verzeichnis anzeigen lassen. |
| **G** | Der Host weist dem gewählten Platz eine von drei Gruppen zu oder hebt die Zuordnung auf. |
| **T** | Der Host legt im Schichtplan für den gewählten Platz Team A, Team B oder die automatische Verteilung fest. |
| **C** | Wechselt den Sprachkanal. Auf der Tribüne schaltet die Taste den Zuschauerkanal ein oder aus. |
| **A** | Der Host gibt den getrennten Tribünenchat frei oder schaltet ihn ab. |
| **Y** | Der Host erlaubt einen Ersatzhost. Ein Spieler-PC meldet sich mit **Y** freiwillig und gibt damit seine IP im Raum frei. |
| **X** | Der Host schaltet den automatischen KI-Ersatz bei Inaktivität ein oder aus. |
| **F** | Löst beim Host die nächste von vier kurzen Firmenfunk-Durchsagen aus. |
| **B** | Wählt beim Host den Firmenpokal aus. Im Schichtplan führt **Enter** zur Turnierauswahl. |

Der Profilname steht lokal in `Onlineprofil.txt`. Dritte sehen nur den gewählten Namen und die öffentlichen Angaben zur Partie. Das Passwort wird weder in der Einladung noch unter Freunden gespeichert. Setze es vor einer öffentlichen Freigabe und teile es separat. Leere danach die Zwischenablage. Für den nächsten Raum musst du es neu setzen. Der Host kennt das Passwort und vermittelt die Sprache. Nutze ein eigenes Spielpasswort.

Beim **Online-Pokal** besetzen verbundene Gäste ihre Plätze vor der Einteilung. Der Host wählt die Turniergröße und bestätigt den Spielplan. Wer gerade kein Duell hat, schaut zu. Die Leitstelle zeigt Größe und gewertete Duelle.

### Verbindungsqualität, Kamera und Inaktivität

In der Leitstelle siehst du die zuletzt gemessene Antwortzeit, die geglättete Veränderung zwischen Messungen, die übertragene Nutzdatenmenge, den bisherigen Höchststand der Versandwarteschlange und lokal übersprungene Sprachpakete. Beim Gast beziehen sich die Messungen auf den Weg zum Host. Null bedeutet vor der ersten Messung, dass noch kein Wert vorliegt.

Ist die AFK-Hilfe aktiv, übernimmt nach 45 Sekunden ohne Eingabe die KI. Bewegung oder eine Aktion gibt dir die Kontrolle zurück. Bei zwei Menschen an einem Gerät gilt die Prüfung pro Spielplatz.

Auf der Tribüne wechselst du während der Runde mit **Tab** zwischen Übersicht, freier Kamera und den einzelnen Figuren. **Pfeiltasten** bewegen die freie Kamera, **Bild ↑** und **Bild ↓** ändern den Zoom. Für Mitspieler bleiben die normalen Kampftasten aktiv.

### Optionaler Hostwechsel

Diese Funktion ist für direkt erreichbare PCs in einem vertrauenswürdigen Netz ausgelegt. Der Host und mindestens ein Gast aktivieren sie jeweils mit **Y**. Bei mehreren Freiwilligen wird der erste geeignete Spielerplatz gewählt. Das Spiel übermittelt dessen IP und den Fingerabdruck des vorbereiteten TLS-Zertifikats innerhalb der bestehenden verschlüsselten Sitzung. Der private Schlüssel verbleibt auf dem Ersatz-PC.

Nach einem unerwarteten Hostausfall versucht die Gruppe zunächst, den bisherigen Host wieder zu erreichen. Schlägt das fehl, öffnet der Ersatz-PC einen neuen privaten Raum. Die übrigen verbundenen PCs versuchen den Beitritt mit dem vorab bestätigten Fingerabdruck. Bei laufenden Duellen und Großkämpfen übernimmt der Ersatzhost den zuletzt bestätigten Kampfstand. Die KI spielt den verwaisten Hostplatz. Die übrigen Gäste erhalten vorab separate, kurzlebige Platzschlüssel. Die Simulation wartet nach der Übernahme kurz auf Rückkehrer. Eine verlorene Aktualisierung kann einen kleinen Rücksprung verursachen. Die klassische Simulation rekonstruiert den übertragenen Stand und beginnt eine neue Wiederholungshistorie. Zufallsfolgen und Effektpartikel können sich ändern. Die Ersatzperson erhält dafür vertrauliche Rundendaten, einschließlich einer verdeckten Rolle. Vereinbart den Wechsel nur mit einer vertrauenswürdigen Gruppe. Persönliche Karrieren und Dateiprofile werden nicht übertragen. Lobby, Passwort und lokale Plätze bei Bedarf erneut einrichten. Eine bewusste Raumschließung löst keinen Hostwechsel aus.

Der Ersatz-PC muss TCP-Port `47931` verwenden können und für die anderen Gäste erreichbar sein. NAT, eine unterbrochene Netzverbindung oder ein Relay können den Wechsel verhindern. Bei einer Netztrennung können mehrere Räume entstehen. Prüft in diesem Fall gemeinsam, in welchem Raum ihr weiterspielt.

## Headset einrichten

Öffne mit **O** die Einstellungen. Klicke unter **Headset** auf die Geräte für Ausgabe und Aufnahme. **Windows-Standard** folgt der jeweiligen Systemauswahl. **F5** aktualisiert in diesem Menü die Geräteliste.

![Lokaler Mikrofontest mit erkanntem Sprachsignal und Pegelanzeige](images/headset.png)

| Taste in den Einstellungen | Funktion |
| --- | --- |
| **K** | Zwei Testtöne über das ausgewählte Ausgabegerät abspielen |
| **T** | Sprachaktivierung bis zu sechs Sekunden lang prüfen oder den Test vorzeitig beenden |
| **P** | Die erkannten Abschnitte lokal anhören |
| **Tab** | Zwischen Headset, Spiel, Effekten und Studio wechseln |
| **F2** | Änderungen speichern |
| **Esc** | Auswahl schließen oder Änderungen verwerfen |

Der Test funktioniert offline. Während der Einstellungen pausiert dein Sprachchat. Die Probe bleibt im Arbeitsspeicher und wird beim Schließen des Menüs gelöscht. Das ausgewählte Ausgabegerät spielt Stimmen, Musik und Effekte ab. Eigene Aufnahmen laufen ebenfalls über das ausgewählte Gerät.

## Im Raum sprechen

Jeder Spieler-PC hat eine gemeinsame Sprechtaste. In der Pause bleibt der Raumkanal aktiv. Die Tribüne hat einen getrennten, optionalen Sprachkanal. Der Host vermittelt die Sprachdaten. Über **F5 → L** wählst du mit **← →** einen Platz und passt mit **↑ ↓** die einzelne Stimme in Zehnerschritten an. **T** wechselt zwischen Raum- und Teamkanal. Sobald eine Seite den Teamkanal nutzt, hören sich beide nur in derselben Mannschaft im Schichtduell, Paket-Raubzug, Büro-Fußball oder Kollegen-Kombo. Außerhalb dieser Teamspiele pausiert der Teamkanal.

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
| Raum nicht erreichbar | Spielversion, Adresse, Code und freie Plätze prüfen. Für den Beitritt in laufende Kämpfe muss der Host Nachrücken erlauben. `127.0.0.1` verbindet nur Instanzen auf demselben PC. |
| Gast kann nur zuschauen | Im Schichtplan als Spieler statt Zuschauer beitreten und einen gemeinsamen Modus mit **Enter** starten. |
| Am Gast-PC reagiert die falsche Tastatur | Unabhängig von der Platznummer die Belegung für Tastatur 1 verwenden. |
| Mikrofon fehlt | Gerät anschließen, in den Einstellungen **F5** drücken und die Auswahl prüfen. Bei Bedarf in Windows den Mikrofonzugriff für Desktop-Apps prüfen. |
| Sprache löst zu selten oder zu oft aus | Den lokalen Test starten. Bei leiser Stimme die Empfindlichkeit erhöhen, bei Störgeräuschen senken. |
| Effekte hörbar, Stimmen stumm | **F9**, Stimmenlautstärke und individuelle Stummschaltung prüfen. **M** und **V** steuern Spielton und eigene Ansagen separat. |

## Betriebsrat

Alle PCs brauchen Protokoll 13 und eine neue Einladung. Die TLS- und Fingerabdruckprüfung bleibt bestehen.
Wer im Feierabend, Schichtduell oder der Chefvisite sein letztes Leben verliert, darf mit den eigenen Tasten reagieren.
Angriff applaudiert. Spezial, Sprung, Ladeschlag und Block wählen vier feste Sprüche. Links oder rechts ändert die Stimme für die nächste Standardarena.
Es gilt eine Reaktion pro Person in 180 Spielschritten und insgesamt eine in 65 Schritten. Der Host prüft Platz, Runde und Aktionsnummer.
F3 oder Y übernimmt am Ende einen Vorschlag. Bei Gleichstand wechselt jede Betätigung zum nächsten Spitzenreiter.
Enter bleibt die sofortige Revanche. Unter **O → Effekte → Betriebsrat** schaltest du Reaktionen lokal aus.

Die geteilte lokale Akte gilt für die hier spielenden Menschen. Gastgeräte erhalten keine Akten, Profile oder Sprachaufnahmen für die Statistik.

## Sprachstudio

Im Einstellungsmenü öffnet der vierte Reiter **Studio** die Mikrofon- und Stimmeffekte. Die Änderungen gelten nach **F2**. Gespeichert werden die Schalter und der gemessene Ruhepegel. Die automatische Sprachaktivierung selbst erfordert weiterhin eine bewusste Auswahl pro Raum.

1. Wähle dein Mikrofon. Drücke **A** und bleibe zwei Sekunden ruhig, während das Spiel den typischen Hintergrundpegel misst und die Empfindlichkeit einstellt.
2. Schalte nach Bedarf Rauschreduktion, Echoreduktion und automatische Mikrofonlautstärke ein. Die Echoreduktion gleicht das Mikrofon mit kürzlich abgespielten Stimmen ab. Bei Lautsprechern, starkem Hall oder verzögerten Geräten bleibt ein Headset empfehlenswert.
3. Wähle **Normal**, **Roboter**, **Helium**, **Riese** oder **Bürofon**. **T** startet die lokale Sprachprobe, **P** spielt sie mit den gewählten Effekten ab.
4. Aktiviere auf Wunsch räumliche Wiedergabe. Über Kopfhörer verändern Entfernung, Höhe und Blickrichtung die Lautstärke, Laufzeit und Klangfarbe an beiden Ohren. Für die Ortung verwendet das Spiel die Positionen der Figuren auf der Bühne. Sprechblasen kennzeichnen aktive Stimmen über den Figuren.

In der Leitstelle wechselt **C** zwischen den verfügbaren Sprachkanälen. Der **Gruppenkanal** erfordert die Zuweisung durch den Host. Nur Mitglieder derselben Gruppe, die ebenfalls den Gruppenkanal gewählt haben, erhalten die Stimme. Der Host verarbeitet die Audiodaten für die Verteilung. Für Live-Durchsagen kann der Host den **Firmenfunk** wählen. Er erreicht die Spielerplätze unabhängig von ihrer Gruppe. Individuelle Stummschaltung bleibt wirksam.

Mit **F5 → D → C** erreichst du auch **Flüstern**. Wenn du sprichst, hören dich nur Spieler im Raumkanal oder im Flüstermodus in höchstens 260 Bildpunkten Abstand. Im Campus und beim Rundgang müssen beide im selben Bereich sein. Im Kampf zählen die Figurenpositionen. Die normale Raumstimme der anderen hörst du weiterhin. Der Host empfängt und verteilt die Übertragung. Die Entfernungsprüfung ist kein Vertraulichkeitsschutz. Mit räumlicher Wiedergabe ändern sich Richtung und Pegel und in einigen Bereichen hörst du einen kurzen Nachhall.

Auf der **Tribüne** ist Sprache zunächst ausgeschaltet. Erst nach Freigabe durch den Host mit **A** können die Zuschauer unabhängig mit **C** in der Leitstelle zustimmen. In **F5 → D → V → U** wählst du mit den Pfeiltasten eine Stimme. **S** schaltet sie stumm, **−** und **+** ändern ihre Lautstärke. Spieler und Zuschauer hören sich gegenseitig nicht.

### Sprachbefehle mit dem Headset

Mit **F5 → D → V → Y** schaltest du die Befehle für die aktuelle Sitzung ein oder aus. Das Spiel analysiert lokal nur deine bereits gesendeten Mikrofonblöcke. **Andere Personen im Kanal hören also auch deine Befehle.** Du kannst die Sprechtaste oder die automatische Sprachaktivierung benutzen. Lass nach dem Befehl eine kurze Pause. Voraussetzung ist eine passende installierte Windows-Spracherkennung. Hintergrundgeräusche und Stimme können das Ergebnis beeinflussen.

| Sag ins Mikrofon | Wirkung |
| --- | --- |
| Post bereit / Post warten | Als Gast im Schichtplan bestätigen oder die Bereitschaft zurücknehmen |
| Post lauter / Post leiser | Stimmen um zehn Prozentpunkte ändern |
| Post stumm | Sprachchat ausschalten. Mit F9 wieder einschalten |
| Post Untertitel | Lokale Live-Untertitel umschalten |

Die Echo-Unterdrückung vergleicht auch zeitversetzt eintreffende Signale mit der letzten Stimmenausgabe. Der Rauschfilter kann sich während Sprechpausen an langsam wechselnde Lüftergeräusche anpassen. Ein Headset verringert Rückkopplungen.

### Lokale Live-Untertitel und Soundboard

- **F5 → D → V → X** schaltet die Windows-Diktierfunktion für den Empfang von Sprachchat im aktuellen Raum ein oder aus. Schließe das Online-Menü, um den Text im Kampf zu sehen. Voraussetzung ist ein lokal installiertes, funktionsfähiges Windows-Spracherkennungsmodul in der gesprochenen Sprache.
- Das Spiel verarbeitet nur bereits freigegebene, hörbare Stimmen und übergibt kurze Abschnitte im Arbeitsspeicher an die lokale Spracherkennung. Es öffnet dafür kein Mikrofon, schreibt keine Audiodatei und verschickt keine Abschrift. Stummschalten verwirft die Anzeige der Stimme. Die Funktion verarbeitet eine Stimme gleichzeitig und kann bei Überlagerung, fehlenden Sprechpausen oder Stimmeffekten Passagen auslassen oder falsch verstehen.
- Mit **1** bis **4** im Spielnetz hörst du lokal Pausengong, Druckerstau, Rückruf und Feierabend. Die Lautstärke richtet sich nach der Durchsagenlautstärke. Die vier Signale gehen nicht ins Netzwerk.

### Eigene Sprachaufnahmen

Im **Studio** wählst du mit **1** bis **4** einen Auslöser. Die verfügbaren Plätze sind Matchstart, erster K. o., Verlängerung und Sieg.

1. Drücke **T** und sprich ins Mikrofon. Erneutes **T** beendet die Probe. **P** spielt sie ab.
2. Mit **F3** speicherst du die erkannte Probe lokal als WAV-Datei. Bestätige das Überschreiben mit einem zweiten Druck. Diese Aktion bleibt auch beim Verlassen mit **Esc** wirksam.
3. **H** spielt die gespeicherte Aufnahme ab. **V** aktiviert oder deaktiviert den gewählten Auslöser. **Entf** und eine zweite Bestätigung löschen die Datei.
4. Eine automatische Durchsage wird nur lokal abgespielt. Um die ausgewählte Aufnahme ausdrücklich an die Mitspieler zu senden, wählst du als Host in der Leitstelle mit **C** den Firmenfunk. Öffne mit **V** das Spielnetz und sende mit **F**. Erneutes **F** stoppt die Übertragung.

Die Dateien `Durchsage-1.wav` bis `Durchsage-4.wav` liegen neben dem lokalen Profil. Höchstdauer sechs Sekunden, 16 kHz, Mono, 16-Bit-PCM. Die Deaktivierung eines Auslösers löscht seine Aufnahme nicht. Übertrage nur Aufnahmen, für die du eine Freigabe hast.

## Öffentliches Verzeichnis

Eine Gruppe kann ihr eigenes Verzeichnis ohne Benutzerkonten betreiben. Starte [Verzeichnis.py](../Online/Verzeichnis.py) mit Python 3.11 oder neuer. Standardmäßig ist der Dienst nur auf dem eigenen PC erreichbar.

```powershell
python Online/Verzeichnis.py --bind 0.0.0.0
```

Der Dienst verwendet UDP-Port `47934`. Nur wenn du eine externe Erreichbarkeit wünschst, stelle den Dienst über die passende Server-IP und die eigene Netzwerkverwaltung bereit. Im Spiel stellt jeder PC unter **F5 → D → R** die zuvor kopierte IPv4 des Verzeichnisses ein. Der Host gibt seinen Raum unter **F5 → L → P** frei und bestätigt über **D → U** die zusätzliche Veröffentlichung. Die Anzeige läuft wenige Sekunden nach der letzten Aktualisierung ab.

Im Browser **F5 → L** zeigt der fünfstellige **Kurzcode** einen veröffentlichten Raum an. Kopiere den Kurzcode und drücke im Browser **K**, um den Eintrag zu wählen. Vergleiche bei doppelten Codes auch die IP. Der Kurzcode ist öffentlich. Er ersetzt weder die Prüfung des Fingerabdrucks noch ein zusätzliches Passwort.

Das Verzeichnis führt bis zu 32 Einträge mit jeweils einer Quell-IP, Kurzcode, Modus, Arena, Anzahl freier Plätze und Passwortstatus. UDP-Anzeigen sind unauthentifiziert. Prüfe deshalb den Fingerabdruck vor dem Beitritt über einen unabhängigen Kanal. Das Verzeichnis vermittelt Raumadressen. Für die eigentliche Verbindung muss der Host erreichbar sein. Die private Relay-Brücke weiter unten ist für Verbindungen ohne direkte Erreichbarkeit vorgesehen.

## Dedizierter Spielserver unter Windows und Linux

Mit `python Online/Serververwaltung.py` öffnest du die lokale Serververwaltung mit Python und Tk. Wähle Modus, Arena und KI anhand ihrer Namen. **Starten** bindet zunächst nur an den eigenen PC. Für LAN-Partien trägst du die lokale IPv4 der Netzwerkkarte ein. Gib die Einladung nur privat weiter. Über die Spielerliste kannst du einen einzelnen Platz stummschalten oder trennen. Die Änderungen gelten bis zum Ende dieser Verbindung. Dauerhafte Moderation, Passwortschutz und Saisonwertung richtest du über die Kommandozeile ein.

Die optionalen Server laufen mit Python 3.11 oder neuer, dem Kommandozeilenprogramm OpenSSL und dem passenden nativen x64-Spielkern. Die Serverprogramme öffnen keine Spielfenster. Unter Windows heißt der Kern `Online/EPostServer.dll`, unter Linux `Online/libepostserver.so`. Die Simulation verwendet denselben Kampf- und Moduscode wie das Spiel. Die Linux-Bibliothek im Paket benötigt x86-64 und glibc ab 2.38. Getestet wurde sie mit Ubuntu 24.04.1 unter WSL. Aus dem vollständigen Quellcode kannst du den Kern auf dem jeweiligen Zielsystem mit einem C++20-fähigen GCC selbst bauen. Verwende den ersten Befehl nur für einen eigenen Build. Mit der passenden mitgelieferten Bibliothek genügt der zweite Befehl.

```powershell
python Online/Serverbau.py
python Online/Server.py --minimum 2 --wartezeit 12 --bereit
```

Unter Linux lautet der Python-Befehl häufig `python3`. Der erste Start ist lokal erreichbar. Das Programm erzeugt ein befristetes Zertifikat und schreibt die private Einladung in `Einladung.txt`. Es überschreibt keine bestehende Einladung und entfernt seine Datei beim regulären Beenden. Gib diese Datei nur an Teilnehmer weiter und lösche zurückgebliebene Kopien nach dem Spielen. Das Zertifikat gilt sieben Tage. Starte für eine längere Nutzung einen neuen Raum.

Für eine Gruppe im LAN kannst du beispielsweise eine konkrete, diesem Server zugewiesene IP wählen. Verwende deine eigene IPv4 und eine lokal geschützte Passwortdatei.

```powershell
python Online/Server.py --bind 192.168.10.25 --lan --passwort Raum.txt --modus 2 --arena 7 --teams BAB --gruppen 121 --tribuene
```

| Parameter | Bedeutung |
| --- | --- |
| `--bind`, `--adresse` | Lokale Bindeadresse und optional abweichende erreichbare IPv4 in der Einladung. Bei `0.0.0.0` ist die Zieladresse erforderlich. |
| `--minimum`, `--wartezeit`, `--bereit` | Ein bis drei aktive Gäste im klassischen Raum oder bis zu acht mit `--acht`, 2 bis 120 Sekunden Wartezeit und auf Wunsch Bereitschaft aller Spieler. |
| `--modus`, `--arena`, `--ki` | Modus von 0 bis 99, Arena von 0 bis 99 und KI-Stufe von 0 bis 19. |
| `--leben`, `--sekunden` | 1 bis 9 Leben und 30 bis 180 Sekunden, soweit der Modus diese Regeln nutzt. |
| `--teams`, `--gruppen` | Angaben für P2 bis P4 oder mit `--acht` für P1 bis P8. A, B oder Minus für das Team und 0 bis 3 für die Gruppe. 0 bedeutet keine Gruppe. |
| `--lan`, `--verzeichnis` | Optionale lokale Anzeige oder Veröffentlichung bei der angegebenen IPv4. Öffentlich gelistete Räume erlauben den Beitritt ohne privaten Raumcode. Ein konfiguriertes Passwort bleibt erforderlich. |
| `--region` | Kennzahl von 0 bis 6. 0 steht für alle, 1 für Europa, 2 für Nordamerika, 3 für Südamerika, 4 für Asien, 5 für Ozeanien und 6 für Afrika. |
| `--turnier` | Startet einen Firmenpokal mit 4, 8, 16, 32 oder 64 Plätzen. |
| `--nachruecken` | Füllt freie Plätze mit KI auf und erlaubt im regulären Spiel das Nachrücken während einer Runde. |
| `--rangliste`, `--saison` | Pfad zur Wertungsdatei und optionaler Saisonname aus bis zu 20 ASCII-Buchstaben, Ziffern, Minus oder Unterstrich. |
| `--acht` | Aktiviert das Spielnetz mit acht gleichzeitigen Plätzen für Modus 0, 1, 2, 3, 46, 49, 60 oder 79. |
| `--zuschauer` | Zahl der Zuschauerplätze von 0 bis 24. Standard ist 24. |
| `--moderation` | Pfad zu einer UTF-8-Datei mit den aktuellen Sperren und Stummschaltungen. |
| `--tribuene` | Erlaubt den separaten Sprachkanal für bis zu 24 Zuschauer. |
| `--einladung`, `--passwort` | Eigener Zielpfad für die Einladung und optional eine Datei mit dem zusätzlichen Passwort. |

Im klassischen Modus des dedizierten Servers übernimmt die KI P1. Die Gast-PCs verwenden P2 bis P4. Der Server startet nach Erreichen der Bedingungen, übernimmt bei eindeutiger Wahl die abgestimmte Arena und öffnet nach dem Ergebnis erneut den Schichtplan. Der Firmenpokal verwendet den automatischen Turnierplan. Der Server hat keine lokale Profilablage oder Spieleroberfläche. Ein Hostwechsel ist dort nicht vorgesehen.

Mit `python Online/Servertest.py` prüfst du lokal die Modi, das Verzeichnis, TLS, den Passwortschutz und die Wiederverbindung. Unter Windows kannst du zusätzlich `--spiel .\EPostChaos.exe` angeben, um den Spielclient mit dem dedizierten Server zu verbinden.

### Turnier und Saison als Betreiber

Ein Beispiel für einen lokalen Test mit einem Achter-Turnierbaum, Bereitschaft und eigener Saison ist

```powershell
python Online/Server.py --turnier 8 --minimum 2 --bereit --rangliste Wertung.json --saison Winter-2026 --region 1
```

Der Turnierplan verwendet 4, 8, 16, 32 oder 64 Teilnehmer, die Duelle finden nacheinander statt. Der Turnierplan und der gleichzeitige Großkampf sind getrennte Betriebsarten.

Für einen Teamkampf mit acht aktiven PCs und getrennter Tribüne kannst du diesen Server starten. Er wartet auf alle acht Bestätigungen mit **A** unter **F5 → D → V**.

```powershell
python Online/Server.py --acht --modus 2 --minimum 8 --bereit --teams ABABABAB --zuschauer 24 --tribuene
```

Zur Moderation kannst du eine lokale Datei anlegen und mit `--moderation Moderation.txt` angeben. Eine Zeile wie `mute 192.168.10.17` unterbindet das Senden der Stimme. `ban 192.168.10.19` trennt alle Verbindungen der angegebenen IPv4 und blockiert die Neuanmeldung. Kommentare beginnen mit `#`. Der laufende Server liest Änderungen alle zwei Sekunden neu ein. Entferne eine Regel aus der Datei, um sie aufzuheben. Bei ungültigen Änderungen gelten die letzten gültigen Regeln weiter. Über ein gemeinsames Relay oder einen gemeinsamen Internetzugang können mehrere Personen dieselbe IP haben.

Der Ranglistenserver benötigt Schreibrechte für das gewählte lokale Datenverzeichnis. Beim ersten Start legt er neben der Datei einen zufälligen Schlüssel mit der Endung `.key` an. Schütze Daten und Schlüssel vor fremdem Zugriff und sichere beide gemeinsam. Benutze eine Ranglistendatei nur mit einer einzelnen laufenden Instanz. Bei geänderten Daten oder falschem Schlüssel stoppt der Server. Stelle in diesem Fall beide Dateien aus derselben vertrauenswürdigen Sicherung wieder her. Eine neue Saison startet über einen anderen Namen bei `--saison`. Wenn kein Name angegeben wird, verwendet der Server Jahr und Monat beim Start.

Passwörter, Zugangsdateien, Spielereinladungen, Ranglisten und Schlüssel gehören in ein eigenes privates Datenverzeichnis außerhalb des Quellcodes und der Spielpakete. Die Wertungsdatei enthält Profilnamen und abgeleitete Spielerkennungen. Ein früherer, in sich gültiger Sicherungsstand kann von einem Betreiber erneut eingespielt werden. Der Integritätsschutz verhindert keine solchen Rücksetzungen.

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

Die Vermittlung koppelt maximal 31 Gastverbindungen an das lokale Spiel des Hosts. Der Betreiber sieht Netzwerkadressen, Zeit und Datenvolumen. Beim Host erscheinen alle vermittelten Gäste unter derselben lokalen Adresse. Eine IP-Sperre kann deshalb alle über diese Brücke trennen. Die LAN-Suche wird nicht weitergeleitet.

Zum lokalen Prüfen auf einem Entwicklungs-PC mit OpenSSL und Python dient `python Online/Relaytest.py`. Mit `--spiel .\EPostChaos.exe` laufen zusätzlich integrierte Spielprozesse über die Brücke. Dabei werden nur Loopback-Adressen verwendet.
