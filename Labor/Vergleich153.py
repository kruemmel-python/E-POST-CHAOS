from pathlib import Path
import gzip,csv,sys
if not __debug__: raise RuntimeError("Assertions erforderlich")
root=Path(sys.argv[1])
basis=Path(sys.argv[2]) if len(sys.argv)>2 else root
def read(v,i):
    d=root/'F/binE' if v=='E' else basis/'Vergleich'/('bin'+v)
    with gzip.open(d/'logs'/f'Duelle{i}.csv.gz','rt') as f:
        rows=list(csv.DictReader(f))
    assert len(rows)==4000
    return rows
for x,y in ['AB','AC','BD','DE']:
    changed=results=other=0
    for i in range(10):
        for a,b in zip(read(x,i),read(y,i),strict=True):
            assert list(a.values())[:11]==list(b.values())[:11]
            changed+=a['state']!=b['state']
            results+=a['w']!=b['w']
            other+=a!=b
    print(x,y,40000,changed,results,other)
    if x+y in ('AC','BD'):assert not other
