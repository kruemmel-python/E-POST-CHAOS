# Großkampf · Kampf und Eingaben

## Bedienung

Unter **Studio → Großkampf** wechselt **R** zwischen den acht bekannten Regeln. Enter startet mit einem Menschen, F6 mit acht Bots. Online wählt der Host die Regel mit R. Der Großkampf nutzt den gemeinsamen Eingang von Tastatur 1 und dem ersten Controller. Die folgenden Beispiele beziehen sich auf die Standardbelegung.

- **S / B** blockt. Maximal 42 aktive Schritte Schutz entsprechen bei Normaltempo 0,7 Sekunden. Ein geblockter Kontakt verbraucht sieben weitere Einheiten. Mehrere Treffer im selben Schritt belasten den Schild gemeinsam. Der letzte geschützte Schritt wehrt alle regulären Treffer ab.
- Die folgende Sperre dauert 30 aktive Schritte, also bei Normaltempo eine halbe Sekunde. Bewegung bleibt möglich. Zum erneuten Blocken einmal loslassen, auch während der Sperre. Vor einem Bruch regeneriert jeder Schritt ohne Block genau eine Einheit. So lässt sich ein fast verbrauchter Schild durch kurzes Loslassen nicht sofort wieder auffüllen.
- **S + F / B + X** wirft den nächsten erreichbaren Gegner vor der Figur, auch durch einen aktiven Block. Reichweite 65 horizontal, 54 vertikal. Teammitglieder und Figuren mit Trefferschutz sind keine gültigen Ziele. Der Wurf hat 34 Schritte Abklingzeit. Ohne erreichbares Ziel bleibt die Eingabe ein Block. Ein eigenständiges bisheriges Manöver wurde dadurch nicht verdrängt.
- **G / Y** kostet 50 Energie. Ohne genügend Energie wird bei sofortiger Freigabe wie bisher ein Schlag ausgelöst. Bei zu wenig Energie wird kein Spezial vorgemerkt. Ein aufgeladener Ralf im Entwicklerkrieg behält seine eigenen Regeln.
- Die Leiste unter jedem Namen zeigt Energie. Auf der Bühne kennzeichnen helle Klammern den Trefferschutz und sieben Segmente den Schild. Unter der Bühne stehen die Belastungsreserve, ein Plus für Erholung, ein Ausrufezeichen bei höchstens sieben Einheiten, die Bruchsperre oder die Aufforderung zum Loslassen. Mit eingeschalteten Hinweisen zeigen kleine Striche Sprünge und ein Punkt die Angriffsbereitschaft an. Im Großkampf gibt es keinen eigenen Rettungsspezial- oder Ripostenstatus.

## Technische Entscheidungen

Das Limit von 42 entspricht dem bisherigen Dauerfenster. Sieben zusätzliche Einheiten entsprechen einem Sechstel des Vorrats. Die Sperre beginnt im ersten ungeschützten Schritt, nach dem noch 29 gesperrte Schritte verbleiben. Der Lastwert und die aktive Schildanzeige sind getrennt. Die Achtplatz-Simulation verarbeitet die Eingaben aller Plätze vor der Kontaktauflösung. Treffer, Wiedererscheinen und Wechsel zu oder von KI löschen offene Absichten.

Die lokale Pufferlänge ist beim Start festgelegt. Online rechnet die Autorität mit fünf aktiven Schritten. Nach Verarbeitung des Eingabeschritts bleibt eine Absicht höchstens bis einschließlich n + N gültig. Aktive Schritte ohne Eingabefreigabe in der Zeitlupe altern den Puffer nicht. Der übersprungene Eingabeschritt wird mit seinen Modifikatoren aufbewahrt. Neue Flanken gehen vor. Ein gebundener Wurf darf nur dasselbe Ziel und dieselbe Blickrichtung verwenden. Block, Bewegung und gehaltene schwere Angriffe sind keine zusätzlichen Pufferaktionen.

Die zwölf Rückrechnungsstände enthalten die gesamte Partie inklusive Puffer, verzögerter Eingabe und Bruchzuständen. Der kanonische Export verwendet explizite Felder ohne Padding. Neue Netzpartner handeln die Erweiterung über die Q0-Bestätigung aus. Die Bildübertragung sendet keine vorgemerkten Tasten oder beabsichtigten Ziele. Der 35 Byte lange Zusatz enthält Kennung, Anzeigeformat, Pufferlänge und vier öffentliche Felder je Platz. Alte Gegenstellen und Zuschauer erhalten die Basisansicht. Die Anzeige macht bei fehlender Erweiterung keine Zusage über neue Spielregeln. Altstände lesen aktive Schilde als Last und beginnen ohne Pufferinhalt. Ein Hostwechsel verwirft lokale Absichten. Neue Gäste können mit q und Byte 8 offene Eingaben auf dem Host oder Server löschen.

## Nachweise

Die historischen Eingangsdaten unter Auftrag blieben unverändert. Die folgenden Befehle setzen den KR-Compiler im Suchpfad voraus. Die Ausgabe und temporären Dateien liegen auf H:.

~~~powershell
$env:TEMP = $env:TMP = 'H:/EPC160/gross'
g++.exe -std=c++20 -Wall -Wextra -Werror -I. Auftrag/Pruefstand/Fokus.cpp -o H:/EPC160/gross/post.exe
& H:/EPC160/gross/post.exe
g++.exe -std=c++20 -Wall -Wextra -Werror -I. Labor/grosskampf.cpp -o H:/EPC160/gross/check.exe
& H:/EPC160/gross/check.exe
python -B Online/Serverbau.py --ausgabe H:/EPC160/gross
python -B Online/Servertest.py --kern H:/EPC160/gross/EPostServer.dll --openssl C:/msys64/mingw64/bin/openssl.exe
~~~

| Bereich | Ziel und Beobachtung |
| --- | --- |
| Fokus vor und nach Änderung | Vorher 420 von 430 und an Schritt 42 bis 44 die Werte 42, 0, 1. Danach wie gefordert 42 von 430 und 42, 0, 0. Standardkampf unverändert Bruch 90, Betäubung 32, Erschöpfung 47. |
| Acht lokale Plätze | Alle acht jeweils 42 von 430. Bei 41 gehaltenen Schritten und einem losgelassenen wiederholt 225 von 430. Sperre von 30, Freigabe während der Sperre, Bewegung, mehrfacher Kontakt und Treffer auf der Grenze geprüft. |
| Labor/grosskampf.cpp | 3.711 erfolgreiche Einzelprüfungen einschließlich aller acht Regeln, Bot-Abschluss, Teamfilter, gleichzeitiger Würfe, Sprung bei Landung, Puffergrenzen 0, 1, 5 und 8, Abbruch, Zeitlupe, Energie, Zustandsrücklesen und Vergleich der korrigierten mit der rechtzeitigen Eingabefolge. |
| Online/Servertest.py | Windows-Server mit 100 Modi und 100 Arenen, 1.163 Netzbildern, acht Großkampfregeln und Rückrechnung erfolgreich. TLS-Test auf Loopback mit acht Spielern und 24 Zuschauern einschließlich Mischbetrieb mit und ohne ausgehandelte Erweiterung. Keine unabhängigen physischen PCs oder Hardware-Controller in diesem Test. |
| Darstellung | Der integrierte Test in test.hpp erzeugt Grosskampf-Schild.png und Grosskampf-Bruch.png und vergleicht den kanonischen Zustand vor und nach der Darstellung. |

Geänderte Spielpfade umfassen gross.hpp, achtkampf.hpp, meisterschule.hpp, netzliga.hpp, netzrunde.hpp, netz.hpp, spiel.hpp, Online/Serverkern.cpp und Online/Server.py. Die getrennten Prüfungen stehen in Labor/grosskampf.cpp, Online/Servertest.py und test.hpp.
