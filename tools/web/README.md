# Webausgabe

GitHub Pages veröffentlicht /docs aus main. Die Projektunterlagen liegen in Dokumentation. Bauen.ps1 übernimmt sie weiterhin nach docs im Spielpaket. KRVN/docs ist unabhängig.

## Aktualisieren

Im Projektstamm mit Python 3.12 und Microsoft Edge ausführen. Die Handbücher werden mit Handbuch/Erstellen.ps1 -Alle vorbereitet. Für die Webausgabe müssen in jedem Sprachverzeichnis unter Handbuch die Dateien Spielanleitung.pdf und Spielanleitung.txt vorliegen.

```powershell
python -m pip install pymupdf==2.3 markdown-it-py==4.4.0 playwright==1.66.1
python Handbuch/online210.py
python tools/web/manuals.py Handbuch
python tools/web/site.py
python tools/web/test_site.py
python -m http.server 8080 --directory docs --bind 127.0.0.1
```

Der Browser lädt den Index und die Texte nur für die gewählte Sprache. PDF öffnet die bebilderte Ausgabe auf der markierten Seite, sofern der PDF-Betrachter Seitenanker unterstützt. Für die Webausgabe werden eingebettete RGB-Bilder neu komprimiert. Die Texte und Lesezeichen stammen aus den vorhandenen Handbüchern. Die Ergänzung 2.1 nutzt die Kataloge und die Online-Hilfe. Fachtexte im Referenzteil behalten die Sprache ihrer Quellen.

Bei Änderungen an der Navigation app.js und style.css bearbeiten. Sprachtexte kommen aus labels.txt und den Spielkatalogen. HTML-Einstiegsseiten, Referenzen, locales.js und refs.js werden durch site.py erzeugt. Die Versionspfade und die Ausgabengröße vor einer neuen Veröffentlichung prüfen.
