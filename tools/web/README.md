# Webausgabe

GitHub Pages veröffentlicht /docs aus main. Die Projektunterlagen liegen in Dokumentation. Bauen.ps1 übernimmt sie weiterhin nach docs im Spielpaket. KRVN/docs ist unabhängig.

## Aktualisieren

Im Projektstamm mit Python 3.12 und Microsoft Edge ausführen. Die Handbücher werden mit Handbuch/Erstellen.ps1 -Alle vorbereitet. Für die Webausgabe müssen in jedem Sprachverzeichnis unter Handbuch die Dateien Spielanleitung.pdf und Spielanleitung.txt vorliegen.

```powershell
python -m pip install pymupdf==2.3 markdown-it-py==4.4.0 playwright==1.66.1
python Handbuch/online210.py
python tools/web/manuals.py Handbuch
python tools/web/site.py
python tools/web/translate.py
python tools/web/references.py
python tools/web/test_site.py
python tools/web/test_references.py
python -m http.server 8080 --directory docs --bind 127.0.0.1
```

Der Browser lädt den Index und die Texte nur für die gewählte Sprache. PDF öffnet die bebilderte Ausgabe auf der markierten Seite, sofern der PDF-Betrachter Seitenanker unterstützt. Für die Webausgabe werden eingebettete RGB-Bilder neu komprimiert. Die Texte und Lesezeichen stammen aus den vorhandenen Handbüchern. Die Ergänzung 2.1 nutzt die Kataloge und die Online-Hilfe. Fachtexte im Referenzteil behalten die Sprache ihrer Quellen.

Bei Änderungen an der Navigation app.js und style.css bearbeiten. Sprachtexte kommen aus labels.txt und den Spielkatalogen. HTML-Einstiegsseiten, Referenzen, locales.js und refs.js werden durch site.py erzeugt. Die Versionspfade und die Ausgabengröße vor einer neuen Veröffentlichung prüfen.

## Technische Referenzen

Die Quelltexte der 76 Dokumente bleiben im Repository. Die 20 statischen Fassungen liegen in docs/reference. Deutsch behält die bisherigen URLs. Jede weitere Sprache erhält ein eigenes Verzeichnis. Ein englischer Zwischenschritt und ein Glossar dienen der lokalen maschinellen Übersetzung. Die deutsche Fassung ist maßgeblich. Neue Fachbegriffe vor der Veröffentlichung im Kontext prüfen.

Für den lokalen Neuaufbau werden Python 3.12, CTranslate2, SentencePiece und bereits entpackte Argos-Modelle benötigt. EPC_MT_ROOT verweist auf das Verzeichnis mit models/de_en und models/en_XX. Die Zielcodes stehen in translate.py. pb steht für brasilianisches Portugiesisch. Je Modell werden model und sentencepiece.model oder bpe.model benötigt. Unter Windows kann EPC_CT2 den Pfad zum installierten ctranslate2-Paket angeben. Der Übersetzungsspeicher liegt außerhalb des Repositorys und kann über EPC_MT_CACHE umgestellt werden. Nach einem Modellwechsel ein neues Cache-Verzeichnis wählen.

Die Tests vergleichen den HTML-Aufbau, Codeblöcke, URLs und Kommandooptionen mit dem deutschen Original. Die Browserprüfung wechselt Sprache und Dokument, prüft schmale und breite Ansichten und filtert die Liste nach einem Dateinamen. Eine fachsprachliche Prüfung durch Muttersprachler bleibt sinnvoll. Für den Betrieb der Website werden keine Modelle benötigt.
