[E-POST CHAOS](../README.md) · [Handbuch ab Seite 74](../Spielanleitung.pdf#page=74) · [Spielnetz](Mehrspieler.md)

# Spätschicht im Studio

Im Hauptmenü öffnet der fünfte Reiter das **Studio**. Mit den Pfeiltasten oder dem Gamepad wählst du den Bereich. Esc bringt dich zurück.

## E-POST CHAOS TV und Firmenliga

Mit **1** oder **2** kannst du bis zur Halbzeit deinen Tipp abgeben. Die Prozentanzeige ist eine einfache Schätzung aus den bisherigen Punkten und Siegen. Es gibt keinen Einsatz. **Enter** startet eine Begegnung, **F6** den Dauerbetrieb. Mit der Leertaste wechselst du zwischen beiden Varianten. Die TV-Partien laufen regulär 30 Sekunden, bei Gleichstand einmalig zehn Sekunden länger. **R** wiederholt den Schluss und **H** im TV-Menü öffnet die zuletzt aufgenommenen Highlights. Die Aufzeichnung enthält keine Gespräche.

Die acht Ligen haben je sechs Rollen. Jede Paarung findet genau einmal statt. Ein Sieg bringt drei Punkte, ein Unentschieden einen. Bei Punktgleichheit zählt die Summe positiver Trefferdifferenzen, danach die bisherige Reihenfolge. Die acht Gruppensieger spielen sieben Pokalspiele. Dort entscheiden bei Gleichstand zuerst die Treffer und dann die niedrigere Rollennummer. Meister ist der Sieger der ersten Liga. Die Erst- und Letztplatzierten benachbarter Ligen tauschen ihren Platz. **Tab** öffnet die Tabellen. Mit Links und Rechts wählst du die Liga.

## Meisterschule

Jede Rolle sammelt separat Erfahrung in gewerteten Partien mit Menschen. Eine Schicht bringt 35 XP, jeder eigene K. o. zwölf weitere XP und ein Sieg noch einmal 50 XP. Alle 100 XP steigt die Rolle um ein Level. Alle 300 XP steht ein Talentpunkt bereit. Pro Zweig kannst du bis zu zehn Punkte einsetzen.

| Zweig | Nutzen in der Meisterschule |
| --- | --- |
| Entwickler | Fünf zusätzliche Einheiten Finalenergie pro Punkt |
| Forscher | Neun weitere Simulationstakte Startschutz pro Punkt |
| Techniker | Eine Sekunde Startbonus pro Punkt |

Die **Leertaste** startet den individuellen Auftrag der gewählten Rolle. Die Vorteile gelten ausschließlich in diesem lokalen Duell. Meisterprüfung, Liga, Online-Partien und gewöhnliche Kampfmodi bleiben davon unberührt. Für Prestige musst du auf Level 100 die Prüfung selbst gewinnen. Wähle anschließend Prestige, um XP, Talente und Prüfung dieser Figur zurückzusetzen. Der erreichte Prestigerang bleibt erhalten.

## Rundgang und Büro

**F10** öffnet die Firma. **WASD** und der linke Stick bewegen die Figur. Die Pfeiltasten wählen eine Tür. **Q und E** bedienen den Aufzug. **Leertaste** beginnt ein Gespräch. Ein Update bei Ralf kann die nächste Fahrt verändern. **M** vergibt einen Lieferauftrag. Besuche die angegebene Tür und drücke erneut M oder Enter. Bei einem gemeinsamen Rundgang darf ein Mitspieler auf deiner Ebene am Ziel aushelfen. Die Aufgabe und die Belohnung gehören zum lokalen Profil.

In **Mein Büro** richtet ihr sechs Bereiche ein. Alle vier gewerteten Spiele oder zwei Lieferungen kommt je eine weitere Option hinzu, bis zu sechs pro Kategorie. Der Monatstitel folgt der lokalen Siegstatistik. Das Labor bietet einen klassischen Zweikampf, Entwicklerexperimente und zwei versteckte Freischaltungen.

## Chaos Studio

1. Stelle unter **Arena** das Bühnenbild ein. Ziehe die drei oberen Plattformen mit der Maus und ändere die Breite mit **Q und E**. Ein gültiger Aufbau braucht ausreichend Abstand und erreichbare Wege.
2. Wähle unter **Figur** zuerst eine Vorlage. Ein Wechsel übernimmt die persönlichen Einstellungen der neuen Vorlage. Enter öffnet und bestätigt Textfelder, Esc verwirft den Text.
3. Lege unter **Talente** Spezial, Finale, Passive, Jubel, Siegeston und gegnerische Schwierigkeit fest.
4. Mit **N** fügst du ein Kapitel hinzu. **Entf** entfernt das letzte. Wähle Ziel und Dialog. Eine Verzweigung kann nur auf ein existierendes späteres Kapitel zeigen. So bleibt jede Geschichte endlich. Ohne Verzweigung geht es nach einem Sieg weiter. Eine Niederlage wiederholt das Kapitel, im Zuschauermodus geht es weiter.
5. Bestimme das Ereignis und die Lieferung. Unter **Musik** kannst du acht Noten setzen. Null bedeutet Pause.
6. **X** schreibt die Datei `%APPDATA%\KR\EPostChaos\Mods\MeinStudio.epmod`. **I** lädt dieses Projekt, **T** speichert und startet den Test, **F6** die KI-Vorschau. Kopiere eigene Varianten vorher unter einem anderen Dateinamen. Weitere Projekte spielt ihr über **Firma → Mod-Verwaltung**.

[Dateiformat und Beispiel](Mods.md)

## Großkampf

Acht Plätze, drei Leben, maximal 120 Sekunden. Oben und Unten wechseln den Platz, Links und Rechts die Figur. Enter startet ein lokales Duell auf **P1** gegen sieben Computer. **F6** überlässt alle Plätze dem Computer. Online spielen bis zu acht PCs mit je einem aktiven Platz. Der Großkampf ist ein eigenständiges Regelwerk mit vier Plattformen, gemeinsamem Spezialangriff ab 50 Energie und eigener KI. Bei Zeitablauf zählt der Wert aus 10.000 Punkten je Leben plus 1.000 Punkten je K. o. abzüglich Reststress. Gleiche Werte erlauben einen geteilten Sieg.

## Installation und Aktualisierung

Entpacke das vollständige Windows-Paket. Starte direkt die EXE oder verwende für eine Installation im eigenen Windows-Konto `Setup.ps1`. Das Skript bietet eine Startmenü-Verknüpfung an und benötigt keine Administratorrechte. Alternativ unterstützt `Installieren.ps1` die Parameter `-Ziel` und `-OhneVerknuepfung`. Frühere Versionen liegen in eigenen Ordnern. Sichere vor der ersten Nutzung die Profildaten. Beim Start prüft das Spiel die vorhandenen Profile und legt rotierende Sicherungen an. Bei einer lesbaren Sicherung und beschädigten Profildaten versucht es eine Wiederherstellung. Der alte Stand bleibt unter `VorImport`.

Führe zum Entfernen im Installationsordner `./Installieren.ps1 -Ziel "$PWD" -Entfernen` aus. Die Installationsliste schützt geänderte und eigene Dateien. Benutzerprofile liegen getrennt. Bei der portablen Variante gibt es keine Installationsliste.
