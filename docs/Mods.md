# Eigene Schichten für E-POST CHAOS 1.1.0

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
| `FIGUR` | Grundfigur 0–32, Rufname, Kostüm 0–12 und Werkzeug 0–33. Null behält das Standardwerkzeug. Grundfigur und Gegner folgen der Reihenfolge in der Galerie, ab Klaus mit 0. |
| `ARENA` | Werkstattkulisse 0–22, Bewegung 0–3, Falle 0–3. Danach folgen drei Plattformen mit jeweils X-Position, Breite und Höhe. |
| `CHAOS` | Ereignis 0–74 in der Reihenfolge der Sandbox, Intervall 6–60 Sekunden und Durchsage. |
| `PAKET` | Gegenstand 0–9 in der Reihenfolge des Handbuchs und eigene Aufschrift. Die Lieferung erscheint zur Ereigniszeit in der Mitte. |
| `MUSIK` | Tempo 72–172 BPM und acht Halbtonwerte von 0 bis 36. Null lässt die Melodie pausieren. |
| `RUNDE` | Modus 0–3 für Feierabend, Zeitvertrag, Schichtduell oder Portojagd, Gegner 0–32, Schwerkraft 0–2, Leben 1–5 und Dialog. Eine bis 24 Zeilen. |
| `ENDE` | Abschluss ohne weitere Angaben. |

Die Plattformen sind 120–360 Pixel breit. X liegt bei 135–1050 Pixeln, das rechte Ende höchstens bei 1160. Die Höhe liegt bei 205–462 Pixeln ab dem oberen Rand. Vertikal benachbarte Plattformen dürfen sich bei weniger als 62 Pixeln Abstand nicht überlappen. Jeder Abschnitt muss vom Boden aus über eine Kette von Sprüngen mit höchstens 226 Pixeln Höhenunterschied und weniger als 130 Pixeln horizontaler Lücke erreichbar sein.

## Grenzen

Die Verwaltung liest bis zu 32 verschiedene Pakete mit jeweils höchstens 8192 Bytes. Die Definitionen kombinieren die eingebauten Kampfregeln, Gegenstände und Effekte. Pakete enthalten keine ausführbaren Befehle und keine externen Dateien. Sie gelten nur für lokale Partien. Ausweise, KI-Lernen, Stempel und Online-Wettbewerbe bleiben davon getrennt.
