# E-POST CHAOS 1.8.0 · Sprachen

## Sprache wechseln

Öffne im Hauptmenü **Firma → Technik & Sicherung → Sprache**. Wechsle mit den Pfeiltasten oder klicke auf die Sprachauswahl. Die Änderung gilt sofort. Mit F8 öffnest du die Spielanleitung für die ausgewählte Sprache. Fehlt die passende PDF, öffnet das Spiel die deutsche Anleitung.

Beim ersten Start folgt das Spiel der Windows-Oberflächensprache. Ältere Technikprofile übernehmen ihre bisherige Einstellung für Deutsch oder Englisch. Das Spiel speichert die neue Auswahl im Technikprofil. Verschiedene Teilnehmer einer Onlinepartie können unterschiedliche Sprachen wählen. Freie Chatbeiträge, Profilnamen und Codes bleiben im Original.

| Sprache | Kennung | Sprache | Kennung |
|---|---|---|---|
| Deutsch | de-DE | Čeština | cs-CZ |
| English (UK) | en-GB | Türkçe | tr-TR |
| English (US) | en-US | Українська | uk-UA |
| Français | fr-FR | Русский | ru-RU |
| Español | es-ES | Svenska | sv-SE |
| Italiano | it-IT | Dansk | da-DK |
| Português (Portugal) | pt-PT | 日本語 | ja-JP |
| Português (Brasil) | pt-BR | 简体中文 | zh-CN |
| Nederlands | nl-NL | 한국어 | ko-KR |
| Polski | pl-PL | العربية | ar-SA |

## Sprachprüfung

Im KR Developer Control Center öffnet **F4** das Localization Studio. Mit den Pfeiltasten wählst du einen Katalog zum Vergleich mit der deutschen Vorlage. **F2** schaltet die Live-Prüfung ein. Verlasse die Ansicht und halte Strg über einem Text, um Token, Ausgangstext und Ausgabe zu vergleichen. **F5** lädt die ausgewählte Spielsprache neu, **F6** exportiert eine lokale CSV-Datei und **F7** prüft die verfügbaren Schriftzeichen. Eine Breitenwarnung zeigt, dass das Spiel den Text in die verfügbare Fläche einpassen muss.

## Kataloge pflegen

Die bearbeitbaren Übersetzungen liegen in `Sprachen/<Kennung>.json`. Ein Schlüssel ist der deutsche Ausgangstext einschließlich seiner Leerzeichen. Die JSON-Dateien dienen auch dem Handbuch und der Serveroberfläche. Unter `Sprachen/Korrekturen` liegen die redaktionell erstellten Übersetzungen, die in die jeweiligen Sprachfassungen übernommen wurden.

Nach Änderungen erzeugt `python Lokalisierung/katalog.py` aus den JSON-Dateien UTF-8-Kataloge für die eigene [i18Token-Engine](../Lokalisierung/README.md). Der C++-Kern ist im Spiel enthalten. Für die Textanzeige sind weder ein Übersetzungsmodell noch API-Schlüssel erforderlich. Die Installation nutzt zusätzlich `Sprachen/Setup.json`.

Die Spieltexte wurden mit lokal ausgeführten Übersetzungsmodellen und redaktionell erstellten Begriffen erstellt. Es gibt keine vollständige muttersprachliche Abnahme. Prüfe bei Änderungen besonders Wortspiele, kurze Einzelwörter, Tastennamen und dynamisch zusammengesetzte Meldungen. Deutsch ist die Referenzfassung.

## Handbuch bauen

Nach dem KR-Build erstellt `Handbuch/Erstellen.ps1 -Alle` die Bilder und Dokumente in allen Sprachen. Einzelne Sprachen lassen sich beispielsweise mit `-Sprachen fr-FR,ja-JP` auswählen. Dafür müssen die entsprechenden Windows-Schriften installiert sein. Für den eigentlichen PDF-Bau werden Python, ReportLab und pypdf benötigt. Die deutsche Ausgabe liegt beim Spiel, weitere Ausgaben liegen unter `Handbuch/<Kennung>`. Nach dem Erzeugen kopiert ein erneuter Paketbuild auch diese Dokumente in die Distribution.

Für Ergänzungen an den Handbuchtexten zunächst `python Handbuch/manual.py --extract` aufrufen und die neuen Einträge aus `Handbuch/segmente.json` in den Sprachdateien ergänzen. Der Generator meldet fehlende Segmente und fehlende Schriftzeichen.
