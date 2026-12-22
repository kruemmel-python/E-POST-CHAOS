# Kampftutorial und Aufbaukurs

Unter Spielen öffnet Kampftutorial die Gerätewahl. **Enter / A** beginnt Station 1, **F4 / LB** setzt die letzte Station fort, **F5 / RB** öffnet die Wahl aller 24 Übungen und **F6 / LS** beginnt den Aufbaukurs. F12 / Y und F3 / X öffnen Belegung bzw. Eingabetest. Tab / Back überspringt, R oder Pause und X wiederholt. Neu beginnen erhält die bereits bestandenen Übungen.

Der Lernstand liegt im jeweiligen Profil unter Kampftutorial.txt. Das Format EPC_COURSE_1 speichert stabile Namen, die zuletzt geöffnete Station und je Übung 0 für offen, 1 für übersprungen oder 2 für bestanden. Überspringen überschreibt keinen Erfolg. Die Speicherung erfolgt bei Änderungen außerhalb der Simulation mit temporärer Datei und Profil-Sicherung. Der separate Erste Arbeitstag behält book.station. Die aktive Kurskennung sperrt die Karrierebuchung und die Erfassung des langfristigen Lernstands.

## Aufbaukurs

Die Übungen nutzen moderne Techniken. Der erste Block dauert hier drei Schritte bis zur Grenze für einen perfekten Block. Im angezeigten Countdown beginnt der vorbereitete Angriff erst nach LOS. Beim Konter den Block lösen und anschließend Angriff drücken. Mit gehaltenem Block entsteht der Wurf. Ein perfektes Ausweichen benötigt einen gegnerischen Kontakt im Startfenster der Rolle. Für den Rollenangriff erst anrollen und dann Angriff drücken.

Bei den drei Richtungsangriffen in der Luft jeweils Angriff mit rechts, Sprung oder Block kombinieren. Die Luftkombination benötigt einen Folgetreffer vor der Landung. Beim Griff erst nach dem Zupacken Sprung und Angriff gleichzeitig drücken. Zum Reflektieren unmittelbar vor dem Treffer Block und Ladeschlag drücken. In Betäubung löst Block, Ladeschlag und Angriff den Kombobrecher für 30 Energie mit 5 Sekunden Erholung aus.

Im Team rettet Block, Ladeschlag und Spezial einen nahen Partner. Bei Torsten und Ralf zusätzlich Angriff halten, um Reparatur bzw. Compiler zu umgehen. Das Teamfinale braucht zwei volle Leisten in Reichweite. Der KI-Partner macht automatisch mit. Die Abschlussprüfung fordert den Sieg auf KI-Stufe 1 und mindestens zwei verschiedene erfolgreiche Techniken. Der Grundkurs endet auf Stufe 0.

## Prüfung

Die integrierten Tests in test.hpp und kursprobe.hpp laufen mit dem regulären Testprofil. Der isolierte Kopfversuch mit Online/Serverkern.cpp und steuergriffe.hpp bestätigte 24 Fehlversuche und 13 Erfolge der Stationen 12 bis 24. Die elf übrigen Erfolgsfälle sowie Gerätewahl und Profilwechsel werden in der Spieltestumgebung geprüft. Die beiden Duelltests nutzen die Entscheidungsfunktion als Eingabequelle, die Flankenerkennung und den produktiven Kampf bis zum Ergebnis. Kein direkt gesetztes Siegergebnis. Die Testfälle simulieren Eingaben und bestätigen keine physische Controllerprüfung.
