# Eigene Schichten für E-POST CHAOS 1.3.0

Öffne **Firma → Mod-Verwaltung**. Mit **Enter** spielst du die ausgewählte Kampagne. Mit **F6** kämpfen Computer auf allen Plätzen. Bei einem Sieg geht es mit Enter ins nächste Kapitel. Bei einer Niederlage wiederholst du die Runde. Die Vorführung darf immer weiterblättern. **Esc** und danach **Q** führen aus der Pause zurück zur Liste.

## Ein eigenes Paket erstellen

1. Kopiere [Nachtschalter.epmod](../Mods/Nachtschalter.epmod) aus dem Spielordner. Der Mod-Ordner liegt entweder neben der EXE oder in `%APPDATA%\KR\EPostChaos\Mods`.
2. Öffne die Kopie in einem Texteditor, beispielsweise der KR Compiler IDE. Ändere den Titel, die Urheberangabe und die gewünschten Werte. Speichere als UTF-8 ohne BOM mit der Endung `.epmod`. Ein Kompilierschritt entfällt.
3. Drücke in der Verwaltung **Tab**. Ein ungültiges Paket erscheint in der Zahl „Abgewiesen“. Für einen ersten Versuch ändere nur die letzte Runde in `RUNDE 0 5 1 2 "Rita räumt den Serverraum auf!"`.

## Aufbau und Werte

Die Reihenfolge der Abschnitte ist fest. Leerzeichen und Zeilenumbrüche trennen die Angaben. Verwende gerade doppelte Anführungszeichen um Texte. Alle Namen und Dialoge haben höchstens 40 UTF-8-Bytes, der Figurenname höchstens 20. Umlaute brauchen je zwei Bytes.

| Abschnitt | Angaben von links nach rechts |
| --- | --- |
| `EPC_MOD_1` | Titel, Autor. Die Kombination muss eindeutig sein. |
| `FIGUR` | Grundfigur 0–47, Rufname, Kostüm 0–12 und Werkzeug 0–48. Null behält das Standardwerkzeug. Grundfigur und Gegner folgen der Reihenfolge in der Galerie, ab Klaus mit 0. |
| `ARENA` | Werkstattkulisse 0–22, Bewegung 0–3, Falle 0–3. Danach folgen drei Plattformen mit jeweils X-Position, Breite und Höhe. |
| `CHAOS` | Ereignis 0–149 in der Reihenfolge der Sandbox, Intervall 6–60 Sekunden und Durchsage. |
| `PAKET` | Gegenstand 0–9 in der Reihenfolge des Handbuchs und eigene Aufschrift. Die Lieferung erscheint zur Ereigniszeit in der Mitte. |
| `MUSIK` | Tempo 72–172 BPM und acht Halbtonwerte von 0 bis 36. Null lässt die Melodie pausieren. |
| `RUNDE` | Modus 0–3 für Feierabend, Zeitvertrag, Schichtduell oder Portojagd, Gegner 0–47, Schwerkraft 0–2, Leben 1–5 und Dialog. Eine bis 24 Zeilen. |
| `ENDE` | Abschluss ohne weitere Angaben. |

Die Plattformen sind 120–360 Pixel breit. X liegt bei 135–1050 Pixeln, das rechte Ende höchstens bei 1160. Die Höhe liegt bei 205–462 Pixeln ab dem oberen Rand. Vertikal benachbarte Plattformen dürfen sich bei weniger als 62 Pixeln Abstand nicht überlappen. Jeder Abschnitt muss vom Boden aus über eine Kette von Sprüngen mit höchstens 226 Pixeln Höhenunterschied und weniger als 130 Pixeln horizontaler Lücke erreichbar sein.

## Grenzen

Die Verwaltung liest bis zu 32 verschiedene Pakete mit jeweils höchstens 8192 Bytes. Die Definitionen kombinieren die eingebauten Kampfregeln, Gegenstände und Effekte. Pakete enthalten keine ausführbaren Befehle und keine externen Dateien. Sie gelten nur für lokale Partien. Ausweise, KI-Lernen, Stempel und Online-Wettbewerbe bleiben davon getrennt.

## Format 2 aus dem Chaos Studio

Der [grafische Editor](Studio120.md) exportiert `EPC_MOD_2`. Die erste Formatversion bleibt lesbar. Format 2 erlaubt Kostüm 0–19, Kulisse 0–34 und in RUNDE zusätzlich den Wert 4 für die Chefvisite. Nach MUSIK folgt eine Zeile STUDIO mit 16 ganzzahligen Feldern.

| Feldgruppe | Reihenfolge und Grenzen |
| --- | --- |
| Szene | Wetter 0–3, Licht 0–2, Kisten 0–1, Fahrzeug 0–2, Gegnerprofil 0–3 |
| Figur | Kopf 0–4, Haarfarbe 0–6, Bart 0–3, Körper 0–3, Haut 0–6, Brille 0–3 |
| Verhalten | Spezial 0–3, Finale 0–1, Passive −1 für den Standard oder 0–47, Jubel 0–4, Siegeston 0–3 |

Jede RUNDE erhält nach dem Dialog vier weitere Zahlen. Die ersten beiden sind die Kapitelnummern bei Sieg und Niederlage. Null verwendet das normale Verhalten. Positive Werte zählen ab eins und dürfen nur auf spätere, vorhandene Kapitel zeigen. Die dritte Zahl wählt Sieg, Sieg ohne Sturz, Sieg mit fünf Treffern oder Sieg innerhalb einer Minute (0–3). Die vierte Zahl wählt die Einleitung (0–3).

## Version 3

Die [Bühnenregie](Studio130.md) speichert mit dem Kennzeichen `EPC_MOD_3`. Rolle und Gegner reichen bis 63, das Werkzeug bis 64, das Kostüm bis 24, die Kulisse bis 49 und das Ereignis bis 249. Zwischen STUDIO und den Kapiteln steht `REGIE 130 Persönlichkeit Anzahl`. 130 bezeichnet die erforderliche Version der Objektregeln. Die Persönlichkeit ist −1 für automatisch oder 0 bis 9. Danach folgen bis zu 29 Zeilen `TEIL Typ X Y Breite Gruppe`.

In der Reihenfolge von 0 bis 11 stehen Plattform, Aufzug, Tür, Stapler, Wasser, Lava, Licht, Bruchglas, Auslöser, Schalter, Gegner und Boss zur Verfügung. X liegt zwischen 115 und 1100, Y zwischen 161 und 533, die Breite zwischen 42 und 326. Die rechte Kante darf 1165 nicht überschreiten. Vier Gruppen von 0 bis 3 verbinden Schalter und Türen. Doppelte Koordinaten, doppelte Startpunkte, ungeeignete Objektversionen sowie ungültige Verzweigungen verhindern den Import. Der Export validiert vor dem Ersetzen und legt eine Kopie der vorherigen Datei an.
