# Kompatibilität und Feldversuch

| Umgebung | Stand |
|---|---|
| Windows x64 | KR-Broker, Headless-Client, Spiel und Installation lokal getestet |
| Linux x64 | KR-Broker und Headless-Client als ELF unter Ubuntu in WSL getestet |
| UDP gesperrt | Automatik entscheidet sich für TCP. Das Spiel überträgt Sprache im inneren TLS-Strom |
| Nur Relay | Keine direkte Kandidatenfreigabe. UDP-Relay oder TCP |
| LAN, EPOST14 und Python-Relay | Getrennte Altpfade. Keine Übernahme eines KRVN-Tickets in die LAN-Suche |
| EPOSTV1 ohne vollständige Vertrauensdaten | Kein Beitritt |
| Öffentlicher Broker und zwei Anschlüsse | Ausstehend |

Für W01 auf einem autorisierten, erreichbaren Broker den Dienst mit dem eigenen Zertifikat starten. Host und Gast müssen tatsächlich unterschiedliche Anschlüsse verwenden. In der Spielquelle auf dem ersten Gerät das folgende Kommando ausführen. Auf dem zweiten Gerät Gast statt Host angeben. Den DNS-Beispielnamen ersetzen.

```powershell
./krvn_adapter/Feldversuch.ps1 -Game ./EPostChaos.exe -Role Host -Broker broker.example.org:47935 -Mode auto
```

Je einmal mit Nur Relay und mit beidseitiger Freigabe prüfen. Für die TCP-Referenz -Mode tcp verwenden. Beitrittsdauer vom bestätigten Enter bis zur Lobby, tatsächlichen Pfad je Gast, Spielverlauf, bestätigten Endstand und Hörbarkeit am Headset auf beiden Seiten dokumentieren. WLAN an einem Testgerät kurz verlassen und den Wiederbeitritt mit gültiger Einladung prüfen. Keine fremden Netze stören. Die Simulation und der lokale Datentransfer ersetzen diesen Nachweis nicht.
