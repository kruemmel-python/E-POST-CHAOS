[← Zurück zu E-POST CHAOS](../README.md) · [Mehrspieler und Sprachchat](Mehrspieler.md)

# E-POST CHAOS entwickeln

Das Projekt kombiniert KR Unified Language, C++20 und Rust. Die KR Compiler IDE erzeugt beim Build die Sprachbrücke. SDL3 übernimmt Darstellung, Eingaben und Audio. Das Zielsystem ist Windows x64.

## Voraussetzungen

- [KR Compiler IDE](https://github.com/kruemmel-python/KR-Compiler-IDE) für Windows. Für Version 1.6.0 kam das Windows-Paket 4.3.2 zum Einsatz.
- Die vollständige Toolchain mit JDK, Cargo, C++20-Compiler und SDL3. Das Buildskript erwartet die Unterordner `dist`, `runtime` und `toolchain` im KR-Installationsverzeichnis.
- Für [TLS.ps1](../TLS.ps1) den MSYS2-MinGW64-GCC mit OpenSSL 3.6 und statischen Bibliotheken bereitstellen. Standardpfad ist C:/msys64/mingw64, überschreibbar mit `-OpenSSL`. Die portable DLL enthält OpenSSL und wird nur für Online-Spiele benötigt. Vor dem IDE-Start einmal das PowerShell-Skript Bauen.ps1 ausführen.
- Die Windows-Schriften Impact und Segoe UI. Für die Erzeugung des Handbuchs zusätzlich Consolas, Python 3, ReportLab und pypdf.

Figuren, Arenen, Musik und Effekte entstehen im Programmcode. Kommentare sind reine Bildschirmtexte. Eigene Aufnahmen, Musik und Chat nutzen SDL. Die optionale lokale Spracherkennung verarbeitet Eingaben. Python wird für die PDF-Erstellung und die automatisierte Auswertung im Labor benötigt.

## Windows-Build

### In der IDE

Öffne den Projektordner mit [EPostChaos.krproject](../EPostChaos.krproject). Der Einstiegspunkt ist [main.kr](../main.kr). Wähle **Windows x64** und starte den Build. Die generierte EXE und `SDL3.dll` liegen anschließend in `KR_BUILD`.

### Mit PowerShell

Führe die Befehle im Projektstamm aus. Passe den Beispielpfad an deine KR-Installation an. Schließe vor einem erneuten Build die dort laufende Spielinstanz.

```powershell
$KR = 'C:\Tools\KR-Compiler-Windows-x64-v4.3.2'
.\Bauen.ps1 -KR $KR -Test
```

[Bauen.ps1](../Bauen.ps1) ruft den KR-Compiler auf und führt mit `-Test` die Spielprüfungen aus. Der Parameter `-KR` überschreibt den lokalen Standardpfad des Skripts. Die spielbare Fassung entsteht im Ordner `EPostChaos-1.6.0`. Das Skript kopiert die EXE und die Laufzeitdateien außerdem in den Projektstamm.

| Datei im Windows-Paket | Zweck |
| --- | --- |
| `EPostChaos.exe` | Spielstart |
| `EPostTatarus.dll` | Organismussimulation für die Belegschaft |
| `TATARUS-Quellen.zip` | Komplette Quellen des eingebundenen Moduls und Lizenz |
| `assets/Orchester.epc` und `Orchester.json` | Lokale Musikbank und Quellenverzeichnis |
| `SDL3.dll` | SDL-Laufzeitbibliothek |
| `libiconv-2.dll` | Zeichensatzkonvertierung für SDL3 |
| `libiconv-Lizenz.txt` | Lizenz von GNU libiconv |
| `EPostTLS.dll` | TLS für alle Netzwerkdaten |
| `OpenSSL-Lizenz.txt` | Lizenz des TLS-Bausteins |
| `SDL3-Lizenz.txt` | Lizenztext von SDL3 |
| `Spielanleitung.pdf` | Bebildertes Handbuch für F8 |
| `Spielanleitung.txt` | Textfassung |
| `Setup.ps1` | Dialog für die Installation unter Windows |
| `Installieren.ps1` | Optionale Kopie für den aktuellen Windows-Benutzer mit Startmenü-Verknüpfung |
| `Online/` | Optionales Relay, Verzeichnis, Server und jeweilige Tests |
| `Mods/` | Beispielkampagne Nachtschalter 13 |
| `docs/` | GitHub Pages mit Spielanleitung und Entwicklerhandbuch |
| `Dokumentation/` | Hinweise zu Modi, Figuren, Netzwerk und Sprachchat |

### Server im vollständigen Paket

Der Parameter `-ServerBin` von Bauen.ps1 benennt das Verzeichnis mit den zwei separat kompilierten Serverbibliotheken. Baue EPostServer.dll unter Windows und libepostserver.so unter Linux mit Online/Serverbau.py aus demselben Quellstand. Details stehen in [Mehrspieler](Mehrspieler.md). Für den normalen Spielbetrieb werden weder Python noch die Servermodule benötigt.

## Tests

Mit `$env:EPOST_PYTHON="python"` und `./Labor/Konzern160.ps1` prüfst du den Konzern einschließlich dreier Browserrollen in einem eigenen Testordner. Die [Abnahme von 1.5.3](Abnahme153.md) umfasst die Korrekturen und das Windows-Paket. Der [Prüfbericht für Version 1.5.1](Abnahme151.md) enthält Paketprüfung, Netzwerkmessungen, Bildzeiten und Testgrenzen. Der [Prüfstand](../Labor/README.md) beschreibt den Wiederholungsablauf.

Nach einem erfolgreichen Build prüft dieser Befehl die direkte Netzwerkverbindung.

```powershell
.\Netztest.ps1
```

| Prüfung | Umfang |
| --- | --- |
| Spieltests mit `-Test` | Simulierte Kämpfe, Regeln, Menüs, Speicherung, Tasten, virtuelle Audiogeräte und Gamepad |
| [Netztest](../Netztest.ps1) | Vierer- und Achterräume auf `127.0.0.1`, Beitritt, Eingaben, Sprachübertragung, Hostwechsel und KI-Ersatz |
| Fenstertest | Programmstart, Wechsel in die Runde, Pause, Rückkehr und Beenden |

Der Ordner `Tests` enthält die Spielprüfungen in `Testbericht.txt`, die Ergebnisse des Netzwerktests in `Netztest.txt` und Screenshots. Der folgende Fenstertest ergänzt `Fenstertest.png` und `Audiotest.txt`.

<details>
<summary>Fenstertest in PowerShell ausführen</summary>

```powershell
$exe = (Resolve-Path .\EPostChaos.exe).Path
$tests = New-Item -ItemType Directory -Force -Path .\Tests
$env:EPOST_WINDOW_TEST = '1'
try {
    $prozess = Start-Process -FilePath $exe -WorkingDirectory $tests.FullName -WindowStyle Hidden -Wait -PassThru
    if ($prozess.ExitCode -ne 0) { throw "Fenstertest fehlgeschlagen ($($prozess.ExitCode))" }
} finally {
    Remove-Item Env:EPOST_WINDOW_TEST
}
```

</details>

Version 1.3.0 bestand 514 Einzelprüfungen im Windows-Build und erneut im entpackten Paket. Der Fenstertest und der lokale Netzwerktest bestanden ebenfalls. Die kurzen Karriereprüfungen stellen Siegbedingungen gezielt her. Die Messreihen im Labor spielen die Einsätze vollständig aus. Der Sprachtest nutzt virtuelle Geräte und synthetische Signale. Klang, Latenz über mehrere PCs, physische Controller und Spielbalance müssen zusätzlich unter realen Bedingungen beurteilt werden.

## Projektstruktur

| Bereich | Einstiegspunkte |
| --- | --- |
| Spiel und Eingabe | [spiel.hpp](../spiel.hpp), [tasten.hpp](../tasten.hpp) |
| Kampf und KI | [main.kr](../main.kr), [kampf.hpp](../kampf.hpp) |
| Regeln und Ziele | [regeln.hpp](../regeln.hpp), [auftraege.hpp](../auftraege.hpp) |
| Figuren und Bühnen | [grafik.hpp](../grafik.hpp), [figuren.hpp](../figuren.hpp), [halle.hpp](../halle.hpp), [welten.hpp](../welten.hpp) |
| Menüs und Profil | [menue.hpp](../menue.hpp), [schichtbuch.hpp](../schichtbuch.hpp), [ueber.hpp](../ueber.hpp) |
| Netzwerk | [netz.hpp](../netz.hpp), [netzbild.hpp](../netzbild.hpp), [online_menue.hpp](../online_menue.hpp) |
| Audio | [audiogeraete.hpp](../audiogeraete.hpp), [einstellungen.hpp](../einstellungen.hpp), [durchsagen.hpp](../durchsagen.hpp) |
| Sprachchat | [sprache.hpp](../sprache.hpp), [sprachaktivierung.hpp](../sprachaktivierung.hpp) |
| Tests | [test.hpp](../test.hpp), [netztest.hpp](../netztest.hpp) |

### Simulation und Netzwerk

Das Spiel berechnet 60 Simulationsschritte pro Sekunde. Die Rust-Funktion `launch_speed` in [main.kr](../main.kr) berechnet den Rückstoß aus Stress, Angriffskraft und Gewicht. Für die schnelle Wiederholung bleiben bis zu acht Sekunden an Momentaufnahmen im Arbeitsspeicher. Separat speichert das Studio in lokalen und selbst gehosteten Partien bis zu 54.000 Bilddatensätze für maximal 30 Minuten bei 30 Bildern pro Sekunde. Nachladen und Videoexport laufen lokal.

Der Host simuliert die Spielwelt. Die Gäste senden Eingaben und empfangen Momentaufnahmen. Version 1.6.0 verwendet Protokoll 14 über TCP-Port `47931`. Der Host leitet Stimmen über dieselbe Verbindung an die übrigen PCs weiter. Alle Kanäle laufen über TLS 1.3 mit einem neuen selbstsignierten Zertifikat pro Raum und SHA-256-Pinning. Der Host stellt die Raumidentität bereit. Die Sitzung hat keinen Klartextmodus.

### Sprachverarbeitung

SDL3 erfasst ein Monosignal mit 16 kHz in Blöcken von 20 ms. Die µ-Law-Kodierung benötigt pro sendendem PC und Empfänger rund 128 kbit/s an Audiodaten. Die lokale Sprachaktivierung berücksichtigt Pegel, Hintergrundgeräusch und Periodizität. Der Vorlauf umfasst bis zu 120 ms einschließlich Sprachbeginn. Die Automatik überbrückt Pausen von bis zu 360 ms. Sprachdaten sind weder Teil der Wiederholungen noch der Profildateien.

## Control Center in 1.5.1

[kontrollzentrum.hpp](../kontrollzentrum.hpp) enthält Befehle, Oberfläche, Protokoll und Rückkehr zum vorherigen Spielstand. [kollegen.hpp](../kollegen.hpp) plant Arbeit, Pausen und Kontakte. [abteilungen.hpp](../abteilungen.hpp) zeichnet die Stationen. Die Tests [control151.cpp](../Labor/control151.cpp) und [organismen150.cpp](../Labor/organismen150.cpp) prüfen die Spieloberfläche und die Rückkehr zum Original im nativen Dienst.

## TATARUS in 1.5.1

[Bauen.ps1](../Bauen.ps1) ruft [Tatarus/Bauen.ps1](../Tatarus/Bauen.ps1) auf. Der Ordner Tatarus enthält alle für das Modul verwendeten Originalquellen, die Spielbrücke, die Lizenz und die dokumentierten Änderungen. Die mitgelieferten Referenztests laufen mit `./Tatarus/Bauen.ps1 -Tests`. Vor einem Wechsel der Toolchain ein leeres Ausgabeverzeichnis angeben.

[leben.hpp](../leben.hpp) lädt das Modul aus dem Programmverzeichnis, übergibt die Reize und übernimmt Messwerte über einen Mutex. Die 100 Organismen werden parallel mit vier Rechenpfaden berechnet. Der Renderthread verarbeitet immer die letzte vollständige Gruppe. Die Profilwechsel warten auf die laufende Speicherung. Siehe [Spielablauf und Datensicherung](Leben150.md).

## Erweiterungen in 1.3.0

Die Client- und Serverstände müssen zum selben Quellstand gehören. `gross.hpp` enthält die Simulation für acht Plätze auf Spieler-PCs. `netzrunde.hpp` synchronisiert die zusätzlichen Plätze und die Koordinaten im Firmenrundgang. Der dedizierte Server bleibt bei regulären Modi und Turnieren. `fernsehen.hpp` wertet echte KI-Spiele aus, `chaosstudio.hpp` exportiert die zweite Version des lokalen Mod-Formats. Die Steuerung ist im [Studio-Leitfaden](Studio120.md) beschrieben.

## Lokale Daten

Das Spiel legt die folgenden Dateien unter `%APPDATA%\KR\EPostChaos` ab.

| Datei | Inhalt |
| --- | --- |
| `Stempelpass.txt` | Abzeichen, Rekorde, Karriere und fünf Werkstattplätze |
| `Tasten.txt` | Tastatur- und Gamepad-Belegung |
| `Optionen.txt` | Audioauswahl, Empfindlichkeit, Lautstärke und Spieloptionen |
| `Anzeige.txt` | Aktives Profil, Fenster, Kommentar und grafische Optionen |
| `Ausweis.txt` | Karrierepunkte und Zähler für Zeitung, Rangliste und Erfolge |
| `Stempelpass.txt.Figuren` | Lokale Figurenvarianten |
| `Firma.txt` | Statistik, Karten, Aufträge, Büro, Talente und TV-Saison |
| `KI-Training.txt` | Optionaler Lernstand und lokale Liga |
| `Technik.txt` | Anzeige, Effekte, Sprache und freiwillige Updateprüfung |
| `Sicherung/1` bis `Sicherung/3` | Automatische Sicherungen beim Profilwechsel oder Start |
| `Export`, `VorImport` | Manuelle Profilübertragung mit Sicherung vor der Wiederherstellung |
| `Schichtfolge100.txt` | Pokal, Nachtschicht und drei Geschichten |
| `Arena.epc`, `Film-*.epcr`, `Foto-*.png`, `Clip-*.avi` | Explizit exportierte Dateien |

Der erste Ausweis verwendet den bisherigen Speicherort. Die übrigen drei verwenden die Unterordner `Profil-2` bis `Profil-4`. Tastatur, Ton, Grafik und Geräteeinstellungen bleiben gemeinsam.

Geräte werden über ihren Namen und bei Namensgleichheit über die Reihenfolge zugeordnet. Beim ersten erfolgreichen Speichern übernimmt das Spiel ältere Profile einschließlich EPOST_BOOK_2 und EPOST_BOOK_3 in das Format EPOST_BOOK_4. Vor dem Ersetzen wird der letzte Stand nach Stempelpass.txt.bak kopiert. Darin stehen auch die Personalakten. Sichere den Profilordner vor dem Update, wenn du später auf eine ältere Version zurückgehen möchtest. Das Mikrofon startet nach dem Laden nie automatisch.

## Handbuch neu erzeugen

Die fertige [Spielanleitung](../Spielanleitung.pdf) liegt im Projektstamm. Für eine neue Ausgabe führe zuerst den KR-Build aus. Verwende dann aus derselben PowerShell-Sitzung den gewünschten Python-Interpreter mit installiertem ReportLab.

```powershell
.\Handbuch\Erstellen.ps1 -KR $KR -Python python
```

[illustrate.cpp](../Handbuch/illustrate.cpp) rendert Spielszenen und Beispieldaten mit SDL3. [manual.py](../Handbuch/manual.py) setzt die 73 Seiten samt Navigation und Lesezeichen. [Erstellen.ps1](../Handbuch/Erstellen.ps1) legt das PDF unter `output\pdf` ab und kopiert es in den Projektstamm sowie die vorhandenen Build- und Versionsordner.

## Abnahme 0.9.0

Alle 56 Hauptziele und 108 statistischen Gruppenziele wurden erreicht. Der lokale Test umfasste 2.160 aktive Bildzeiten einschließlich VSync mit einem Maximum von 10,87 ms. Der vollständige Abstand zwischen zwei Ausgaben erreichte maximal 18,48 ms. Die Balancefassung durchlief keinen vierstündigen Dauerlauf.

### Rita gegen Torsten

Ritas Wischsalto reicht jetzt 118 Pixel weit und hat mehr Rückstoß. Torstens Schlüsselwirbel reicht 105 Pixel weit und verursacht weiterhin 19 Stresspunkte. Diese Werte gelten gegen alle Figuren. Die folgende Tabelle zeigt Ritas Siege in KI-Duellen auf sechs Bühnen in beiden Sitzordnungen. Remis bleiben im Nenner.

| Regeln | Vor der Korrektur | Version 0.9.0 | Davon neue Kontrollgruppe |
| --- | ---: | ---: | ---: |
| Standard | 586/1.440 (40,69 %) | 730/1.440 (50,69 %) | 110/240 (45,83 %) |
| Ohne Gegenstände und Chaos | 537/1.440 (37,29 %) | 707/1.440 (49,10 %) | 119/240 (49,58 %) |

Die Gesamtsummen enthalten auch die für die Entwicklung verwendeten Startwerte. In der separaten Kontrollgruppe lag Rita im Standardspiel leicht hinter Torsten. Wie Menschen die Balance erleben, bleibt offen.

### Bildtakt und Windows-Paket

[Die Zeitsteuerung](../bildtakt.hpp) wartet bei aktivem VSync und Anzeigeperioden von 12 bis 18 ms vor der Eingabeabfrage. Für Simulation und Ausgabe reserviert sie mindestens 9 ms. Liegt die letzte Rechenzeit plus 3 ms darüber, steigt die Reserve sofort und sinkt schrittweise. Nach einer verspäteten Ausgabe korrigiert die Steuerung die Phase. Bei 120 oder 144 Hz entfällt die zusätzliche Wartezeit. Das bisherige Schutzlimit in der Hauptschleife bleibt bestehen. [Messverfahren](../Labor/README.md)

Der separate [Prüfstand](../Labor/README.md) beschreibt den Wiederholungsbefehl, die Kennzahlen und den vollständigen Abgleich mit den sechs Originaldateien. Die aktuellen Prüfzahlen stehen im [Abnahmebericht](Abnahme153.md). Die Prozesse für den tragbaren Test sehen im Suchpfad ausschließlich Windows-Systemordner. SDL3 benötigt die mitgelieferte libiconv-2.dll. Die Bibliothek stammt aus der KR-Toolchain und stimmt byteweise mit dem installierten [MSYS2-Paket für GNU libiconv](https://packages.msys2.org/package/mingw-w64-x86_64-libiconv) 1.19-1 überein.

Die Kampfschritte stehen in [simulation.hpp](../simulation.hpp), die Kontaktauflösung in [kontakte.hpp](../kontakte.hpp), die Markierungen in [marken.hpp](../marken.hpp) und die Profilverwaltung in [profil.hpp](../profil.hpp). Die [TLS-Anbindung](../tls.cpp) verwendet OpenSSL 3.6.3, das über TLS.ps1 statisch in EPostTLS.dll gelinkt wird. Der Quellstand verwendet keine externen Dienste für die lokale Runde.

## Hintergrund

Als Anregung für Spielmodi, Trainingsaufgaben, Arenabau und Rückblick diente die [Spielübersicht im Super Mario Wiki](https://www.mariowiki.com/Super_Smash_Bros._Brawl). Figuren und Grafiken entstehen im Programmcode. Der [Sampler](Studio130.md) spielt Aufnahmen mit dokumentierter CC0-Freigabe.
