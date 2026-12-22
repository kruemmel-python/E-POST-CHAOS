# E-POST CHAOS 1.8.0 · Lokaler Prüfbericht

Die Windows-x64-Fassung verwendet die KR-i18Token-Engine. Hinweise zur Bedienung und Pflege stehen in [Sprachen180.md](Sprachen180.md).

| Prüfung | Ergebnis |
|---|---|
| Kataloge | 20 Sprachvarianten mit je 22.354 Einträgen, davon 7.514 Handbuchsegmente. Keine fehlenden oder ungültigen Schlüssel |
| Spieltexte und Sprachwechsel | 8.276 Prüfungen bestanden |
| Online-Sprachtests | 225 Prüfungen bestanden |
| Serververwaltung | 20 Sprachen geladen, kein Rückgriff auf Ersatzkataloge im HTTP- und Tk-Test |
| Netzwerk | TLS mit 8 Spielern und 24 Zuschauern sowie Moderation und Sprachkanal geprüft |
| Handbücher | Je 698 Seiten und 4.695 interne Links geprüft. Alle 20 PDF-Einzelprüfungen erfolgreich |
| Windows-Spieltests | 974 beim Build und 974 nach separater Installation bestanden |
| Startprobe | SDL OK, Lebensprobe 0 100 1 |
| Verteilung | ZIP mit 163 Einträgen und 1.386.539.830 Bytes. CRC, Entpacken und SHA-256 geprüft |

Die Prüfung erkannte nicht darstellbare Zeichen in chinesischen und koreanischen Texten. Nach Korrektur folgten neue Einzelprüfungen und Katalogtests. Ein paralleler Sammellauf konnte das bereits belegte chinesische Protokoll nicht erneut öffnen. Maßgeblich sind die 20 erfolgreichen Einzelprotokolle.

Die Übersetzungen entstanden lokal mit Offline-Modellen und redaktionellen Korrekturen. Die technischen Prüfungen erfassen keine vollständige muttersprachliche Begutachtung. Einzelne Wortspiele, dynamische Meldungen und Textbreiten bleiben prüfenswert. Für Linux wurde der unveränderte Serverkern aus 1.7.0 übernommen. Der Vierstundentest entfiel auf Wunsch.
