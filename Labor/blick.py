import csv,sys,statistics as st
from pathlib import Path
for folder in sys.argv[1:]:
 print(folder)
 for file in sorted(Path(folder).glob('*.csv')):
    if file.stem.isdigit():continue
    rows=list(csv.DictReader(file.open()))
    def win(g):return round(sum(x['w']=='0' for x in g)*100/max(1,len(g)),1)
    def group(key,n):return [win([x for x in rows if x[key]==str(i)]) for i in range(n)]
    name=file.stem
    info=''
    if name in ['duels','clean','rush','script']:
        a=[0]*11
        for x in rows:
            if x['w'] in ['0','1']:a[int(x['a' if x['w']=='0' else 'b'])]+=1
        info=[round(i*550/len(rows),1) for i in a]
    if name=='intro':info=group('a',2)
    if name.startswith('career'):info=group('mission',6) if name=='career' else group('level',3)
    if name in ['sync','swap','mirror','old']:info=group('level',3)
    if name=='four':info=[sum(x['effect']=='0' for x in rows),round(st.median(int(x['f'])-int(x['eliminated']) for x in rows)/60,2)]
    print(name,win(rows),round(st.median(int(x['f']) for x in rows)/60,1),info)
