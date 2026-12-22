# E-POST CHAOS 2.0.0 unter Linux x64

Diese experimentelle Ausgabe startet das Windows-Spiel über Wine. Der separate KRVN-Broker läuft nativ. Wine selbst ist nicht enthalten.

1. Installiere Wine mit 64-Bit-Unterstützung über deine Distribution. Verwende eine grafische Sitzung und ein normales Benutzerkonto.
2. Entpacke das Archiv vollständig in einen beschreibbaren Ordner. Öffne dort ein Terminal.
3. Starte das Spiel mit `bash Start.sh`. Beim ersten Start richtet Wine das eigene Profil ein. Mit **4** öffnest du den KI-Marathon.

Das Profil liegt unter `$XDG_DATA_HOME/epost-chaos/wine64`, üblicherweise in `~/.local/share/epost-chaos/wine64`. Mit `EPOST_WINEPREFIX` kannst du einen anderen absoluten Pfad angeben. Bewahre dieses Profil bei Updates auf.

Die deutsche Anleitung liegt als PDF und Text bei. Für die anderen Ausgaben entpacke [alle Handbücher](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.0.0/EPostChaos-2.0.0-Handbuecher.zip) im Spielordner. Öffne die PDF bei Bedarf direkt im Linux-PDF-Reader.

Der [native Broker](https://github.com/kruemmel-python/E-POST-CHAOS/releases/download/v2.0.0/KRVN-1.0-Linux-x64.zip) ist nur für den Betrieb eines eigenen KRVN-Servers erforderlich. Die [Anleitung](https://github.com/kruemmel-python/E-POST-CHAOS/blob/v2.0.0/KRVN/docs/Broker.md) erklärt die Einrichtung.
