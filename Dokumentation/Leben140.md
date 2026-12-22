# Leben in E-POST CHAOS 1.4.0

Am Montagmorgen fehlt Kaffee. Klaus sitzt in der Kantine, der Betrieb hat drei funktionierende Linien und die erste Schicht hat bereits eine Meinung zum Kaffeepreis. Öffne im Hauptmenü **Leben**.

## Einen Mitarbeiter begleiten

1. Öffne **TATARUS • Live-Monitor**. Wähle mit Links und Rechts eine Person. Oben und unten springen acht Plätze weiter.
2. Beobachte Puls und Atmung. Drücke **X** für Streit, **C** für eine Klärung oder **G** für Hilfe. Diese Eingaben werden als tatsächliche soziale Ereignisse gespeichert. Die Reaktion hängt vom bisherigen Zustand ab.
3. **Tab** zeigt die Charaktermerkmale und die Beziehungen derselben Person. **Enter** besucht sie. Auf dem Campus öffnet **L** den Monitor und **M** die Firmenleitung.
4. **S** im Monitor fordert eine Sicherung an. Warte auf „Gesichert“. Beim Wechsel des Profils und beim Beenden wird ebenfalls gespeichert.

![TATARUS mit Pulsverlauf und Messwerten aus dem Spiel](images/leben140.png)

Die Kurve zeigt die letzten 80 vom Spiel übernommenen Pulswerte. Sie skaliert mit dem angezeigten Bereich. Die Millisekundenangabe unter den Messwerten gilt für den letzten Rechenschritt der gesamten Gruppe auf dem Hintergrundthread. Die Bildrate lässt sich mit **Strg + F9** einblenden.

## Die Schicht steuern

| Bereich | Was du tun kannst |
| --- | --- |
| Firma leiten | Oben und unten wählen eine Position. Rechts erhöht, links senkt. Enter investiert. Die Beträge rechts sind einmalige Kosten. Löhne wirken in der Abrechnung. |
| Firma sich selbst überlassen | Verfolge die gewählte Figur auf dem Plan. Die Zahl pro Raum ist die Belegung. Leertaste übernimmt die Figur, Enter besucht sie. |
| Forschungswelten | Wähle ein Experiment und starte mit Enter oder F6 für Computer. Tab öffnet den zugehörigen Campusraum. |
| Kollegen finden | Die zehn Merkmale und die letzte Freundschaft oder Auseinandersetzung stehen neben der Figur. |
| Die Schichtschau | Wähle mit den Pfeiltasten aus zehn Ressorts. Enter öffnet die Sportredaktion. H startet vorhandene Highlights. |
| Spielsuche & Favoriten | Tippe einen Teil des Namens. Entf löscht die Suche. Tab wechselt die Kategorie, F2 merkt einen Treffer, F3 ruft ihn ab. Enter übernimmt, F6 startet mit Computern. |

Auf dem Campus entspricht eine Sekunde einer Firmenminute. In der Firmenleitung, beim Zuschauen und in der Schichtschau schaltet **F6** zwischen einfachem, zehnfachem und sechzigfachem Tempo um. **G** wechselt das Wetter. Nach sieben Firmentagen beginnt die nächste Jahreszeit. Das beschleunigte Tempo gilt für den Betrieb. Ein Organismusschritt umfasst weiterhin 0,1 simulierte Sekunden.

Alle fünf Firmenminuten kann eine Begegnung entstehen. Alle 30 Minuten rechnet die Firma ab. Jede funktionierende Produktionslinie bietet Platz für fünf Arbeitseinheiten. Wartung behebt Ausfälle. Ein Gewitter kostet ein Viertel der Produktion. Bei null Moral wird gestreikt. Kaffee, Pausen, Lohn und Kantine beeinflussen die Stimmung. Ein Betriebsausflug bringt die Moral sofort auf 100.

Unter **Firma sich selbst überlassen** zeigt die Zeile unter der Moral den Kaffeevorrat und die Firmenminuten bis zur nächsten Bewertung. Bei 60-fachem Tempo entspricht eine halbe Firmenstunde einer halben Sekunde. Mit **M** öffnest du die Leitung.

Ab Version 1.5.2 nähert sich die Moral bei jeder Abrechnung dem Wert an, der zu den aktuellen Arbeitsbedingungen passt. Sie verändert sich um höchstens sechs Prozentpunkte pro Abrechnung. Neben Lohn, Pausen, Kantine und Kaffee zählen Störungen, Erschöpfung und tatsächlich genutzte Erholungszeiten der eingeteilten Schicht. Ein leerer Vorrat belastet die Stimmung, schließt eine Erholung bei üblichen Arbeitsbedingungen aber nicht aus. Bei anhaltendem Streik prüfe zuerst Pausen, Kaffeepreis und Lohn.

## Was TATARUS berechnet

Das native Modul verwendet für jede der 80 festen Rollen eine eigene Instanz von [SyntheticOrganism aus TATARUS Research](https://github.com/KR-Research-Labs/TATARUS-Research/tree/399f7ceae98c94a5b98337b4cf2cf74923813c36) und einen eigenen kontextabhängigen Lernspeicher. Die Simulation arbeitet mit 96 Neuronen und sechs Mikroschritten pro Beobachtung. Weitere Bestandteile sind NERVUS, Herz, Lunge, Kreislauf, Nieren, Stoffwechsel und soziale Bewertung. Die Messwerte beschreiben die Simulation.

- Bewegung, Position, Nähe, Treffer, Beleuchtung und Geräuschpegel stammen aus der Spielwelt. Die Simulation erhält keine Mikrofonaufnahmen.
- Vorsicht und Initiative können in einem lokalen Kampf die Entscheidung zwischen Block und Angriff verändern. Im Betrieb beeinflussen der innere Zustand und die sozialen Erfahrungen die Wege und die Zusammenarbeit. Die zehn Charaktermerkmale sind zusätzliche Spielwerte.
- Ein Team gewinnt gemeinsam. Spielt dieselbe Rolle auf beiden Seiten, wird kein widersprüchliches Ergebnis verbucht. Skins und Kopien gehören zur selben Rolle.
- Während Online-Partien, Replays, Pausen und Mod-Vorschauen ruht die lokale Organismussimulation. Das Profil eines Mitspielers wird nicht ausgetauscht. Die Messung im Prüflabor und der Wettbewerb bleiben von den persönlichen KI-Entscheidungen getrennt.

## Wo die Daten liegen

Der erste Spielstand liegt unter `%APPDATA%\KR\EPostChaos`. Weitere Profile nutzen die Unterordner `Profil-2` bis `Profil-4`. Der Ordner `TATARUS-140` enthält zwei abwechselnd beschriebene Generationen. Eine vollständige Sicherung umfasst alle 80 Mitarbeiter. Zwei Generationen benötigten im kurzen Test zusammen rund 135 MiB. Der tatsächliche Platzbedarf hängt vom Lernstand ab.

Die automatische Speicherung erfolgt etwa alle fünf Minuten während der Simulation. Wenn die jüngste Generation nicht geladen werden kann, versucht das Spiel die ältere. Sind beide gespeicherten Generationen unlesbar, wird der bestehende Bestand vor Überschreiben geschützt. Ein zweiter Prozess darf die Organismusdaten desselben Profils nicht gleichzeitig ändern.

**Umzug auf einen anderen Rechner** – Beende das Spiel und kopiere den gesamten Profilordner einschließlich `TATARUS-140`. Die kompakte Exportfunktion in Technik & Sicherung umfasst die klassischen Profildateien und die Favoriten. Die großen Organismusdateien bleiben separat. Schließe vor einem Versionswechsel das Spiel und behalte eine Kopie des bisherigen Profilordners.

Für den Betrieb gehören `EPostTatarus.dll` und die übrigen Laufzeitbibliotheken neben die EXE. Der Quellstand des Moduls mit Bauanleitung, Lizenz und Herkunft liegt in `TATARUS-Quellen.zip`.
