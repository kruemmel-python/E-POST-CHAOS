"""Stationary and start windows use the complete interval preceding each present."""
import csv, statistics, re, sys
from pathlib import Path
base=Path(sys.argv[1])
with (base/'Bildvergleich.csv').open('w',newline='',encoding='utf-8-sig') as dst:
    w=csv.writer(dst)
    w.writerow('Reihe,Phase,Messung,N,P50_ms,P95_ms,P99_ms,Max_ms,ueber60,ueber1.5Perioden,AnteilProzent'.split(','))
    for i in range(1,4):
        for v in (82,90):
            path=base/f'{i}-{v}'
            data=list(csv.DictReader((path/'Bildabstand.csv').read_text(encoding='utf-8-sig').splitlines()))
            period=int(re.search(r'VSync 1 period_ns (\d+)',(path/'Praxis.log').read_text()).group(1))
            if len(data)!=2160 or not period:raise ValueError(path)
            for phase,rows in [('Anlauf',data[:120]),('stationär',data[120:]),('gesamt',data)]:
                for key in ('interval_ns','pace_ns','input_ns','active_ns','present_ns'):
                    vals=[int(row[key]) for row in rows]
                    q=statistics.quantiles(vals,n=100,method='inclusive')
                    late=sum(x*2>3*period for x in vals)
                    w.writerow([path.name,phase,key,len(vals),*(round(x/1e6,6) for x in (q[49],q[94],q[98],max(vals))),sum(x*60>10**9 for x in vals),late,round(late*100/len(vals),5)])
