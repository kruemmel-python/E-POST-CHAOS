# TATARUS Research

C++20-Quellen und die beiden Referenztests aus [KR-Research-Labs/TATARUS-Research](https://github.com/KR-Research-Labs/TATARUS-Research/tree/399f7ceae98c94a5b98337b4cf2cf74923813c36). Copyright 2026 Ralf Krümmel. [GPL-3.0-only](Kern/LICENSE) · [NOTICE](Kern/NOTICE). Die Integration liegt getrennt vom Forschungscode im übergeordneten Ordner. Der Spielbetrieb benötigt kein Sprachmodell.

Am 19.12.2026 wurden in social_appraisal.hpp und tatarus_organism.hpp zwei öffentliche Methoden für das Wiederherstellen der sozialen Bewertung ergänzt. Die fachlichen Berechnungen bleiben unverändert. Das Spiel vergibt fortlaufende Ereignisnummern. Nachrichten aus einer früheren Sitzung werden beim Laden nicht erneut gesendet.

Am 20.12.2026 ergänzt Version 1.5.0 in robot_mind.hpp und tatarus_mind.cpp den lesenden Zugriff inspectGameNetwork auf den vorhandenen Netzinspektor. Die Abfrage läuft unter der Sperre des Modells. Die Darstellung, die Archivierung und der isolierte Vergleich zweier Populationen liegen in der Spielanbindung. Die Messwerte beschreiben ein synthetisches Modell.

Version 1.5.1 ergänzt epcPreview in Bruecke.cpp. Der Dienst erstellt zur Laufzeit über die Speicherfunktionen des Modells eine zweite Population und behält die Originale im Speicher. Beim Verlassen tauscht er die Originale zurück. Die Schnittstellenversion ist 15101, das Profilverzeichnis bleibt TATARUS-150.
