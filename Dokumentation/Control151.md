# KR Developer Control Center und Firmenrundgang

## In zwei Minuten zu Ritas erster Testschicht

1. Öffne im Hauptmenü **Dienstag → KR Developer Control Center** oder tippe `ADMIN`. Im Firmenrundgang und auf dem Campus führt **F9** direkt dorthin. Warte oben auf **TESTKOPIE**.
2. Tippe `person rita` und drücke **Enter**. Rechts siehst du Ritas Aufgabe, Puls, Sauerstoffsättigung, Simulationsschritte und Kontakte. Die Kurve zeigt den Pulsverlauf. Mit **Bild auf** und **Bild ab** wechselst du die Person.
3. Probiere nacheinander `lob`, `streit` und `klaeren` aus. Lass jeweils kurz Zeit für die Reaktion. Der Verlauf hängt von den bisherigen Erfahrungen der Figur ab. Alle Werte beschreiben die Simulation.
4. Gib `folgen` ein. Die Kamera begleitet Rita auch durch Türen. Mit **WASD** übernimmst du wieder. **F9** bringt dich aus dem Testcampus zurück.
5. Mit **Esc** löschst du zunächst die Eingabe oder schließt Hilfe und Protokoll. Im leeren Hauptfenster beendet **Esc** den Test. Du kehrst zum ursprünglichen Profil zurück.

### Bedienung ohne Tippen

Wähle oben einen Reiter und links eine Zeile. Darunter erscheint die Erklärung. **−** und **+** ändern Werte. Die rechte Schaltfläche schaltet einen Effekt um oder startet die Aktion. Bei der Raumauswahl öffnet **Start** das Ziel. Ein Klick auf die Erklärung übernimmt den Befehl in die Eingabezeile.

Mit **Tab** wechselst du die Gruppe oder vervollständigst eine angefangene Eingabe. **↑ ↓** wählen eine Zeile oder einen Vorschlag, **← →** ändern Werte. **Strg + ↑ ↓** blättert durch zuletzt ausgeführte Befehle. **Entf** leert die Zeile, **F1** zeigt die Hilfe. Die Befehlswörter bleiben in beiden Sprachfassungen deutsch.

## Befehlsübersicht

| Gruppe | Eingaben und Wirkung |
| --- | --- |
| Effekte | `kaffee 999` beschleunigt ab 42 Tassen. `schwerkraft 0` lässt dich schweben, `schwerkraft 1` beendet den Effekt. `alle_tanzen`, `chef_urlaub` und `rita_wutmodus` schalten die jeweilige Aktion um. `ralf_bart 500` wechselt zu Ralf und verlängert seinen Bart. |
| Firmenwelt | `zeit 08:15` berechnet die Dienstpläne neu. `tempo 0` stoppt die Firmenuhr, `tempo 1` bis `tempo 100` regeln sie. `wetter 0` bis `wetter 3` wählen Sonne, Regen, Schnee oder Gewitter. `montag_entfernen` überspringt einen Montag. `raum 7` öffnet die Personalabteilung. `torsten_reparieren` behebt alle Störungen. |
| Personal | `person 6` oder `person rita` wählt Rita. `folgen` startet die Beobachtung. `rufen` holt einen Kollegen und gibt beim zweiten Mal den Dienstplan frei. `lob`, `streit` und `klaeren` senden soziale Signale. |
| Kampftest | Wähle mit `person rita`, `gegner torsten` und `arena 3` die Besetzung und Bühne. `duell` startet einen KI-Kampf. Mit `ereignis 600` und danach `chaos` startet der Kampf mit dem gewählten Ereignis. **Esc** führt zurück. `stoerung 3` erzeugt drei Defekte im Betrieb. |
| Diagnose | `pause` stoppt oder startet Firmenuhr und neuronale Simulation. `schritt` bewegt bei stehender Uhr die Firma eine Minute weiter. `protokoll` öffnet die Sitzungshistorie, **Bild auf/ab** blättert. `export` schreibt die Messwerte und das Protokoll. `hilfe` zeigt die Bedienung. `reset` zweimal innerhalb von sechs Sekunden verwirft den Versuch und erstellt eine neue Kopie. |

## Im Firmenrundgang

Unter **Firma → Firmenrundgang** wählst du mit Pfeiltasten eine Tür, **Q/E** wechseln das Stockwerk. **Enter** startet die bisherige Türaktion. Mit **C** betrittst du den zugehörigen Campusort. Unter **Nacht → Nacht auf dem Campus** kommst du direkt auf den Campus.

- **WASD** oder ein Klick auf den Boden bewegt deine Figur. Über die Pfeile am Rand erreichst du Nachbarorte. **Tab** öffnet die Karte mit 100 Zielen. Ein Klick startet die Route. **F6** startet und stoppt den automatischen Rundgang.
- **Enter** oder ein Klick auf die mittlere Station benutzt sie. In der Personalabteilung beantragst du Urlaub. Beim Betriebsrat setzt du eine Pause durch. Fahrzeuge bleiben vor Büros stehen.
- Klicke einen Kollegen an. **Leertaste** spricht ihn in der Nähe an. Mit **G** hilfst du, mit **X** beginnst du Streit. **F** oder Rechtsklick folgt der Figur. **L** öffnet die Livewerte.
- **R** nimmt einen Auftrag an. Die Auswahl berücksichtigt Nähe, Bedarf und Belastung. Drücke erneut **R**, um zum Ziel zu laufen. Dort beendet **Enter** den Auftrag. Du erhältst 35 Euro und stärkst die Beziehung. Die offene Aufgabe gilt für die laufende Sitzung.

## Profil und Ton

Tests sind lokal. Der Dienst erstellt Kopien der 100 TATARUS-Organismen. Die Originale ruhen während des Versuchs. Im Test bleiben Bereiche mit eigener Fortschrittsspeicherung gesperrt. Schließe eine zweite laufende Spielinstanz mit demselben Profil, falls der Dienst keinen Zugriff erhält.

Ein expliziter Export ersetzt `KR-Messwerte.csv` und `KR-Protokoll.txt` im aktiven Profil unter `%APPDATA%\KR\EPostChaos` oder im Unterordner für das gewählte Profil. Die CSV enthält eine Zeile je Person. Raum und Ziel sind von 1 bis 100 nummeriert. Die Spalte duty verwendet 0 Arbeit, 1 Pause, 2 Erholung, 3 Kaffee, 4 Freunde, 5 Erkundung, 6 Reparatur, 7 Fahrt, 8 Besuch und 9 Reinigung.

Kampfkommentare und Dialoge erscheinen als Text. Die automatische Windows-Stimme entfällt. Im Schichtplan schaltet **V** eigene Aufnahmen, **M** regelt Spielton und Musik. In der Jukebox zeigt **G** beim ersten Titel den Liedtext. Im Online-Raum bleibt **F9** für den Headset-Chat reserviert.
