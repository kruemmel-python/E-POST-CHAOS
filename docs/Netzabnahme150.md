# E-POST CHAOS 1.5.0 · Netzwerk und Sprache

Der Test verwendet Loopback und temporäre Profile. Er benötigt keine öffentlichen Dienste. Der Spielclient und der native Serverkern verwenden Protokoll 13. Stände älterer Protokolle können im Replay-Studio geöffnet werden. Für eine Live-Partie brauchen alle Teilnehmer dieselbe Version.

## Messungen

* Der Test mit dem Spielclient hat 100 Modi auf einem Gast und zwei Zuschauerinstanzen durchlaufen. Alle acht aktiven Plätze und 24 Zuschauer waren beim Verbindungsabbruch des Hosts besetzt. Der Test prüfte das Nachrücken, die Übernahme des laufenden Spiels durch einen Gast, das Wiederverbinden und die Zuordnung der Campuspositionen.
* In allen acht Varianten des Großkampfs ergaben die nachträglich korrigierten Eingaben bei einer bis zwölf Ticks Verzögerung dieselben serialisierten Bilder wie die rechtzeitig eingegebenen Aktionen. Das waren 96 Vergleiche. Weitere 108 Vergleiche prüften Sprünge, Bewegungen und Schilde in den Vierermodi Feierabend, Zeitvertrag und Schichtduell. In den übrigen Vierermodi bleibt der Eingabepuffer aktiv. Die Rückrechnung findet beim Host oder dedizierten Server statt. Das Spiel führt keine Vorhersage auf dem Gast-PC aus.
* Das Labor überprüfte auch 600 Ereignisnummern, abgeschnittene Pakete und die Geheimrolle in der Spionagerunde. Gast und Zuschauer erhielten jeweils die für ihren Platz zulässige Anzeige.
* Der Audiotest verglich verschobene Echokopien mit 1, 53, 113 und 319 Samples Versatz und eine unabhängige Tonspur. Zusätzlich wurden der ansteigende Geräuschpegel, das Kanalverhalten und die Stummschaltung von Zuschauer 24 geprüft.
* Die lokale Windows-Spracherkennung erkannte alle sechs mit Microsoft Hedda Desktop erzeugten Befehle. Die Probe erfasst die Grammatik und den Weg von digitalem PCM bis zum ausgewerteten Befehl. Die tatsächliche Erkennungsqualität in lauten Räumen und an unterschiedlichen Mikrofonen bleibt offen.
* In der Serververwaltung wurden die aus dem nativen Kern geladenen Namen, die Bindung an Loopback, ein TLS-Beitritt, Stummschaltung, Trennung, Stopp und Neustart geprüft. Der Relay-Test nutzte 31 parallele Gastverbindungen.

## Wiederholen

In PowerShell mit dem gebauten Spiel, den Serverbibliotheken und OpenSSL im Suchpfad lassen sich die Tests einzeln starten. Port 47931 muss für die Client- und Verwaltungstests frei sein. Die Serververwaltung nutzt Tk.

~~~powershell
./Labor/Sprachtest150.ps1
./Labor/Kern.ps1 -Job netz150
./tmp/labor/netz150.exe
./Netztest.ps1 -Exe ./EPostChaos.exe
python Online/Servertest.py
python Online/Servertest.py --spiel ./EPostChaos.exe
python Online/Relaytest.py
python Online/Verwaltungstest.py
~~~

Unter Linux prüft man den nativen Kern direkt mit Python 3.11 oder neuer.

~~~bash
python3 Online/Serverbau.py
python3 Online/Servertest.py
python3 Online/Relaytest.py
~~~

Für die Sprachprobe wird Labor/sprach150.cpp mit dem C++20-Compiler der KR-Toolchain, SDL3, ole32, oleaut32 und uuid gebaut. Die sechs Argumente sind rohe PCM-Dateien mit je einer Äußerung in der Reihenfolge „Post bereit“, „Post warten“, „Post lauter“, „Post leiser“, „Post stumm“ und „Post Untertitel“. Format S16LE, 16 kHz, ein Kanal.

## Komplettsicherung

Die separate Probe Labor/sicherung150.cpp verwendet ein neu erstelltes Testprofil und die echte EPostTatarus.dll. Das Spiel hat zwei Generationen mit je 100 Organismen exportiert, die Dateien wieder eingelesen und den Dienst neu gestartet. Verglichen wurden außerdem die Sportakte, die Biografie und die vor dem Import erstellte Kopie. Ein verändertes Archiv, ein fehlender Abschlussmarker und ein konkurrierender Dateizugriff wurden abgewiesen. Mit einer für Schreibzugriffe gesperrten Sportakte wurde zudem geprüft, dass die bereits eingelesenen Profildaten bei einem Fehler zurückgesetzt werden.

## Geltungsbereich

Die gleichzeitigen Teilnehmer waren lokale Prozesse und Testclients. Die Prüfung deckt weder Internetlatenzen noch Router- und Firewallkonfigurationen in fremden Netzen ab. Ein Vierstundentest wurde nicht ausgeführt.
