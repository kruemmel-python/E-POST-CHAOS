# E-POST CHAOS 0.9.0

- **Erster Arbeitstag** führt in acht Stationen zum ersten selbst gewonnenen Duell.
- **Personalakten** führen für alle elf Figuren drei Aufträge und kosmetische Extras.
- **Durchsagen** reagieren auf Stress, Gegenwehr, Ausfälle und den Sieger. Untertitel funktionieren unabhängig von Windows-Stimmen.
- **Schichtabrechnung** zeigt sechs messbare Auszeichnungen. Gleichstände bleiben sichtbar.
- **Klang und Darstellung** bieten Figurenmotive, Siegesbewegungen und eine Schlussphase der Musik. Im Effektmenü lassen sich Bewegung und Ton anpassen.
- **Betriebsrat** lässt ausgeschiedene Menschen applaudieren und über die nächste Bühne abstimmen.
- Das Labor untersucht alle 55 Paarungen und trennt Modellwerte von Windows-Messungen. Die Anpassung betrifft zwei Spezialangriffe.
- **Balancekorrektur** · Ritas Wischsalto erreicht 118 statt 105 Pixel und schleudert Gegner kräftiger weg. Torstens Schlüsselwirbel erreicht 105 statt 118 Pixel und verursacht weiterhin 19 Stresspunkte. Rita verursacht 16. Die KI und der gezeichnete Bogen verwenden die neuen Reichweiten. Die Änderung gilt gegen alle Gegner.

Die Akte wechselt beim ersten Speichern auf EPOST_BOOK_3. Wer zu einer älteren Version zurückkehren möchte, sichert vorher den Profilordner. Online gilt Protokoll 7.

# Änderungen in 0.8.2

[Startseite](../README.md) · [Netzwerk](Mehrspieler.md) · [Build und Prüfung](Entwicklung.md)

## Eingaben und VSync

Bei 60 Hz liest das Spiel die Eingaben näher am nächsten Bildwechsel. Länger dauernde Bilder bekommen mehr Zeit zum Zeichnen. Nach einem Monitorwechsel prüft das Spiel die Frequenz erneut. Die Simulation behält ihre 60 Schritte pro Sekunde.

## Warnweste

Die Weste schützt auch nach dem ersten endgültigen Ausscheiden in einer Viererrunde 210 Schritte lang. Die kürzere Schutzzeit von 48 Schritten gilt nur für den Wiedereinstieg. Eine dabei aufgenommene Weste behält ihre volle Wirkung.

## Änderungen aus 0.8.1

### Kürzere Wartezeiten

Bei Feierabend mit vier Teilnehmern geht es nach dem ersten endgültigen Ausscheiden schneller weiter. Nach einem weiteren Sturz wartet die betroffene Figur noch höchstens 30 Simulationsschritte und hat bei der Rückkehr bis zu 48 Schritte Schutz. In anderen Modi und bei weniger als vier Teilnehmern bleiben die bisherigen Zeiten erhalten.

Die unbewegten Teile des Hintergrunds in Servernacht, Laderampe und Direktion werden wiederverwendet. Spielfiguren, Beleuchtung der Server, Plattformen und Effekte werden weiter pro Bild berechnet.

## Vier mögliche Auftaktereignisse

Auch der Feierabendsprint kann die erste Überraschung sein. Dieselbe Überraschung kommt nie zweimal direkt hintereinander. Die Vorwarnung und die Option zum Abschalten bleiben erhalten.

Der mechanische Bürostuhl nutzt mehr von der Bühne, beginnt früher mit der Angriffsvorbereitung und bleibt nach einem Treffer zehn statt sieben Schritte geschützt. Die markierten Angriffe lassen dir weiterhin 72 Schritte zum Reagieren, in der zweiten Phase 54.

## Die erste Schicht

Enter startet wie gewohnt Klaus gegen Torsten. An den oberen Plattformen sind zwei Sprünge möglich. Nach dem zweiten Sprung rettet Spezial neben der Bühne, auch mit vollem Finale. Halte Block, um einen Schlag abzuwehren. Mit Block und Angriff wirfst du einen nahen Gegner hinter dich. In der Pause kannst du die aktuelle Belegung nachsehen.

## Figuren und Finale

Die Startphase des normalen Schlags dauert drei Schritte. Reichweite, Erholung und Rückstoß unterscheiden die Rollen. Jedes Finale warnt 18 Simulationsschritte lang, die Figur ist danach wieder verwundbar. Der Name erscheint beim Start und das Gegenmittel am unteren Rand. Ein Fehlschlag verbraucht die Ladung.

| Figur | Schlagweite / Erholung in Schritten | Finale und Einsatz | Risiko und Gegenmittel |
|---|---|---|---|
| Klaus | 89 px / 22 | Kaffeetsunami sprintet geradeaus durch die Gruppe. | Eine Richtung, darum über ihn springen. |
| Torsten | 82 px / 26 | Generalüberholung schleudert Gegner im Nahbereich nach oben. | Außerhalb des Wirbels abwarten. |
| Kerstin | 97 px / 21 | Expressversand schickt zwei Briefe in unterschiedlicher Höhe los. | Die Rückbahn ist fest. Beide Wege blocken. |
| Stefan | 98 px / 23 | Samstagsarbeit breitet sich vom Startpunkt aus. | Der äußere Rand kommt später an. Wegrollen oder hoch springen. |
| Ingo | 101 px / 20 | Systemfehler verschickt beidseitig Störsignale gegen das Spezial. | Über den niedrigen Strahl springen. |
| Rita | 96 px / 22 | Grundreinigung steigt mit einem Salto durch Plattformen. | Die Landung ist offen. Seitlich ausweichen. |
| Lutz | 85 px / 25 | Palettenlawine lässt fünf Pakete aus der Höhe fallen. | Die Reihen haben Lücken. Zwischen zwei Bahnen stehen. |
| Birgit | 99 px / 21 | Allen antworten schießt zwei schnelle Expressbriefe in entgegengesetzte Richtungen. | Beide bleiben auf einer Höhe. Springen. |
| Dieter | 89 px / 23 | Endlosdruck fächert fünf Geschosse vor ihm auf. | Nur eine Blickrichtung. Blocken oder hinter ihn rollen. |
| Alex | 92 px / 19 | War ich nicht versetzt ihn vorwärts und löst am Ziel einen kurzen Schlag aus. | Den Zielbereich verlassen oder blocken. |
| Ralf | 87 px / 23 | Kernelpanik beschleunigt beide Mäuse. Der Rückweg folgt der Figur. | Nach dem ersten Ausweichen auch den Rückflug beachten. |

Die automatischen Proben in [symmetrie.hpp](../Labor/symmetrie.hpp) prüfen je Figur die Warnung, einen nahen und einen verfehlten Angriff, das Ende und den Rundenwechsel.

## Kampfregeln

Bei vier aktiven Plätzen in Feierabend, Zeitvertrag und Portojagd lost das Spiel vor jeder Runde die Startpositionen aus. Die vier Startpunkte und ihre jeweiligen Rückkehrpunkte bleiben erhalten. Die Nummer über deiner Figur, dein Gerät und deine Rolle ändern sich dabei nicht. Im Schichtduell bleiben die Teampositionen fest.

- Alle Entscheidungen beziehen sich auf dieselbe Welt. Nach der Bewegung folgen die Kontakte und erst danach der Schaden. Gleichzeitige Schläge und Würfe treffen wechselseitig. Ein Wurf umgeht den Block. Rollen und Unverwundbarkeit bleiben wirksam.
- Mehrere unabhängige Kontakte addieren Stress. Horizontale Impulse werden mit Vorzeichen addiert und begrenzt. Vertikal gilt der stärkste Impuls. Bei einem geteilten höchsten Impuls verschiedener Angreifer entfällt die persönliche K.-o.-Gutschrift. Eine Tonersalve zählt je Ziel einmal. Briefe und Mäuse erhalten auf dem Rückweg eine neue Trefferchance.
- Bei einer Marke oder einem Gegenstand gewinnt die nächste Figur. Bei gleichem Abstand bleibt das Objekt liegen. Ein Trefferzeitpunkt kostet höchstens eine Marke. Gleichzeitige Bosstreffer werden vor dem Schutzfenster zusammengezählt. Pro Schritt kann nur ein Zielbrief abgeschlossen werden.
- Ein Sturz aus der Arena wird vor der Kontaktauflösung gewertet. Bereits abgefeuerte freie Projektile bleiben im Spiel. Der letzte gültige Angreifer erhält innerhalb von 240 Schritten einen K. o. Im Zeitvertrag zählt er einen Punkt, der Absturz kostet einen Punkt. Teams gewinnen gemeinsam mit dem letzten überlebenden Team. Fallen die letzten Gegner zusammen aus, gibt es ein Remis.
- Die KI reagiert mit getrennten, reproduzierbaren Zeitabständen und kann regulär laden. Änderungen an Partikeln beeinflussen keinen Spielzufall. Das erste Chaosereignis wird nach 11,5 Sekunden angekündigt und knapp zwei Sekunden später ausgelöst.

## Werkstatt, Karriere und Netzwerk

F3 bietet fünf benennbare Plätze mit Vorschau. Die Zahlen 1 bis 5 wählen einen Platz. L lädt, N benennt um und Enter speichert. Löschen mit Entf und Überschreiben erfordern eine Bestätigung. Am Pad wechselt die Zurück-Taste den Platz und Y lädt. Die bisherige Bühne bleibt auf Platz 1. Unspielbare Entwürfe müssen vor dem Speichern korrigiert werden.

Ein Karrieresieg speichert Figur, Regeln, Schwierigkeitsgrad und nächsten Einsatz. Beim erneuten Start setzt Enter fort, R wiederholt und N bestätigt einen Neustart. Im Regelmenü wechselt die Arenazeile zwischen drei Leben und der optionalen Ein-Leben-Herausforderung gegen Stefan. Der Chef wiederholt keine Attacke direkt. Seine Warnzeit beträgt in Phase eins 72 und in Phase zwei mindestens 54 Schritte.

Die direkte Verbindung verwendet Protokoll 6 über TLS 1.3. Für Einladungen im Raum C drücken, beim Gast unter F5 mit Strg + V einfügen, Ziel prüfen und Enter drücken. Das [Online-Handbuch](Mehrspieler.md) beschreibt den unabhängigen Fingerabdruckvergleich bei manueller Eingabe. Version 0.7.0 kann diesen Räumen nicht beitreten.
