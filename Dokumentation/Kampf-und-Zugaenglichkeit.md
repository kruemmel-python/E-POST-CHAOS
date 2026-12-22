# Kampf und Zugänglichkeit · lokaler Stand 1.6.0

Ausgangspunkt war der KR-Quellstand 4feb1c08 mit zwölf Tutorialstationen. Das zugehörige Developer-Archiv hatte SHA-256 a25f80e8d1a41511798427984bad2e984df0297599732c8762a9340bc28f96cb. Alle Läufe verwendeten separate Verzeichnisse auf H und Testprofile. Die öffentliche Version bleibt unverändert.

## Abgleich am Spielkern

Die unveränderten Daten in Auftrag/Pruefstand wurden mit pruefen.py und den Optionen --umfang referenz, --altstand auf der Ausgangskopie, dem Fokuslauf auf den geänderten Quellen und --umfang vergleich geprüft. Jede Ausgabe erhielt ein eigenes Verzeichnis. Für den Nachtest im Projektstamm genügt beispielsweise

~~~powershell
$cc = "$env:KR_HOME/toolchain/bin/g++.exe"
python Auftrag/Pruefstand/pruefen.py . --compiler $cc --ausgabe H:/FokusNeu
python Auftrag/Pruefstand/pruefen.py . --compiler $cc --umfang vergleich --ausgabe H:/VergleichNeu
~~~

| Fall | Soll | Gemessen |
|---|---|---|
| Großkampf, 430 Schritte gehalten | kein automatischer Neustart | vorher 420 geschützt, jetzt 42 an jedem der acht Plätze. Schritte 42–44 vorher 42 / 0 / 1, jetzt 42 / 0 / 0 |
| Block 41 Schritte, 1 Schritt lösen | kein sofortiges Auffüllen | 225 von 430 geschützt |
| Standardblock | bisherige Grenze und Sperren | vorher und nachher bei 90 Schutz aus, Betäubung 32, Erholung 47 |
| Perfekter Block | Fenster und Eingaben erhalten | 15, losgelassen Riposte 60, gehalten Wurf 15. Regulärer Trefferschutz 12 |
| Einmaliger Schlag bei Restzeit 2 bzw. 1 | mit Standardpuffer beide starten | vorher 0 / 1, jetzt 1 / 1 |
| Historischer Vergleich | vollständige Abschlüsse | 1.200 Modusläufe, 9.900 Duelle, 4 Remis. Acht Figuren mit veränderter Siegzahl, davon Lothar +5. Die frühere Referenz hat einen anderen Kursstand |

### Wiederholbare Einzeltests

Ab Projektstamm mit C++20. Die Laborprogramme sind eigenständig. Die Studio-Prüfung benötigt zusätzlich die erzeugte KR-Übersetzungseinheit, Rust-Bibliothek und die SDL-Bibliotheken wie Handbuch/illustrate.cpp. Sie wird in einem leeren Testordner mit einer Kopie von Mods/Nachtschalter.epmod ausgeführt.

~~~powershell
foreach ($name in 'Kampfprobe','grosskampf','Kampfbalance') {
    & $cc -std=c++20 -Wall -Wextra -Werror -I. "Labor/$name.cpp" -o "H:/$name.exe"
    if ($LASTEXITCODE) { throw $name }
    & "H:/$name.exe"
    if ($LASTEXITCODE) { throw $name }
}
~~~

- **Großkampf** in gross.hpp und achtkampf.hpp. 3.711 Prüfungen ohne Fehler einschließlich aller acht Regeln, Mehrfachtreffer, Teams, Wurf, Zeitlupe, Energie, Bots, Schutz, Grenzwerte und Korrekturen. Gewählt sind 30 aktive Schritte Sperre mit einmaligem Loslassen auch während der Sperre, 7 zusätzliche Einheiten pro geblocktem Kontakt und 1 Erholung pro freiem Schritt. Bewegung bleibt möglich. Der Nahwurf belegt eine bisher freie Kombination. Spezial kostet 50, darunter bleibt der normale Schlag. Details und Netzformat stehen in [Großkampf](Grosskampf-Kampf.md).
- **Eingabe** in steuergriffe.hpp, kampfpuffer.hpp, kampf.hpp, simulation.hpp und kontakte.hpp. 538 Prüfungen ohne Fehler. Getrennte menschliche Plätze, klassische und moderne Steuerung, Drücken und Halten, Landung, Treffer, Aktionswechsel, Puffer 0, 1, 5 und 8. Sofort oder bis einschließlich n + N, danach Verfall. Die Einstellung 0 lässt die bisherige Eingabe durch. Halteaktionen bleiben eigenständig. Die KI erhält keine neue Warteschlange.
- **Anzeige** in halle.hpp, kampfanzeige.hpp, achtkampf.hpp und tasten.hpp. Schildsegmente, Bruchfrist, Konter, Sprünge, Rettung und Kontur bei 1 bis 12 Schutzschritten. F4, F5 und F6 im Belegungsmenü ändern Puffer, Hinweise und Trainingsfeedback. F2 speichert. Die Testbilder zeigen zwei, vier und acht Plätze, überlappende Figuren, große Schrift, Farbsehhilfe und reduzierte Bewegung. Vergleich der Zustände vor und nach dem Rendern erfolgreich. Bei der englischen Sichtprüfung wurden zwei Wörterbuchfehler in lexikon.hpp korrigiert.
- **Lernen** in lehrgang.hpp, aufbaukurs.hpp, kursanzeige.hpp, kursprofil.hpp, kursprobe.hpp und test.hpp. Echter Erfolg und Fehlversuch für jede der 24 Stationen, Gerätezuordnung, eigene Belegung, Tausch, Abbruch, Auswahl, Überspringen und Neuladen geprüft. Der achtstufige Erste Arbeitstag behält seinen Fortschritt. [Ablauf und Kriterien](Tutorial-Kampf.md).
- **Navigation** in navigator.hpp, navigationstest.hpp, schichtstart.hpp, spiel.hpp und zentrale.hpp. 300 Ziele im Spielkatalog und 55 geprüfte Menüziele, deutsche und englische Oberfläche, Bildschirmtastatur, Suchvarianten, leere Trefferliste, Favoritenmigration, Sortierung, fehlender Mod und getrennte Profile. Standard bleibt der bisherige Einstieg. [Bedienung](Navigation-Kampf.md).
- **Mod-Kompatibilität** in Labor/StudioKampf.cpp. Nachtschalter eingelesen, Chaos Studio mit zwei Kapiteln exportiert, Kapitel, Bühne und Passivfähigkeit nach dem Import verglichen und beide Pakete durch den Scanner gefunden.
- **Balance** in kampf.hpp, kampftechnik.hpp und Labor/Kampfbalance.cpp. Lothars KI schätzt die Regalgeschwindigkeit mit demselben Faktor 0,84 wie das Geschoss. Bei Abstand 350 Treffer, bei 351 und 360 Fehlschlag. In 72 gezielten Duellen 40 statt 41 Siege. Keine Änderung von Schaden oder Gewicht. Die [Auswertung der fünf Figuren](Kampfbalance.md) trennt diese Messungen von der bereits vor dem Umbau gestarteten Vollmatrix.

## Speicherung, Netzwerk und Wiedergabe

- Kampfhilfe.txt, Kampftutorial.txt und Spielzentrale.txt liegen beim Profil und sind in sicherung.hpp an die bisherige Dateiliste angehängt. Fehlende Daten bedeuten Puffer 5, Hilfen an, Eingabediagnose aus, offene Übungen und klassischer Start. Alte Favoriten bleiben als Migrationsquelle erhalten.
- Snapshot und project kopieren die Eingabeabsicht mit der Figur. netzrollback.hpp rechnet mit diesen Zuständen. Labor/Kampfprobe.cpp vergleicht explizite Felder einschließlich verborgener Fristen nach rechtzeitigen und nachträglich korrigierten Eingaben. Doppelte Korrekturen werden abgewiesen. Im Großkampf enthält der Rückrechnungsstand auch Schildlast, Sperre und Loslassen.
- netz.hpp, netzbild.hpp, netzlobby.hpp, netzliga.hpp, schnitt.hpp, Online/Serverkern.cpp und Online/Server.py. Nur die Spielleitung puffert, im neuen Netzwerkbetrieb einheitlich fünf Schritte. Neue Partner bestätigen die Erweiterung über Q0. Alte Partner erhalten die Basisansicht. Ein alter Host bleibt für seine bisherigen Regeln verantwortlich. Die Ansichten übertragen keine offenen Eingabeabsichten. Alte Standardbilder laden ohne Ermüdungstimer, neue enthalten optional den Timer. Abgeschnittene Zusätze wurden abgewiesen, Wiedergabe mit Timer geprüft. Replaybilder dienen der Darstellung und sind keine Rollback-Speicherstände.


## Abnahme auf Windows x64

| Prüfung | Erwartung | Ergebnis |
|---|---|---|
| Bauen.ps1 -Test mit KR 4.3.2, C++20, Rust und SDL3 | strikte Prüfung und Spieltest | 965 OK, kein Fehler. Für das Arbeitsprojekt wird das Handbuch separat generiert. Die Entwicklerfassung unterstützt zusätzlich -Python |
| Netztest.ps1 -Exe mit Windows-Build | reguläres Spiel, Wechsel, Ausfall und Großkampf | Exit 0, drei Gäste, Zuschauer, Sprache, Ersatzhost, vier und acht Plätze, 24 Zuschauer, Beitritt in laufender Partie und TCP-Abbruch |
| Online/Serverbau.py und Online/Servertest.py --kern mit Windows-DLL und Linux-SO | identische Spielregeln und Rückrechnung | beide Server bestanden, je 100 Modi und Arenen, 1.163 Netzbilder, Korrektur nach 12 Schritten, alle acht Varianten, TLS mit 8 + 24 Verbindungen |
| Servertest.py zusätzlich mit --spiel und Windows-EXE | echte Clients und TLS 1.3 | Exit 0, regulärer und dedizierter Großkampf mit letzter Arena und letzter Rolle |
| Handbuch/Erstellen.ps1, manual.py und pruefen.py | vollständige Querverweise und Abbildungen | 675 Seiten, 4.573 interne Links, 100 Personalakten, 300 Registereinträge und 76 Praxisanleitungen. Einstieg.txt, kampf.txt, play.txt, illustrate.cpp, README und F1/F8-Hinweise aktualisiert |

Die Serverläufe nutzten Loopback mit getrennten Prozessen und temporären Zertifikaten. Getestet wurden Software-Eingaben und die Controllerzuordnung. Die Bedienung mit physischen Controllern, ein Hörtest am Headset und eine Internetpartie über unabhängige Rechner bleiben offen. Kompatibilitätsprüfungen deckten Altformate und Verbindungen mit und ohne Erweiterung ab. Ein vollständiger Spielabend mit historischen Clients wurde nicht durchgeführt. Es gab keinen vierstündigen Dauerlauf und keine neue Vollmatrix nach der Korrektur.
