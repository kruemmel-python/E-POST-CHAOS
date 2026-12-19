"""Independent checks for the final evidence folder. Statistics remain diagnostic."""
from pathlib import Path
import csv,statistics,sys,hashlib
from collections import Counter
root=Path(sys.argv[1])
def read(path):
    with (root/path).open(encoding='utf-8-sig') as f:return list(csv.DictReader(f))
def require(ok,desc):
    if not ok:raise RuntimeError(desc)
def sha(f):return hashlib.sha256((root/f).read_bytes()).digest()
targets=[]
def target(group,name,value,unit,limit,result):
    targets.append([group,name,round(value,5),unit,limit,'BESTANDEN' if result else 'VERFEHLT'])
def seats(group,game,data):
    w=Counter(x['w'] for x in data)
    require(w['0']+w['1']+w['-1']==len(data) and w['0']+w['1']>0,game)
    rate=100*w['0']/(w['0']+w['1'])
    target(group,game+' P1 entschieden',rate,'%', '47–53',47<=rate<=53)
    target(group,game+' Remis',100*w['-1']/len(data),'%','<1',100*w['-1']<len(data))
def four(group,data):
    require(len(data)==2400 and all(r['timeout']=='0' and 0<int(r['eliminated'])<=int(r['f']) for r in data), 'Viererablauf '+group)
    require(all(int(r['visible'])==int(r['expected']) for r in data), 'Markierungen '+group)
    ratio=100*sum(int(r['clash']) for r in data)/sum(int(r['f']) for r in data)
    target(group,'Markierungen überlappt',ratio,'%','<5',ratio<5)
    quiet=sum(int(r['effect'])==0 for r in data)*100/len(data)
    target(group,'Ohne Chaos',quiet,'%','<10',quiet<10)
    wait=statistics.median((int(r['f'])-int(r['eliminated']))/60 for r in data)
    target(group,'Zuschauerzeit',wait,'s','<10',wait<10)
    duration=statistics.median(int(r['f'])/60 for r in data)
    target(group,'Viererzeit',duration,'s','±20 % von 27,575',abs(duration/27.575-1)<=.2)
for group in ['A','Kontrolle']:
    four(group,read(group+'/four.csv'))
    data=read(group+'/mirror.csv')
    for lvl in range(3):seats(group,'Spiegel '+str(lvl),[r for r in data if int(r['level'])==lvl])
    for game in ['duels','clean']:
        data=read(group+'/'+game+'.csv')
        seats(group,game,data)
        if game=='duels':
            duration=statistics.median(int(r['f'])/60 for r in data)
            target(group,'Duellzeit',duration,'s','±20 % von 29,7',abs(duration/29.7-1)<=.2)
        wins=Counter(x['ab'[int(x['w'])]] for x in data if int(x['w'])>=0)
        require(len(data)==13200 and len(wins)==11,game+' Figuren')
        low,high=min(wins.values())/24,max(wins.values())/24
        target(group,game+' Spanne',high-low,'PP','≤20',high-low<=20)
        target(group,game+' Minimum',low,'%','≥40',low>=40)
        target(group,game+' Maximum',high,'%','≤60',high<=60)
    intro=read(group+'/intro.csv')
    k=[sum(r['w']==str(i) and r['ab'[i]]=='0' for r in intro)/10 for i in [0,1]]
    delta=abs(k[0]-k[1])
    target(group,'Klaus Platzdifferenz',delta,'PP','<5',delta<5)
    w=Counter(x['mission'] for x in read(group+'/career.csv') if x['w']=='0')
    for i in [3,4]:
        gap=abs(w[str(i)]-w[str(i+1)])
        target(group,'Karriere '+str(i+1)+'/'+str(i+2),gap,'PP','≤30',gap<=30)
fixed=read('Zusatz/Fest/A/four.csv')
four('Feste Startpunkte',fixed)
require(sha('Zusatz/Fest/A/four.csv')==sha('Zusatz/Fest/B/four.csv'),'Wiederholung feste Plätze')
historical=read('Alt/four.csv') if (root/'Alt/four.csv').exists() else [None]*len(fixed)
for entry,ctrl,base in zip(fixed,read('Statistik/Start-A.csv'),historical,strict=True):
    require([entry[k] for k in ('w','f')]==[ctrl[k] for k in ('standard','f')],'Feste Positionen')
    if base is not None:require(all(entry[k]==base[k] for k in ('arena','seed','group','rotation','a','b','c','d','startHp0','startHp1','realRule','frequency','chaos')),'Historischer Start')
for part in ['Produkt','Portabel']:
    tests=(root/part/'Testbericht.txt').read_text(encoding='utf-8-sig').splitlines()
    require(len(tests)>=263 and all(t.startswith('OK') for t in tests),part)
    require(sha(part+'/Produkt.trace')==sha('Headless.trace'),part+' Spur')
require(len(read('Bossfolge.csv'))==48,'Boss')
require(len(read('Zusatz/Verzoegerung/Zeiten.csv'))==4,'Netz')
times=read('Statistik/Zeit.csv')
for t in times[:2]:
    med=float(t['P50_ms'])
    target('Software',t['Messung']+' P50',med,'ms','≤16,67',med<=1000/60)
for t in read('Praxis/Zeiten.csv')[:4]:
    if t['Messung'] in ['tick_us','all']:
        late=int(t['Ueber_16.6667ms'])
        target('Direct3D 11',t['Messung']+' über 16,67 ms',late,'Aufrufe','0',late==0)
with (root/'Statistik/Ziele.csv').open('w',encoding='utf-8-sig',newline='') as f:
    w=csv.writer(f)
    w.writerow(['Gruppe','Metrik','Wert','Einheit','Ziel','Status'])
    w.writerows(targets)
for row in targets:
    if row[-1]!='BESTANDEN':print(*row)
print('Statistische und zeitliche Ziele',dict(Counter(row[-1] for row in targets)))
