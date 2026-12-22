from pathlib import Path
import re,html,json,sys,time,os
from concurrent.futures import ProcessPoolExecutor
base=Path("docs/reference")
cache=Path(os.environ.get("EPC_MT_CACHE","../epc-mt-cache"))
cache.mkdir(exist_ok=True)
codes="ar cs da es fr it ja ko nl pl pb pt ru sv tr uk zh".split()
protect=re.compile(r'(<(?:code|pre|kbd)\b[^>]*>.*?</(?:code|pre|kbd)>|<[^>]+>|https?://\S+|(?:[\w.-]+[/\\])+[\w.-]+|[\w.-]+\.(?:cpp|hpp|exe|dll|py|ps1|kr|md|txt|json|zip|so|png|html|h|go|rs|sh)\b|[\w]+_[\w]+|\b(?:E-POST CHAOS|KRVN|TATARUS|SDL3|GitHub|C\+\+20|OpenSSL|F\d{1,2}|Windows|Linux|Rust|Python|PowerShell|Go|KR|TCP|UDP|TLS|API|READY)\b|\b\d+(?:[.,:/-]\d+)*\b)',re.S)
extra=r'--[\w-]+|\$\w+|#include|systemctl daemon-reload|systemctl enable --now krvn\.service|&lt;/?(?:summary|details)&gt;|[\w.-]+\.(?:csv|log|bin|tsv|epmod|in|js|bat|ini|dll|zip|pdf|svg|ini|yml|pem|crt|service)\b|\b\w*[a-z][A-Z]\w*\b|\b(?:[a-zA-Z]+\d{2,3}|Enter|Shift|Esc|Space|Tab|Strg|Backspace|SDL|MSYS2|Wine|JSON|Ctrl|Alt|IPv4|IPv6|HTTPS|CLI|DNS|NAT|WASD|JDK|CMake|UTF-8|Context|Broker|Relay|STUN|C\+\+)\b'
roster=json.loads(Path('docs/library/de-DE/book.json').read_text('utf8'))['pages'][440:540]
names=sorted({t.split(None,1)[1] for t,_ in roster},key=len,reverse=True)
extra=r'\b[0-9a-f]{12,64}\b|\b(?i:'+'|'.join(map(re.escape,names))+r')\b|KR Developer Control Center|KR Language Analyzer|KR Virtual Network|KR Combat Laboratory|KR Compiler IDE|KR Research Labs|i18Token|GitHub Actions|E-POST LIVE|'+extra
extra=r'(?<!\w)(?:P\d+|[A-Z]{2,}\d+|[A-Z][A-Z0-9]{2,}|IP|PC|TV|CA|XP|ID|x64|x86|Direct3D|Win32|WebSocket|SHA-256|i18Token|64-Bit|32-Bit)(?!\w)|[▲▼]|'+extra
extra=r'2²⁰|\b[0-9a-f]{7,11}\b|epci18n::load|Base64url|\.ps1\b|\bZ\d+\b|'+extra
protect=re.compile('('+extra+'|'+protect.pattern[1:],re.S)
terms={
 'Abnahme':'Acceptance testing','-Abnahme':'-acceptance testing','Abnahme auf':'Acceptance testing on','Abnahme des':'Acceptance testing of the',
 'Abnahme von':'Acceptance testing of','-x64-Abnahme':'-x64 acceptance testing','· Abnahme für':'· Acceptance tests for',
 '· Lokale Abnahme':'· Local acceptance tests','Vorherige Abnahme':'Previous acceptance tests',
 '· Lokale Abnahme am':'· Local acceptance tests on','· Lokale Abnahme für':'· Local acceptance tests for',
 'Prüfbericht':'Test report','Prüfergebnisse':'Test results','Prüfung':'Test','Beobachtung':'Observation',
 '· Lokaler Prüfbericht':'· Local test report','· Prüfbericht zum Windows-Release':'· Windows release test report',
 'Einbindung in ein zweites Projekt':'Integration into a second project','Entwicklung':'Development',
 'Bedienung':'Controls','Voraussetzungen':'Prerequisites','Bauen':'Build','Ergebnis':'Result','Grenzen':'Limitations',
 'Prüfstand':'Test suite','Laufzeit':'Runtime','Steuerung':'Controls','Übersicht':'Overview','Sprachchat':'Voice chat',
 'Quellcode':'Source code','Spielstand':'Saved game','Lebenszyklus':'Lifecycle','Fehlerbehandlung':'Error handling',
 'Anleitung':'Instructions','Tastenbelegung':'Key bindings','Tasten':'Keys','Kampf':'Combat','Schaden':'Damage',
 'Rückstoß':'Knockback','Schnellspiel':'Quick play','Firma':'Company','Kampagne':'Campaign','Spielmodi':'Game modes',
 'Spielanleitung':'Game manual','Entwickler':'Developer','Mehrspieler':'Multiplayer','Netzwerk':'Networking',
 'Abnahmebericht':'Acceptance test report','Werkzeug':'Tool','Mitarbeiter':'Employee','Spieler':'Player'
}
terms.update({
 'unter':'on','betreiben':'operation','Bestand vor':'Project status before','Öffentlichen Vermittler bereitstellen':'Deploy a public broker',
 '· Räume und Vermittlung':'· Rooms and matchmaking','· Einbindung in ein zweites Projekt':'· Integration into a second project',
 '· Raumverzeichnis':'· Room directory','Öffentliche Räume ohne feste Spieler-IP':'Public rooms without a fixed player IP address',
 'Kampftutorial und Aufbaukurs':'Combat tutorial and advanced course','Dienstag im Betrieb':'Tuesday at work',
 'Großkampf · Kampf und Eingaben':'Large battles · Combat and controls','Kampf und Zugänglichkeit · lokaler Stand':'Combat and accessibility · local version',
 'Kampfbalance · Zielprüfung der fünf auffälligen Figuren':'Combat balance · Targeted tests for the five outliers',
 'Operation Feierabend und die neuen Spielmodi':'Operation Clock Out and the new game modes',
 '· Prüfstand':'· Test suite','· Lokale Prüfung':'· Local tests','Wirtschaft,':'Economy,',
 '· Prüfbericht zum':'· Test report for','· Lokale':'· Local','Kampfschule für':'Combat training for',
 'Kampfschule ·':'Combat training ·','Netzabnahme für':'Network acceptance tests for','· Netzprüfung':'· Network tests',
 '· Bernd Betriebsblind und Lothar Lagerbestand':'· Bernd Betriebsblind and Lothar Lagerbestand',
 'und':'and','oder':'or','mit':'with','von':'of','für':'for','im':'in','auf':'on','bis':'to','bei':'at',
 'Vermittler':'Broker','Prüfungen':'Tests','Sieg':'Victory','Tastenbelegung':'Key bindings','Lokale Abnahme':'Local acceptance tests',
 'wird':'is','ab':'from','Räume':'Rooms','Raum':'Room','Datei':'File','Erwartung':'Expected result'
})
terms.update({
 'Unter':'On','Wähle':'Choose','Öffne':'Open','Drücke':'Press','Rechts':'Right','Starte':'Start','Spielen':'Play',
 'Kopiere':'Copy','Verwende':'Use','Lege':'Place','beziehungsweise':'or','neben das Programm.':'next to the executable.',
 'in den Include-Pfad deines':'to the include directory of your','-Projekts.':' project.',
 '" aus dem':'" in the','-Teil einer':' section of a','vor dem Include':'before including the header,',
 'definieren oder':'must be defined, or','verlinken.':'must be linked.','steht ein vollständiger Aufrufer.':'you can find a complete example.',
 'Ohne voreingestellte Dienstadresse den vom Betreiber mitgeteilten':'If no server is configured, copy the operator’s',
 '-Namen samt Port kopieren und im Verzeichnis':' name and port. In the directory use','drücken.':'to confirm.',
 'Der Versand eines Kennworts oder Kurzcodes liegt bei den Spielern.':'Players are responsible for sharing passwords or short codes.',
 'Starten':'Start','Klicke':'Click','Speichere':'Save','Schalte':'Switch','Prüfe':'Check','Eingabe':'Input',
 'Ausgabe':'Output','Spielerzahl':'Player count','Betrieb':'Operation','Technik':'Technology','Kompilieren':'Compile'
})
terms.update({
    'Ein Besitzer pro':'One owner per','keine Kopien.':'no copies.',', keine Kopien.':', no copies.',
    '· Netzwerk und Sprache':'· Networking and voice chat','Lesen':'Read','Erstellen':'Create',
    'gibt den Handle frei.':'releases the handle.','schreibt den Handle.':'writes the handle.',
    'Rückgabe':'Return value','Konstante':'Constant','Bedeutung':'Meaning','Vorübergehend blockiert':'Temporarily blocked',
    'Verbindung geschlossen oder Gegenstelle unbekannt':'Connection closed or unknown peer',
    'Ungültige Argumente':'Invalid arguments','Kapazitätsgrenze erreicht':'Capacity limit reached',
    'Falscher Zustand':'Invalid state','Kanal nicht unterstützt':'Unsupported channel',
    'erlauben Teilzugriffe.':'support partial transfers.','reiht pro Aufruf höchstens':'queues at most',
    'Bytes ein.':'bytes per call.','Ein positiver Rückgabewert gibt die Anzahl gelesener oder eingereihter Bytes an.':'A positive return value indicates the number of bytes read or queued.',
    'Sende beim nächsten Aufruf nur den Rest.':'Send only the remaining bytes on the next call.',
    'Wenn das Datagramm größer als der nicht leere Empfangspuffer ist, verwirft':'If a datagram exceeds the non-empty receive buffer,',
    'es und liefert':'discards it and returns','Gegenstellen je Raum.':'peers per room.',
    'Ausgaben überschreiben die Eingabe.':'Output overwrites the input.',
    'Zahlen sind Dezimaltext.':'Numbers are decimal strings.',
    'Steuerpuffer höchstens':'Maximum control buffer size','Kopiere':'Copy',
    'Die Anzeigen':'The indicators','stehen für die günstigste und ungünstigste persönliche Gegnerbilanz.':'indicate the best and worst individual matchup records.',
    'auf den':'on the','Vor dem Start':'Before starting,','festlegen.':'must be configured.',
    'Bytes':'bytes','Byte.':'bytes.','Acht Geräte abschalten.':'Switch off eight devices.',
    '€ je zehn Basissendungen':'€ per ten standard shipments','ersten elf Befehle':'first eleven commands'
})
terms.update({'Kapitel':'Chapter','Abschnitt':'Section','Zehnkampf':'Decathlon','Stelle unter':'Position under'})
def pieces(body):
    for i,block in enumerate(protect.split(body)):
        if block.startswith('<img ') and 'alt="' in block:
            left,rest=block.split('alt="',1)
            label,right=rest.split('"',1)
            yield left+'alt="',None
            yield label,html.unescape(label)
            yield '"'+right,None
            continue
        if i%2:
            yield block,None
            continue
        for s in re.split(r'(\n+|(?<=[.!?])\s+)',block):
            if not s:continue
            val=html.unescape(s.strip())
            if not re.search('[a-zäöüß]{2}',val) or re.fullmatch(r'[\w.]+(?:\(\))?',val) and ('_' in val or re.search('[a-z][A-Z]',val)):
                yield s,None
            else:
                yield s,val
def source():
    return {f.name:f.read_text('utf8').split('<article>',1)[1].split('</article>')[0] for f in base.glob('*.html')}
def read(key):
    path=cache/(key+'.jsonl')
    if not path.exists():return {}
    data=path.read_text('utf8').split('\n')[:-1]
    result=dict(json.loads(line) for line in data if line)
    if key=='de_en':result.update(terms)
    return result
def review(model,code,seen,file):
    if code=='de_en':return
    odd=[k for k,v in seen.items() if (k==v and len(k)>12 and ' ' in k) or len(v)>max(50,len(k)*3) or re.search(r'(.{4,70}?)\1{2,}',v)]
    for j in range(0,len(odd),32):
        batch=odd[j:j+32]
        seq=[model.enc(k) for k in batch]
        output=model.t.translate_batch(seq,beam_size=3,max_input_length=1024,max_decoding_length=320,replace_unknowns=True,repetition_penalty=1.1)
        for k,r in zip(batch,output):
            v=model.dec(r.hypotheses[0]).strip()
            if v and k!=v and len(v)<max(50,len(k)*3) and not re.search(r'(.{4,70}?)\1{2,}',v):
                file.write(json.dumps([k,v])+'\n')
                seen[k]=v
def run(code):
    from offline import Model
    model=Model(code)
    seen=read(code)
    start=time.monotonic()
    with (cache/(code+'.jsonl')).open('a',encoding='utf8') as file:
        while True:
            words=json.loads((cache/'words.json').read_text('utf8')) if code=='de_en' else list(read('de_en').values())
            todo=sorted(set(words)-set(seen),key=lambda x:(len(x),x))
            for j in range(0,len(todo),128):
                batch=todo[j:j+128]
                for src,dst in zip(batch,model.run(batch)):
                    dst=re.sub(r'(.{3,90}?)\1{3,}',r'\1',dst).strip()
                    if not dst:dst=model.run([src])[0].strip() or src
                    file.write(json.dumps([src,dst])+'\n')
                    seen[src]=dst
                file.flush()
                if j%1024==0:print(code,len(seen),round(time.monotonic()-start),flush=True)
            if code=='de_en' or ((cache/'done').exists() and not todo):break
            if not todo:time.sleep(2)
        if not os.environ.get("EPC_GLOSSARY_ONLY"):review(model,code,seen,file)
    if code=='de_en':(cache/'done').touch()
    print('done',code,len(seen),flush=True)
if __name__=='__main__':
    docs=source()
    assert len(docs)==76
    words=sorted({v for b in docs.values() for _,v in pieces(b) if v})
    print(len(words),sum(map(len,words)),max(map(len,words)),flush=True)
    (cache/'words.json').write_text(json.dumps(words),'utf8')
    (cache/'done').unlink(missing_ok=True)
    with ProcessPoolExecutor(1) as first:first.submit(run,'de_en').result()
    with ProcessPoolExecutor(4) as pool:list(pool.map(run,['en_'+c for c in codes]))
