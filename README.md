<h1 align="center">
  <img src="docs/images/e-post-chaos.png" width="100%" alt="E-POST CHAOS – Feierabend oder Eskalation!">
</h1>

<p align="center">
  <strong>Plattformkampf für vier Personen · Großkampf für bis zu acht PCs</strong><br>
  Windows x64 · 1.2.0 · Deutsch &amp; Englisch · Lokal &amp; online
</p>

<p align="center">
  <a href="https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v1.2.0/EPostChaos-1.2.0-Windows-x64.zip"><strong>Windows x64 herunterladen</strong></a> ·
  <a href="https://github.com/kruemmel-python/E-POST-CHAOS/releases/tag/v1.2.0">Release 1.2.0</a> ·
  <a href="./Spielanleitung.pdf">Spielanleitung (PDF)</a> ·
  <a href="./docs/Mehrspieler.md">Mehrspieler &amp; Headset</a> ·
  <a href="./Labor/README.md">Prüfstand</a>
</p>

[48 Figuren](docs/Figuren120.md) · [44 Spielmodi](docs/Modi120.md) · [Online-Räume](docs/Mehrspieler.md) · [Abnahme 1.2.0](docs/Abnahme120.md)

Kaffee-Klaus setzt zum Koffein-Sprint an. Kerstins Brief trifft dich ein zweites Mal auf dem Rückweg. Und während du noch überlegst, wer den Papierstau behebt, wechselt das Förderband die Richtung.

In **E-POST CHAOS** treibst du mit jedem Treffer den Stress deiner Gegner hoch. Je höher der Wert, desto weiter fliegen sie beim nächsten Treffer. Auch mit **100 % Stress** kannst du noch gewinnen. Ein Leben verlierst du erst, wenn du aus der Arena fliegst.

| Viererkampf in der Kuvertierhalle | Chefvisite in der Direktion |
| :---: | :---: |
| [![Vier Figuren kämpfen über dem Förderband. Unten stehen Stress und übrige Leben.](docs/images/kuvertierhalle.png)](docs/images/kuvertierhalle.png) | [![Zwei Spieler weichen dem Stempel des mechanischen Bürostuhls aus.](docs/images/chefvisite.png)](docs/images/chefvisite.png) |

## Neu in 1.2.0

**Freitag, 15:58 Uhr.** Ein Paket ist zum vierten Mal zurückgekommen. Auf dem Klebeband steht „Nicht öffnen“. Der Praktikant öffnet es. Jetzt hält das Sortiersystem die ganze Belegschaft für unzustellbare Ware.

| Operation Retouren-Rebellion | Acht Plätze im Großkampf |
| :---: | :---: |
| [![Kapitelkarte der dritten Kampagne](docs/images/retouren.png)](docs/images/retouren.png) | [![Acht Figuren mit eigenen Stress- und Energieleisten](docs/images/grosskampf.png)](docs/images/grosskampf.png) |

- **[Kampagne III](docs/Modi120.md)** umfasst 25 Kapitel, acht Bosse, neun Geheimarchive und acht Enden. Auf der Kapitelkarte wechselt ihr mit **Tab** zwischen den Geschichten.
- **[15 neue Rollen](docs/Figuren120.md)** erweitern das Team auf 48. Wählt Kostüme, Spezialvarianten und ein zweites Finale. 15 KI-Stufen stehen bereit.
- **[Die Firma](docs/Studio120.md)** erkundet ihr mit **F10**. Fahrt mit dem Aufzug, liefert Pakete aus und findet das verborgene Labor. Es gibt 300 Sammelkarten, 600 Erfolge und 60 Musikstücke.
- **[Studio](docs/Studio120.md)** bringt eine Meisterschule, euer eigenes Büro und E-POST CHAOS TV. Begleitet 48 Kollegen durch acht Ligen, tippt auf das Ergebnis und schaut euch die entscheidenden Sekunden noch einmal an.
- **[Chaos Studio](docs/Mods.md)** verbindet Plattformen zum Verschieben mit einem Editor für Figuren, Dialoge, Verzweigungen und Musik. Mit **T** spielt ihr eure Kampagne selbst. **F6** überlässt sie der KI.
- **[Spielnetz](docs/Mehrspieler.md)** bietet Nachrücken, Hostwechsel, vier eigene Ansagen und den separaten Großkampf. Für reguläre Partien und Turniere gibt es Serverbibliotheken für Windows und Linux.

## Kampf und Bildtakt

Das Spiel stimmt die Eingabeabfrage auf den Bildwechsel ab. VSync bleibt aktiv. Bei hohem Zeichenaufwand startet der nächste Durchlauf früher. Die Warnweste schützt jetzt auch nach dem ersten endgültigen Ausscheiden in einer Viererrunde volle 3,5 Sekunden.

Sobald jemand bei Feierabend zu viert endgültig ausscheidet, kommen die übrigen Figuren schneller in die Runde zurück. Gleichzeitige Schläge können beide treffen. In freien Viererkämpfen werden die Startpunkte ausgelost. Jede Figur hat ein eigenes Finale mit Vorwarnung. Die Werkstatt bietet fünf benennbare Plätze und die Karriere merkt sich den nächsten Einsatz. [Änderungen und Gegenmittel](docs/Neuerungen.md)

## Die erste Runde

1. Entpacke das Windows-x64-Paket vollständig in einen eigenen Ordner. Alternativ öffnet `Setup.ps1` einen Installationsdialog. Das Skript `Installieren.ps1` kopiert die Dateien ins Benutzerverzeichnis und erstellt eine Startmenü-Verknüpfung.
2. Starte `EPostChaos.exe`. Lass `SDL3.dll`, `libiconv-2.dll`, `EPostTLS.dll` und `Spielanleitung.pdf` im selben Ordner wie die EXE.
3. Wähle **Schnellspiel** und drücke im Schichtplan <kbd>Enter</kbd>. Du spielst Kaffee-Klaus gegen Techniker Torsten. Beide starten mit drei Leben.

**Zu zweit an einem PC** wechselt ihr mit **→** zu P2 und wählt mit der Leertaste **Tastatur 2**. Für drei oder vier Personen aktiviert ihr weitere Plätze und weist Gamepads zu. [So sieht der Schichtplan aus.](docs/images/schichtplan110.png)

**Nur zuschauen?** Wähle mit <kbd>F2</kbd> einen der 44 Modi und starte mit <kbd>F6</kbd>. Der Computer übernimmt alle Plätze für diese Runde. Eure Gerätebelegung bleibt erhalten.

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

## 44 Spielmodi

Wähle aus **48 Figuren** und **40 festen Arenen** oder baue in der **Werkstatt** mit <kbd>F3</kbd> deine eigene Bühne. In der Karriere sind die Schauplätze festgelegt.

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
| **Chaos-Sandbox** | Experimentiert mit 150 Ereignissen, Schwerkraft, Größe, Tempo und Schaden. |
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

[Regeln und Kampagne III](docs/Modi120.md) · [Grundregeln und Kampagne I](docs/Modi100.md) · [Neue Modi und Kampagne II](docs/Modi110.md)

| Allein auf P1 | Ziel |
| --- | --- |
| **Einarbeitung** | Übe ohne Zeitlimit am Dummy oder gegen den Computer. |
| **Express-Check** | Triff zehn rote Zielbriefe, bevor die Zeit abläuft. |
| **Karriere** | Bestehe sechs Einsätze von der Probezeit bis zum Chefkampf. |
| **Dauerschicht** | Wirf möglichst viele Gegner hintereinander aus der Arena. |

| Portojagd in der Servernacht | Eigene Arena in der Werkstatt |
| :---: | :---: |
| [![Goldene Marken schweben zwischen den Plattformen im Serverraum.](docs/images/portojagd.png)](docs/images/portojagd.png) | [![Die gelbe Plattform kann in der Werkstatt verschoben und in der Breite verändert werden.](docs/images/werkstatt.png)](docs/images/werkstatt.png) |

## Online spielen und sprechen

> [!IMPORTANT]
> Spiel und Sprachchat verwenden TLS 1.3. Teile Einladungen nur über einen vertrauten Kanal. Spielt mit vertrauten Personen im lokalen Netz oder über ein gemeinsames privates VPN.

Ein Host und bis zu drei Gäste spielen ohne Konto. Für den Großkampf öffnet der Host nach dem Raumstart mit **D → 8** acht Plätze und startet nach dem Beitritt mit **8**. Die Acht-Personen-Runde läuft auf einem Spieler-PC. Für private Gruppen ist ein [eigenes Relay](docs/Mehrspieler.md#optionales-relay-für-private-gruppen) optional. Verwendet dieselbe Spielversion. Der Host muss über IPv4 und TCP-Port `47931` erreichbar sein.

- **Raum eröffnen** – Freie Gastplätze auf **Aus** oder **Computer** stellen. Im Schichtplan <kbd>F5</kbd>, dann <kbd>H</kbd> drücken. Mit → die IPv4-Adresse wählen und mit **C** die Einladung kopieren.
- **Beitreten** – <kbd>F5</kbd>, dann <kbd>Strg + V</kbd>. Ziel prüfen und mit Enter bestätigen. Manuell mit B, Adresse und Code den Fingerabdruck separat vergleichen.
- **Headset testen** – Mit <kbd>O</kbd> die Einstellungen öffnen, mit <kbd>T</kbd> den Sprachtest starten und mit <kbd>P</kbd> die lokale Probe anhören. Im Raum schaltet <kbd>5</kbd> zwischen Sprechtaste und Automatik um.

Bei Solo-Einsätzen, Firmenpokal und reinen Computerpartien schauen die Gäste zu. Der [Mehrspieler-Leitfaden](docs/Mehrspieler.md) erklärt Platzvergabe, Sprachaktivierung und Verbindungsprobleme.

## Handbuch und Entwicklung

- **[Bebildertes Handbuch](Spielanleitung.pdf)** · 115 Seiten mit Figurenprofilen, Arenen, Kampftechniken und Übungen. Im Spiel öffnest du es mit <kbd>F8</kbd>. Eine [Textfassung](Spielanleitung.txt) liegt ebenfalls bei.
- **[Projekt bauen und testen](docs/Entwicklung.md)** · KR Compiler IDE, C++20, Rust und SDL3. Der Leitfaden beschreibt den Windows-Build, die Tests und die Erzeugung des Handbuchs.

## Entwickler

**[Ralf Krümmel](https://github.com/kruemmel-python)** entwickelt E-POST CHAOS und die [KR Compiler IDE](https://github.com/kruemmel-python/KR-Compiler-IDE). Im Spiel findest du Ralf am Ende der ersten Seite der Figurenauswahl. Sein Spezialangriff **Doppelklick** schleudert zwei PC-Mäuse durch die Arena. Auf dem Rückweg können beide erneut treffen.

Unter <kbd>F7</kbd> → **Forschung** stellt Ralf [TATARUS](https://github.com/kruemmel-python/TATARUS-Research), [KR Mycelia Memory](https://github.com/kruemmel-python/KR-Mycelia-Memory), AURELIS und [Sub Quanten Gravitation](https://github.com/kruemmel-python/sub-quanten-gravitation) vor.

## Lizenzhinweise

Für den Spielcode ist in diesem Projekt keine eigene Lizenz angegeben. Für den TLS-Baustein gilt die [OpenSSL-Lizenz](OpenSSL-Lizenz.txt). SDL3 lädt [GNU libiconv](libiconv-Lizenz.txt) aus dem Spielordner. Die [Lizenz von SDL3](SDL3-Lizenz.txt) liegt dem Windows-Paket bei.
