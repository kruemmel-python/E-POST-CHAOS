# Kampfschule · E-POST CHAOS 1.4.0

## Die neuen Kollegen

Für ein erstes Duell wählst du im modernen Kampfsystem **Vanessa VPN** gegen **Herbert Hubwagen**. Mit **Spezial** wechselt Vanessa am Boden die Seite und schickt einen Impuls zum nächsten Gegner. Lässt du genug Abstand, landet sie direkt vor Herbert. Im Nahkampf landet sie hinter ihm. Herberts Gabelstoß trifft nach vorn. Dreh dich nach Vanessas Tunnelwechsel um, bevor du den Hubwagen in Bewegung setzt.

![Die Belegschaft im Spiel. Die unterste Reihe zeigt die 16 Neuzugänge.](images/figuren140.png)

Unter **Extras → Figureneditor → F3** stellst du die Angriffe ein. **F5** zeigt die Rivalität und alle Partner für gemeinsame Finales. Kehre mit **Esc** zurück und bestätige mit **Übernehmen**. Die [Kampftechniken und Compilerbefehle der Version 1.3](Figuren130.md) bleiben verfügbar.

| Figur | Grundspezial | Drei Alternativen | Passive Fähigkeit | Hauptfinale / Zweitfinale |
| --- | --- | --- | --- | --- |
| Herbert Hubwagen | Gabelstoß | Paketgurt, Ladeluke, Leerfahrt | Hublast | Paletten-Apokalypse / Hochregalsturz |
| Gisela Gehaltsabrechnung | Abzugsmarke | Urlaubsabrechnung, Bruttoschub, Belegsturm | Rückzahlung | Nettolohnvernichter / Pfändung |
| Kevin Kabelsalat | Kabelpeitsche | Verlängerung, Kabeltrommel, Knotentrick | Zugentlastung | Kabelbruch im Netzwerk / Kurzschluss im Keller |
| Bianca Brandschutz | Löschsalve | Sammelpunkt, Sprinkler, Notrufknopf | Notbeleuchtung | Komplett-Evakuierung / Räumungsprobe |
| Horst Hausordnung | Schlüsselring | Seiteneingang, Hauptschlüssel, Sperrfrist | Schließdienst | Generalschlüssel des Grauens / Schlüsseldienst |
| Sandra Scanner | Barcodeblitz | Papiereinzug, Farbprofil, Scanfehler | Lesekopf | 600-DPI-Vernichtung / Doppelseite |
| Detlef Datenschutz | Deckbalken | Löschfrist, Selbstauskunft, Schwarzliste | Privatsphäre | Vollständige Schwärzung / Auskunftssperre |
| Andrea Abmahnung | Roter Brief | Vermerk, Verhör, Rückschein | Probezeit | Fristlose Kündigung / Dienstgespräch |
| Frank Feierabend | Fluchttür | Feiertag, Sonderfreitag, Fluchtroute | Gleitzeit | Freitag 13 Uhr / Brückentag |
| Udo Überstunden | Spätstempel | Zuschlag, Schichtwechsel, Diensttausch | Resturlaub | Unendliche Nachtschicht / Zeitdilatation |
| Nicole Nachtschicht | Mondsichel | Nachtsicht, Mondschein, Dämmerung | Nachtkaffee | Mondfinsternis / Polarnacht |
| Edgar Excel | Zellensperre | Sverweis, Zeilensprung, Säulendiagramm | Feste Spalte | Pivot-Tabelle des Todes / Kreisbezug |
| Peter Papierstau | Blattauswurf | Tonerfach, Einzug, Schräglage | Papierreserve | 10.000 Blatt A4 / Duplexstau |
| Vanessa VPN | Tunnelwechsel | Fernumleitung, Funkloch, Fernzugang | Roaming | Verbindung getrennt / Doppeltunnel |
| Gina Gewerkschaft | Trillerpfeife | Solidaritätsmarsch, Gegenantrag, Urwahl | Rückhalt | Bundesweiter Streik / Warnstreik |
| Dr. Bug | Ausnahmefehler | Haltepunkt, Bitfehler, Rücksprung | Speicherschutz | Unbehandelte Ausnahme / Endlosrekursion |

![Dr. Bug startet sein Finale „Unbehandelte Ausnahme“ in der Direktion.](images/drbug140.png)

## Ralfs Rücksprung

1. Drücke **Sprung + Block + Schlag**, um die Forschungsform zu wechseln. Die erste Form ist **TATARUS** und gilt 15 Sekunden.
2. Sammle mindestens 35 Compilerpunkte und warte nach dem Einstieg drei Sekunden.
3. Drücke **Spezial + Sprung** ohne Richtung. Ralf springt auf die frühere Position zurück. Im modernen Kampfsystem setzt er in dieser Form auch den inzwischen gestiegenen Stress auf den früheren Wert zurück. Nur diese Korrektur kostet 35 Punkte. Du kannst weder ein verlorenes Leben noch einen früheren höheren Stresswert zurückholen.

Die Form ist eine Fähigkeit im Kampf. Ralfs eigener TATARUS-Organismus funktioniert unabhängig davon. Bei **Merge Conflict** siehst du die beiden Zweige des Angriffs aufeinander zulaufen. **Spezial + Schlag + Ladeschlag + Richtung** löst ihn aus.

![Ralfs Merge Conflict mit den beiden Zweigen main und patch.](images/merge140.png)

## KI, Training und Spielstände

Bei lokalen Kämpfen kann jede reguläre Computerfigur auf die aktuellen Werte für Vorsicht und Initiative ihres eigenen Organismus reagieren. Eine vorsichtige Figur deckt sich eher gegen sichtbare Angriffe. Initiative begünstigt das Heranlaufen und einen Schlag in Reichweite. Während einer Rettung an der Kante hat die Rückkehr Vorrang. Diese Entscheidungen verwenden den letzten verfügbaren Zustand. Die KI wartet dafür nicht auf den nächsten Simulationsschritt.

Die Netzpartien, Ligamessungen und der Prüfstand verwenden für diese Entscheidungen keine lokalen Organismusdaten. Die Kampflogik verändert durch diese Daten weder Trefferstärke noch Lebenspunkte. Auf **Stufe 16 – Ralf hat den Quellcode gelesen** achtet die KI besonders auf wiederholte Angriffe, offene Erholungsphasen und langes Blocken.

Laufende Trainingsligen mit 33, 48 oder 64 Rollen behalten ihren Spielplan. In einer neuen Saison kämpfen alle 80 Rollen in 3.160 Paarungen. Vorhandene Kostüme und Erinnerungen bleiben erhalten. Für die neuen Mitarbeiter beginnen die Trainingszähler bei null.

## Fünf weitere Kostüme für jede Figur

| Kostüm | Freischaltung |
| --- | --- |
| Tiefenstrom | Sofort |
| MYCELIA | 10 K. o. |
| Premiere | 16 Runden |
| Frostlabor | 30 K. o. |
| Schmied | 25 Runden |

## Team-Finales

Im modernen Teamkampf brauchen beide Partner **100 % Finale**. Stellt euch dicht nebeneinander und drückt gleichzeitig **Spezial**. Ein bereiter Computerpartner kann auf deine Eingabe reagieren. Die 100 benannten Kombinationen nutzen zehn Angriffsmuster mit unterschiedlichen Reichweiten und Zeitpunkten. Für weitere Paare gibt es die Doppelschicht. Alle 80 Rollen kommen in mindestens einer benannten Paarung vor.

| Team | Finale | Angriff |
| --- | --- | --- |
| Ralf + Torsten | Systemüberlastung | Zwei schnelle Impulse |
| Rita + Klaus | Koffein-Wisch-Tsunami | Welle mit Geschoss |
| Stefan + Birgit | Unendliche Überstunden | Verzögerter Doppelschlag |
| Ralf + Chat-Bert | Künstliche Inkompetenz | Streuschuss und Nahschlag |
| Ingo + Torsten | Neustart mit Gewalt | Zwei schnelle Impulse |
| Rita + Dieter | Hochdruck-Toner-Reinigung | Fünffachfächer |
| Klaus + Karin | Frühstück der Vernichtung | Geschossregen |
| Ralf + Bug-404 | Unbehandelte Ausnahme | Zangenangriff |
| Günter Grafik + Marcel | Vektortapete | Fünffachfächer |
| Sandra Sicherheit + Dagmar | Datenschutzkuppel | Deckung und Gegenstoß |
| Mehmet Motor + Jürgen | Dienstwagenrakete | Ansturm |
| Claudia Cloud + Jens | Gewitter im Rechenzentrum | Geschossregen |
| Benny Backup + Pascal | Doppelte Ablage | Verzögerter Doppelschlag |
| Olga Ordnung + Sabine | DIN-Schock | Zwei schnelle Impulse |
| Tim Ticket + Nicole | Hotline unter Papier | Geschossregen |
| Franzi Finance + Silke | Haushaltsloch | Zangenangriff |
| Viktor Virtual + Kevin | Kopierarmee | Streuschuss und Nahschlag |
| Lisa Laser + Dieter | Laser-Toner-Fusion | Welle mit Geschoss |
| Ronny Router + Jens | Verlorene Pakete | Zangenangriff |
| Paula Pause + Bernd | Pausenkorridor | Deckung und Gegenstoß |
| Sven Schredder + Dagmar | Aktenstaub | Welle mit Geschoss |
| Erwin Energie + Heinz | Phasenverschiebung | Fünffachfächer |
| Jenny Java + Ralf | Rekursive Pause | Verzögerter Doppelschlag |
| Günni Gewerkschaft + Bernd | Tarifgewitter | Teamruf |
| Kerstin + Lutz | Völlig überfrankiert | Geschossregen |
| Alex + Pascal | Probezeit mal zwei | Streuschuss und Nahschlag |
| Horst + Günther | Wasser gegen Pulver | Welle mit Geschoss |
| Siggi + Uwe | Doppelte Einlasskontrolle | Deckung und Gegenstoß |
| Bodo + Gabi | Verlustvortrag | Zangenangriff |
| Petra + Renate | Personalroulette | Verzögerter Doppelschlag |
| Fred + Olaf | Reifenexpress | Ansturm |
| Monika + Mandy | Besuchertermine | Geschossregen |
| Wolfgang + Anke | Sicherheitsparagraf | Deckung und Gegenstoß |
| Herbert + Holger | Gesundheitskur | Teamruf |
| Norbert + Lutz | Lager räumen | Ansturm |
| Sandra + Yvonne | Gute Laune auf Rezept | Fünffachfächer |
| Manfred + Detlef | Wasserkurzschluss | Zwei schnelle Impulse |
| Walter + Horst | Nacht im Keller | Zangenangriff |
| Frank + Stefan | Jour fixe für immer | Verzögerter Doppelschlag |
| Bug-404 + Chat-Bert | Fehler mit Überzeugung | Streuschuss und Nahschlag |
| Sandra Sicherheit + Ronny Router | Router hinter Glas | Deckung und Gegenstoß |
| Mehmet Motor + Erwin Energie | Elektroantrieb | Ansturm |
| Claudia Cloud + Viktor Virtual | Wolkenkopien | Streuschuss und Nahschlag |
| Benny Backup + Sven Schredder | Archiv zum Mitnehmen | Verzögerter Doppelschlag |
| Olga Ordnung + Franzi Finance | Rundungsfehler | Zangenangriff |
| Tim Ticket + Paula Pause | Ticket auf Eis | Teamruf |
| Lisa Laser + Günter Grafik | Vollfarbstrahl | Fünffachfächer |
| Jenny Java + Klaus | Java extra stark | Geschossregen |
| Günni Gewerkschaft + Paula Pause | Gesetzliche Ruhezeit | Teamruf |
| Rita + Detlef | Flur unter Wasser | Welle mit Geschoss |
| Herbert Hubwagen + Lutz | Doppelfracht | Ansturm |
| Gisela Gehaltsabrechnung + Bodo | Pfennigregen | Geschossregen |
| Kevin Kabelsalat + Jens | Routerverknotung | Zangenangriff |
| Bianca Brandschutz + Günther | Doppelalarm | Fünffachfächer |
| Horst Hausordnung + Uwe | Schlüsselnotdienst | Verzögerter Doppelschlag |
| Sandra Scanner + Norbert | Barcode-Marathon | Welle mit Geschoss |
| Detlef Datenschutz + Birgit | Blindkopie | Deckung und Gegenstoß |
| Andrea Abmahnung + Petra | Fristablauf | Streuschuss und Nahschlag |
| Frank Feierabend + Stefan | Einigkeit am Freitag | Zwei schnelle Impulse |
| Udo Überstunden + Frank Feierabend | Zeitausgleich | Teamruf |
| Nicole Nachtschicht + Walter | Schattensprung | Zangenangriff |
| Edgar Excel + Silke | Spaltengewitter | Geschossregen |
| Peter Papierstau + Dieter | Tonerverlust | Streuschuss und Nahschlag |
| Vanessa VPN + Ronny Router | Fernwartung | Fünffachfächer |
| Gina Gewerkschaft + Günni Gewerkschaft | Streikchor | Teamruf |
| Dr. Bug + Ralf | Widersprüchliche Ausnahme | Verzögerter Doppelschlag |
| Herbert Hubwagen + Mehmet Motor | Motorisierte Europalette | Ansturm |
| Gisela Gehaltsabrechnung + Franzi Finance | Etatschutz | Deckung und Gegenstoß |
| Kevin Kabelsalat + Ingo | Abgestöpselt | Zwei schnelle Impulse |
| Bianca Brandschutz + Horst | Löschleitung | Welle mit Geschoss |
| Horst Hausordnung + Anke | Hausrecht vor Gericht | Deckung und Gegenstoß |
| Sandra Scanner + Lisa Laser | Laserraster | Fünffachfächer |
| Detlef Datenschutz + Dagmar | Geheimakte | Zangenangriff |
| Andrea Abmahnung + Renate | Doppelte Abwesenheit | Verzögerter Doppelschlag |
| Frank Feierabend + Paula Pause | Verdiente Pause | Teamruf |
| Udo Überstunden + Frank | Überstundensatz | Geschossregen |
| Nicole Nachtschicht + Claudia Cloud | Sternenbruch | Streuschuss und Nahschlag |
| Edgar Excel + Gabi | Buchungsfeuer | Fünffachfächer |
| Peter Papierstau + Sven Schredder | Rundablage voll | Geschossregen |
| Vanessa VPN + Viktor Virtual | Homeoffice-Zwilling | Zangenangriff |
| Gina Gewerkschaft + Bernd | Pausenabstimmung | Zwei schnelle Impulse |
| Dr. Bug + Bug-404 | Unendliche Rekursion | Verzögerter Doppelschlag |
| Herbert Hubwagen + Horst Hausordnung | Gabelschlüssel | Ansturm |
| Gisela Gehaltsabrechnung + Andrea Abmahnung | Gehaltssperre | Zangenangriff |
| Kevin Kabelsalat + Vanessa VPN | Drahtloses Kabel | Fünffachfächer |
| Bianca Brandschutz + Nicole Nachtschicht | Blaulicht | Welle mit Geschoss |
| Horst Hausordnung + Detlef Datenschutz | Zutritt verweigert | Deckung und Gegenstoß |
| Sandra Scanner + Peter Papierstau | Duplexscanner | Streuschuss und Nahschlag |
| Detlef Datenschutz + Dr. Bug | Schwärzung fehlgeschlagen | Verzögerter Doppelschlag |
| Andrea Abmahnung + Udo Überstunden | Gekündigte Nachtschicht | Geschossregen |
| Frank Feierabend + Nicole Nachtschicht | Sternstunden | Teamruf |
| Udo Überstunden + Edgar Excel | Stundenbilanz | Zwei schnelle Impulse |
| Nicole Nachtschicht + Dr. Bug | Nachtfalter | Welle mit Geschoss |
| Edgar Excel + Gisela Gehaltsabrechnung | Brutto gleich netto | Verzögerter Doppelschlag |
| Peter Papierstau + Bianca Brandschutz | Löschpapier | Deckung und Gegenstoß |
| Vanessa VPN + Frank Feierabend | Fernpendler | Ansturm |
| Gina Gewerkschaft + Udo Überstunden | Schluss mit Mehrarbeit | Fünffachfächer |
| Dr. Bug + Kevin Kabelsalat | Schleifenfehler | Zangenangriff |
| Ralf + Kevin Kabelsalat | Compilerwarnungen | Streuschuss und Nahschlag |
| Chat-Bert + Dr. Bug | Berechneter Irrtum | Zwei schnelle Impulse |

## Prüfung auf Windows x64

Die folgenden Zahlen beziehen sich auf die Kampfschule mit dem KR-Werkzeugsatz 4.3.2 und den Laborprogrammen unter Windows. Der Vierstundentest war ausgenommen.

| Programm | Prüfungen | Ergebnis |
| --- | ---: | --- |
| figurenprobe | 2.408 | 0 Fehler, einschließlich 80 Duellen pro KI-Stufe |
| figuren110 | 3.408 | 0 Fehler, einschließlich Kopieren und Ligaplan |
| figuren120 | 4.141 | 0 Fehler, einschließlich aller drei alternativen Angriffe und des Zweitfinales pro Figur |
| figuren130 | 4.331 | 0 Fehler, einschließlich aller 100 Team-Finales in beiden Blickrichtungen, mit und ohne Deckung und mit getauschten Plätzen |
| figuren140 | 701 | 0 Fehler bei Hauptfinales der neuen Figuren, Namen, Tunnelwechsel, Ralfs Rücksprung, KI-Reaktionen und Übernahme der 64er-Liga |
| atelierprobe | 3.541 | 0 Fehler, darunter 3.160 tatsächlich gespielte Ligaduelle als Saisonprüfung und 2.400 unterschiedliche Darstellungen |

Der KI-Test in **figuren140** prüft gezielt die Reaktion auf vorgegebene Werte für Vorsicht und Initiative. Er prüft die Schnittstelle zur KI. Der separate Organismentest führt den TATARUS-Kern aus.

### Vergleich der 80 Rollen

In der Pilotserie treffen alle 3.160 Paare auf allen 16 KI-Stufen in beiden Sitzordnungen aufeinander. Pro Paar und Stufe wird eine Arena aus den ersten sechs verwendet. Die beiden Sitzordnungen teilen sich den gleichen Startwert. Items und Chaos sind deaktiviert. Jede Rolle absolviert 2.528 Duelle. Die Matrix prüft die Zuordnung aller Aufträge, die Startbedingungen und den regulären Abschluss.

Im ersten Durchlauf fielen besonders Vanessa mit 32,12 % und Herbert mit 68,55 % Siegen auf. Vanessa richtete den Tunnelimpuls auch dann nach hinten, wenn der Gegner noch vor ihr stand. Sie ermittelt beim Austritt jetzt die Seite des nächsten Gegners. Herberts Gabel trifft nach einer kurzen Ausholbewegung ausschließlich nach vorn. Auch Sandras, Nicoles und Ginas Werte wurden nach dem ersten Durchlauf angepasst.

Der erneute Durchlauf über **101.120 Duelle** endete mit 52 Remis und ohne Zeitüberschreitung. Die Siegquoten je Rolle lagen über alle Stufen zwischen 43,87 % und 57,99 %. Vanessa erreichte 46,12 %, Herbert 57,99 %. Die Einzelstufen streuen stärker, von 30,38 % bis 68,99 %. Die Werte beschreiben diese Stichprobe mit denselben Startwerten wie beim ersten Durchlauf.

### Rita gegen Torsten

Die beiden zusätzlichen Reihen verwenden eigene Startwerte, alle 16 Stufen, sechs Arenen, beide Sitzordnungen und jeweils die Standardregeln sowie Kämpfe ohne Extras. Der zweiseitige gepaarte Test verwendet die Differenz der Siege je Startwert. Für die 16 Einzelstufen wird pro Reihe die Holm-Korrektur angewendet.

| Startwerte | Duelle | Rita | Torsten | Remis | p gesamt |
| --- | ---: | ---: | ---: | ---: | ---: |
| 14.820.001 bis 14.820.020 | 7.680 | 3.963 | 3.687 | 30 | 0,0470 |
| 14.930.001 bis 14.930.060 | 23.040 | 11.488 | 11.443 | 109 | 0,8767 |

In der ersten Reihe hat Rita insgesamt einen kleinen Vorteil. Die unabhängige zweite Reihe bestätigt diesen Gesamtunterschied nicht. Auf der Stufe **Praktikant** bleibt in der zweiten Reihe ein Vorteil für Rita mit 861 zu 579 Siegen und einem korrigierten p-Wert unter 0,000001. Auf den übrigen Stufen ist bei einem Signifikanzniveau von 5 % kein Unterschied nachweisbar.

### Wiederholung

Im Projektordner unter PowerShell mit dem Pfad zur KR-Installation in **$KR** und einem eigenen Ausgabeverzeichnis in **$Ordner** ausführen. Für die Auswertung wird Python ab 3.10 benötigt.

~~~powershell
foreach ($Job in 'figurenprobe','figuren110','figuren120','figuren130','figuren140','atelierprobe','matrix') {
    $Ziel = Join-Path $Ordner $Job
    & ./Labor/Kern.ps1 -Root $PWD.Path -KR $KR -Out $Ziel -Job $Job
    Push-Location $Ziel
    try {
        & "./$Job.exe"
        if ($LASTEXITCODE) { throw "$Job fehlgeschlagen" }
    } finally { Pop-Location }
}
python Labor/figuren140.py "$Ordner/matrix" --pilot --workers 3
python Labor/figuren140.py "$Ordner/matrix" --bestaetigen --workers 2
~~~

Mit **--auswerten** zusätzlich zu **--pilot** oder **--bestaetigen** werden die gespeicherten Aufträge und Ergebnisse erneut eingelesen. Die Nachprüfung vor Ort nutzte für die Matrix die Optimierungsstufe O3, für die Figurenprüfungen O1 und für die letzte Prüfung des Ateliers O0. Das Standardskript baut alle Programme mit O3. Die Zahlen sind Funktionsprüfungen und keine Laufzeitmessungen.
