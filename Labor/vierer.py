"""Seat rates and paired intervals. Cluster by seed across arenas and rotations."""
import csv,random,sys,statistics
from pathlib import Path
from collections import defaultdict, Counter
root=Path(sys.argv[1])
rng=random.Random(606)
with (root/'Statistik'/'Viererplaetze.csv').open('w',newline='',encoding='utf-8-sig') as file:
 out=csv.writer(file)
 out.writerow(['Reihe','Arena','Gruppen','N','P1','P2','P3','P4','Remis','P1_minus_P4_PP','Bootstrap_2.5_PP','Bootstrap_97.5_PP'])
 for lab in ['Alt','A','Kontrolle']:
    if lab=='Alt' and not (root/lab/'four.csv').exists():continue
    with (root/lab/'four.csv').open(encoding='utf-8-sig') as src: data=list(csv.DictReader(src))
    for stage in ['Alle',*map(str,range(6))]:
        rows=[r for r in data if stage=='Alle' or r['arena']==stage]
        wins=Counter(int(r['w']) for r in rows)
        grouped=defaultdict(list)
        for r in rows:grouped[r['seed']].append(r)
        assert sorted(len(x) for x in grouped.values())==[24 if stage=='Alle' else 4]*100
        diffs=[sum((r['w']=='0')-(r['w']=='3') for r in group)*100/len(group) for group in grouped.values()]
        draws=[sum(rng.choices(diffs,k=len(diffs)))/len(diffs) for _ in range(5000)]
        q=statistics.quantiles(draws,n=1000,method='inclusive')
        out.writerow([lab,stage,len(grouped),len(rows),*[wins[x] for x in [0,1,2,3,-1]],round(statistics.mean(diffs),3),round(q[24],3),round(q[974],3)])
