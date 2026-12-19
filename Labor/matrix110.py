from pathlib import Path
import csv, subprocess, itertools, statistics, sys
root=Path(sys.argv[1]).resolve()
exe=root/'matrix.exe'
subprocess.run([exe],cwd=root,check=True)
games=[]
for i,(a,b) in enumerate(itertools.combinations(range(33),2)):
    for s in range(29):
        for x,y in [(a,b),(b,a)]:
            games.append(f'chaos100 {100000+s*1024+i} {s} {(i+s)%10} 0 {x} {y} -1 -1 {i} 0\n')
from concurrent.futures import ThreadPoolExecutor
def batch(key):
    suffix,index=key
    job=root/f'{suffix}{index}.jobs'
    job.write_text(''.join(games[index*3828:(index+1)*3828]))
    subprocess.run([exe,job,job.with_suffix('.csv')],cwd=root,check=True)
    print(key,flush=True)
with ThreadPoolExecutor(max_workers=4) as pool:
    list(pool.map(batch,itertools.product(['A','B'],range(8))))
for suffix in ['A','B']:
    with (root/f'{suffix}.csv').open('wb') as out:
        for index in range(8):
            with (root/f'{suffix}{index}.csv').open('rb') as src:
                if index:next(src)
                out.write(src.read())
if (root/'A.csv').read_bytes()!=(root/'B.csv').read_bytes():raise RuntimeError('Abweichende Wiederholung')
with (root/'A.csv').open() as f:
    rows=list(csv.DictReader(f))
if len(rows)!=30624:raise ValueError(len(rows))
bad=[r for r in rows if r['timeout']!='0' or r['visible']!=r['expected'] or r['arena']!=r['realArena'] or r['w'] not in ['0','1','-1']]
print(len(rows),'Duelle, identische Wiederholung,',len(bad),'Fehler', 'Median',statistics.median(int(r['f']) for r in rows))
for r in bad[:5]:print(r)
if bad:sys.exit(1)
