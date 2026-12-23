<h1 align="center">
  <img src="Dokumentation/images/e-post-chaos.png" width="100%" alt="E-POST CHAOS – Feierabend oder Eskalation!">
</h1>

**[Spielanleitung in 20 Sprachen](https://kruemmel-python.github.io/E-POST-CHAOS/) · [Entwicklerhandbuch · 76 Referenzen in 20 Sprachvarianten](https://kruemmel-python.github.io/E-POST-CHAOS/developer.html#d4) · [Projektdokumente](Dokumentation/)**

<p align="center">
  <strong>Plattformkampf für vier Personen · Großkampf für bis zu acht PCs</strong><br>
  Windows x64 · Linux x64 mit Wine · 2.1.0 · 20 Sprachvarianten · Lokal &amp; online
</p>

## 2.1.0 · Freitag – Jetzt eskaliert die ganze Welt!

Mit **KR Virtual Network 2.0** findet ihr Mitspieler über eine gemeinsame Raumliste. Ihr könnt euch zum Kampf verabreden, bei der Dauer-WM zusehen oder gemeinsam entscheiden, ob die nächste Investition in Personal, Maschinen oder Kaffee fließt.

**Figur im Multiplayer wählen** · Öffne vor dem Kampf **Raum & Team**. Mit **Z** und **X** blätterst du durch die Figuren. Du kannst auch direkt auf die Pfeile neben deiner eigenen Figur klicken. Host und Gäste wählen unabhängig voneinander. Als Gast meldest du dich nach einem Wechsel mit **R** erneut bereit.

**Aktualisierte Spielfiguren** · Die Figuren bewegen Knie und Füße beim Laufen jetzt abgestimmt auf den Schritt. Schatten unter den Schuhen machen den Kontakt zur Plattform deutlicher. Die Änderungen sind in den Paketen für Windows, Linux mit Wine und im KR-Quellcode enthalten.

### Downloads für 2.1.0

| Download | Größe in Byte |
|---|---:|
| [Spiel für Windows x64 · alle 20 Handbücher](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.1.0/EPostChaos-2.1.0-Windows-x64.zip) | 1.099.312.363 |
| [Spiel für Linux x64 mit Wine · experimentell](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.1.0/EPostChaos-2.1.0-Linux-x64-Wine.tar.gz) | 100.122.844 |
| [Developer-ZIP · bereinigtes KR-Projekt](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.1.0/EPostChaos-2.1.0-Developer.zip) | 85.382.576 |
| [KRVN 2.0 · Server für Windows x64](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.1.0/KRVN-2.0-Windows-x64.zip) | 11.488.867 |
| [KRVN 2.0 · nativer Server für Linux x64](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.1.0/KRVN-2.0-Linux-x64.zip) | 12.724.420 |
| [Prüfberichte und Aufnahmen](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.1.0/EPostChaos-2.1.0-Pruefberichte.zip) | 355.591 |
| [SHA-256-Prüfsummen](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.1.0/SHA256SUMS.txt) | 582 |

**Windows** · Entpacke die ZIP vollständig und starte **EPostChaos.exe**. Das Kampftutorial hilft dir bei der Tastenbelegung.

**Linux** · Installiere Wine mit 64-Bit-Unterstützung. Öffne im entpackten Spielordner ein Terminal und starte das Spiel mit `bash Start.sh`. Der [Linux-Client](Linux/README.md) verwendet die Windows-EXE. Der KRVN-Server läuft nativ.

**Handbuch** · Das [bebilderte Grundhandbuch 2.0.0](Spielanleitung.pdf) wird durch die [Online-Anleitung 2.1.0](Dokumentation/Freitag210.md) ergänzt. Die Offline-Tastenhilfe liegt in beiden Spielpaketen unter docs/Online210.html in 20 Sprachvarianten.

[Release 2.1.0](https://github.com/kruemmel-python/E-POST-CHAOS/releases/tag/v2.1.0) · [Prüfbericht](Dokumentation/Abnahme210.md) · [Sprachen](Dokumentation/Sprachen180.md)

### Online spielen

| Öffentliche Räume | Gemeinsame Firmenschicht |
|---|---|
| ![Raumsuche mit Schnellspiel und Favoriten](Dokumentation/images/Raumsuche210.png) | ![Abstimmung über Kaffee, Personal und Maschinen](Dokumentation/images/Firma210.png) |

**F5 → P** öffnet die Raumsuche. **F1** zeigt die Bedienung. Alle Spieler wählen denselben Vermittler. Wenn der Betreiber keine Adressliste mitgeliefert hat, kopiere seinen DNS-Namen samt Port und drücke **B**. Es ist kein öffentlicher Standardserver voreingestellt. Nur wer einen Vermittler betreibt, braucht eines der beiden Serverpakete.

| Funktion | Bedienung |
|---|---|
| Schnellspiel nach Profilstärke | Q |
| Raum veröffentlichen oder privat öffnen | H / K |
| Kurzcode als Host kopieren, als Gast einfügen | C / V |
| Gespeicherte Namen und Zuschauer | F / N / Z |
| Direktverbindung ausdrücklich zulassen | R |
| TV, Dauer-WM, gemeinsame Firmenschicht als Host | F7 / 7 / 8 |
| Letzte empfangene Weltrangliste | F5 → W |

Direktverbindungen geben den Gegenstellen IP-Adressen preis. Die Vorgabe ist Relay. Anzeigenamen können mehrfach vorkommen. Für die Saisonwertung braucht es einen eingerichteten Saisonserver.

[Spielanleitung für 2.1](Dokumentation/Freitag210.md) · [Dauerbetrieb](Dokumentation/DauerWM210.md) · [Netzwerk und Hostwechsel](krvn_adapter/README.md) · [Vermittler bereitstellen](KRVN/docs/Betrieb210.md) · [Protokoll](KRVN/docs/Verzeichnis.md)

### Was wurde geprüft?

Der Build aus dem Entwicklerpaket, die frische Windows-Installation und das [Linux-Spiel unter Wine](Linux/Testbericht.txt) bestanden jeweils 1.079 integrierte Prüfungen. Die Netzwerktests liefen lokal. Sie umfassten Direktverbindungen, Relay, Wiederbeitritt, Hostwechsel und einen späten Zuschauerbeitritt. Tests über unabhängige Internetanschlüsse stehen aus.

## 2.0.0 · Donnerstag – Die Firma schläft nie!

Im **KI-Marathon** übernimmt die KI die ganze Sendung. Drücke im Hauptmenü **4** und wähle mit **↓** das Komplettprogramm. **Enter** startet die nächste offene Sendung. **F6** setzt die Serie zurück. Der lokale Marathon umfasst 699 Sendungen. Im KRVN-Zuschauerraum laufen die 100 Kampfmodi.

In der Firmenstadt findest du Investitionen, E-POST TIMES und das autonome Training. Der Entwicklermonitor vergleicht jetzt auch Karrierewerte. **F8** öffnet die Anleitung mit den neuen Seiten 705–710.

[Donnerstag spielen](Dokumentation/Donnerstag200.md) · [Alle neun TV-Serien](Dokumentation/TV200.md) · [Abnahme](Dokumentation/Abnahme200.md)

| KI-Marathon | Team-WM |
|---|---|
| ![Programmauswahl](Dokumentation/images/KI-Marathon200.png) | ![Mannschaftswertung](Dokumentation/images/Team-WM200.png) |

## Private Interneträume mit KR Virtual Network

Spielt über einen eigenen [KRVN-Broker](KRVN/README.md) zusammen oder erkundet die Firma. An allen 100 Stationen gibt es bei **Enter** oder einem Klick eine Rückmeldung oder einen Bereichswechsel. In der alten Konzernzentrale lohnt sich die Nachtschicht. Der Tresor zahlt von 00:00 bis 05:59 Uhr 50 €.

### Trainingsanimationen im Firmenrundgang

Öffne mit **Tab** den Stadtplan. An der **Parkbank (68)** startest du mit **Enter** oder einem Klick auf die gelbe Aktion die Fütterung. Die Figur wirft Körner und drei Tauben laufen herbei und picken. Auf der **Eisbahn (75)** schiebt sie einen Schaber über die Kratzer im Eis. Der Balken unter der Rückmeldung zeigt, wie lange die Bewegung noch läuft.

| Parkbank · Tauben füttern | Eisbahn · Eis glätten |
|---|---|
| ![Klaus wirft Körner vor drei Tauben](Dokumentation/images/Tauben190.png) | ![Ein Roboter glättet das Eis mit einem Schaber](Dokumentation/images/Eis190.png) |

## Mittwoch – Die Firma lebt. Leider.

**Mittwoch starten** · Im Hauptmenü mit **N**, **LB** oder per Klick öffnen. Der [Schnelleinstieg](Dokumentation/Mittwoch170.md) und die [Spielanleitung ab Seite 676](Spielanleitung.pdf#page=676) erklären die Bedienung.

- **Firmenstadt** mit 100 Beschäftigten, Beziehungen, Karriere, Chronik und Kameraregie. [Zur Stadt](Dokumentation/Stadt170.md)
- **Kampagne VII** mit 60 Kapiteln, zwölf Bossen und drei Ausgängen. Die Bundesliga bietet zwei Ligen, Transfermarkt, Pokal und sechs parallele KI-Partien in der Konferenz.
- **Zukunftsfonds, Forschung, Weltmarkt und Jahresbericht** erweitern die Firmenleitung. [Zur Wirtschaft](Dokumentation/Wirtschaft170.md)
- **Kampflabor** mit drei Stilen und Einzelbildtraining, Jukebox mit Arena-Zuordnung und **Developer Monitor** mit Datenexport. [Zum Labor](Dokumentation/Kampf170.md) · [Zum Monitor](Dokumentation/Control170.md)

![Firmenstadt mit Kameraregie](Dokumentation/images/stadt170.png)

[100 Figuren](Dokumentation/Figuren150.md) · [100 Spielmodi](Dokumentation/Modi150.md) · [Neurozentrum](Dokumentation/Leben150.md) · [Spielnetz](Dokumentation/Mehrspieler.md) · [Anleitung 2.0.0](Spielanleitung.pdf) · [Online-Ergänzung 2.1](Dokumentation/Freitag210.md) · [Prüfbericht](Dokumentation/Abnahme210.md)

Kaffee-Klaus setzt zum Koffein-Sprint an. Kerstins Brief trifft dich ein zweites Mal auf dem Rückweg. Und während du noch überlegst, wer den Papierstau behebt, wechselt das Förderband die Richtung.

In **E-POST CHAOS** treibst du mit jedem Treffer den Stress deiner Gegner hoch. Je höher der Wert, desto weiter fliegen sie beim nächsten Treffer. Auch mit **100 % Stress** kannst du noch gewinnen. Ein Leben verlierst du erst, wenn du aus der Arena fliegst.

| Viererkampf in der Kuvertierhalle | Chefvisite in der Direktion |
| :---: | :---: |
| [![Vier Figuren kämpfen über dem Förderband. Unten stehen Stress und übrige Leben.](Dokumentation/images/kuvertierhalle.png)](Dokumentation/images/kuvertierhalle.png) | [![Zwei Spieler weichen dem Stempel des mechanischen Bürostuhls aus.](Dokumentation/images/chefvisite.png)](Dokumentation/images/chefvisite.png) |

## Version 1.6.0 · Der Vorstand hat den Verstand verloren!

Zwei Millionen Euro auf dem Konto und keine Bohne im Automaten? Drücke in **Firma sich selbst überlassen** oder **Firmenleitung** die Taste **B**. Die Konzernzentrale verbindet 100 persönliche Laufbahnen mit der Bilanz, dem Fuhrpark, der Bauverwaltung und sechs konkurrierenden Unternehmen. Mit **Q** und **E** wechselst du den Bereich. **F6** delegiert eines der zehn Bürospiele an die CPU.

[Erste Schritte](Dokumentation/Konzern160.md) · [Investitionen und Aufträge](Dokumentation/Wirtschaft160.md) · [Campus](Dokumentation/Bau160.md) · [Personal und Minispiele](Dokumentation/Personal160.md) · [Gemeinsame Geschäftsführung](Dokumentation/Vorstand160.md) · [Handbuch ab Seite 611](Spielanleitung.pdf#page=611) · [Balance](Dokumentation/Balance160.md) · [Prüfbericht 1.6.0](Dokumentation/Abnahme160.md)

| [Lagebericht](Dokumentation/images/lagebericht160.png) | [Campus und Schichtbesetzung](Dokumentation/images/campus160.png) |
| :---: | :---: |
| [![Lagebericht mit Moralziel, Kaffeevorrat und Firmenwert](Dokumentation/images/lagebericht160.png)](Dokumentation/images/lagebericht160.png) | [![Campus mit zwölf Gebäuden und 26 besetzten Stellen](Dokumentation/images/campus160.png)](Dokumentation/images/campus160.png) |

**So kommt der Campus wieder in Gang.** Wähle unter **Autonomie** eine der sieben aktiven Strategien. Nach einem Ausbau und alle 30 Firmenminuten besetzt die Firma offene Stellen. Fehlen sechs Kräfte, kostet die Einstellung einmalig 2.100 € zuzüglich der laufenden Löhne. Mit **Wartung an** werden Gebäude ab 90 % Verschleiß repariert. Reserve, Tageslimit und Einzelgrenze gelten für beides.

**Vor dem ersten Start** die Windows-ZIP vollständig entpacken und `EPostChaos.exe` öffnen. Das Handbuch erklärt die Zentrale ab [Seite 611](Spielanleitung.pdf#page=611). Für die gemeinsame Geschäftsführung gibt es einen [separaten Browserdienst](Dokumentation/Vorstand160.md). Für lokale Partien genügt das Spiel.

### Update für 1.6.0 · Kampf und Zugänglichkeit

**Spielen → Kampftutorial** bietet 24 Stationen. Mit **F5 / RB** wählst du eine Übung, **F4 / LB** setzt deinen Kurs fort und **F6 / LS** startet den Aufbaukurs. Unter **F12 / Y** stellst du das Eingabefenster von 0 bis 8 Schritten ein. Online gelten mit neuer Spielleitung 5 Schritte. Im Großkampf kostet ein Treffer 7 zusätzliche Schildpunkte. Nach einem Bruch gelten 30 Schritte Sperre und einmaliges Loslassen.

**F1 / rechter Stick** öffnet im Hauptmenü die Spielzentrale. Suche nach „Kaffee“, markiere einen Treffer mit **F2 / Y** und öffne deine Favoriten mit **F3 / RS**. Im Kampf bleibt F1 die Hilfe.

[Training](Dokumentation/Tutorial-Kampf.md) · [Großkampf](Dokumentation/Grosskampf-Kampf.md) · [Suche](Dokumentation/Navigation-Kampf.md) · [Prüfbericht](Dokumentation/Kampf-und-Zugaenglichkeit.md) · [Aufbaukurs ab Seite 658](Spielanleitung.pdf#page=658)

| Spielzentrale mit Suche | Übungen direkt auswählen |
| :---: | :---: |
| [![Spielzentrale](Dokumentation/images/spielzentrale160.png)](Dokumentation/images/spielzentrale160.png) | [![24 Stationen mit Lernstand](Dokumentation/images/kurswahl160.png)](Dokumentation/images/kurswahl160.png) |

### Dein erster Kampf

Öffne **Spielen → Kampftutorial** direkt über **Schnellspiel**. Wähle eine Tastatur oder einen angeschlossenen Controller. Prüfe vor dem Start, ob Block und Angriff gleichzeitig ankommen. Der Grundkurs führt dich in zwölf Schritten zum Duell gegen Torsten. Im Aufbaukurs übst du unter anderem den perfekten Block, den Konter und das Teamfinale. Die Hinweise zeigen deine eigenen Tasten.

| Gerät auswählen und Tasten ändern | Erste Übung mit Tastatur 1 |
| :---: | :---: |
| [![Startauswahl mit Tastenbelegung und Eingabetest](Dokumentation/images/tutorial-wahl160.png)](Dokumentation/images/tutorial-wahl160.png) | [![Klaus läuft zur gelben Linie](Dokumentation/images/tutorial-start160.png)](Dokumentation/images/tutorial-start160.png) |

| Aktion | Tastatur | Controller |
| --- | --- | --- |
| Belegung öffnen | F12 | Y |
| Für das gesamte Spiel speichern | F2 | Start |
| Eingaben in der Gerätewahl testen | F3 | X |
| Test verlassen | Esc | Back |
| Kurs neu beginnen | Enter | A |
| Fortsetzen | F4 | LB |
| Übung auswählen | F5 | RB |
| Aufbaukurs starten | F6 | Linken Stick drücken |

[Zum bebilderten Kampftutorial ab Seite 643](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.0.0/Spielanleitung.pdf#page=643) · [Textfassung](Spielanleitung.txt)

**Prüfstand 1.6.0** · Das aktualisierte Windows-Paket und der Build aus dem Entwicklerprojekt bestanden jeweils 965 integrierte Prüfungen. Dazu kamen 538 Tests der Kampfmechanik und 3.711 Großkampfprüfungen. Umfang und Grenzen stehen im [Prüfbericht](Dokumentation/Kampf-und-Zugaenglichkeit.md).

## Version 1.5.3 · Faire Würfe und zwei Montage

Im Startmenü führen **1** zur lokalen Runde, **2** zur Kampagne und **3** zu Ritas Testkopie. In der Montagsschleife zählt die Summe beider Minuten. Die Wurf-KI berücksichtigt Figur und Versuch. Torfahrten und Treffer werden auch im letzten Schritt des Zehnkampfs gewertet.

[Neuerungen](Dokumentation/Neuerungen153.md) · [Meisterziele](Dokumentation/Meister153.tsv) · [Abnahme und offene Prüfungen](Dokumentation/Abnahme153.md)

**Online spielen** · Alle PCs brauchen dieselbe Spielversion mit Protokoll 14. Erstellt nach dem Update eine neue Einladung.

**Prüfstand** · Die Windows-Version bestand 847 integrierte Tests. Für die KI wurden 89.104 Duelle und 2.400 Viererrunden ausgewertet. Der vierstündige Mischbetrieb, die Balanceanalyse für Bernd und Lothar und einzelne Praxisprüfungen stehen noch aus.

## Version 1.5.2 · Büro-Olympiade und Firmenmoral

Im **Dienstwagen-Derby** setzt die KI zum Schlag an, bevor die Wagen aneinander vorbeifahren. Beim **Drucker-Hindernislauf** zeigt die Platznummer die nächste Fahne an. Springe vor dem Drucker ab und achte auf „FREI!“. Alle zwölf Disziplinen und der Zehnkampf sind über den [Sportwegweiser](Spielanleitung.pdf#page=356) erreichbar.

Unter **Firma sich selbst überlassen** kann sich die Moral auch bei leerem Kaffeevorrat erholen. Die Anzeige nennt den Vorrat und die Zeit bis zur nächsten Bewertung. Mit **M** änderst du in der Firmenleitung die Arbeitsbedingungen.

| Dienstwagen-Derby | Firma im Beobachtermodus |
| --- | --- |
| ![Beide Fahrer treffen sich im Derby](Dokumentation/images/derby152.png) | ![Moral und Kaffeevorrat nach der ersten Abrechnung](Dokumentation/images/moral152.png) |

Mit **F8** öffnest du das Handbuch. **FINDEN** führt zum [Wegweiser](Spielanleitung.pdf#page=355). Für alle 100 Figuren gibt es eigene Personalakten, für alle Campusorte eine bebilderte Anleitung.

## Version 1.5.1 · KR Developer Control Center

Unter **Dienstag** oder mit **ADMIN** öffnest du das [Control Center](Dokumentation/Control151.md). Experimentiere in einer Kopie der 100 TATARUS-Organismen. Mit `person rita`, `lob` und `folgen` erlebst du die Reaktion direkt auf dem Campus. **F9** wechselt zwischen Testcampus und Steuerung. **Esc** im leeren Control Center verwirft den Versuch.

Im Firmenrundgang öffnet **C** die ausgewählte Abteilung. Auf dem Campus warten 100 neu gestaltete Orte, Arbeitsstationen, Schichtpläne und Botengänge. **R** holt einen Auftrag. Ein Rechtsklick begleitet einen Kollegen. Die automatische Windows-Stimme entfällt. Dialoge, eigene Aufnahmen und Headset-Chat bleiben erhalten.

![Control Center mit Ritas Messwerten](Dokumentation/images/control151.png)

| Personalabteilung | Betriebsrat |
| :---: | :---: |
| ![Urlaub beantragen](Dokumentation/images/personal151.png) | ![Pause durchsetzen](Dokumentation/images/betriebsrat151.png) |

## Version 1.5.0 · Endlich Dienstag

**Montag, 15:59 Uhr.** Der Feierabend ist noch eine Minute entfernt. Zum sechzigsten Mal. Im sechsten Buch kämpft ihr gegen die Zeitschleife. Rettet die goldene Uhr, entscheidet zwischen Tempo und Teamschutz und verfolgt die Auswirkungen in zwei getrennten Spielständen.

| 100 Menschen im Betrieb | Zwei Firmen, ein zusätzlicher Kaffee |
| :---: | :---: |
| ![Neuronennetz einer Rolle](Dokumentation/images/neuro150.png) | ![Zehn Schichten im Vergleich](Dokumentation/images/kaffee150.png) |

- **[Dienstag](Dokumentation/Leben150.md)** bringt 100 eigene TATARUS-Organismen, einen Stadtplan mit 100 Orten, Lebensgeschichten und ein kontrolliertes Simulationsexperiment.
- **[Kampagne VI](Dokumentation/Modi150.md)** hat 60 Kapitel, zwölf Bosse und acht Enden. Alle sechs Geschichten umfassen 181 Kapitel. In der Büro-Olympiade warten zwölf Sportarten und ein Zehnkampf.
- **[Personal](Dokumentation/Figuren150.md)** umfasst 100 Figuren mit je 40 Outfits, 200 besondere Paare und 20 KI-Stufen.
- **[Netzwerk](Dokumentation/Mehrspieler.md)** verwendet Protokoll 14 mit bis zu acht aktiven Plätzen und 24 Zuschauern. Im Großkampf und in drei Viererregeln korrigiert der Host verspätete Eingaben per Rollback.
- **Sammlung** umfasst 1.500 Karten, 2.500 Erfolge, 250 Geheimnisse und 150 Musikarrangements. Für eigene Musik gibt es einen optionalen [Import mit FFmpeg](Dokumentation/Leben150.md#profil-und-eigene-musik).

## Rückblick auf 1.4.0 · Montag – Die Hölle hat wieder geöffnet!

**Montag, 08:01 Uhr.** Eine Rundmail an die ganze Firma. Ingo klickt auf „Allen antworten“. Bis zum Frühstück sind es 17.842.391 ungelesene Nachrichten.

| Eine Schicht mit Ralf | Der Montag des Grauens |
| :---: | :---: |
| [![TATARUS-Monitor mit Ralfs Puls und Lernstand](Dokumentation/images/leben140.png)](Dokumentation/Leben140.md) | [![Fünfte Kampagne](Dokumentation/images/modi140-montag.png)](Dokumentation/Modi140.md) |

- **Leben** bringt 80 getrennte Organismen aus [TATARUS Research](Tatarus/Herkunft.md) ins Spiel. Wähle im Live-Monitor einen Kollegen, erlebe seine Reaktion auf Hilfe oder Streit und folge ihm in einen der 40 Räume. Sein Zustand bleibt im lokalen Profil erhalten.
- **[Kampagne V](Dokumentation/Modi140.md)** hat 40 Kapitel, zehn Bosse und vier Enden. Alle fünf Geschichten lassen sich auch mit Computerbesetzung spielen.
- **[Kampfschule](Dokumentation/Figuren140.md)** zeigt die neuen Kollegen, 100 Team-Finales und Ralfs Forschungsformen. 80 Rollen haben je 30 Outfits.
- **Firmenleitung** lässt dich den Lohn, die Pausen und den Kaffeepreis festlegen. Schalte in den Beobachtermodus und verfolge, wie sich die nächste Schicht entwickelt.
- **[Spielnetz](Dokumentation/Mehrspieler.md)** nutzt Protokoll 12. Verwende auf allen Rechnern dieselbe Spielversion. Für den lokalen Campus sind keine Server nötig.
- **Sammlung** umfasst 800 Karten, 1.500 Erfolge, 102 Geheimnisse und 120 Musikarrangements.

## Rückblick auf 1.3.0 · Die Nachtschicht schlägt zurück!

**Freitag, 21:59 Uhr.** Ralf installiert ein Update. Die Türen verriegeln sich. Der Kaffeeautomat verlangt Administratorrechte. Du hast 30 Kapitel, um den Feierabend wieder einzuschalten.

| Projekt Nachtschicht | Ein ganz normaler Arbeitstag |
| :---: | :---: |
| ![Die vierte Kampagne](Dokumentation/images/modi130-projekt-nachtschicht.png) | ![Stefan bittet um fünf Minuten](Dokumentation/images/modi130-arbeitstag.png) |

- **[Kampagne IV](Dokumentation/Modi130.md)** bringt zehn Bosse und zwölf Enden. Im Menü Operation Feierabend wechselt Tab zwischen vier Geschichten mit insgesamt 81 Kapiteln.
- **[64 Figuren](Dokumentation/Figuren130.md)** haben jeweils 25 Outfits. Entdeckt 50 gemeinsame Angriffe, rettet eure Partner von der Kante und ruft nach dem Kampf mit F4 den KI-Trainer auf.
- **[Nacht](Dokumentation/Studio130.md)** führt in 20 Räume. Liefert Pakete, forscht in Ralfs Büro und baut eigene Kampagnen mit Bühnenobjekten und verzweigten Kapitelplänen.
- **[Spielnetz](Dokumentation/Mehrspieler.md)** unterstützt sieben Varianten für acht aktive Plätze und 16 Zuschauer. Sprachchat, lokale Untertitel und ein dedizierter Server sind optional.
- **[Soundtrack](assets/Orchester.json)** spielte in 1.3.0 bereits 100 Arrangements aus 55 frei verfügbaren Aufnahmen. Die Musikbank läuft offline.

## Kampf und Bildtakt

Das Spiel stimmt die Eingabeabfrage auf den Bildwechsel ab. VSync bleibt aktiv. Bei hohem Zeichenaufwand startet der nächste Durchlauf früher. Die Warnweste schützt jetzt auch nach dem ersten endgültigen Ausscheiden in einer Viererrunde volle 3,5 Sekunden.

Sobald jemand bei Feierabend zu viert endgültig ausscheidet, kommen die übrigen Figuren schneller in die Runde zurück. Gleichzeitige Schläge können beide treffen. In freien Viererkämpfen werden die Startpunkte ausgelost. Jede Figur hat ein eigenes Finale mit Vorwarnung. Die Werkstatt bietet fünf benennbare Plätze und die Karriere merkt sich den nächsten Einsatz. [Änderungen und Gegenmittel](Dokumentation/Neuerungen.md)

## Die erste Runde

1. Entpacke das Windows-x64-Paket vollständig in einen eigenen Ordner. Alternativ öffnet `Setup.ps1` einen Installationsdialog. Das Skript `Installieren.ps1` kopiert die Dateien ins Benutzerverzeichnis und erstellt eine Startmenü-Verknüpfung.
2. Starte `EPostChaos.exe`. Lass den Ordner `assets`, `SDL3.dll`, `libiconv-2.dll`, `EPostTLS.dll` und `Spielanleitung.pdf` im selben Ordner wie die EXE.
3. Unter **Spielen → Kampftutorial** findest du 24 praktische Übungen. Wähle mit **← →** eine Tastaturbelegung oder einen angeschlossenen Controller. **F12 / Y** öffnet die Tastenbelegung, **F2 / Start** speichert sie für das gesamte Spiel. Mit **F3 / X** kannst du die sieben Kampfaktionen vorab ausprobieren. **Esc / Back** führt aus dem Test zur Auswahl zurück. **Enter / A** startet den Kurs. Mit **Tab / Back** überspringst du eine Station. Zum Wiederholen drückst du **R** oder im Pausenmenü **X**. Der Fortschritt von **Erster Arbeitstag** bleibt erhalten.
4. Wähle **Schnellspiel** und drücke im Schichtplan <kbd>Enter</kbd>. Du spielst Kaffee-Klaus gegen Techniker Torsten. Beide starten mit drei Leben.

**Zu zweit an einem PC** wechselt ihr mit **→** zu P2 und wählt mit der Leertaste **Tastatur 2**. Für drei oder vier Personen aktiviert ihr weitere Plätze und weist Gamepads zu. [So sieht der Schichtplan aus.](Dokumentation/images/schichtplan110.png)

**Nur zuschauen?** Wähle mit <kbd>F2</kbd> einen der 100 Modi und starte mit <kbd>F6</kbd>. Der Computer übernimmt alle Plätze für diese Runde. Eure Gerätebelegung bleibt erhalten.

## Steuerung

| Aktion | T1 | T2 | Pad |
| --- | :---: | :---: | :---: |
| Laufen | A / D | ← / → | Stick / D-Pad |
| Springen | W | ↑ | A |
| Angriff | F | K | X |
| Spezial, Rettung oder Finale | G | L | Y |
| Ladeschlag | H | J | RB |
| Blocken | S | ↓ | B |

T1 und T2 sind die beiden Tastaturbelegungen. Die Gamepad-Tasten folgen der Xbox-Anordnung. Mit <kbd>F12</kbd> änderst du die Belegung. <kbd>F1</kbd> zeigt deine aktuellen Kampftasten.

> **Rettung am Rand**
> Drücke in der Luft ein zweites Mal die Sprungtaste. Reicht das nicht, drücke neben der Bühne die Spezialtaste. Die Rettung hat Vorrang vor deinem Finale und steht nach der Landung wieder bereit.

## 100 Spielmodi

Die [20 neuen Modi](Dokumentation/Modi150.md) reichen von „Feierabend-Royale“ bis „Der letzte Arbeitstag“. Wähle aus **100 Figuren** und **99 festen Arenen** oder baue in der **Werkstatt** mit <kbd>F3</kbd> deine eigene Bühne. In der Karriere sind die Schauplätze festgelegt.

| Gemeinsam oder gegeneinander | Ziel |
| --- | --- |
| **Feierabend** | Wer zuletzt noch Leben übrig hat, gewinnt. |
| **Zeitvertrag** | Hol bis zum Schichtende die meisten Punkte. Ein K. o. bringt einen Punkt, ein Absturz kostet einen. |
| **Schichtduell** | P1 und P3 treten gegen P2 und P4 an. Das eigene Team ist vor deinen Treffern sicher. |
| **Portojagd** | Sammle die meisten Marken. Ein Treffer kostet eine Marke, ein Absturz die Hälfte deines Vorrats. |
| **Chefvisite** | Zerlegt gemeinsam den mechanischen Bürostuhl. Achtet auf Stempel, Aktenregen und Bodenwellen. |

| Neue Herausforderungen | Ziel |
| --- | --- |
| **Operation Feierabend** | Befreit das Team in zehn Kapiteln aus der Firma. |
| **Firmenpokal** | Gewinnt die K.-o.-Duelle im Turnierbaum. |
| **Nachtschicht** | Übersteht die Wellen gemeinsam und wählt Verstärkungen. |
| **Chef für einen Tag** | Tragt die Krone länger als die anderen. |
| **Paket-Raubzug** | Liefert das Paket am eigenen Tor ab. |
| **Der Saboteur** | Enttarnt die Person, die eure Schalter sabotiert. |
| **Büro-Fußball** | Befördert den Papierball ins gegnerische Tor. |
| **Schichtroulette** | Passt euch alle 30 Sekunden an neue Figuren und Regeln an. |
| **Kollegen-Kombo** | Ladet die Teamleiste und schlagt gemeinsam zu. |
| **Chaos-Sandbox** | Experimentiert mit 600 Ereignissen, Schwerkraft, Größe, Tempo und Schaden. |
| **Zombie-Nachtschicht** | Haltet gemeinsam sechs Wellen vom Ausgang fern. |
| **Wer hat den Kaffee geklaut?** | Sammelt Indizien und stellt den Dieb. |
| **König der Kantine** | Kontrolliert allein die wandernde Zone. |
| **Das letzte Paket** | Gebt das Paket vor der Explosion ab. |
| **Würfelwahnsinn** | Passt eure Taktik alle 20 Sekunden an neue Regeln an. |
| **Gabelstapler-Rennen** | Wechselt die Spur und gewinnt drei Runden im Lager. |
| **Verteidigt die Kantine!** | Schützt das Buffet mit ausbaubaren Imbissen. |
| **Boss-Rush** | Besiegt 14 Bosse mit einem Vorrat an Leben. |
| **Präzisionsschicht** | Trefft eure zehn beweglichen Ziele in 75 Sekunden. |
| **Bürostuhl-Battle-Royale** | Bleibt mit 16 Stühlen im schrumpfenden Kreis. |
| **Feierabend-Royale** | 32 Kollegen wollen das freie Wochenende. Wer bleibt übrig? |
| **Der Maulwurf** | Finde den Verräter, bevor der Betrieb zusammenbricht. |
| **Büro-Horror** | Entkomme der Firma bei Nacht. |
| **Paket-Bowling** | Wirf die Kollegen durch die Pakete. |
| **Chef gegen alle** | Die Belegschaft gegen den Chef! |
| **Boden ist Kaffee** | Rette dich vor dem heißen Kaffee! |
| **Schichtüberleben** | Überlebe die Wellen und wähle Verstärkungen. |
| **Zeitreise** | Besiege dein früheres Ich. |
| **Maschinenaufstand** | Verteidige den Betrieb gegen die Maschinen. |
| **Betriebsolympiade** | Zehn Disziplinen, eine Medaille. |
| **Verstecken** | Tarne dich als Bürogegenstand. |
| **Kaffee-Kartell** | Kontrolliere die Kaffeeversorgung. |
| **Paket-Pong** | Schick das Paket zurück! |
| **Weltraumschicht** | Kämpfe in Schwerelosigkeit. |
| **Der letzte Azubi** | Überlebe als Azubi gegen alle! |

[Kampagne VI](Dokumentation/Modi150.md) · [Kampagne V](Dokumentation/Modi140.md) · [Kampagne IV](Dokumentation/Modi130.md) · [Kampagne III](Dokumentation/Modi120.md) · [Grundregeln und Kampagne I](Dokumentation/Modi100.md) · [Neue Modi und Kampagne II](Dokumentation/Modi110.md)

| Neue Modi | Spielziel und Eingaben |
| --- | --- |
| Der große Betriebsausflug | Im Team fünf Schalter am Bus treffen, sechs markierte Kollegen einsammeln und drei Gepäckstücke an die Tore liefern. |
| Kündigungs-Royale | 64 Bewerber gleichzeitig, ein Vertrag. Links und Rechts lenken, Sprung gibt Schub nach oben, Block nach unten. Ein Schlag mit Richtung rammt andere Stühle. Bis zu vier Plätze sind direkt steuerbar. |
| Capture the Coffee | Kaffee am gegnerischen Automaten abholen und zur eigenen Farbe zurückbringen. Treffer unterbrechen den Transport. Vier Rückgaben gewinnen. |
| Der verrückte Paketdienst | Das Paket in der Mitte aufnehmen und am leuchtenden Tor abgeben. Ein Treffer auf den Träger übernimmt die Lieferung. Fünf Zustellungen gewinnen. |
| Büroimperium | **Block + Schlag** investiert in Versand und steigert den Umsatz. **Block + Ladeschlag** baut die Forschung für härtere Treffer aus. **Block + Spezial** investiert in Personal und senkt den Stress. Jede Investition kostet drei Euro. Eine wechselnde Boombranche verdoppelt ihren Wertbeitrag. Treffer können Geld übertragen. |
| Die letzte Kaffeebohne | Die Bohne aufnehmen und insgesamt 60 Sekunden behalten. Ein Treffer kann sie auf den Angreifer übertragen. |
| Geisterschicht | Wer ausscheidet, steuert einen Geist mit Links und Rechts. An der goldenen Maschine löst ein Schlag eine Paketattacke aus. Gewinnen kann nur der letzte Überlebende. |
| Die große Inventur | Die Kisten über der eigenen Statuskarte zählen. **Block + Schlag** am passenden Regal sortiert sie ein. Ein Irrtum kostet einen Punkt. Am roten Regal verteilt dieselbe Aktion die Bestände der Gegner neu. Zehn richtige Lieferungen gewinnen. |
| Büro-Kart-Rennen | Hoch und Runter wählen einen Platz. Links und Rechts ändern das Fahrzeug. Der Bürostuhl wechselt rasch die Spur, der Hubwagen fährt schneller und der Gabelstapler kommt besser durch Sperren. Drei Runden mit Gas nach rechts, Sprung und Block für die Spur, Schlag für die Abkürzung und Spezial für Fundstücke. |
| Der Boden verschwindet | Betretene Bodenplatten und obere Plattformen werden rot und brechen nach kurzer Zeit weg. Bis zum Nachwachsen auf eine andere Fläche wechseln. |
| Chef gegen Betriebsrat | Auf der Startkarte die Leitung bestimmen oder auslosen. Bei 100 Prozent mit **Block + Spezial** als Chef die Spezialangriffe der anderen sperren. Der Betriebsrat kann stattdessen einen heilenden Streik ausrufen und den Chef kurz stoppen. |
| Entwickler gegen Bugs | Ralf führt das Team durch fünf Fehlerwellen. Die kleinen Programme greifen an, feuern und stören eure Spezialaktionen. |
| Infektion – Montagvirus | Der erste Infizierte ist grün markiert. Berührung verbreitet den Virus. Neu Infizierte bekommen eine kurze Verzögerung, bevor sie selbst ansteckend sind. Mindestens ein gesunder Platz muss bis zum Ablauf durchhalten. |
| Büro-Golf | Mit Links und Rechts die Richtung wählen. Schlag halten und loslassen. Die goldene Anzeige zeigt die Kraft. Spezial spielt einen kurzen Putt. Drei Löcher mit möglichst wenigen Schlägen gewinnen. Bei Gleichstand zählt die frühere Ankunft. |
| Das perfekte Team | Zwei Zweierteams spielen mit elastischen Netzwerkkabeln. Bei großer Entfernung ziehen sich die Partner gegenseitig zurück. In der Nähe lädt die Finalleiste. Freie Plätze besetzt die KI. |
| Unsichtbare Kollegen | Schritte hinterlassen kurze Abdrücke und Geräusche. Angriffe und Treffer verraten die Position. K. o. zählen positiv, Stürze negativ. |
| Zeitlupe-Chaos | Jeder durchgekommene Treffer bremst die Zeit kurz. Es zählen K. o. minus Stürze. |
| Maschinenführer | Links und Rechts lenken, Sprung und Block bewegen die Maschine nach oben und unten. Schlag feuert auf den nächsten Gegner. Spezial saugt beim Reinigungsroboter Gegner an, repariert den Panzer oder rammt mit dem Laderoboter. |
| Die längste Nachtschicht | Eine fortlaufende Koop-Serie mit Lieferungen, Schaltern und Kontrollzonen. Jede vierte Tür führt in eine Bosskammer. Nach einem Sieg erhöht ihr Tempo, Erholung, Schutz oder das Lebenskonto. Bei einer Niederlage endet die Serie. Die Bestleistung bleibt gespeichert. |
| Der große Firmenkrieg | Auf der Karte ein freies Gebiet auswählen. Im Kampf zählt die Zeit mit eigener Mehrheit in der markierten Zone. Jede gewonnene Partie sichert die Abteilung. Wer zuerst fünf der neun Gebiete kontrolliert, übernimmt die Firma. |

| Allein auf P1 | Ziel |
| --- | --- |
| **Einarbeitung** | Übe ohne Zeitlimit am Dummy oder gegen den Computer. |
| **Express-Check** | Triff zehn rote Zielbriefe, bevor die Zeit abläuft. |
| **Karriere** | Bestehe sechs Einsätze von der Probezeit bis zum Chefkampf. |
| **Dauerschicht** | Wirf möglichst viele Gegner hintereinander aus der Arena. |

| Portojagd in der Servernacht | Eigene Arena in der Werkstatt |
| :---: | :---: |
| [![Goldene Marken schweben zwischen den Plattformen im Serverraum.](Dokumentation/images/portojagd.png)](Dokumentation/images/portojagd.png) | [![Die gelbe Plattform kann in der Werkstatt verschoben und in der Breite verändert werden.](Dokumentation/images/werkstatt.png)](Dokumentation/images/werkstatt.png) |

## Online spielen und sprechen

> [!IMPORTANT]
> Teile Einladungen nur über einen vertrauten Kanal. Der Broker sieht die Quelladressen immer. Bei Direktverbindungen können Host und Gast ihre IP-Adressen sehen. **Nur Relay** ist voreingestellt.

**Privater Internetraum** · Richtet einen [eigenen Broker](KRVN/docs/Broker.md) ein. Es gibt keinen öffentlichen Standardbroker. Kopiere als Host die Brokeradresse mit Port und drücke unter **Online spielen** die Taste **I**. Prüfe die Adresse, bestätige mit **Enter** und kopiere die Einladung mit **C**. Gäste fügen sie mit **Strg+V** ein und prüfen den Broker vor dem Bestätigen. [Anleitung ab Seite 699](Spielanleitung.pdf#page=699)

**LAN oder privates VPN** · Ein Host und bis zu drei Gäste spielen ohne Konto. Für den Großkampf öffnet der Host nach dem Raumstart mit **D → 8** acht Plätze und startet nach dem Beitritt mit **8**. Die Acht-Personen-Runde kann auf einem Spieler-PC oder dedizierten Server laufen. Für private Gruppen ist ein [eigenes Relay](Dokumentation/Mehrspieler.md#optionales-relay-für-private-gruppen) optional. Verwendet dieselbe Spielversion. Der Host muss über IPv4 und TCP-Port `47931` erreichbar sein.

- **Raum eröffnen** – Freie Gastplätze auf **Aus** oder **Computer** stellen. Im Schichtplan <kbd>F5</kbd>, dann <kbd>H</kbd> drücken. Mit → die IPv4-Adresse wählen und mit **C** die Einladung kopieren.
- **Beitreten** – <kbd>F5</kbd>, dann <kbd>Strg + V</kbd>. Ziel prüfen und mit Enter bestätigen. Manuell mit B, Adresse und Code den Fingerabdruck separat vergleichen.
- **Headset testen** – Mit <kbd>O</kbd> die Einstellungen öffnen, mit <kbd>T</kbd> den Sprachtest starten und mit <kbd>P</kbd> die lokale Probe anhören. Im Raum schaltet <kbd>5</kbd> zwischen Sprechtaste und Automatik um.

Bei Solo-Einsätzen, Firmenpokal und reinen Computerpartien schauen die Gäste zu. Der [Mehrspieler-Leitfaden](Dokumentation/Mehrspieler.md) erklärt Platzvergabe, Sprachaktivierung und Verbindungsprobleme.

## Handbuch und Entwicklung

**[Developer-ZIP 2.1.0 herunterladen](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.1.0/EPostChaos-2.1.0-Developer.zip)** · [Dateigrößen und Prüfsummen](#downloads-für-210)

Das bereinigte Quellpaket enthält das KR-Projekt, TATARUS, die Serverquellen, die Musikbank und den Handbuchgenerator. Entpacke die ZIP und öffne `EPostChaos/EPostChaos.krproject` in der KR Compiler IDE. Die beiliegende `README.md` erklärt die Voraussetzungen und den ersten Build.

SHA-256 der Developer-ZIP · `fb1e6cfa05846afa493b49e0f5786944f3ca04cfb238282d39aee72b4f85a3fb`

- **[Bebildertes Handbuch](Spielanleitung.pdf)** · 710 Seiten mit [KI-Marathon](Spielanleitung.pdf#page=705), [Mittwoch](Spielanleitung.pdf#page=676), [Kampftutorial](Spielanleitung.pdf#page=643), [Wegweiser](Spielanleitung.pdf#page=355), [Sportarten](Spielanleitung.pdf#page=356), [100 Personalakten](Spielanleitung.pdf#page=436) und Registern für alle Modi, Arenen und Campusorte. Im Spiel öffnest du es mit <kbd>F8</kbd>. Eine [Textfassung](Spielanleitung.txt) liegt ebenfalls bei.
- **[Projekt bauen und testen](Dokumentation/Entwicklung.md)** · KR Compiler IDE, C++20, Rust, Go und SDL3. Der Leitfaden beschreibt den Windows-Build, die Tests und die Erzeugung des Handbuchs.

## Entwickler

**[Ralf Krümmel](https://github.com/kruemmel-python)** entwickelt E-POST CHAOS und die [KR Compiler IDE](https://github.com/kruemmel-python/KR-Compiler-IDE). Im Spiel findest du Ralf am Ende der ersten Seite der Figurenauswahl. Sein Spezialangriff **Doppelklick** schleudert zwei PC-Mäuse durch die Arena. Auf dem Rückweg können beide erneut treffen.

Unter <kbd>F7</kbd> → **Forschung** stellt Ralf [TATARUS](https://github.com/KR-Research-Labs/TATARUS-Research), [KR Mycelia Memory](https://github.com/kruemmel-python/KR-Mycelia-Memory), AURELIS und [Sub Quanten Gravitation](https://github.com/kruemmel-python/sub-quanten-gravitation) vor.

<!-- KR:BEGIN -->
## KR Language Analyzer

![Quellcode nach Dateisprache](Dokumentation/kr-languages.svg)

| Dateisprache | Dateien | Bytes | Anteil | Zeilen | Funktionen |
|---|---:|---:|---:|---:|---:|
| C++ | 374 | 4267024 | 86,6593 % | 88168 | 3180 |
| Python | 70 | 425342 | 8,6383 % | 7438 | 281 |
| PowerShell | 42 | 124816 | 2,5349 % | 2249 | 18 |
| Go | 19 | 95824 | 1,9461 % | 4024 | 130 |
| KR | 3 | 5039 | 0,1023 % | 148 | 10 |
| Shell | 5 | 3599 | 0,0731 % | 91 | 0 |
| Rust | 1 | 968 | 0,0197 % | 29 | 4 |
| C | 1 | 659 | 0,0134 % | 16 | 0 |
| Java | 1 | 635 | 0,0129 % | 15 | 1 |

**Sprachen innerhalb von KR** · Aufteilung der bereits gezählten KR-Dateien und Vorlagen in Bytes.

| Datei | C++ | Rust | Python | Go | Zwischenraum und Kommentare |
|---|---:|---:|---:|---:|---:|
| [KRVN/broker/main.kr.in](KRVN/broker/main.kr.in) | 1084 | 83 | 55 | 0 | 5 |
| [KRVN/examples/main.kr.in](KRVN/examples/main.kr.in) | 3072 | 83 | 55 | 0 | 5 |
| [main.kr](main.kr) | 399 | 123 | 0 | 0 | 75 |

Die Statistik zählt Quellcode aus dem Git-Index. Generierte Dateien bleiben separat. Funktionszahlen sind syntaktische Näherungen. GitHub Linguist verwendet eigene Regeln.

[Messmethode und lokaler Start](tools/kr-language-analyzer/) · [Einzelwerte in GitHub Actions](https://github.com/kruemmel-python/E-POST-CHAOS/actions/workflows/kr-languages.yml)
<!-- KR:END -->

## Lizenzhinweise

Für den Spielcode ist in diesem Projekt keine eigene Lizenz angegeben. Für den TLS-Baustein gilt die [OpenSSL-Lizenz](OpenSSL-Lizenz.txt). SDL3 lädt [GNU libiconv](libiconv-Lizenz.txt) aus dem Spielordner. Die [Lizenz von SDL3](SDL3-Lizenz.txt) liegt dem Windows-Paket bei.

Die [Musikaufnahmen](assets/Orchester.json) sind in [Keyboardia](https://github.com/adewale/keyboardia/blob/aa67598560f8eaf2509a3ad4bc73edee2f8bea8a/app/public/instruments/LICENSE.md) als CC0 ausgewiesen. Für jede Aufnahme sind das ursprüngliche Projekt, die Quelle und die SHA-256-Prüfsummen aufgeführt.

Für die [i18Token-Engine](Lokalisierung/i18Token/LICENSE) gilt die GNU AGPL v3.
