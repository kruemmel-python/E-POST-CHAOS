from pathlib import Path
import sys,subprocess,concurrent.futures,random,csv,itertools,time,hashlib
exe=Path(sys.argv[1]).resolve()
dest=Path(sys.argv[2]).resolve()
dest.mkdir(parents=True,exist_ok=False)
kind=sys.argv[3]
offset=int(sys.argv[4]) if len(sys.argv)>4 else 0
jobs=[]
def add(name,seed,m=0,level=1,ch=0,ids=(0,1),g=0,r=0):
    jobs.append((name,seed+offset,m,level,ch,*ids,*([-1]*(4-len(ids))),g,r))
if kind=='old':
 for m,k,l,seed in itertools.product(range(6),range(11),range(3),range(1,51)):add('old',seed,m,l,ids=(k,k))
if kind in ('full','focus','control','diagnose'):
 for m in range(6):
    for i,j in itertools.permutations(range(11),2):
        for seed in range(1,21 if kind!='focus' else 5):
            for name in (['script','rush'] if kind=='diagnose' else ['duels','clean']):add(name,seed,m,ids=(i,j))
    if kind=='diagnose':continue
    for k,l in itertools.product(range(11),range(3)):
        for seed in range(1,51 if kind!='focus' else 11):
            for name in (['mirror','swap','sync'] if kind=='full' else ['mirror']):add(name,seed,m,l,ids=(k,k))
if kind in ('full','focus','control','intro'):
 for seed in range(1,1001):
    for ids in ((0,1),(1,0)):add('intro',seed,ids=ids)
 for ch in range(6):
    for seed in range(1,101):add('career',seed,ch=ch,ids=(0,1))
if kind in ('full','control','four'):
 # Exact four.cpp order as exported from the authenticated original four.csv.
 orderfile=Path(__file__).with_name("Originalgruppen.csv")
 original=list(csv.DictReader(orderfile.open(encoding="utf-8-sig"))) if not offset else []
 if original:
    assert len(original)==2400
    for n,row in enumerate(original):
        m,g,r=n//400,n//4%100,n%4
        ids=[int(row[k]) for k in "abcd"]
        assert int(row["seed"])==g+1 and len(set(ids))==4 and all(0<=i<11 for i in ids) and (m,g,r)==tuple(int(row[k]) for k in ("arena","group","rotation"))
        add("four",int(row["seed"]),m,ids=ids,g=g,r=r)
 # Independent holdout only. Never substitute this generator for the 711 series.
 chooser=random.Random(711+offset)
 for m in range(0 if original else 6):
    for g in range(100):
        team=chooser.sample(range(11),4)
        for r in range(4):add('four',g+1,m,ids=team[r:]+team[:r],g=g,r=r)
if kind=='diagnose':
 for seed in range(1,101):
    for name in ['career1','career2','career3','careerStress','careerRival','careerStage']:add(name,seed,ch=4,ids=(0,1))
    for l in range(3):add('careerKI',seed,level=l,ch=4,ids=(0,1))
    for n in range(1,5):add('boss',seed,ids=list(range(n)))
assert len(jobs)==len(set(jobs)) and jobs
if kind=='full':assert len(jobs)==61100
start=time.time()
def worker(i):
    j=dest/f'{i}.jobs'
    j.write_text(''.join(' '.join(map(str,row))+'\n' for row in jobs[i::6]))
    subprocess.run([exe,j,j.with_suffix('.csv')],check=True,cwd=dest,timeout=900)
with concurrent.futures.ThreadPoolExecutor(6) as pool:list(pool.map(worker,range(6)))
data={}
for i in range(6):
    f=dest/f'{i}.csv'
    with f.open() as stream:
        header=next(stream)
        for row in stream:
            fields=row.strip().split(',')
            assert len(fields)==len(header.split(','))
            key=(fields[0],*map(int,fields[1:11]))
            assert key not in data
            data[key]=row
assert set(jobs)==data.keys()
for name in sorted(set(k[0] for k in jobs)):
    out=dest/(name+'.csv')
    out.write_text(header+''.join(data[k] for k in jobs if k[0]==name))
    rows=list(csv.DictReader(out.open()))
    print(name,len(rows),'P1',sum(r['w']=='0' for r in rows),'timeout',sum(int(r['timeout']) for r in rows),hashlib.sha256(out.read_bytes()).hexdigest()[:12])
for i in range(6):
    (dest/f'{i}.jobs').unlink()
    (dest/f'{i}.csv').unlink()
print(len(jobs),'cases',round(time.time()-start,1),'sec')
