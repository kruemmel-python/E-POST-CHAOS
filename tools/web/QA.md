# Prüfprotokoll der technischen Referenzen

Der Katalog enthält 76 Dokumente in 20 Sprachvarianten. Die deutschen Artikel bilden die Vergleichsbasis. Die Übersetzungen entstehen offline über Englisch. Sprachvarianten mit gemeinsamem Übersetzungsmodell zählen jeweils als eigene Ausgabe.

## Reproduzierbare Prüfungen

Im Projektstamm mit Python ausführen. Für die Browsertests werden Playwright und Edge benötigt.

- `python tools/web/quality.py` prüft Titel, Ersetzungszeichen, Modellartefakte, dreifache Wortwiederholungen und ausgewählte technische Konstanten in allen Artikeln.
- `python tools/web/test_references.py` vergleicht HTML-Struktur, Codeblöcke, Befehlsoptionen und Linkziele mit dem Original, prüft lokale Dateien und testet Sprachwechsel und Filter im Browser.
- `python tools/web/test_site.py` prüft die Einstiegsseiten im Browser.

## Redaktioneller Umfang

Die Prüfung der KRVN-API anhand von Header und Implementierung betraf insbesondere Rückgabewerte, Teilzugriffe und Datagramme. Die Übersetzung schützt zusätzliche Bezeichner und Zahlenformate. Bei der Stichprobe fielen ergänzte Kapitelnummern und türkische Wortwiederholungen auf.

Diese Verfahren erkennen strukturelle Fehler und ausgewählte sprachliche und fachliche Abweichungen. Sie belegen keine vollständige semantische Übereinstimmung. Eine individuelle fachsprachliche Durchsicht jeder Übersetzung steht aus.
