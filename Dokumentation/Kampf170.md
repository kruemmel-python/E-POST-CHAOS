# KR Combat Laboratory · 1.7.0

Öffne im lokalen Schichtplan **J** oder gehe im Mittwochsmenü ins Kampflabor. Wähle mit Oben und Unten eine Zeile. Links und Rechts ändern den Wert, Enter löst die Aktion aus. Mit der Maus änderst du einen Wert über die Pfeile. Esc kehrt zurück.

## Stile für P1 bis P4

Die Auswahl gilt während dieser Sitzung je Platz für lokale klassische Duelle, Zeitkämpfe, Teams und Training. Figur und Arena gelten auch nach dem Verlassen im Schichtplan. Das Labor wechselt vorübergehend zu modernen Techniken und stellt deine Regeln anschließend wieder her. Netzspieler, Turniere, Tutorial und Großkampf behalten ihre bisherigen Regeln.

| Stil | Stärke | Preis |
|---|---|---|
| Klassisch | Bisheriges Timing und unveränderte KI | Kein Stilbonus |
| Offensiv | Der einfache Schlag trifft zwei Schritte früher. Die Erholung ist bis zu drei Schritte kürzer. Luftangriffe und der Anschluss in der Luft können früher beginnen. Die KI nutzt Erholungslücken. | 20 statt 16 Schildlast je Treffer, 23 statt 19 je Rolle |
| Taktisch | Mehr Luftkontrolle und Kantenreichweite, ein Schritt mehr perfektes Ausweichen, stärkerer Rückwärtswurf aus dem Griff. Die KI priorisiert Abwehr und Konter. | Zwei Schritte längere Erholung für Standardschlag und gerichtete Luftangriffe |

**Rückwärtswurf üben.** Starte mit modernen Techniken. Gehe auf den Gegner zu und drücke Block und Schlag mit Richtung. Halte den Schlag bis zum Griff, wechsle dann die Richtung und lasse den Schlag los. Ein kurzer Standwurf ohne gehaltenen Griff löst den Bonus nicht aus.

**Treffer lesen.** Die Richtungslinien bei offensivem oder taktischem Stil folgen dem Rückstoß. Die optionale verlängerte Zeitlupe greift bei einem besonders kräftigen Treffer auf dem letzten Leben ab 100 Prozent Stress. Ob der Treffer tatsächlich zum K.o. führt, bleibt offen. Bei reduzierter Bewegung entfallen beide Effekte.

## Labortraining

Der erste Platz verwendet die gewählte Steuerung oder bei fehlendem Gerät Tastatur 1. Der zweite Platz steht still, blockt, schlägt periodisch oder verwendet die Spiel-KI. Du kannst dieselbe Situation ohne Karrierebuchung und KI-Training erneut spielen.

| Taste | Funktion |
|---|---|
| F1 | Trefferzonen ein- oder ausblenden. Die gelbe Linie zeigt die Reichweite des Standardschlags, das kleine Quadrat den Bezugspunkt am Fuß. Rote Flächen zeigen Nahangriffe, gelbe Rechtecke Geschosse. Maske, Schutz und Teams können Treffer verhindern. |
| F2 | Pause oder weiter |
| F3 | Einen Simulationsschritt ausführen und anhalten |
| F4 | Geschwindigkeit in Zehnerschritten zwischen 10 und 100 Prozent wechseln |
| F5 | Aktuelle Situation im Arbeitsspeicher merken |
| F6 | Gemerkte Situation wiederherstellen, anfangs den Start. Beim Verlassen verfällt der Speicherpunkt. |
| Esc | Zurück zur Stilwahl |

Die Felder zeigen den letzten Stresszuwachs, die Rückstoßgeschwindigkeit beim Treffer in Pixeln pro Sekunde, Erholung (CD), Trefferschutz (INV) und Betäubung (STUN) in Spielschritten. Der Verlauf links enthält die jüngsten aktiven Befehle mit der Nummer des Schritts. J, H, S, B und + stehen für Sprung, Schlag, Spezial, Block und Laden. Die tatsächliche Tastenbelegung gilt weiterhin.

## KI-Vergleich

Wähle die Arena, die Stile für die beiden Kontrahenten, ein Paar, P1 gegen alle oder alle Paare sowie 1 bis 10 Startwerte. **Messen** startet einen eigenen Prozess mit niedriger Priorität. Ein Lauf mit allen Paaren umfasst 9.900 Duelle je Startwert auf der ausgewählten Arena. Jeder Startwert wird mit vertauschten Plätzen wiederholt. Stil A bleibt bei Figur A. Pro Duell gibt es ein Leben, Schwierigkeit 2 (interner Wert), keine Gegenstände, Zufallsereignisse oder Gefahren. Schluss nach maximal 18.000 Aufrufen der Simulation. Der Prozess läuft auch nach Schließen des Labors weiter.

**Bericht öffnen** öffnet den neuesten Ergebnisordner im Profil unter CombatLab. In Duelle.csv und Duelle.json kennzeichnet winner den Sieg von A (0), B (1), ein Remis (−1) oder einen nicht abgeschlossenen Kampf (−2). Die Rollen- und Arenennummern beginnen bei 1. side ist der Startplatz von A ab 0. Matrix.html zeigt offline die Punktequote aus Sicht der Zeile. Ein Remis zählt halb. Nicht abgeschlossene Kämpfe werden markiert und aus der Quote entfernt. Über den Dateidialog kannst du die JSON-Datei eines anderen Builds auswählen. Die Differenz in Prozentpunkten erscheint nur bei vollständigen, gleich konfigurierten Läufen in derselben Reihenfolge.

## Reproduktion

Labor/Kampflabor170.cpp wird wie Handbuch/illustrate.cpp mit den erzeugten KR-Headern, Rust-Bibliothek und den SDL- und Windows-Bibliotheken gebaut. In einem separaten Testordner mit den Laufzeit-DLLs starten. Der Test erzeugt zwei Kontrollbilder und startet aus dem eigenen Prozess heraus vier Messduelle. Er überprüft unter anderem die 100 Figuren in drei Stilen, Schlagzeitpunkt, Wiedererscheinen, Einzelbild, Zeitlupe, Zustandsabruf und eine erneut simulierte Flugbahn. Physische Controller werden dabei nicht verwendet.

### Gemessener Stand

Im Windows-Test bestanden 2.419 Prüfungen. In der Direktion liefen mit Startwert 1 und klassischem Stil alle 4.950 Paare beidseitig durch. Von 9.900 Duellen endeten 4.715 mit Sieg der niedrigeren Figurennummer, 5.182 mit Sieg der höheren und 3 unentschieden. Kein Zeitabbruch. CSV und JSON stimmen für jede Zeile überein. Zwei getrennte Läufe des isolierten und integrierten Kampfkerns ergaben für Duelle.csv jeweils SHA-256 4f80275a581695bb13c70af904935d66c22c915ffd478ddd5bdfc6223182fed0. Diese Stichprobe deckt eine Arena und einen Startwert ab.
