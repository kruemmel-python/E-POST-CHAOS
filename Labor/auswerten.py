"""Paired scenario evaluation. Outcome denominators include ties."""
from pathlib import Path
import csv, sys, hashlib, statistics, math, collections, json
from itertools import groupby
root=Path(sys.argv[1]).resolve()
report=root/'Statistik'
report.mkdir(exist_ok=True)
def load(p):
    with p.open(encoding='utf-8-sig') as file:return list(csv.DictReader(file))
def write(name,header,rows):
    with (report/name).open('w',newline='',encoding='utf-8-sig') as f:
        writer=csv.writer(f);writer.writerow(header.split(','));writer.writerows(rows)
def perc(v,p):
    x=sorted(v)
    if not x:return None
    pos=p*(len(x)-1)
    return round(x[math.floor(pos)]*(1-pos%1)+x[math.ceil(pos)]*(pos%1),4)
def stats(x):return [perc(x,p) for p in [.1,.5,.9]]
def key(x):return tuple(x[v] for v in ('series','seed','arena','level','mission','a','b','c','d','group','rotation'))
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def pct(v,n):return round(100*v/n,4)
def outcomes(rows,seat='0'):
    wins=sum(r['w']==seat for r in rows)
    d=sum(r['w']=='-1' and r['timeout']=='0' and not r['series'].startswith('career') and r['series']!='boss' for r in rows)
    t=sum(int(r['timeout']) for r in rows)
    return [len(rows),wins,d,t,pct(wins,len(rows)),*stats([int(r['f'])/60 for r in rows])]
def split(rows,fields):
    d=collections.defaultdict(list)
    for r in rows:d[tuple(r[f] for f in fields)].append(r)
    return sorted(d.items())
def group_rows(rows,name):
    for seat in range(4 if name=='four' else 2 if name!='career' else 1):
        yield 'Platz',str(seat+1),outcomes(rows,str(seat))
    for f in ('realArena','level','mission'):
        for (i,),group in split(rows,[f]):yield f,i,outcomes(group)
    if name in ('duels','clean','intro','mirror','swap','sync','four'):
        figs=collections.defaultdict(list)
        for row in rows:
            for j,k in enumerate('abcd'):
                if row[k]!='-1':figs[row[k]].append(dict(row,w='0' if row['w']==str(j) else '-1' if row['w']=='-1' else '1'))
        for i,rs in sorted(figs.items()):yield 'Figur',i,outcomes(rs)
    if name in ('duels','clean','intro','mirror','swap','sync'):
        for k,rs in split(rows,['a','b']):yield 'Paarung','-'.join(k),outcomes(rs)
        for (l,),rs in split(rows,['level']):
            yield 'P2 je Stufe',l,outcomes(rs,'1')
            for (m,),arena in split(rs,['realArena']):yield 'Stufe/Arena',l+'/'+m,outcomes(arena)
    if name=='four':
        yield 'Zuschauen','Sekunden',[len(rows),0,0,0,0,*stats([(int(r['f'])-int(r['eliminated']))/60 for r in rows])]
def detail(rows):
    v=lambda k:sum(int(r[k]) for r in rows)
    return dict(frames=v('f'),raw=v('raw'),final=v('clash'),visible=v('visible'),expected=v('expected'),
        maxShift=max(int(r['shift']) for r in rows),longest=max(int(r['longest']) for r in rows),
        noEvent=sum(not int(r['effect']) for r in rows),warnings=v('warn'),effects=v('effect'),
        kinds=dict(collections.Counter(r['kind'] for r in rows)),first=stats([int(r['first'])/60 for r in rows]))
cols='N,Siege,Remis,Limit,Prozent,P10_s,Median_s,P90_s'
combined=[];checks=[];info={};actions=[]
for name,expected in dict(duels=13200,clean=13200,career=600,intro=2000,four=2400,mirror=9900,swap=9900,sync=9900).items():
    p=root/'A'/(name+'.csv');q=root/'B'/p.name
    if digest(p)!=digest(q):
        for a,b in zip(load(p),load(q),strict=True):
            if a!=b:
                (root/'Differenz.jobs').write_text(' '.join(key(a))+'\n')
                raise ValueError(f'{key(a)} {[(k,a[k],b[k]) for k in a if a[k]!=b[k]]} - matrix.exe Differenz.jobs Wiederholung.csv')
        raise ValueError(name)
    rows=load(p)
    assert len(rows)==len(set(map(key,rows)))==expected
    assert all(0<int(r['f'])<=10800 and r['timeout']=='0' for r in rows),name
    checks.append([name,len(rows),digest(p),digest(q)])
    base=root/'Alt'/p.name
    alt=load(base) if base.exists() else []
    if alt:assert list(map(key,rows))==list(map(key,alt))
    for version,rs in [('0.7.0',alt),('0.8.2',rows),('Reserve',load(root/'Kontrolle'/p.name) if (root/'Kontrolle'/p.name).exists() else [])]:
        if not rs:continue
        if version=='Reserve':assert len(rs)==len(set(map(key,rs)))==expected and all(int(r['seed'])>10000 and r['timeout']=='0' for r in rs)
        if name=='four':info[version]=detail(rs)
        if name in ('duels','clean'):
            table=[]
            for i in range(11):
                line=[i]
                for j in range(11):
                    if i==j:line.append('—');continue
                    games=[x for x in rs if (x['a'],x['b']) in [(str(i),str(j)),(str(j),str(i))]]
                    w=sum(x['w'] in ['0','1'] and x['ab'[int(x['w'])]]==str(i) for x in games)
                    assert len(games)==240
                    line.append(pct(w,len(games)))
                table.append(line)
            write(f'{version}-{name}.csv','Figur,'+','.join(map(str,range(11))),table)
    groups=[{(a,b):c for a,b,c in group_rows(g,name)} if g else {} for g in (alt,rows)]
    for k,new in groups[1].items():
        old=groups[0].get(k,['']*8)
        combined.append([name,*k,*old,*new,round(new[4]-old[4],3) if old[0] else ''])
    if name=='mirror':
        for (l,),rs in split(rows,['level']):
            fields=['decision0','decision1','basics','specials','guards','charge','release','success','hits0','hits1']
            actions.append([l,len(rs),*[sum(int(r[k]) for r in rs) for k in fields]])
    reserve=root/'Kontrolle'/p.name
    if reserve.exists():write('Reserve-'+name+'.csv','Gruppe,ID,'+cols,[(a,b,*v) for a,b,v in group_rows(load(reserve),name)])
    print(name,outcomes(rows))
write('Vergleich.csv','Reihe,Gruppe,ID,'+','.join('alt_'+c for c in cols.split(','))+','+cols+',Delta_PP',combined)
write('Reproduktion.csv','Serie,N,SHA256_A,SHA256_B',checks)
write('KI.csv','Stufe,N,'+','.join(fields),actions)
(root/'Vierer.json').write_text(json.dumps(info,indent=2))
for name in ['Altphase/old','A/mirror','A/swap','A/sync']:
    data=load(root/(name+'.csv'))
    print(name,[(l,outcomes(g)) for l,g in split(data,['level'])])
    assert len(data)==9900
    if name=='Altphase/old':times=[x['times1'] for x in data]
    else:assert [x['times1'] for x in data]!=times
diagnosis=[]
for p in sorted((root/'Diagnose').glob('*.csv')):
    rows=load(p)
    for (level,),rs in split(rows,['level']):
        diagnosis.append([p.stem,level,*outcomes(rs),perc([int(x['peak0']) for x in rs],.5)])
    if p.stem=='boss':
        for n in range(1,5):
            part=[r for r in rows if sum(r[k]!='-1' for k in 'abcd')==n]
            assert len(part)==100 and len({r['patterns'] for r in part})>=2
            assert not any(a==b for r in part for a,b in zip(r['patterns'],r['patterns'][1:]))
            print('Boss',n,'P1',outcomes(part),'Restenergie',stats([int(r['chief']) for r in part]),'Stressanstiege P1',stats([int(r['injuries']) for r in part]),'Sequenzen',len({r['patterns'] for r in part}))
write('Diagnose.csv','Reihe,Level,'+cols+',PeakStressMedian',diagnosis)
def quant(x):return [perc(x,p) for p in [.5,.95,.99]]+[sum(t>16.666667 for t in x)]
perf=load(root/'Produkt/Last.csv')
metrics=[]
for field in ['tick_us','render_us']:
    values=[float(x[field])/1000 for x in perf if field=='tick_us' or int(x['n'])%5==0]
    metrics.append([field[:-3],len(values),*quant(values)])
print('WorkingSet',perf[0]['working_bytes'],perf[-1]['working_bytes'],max(int(x['working_bytes']) for x in perf))
net=next((root/'Netz').glob('Netz-*/Host.csv')).parent
host=load(net/'Host.csv');guest=load(net/'Gast.csv')
assert len(host)==240 and len(guest)==480
for talk in ['0','1']:
    send=[];back=[];cpu=[]
    for i,h in enumerate(host):
        if h['voice']!=talk:continue
        a,b=guest[2*i:2*i+2];ms=1000/int(h['ticks_per_second'])
        assert a['n']==b['n']==h['n']==str(i)
        send.append(ms*(int(h['clock'])-int(a['clock'])))
        back.append(ms*(int(b['clock'])-int(a['clock'])))
        cpu.append(float(h['work_us'])/1000)
    for k,x in [('Input',send),('Zustand',back),('Host',cpu)]:metrics.append([k+' Stimme '+talk,len(x),*quant(x)])
    print('Netz Stimme',talk,'maxQueue',max(int(x['queue']) for x in host+guest if x['voice']==talk),'audioLost kumuliert',max(int(x['lost']) for x in host+guest if x['voice']==talk))
write('Zeit.csv','Messung,N,P50_ms,P95_ms,P99_ms,ueber_16_67ms',metrics)
print('Wiederholbar',sum(r[1] for r in checks))
