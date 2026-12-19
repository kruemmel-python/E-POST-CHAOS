from pathlib import Path
import csv, subprocess, itertools, statistics, sys
root=Path(sys.argv[1]).resolve()
exe=root/'matrix.exe'
subprocess.run([exe],cwd=root,check=True)
games=[]
for i,(a,b) in enumerate(itertools.combinations(range(21),2)):
    for s in range(19):
        for x,y in [(a,b),(b,a)]:
            games.append(f'chaos100 {100000+s*243+i} {s} {(i+s)%7} 0 {x} {y} -1 -1 {i} 0\n')
for suffix in ['A','B']:
    job=root/f'{suffix}.jobs'
    job.write_text(''.join(games))
    subprocess.run([exe,job,job.with_suffix('.csv')],cwd=root,check=True)
if (root/'A.csv').read_bytes()!=(root/'B.csv').read_bytes():raise RuntimeError('Abweichende Wiederholung')
with (root/'A.csv').open() as f:
    rows=list(csv.DictReader(f))
if len(rows)!=7980:raise ValueError(len(rows))
bad=[r for r in rows if r['timeout']!='0' or r['visible']!=r['expected'] or r['arena']!=r['realArena'] or r['w'] not in ['0','1','-1']]
print(len(rows),'Duelle, identische Wiederholung,',len(bad),'Fehler', 'Median',statistics.median(int(r['f']) for r in rows))
for r in bad[:5]:print(r)
if bad:sys.exit(1)
