"""Repeat regular series in the KR core without EPOST_LAB."""
from concurrent.futures import ThreadPoolExecutor
from collections import Counter
import csv,statistics,subprocess,sys
from pathlib import Path
work,run=map(Path,sys.argv[1:])
dest=run/'Gegenprobe'
dest.mkdir(exist_ok=False)
def load(p):
    with p.open(encoding='utf-8-sig') as f:return list(csv.DictReader(f))
def verify(args):
    series,folder=args
    file=series+'.csv'
    original=run/folder/file
    out=dest/(folder+'-'+file)
    result=subprocess.run([work/'gegenprobe.exe',original,out],cwd=work,timeout=420,check=True,capture_output=True)
    records,checks=load(original),load(out)
    if len(records)!=len(checks):raise ValueError(file)
    for r,s in zip(records,checks,strict=True):
        if any(s[k]!=r[k] for k in ('arena','seed','group','rotation','w','f')):raise ValueError((series,r))
        if len(s['events'])!=int(r['effect']) or (s['events'] and s['events'][0]!=r['kind']):raise ValueError((series,r['seed'],'Ereignisfolge'))
    if series=='four' and set(s['events'][:1] for s in checks if s['events'])!=set('0123'):raise ValueError('Auftakt')
    return (series,folder,len(checks),dict(Counter(s['events'][:1] for s in checks)))
with (dest/'tief.csv').open('wb') as out:
    subprocess.run([work/'tief.exe'],cwd=work,check=True,timeout=240,stdout=out)
data=load(dest/'tief.csv')
if len(set((x['ch'],x['k'],x['seed'],x['hard']) for x in data))!=3300 or len(data)!=3300:raise ValueError('Tiefenprobe')
with (dest/'Karriere.csv').open('w',newline='') as f:
    writer=csv.writer(f)
    writer.writerow(['Einsatz','Figur','EinLeben','N','Siege','ZeitMedian_s','StressanstiegeMedian','ChefRestMedian'])
    for c,h in [('4','0'),('4','1'),('5','0')]:
        for k in range(11):
            a=[r for r in data if r['ch']==c and r['hard']==h and int(r['k'])==k]
            if len(a)!=100:raise ValueError((c,h,k))
            writer.writerow([int(c)+1,k,h,len(a),sum(x['w']=='0' for x in a),round(statistics.median(int(x['f'])/60 for x in a),4),statistics.median(int(x['injury']) for x in a),statistics.median(int(x['chief']) for x in a)])
jobs=[(s,g) for s in ('duels','clean','intro','career','mirror','four') for g in ('A','Kontrolle')]
with ThreadPoolExecutor(max_workers=5) as pool:
    for row in pool.map(verify,jobs):print(*row,flush=True)
