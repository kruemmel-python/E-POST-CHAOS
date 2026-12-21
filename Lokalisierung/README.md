# i18Token in E-POST CHAOS

## Herkunft

Der Ordner i18Token enthält den C++-Kern aus dem Projekt i18Token-Engine-main des Entwicklers. Die mitgelieferte [Lizenzdatei](i18Token/LICENSE) ist die GNU AGPL v3. Das ursprüngliche README-Badge nennt abweichend MIT. Diese Integration übernimmt den mitgelieferten Lizenztext unverändert. Die Klärung einer möglichen gesonderten Freigabe liegt beim Rechteinhaber.

Am 20.12.2026 wurden in dieser Kopie der Zugriff auf den aktiven Katalog auf C++20-Atomics umgestellt, lesende Abfragen für die Prüfung ergänzt, Platzhalterindizes und die Rekursionstiefe der Prüfung begrenzt und die Escape-Sequenzen für Prozent und Leerzeichen ergänzt. Die Quelldateien der ursprünglichen Engine bleiben separat.

## Laufzeit

Das KR-Projekt bindet core.hpp genau einmal in seine einzelne Übersetzungseinheit ein. Der Header zieht die Engine-Implementierung mit ein. Eine zusätzliche Engine-DLL ist dafür nicht erforderlich.

Die Funktion epci18n::load lädt UTF-8-Kataloge aus dem angegebenen Verzeichnis. Sie prüft Syntax, doppelte Schlüssel, UTF-8, Referenzen, Zyklen und vorhandene Sprachkennungen. Ein fehlgeschlagener Wechsel erhält die zuvor aktive Ansicht. Ein ungültiger oder fehlender ausdrücklich gewählter Katalog liefert false. Deutsch funktioniert bei fehlender Katalogdatei direkt über die Ausgangstexte.

Bei einzelnen fehlenden Einträgen gilt für Brasilien zuerst Portugiesisch aus Portugal und danach britisches Englisch. Andere nichtdeutsche Sprachen verwenden als Reserve britisches Englisch. Ein optionaler Katalogkopf @meta fallback=xx-XX kann die Reihenfolge ändern. Bei fehlender Übersetzung verwendet lookup den deutschen Ausgangstext. Die Funktion lookupToken erwartet eine ID und gibt bei unbekannter ID einen leeren String zurück.

Die deutsche Zeichenfolge bestimmt die 16-stellige hexadezimale ID mittels FNV-1a 64 über die unveränderten UTF-8-Bytes. Auch Großschreibung und Leerraum sind relevant. Das Katalogformat gestattet nach der ID optionale Labels in Klammern. Beispiel für den Ausgangsschlüssel hello

```text
@meta locale=fr-FR
a430d84680aabd0b: Bonjour
```

Platzhalter %0, %1 usw. dürfen ihre Reihenfolge ändern. Übergebene Spielernamen und andere Argumente sind Literale. Ein doppeltes Prozentzeichen ergibt ein Prozentzeichen. Ein doppeltes @ ergibt ein einzelnes @. Die Schreibweise \s erhält Leerzeichen an den Rändern. Ein doppelter Backslash ergibt einen einzelnen Backslash. Die Varianten {zero}, {one}, {two}, {few}, {many} und {other} stehen für ganzzahlige Plurale zur Verfügung.

## Prüfung

Im Projektstamm mit der C++20-Toolchain der KR Compiler IDE ausführen.

```powershell
g++ -std=c++20 -Wall -Wextra -Werror Lokalisierung/test.cpp -o TestI18n.exe
./TestI18n.exe
g++ -std=c++20 -Wall -Wextra -Werror Lokalisierung/qa.cpp -o Katalogtest.exe
./Katalogtest.exe Sprachen > Kataloge.csv 2> Katalogfehler.txt
```

Der isolierte Engine-Test erzeugt seine eigenen Beispieldateien im temporären Verzeichnis. Die QA prüft dagegen die tatsächlichen 20 Kataloge vor jeder Ersatzauflösung gegen de-DE. Sie meldet fehlende und unerwartete IDs, leere Werte, beschädigte Zeichen und fehlerhafte Platzhalter. Gleiche Zeichenfolgen werden separat gezählt, da Namen und manche Begriffe sprachübergreifend gleich sein können. Rückgabewert 0 bedeutet, dass die strukturelle Prüfung bestanden ist. Vollständigkeit des deutschen Ausgangskatalogs, sprachliche Qualität und sichtbare Textbreiten erfordern zusätzliche Prüfungen.
