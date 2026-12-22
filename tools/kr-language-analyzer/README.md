# KR Language Analyzer

Der Bericht zeigt, welche Sprachen im Projekt stecken. Die Dateiübersicht ordnet jedes Byte genau einer Dateisprache zu. Für `.kr` und `.kr.in` zeigt die zweite Tabelle die enthaltenen Sprachsegmente. Der JSON-Bericht enthält pro Datei und Segment Bytes, physische Zeilen und syntaktisch erkannte Funktionsdefinitionen. Eine letzte Zeile ohne Zeilenumbruch zählt mit. Zeilen einzelner Segmente können sich dieselbe Quellzeile teilen.

## Lokal aus dem Projektstamm

Benötigt werden Git, Python 3.12 und ein JDK ab 17. Am besten eine eigene Python-Umgebung verwenden. Diese Werkzeuge gehören ausschließlich zur Analyse.

```sh
git clone --filter=blob:none --no-checkout https://github.com/kruemmel-python/KR-Compiler.git ../kr-analyzer-compiler
git -C ../kr-analyzer-compiler sparse-checkout set windows/src/kr/compile
git -C ../kr-analyzer-compiler checkout --detach 05b9bc107d8948ab23f38bb52104b4b511fc6c17
python -m pip install --only-binary=:all: -r tools/kr-language-analyzer/requirements.txt
python tools/kr-language-analyzer/test_analyzer.py ../kr-analyzer-compiler
python tools/kr-language-analyzer/analyzer.py --compiler ../kr-analyzer-compiler --json ../kr-report.json --check
```

Ohne `--check` aktualisiert das Werkzeug den markierten Abschnitt der README und das SVG. Mit `--build KR_BUILD` untersucht es zusätzlich lokale generierte Quellen im JSON. Build-Ausgaben und die erzeugte Online-Anleitung bleiben aus den Anteilen ausgeschlossen. Auf GitHub erstellt jeder Lauf den Download `kr-language-report`. Nur auf main darf ein separater Job die beiden Dokumentationsdateien aktualisieren.

## Grenzen und Reproduzierbarkeit

* Basis sind die unveränderten Blobs im Git-Index. Neue lokale Änderungen werden nach `git add` berücksichtigt. Die Liste der Quellformate und Header-Zuordnungen steht in `classify` und `EXT`. Daten, Medien, Konfiguration und Dokumentation zählen nicht zum Quellcode. Die Statistik umfasst auch Entwicklungstools und Tests.
* [KR-Parser](https://github.com/kruemmel-python/KR-Compiler/tree/05b9bc107d8948ab23f38bb52104b4b511fc6c17/windows/src/kr/compile) für C++, Go und Rust. Die KRVN-Vorlagen verwenden zusätzlich Python-Funktionen mit `def` ab Spalte eins. Diese werden vorab mit Tree-sitter erkannt und für den KR-Parser positionsgetreu ausgeblendet. Nicht zugeordnete Zwischenräume und Kommentare bleiben bei KR.
* Tree-sitter zählt benannte Funktions- und Methodendefinitionen ohne Makroexpansion. `recovery: true` weist auf mögliche Unsicherheiten des Syntaxbaums hin, etwa bei Präprozessorzweigen. Die Werte sind keine Aussage zur Laufzeit oder Bedeutung einer Sprache.
* Die [TextMate-Grammatik](https://github.com/kruemmel-python/kr-unified-grammar) ist ein eigener Beitrag für Syntaxhervorhebung. GitHub entscheidet unabhängig über die Aufnahme in Linguist.
