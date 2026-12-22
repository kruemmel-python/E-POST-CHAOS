# Spielzentrale, Suche und Favoriten

Im Hauptmenü öffnet **F1**, ein Druck auf den rechten Stick oder die Schaltfläche unter den drei Schnellwegen die Spielzentrale. Im Spiel bleibt F1 die Hilfe. Die bisherige Startansicht ist die Vorgabe. Mit F4 oder Start wechselt die Vorgabe für das aktuelle Profil. Die Schaltfläche zeigt einen Stern, wenn die Spielzentrale als Startansicht gewählt wurde.

## Bedienung

- Wechsle mit Links und Rechts zwischen den acht Bereichen, Favoriten, Verlauf und dem gesamten Katalog. Oben und unten bewegen die Auswahl, Bild auf und Bild ab blättern. Mit der Maus kannst du die Bereiche anklicken und mit dem Rad scrollen.
- Tippe direkt einen Begriff. Die Suche erfasst alle Bereiche. „Büro“, „Buero“ und „Buro“ liefern dieselbe Auswahl. „100“ findet jeweils den letzten Modus, die letzte Figur und die letzte Arena. Bei „Kaffee“ erscheinen Klaus, Modi und die passenden Firmenfunktionen. Rücktaste löscht das letzte Zeichen, Entf die ganze Anfrage. Esc oder B verlässt die Spielzentrale.
- Klicke ins Suchfeld oder drücke X am Controller oder F5. Auf der Bildschirmtastatur wählst du mit dem Steuerkreuz und A. Druck auf den linken Stick löscht ein Zeichen. B beendet die Texteingabe. Danach kannst du mit A das Ziel öffnen.
- Enter oder A öffnet das ausgewählte Ziel. Modus, Figur für P1 und Bühne führen zum Schichtplan. F6 startet bei diesen drei Zielarten die Computerpartie. Unter Leben bleibt die frühere Spielsuche mit Kategorienwechsel und den Kürzeln F2 und F3 erhalten.
- F2, Y oder ein Klick auf den Stern fügt das Ziel hinzu oder entfernt es. F3 oder der rechte Stick öffnet die Favoriten. F7 und F8, die Schultertasten oder die beiden Pfeile in der Liste verschieben den ausgewählten Favoriten.
- Bei der Rückkehr ins Hauptmenü erscheint wieder die vorherige Trefferliste. „Letzte Konfiguration“ lädt das lokale Regel- und Platzprofil zur Kontrolle in den Schichtplan. Schließe dafür die damals verwendeten Controller an. Der Verlauf enthält bis zu 32 verschiedene letzte Ziele einschließlich gespielter lokaler Modi.
- Unter Firma & Wirtschaft öffnest du die Firmenleitung oder direkt einen Bereich der Konzernzentrale. Für die gemeinsame Geschäftsführung ist der separate Dienst erforderlich. Die Suche startet ihn nicht. Für die Verwaltung muss das lokale Firmenprofil verfügbar sein. Mod-Einträge zeigen die tatsächlich verwendeten Regeln und öffnen die Offline-Auswahl ohne Wertung.

## Speicherung und Prüfung

Die Datei `Spielzentrale.txt` liegt im jeweiligen Profil. Das Format `NAV_1` enthält die Startansicht, gespeicherte Ziele, Verlauf und die zuletzt gültige lokale Konfiguration. Beim ersten Laden ohne neue Datei werden gültige Werte aus `Favoriten.txt` übernommen. Die alte Datei wird nicht verändert. Mod-Ziele sind über Autor und Paketname adressiert. Fehlende Pakete bleiben gespeichert und sind erst wieder abrufbar, wenn der Mod-Scanner sie akzeptiert. Eine erneute Suche führt weder Käufe noch Vertragsabschlüsse aus.

`navigator.hpp` enthält den Katalog und die Navigation. `menue.hpp`, `schichtstart.hpp`, `spiel.hpp` und `zentrale.hpp` verbinden sie mit der Geräteauswahl, dem Profil und den bisherigen Wegen. `schichtleben.hpp` und `lebensbild.hpp` behandeln die alte Suche. `grafik.hpp` erlaubt die unveränderte Anzeige eingegebener Begriffe auch bei englischer Oberfläche.

Der integrierte Test in `navigationstest.hpp` läuft über `test.hpp` im separaten Testverzeichnis. Er prüft die Migration der drei bisherigen Favoriten, doppelte und ungültige Einträge, fehlende Mods, die zwei Profile, den Katalog, mehrdeutige Namen, Eingaben ohne Treffer, UTF-8-Korrektur, die Gerätewahl und die Wiederherstellung der Suche. Für die Sichtprüfung entstehen Spielzentrale.png, Suche-Kaffee.png, Navigation-English.png und Navigation-Keyboard.png. Controller-Tasten werden über die Zuordnung simuliert.
