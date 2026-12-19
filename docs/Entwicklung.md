[← Zurück zu E-POST CHAOS](../README.md) · [Mehrspieler und Sprachchat](Mehrspieler.md)

# E-POST CHAOS entwickeln

Das Projekt kombiniert KR Unified Language, C++20 und Rust. Die KR Compiler IDE erzeugt beim Build die Sprachbrücke. SDL3 übernimmt Darstellung, Eingaben und Audio. Das Zielsystem ist Windows x64.

## Voraussetzungen

- [KR Compiler IDE](https://github.com/kruemmel-python/KR-Compiler-IDE) für Windows. Für Version 0.7.0 kam das Windows-Paket 4.3.2 zum Einsatz.
- Die vollständige Toolchain mit JDK, Cargo, C++20-Compiler und SDL3. Das Buildskript erwartet die Unterordner `dist`, `runtime` und `toolchain` im KR-Installationsverzeichnis.
- Die Windows-Schriften Impact und Segoe UI. Für die Erzeugung des Handbuchs zusätzlich Consolas, Python 3 und ReportLab.

Figuren, Arenen, Musik und Effekte entstehen im Programmcode. Die optionalen Durchsagen nutzen die lokale Windows-Sprachausgabe. Python wird nur für die PDF-Erstellung benötigt.

## Windows-Build

### In der IDE

Öffne den Projektordner mit [EPostChaos.krproject](../EPostChaos.krproject). Der Einstiegspunkt ist [main.kr](../main.kr). Wähle **Windows x64** und starte den Build. Die generierte EXE und `SDL3.dll` liegen anschließend in `KR_BUILD`.

### Mit PowerShell

Führe die Befehle im Projektstamm aus. Passe den Beispielpfad an deine KR-Installation an. Schließe vor einem erneuten Build die dort laufende Spielinstanz.

```powershell
$KR = 'C:\Tools\KR-Compiler-Windows-x64-v4.3.2'
.\Bauen.ps1 -KR $KR -Test
```

[Bauen.ps1](../Bauen.ps1) ruft den KR-Compiler auf und führt mit `-Test` die Spielprüfungen aus. Der Parameter `-KR` überschreibt den lokalen Standardpfad des Skripts. Die spielbare Fassung entsteht im Ordner `EPostChaos-0.7.0`. Das Skript kopiert die EXE und die Laufzeitdateien außerdem in den Projektstamm.

| Datei im Windows-Paket | Zweck |
| --- | --- |
| `EPostChaos.exe` | Spielstart |
| `SDL3.dll` | SDL-Laufzeitbibliothek |
| `SDL3-Lizenz.txt` | Lizenztext von SDL3 |
| `Spielanleitung.pdf` | Bebildertes Handbuch für F8 |
| `Spielanleitung.txt` | Textfassung |

## Tests

Nach einem erfolgreichen Build prüft dieser Befehl die direkte Netzwerkverbindung.

```powershell
.\Netztest.ps1
```

| Prüfung | Umfang |
| --- | --- |
| Spieltests mit `-Test` | Simulierte Kämpfe, Regeln, Menüs, Speicherung, Tasten, virtuelle Audiogeräte und Gamepad |
| [Netztest](../Netztest.ps1) | Ein Host und drei Gäste auf `127.0.0.1`, abgewiesener Beitritt, Eingaben, Sprachübertragung, Ausstieg und KI-Ersatz |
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

Für Version 0.7.0 bestanden 238 Einzelprüfungen, der Fenstertest und der lokale Netzwerktest. Die Karriereprüfungen stellen Siegbedingungen gezielt her. Der Sprachtest nutzt virtuelle Geräte und synthetische Signale. Klang, Latenz über mehrere PCs, physische Controller und Spielbalance müssen zusätzlich unter realen Bedingungen beurteilt werden.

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

Das Spiel berechnet 60 Simulationsschritte pro Sekunde. Die Rust-Funktion `launch_speed` in [main.kr](../main.kr) berechnet den Rückstoß aus Stress, Angriffskraft und Gewicht. Für die Wiederholung bleiben bis zu acht Sekunden an Momentaufnahmen im Arbeitsspeicher.

Der Host simuliert die Spielwelt. Die Gäste senden Eingaben und empfangen Momentaufnahmen. Version 0.7.0 verwendet Protokoll 5 über TCP-Port `47931`. Der Host leitet Stimmen über dieselbe Verbindung an die übrigen PCs weiter. Die Übertragung ist unverschlüsselt.

### Sprachverarbeitung

SDL3 erfasst ein Monosignal mit 16 kHz in Blöcken von 20 ms. Die µ-Law-Kodierung benötigt pro sendendem PC und Empfänger rund 128 kbit/s an Audiodaten. Die lokale Sprachaktivierung berücksichtigt Pegel, Hintergrundgeräusch und Periodizität. Der Vorlauf umfasst bis zu 120 ms einschließlich Sprachbeginn. Die Automatik überbrückt Pausen von bis zu 360 ms. Sprachdaten sind weder Teil der Wiederholungen noch der Profildateien.

## Lokale Daten

Das Spiel legt die folgenden Dateien unter `%APPDATA%\KR\EPostChaos` ab.

| Datei | Inhalt |
| --- | --- |
| `Stempelpass.txt` | Abzeichen, Rekorde und die Werkstattbühne |
| `Tasten.txt` | Tastatur- und Gamepad-Belegung |
| `Optionen.txt` | Audioauswahl, Empfindlichkeit, Lautstärke und Spieloptionen |

Geräte werden über ihren Namen und bei Namensgleichheit über die Reihenfolge zugeordnet. Die laufende Karriere und die automatische Mikrofonaktivierung werden nicht dauerhaft gespeichert.

## Handbuch neu erzeugen

Die fertige [Spielanleitung](../Spielanleitung.pdf) liegt im Projektstamm. Für eine neue Ausgabe führe zuerst den KR-Build aus. Verwende dann aus derselben PowerShell-Sitzung den gewünschten Python-Interpreter mit installiertem ReportLab.

```powershell
.\Handbuch\Erstellen.ps1 -KR $KR -Python python
```

[illustrate.cpp](../Handbuch/illustrate.cpp) rendert Spielszenen und Beispieldaten mit SDL3. [manual.py](../Handbuch/manual.py) setzt die 35 Seiten samt Navigation und Lesezeichen. [Erstellen.ps1](../Handbuch/Erstellen.ps1) legt das PDF unter `output\pdf` ab und kopiert es in den Projektstamm sowie die vorhandenen Build- und Versionsordner.

## Hintergrund

Als Anregung für Spielmodi, Trainingsaufgaben, Arenabau und Rückblick diente die [Spielübersicht im Super Mario Wiki](https://www.mariowiki.com/Super_Smash_Bros._Brawl). Figuren, Spielszenen, Musik und Grafiken entstehen im eigenen Programmcode.
