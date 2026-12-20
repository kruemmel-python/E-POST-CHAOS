# Büro-Olympiade · Vergleich von 1.5.1 und dem Sportfix für 1.5.2

Die Prüfungen laufen automatisiert. Menschliche Eingaben werden im Spielkern simuliert. Die Menüprobe startet die Disziplinen über F6. Die Tests ersetzen keine manuelle Mehrspielerpartie oder einen Dauerlauf.

## Dienstwagen-Derby

[Derby](derby.cpp) vergleicht 32 Duelle mit denselben Startwerten 3171 bis 3202 auf Bühne 89 bei Schwierigkeit 6. Die ersten 16 Duelle verwenden Klaus und Fred, die weiteren wechselnde Paarungen. Die Treffer zählen unabhängig von den Torpunkten.

| Messwert | Vorher | Nachher |
|---|---:|---:|
| Duelle ohne Treffer | 13 | 0 |
| Treffer insgesamt | 59 | 970 |

Nach der Korrektur trafen in allen 32 Duellen beide Fahrer. Bei Klaus und Fred fiel der erste Treffer in Simulationsschritt 39.

## Alle Disziplinen

[Sportprobe](sportprobe.cpp) prüft in 312 Wettkämpfen die Punkte, den Spielabschluss, die Zahl der Disziplinen, Hindernissprünge, Fremdschaden und unerwünschte Arenaereignisse. Alle Läufe ergaben Punkte. Dazu kommen gezielte Eingaben für jede Disziplin einschließlich des gemeinsamen Gong-Bonus.

[Aktionen](modi150Aktionen.cpp) verwendet eine eigene Bühnenauswahl mit 24 Durchläufen je Auswahl. Beim Gong und Zielschießen sank die Zahl der Remis jeweils von 24 auf 1. Die folgenden Werte stammen aus diesem zweiten Durchlauf. Die Nummer -1 bezeichnet den Zehnkampf, 0 bis 11 folgen der Menüfolge.

```text
Sport -1 Wertungen 1506 Remis 0 ohne Punkte 0
Sport 0 Wertungen 598 Remis 3 ohne Punkte 0
Sport 1 Wertungen 7314 Remis 3 ohne Punkte 0
Sport 2 Wertungen 2863 Remis 12 ohne Punkte 0
Sport 3 Wertungen 124432 Remis 0 ohne Punkte 0
Sport 4 Wertungen 134560 Remis 8 ohne Punkte 0
Sport 5 Wertungen 21658 Remis 1 ohne Punkte 0
Sport 6 Wertungen 101544 Remis 0 ohne Punkte 0
Sport 7 Wertungen 19162 Remis 1 ohne Punkte 0
Sport 8 Wertungen 2290 Remis 5 ohne Punkte 0
Sport 9 Wertungen 1515 Remis 0 ohne Punkte 0
Sport 10 Wertungen 709 Remis 5 ohne Punkte 0
Sport 11 Wertungen 2598 Remis 0 ohne Punkte 0
777 Kriterien / 0 Fehler
```

[Menüprobe](modi150UI.cpp) hat 964 Prüfungen ohne Fehler abgeschlossen. Sie enthält den Start aller 13 Auswahlen im Sportmanager und im Disziplinenmenü.
