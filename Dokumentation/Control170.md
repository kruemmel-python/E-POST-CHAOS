# KR Developer Control Center 2.0

Tippe im Hauptmenü **ADMIN**. Warte, bis die Testkopie bereit ist. Klicke oben **F3 Monitor** oder drücke **F3**. Die bisherigen 30 Werkzeuge und der Befehlsmodus bleiben erreichbar. Esc schließt zuerst den Monitor, ein weiteres Esc verlässt bei leerer Eingabe die Testkopie. Der Monitor führt keine Transaktionen aus.

## Messwerte

Wähle einen Reiter mit der Maus oder mit Tab beziehungsweise Bild auf und Bild ab. Klicke auf eine der sechs Kacheln oder wähle sie mit oben und unten. In der Detailzeile steht der Wert mit höherer Genauigkeit. Ein Strich kennzeichnet eine fehlende Messung.

| Reiter | Bedeutung |
|---|---|
| Organismen | Links und rechts wählen einen der 100 Mitarbeiter. Der Monitor zeigt Schritte, Puls, Sauerstoff, Belastung, Synapsen, Interaktionen sowie Ort und Tätigkeit. |
| Beziehungen | Links und rechts ändern den zweiten Mitarbeiter. Hilfe und Konflikte stammen aus der gespeicherten Stadtchronik. Sie ist im Test nur lesbar. Der Wert beträgt zweimal Hilfe abzüglich dreimal Streit, begrenzt auf −16 bis +16. Die Kontakte A und B sind die gesamten Interaktionen der jeweiligen Testorganismen. |
| Ressourcen | Bildrate, Arbeitssatz des Windows-Spielprozesses in MiB, CPU-Anteil an der Gesamtkapazität, Laufzeit und Firmenzeit. Die Prozessmessung benötigt zwei Zeitfenster von jeweils mindestens 750 ms. |
| Netzwerk | Letzter Messstand einer laufenden Online-Verbindung in derselben Spielsitzung mit Zeitangabe. RTT und Jitter zeigen Maxima über die Plätze, Datenmengen und ausgelassene Audiopakete sind Summen der Verbindungen. Die Testkopie selbst bleibt offline. Keine Adressen, Schlüssel oder Gespräche im Export. |
| Wirtschaft | Liquidität, Schulden, Rückstände, Sortiermenge, Moral und Vorrat der Testkopie. |

## Vergleichen

1. Drücke **F5** oder klicke **Stand merken**. Die Basis bleibt für die Dauer der Testsitzung im Arbeitsspeicher.
2. Schließe den Monitor mit Esc. Wähle im Control Center etwa einen anderen Kaffeevorrat. Öffne den Monitor erneut.
3. Der Unterschied zum Ausgangswert erscheint als Δ. Die vier unveränderlichen historischen Paarwerte zeigen keine Differenz.
4. **F6** schreibt KR-Monitor-&lt;Laufzeit&gt;.csv in den Profilordner. Die CSV enthält eine Kopfzeile und 30.318 Messzeilen für 100 Organismen, 4.950 Paare und drei weitere Reiter. Die Spalte section zählt die Reiter ab 0. Die Personen-IDs beginnen bei 1. Leere Felder kennzeichnen nicht verfügbare Daten. Ein erneuter F5-Druck setzt die Basis neu.

Das bestehende Kommando **export** für KR-Messwerte.csv, KR-Konzern.csv und KR-Protokoll.txt ist unabhängig davon weiter nutzbar. Tests über Labor/Control170.cpp erfordern wie das Spiel die KR-Übersetzungseinheit, Laufzeit-DLLs und ein leeres Testverzeichnis.
