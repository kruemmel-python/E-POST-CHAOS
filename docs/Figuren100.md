# Figuren, Spezialangriffe und Editor

## Eigene Kolleginnen und Kollegen

Im Hauptmenü unter **Extras → Figureneditor** wählst du einen Kampfstil. Zu jeder der 21 Rollen kannst du in deinem Profil eine eigene Variante speichern. Die Rolle legt Gewicht, Tempo, Reichweite, Spezialangriff und Finale fest. Ein anderes Werkzeug oder ein größerer Körper ändert die Trefferzone nicht. Alle Plätze mit derselben Rolle zeigen auf deinem Rechner dieselbe Variante. Spitznamen, eigene Sprüche und Kleidung bleiben lokal.

Mit **↑ ↓** wählst du ein Feld und mit **← →** änderst du es. Ein Klick auf einen Pfeil wechselt ebenfalls den Wert. In den Feldern **Rufname** und **Spruch** startet Enter die Texteingabe. Enter bestätigt den Text, Esc verwirft die Eingabe. Ein leeres Feld verwendet den Standardtext. Ein Rufname darf bis zu 20 UTF-8-Bytes und ein Spruch bis zu 40 UTF-8-Bytes belegen. Umlaute benötigen jeweils zwei Bytes.

**Enter** außerhalb der Textfelder oder ein Klick auf **Übernehmen** speichert alle bearbeiteten Varianten und wählt die aktuelle Figur für den markierten Platz. **Entf** setzt die Vorschau der aktuellen Figur zurück. **Esc** verlässt den Editor ohne Speichern. **Tab** öffnet die Hilfe zu Ralfs Tastenkombinationen.

- Frisur, Haarfarbe, Bart, Brille, Statur, Hautton und Werkzeug lassen sich einzeln wählen.
- **Stimme** regelt das Tempo der lokalen Windows-Sprachausgabe bei einem Sieg. Die Stimme des Headset-Chats bleibt unverändert.
- **Jubel** wählt die Animation auf dem Siegerpodest. **Emote** zeigt beim Blocken eine kurze Sprechblase.
- Die Auswahl wird neben dem Stempelpass in `Stempelpass.txt.Figuren` abgelegt. Beim Laden prüft das Spiel die Dateigröße, die Reihenfolge der Rollen, alle Wertebereiche sowie die Texte. Eine beschädigte Datei bleibt erhalten.

## Kostüme

Jede Rolle hat ihr Original und sieben zusätzliche Kostüme. Damit gibt es 147 Kostümvarianten für die 21 Rollen. Der Editor zeigt auch die noch gesperrten Varianten. Beim Speichern springt er zur ersten gesperrten Auswahl. Die Angaben beziehen sich auf abgeschlossene, im Stempelpass gewertete Spiele des aktiven Profils.

| Kostüm | Freigabe |
| --- | --- |
| Nachtschicht | Sofort |
| Homeoffice | Sofort |
| Freitag 15:59 | Eine Runde. Bei Angriffen und im Freitagsereignis fällt Konfetti. |
| Wikinger | Drei K. o. |
| TATARUS | Fünf Runden |
| KR Master | 15 Runden |
| Gold | 20 K. o. |

Die drei Aufgaben jeder Personalakte bleiben zusätzlich verfügbar. Einstieg erfordert einen Standardschlag, Technik einen Spezialtreffer. Die Meisteraufgabe steht bei der jeweiligen Figur. Die Nachtuniform, das Namensschild und der Goldausweis lassen sich in der Personalakte separat anlegen.

## Zehn neue Rollen

| Rolle | Spielweise und Spezialangriff | Finale |
| --- | --- | --- |
| Horst, Hausmeister | **Rohrbruch** schickt einen Wasserstrahl knapp über dem Boden nach vorn. | Land unter! |
| Dagmar, Datenschutz | **DSGVO-Tornado** springt an und schleudert Gegner auf beiden Seiten nach oben. | Löschfrist! |
| Bernd, Betriebsrat | **Zwangspause** trifft nach kurzem Anlauf im Umkreis und verlängert die Betäubung. | Streik! |
| Karin, Kantine | **Currywurst-Regen** fliegt im Bogen über den Boden. | Großküche! |
| Pascal, Praktikum | **Fehlerhafte Kopie** versendet zwei unterschiedlich schnelle Kopien. | Kopierschwarm! |
| Siggi, Werkschutz | **Zutritt verweigert** beginnt mit einer kurzen Deckung und endet mit einem Stoß. | Sperrzone! |
| Bodo, Buchhaltung | **Kostenexplosion** wirft eine Münze auf einer wellenförmigen Flugbahn. | Kassensturz! |
| Petra, Personal | **Abmahnungswelle** fächert Briefe in zwei Höhen auf. | Kündigungswelle! |
| Fred, Transport | **Expresszustellung** fährt mit der Sackkarre nach vorn. Vorsicht an der Kante. | Eilfracht! |
| Kevin, Digitalisierung | **Automatisierung** schickt eine Drohne los. Sie korrigiert ihre Höhe, bis sie am Gegner vorbeigeflogen ist. | KI-Übernahme! |

Eine Salve kann mehrere Gegner treffen. Derselbe Gegner bekommt aus einer Salve höchstens einen Treffer. Wie bei den bisherigen Figuren warnt das Finale 18 Simulationsschritte vor seinem ersten Treffer.

## Ralfs Werkzeugkasten

Drücke die angeführten Aktionen gleichzeitig. Die persönlichen Tasten und Gamepad-Belegungen gelten auch für diese Kombinationen.

| Eingabe | Wirkung |
| --- | --- |
| Spezial | **Doppelklick** wirft beide Mäuse. Auf dem Rückweg können sie erneut treffen. |
| Spezial + Block + Richtung | **Drag & Drop** zieht einen Gegner vor dir heran. Deckung schützt. |
| Spezial + Block | **Rechtsklick** kontert, wenn der Block im kurzen Zeitfenster einen Treffer abfängt. |
| Spezial + Sprung | **Strg + Z** versetzt dich an die Position vor 180 Simulationsschritten, also drei Sekunden bei normalem Spieltempo. Stress, Leben und Spezialleiste bleiben erhalten. Nach dem Start und nach jedem Wiedereinstieg wird der Verlauf neu aufgebaut. |
| Spezial + Schlag + Richtung | **Task-Manager** bremst das getroffene Ziel und sperrt kurz dessen Spezialangriff. |
| Spezial + Ladeschlag | **Bluescreen** wirft Gegner nach einer kurzen Vorwarnung nach oben. |
| Spezial + Schlag | **Compilerfehler** feuert drei Codefragmente als Fächer. |
| Spezial mit voller Leiste oder Stempelkarte | **TATARUS** dämpft die Szene, unterbricht die Musik und kündigt eine Schockwelle an. Die Schockwelle verursacht 14 % Stress. Die Mäuse fliegen in beide Richtungen. Die ausfliegenden Mäuse und die Schockwelle treffen jedes Ziel zusammen höchstens einmal. |

Die Rettung außerhalb der Bühne hat Vorrang. Ein geladenes Finale hat Vorrang vor den Tastenkombinationen. Wenn du die reduzierte Bewegung aktiviert hast, entfällt das bewegte Codefeld.

## Computergegner

Die Auswahl reicht von Praktikant über Azubi, Fachkraft, Profi, Schichtleiter und Geschäftsführer bis Unkündbar. Die gespeicherten Werte der drei bisherigen Stufen bleiben erhalten. Fachkraft, Schichtleiter und Unkündbar beobachten wiederholte Standard- und Ladeschläge. Je nach Kampfstil suchen sie den Nahkampf, halten Abstand oder reagieren mit Deckung und Kontern. Schichtleiter und Unkündbar erkennen sich nähernde Projektile anhand ihrer Position und Geschwindigkeit. Die KI liest keine Eingaben der anderen Plätze. Die Simulation verarbeitet ihre Aktionen mit denselben Regeln für Angriffe, Abklingzeiten und Deckung wie die Eingaben eines Menschen.

## Reproduzierbare Prüfung unter Windows

Nach einem aktuellen KR-Build im Projektverzeichnis mit PowerShell 7 aufrufen.

```powershell
./Labor/Figuren100.ps1 -Balance -Seed 824301
```

Der erste Ausgabepfad zeigt auf einen eigenen Testordner. Die Prüfung umfasst die Kombinationen, beide Blickrichtungen, vertauschte Verarbeitungsreihenfolge, Blocken und Verfehlen, alle sieben Stufen, die Personalakten, gleichzeitige Treffer und alle Finales. Der Editor-Test nutzt einen SDL-Software-Renderer, speichert Vorschauen und vergleicht die Pixel der 168 Original- und Kostümdarstellungen. Er verwendet ein temporäres Profil.

Mit `-Balance` folgen 17.640 automatisierte Duelle. Jedes der 210 unterschiedlichen Paare tritt auf sechs klassischen Arenen und allen sieben Stufen mit vertauschten Plätzen an. Die Einstellungen sind drei Leben, keine Gegenstände und keine Zufallsereignisse. `Duelle.csv` enthält jede Partie, `Bilanz.csv` die Siege und Unentschieden je Rolle. Eine gesonderte Folge in `Rita.csv` prüft Rita gegen Torsten in 3.360 Partien. Pro Stufe und klassischer Arena laufen die Startwerte 820001 bis 820020 in beiden Platzfolgen je einmal unter Standardbedingungen und einmal ohne Gegenstände und Ereignisse. Die Bilanz beschreibt diese Stichprobe. Sie belegt keine gleiche Gewinnchance in jeder Paarung.

### Ergebnisse des lokalen Figurenlaufs am 19. Dezember 2026

Mit dem oben angegebenen Startwert bestanden alle 331 Prüfungen zu Figuren und KI, alle 205 Prüfungen im Schichttest und alle 421 Prüfungen zu Editor, Speicherung und Darstellung. Die Matrix prüfte zusätzlich alle 21 Finales auf Vorwarnung, Treffer, Verfehlen, Ende und Rücksetzung. Die 168 gerenderten Original- und Kostümvarianten lieferten unterschiedliche Bildausschnitte. Der Software-Renderer prüft keine physische Audioausgabe und keine Bildwiederholrate eines Monitors.

| Testreihe | Duelle | Unentschieden | Ergebnis |
| --- | ---: | ---: | --- |
| Alle 21 Figuren, sieben Stufen | 17.640 | 9 | Sieganteile von 42,02 % bis 56,31 %, Ralf 50,00 % |
| Rita gegen Torsten, sieben Stufen | 3.360 | 3 | Rita 1.772 Siege und Torsten 1.585 Siege |
| Elf ursprüngliche Figuren, Profi, Standardregeln | 13.200 | 8 | Sieganteile von 43,79 % bis 55,88 % |
| Elf ursprüngliche Figuren, Profi, ohne Gegenstände und Ereignisse | 13.200 | 8 | Sieganteile von 45,04 % bis 58,13 % |

Alle 47.400 Duelle endeten innerhalb des Simulationslimits. Die beiden letzten Reihen liefen zusätzlich mit demselben Matrixprogramm über alle geordneten Paarungen der elf ursprünglichen Figuren, sechs klassische Arenen und die Startwerte 1 bis 20. In diesen beiden kleineren Direktvergleichen gewann Rita 114 von 240 beziehungsweise 116 von 240 Partien gegen Torsten. Über alle sieben Stufen gewann sie 52,74 % des gesonderten Paarvergleichs. In der Gesamtstatistik zählen Unentschieden zu allen gespielten Partien.
