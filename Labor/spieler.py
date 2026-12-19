import csv,sys,statistics
from pathlib import Path
rows=list(csv.DictReader(Path(sys.argv[1]).read_text(encoding='utf-8-sig').splitlines()))
seen=set()
for r in rows:
    assert r['Version'] in ('082','090') and r['Nr'].isdigit()
    identity=(r['Version'],r['Nr'])
    if identity in seen:raise ValueError('Doppelter Versuch')
    seen.add(identity)
    for k in ('Hilfe','Abbruch','Treffer','Block','Rettung','Revanche'):
        if r[k] not in ('0','1'):raise ValueError(k)
status=2
for version in ('082','090'):
    group=[r for r in rows if r['Version']==version]
    n=len(group)
    if not n:
        print(version,'OFFEN, 0 Teilnehmende')
        continue
    all3=sum(r['Hilfe']==r['Abbruch']=='0' and r['Treffer']==r['Block']==r['Rettung']=='1' for r in group)
    repeat=sum(r['Revanche']=='1' and r['Abbruch']=='0' for r in group)
    if version=='090' and n>=10:status=int(10*all3<9*n or 5*repeat<4*n)
    print(version,'alle drei ohne Hilfe',all3,'/',n,'Revanche',repeat,'/',n)
    for key in ('Hilfe','Abbruch','Wiedergefunden','Verstaendlich','WiederholungStoert','KlangGut','WarteMit','WarteOhne','Kurs_s'):
        values=[float(r[key]) for r in group if r[key]]
        if values:print(key,'Median' if key.startswith(('Kurs','Warte')) else 'Anzahl',statistics.median(values) if key.startswith(('Kurs','Warte')) else sum(values),'bei',len(values))
sys.exit(status)
