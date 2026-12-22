# KR Virtual Network 2.0

KRVN verbindet Anwendungen über ausgehende Verbindungen zu einem selbst betriebenen Broker. Version 2.0 ergänzt die private Einladung um [öffentliche Räume, Kurzcode und Hostwechsel](docs/Verzeichnis.md). Peer 1 ist der Host. Die übrigen IDs gelten im aktuellen Raum. Es entstehen keine Windows-Netzadapter oder Routen.

## Eigenständig bauen

Vorausgesetzt sind PowerShell 7, die vollständige Windows-Ausgabe von KR 4.3.2 einschließlich Rust- und Zig-Toolchain sowie Go 1.27. Die Prüfungen verwenden zusätzlich Python 3, OpenSSL und für den Linux-Start Ubuntu x64. Es werden keine Go-Drittmodule heruntergeladen.

```powershell
$KR = 'H:/KR-Compiler/release-stage-v4.3.2/KR-Compiler-Windows-x64-v4.3.2'
./scripts/Build.ps1 -KR $KR -Out H:/KRVN_Work/Windows
./scripts/Build.ps1 -KR $KR -Out H:/KRVN_Work/Ubuntu -Linux
python tests/abi.py H:/KRVN_Work/Windows/KRVN.dll
python tests/smoke.py H:/KRVN_Work/Windows
go test -count=1 -parallel 4 -timeout 8m ./udp ./transport
```

Der Build erzeugt zwei eigenständige KR-Projekte aus broker und examples unter dem mit -Work wählbaren Arbeitsverzeichnis. Die Eingaben main.kr.in werden dort als main.kr bereitgestellt. So lädt die rekursive KR-Quellsuche im übergeordneten Spiel keine weiteren Einstiegspunkte. Die KR-CLI erzeugt C++20 mit Rust-Grenzprüfung und nativer Python-AOT-Policy. Der Brokerkern und der Netzwerk-Client sind Go-Bibliotheken im selben Prozess. Windows benötigt die jeweilige DLL neben der EXE. Unter Linux gehören die .so-Dateien neben die ausführbaren Dateien. Nach dem Entpacken bei Bedarf chmod +x KrvnBroker KrvnExample ausführen.

## Schnelltest

Im KRVN-Quellordner unter Linux `sh scripts/Linux.sh /pfad/zum/bin --selftest` ausführen. Die Prüfung startet echte Prozesse mit einem lokalen temporären Zertifikat. Host und Gast übertragen pro Pfad je 16 MiB in beide Richtungen. Die Einladung wird über anonyme Prozessleitungen weitergegeben. Der Test benötigt keine externen Dienste.

Manuell startet `KrvnExample host broker.example.org:47935 - tcp` den Host. Er gibt die private Einladung einmal auf der Konsole aus. Beim Gegenstück `KrvnExample guest broker.example.org:47935 - tcp` die Einladung über die Standardeingabe übergeben. Ersetze den Beispielnamen durch deinen eigenen Broker. Statt - ist ein PEM-Vertrauensanker möglich. Das Beispiel prüft nur Testbytes und keine unabhängige Anwendungsidentität. Teile Einladungen über einen vertrauenswürdigen Kanal.

- [Betrieb und Zertifikate](docs/Broker.md)
- [Raumprotokoll und Sicherheitsgrenzen](docs/Transport.md)
- [Direkte UDP-Verbindungen und Relay](docs/UDP.md)
- [C-ABI und Einbindung](docs/API.md)
- [Ausgangsstand des ersten Prüfprojekts](docs/Bestand.md)

Der aktuelle Nachweis gilt für die lokale Testumgebung. Es gibt keinen voreingestellten öffentlichen Dienst und keine Zusicherung, dass fremde Netzbetreiber die Verbindungen erlauben.
