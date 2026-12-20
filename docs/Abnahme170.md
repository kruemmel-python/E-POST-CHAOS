# E-POST CHAOS 1.7.0 · Lokale Prüfung

## Build und Installation

KR Compiler IDE 4.3.2, Windows x64, C++20 mit -Wall -Wextra -Werror in der zusätzlichen Syntaxprüfung. Das Spiel wurde aus dem Arbeitsstand und aus dem entpackten Entwicklerarchiv gebaut. Die 323 Quelldateien des Entwicklerarchivs wurden nach dem Build byteweise mit den Einträgen verglichen.

Die 974 integrierten Prüfungen liefen mit vier Varianten erfolgreich durch. Das waren der Projektbuild, der Entwicklerbuild, das entpackte Windows-Spiel und die Installation ohne Startmenüverknüpfung. Es handelt sich jeweils um denselben Testkatalog. Die letzten drei Varianten bestanden zusätzlich den SDL-Fenstertest mit Audiostart und der TATARUS-Probe 0 100 1.

Die Installationsliste enthält die Büroaufnahmen, Lizenzdatei und fünf neue Hilfedokumente. Nach einem Fehler im isolierten Profil wurde der Zugriff auf den Startmenüpfad abgesichert. Die neue ZIP wurde erneut entpackt und in ein eigenes Verzeichnis installiert. Die 80 gelieferten Dateien wurden mit der Installation verglichen.

## Prüfstände im Ordner Labor

| Test | Beobachtung |
|---|---|
| Stadt170 | 5.595 Prüfungen, darunter alle 4.950 Personenpaare und 100 Ereigniskombinationen |
| Mittwoch170 | 2.112 Prüfungen. Die KI erreichte Kapitel 60 nach 254 Kämpfen mit Wiederholungen und den dritten Ausgang. Zwei Saisons mit 74 Begegnungen und zusätzlich eine Konferenz mit sechs Prozessen liefen durch. |
| Kampflabor170 | 2.419 Prüfungen für Kampfstile, Training und Berichte |
| Control170 | 149 Prüfungen, 30.318 Messzeilen plus Kopfzeile |
| Fonds170 | Drei simulierte Jahre mit Projekten, Patenten, Rivalen und Ausschreibungen |
| Bilanz170 | Migration aus dem alten Format, CSV mit 365 Tageswerten, Sicherung, Laden und Sperre bei beschädigten Daten |

Die beiden Kampflabor-Messungen umfassen jeweils 9.900 klassische Duelle in einer Arena mit einem Startwert und beiden Seiten. Beide CSV-Dateien stimmen byteweise überein. Drei Duelle endeten unentschieden. Für eine allgemeine Balanceaussage über alle Arenen und Startwerte reicht diese Stichprobe nicht aus.

## Online und Handbuch

Die Serverprüfungen liefen lokal mit Windows und Linux unter WSL. Sie deckten unter anderem 100 Modi und Arenen, TLS mit acht Spielplätzen und 24 Zuschauern, Rückkehr, Sprachkanal und Moderation ab. Zusätzlich liefen die Windows-Spielclients, Netztest.ps1 und die HTTP-Prüfung der Firmenleitung. Die Ausgabe des Linux-Builds enthielt eine WSL-Warnung zu einem externen G-Laufwerk im Suchpfad. Die Bibliothek wurde erzeugt und der Serverprüfung unterzogen.

Die Spielanleitung wurde im Projekt und mit den Textquellen des Entwicklerarchivs aus denselben gerenderten Bildern erstellt. Beide Prüfungen meldeten 698 Seiten, 4.695 interne Links, 100 Personalakten, 300 Registereinträge und 76 Praxisanleitungen. Die neuen Seiten beginnen bei 676. Bei der visuellen Stichprobe fielen vier falsche Menüaufnahmen auf. Nach der Korrektur wurden die Seiten 685 bis 688 nochmals gesichtet.

## Grenzen

Kein Vierstundentest. Keine Prüfung über getrennte Internetanschlüsse, mit physischen Controllern oder realen Headsets. Die Konferenz berechnet sechs KI-Spiele parallel und spielt deren Punktverläufe beschleunigt ab. Die Stadtfahrzeuge dienen der Darstellung. Die Hintergrundsimulation ist pro Sitzung optional. Die automatisierte Kampagnenprüfung deckt einen vollständigen Weg ab.
