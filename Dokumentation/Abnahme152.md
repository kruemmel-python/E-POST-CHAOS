# E-POST CHAOS 1.5.2 · Abnahme für Windows x64

Die folgenden Prüfungen wurden mit dem Stand von 1.5.2 durchgeführt. Die [Testprotokolle](../Labor/Ergebnisse152) enthalten die Ergebnisse der einzelnen Prüftreiber.

## Büro-Olympiade

| Prüfung | Ergebnis |
| --- | --- |
| [Dienstwagen-Derby](../Labor/Ergebnisse152/derby.txt) | Beide Fahrer trafen in jedem der 32 Duelle. Insgesamt registrierte der Spielkern 970 Treffer. Der [Vergleich mit 1.5.1](../Labor/Sportabnahme.md) beschreibt die Ausgangslage. |
| [Sportprobe](../Labor/Ergebnisse152/sportprobe.txt) | Je 24 Partien in zwölf Disziplinen und Zehnkampf, insgesamt 312 mit Wertung. Alle aktiven KI-Figuren übersprangen den Drucker. Zusätzlich wurden einzelne Steuerfolgen simuliert. |
| [Auswahl und Bedienung](../Labor/Ergebnisse152/modi150UI.txt) | 964 Prüfungen inklusive F6 in beiden Auswahlmenüs. Beim Derby Klaus gegen Fred fiel der erste Treffer in Schritt 39. |
| [Aktionsprüfungen](../Labor/Ergebnisse152/modi150Aktionen.txt) | 777 Kriterien bestanden. Beim Synchrontrinken und Bogenschießen endete je eine von 24 Partien unentschieden. |

## Firma und Control Center

Beim [Moraltest](../Labor/Ergebnisse152/moral151.txt) startete die Firma am Mittwoch um 20:54 Uhr mit leerem Kaffeevorrat und 0 % Moral. Die erste Erholung trat um 21:00 Uhr ein. Bei einfachem, zehnfachem, sechzigfachem und hundertfachem Tempo ergaben sich nach drei simulierten Tagen jeweils 38 % Moral. Ein gesonderter Versuch bestätigte Streik und anschließende Erholung bei geänderten Arbeitsbedingungen. Diese Werte gelten für den Testaufbau.

Die [Oberflächenprüfung](../Labor/Ergebnisse152/control151.txt) mit 165 Prüfungen umfasste auch die Anzeige im Beobachtermodus mit 60-fachem Tempo.

## Build und Server

Der KR Compiler 4.3.2 erzeugte die Windows-x64-Version. Alle 847 integrierten Spielprüfungen bestanden. Die [Kernprüfung](../Labor/Ergebnisse152/matrix.txt) meldete keine Fehler. Die nativen Serverbibliotheken für Windows und Linux wurden neu gebaut. Die lokalen Serverprüfungen bestanden auf beiden Plattformen, darunter acht aktive Plätze, 24 Zuschauer, Wiederverbindung und der gemeinsame Campus.

Die Prüfungen waren automatisiert. Es gab keinen vierstündigen Dauerlauf und keine Partie mit acht menschlichen Teilnehmenden über das Internet.

## Paket und Handbuch

Die [Prüfsummen](../Labor/Ergebnisse152/SHA256SUMS.txt) beziehen sich auf das veröffentlichte ZIP, das Handbuch und die wichtigsten Laufzeitdateien. Alle 62 Dateien des entpackten Archivs wurden mit den Build-Dateien verglichen. Installation, erneute Installation, Schutz eigener Dateien bei der Deinstallation und die Ablehnung einer beschädigten Musikbank wurden in einem getrennten Verzeichnis geprüft.

Spieltest, Fensterstart, SDL-Audio, TATARUS und Netzwerktest liefen aus dem entpackten Paket. Die unabhängig erzeugte Kampfspur und die Produktspur waren bytegleich. Die [Handbuchprüfung](../Handbuch/pruefen.py) bestätigte 610 Seiten und 4.209 interne Links. Die Sichtprüfung erfolgte stichprobenartig.
