<h1 align="center">
  <img src="docs/images/e-post-chaos.png" width="100%" alt="E-POST CHAOS – Feierabend oder Eskalation!">
</h1>

<p align="center">
  <strong>2D-Plattformkampf für bis zu vier Spieler in der Spätschicht</strong><br>
  Windows x64 · 1.0.0 · Deutsch · Lokal &amp; online
</p>

<p align="center">
  <a href="https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v1.0.0/EPostChaos-1.0.0-Windows-x64.zip"><strong>Windows x64 herunterladen</strong></a> ·
  <a href="https://github.com/kruemmel-python/E-POST-CHAOS/releases/tag/v1.0.0">Release 1.0.0</a> ·
  <a href="./Spielanleitung.pdf">Spielanleitung (PDF)</a> ·
  <a href="./docs/Mehrspieler.md">Mehrspieler &amp; Headset</a> ·
  <a href="./Labor/README.md">Prüfstand</a>
</p>

[21 Figuren](docs/Figuren100.md) · [19 Spielmodi](docs/Modi100.md) · [Online-Räume](docs/Mehrspieler.md) · [Abnahme 1.0.0](docs/Abnahme100.md)

Kaffee-Klaus setzt zum Koffein-Sprint an. Kerstins Brief trifft dich ein zweites Mal auf dem Rückweg. Und während du noch überlegst, wer den Papierstau behebt, wechselt das Förderband die Richtung.

In **E-POST CHAOS** treibst du mit jedem Treffer den Stress deiner Gegner hoch. Je höher der Wert, desto weiter fliegen sie beim nächsten Treffer. Auch mit **100 % Stress** kannst du noch gewinnen. Ein Leben verlierst du erst, wenn du aus der Arena fliegst.

| Viererkampf in der Kuvertierhalle | Chefvisite in der Direktion |
| :---: | :---: |
| [![Vier Figuren kämpfen über dem Förderband. Unten stehen Stress und übrige Leben.](docs/images/kuvertierhalle.png)](docs/images/kuvertierhalle.png) | [![Zwei Spieler weichen dem Stempel des mechanischen Bürostuhls aus.](docs/images/chefvisite.png)](docs/images/chefvisite.png) |

## Neu in 1.0.0

![Das Hauptmenü mit Klaus, Rita, Torsten und Ralf am laufenden Band](docs/images/hauptmenue.png)

**15:56 Uhr. P.O.S.T. hat alle Pausen gestrichen.** Wählt in *Operation Feierabend* vor jedem Einsatz zwischen Unterschreiben und Vorpreschen. Die Unterschrift gibt euch Schutz, die Offensive bringt Zeit. Eure Entscheidungen bestimmen, welches der drei Enden ihr nach zehn Kapiteln seht.

| Firmenpokal für 4 bis 32 Teilnehmende | Replay-Studio mit freier Kamera |
| :---: | :---: |
| [![Turnierbaum](docs/images/turnierbaum.png)](docs/images/turnierbaum.png) | [![Ralf und Bodo im Replay-Studio](docs/images/replay.png)](docs/images/replay.png) |

- **Figureneditor** · Zehn neue Rollen, sieben zusätzliche Kostüme pro Rolle, eigene Sprüche und Ralfs TATARUS-Finale. [Alle Kombinationen](docs/Figuren100.md)
- **Werkstatt** · Wähle eine von 18 festen Arenen oder entwirf eine eigene mit beweglichen Plattformen, Fallen und Musik. Mit T spielst du sie sofort zur Probe.
- **Firmenleben** · Vier lokale Profile, 126 Erfolge, elf Karriereränge und eine Zeitung, die über eure letzte Schicht berichtet.
- **Replay-Studio** · Sichere die letzte lokal simulierte Partie auf einem von fünf Plätzen. Gehe Bild für Bild vor, springe zu K. o. und exportiere PNGs oder bis zu acht Sekunden stummes AVI.
- **Online** · Zwei zusätzliche Zuschauerplätze, LAN-Browser, Abstimmung, Teamkanal und Rückkehr nach einer Trennung. Alle PCs brauchen Version 1.0.0 und eine neue Einladung.

## Kampf und Bildtakt

Das Spiel stimmt die Eingabeabfrage auf den Bildwechsel ab. VSync bleibt aktiv. Bei hohem Zeichenaufwand startet der nächste Durchlauf früher. Die Warnweste schützt jetzt auch nach dem ersten endgültigen Ausscheiden in einer Viererrunde volle 3,5 Sekunden.

Sobald jemand bei Feierabend zu viert endgültig ausscheidet, kommen die übrigen Figuren schneller in die Runde zurück. Gleichzeitige Schläge können beide treffen. In freien Viererkämpfen werden die Startpunkte ausgelost. Jede Figur hat ein eigenes Finale mit Vorwarnung. Die Werkstatt bietet fünf benennbare Plätze und die Karriere merkt sich den nächsten Einsatz. [Änderungen und Gegenmittel](docs/Neuerungen.md)

## Die erste Runde

1. Entpacke das Windows-x64-Paket vollständig in einen eigenen Ordner. Alternativ kopiert das enthaltene Skript `Installieren.ps1` die Dateien ins Benutzerverzeichnis und erstellt eine Startmenü-Verknüpfung.
2. Starte `EPostChaos.exe`. Lass `SDL3.dll`, `libiconv-2.dll`, `EPostTLS.dll` und `Spielanleitung.pdf` im selben Ordner wie die EXE.
3. Wähle **Schnellspiel** und drücke im Schichtplan <kbd>Enter</kbd>. Du spielst Kaffee-Klaus gegen Techniker Torsten. Beide starten mit drei Leben.

**Zu zweit an einem PC** wechselt ihr mit **→** zu P2 und wählt mit der Leertaste **Tastatur 2**. Für drei oder vier Personen aktiviert ihr weitere Plätze und weist Gamepads zu. [So sieht der Schichtplan aus.](docs/images/schichtplan.png)

**Nur zuschauen?** Wähle mit <kbd>F2</kbd> einen der 19 Modi und starte mit <kbd>F6</kbd>. Der Computer übernimmt alle Plätze für diese Runde. Eure Gerätebelegung bleibt erhalten.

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

## 19 Spielmodi

Wähle aus **21 Figuren** und **18 Arenen** oder baue in der **Werkstatt** mit <kbd>F3</kbd> deine eigene Bühne. In der Karriere sind die Schauplätze festgelegt.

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
| **Chaos-Sandbox** | Experimentiert mit 30 Ereignissen, Schwerkraft, Größe, Tempo und Schaden. |

[Komplette Regeln und Kapitelhilfe](docs/Modi100.md)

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

Ein Host und bis zu drei Gäste spielen ohne Konto. Für private Gruppen ist ein [eigenes Relay](docs/Mehrspieler.md#optionales-relay-für-private-gruppen) optional. Verwendet dieselbe Spielversion. Der Host muss über IPv4 und TCP-Port `47931` erreichbar sein.

- **Raum eröffnen** – Freie Gastplätze auf **Aus** oder **Computer** stellen. Im Schichtplan <kbd>F5</kbd>, dann <kbd>H</kbd> drücken. Mit → die IPv4-Adresse wählen und mit **C** die Einladung kopieren.
- **Beitreten** – <kbd>F5</kbd>, dann <kbd>Strg + V</kbd>. Ziel prüfen und mit Enter bestätigen. Manuell mit B, Adresse und Code den Fingerabdruck separat vergleichen.
- **Headset testen** – Mit <kbd>O</kbd> die Einstellungen öffnen, mit <kbd>T</kbd> den Sprachtest starten und mit <kbd>P</kbd> die lokale Probe anhören. Im Raum schaltet <kbd>5</kbd> zwischen Sprechtaste und Automatik um.

Bei Solo-Einsätzen, Firmenpokal und reinen Computerpartien schauen die Gäste zu. Der [Mehrspieler-Leitfaden](docs/Mehrspieler.md) erklärt Platzvergabe, Sprachaktivierung und Verbindungsprobleme.

## Handbuch und Entwicklung

- **[Bebildertes Handbuch](Spielanleitung.pdf)** · 51 Seiten mit Figurenprofilen, Arenen, Kampftechniken und Übungen. Im Spiel öffnest du es mit <kbd>F8</kbd>. Eine [Textfassung](Spielanleitung.txt) liegt ebenfalls bei.
- **[Projekt bauen und testen](docs/Entwicklung.md)** · KR Compiler IDE, C++20, Rust und SDL3. Der Leitfaden beschreibt den Windows-Build, die Tests und die Erzeugung des Handbuchs.

## Entwickler

**[Ralf Krümmel](https://github.com/kruemmel-python)** entwickelt E-POST CHAOS und die [KR Compiler IDE](https://github.com/kruemmel-python/KR-Compiler-IDE). Im Spiel findest du Ralf in der Mitte der Figurenauswahl. Sein Spezialangriff **Doppelklick** schleudert zwei PC-Mäuse durch die Arena. Auf dem Rückweg können beide erneut treffen.

Unter <kbd>F7</kbd> → **Forschung** stellt Ralf [TATARUS](https://github.com/kruemmel-python/TATARUS-Research), [KR Mycelia Memory](https://github.com/kruemmel-python/KR-Mycelia-Memory), AURELIS und [Sub Quanten Gravitation](https://github.com/kruemmel-python/sub-quanten-gravitation) vor.

## Lizenzhinweise

Für den Spielcode ist in diesem Projekt keine eigene Lizenz angegeben. Für den TLS-Baustein gilt die [OpenSSL-Lizenz](OpenSSL-Lizenz.txt). SDL3 lädt [GNU libiconv](libiconv-Lizenz.txt) aus dem Spielordner. Die [Lizenz von SDL3](SDL3-Lizenz.txt) liegt dem Windows-Paket bei.
