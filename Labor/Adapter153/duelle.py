import csv, subprocess, concurrent.futures, itertools,sys,random,tempfile,gzip,shutil
from pathlib import Path
root=Path(__file__).resolve().parent
def run(t):
 ver,name,rows=t
 folder=root/('bin'+ver)
 with tempfile.TemporaryDirectory() as d:
  file=Path(d)/'jobs'
  out=Path(d)/'matches.csv'
  file.write_text(''.join(rows))
  subprocess.run([folder/'matrix',file,out],cwd=d,check=True)
  with out.open() as f:
   for l,r in zip(rows,csv.DictReader(f),strict=True):
    if ' '.join(r[k] for k in 'series seed arena level mission a b c d group rotation'.split())!=l.strip() or r['arena']!=r['realArena'] or r['realRule']!='0' or r['w'] not in ['0','1','2','3','-1'] or r['startHp0']!='3' or r['startHp1']!='3' or r['frequency']!=str(int(r['series']!='clean')) or r['frequency']!=r['chaos']: raise ValueError(r)
  with gzip.GzipFile(filename=folder/'logs'/(name+'.csv.gz'),mode='wb',mtime=0,compresslevel=6) as outzip:outzip.write(out.read_bytes())
  print(ver,name,len(rows),flush=True)
def plans(ver):
 for i,(a,b,level) in enumerate([(5,1,1),(5,1,3),(77,64,1),(8,10,1),(90,2,1)]):
  for j,series in enumerate(['duels','clean']):
   yield ver,'Duelle'+str(2*i+j),[f'{series} {seed} {stage} {level} 0 {x} {y} -1 -1 0 0\n' for seed in range(18230001,18230021) for stage in range(100) for x,y in [(a,b),(b,a)]]
 if ver not in ('152','E'):return
 for j,series in enumerate(['duels','clean']):
  for k in range(2):
   yield ver,'Feld'+str(2*j+k),[f'{series} {260001+m+5000*k} {(m*37+k*53)%100} 1 0 {x} {y} -1 -1 0 0\n' for m,(a,b) in enumerate(itertools.combinations(range(100),2)) for x,y in [(a,b),(b,a)]]
 gen=random.Random(152101)
 rows=[]
 for group in range(600):
  ids=gen.sample(range(100),4)
  for rotation in range(4):
   rows.append(f'four {420000+group} {group%100} 1 0 '+ ' '.join(map(str,ids))+f' {group} {rotation}\n')
   ids=ids[1:]+ids[:1]
 yield ver,'Vier',rows
def controls(ver):
 for r in (89,80):
  for series in ('duels','clean'):
   yield ver,'Probe'+str(r)+series,[f'{series} {731001+j*100+other} {(other*7+31*j)%100} 1 0 {x} {y} -1 -1 0 0\n' for j in range(12) for other in range(100) if other!=r for x,y in [(r,other),(other,r)]]
if __name__=='__main__':
 with concurrent.futures.ThreadPoolExecutor(int(sys.argv[1])) as pool:
  list(pool.map(run,controls(sys.argv[3]) if sys.argv[2]=='Kontrolle' else plans(sys.argv[2])))
