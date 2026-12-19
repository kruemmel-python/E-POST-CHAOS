import csv,sys,statistics
from pathlib import Path
root=Path(sys.argv[1])
d=list(csv.DictReader((root/'Bilderzeit.csv').open()))
assert len(d)==2160 and int(d[-1]['scene'])==4
with (root/'Zeiten.csv').open('w',newline='') as f:
 out=csv.writer(f)
 out.writerow(['Phase','N','Messung','P50_ms','P95_ms','P99_ms','Ueber_16.6667ms'])
 for name,rows in [('gesamt',d),('ohne',d[:780]),('mit',d[780:1560]),('replay',d[1560:])]:
    print(name,len(rows),'max FX',max(int(x['fx']) for x in rows),'Working Set MiB Anfang/Ende',[round(int(x['working_bytes'])/1048576,1) for x in (rows[0],rows[-1])])
    for m in ['tick_us','render_us','present_us','all']:
        v=[(float(x[m]) if m!='all' else sum(float(x[k]) for k in ('tick_us','render_us','present_us')))/1e3 for x in rows]
        q=statistics.quantiles(v,n=100,method='inclusive')
        out.writerow([name,len(rows),m,*[round(q[j-1],4) for j in (50,95,99)],sum(i>1000/60 for i in v)])
