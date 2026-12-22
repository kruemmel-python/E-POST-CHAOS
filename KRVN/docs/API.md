# KRVN 2.0 · Einbindung in ein zweites Projekt

Kopiere api/krvn.h und api/krvn.hpp in den Include-Pfad deines KR-Projekts. Verwende #include "krvn.hpp" aus dem C++20-Teil einer main.kr. Unter Linux vor dem Include KRVN_DYNAMIC definieren oder libkrvn.so verlinken. Lege KRVN.dll beziehungsweise libkrvn.so neben das Programm. Unter examples/main.kr.in steht ein vollständiger Aufrufer. Weder der Client noch der Broker importieren SDL oder Spielcode.

## Lebenszyklus

Ein Besitzer pro Context, keine Kopien. Vor dem Start ca, limit und mode festlegen. create erhält die Brokeradresse mit TCP-Port, Anwendungskennung, Identität des Hosts, Relay-Richtlinie und ein optionales Passwort. Bei READY ist invite verfügbar. Beim Gast zuerst parse aufrufen und die Anwendungskennung, den Fingerabdruck sowie den Broker prüfen. Erst nach Bestätigung join aufrufen. Erfolgreicher Aufruf bedeutet angenommenen Auftrag. Erst CONNECTED gibt den Peer für I/O frei. Der Wrapper akzeptiert den Peer beim Abruf dieses Ereignisses. Verifiziere die Gegenstelle mit einem inneren authentifizierten Protokoll vor der Übermittlung privater Inhalte.

poll liefert NONE, READY, CONNECTED, CLOSED, ERROR_EVENT, LISTED oder STOPPED. stats liefert Pfad und die anfängliche Zeitmessung des Transports in Millisekunden. Das ist keine kontinuierliche Latenzmessung. Nach einem Verbindungsfehler den Stream verwerfen. Vor einer neuen Sitzung stop aufrufen. stop und leave sind wiederholbar. Ein neuer Versuch benötigt einen gültigen Zugangsnachweis. DNS, TLS und Socketzugriffe laufen in Go-Workern. Der Destruktor verwirft den Handle. Worker beenden sich nach Abbruch asynchron.

## C-ABI

krvn_v1 akzeptiert einen Zeiger auf krvn_request gemäß api/krvn.h. Der native Aufruf verwendet uint64_t für den monoton vergebenen Handle, vier uint32_t für Operation, Peer, Länge und Kapazität sowie den Zeiger auf den Aufruferpuffer. NEW schreibt den Handle. FREE entzieht ihn. Maximal 32 Kontexte pro Bibliothek, bis zu 31 Gegenstellen je Raum. Keine Zeiger bleiben nach dem Aufruf beim Client. Die API benötigt gültigen, während des Aufrufs exklusiv zugänglichen Speicher.

CREATE erwartet acht nullterminierte UTF-8-Felder in der Reihenfolge Broker, App, Pin, Relay-Bit, Passwort, CA-Datei, Modus, Teilnehmerlimit. JOIN erwartet Einladung, Relay-Bit, Passwort, CA-Datei und Modus. Relay-Bit ist 0 oder 1 als Zeichen. PARSE nimmt ein Feld entgegen und antwortet mit Broker, Pin, App, Alias und Relay-Bit. INVITE gibt eine nullterminierte Einladung zurück. POLL und STATS verwenden Typ, Peer-ID, Pfad, Fehlerkategorie und Millisekunden. Zahlen sind Dezimaltext. Steuerpuffer höchstens 8192 Byte. Ausgaben überschreiben die Eingabe. ACCEPT oder OPEN aktiviert den einen bidirektionalen Stream des Peers. CLOSE oder DISCONNECT bricht diesen ab. Peer-IDs dürfen nur innerhalb ihrer Sitzung verwendet werden.

READ und WRITE arbeiten mit beliebigen Bytes und erlauben Teilzugriffe. Rückgabe positiv für die Anzahl übertragener oder eingereihter Bytes, 0 für WOULD_BLOCK, −1 für EOF oder abwesenden Peer, −2 für ungültige Argumente, −3 für Kapazitätsgrenzen, −4 für falschen Zustand und −5 für einen nicht unterstützten Kanal. Wiederhole temporär blockierte Aufrufe im nächsten Tick. Die Anwendung setzt ihre eigene Gesamtfrist. TCP-Datagramme sind nicht verfügbar. UDP SEND und RECEIVE verwenden höchstens 1024 Anwendungsbytes. Ein zu kleiner Empfangspuffer verwirft das Datagramm.

Die ABI puffert pro Peer je Richtung bis zu 16 Streamblöcke à 32 KiB zuzüglich aktiver I/O und bis zu 12 Datagramme. Die Ereigniswarteschlange hat 128 Plätze pro Kontext. Überlauf beendet den betroffenen Kontext. Verbindungsaufbau und Dateizugriffe für eigene CA-Dateien laufen außerhalb der Spielschleife. Die C++-Umhüllung prüft die DLL nur im Anwendungs- und Systemverzeichnis.

## Ergänzungen der Version 2.0

Alle Aufrufe erfolgen über dieselbe ABI. Das [Verzeichnis](Verzeichnis.md) erklärt Ablauf und Grenzen. Die Eingaben sind durch Nullbytes abgeschlossene Zeichenketten.

| Nr. | Aufruf | Eingabe oder Rückgabe |
|---|---|---|
| 19 | META | Titel, Region, Modusnummer, Spielstärke, öffentlich, Zuschauer erlaubt, Host-Pin. Vor CREATE setzen. |
| 20 | BROWSE | Broker, App, reserviertes Feld, CA-Datei, Zielstärke, Spielnummer oder −1. Ergebnis über Ereignis 6 (LISTED). |
| 21 | ROOM | Index ab 0 im Peer-Feld. Liefert Code, Titel, Region, Modusnummer, Stärke, Teilnehmer, Limit, Passwort erforderlich, Relay erzwungen, Zuschauer erlaubt, nur Zuschauer. |
| 22 | SHORT | Broker, App, Pin oder leeres Feld, Code, Relay-Bit, Passwort, CA-Datei, Transportmodus. |
| 23 | SUCCESSOR | Liefert dem Host den vertraulichen Schlüssel für den Nachfolger. |
| 24 | RECLAIM | Raumcode, Nachfolgeschlüssel. Zwischen META und CREATE setzen. |
| 25 | UPDATE | Modusnummer im Peer-Feld und ein Feld für die Kennzeichnung „nur Zuschauer“. |
