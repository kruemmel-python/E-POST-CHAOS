# Kampfbalance · Zielprüfung der fünf auffälligen Figuren

## Vorhandene Daten vor der Korrektur

Die frühere Stichprobe mit 198 Duellen pro Figur auf einer Bühne pro Paar lieferte 120 Siege für Lothar, 119 für Sandra Scanner, 115 für Stefan, 83 für Kerstin und 82 für Uwe. In der bereits vor diesem Auftrag gestarteten Vollmessung des bisherigen 1.6.0-Kerns fallen insbesondere Sandra und Stefan deutlich weniger auf. Es wurde für diesen Auftrag keine weitere Vollserie gestartet.

Auswertung aus H:/EPC160/BalanceFull/Ergebnis, Dateien Figuren.csv und Figuren_Arenen.csv. Alle 4.950 Paare, 100 Bühnen, beide Platzfolgen, zehn Startwerte je Paar. Classic, KI-Index 1, drei Leben, Gegenstände und Chaos aktiv. Der alte Binärstand hatte SHA-256 `937e3deadf2936b842b323e8a8e0fd11805a4967105b2aa32864966399519f2b`. Von 9.900.000 Duellen endeten 5.285 unentschieden und keines am Zeitlimit. Stichprobenweise ergab die Wiederholung von 1.000 Duellen identische Werte in allen 58 Spalten. Je Figur fließen 198.000 Duelle ein, je Figur und Bühne 1.980. Die Punktequote zählt ein Remis als halben Sieg.

| Figur | Siege | Punktequote | Direktion | Winterball | Antigravitationslabor |
|---|---:|---:|---:|---:|---:|
| Lothar Lagerbestand | 112.394 | 56,79 % | 53,21 % | 58,61 % | 58,79 % |
| Sandra Scanner | 102.057 | 51,57 % | 53,28 % | 52,58 % | 50,83 % |
| Stefan | 97.237 | 49,14 % | 47,63 % | 60,20 % | 52,12 % |
| Kerstin | 88.427 | 44,69 % | 46,39 % | 35,35 % | 36,99 % |
| Uwe | 96.254 | 48,64 % | 48,01 % | 52,02 % | 51,14 % |

Stefan fällt besonders auf dem Winterball auf. Kerstin liegt auf allen Bühnen unter 50 %, Lothar auf allen darüber. Die geraden und ungeraden Startwertgruppen bestätigen die Richtung für beide Figuren. Das weist auf Unterschiede bei dieser KI und diesen Regeln hin. Für Partien zwischen Menschen liefern die Daten keine direkte Schätzung.

## Kontrollierte Gegenproben

Im Projektstamm mit dem vorhandenen C++20-Compiler im Suchpfad ausführen. Die Datei enthält einen eigenständigen Test des Kampfkerns ohne grafische Oberfläche oder Benutzerprofil.

~~~powershell
g++.exe -std=c++20 -Wall -Wextra -Werror -I. Labor/Kampfbalance.cpp -o H:/EPC160/BalKurz.exe
H:/EPC160/BalKurz.exe
H:/EPC160/BalKurz.exe lothar
~~~

Der optionale Parameter lothar beschränkt die Ausführung auf die gezielte Nachprüfung. Je Figur stammen 72 Duelle aus sechs Gegnern (Klaus, Torsten, Rita, Manfred, Bernd, Erika), den drei oben genannten Bühnen, zwei Platzfolgen und den Seeds 21 und 913. Classic, drei Leben, KI-Index 1, ohne Gegenstände, Chaos und Gefahren. Die folgende Tabelle enthält die Messwerte vor der Reichweitenkorrektur. Die kleine Auswahl illustriert die Nutzung der Mechaniken. Sie eignet sich nicht für eine Gesamtrangliste.

| Figur | Siege / 72 | Spezialstarts | davon Rollenangriff | Spezialtreffer | Landungen nach Rettung / Versuche |
|---|---:|---:|---:|---:|---:|
| Lothar | 41 | 284 | 254 | 208 | 75 / 135 |
| Sandra Scanner | 30 | 308 | 273 | 205 | 88 / 147 |
| Stefan | 43 | 282 | 239 | 156 | 75 / 136 |
| Kerstin | 30 | 301 | 266 | 278 | 89 / 176 |
| Uwe | 31 | 216 | 180 | 140 | 61 / 120 |

Spezialstarts und Treffer zählen Ereignisse der Klasse Skill einschließlich Varianten. Der Rollenangriff wird am jeweiligen Startzustand erkannt. Mehrere Kontakte pro Start sind möglich. Eine Rettung zählt bei der nachfolgenden Landung vor dem nächsten Ausfall. Alle fünf Rollen bestanden zusätzlich dieselbe Rückkehr aus x = 108, y = 569 in der Direktion mit Spezial und Rechts. Uwes kürzere Reichweite und langsamere Bewegung gehen mit höherem Gewicht einher. Er hat in der kleinen Stichprobe weniger Spezialstarts, kann aber die gemeinsame Rettungsmechanik erfolgreich verwenden.

| Figur | Gewicht | Tempo | Schlagreichweite | Erholung Schlag / Spezial | Schlagkraft | Stress durch neutrales Spezial bei Abstand 50 |
|---|---:|---:|---:|---:|---:|---:|
| Lothar | 101 | 345 | 98 | 22 / 64 | 102 | 15 |
| Sandra Scanner | 99 | 357 | 98 | 21 / 52 | 105 | 13 |
| Stefan | 103 | 310 | 98 | 23 / 52 | 100 | 15 |
| Kerstin | 98 | 375 | 99 | 21 / 52 | 106 | 22 |
| Uwe | 108 | 287 | 88 | 25 / 52 | 103 | 15 |

### Rückflug und Reichweite

Gegen Klaus ohne Eingabe, Start x = 320 plus Prüfabstand, keine Positionskorrektur nach dem Abschuss. In der Direktion traf Kerstins Brief bei 80, 120, 160, 200, 240 und 280 Abstand je einmal auf Hin- und Rückflug, bei 320 nur auf dem Hinweg. Der Brief kehrt bei 36 verbleibenden Schritten um und die Trefferliste wird dabei geleert. Rückstoß und Trefferschutz können einen zweiten Kontakt verhindern. In den 72 KI-Duellen gelangen 101 Kontakte auf dem Rückweg. Der Rückflug funktioniert. Ein pauschaler Schadenszuschlag würde auch die erfolgreichen Doppeltreffer verstärken und ist aus diesen Daten nicht abzuleiten.

### Korrektur der KI von Lothar

Die Prognose in kampf.hpp verwendete die unskalierte Fluggeschwindigkeit. Beide Regalböden fliegen in kampftechnik.hpp mit Faktor 0,84. Ein stillstehendes Ziel in derselben Höhe erreicht das Geschoss bis knapp unter 42 + 688 × 0,84 × 32 / 60 = 350,224 Abstand. Bei 350 traf es mit 15 Stress, bei 351 und 360 verfehlte es. Die KI hielt vorher alle drei Ziele für erreichbar.

Die beiden Pfade teilen jetzt den konstanten Faktor. Eine zusätzliche Obergrenze in canSpecial berücksichtigt die relative horizontale Geschwindigkeit und das Trefferfenster. Der Nachtest auf denselben Distanzen liefert erreichbar, unerreichbar, unerreichbar und stimmt mit den drei Trefferproben überein. Alle Charakterwerte, der Schaden und das Flugverhalten blieben gleich. Die gezielte Wiederholung der 72 Lothar-Duelle ergab 40 Siege, 284 Spezialstarts, 255 Rollenangriffe, 210 Spezialtreffer und 71 Landungen bei 131 Rettungsversuchen. Der Unterschied von einem Sieg erlaubt keine neue Aussage zur Gesamtbalance. Bei den übrigen vier Figuren begründen die Prüfungen keine Änderung an den Werten.
