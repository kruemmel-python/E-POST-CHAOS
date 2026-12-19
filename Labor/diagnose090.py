"""Descriptive decomposition, using production events from paarprobe.cpp."""
import csv,statistics,sys
from pathlib import Path
from collections import Counter,defaultdict
folder=Path(sys.argv[1])
def read(name):
    with (folder/name).open(encoding='utf-8-sig') as f:
        yield from csv.DictReader(f)
games={int(x['trial']):{k:int(v) for k,v in x.items()} for x in read('Partie.csv')}
if len(games)!=3840:raise ValueError('Partien')
for g in games.values():
    if g['plan']==7:
        original=games[g['trial']-6]
        if (original['frames'],original['winner'])!=(g['frames'],g['winner']):raise ValueError(('Aufzeichnung',g))
stats=defaultdict(Counter)
moves=defaultdict(Counter)
ranges=defaultdict(list)
types=['Leer','Schlag','Schwer','Wurf','Spezial','Finale','Rettung','Objekt']
attempts=set()
for g in games.values():
    c=stats[g['role'],g['plan']]
    c['N']+=1
    c['S']+=g['winner']==g['seat']
    c['R']+=g['winner']==-1
    c['Timeout']+=g['winner']==-2
for r in read('Kontakt.csv'):
    trial=int(r['trial']);g=games[trial]
    a=int(r['owner']);action=int(r['action']);e=int(r['event'])
    if a<0:continue
    k=g['role'] if a==g['seat'] else g['opponent']
    key=k,g['plan'],types[action]
    c=moves[key]
    if e==0:
        c['Anzahl']+=1
        ranges[key].append(float(r['range_px']))
    if e==1:
        attempts.add((trial,a,int(r['serial']),key))
        c['Treffer']+=1;c['Rueckweg']+=int(r['return'])
    if e==2:c['Geblockt']+=1
    if e==4:c['KO']+=1
for _,_,_,key in attempts:moves[key]['Erfolgreich']+=1
with (folder/'Aktionen.csv').open('w',newline='') as f:
    w=csv.writer(f);w.writerow('Rolle,Plan,Typ,Versuche,Wirksam,Treffer,Geblockt,Rueckweg,KO,DistanzMedian'.split(','))
    for key,c in sorted(moves.items()):
        w.writerow([*key,*(c[n] for n in ('Anzahl','Erfolgreich','Treffer','Geblockt','Rueckweg','KO')),statistics.median(ranges[key]) if ranges[key] else ''])
with (folder/'Plaene.csv').open('w',newline='') as f:
    w=csv.writer(f);w.writerow('Rolle,Plan,N,S,R,DiagnoseTimeout'.split(','))
    for key,c in sorted(stats.items()):
        w.writerow([*key,c['N'],c['S'],c['R'],c['Timeout']])
