# Dienstag im Betrieb

In der achten Registerkarte findest du sieben Bereiche. Für einen schnellen Einstieg öffne zuerst **Neurozentrum** und wechsle dann in **Lebensgeschichten**. In der Registerkarte **Leben** bleiben der bisherige Monitor und die Firmenleitung erreichbar.

## Neurozentrum

Links und rechts wechseln die Person. Oben und unten blättern durch zehn Stationen. Mit **C** merkst du eine Vergleichsperson. **G** hilft, **X** sendet einen Konflikt, **V** pausiert den Organismendienst und dessen Einfluss auf die lokale KI. Mit **E** exportierst du einen Schnappschuss aller 100 Rollen nach `Neurozentrum.csv`. Enter führt zum bisherigen Monitor.

Die Netzansicht zeigt die ersten 96 Neuronen sowie bis zu 768 aktive Verbindungen zwischen den angezeigten Neuronen. Positionen im Kreis dienen der Lesbarkeit. Membranpotential, Aktivität und Verbindung stammen aus dem laufenden TATARUS-Kern. In der Ansicht Neuronennetz kennzeichnet Gelb eine schnelle Aktivität über 1 Hz, Rot ein Membranpotential über −55 mV bei niedrigerer Aktivität. Mint markiert die übrigen Neuronen. Die Synapsenansicht unterscheidet positive und andere Gewichte.

Jede Rolle hat einen eigenen SyntheticOrganism, einen eigenen sozialen Zustand und ein eigenes Kontextgedächtnis. Vier Rechenpfade verarbeiten die Population. Die Simulationsschritte entsprechen jeweils 0,1 Modellsekunden. Bei hoher Last sinkt das Verhältnis zur Echtzeit. Der Zeitraffer der Firma beschleunigt die Firmenuhr, die Organismen verarbeiten die veränderten Reize im eigenen Takt. Die Online-Sitzung, die Wiederholung und die Kämpfe in Buch VI bleiben von der persönlichen KI-Anpassung getrennt.

## Biografie und Stadt

Das Spiel hält pro Rolle die letzten 64 Ereignisse fest. **E** exportiert sie nach Lebenslauf.csv. Die Personen- und Ortsnummern in den CSV-Dateien beginnen bei null. Die Orte 0–99 stehen für die Stadt, ab 100 folgen die Arenen. Diese Liste protokolliert Spielsituationen. Das Lernmodell verwaltet seine eigenen Beobachtungen davon getrennt.

Unter **Nacht → Nacht auf dem Campus** öffnet Tab einen Stadtplan mit zehn Zeilen. Klicke einen Ort an, um dorthin zu laufen. Die erste Aktion an einer Station ab Zeile fünf startet eine Expressroute. Das Ziel steht rechts oben. Der Auftrag bleibt beim Profilwechsel erhalten. Du erhältst 25 Euro für die Zustellung. Die nächste Station bietet einen Anschlussauftrag. F6 startet einen Rundgang.

In der **Stadtwerkstatt** wählst du mit links und rechts eine Person und mit oben und unten deren Ziel. Tab stellt einen täglichen Termin von 6 bis 22 Uhr ein. Ein Termin gilt eine Stunde. Medizinische Pausen gehen vor. Tippe bis zu 60 Buchstaben, Ziffern und Leerzeichen. Enter übernimmt den Dialog, Entf löscht Termin und Text. Das Hauptmenü öffnet mit ADMIN das [KR Developer Control Center](Control151.md). Seit 1.5.1 bleiben Experimente mit der Firmenwelt und den Organismen in einer Testkopie.

## Der Kaffeeversuch

Die Pfeile wählen Startwert und Empfänger. Enter startet zwei unabhängige Populationen mit je hundert frisch initialisierten Instanzen. In beiden Firmen erhält jede Person pro Schicht einen Kontakt und einen Modellschritt. Die einzige Intervention am ersten Tag in B bündelt Lob, Bewegung, Geräusch und einen Antriebsbonus. Sie repräsentiert die zusätzliche Tasse im Spiel. Das Modell bildet keinen Koffeinstoffwechsel ab.

Initiative, Vorsicht und Prognose beeinflussen mit dem vorherigen Antrieb zweier Personen das Ergebnis der Schicht. Die Punktzahl zählt Mitarbeiter, deren neuer Antrieb den vorherigen ihres Partners übersteigt. „Verändert“ misst abweichende Antriebswerte gegenüber A. **E** schreibt beide Tagesreihen nach Zeitlinien.csv. Ein Durchlauf berührt keine persönlichen Organismen. Ein identischer Startwert und dieselbe Person sind die Grundlage für Wiederholungen.

## Sport und Fernsehen

Der Sportmanager führt vier Plätze. Tab blättert durch die Kandidaten, T tauscht einen Kollegen für fünf Credits ein. G kauft für zwei Credits eine Trainingsstufe mit zusätzlicher Startenergie und Schutz. Links und rechts wählen die Disziplin oder den Zehnkampf. Enter spielt selbst, F6 lässt zwei Computer antreten. Zwölf Spiele bilden eine Saison. Ab 24 Punkten gibt es den Pokal. Ein Sieg bringt drei Punkte, ein Remis einen.

Das Tagesprogramm richtet sich nach der Firmenuhr. Tab springt zur aktuellen Sendung. Enter öffnet eine thematisch passende Vorführung. F6 ruft die aktuelle Sendung auf. Links und rechts ändern das Tempo. Die Nachrichten verwenden die zuletzt simulierten Betriebsereignisse.

## Profil und eigene Musik

Windows speichert das erste Profil in %APPDATA%\KR\EPostChaos, weitere in Profil-2 bis Profil-4. TATARUS-150 verwendet zwei Generationen mit Prüfsummen und verlustfreier XPRESS-Huffman-Kompression. Die erste Übernahme liest TATARUS-140 und lässt die Dateien der Vorgängerversion erhalten. Eine beschädigte Biografie wird gegen Überschreiben geschützt. Vor einem PC-Wechsel empfiehlt sich eine zusätzliche Kopie des vollständigen Profilordners bei geschlossenem Spiel.

Der Musikimport benötigt FFmpeg im Suchpfad. Für lokal verwendbare WAV-, OGG- und MP3-Dateien im Spielordner PowerShell öffnen und zum Beispiel folgenden Befehl aufrufen.

    .\Musikimport.ps1 -Datei "D:\Musik\Schicht.ogg" -Titel 1 -Profil 1

Die lokale Kopie enthält maximal zehn Minuten Stereo-PCM mit 44,1 kHz. Zum Austauschen einer vorhandenen Datei dient -Ersetzen. In der Jukebox schaltet **I** zwischen eigenen Titeln und Originalen um, **Z** wählt einen freigeschalteten Titel zufällig aus. Eigene Musikdateien bei einem Profilumzug separat mitnehmen.
