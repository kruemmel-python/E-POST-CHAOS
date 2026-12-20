# 1.6.0 · Bernd Betriebsblind und Lothar Lagerbestand

**Verbessert, Restunterschied offen.** Die isolierten Versuche zeigen einen Einfluss des Spezialangriffs. Der Vorteil von Lothar bleibt auch bei identischen Grundwerten für Nahkampfreichweite, Lauftempo und Gewicht bestehen. Die getesteten Tauschaktionen verändern die Eigenheiten der Figuren und erklären die Differenz nur teilweise. Der Kampfkern behält deshalb die beiden Angriffsmuster und Grundwerte. Geändert wurde nach dem zweiten Versuch nur die Nachladezeit der zwei Spezialangriffe.

## Aufbau

Die Stichprobe folgt den ersten drei Gruppen der Kontrollserie in Labor/Adapter153/duelle.py. Pro Rolle wurden die anderen 98 Figuren außer den beiden Prüffiguren verwendet. Der direkte Vergleich 80 gegen 89 wurde aus der Auswertung herausgenommen, damit der Gegner in jedem Vergleich unverändert bleibt. Die beiden Rollen bekämpften dieselben Gegner bei denselben Startwerten. Je Variante und Rolle ergeben sich 98 Gegner × 3 Startwerte × 2 Sitzfolgen × 2 Umgebungen = 1.176 Kämpfe. Stufe 1, drei Leben, Classic, mit und ohne Gegenstände und Chaos. Für j von 0 bis 2 und Gegner k gilt Startwert 731001 + 100j + k und Arena (7k + 31j) modulo 100.

In einer separaten Kopie des Matrix-Prüfstands unter MinGW GCC 16.1 wurden Rollenwerte pro Lauf gesetzt und die Aufrufe von fire in technique::special variiert. Der Versuchsaufbau behielt die rollenspezifischen Projektildaten und die nachfolgende Bahnsteuerung bei. Das Angriffsmuster umfasst Anzahl, Abschusshöhe, Vertikalgeschwindigkeit und Geschwindigkeitsfaktor. Die Spalten zeigen Siege aus jeweils 1.176 Kämpfen.

| Versuch | Bernd | Lothar |
|---|---:|---:|
| Unverändert | 499 | 730 |
| Nahkampfreichweite 95 | 507 | 705 |
| Lauftempo 330 | 498 | 718 |
| Gewicht 100 | 482 | 700 |
| Alle drei Änderungen | 530 | 710 |
| Beide mit einem Schuss aus Höhe 46, vertikal 0, Faktor 0,93 | 499 | 682 |
| Schussmuster vertauscht | 545 | 682 |
| Schussmuster und Nahkampfreichweite vertauscht | 576 | 660 |

Lothars Doppelschuss startet aus Höhe 29 und 77, vertikal −49, Faktor 0,84. Übernimmt Bernd dieses Muster, steigt seine Siegquote um 3,91 Prozentpunkte. Lothar verliert beim Wechsel zum Einzelschuss 4,08 Prozentpunkte. Die Reichweite des normalen Angriffs allein erklärt das Ergebnis ebenfalls nicht. Bei der auf dieser Stufe eingesetzten KI bleiben beispielsweise Flugbahnen und die Wechselwirkung zwischen Angriffszeitpunkt und Laufbewegung verschieden.

Diese explorative Stichprobe ist kein Ersatz für die 4.752 Kämpfe je Figur aus der Abnahme 1.5.3. Die nachfolgende Bestätigungsserie prüft eine andere Änderung. Weitere KI-Stufen und menschliche Spieler sind nicht Teil dieser Messung.

## Zweite Serie mit unveränderten Schussmustern

Bernd richtet eine einzelne Lupe neu aus, Lothar lädt zwei Kisten nach. Änderungen um 4, 8 und 12 Frames wurden mit einer Anpassung der normalen Angriffserholung verglichen. Negative Werte gelten für Bernd, positive für Lothar. Je Zelle sind es erneut 1.176 Kämpfe. Der normale Ausgangswert ist 22 Frames, der spezielle 52.

| Spezial / Normal in Frames | Siege Bernd | Siege Lothar |
|---|---:|---:|
| 0 / 0 | 499 | 730 |
| 0 / ±2 | 513 | 718 |
| ±4 / 0 | 520 | 696 |
| ±8 / 0 | 516 | 676 |
| ±12 / 0 | 544 | 643 |
| ±6 / ±2 | 525 | 678 |

Der engste Abstand in dieser begrenzten Suche ergab sich bei ±12 Frames. In forschung.hpp setzt technique::launch deshalb für die Spezialtechnik 80 die Sperrzeit auf 40 und für 89 auf 64 Frames. Das gilt auch beim Kopieren der jeweiligen Technik. Alle anderen Techniken behalten 52 Frames. Der aktive Angriff bleibt 21 Frames lang. Bei 60 Hz entspricht die Änderung je 0,2 Sekunden.

### Bestätigung mit zurückgehaltenen Startsituationen

Für jeden der 98 Gegner wurden die Gruppen j = 4 bis 11 des Kontrollplans eingesetzt, die in der Parametersuche nicht vorkamen. Für den direkten Vergleich liefen 400 weitere Startsituationen mit Startwert 21719011 + j und Arena (623 + 31j) modulo 100 für j = 0 bis 399. Jede Situation umfasst wieder beide Sitzfolgen und beide Umgebungen. Der Unterschied ist die Änderung der Siegquote in Prozentpunkten. Die näherungsweisen 95-Prozent-Intervalle beruhen auf gepaarten Differenzen je Gegner, im direkten Vergleich je Startwert, mit Mittelwert ± 1,96 Standardfehler.

| Auswertung | Bisher | Neu | Änderung | Intervall |
|---|---:|---:|---:|---:|
| Bernd gegen Feld | 1.300/3.136 (41,45 %) | 1.403/3.136 (44,74 %) | +3,28 | +1,48 bis +5,09 |
| Lothar gegen Feld | 1.942/3.136 (61,93 %) | 1.796/3.136 (57,27 %) | −4,66 | −6,48 bis −2,83 |
| Bernd gegen Lothar | 470/1.600 (29,38 %) | 579/1.600 (36,19 %) | +6,81 | +3,96 bis +9,67 |

Die Richtung der Veränderung bestätigt sich bei beiden Figuren. Die direkte Paarung bleibt deutlich zugunsten von Lothar. Auch die neuen Feldquoten liegen außerhalb des Bereichs 45 bis 55 Prozent.

### Gegenprüfung am eingebauten Stand

Mit unverändertem Labor/matrix.cpp und dem eingebauten Kern wurden die 7.872 Bestätigungskämpfe erneut ausgeführt. Beim ersten Dateivergleich wich nur das Feld group ab. Der isolierte Parameterlauf verwendete es für die Sperrzeitänderung und schrieb anschließend Gruppe 0. Das Originalprogramm schrieb die eingegebene 12. Mit regulärer Eingabegruppe 0 für das Originalprogramm waren alle drei CSV-Ausgaben bytegleich. Die Ergebnisse wurden nicht nachbearbeitet.

Die Kontrollpaare 5/1, 8/10 und 77/64 spielten zusätzlich auf allen 100 Arenen, mit beiden Sitzfolgen und beiden Umgebungen. Die 1.200 Ergebnisse des eingebauten Stands waren bytegleich zum Kontrolllauf mit ursprünglicher Sperrzeit. Diese Prüfung deckt keine anderen Paarungen oder Regelvarianten ab.
