# Kampfhandbuch für E-POST CHAOS 1.1.0

## In die erste Runde

Wähle eine von 33 Rollen. Mit **Spezial** allein führst du den Berufstrick der jeweiligen Figur aus. Ist der Balken voll, startet das Finale. Fliegst du über die Bühnenkante, hat deine einmalige Rettung mit **Spezial** Vorrang. Nach einer Landung kannst du dich wieder retten.

Alle Kombinationen verwenden die Aktionen aus deiner eigenen Tasten- oder Gamepadbelegung. **Richtung** bedeutet links oder rechts. Drücke die genannten Aktionen zusammen. Halte zum Laden beide Angriffstasten und zum Greifen die Schlagtaste weiter gedrückt. Im **Figureneditor** führt **Tab** durch Ralfs Befehle, Forschung, Kampftechniken und KI-Training. **Esc** kehrt zum Editor zurück.

| Technik | Eingabe | Einsatz |
| --- | --- | --- |
| Seitlicher Spezialangriff | Richtung + Spezial | Stoß nach vorn. Halte an der Bühnenkante Abstand. |
| Spezial nach oben | Sprung + Spezial | Schneide einem springenden Gegner den Weg ab. Ralf braucht zusätzlich eine Richtung. |
| Spezial nach unten | Block + Spezial | Stürze dich zu Boden und löse eine Druckwelle aus. Ralf verwendet Sprung + Schlag + Richtung + Spezial. |
| Spezial aufladen | Spezial + Ladeschlag halten | Beim Loslassen steigen Reichweite und Wucht mit der Ladezeit. Nach 50 Simulationsschritten löst der Angriff automatisch aus. Ralf braucht beim Start zusätzlich eine Richtung. |
| Luftangriff | In der Luft Schlag + Richtung, Sprung oder Block | Richtung schlägt vorwärts, Sprung nach oben und Block nach unten. Der Abwärtsschlag drückt ein Ziel in der Luft nach unten. |
| Sofortwurf | Am Boden Block + Schlag | Überwinde die Deckung eines nahen Gegners. |
| Greifen | Am Boden Block + Schlag + Richtung | Halte Schlag bis zu einer Viertelsekunde. Lass mit der gewünschten Wurfrichtung los. Mit Sprung wirfst du nach oben. |
| Perfekter Block | Unmittelbar vor dem Einschlag Block | Bei frischer Deckung zählen die ersten drei Simulationsschritte. Löse den Block und drücke sofort Schlag für den Konter. |
| Perfektes Ausweichen | Unmittelbar vor dem Einschlag Block + Richtung | Trifft der Angriff in den ersten drei Schritten deiner Rolle ein, kannst du direkt nach der Rolle mit Schlag kontern. |
| Wandsprung | Sprung + Richtung von der Plattformkante weg | Nutze die Seite der Plattform knapp unter der Oberkante. Das klappt auch bei verbrauchten Luftsprüngen. |
| Team-Finale | Beide Teammitglieder drücken gleichzeitig Spezial | Steht nahe beieinander auf ähnlicher Höhe. Beide brauchen eine volle Leiste und freie Aktionen. Die Stempelkarte löst ein Einzelfinale aus. |

Bei normalem Spieltempo entsprechen 60 Simulationsschritte einer Sekunde. Eine Serie wächst mit jedem erfolgreichen Treffer, auch wenn du mehrere Gegner triffst. Nach 75 Schritten ohne Folgetreffer beginnt die nächste Serie bei eins.

| Treffer | Ausruf |
| ---: | --- |
| 3 | Gute Arbeit! |
| 5 | Leistungsträger! |
| 8 | Mitarbeiter des Monats! |
| 12 | Tarifverletzung! |
| 15 | Betriebsrat informiert! |
| 20 | Fristlose Kündigung! |
| 30 | Personalabteilung eskaliert! |

## Zwölf neue Rollen

| Rolle und Abteilung | Spezialangriff | Finale |
| --- | --- | --- |
| Monika · Sekretariat | **Terminkollision** schickt zwei Kalender aufeinander zu. | Kalender des Grauens |
| Uwe · Pförtner | **Schrankenhieb** schleudert Gegner mit einer aufklappenden Schranke nach oben. | Zutritt endgültig verweigert |
| Heinz · Elektriker | **Kurzschluss** bremst Gegner in der Nähe und sperrt kurz ihre Spezialangriffe. | Stromausfall |
| Sabine · Qualitätskontrolle | **Reklamation** kehrt auf halber Strecke zurück. | Komplettretoure |
| Günther · Brandschutz | **Pulverkanone** deckt drei Höhen mit einer Salve ab. | Evakuierung |
| Olaf · Fuhrpark | **Reifenwurf** schickt einen Reifen auf einer flachen Flugbahn los. | Massenkarambolage |
| Mandy · Empfang | **Besucheransturm** schickt zwei unterschiedlich schnelle Besucher ins Rennen. | Tag der offenen Tür |
| Wolfgang · Arbeitsschutz | **Sicherheitskegel** fliegt im Bogen über die Bühne. | Gefährdungsbeurteilung |
| Renate · Personalplanung | **Schichttausch** wechselt nach einem ungedeckten Treffer die Plätze mit dem Ziel. Bei konkurrierenden Wechseln bleibt jeder auf seiner Seite. | Zwangswochenende |
| Jens · Netzwerkadministrator | **Paketverlust** springt auf dem Weg zweimal vor und stört die Spezialangriffe des Ziels. | Netzwerkzusammenbruch |
| Herbert · Rentner auf Aushilfe | **Früher war alles besser** hat eine lange Ausholbewegung. Der Schlag betäubt und schleudert nach oben. | Die gute alte Zeit |
| Chat-Bert · Firmen-KI | **Halluzination** erzeugt zwei schwankende Chatfenster. Der fahrende Bildschirm verteilt außerdem fragwürdige Betriebsanweisungen. | Digitale Transformation |

## Ralfs Entwicklungsumgebung

Die Befehlsnamen stammen aus dem Büroalltag. Für **Alt + F4** wirfst du mit den vier Spielaktionen in der Tabelle ein Fenster. Die gleichnamige Windows-Tastenkombination schließt das Spiel.

| Zusammen mit Spezial drücken | Werkzeug | Wirkung |
| --- | --- | --- |
| Keine weitere Aktion | Doppelklick | Beide PC-Mäuse fliegen aus und können auf dem Rückweg erneut treffen. |
| Block + Richtung | Drag & Drop | Zieht ein Ziel vor dir heran. |
| Block | Rechtsklick | Kontert einen in der Deckung abgefangenen Angriff. |
| Sprung | Strg + Z | Kehrt zu deiner Position vor drei Sekunden zurück. |
| Schlag + Richtung | Task-Manager | Bremst und sperrt den Spezialangriff des Gegners kurz. |
| Ladeschlag | Bluescreen | Wirft Gegner nach einer Vorwarnung nach oben. |
| Schlag | Compilerfehler | Feuert drei Codefragmente als Fächer. |
| Block + Schlag | Copy & Paste | Kopiert den Berufstrick der Figur, deren Spezialangriff dich zuletzt erreicht hat. Ohne Vorlage zählt der nächste Gegner. |
| Block + Schlag + Richtung | Alt + F4 | Schleudert ein Fenster vorwärts. |
| Sprung + Block | Git Reset | Holt Position und Blickrichtung von vor drei Sekunden zurück. |
| Sprung + Block + Richtung | Firewall | Stellt für gut zwei Sekunden eine Wand auf, die gegnerische Geschosse abfängt. |
| Sprung + Ladeschlag | Stack Overflow | Lässt drei Fenster vor dir herunterregnen. |
| Sprung + Ladeschlag + Richtung | Memory Leak | Wirft eine Datenblase, die unterwegs wächst und stärker wird. |
| Schlag + Ladeschlag | Debugger | Verlangsamt gegnerische Geschosse in deiner Nähe auf 35 % ihres Tempos. |
| Schlag + Ladeschlag + Richtung | Merge Conflict | Zwei Mauszeiger ziehen getroffene Gegner zu dir. |
| Sprung + Schlag | KR Compiler | Verwandelt das Extra in der Nähe in ein Geschoss. Ohne erreichbares Extra bleibt der Compiler aus. |

Strg + Z und Git Reset brauchen nach Spielstart und Wiedereinstieg drei Sekunden Verlauf. Leben, Stress und Spezialleiste bleiben beim Zurückspringen erhalten.

### Forschungsformen

**Sprung + Block + Schlag** wechselt ohne Spezial zur nächsten Form. Sie bleibt bis zu 15 Sekunden aktiv. Der Balken unter Ralf zeigt die Restzeit. Jede neue Aktivierung beginnt die Dauer von vorn.

1. **TATARUS** lässt zwei rote Mäuse kreisen. Die fliegenden Mäuse treffen in einem größeren Bereich.
2. **AURELIS** fängt einen Angriff automatisch ab. Der blaue Schild lädt gut zwei Sekunden nach. Griffe gehen hindurch.
3. **KR Mycelia Memory** legt am Boden in regelmäßigen Abständen grüne Knotenfallen.
4. **Sub-Quanten-Gravitation** erhöht die Schwerkraft für nahe Gegner auf das 1,7-Fache.
5. **KR Compiler Master** ergänzt Ralfs mechanische Mausarme um goldene Codefragmente bei Standardschlägen.

Im Normalfall löst ein voller Balken **TATARUS** aus. In der goldenen Form öffnet sich beim Einzelfinale stattdessen die **KR-IDE**. Wenn Ralf den Feierabend kompiliert, folgen auf die Warnung eine Druckwelle und ein Schauer aus Bits und Mäusen.

## Garderobe und Figureneditor

Unter **Extras → Figureneditor** wählst du einen Kampfstil und gestaltest dessen Aussehen für dein lokales Profil. Die 33 Originale haben je zwölf zusätzliche Kostüme. Zusammen sind das **396 Kostümvarianten und 33 Originale**. Eine andere Statur, Frisur oder Waffe verändert die Kampfwerte und die Trefferzone nicht. Die 21 gespeicherten Varianten aus Version 1.0 kannst du weiterverwenden. Die zwölf neuen Rollen beginnen im Originalzustand.

| Freischaltung im aktuellen Profil | Kostüm |
| --- | --- |
| Sofort | Nachtschicht und Homeoffice |
| 1 abgeschlossene Runde | Freitag 15:59 |
| 3 Runden | Winterdienst |
| 5 Runden | TATARUS |
| 10 Runden | Postheld |
| 15 Runden | KR Master |
| 3 K. o. | Wikinger |
| 8 K. o. | Neon |
| 20 K. o. | Gold |
| 30 K. o. | AURELIS |
| Geheimcode im Hauptmenü | Hacker |

<details>
<summary>Geheimcode anzeigen</summary>

Tippe im Hauptmenü **1337** über die obere Ziffernreihe ein. Danach lässt sich das Hacker-Kostüm im Figureneditor anlegen.

</details>

Die Vorschau zeigt gesperrte Kostüme samt Fortschritt. **Enter** auf einem Textfeld beginnt oder beendet die Eingabe. In anderen Feldern übernimmt **Enter** deine Änderungen und wählt die aktuelle Rolle für den markierten Platz. **Entf** setzt die Vorschau der aktuellen Rolle zurück. **Esc** verlässt den Editor ohne Speichern. Weitere Einzelheiten zu Stimme, Emote und Jubel findest du im [Handbuch zur ersten Editorversion](Figuren100.md#eigene-kolleginnen-und-kollegen).

## Computergegner

Die zehn Spielstärken reichen von Praktikant bis Haus-KI. Auf höheren Stufen fallen die Vorlieben der einzelnen Rollen besonders auf. Klaus nimmt Umwege für Kaffee in Kauf. Torsten deckt sich bei Gefahr, während Rita mit dem Wischsalto angreift. Ralf sucht die Gelegenheit für einen Konter. Stefan berücksichtigt bei der Zielwahl Leben, K. o. und Stress. Alex probiert überraschende Sprünge aus. Herbert wartet gern, bis der Gegner die Lücke schließt.

### Lokales Lernen

Öffne **Extras → Figureneditor → F2**. Wähle **Lokales Lernen** und bestätige mit **Enter**. Das Lernen ist zunächst ausgeschaltet. Ab der nächsten vollständigen lokalen Partie merkt sich das Spiel, welche Techniken die Menschen am Rechner bevorzugen. Die Stufen **Teamleitung**, **Vorstand** und **Haus-KI** verwenden diese Erfahrungswerte in späteren lokalen Kämpfen.

Wer oft blockt, muss häufiger mit Würfen rechnen. Gegen viele Sprünge versucht die KI, den Gegner in der Luft abzufangen. Sie kann eine bevorzugte Laufrichtung abpassen, Ladeschläge und Spezialangriffe blocken, nach Rettungen den Rückweg decken und um beliebte Extras kämpfen. Die Anpassungen folgen Regeln und Häufigkeiten. Sie können danebenliegen.

Die Datei `KI-Training.txt` im aktiven Profil speichert die Einstellung, zusammengefasste Zähler und die Ligatabelle. Die Zähler umfassen abgeschlossene Spiele, Angriffstypen, Bewegung nach links und rechts, Sprünge, Blockversuche, Rettungen, aktive Spielzeit in Simulationsschritten und die zehn Arten von Extras. Spielverläufe, Tastendrücke, Gerätekennungen und Audioaufnahmen sind darin nicht enthalten. Ab 128 gewerteten Spielen werden ältere Zähler regelmäßig um ein Achtel verringert. So wirken sich geänderte Gewohnheiten aus.

Online-Spiele, abgebrochene Partien, der Lehrgang, Einarbeitung, Chaos-Sandbox und reine Computerpartien liefern keine neuen Lerndaten. Beim Ausschalten bleiben die Zähler erhalten. Mit **Lerndaten löschen** und einer zweiten Bestätigung setzt du sie dauerhaft zurück. Die Liga bleibt dabei erhalten.

### KI-Trainingsliga

Auf derselben Seite kannst du **Ein KI-Duell ansehen** oder **16 Duelle in Folge** starten. Wähle mit **↑ ↓**, bestätige mit **Enter** und blättere mit **← →** durch die Tabelle. **Esc** bricht die laufende Partie ab. Zuvor abgeschlossene Duelle bleiben gewertet. Deine Platzbelegung und Spielregeln werden wiederhergestellt.

Eine Saison dauert 33 Spieltage mit je 16 Duellen und einer spielfreien Rolle. Jede der 33 Figuren trifft einmal auf jede andere. Das ergibt 528 Begegnungen. Es gelten ein Leben, Haus-KI und sechs wechselnde klassische Arenen ohne Gegenstände oder Zufallsereignisse. Die Liga verwendet keine persönlichen Lerndaten und schreibt keine Spielererfolge gut.

Ein Sieg bringt drei Punkte, ein Unentschieden einen. Bei Punktgleichheit zählen die Differenz aus K. o. und eigenen Stürzen, danach die Siege und zuletzt die Reihenfolge der Rollen. **Neue Saison beginnen** leert nach erneuter Bestätigung nur die Ligatabelle.

## Reproduzierbare Prüfung unter Windows

Nach einem aktuellen KR-Build im Projektverzeichnis mit PowerShell 7 aufrufen.

```powershell
./Labor/Figuren110.ps1 -Balance -Seed 1627000
```

Der erste Ausgabepfad zeigt auf einen eigenen Testordner. Die ausführbaren Prüfprogramme verwenden den KR-Übersetzungskopf, die Spiel-Header und temporäre Profile. Ohne `-Balance` entfallen die beiden langen Duellserien. Die folgenden Prüfungen laufen unabhängig davon.

| Prüfprogramm | Gegenstand |
| --- | --- |
| `figurenprobe` | Spezialangriffe, beide Blickrichtungen, vertauschte Verarbeitungsreihenfolge, Blocken und Verfehlen, alle Rollen und Spielstärken |
| `figuren110` | Befehle, Forschungsformen, Luftangriffe, Würfe, Wandabsprünge, Konter, Ladezeit, Team-Finale, Serien, fünf Eingabekanäle, Lernprofil und Ligaspielplan |
| `schicht` | Personalakten, Meisteraufgaben, Grenzwerte, Fortschritt, Replay und Priorität der Durchsagen |
| `matrix` | Gleichzeitige Treffer und Würfe, 288 Kombinationen aus Platzbelegung, Spiegelung und Reihenfolge, Warnung und Ende aller 33 Finales, Startpositionen |
| `atelierprobe` | Beide Tastaturbelegungen im Gastpaket, Editor, Profilschutz, Übernahme von 21 auf 33 Rollen, 528 Ligaspiele, Vorschauen im SDL-Software-Renderer |

Die Bildprüfung vergleicht Pixeldaten der gerenderten Figuren. Sie misst weder die Bildrate am Monitor noch die Qualität einer physischen Audioausgabe. Die Eingabetests verwenden den Spielcode für die Tastaturbelegung und das Paketformat. Sie simulieren keine Internetverbindung.

Mit `-Balance` treten alle 528 Rollenpaare auf den sechs klassischen Arenen und allen zehn Spielstärken mit getauschten Plätzen an. Es gelten drei Leben, keine Gegenstände und keine Zufallsereignisse. `Duelle.csv` enthält die 63.360 Einzelpartien, `Bilanz.csv` die Ergebnisse pro Rolle. Für jede Figur ergeben sich 3.840 Einsätze.

Eine separate Serie in `Rita.csv` stellt Rita und Torsten direkt gegenüber. Für jeden der Startwerte 820001 bis 820020 laufen sechs Arenen, zehn Stufen und beide Platzfolgen einmal mit Standardregeln und einmal ohne Gegenstände und Ereignisse. Das sind 4.800 Partien. Zusätzlich lässt sich der Vergleich der elf ursprünglichen Figuren mit demselben Matrixprogramm über alle geordneten Paarungen, die Startwerte 1 bis 20 und die sechs klassischen Arenen auf Profi durchführen.

### Lokales Ergebnis vom 19. Dezember 2026

Alle 706 Figurenprüfungen, 721 Technik- und Eingabeprüfungen, 277 Schichtprüfungen und 921 Editorprüfungen bestanden. Die Matrix meldete ebenfalls keine Fehler. Eine zuvor falsch zugeordnete Knotenfalle aus **KR Mycelia Memory** wurde korrigiert. Der zusätzliche Test reproduzierte zuerst das Vererben der Finalstärke und bestätigte danach den korrekten eigenständigen Treffer mit 11 % Stress.

Die Editorprüfung unterschied alle 429 Original- und Kostümdarstellungen anhand ihrer Pixeldaten. Die vollständige KI-Liga endete mit 32 Begegnungen pro Figur. Saisonabbruch, Fortsetzung, Zurücksetzen und die Trennung von Spielerfortschritt und Ligastand wurden geprüft.

| Serie | Partien | Remis | Ergebnis |
| --- | ---: | ---: | --- |
| 33 Rollen, zehn Stufen | 63.360 | 30 | Sieganteile von 42,29 % bis 55,89 %. Ralf 45,05 %, Rita 51,33 %. |
| Rita gegen Torsten, Standard | 2.400 | 6 | Rita 1.226 Siege, Torsten 1.168 |
| Rita gegen Torsten, ohne Extras und Ereignisse | 2.400 | 7 | Rita 1.166 Siege, Torsten 1.227 |
| Elf ursprüngliche Figuren, Profi, Standard | 13.200 | 8 | Sieganteile von 47,79 % bis 54,17 % |
| Elf ursprüngliche Figuren, Profi, ohne Extras und Ereignisse | 13.200 | 13 | Sieganteile von 44,38 % bis 57,33 % |

Alle 94.560 Duelle endeten innerhalb des Simulationslimits. Die Sieganteile schließen Remis in den Nenner ein. Rita gewann im gesonderten Paarvergleich 2.392 von 4.800 Partien, Torsten 2.395. Die Spielstärke macht in dieser Stichprobe einen Unterschied. Über beide Regelsätze hinweg gewann Rita auf Azubi 214 von 480 Partien, auf Profi 217 von 480 und auf Praktikant 300 von 480. Das Gesamtergebnis lässt sich daher nicht auf jede einzelne Stufe und Arena übertragen.

Nach der Korrektur der Knotenfalle wurde die gesamte Reihe mit dem neu gebauten Matrixprogramm und denselben Startwerten wiederholt. Die vier Ergebnisdateien waren bytegleich. Die Wiederholung dient der Reproduzierbarkeitsprüfung und zählt in der Tabelle jeweils nur einmal.
