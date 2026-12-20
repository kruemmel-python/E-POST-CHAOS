from pathlib import Path
import sys,csv,statistics as st
root=Path(sys.argv[1])
print('Stand,Lauf,N,p50_ms,p95_ms,p99_ms,max_ms,MiB_start,MiB_ende')
for v in ('A','E'):
    for i in range(1,4):
        data=list(csv.DictReader((root/((sys.argv[2] if v=='E' and len(sys.argv)>2 else '')+f'Messung{v}/{i}/Bilderzeit.csv')).open()))
        assert len(data)==2160 and data[-1]['scene']=='4'
        values=[sum(float(x[k]) for k in ('tick_us','render_us','present_us'))/1000 for x in data]
        q=st.quantiles(values,n=100,method='inclusive')
        print(v,i,len(data),*(round(z,3) for z in [q[49],q[94],q[98],max(values),int(data[0]['working_bytes'])/1048576,int(data[-1]['working_bytes'])/1048576]),sep=',')
