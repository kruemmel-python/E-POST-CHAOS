"""Windows pairs. No filtering of defeats, draws or outlying seeds."""
import csv, hashlib, itertools, math, statistics, sys
from pathlib import Path
from collections import Counter,defaultdict
import numpy as np
roles='Klaus Torsten Kerstin Stefan Ingo Rita Lutz Birgit Dieter Alex Ralf'.split()
sizes=dict(duels=13200,clean=13200,intro=2000,career=600,mirror=9900,four=2400,swap=9900,sync=9900)
def load(p):
    with p.open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def emit(p,header,rows):
    with p.open('w',newline='',encoding='utf-8-sig') as f:
        w=csv.writer(f);w.writerow(header.split(','));w.writerows(rows)
def require(ok,why):
    if not ok:raise ValueError(why)
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def compare(a,b,name,checkB=None):
    rows=load(a)
    require(len(rows)==sizes[name],('Anzahl',a))
    key='series seed arena level mission a b c d group rotation'.split()
    ids={tuple(x[k] for k in key) for x in rows}
    require(len(ids)==len(rows) and all(t[0]==name for t in ids),('Schlüssel',a))
    require(all(x['timeout']=='0' and 0<int(x['f'])<=10800 and -1<=int(x['w'])<=3 for x in rows),('Timeout/Sieger',a))
    if name=='four':
        require(all(int(x['clash'])==0 and x['visible']==x['expected'] and int(x['eliminated'])>0 for x in rows),'Marker')
    if checkB:require(digest(b)==digest(checkB),('B',b))
    if digest(a)!=digest(b):
        for x,y in zip(rows,load(b),strict=True):
            if x!=y:raise ValueError((a,[x[t] for t in key],[(k,x.get(k),y.get(k)) for k in set(x)|set(y) if x.get(k)!=y.get(k)]))
        raise ValueError(('Format oder Reihenfolge',a,b))
    return rows
def vest(p):
    rows=load(p)
    require(len(rows)==21 and sum(r['first_vulnerable_tick']=='210' for r in rows)==20 and
        rows[-1]['knockout_relative_to_pickup']=='after_respawn' and all(r['inv0']=='210' and r['inv1']=='209' for r in rows),'Warnweste')
def compare_balance(a,b,name,checkB,changes):
    # The unmodified comparator still enforces the within-build repeat and CSV invariants.
    before=compare(a,a,name)
    after=compare(b,b,name,checkB)
    fixed='series seed arena level mission a b c d group rotation initial realArena realRule startHp0 startHp1 frequency chaos'.split()
    for x,y in zip(before,after,strict=True):
        require(list(x)==list(y) and all(x[k]==y[k] for k in fixed),('Start oder Reihenfolge',a,x,y))
        if x==y:continue
        require(any(x[k] in ('1','5') for k in 'abcd'),('Unbeteiligte Figuren',name,x,y))
        # labActions counts a requested skill before glitch/roll may suppress it.
        # Equal gameplay hashes still require identical results and every other field.
        if x['state']==y['state']:
            require({k for k in x if x[k]!=y[k]}=={'specials'},('Änderung ohne neue Spielspur',name,x,y))
        if name in ('duels','clean','mirror','swap','sync','intro'):
            require(int(y['w']) in (-1,0,1),('Sieger',name,y))
        changes.append([*[x[k] for k in fixed[:11]],x['w'],y['w'],x['f'],y['f'],x['state'],y['state'],x['specials'],y['specials']])
    return after
def evaluate(out,pairs,balance=False):
    changes=[]
    out.mkdir(parents=True,exist_ok=False)
    windows=defaultdict(list);checks=[];wait=[];seats=[];failed=[]
    def target(offset,kind,value,passed):
        seats.append([offset,kind,round(value,6),'BESTANDEN' if passed else 'FEHLGESCHLAGEN'])
        if not passed:failed.append(seats[-1])
    for src,dst in pairs:
        main=(src/'A').is_dir()
        if main:
            for d in [src,dst]:
                vest(d/'Weste.csv')
                require(all(x['Status']=='BESTANDEN' for x in load(d/'Statistik/Ziele.csv')),d/'Statistik/Ziele.csv')
        for folder in (['A','Kontrolle'] if main else ['']):
            for series,n in sizes.items():
                if folder!='A' and series in ('swap','sync'):continue
                file=series+'.csv'
                a=src/folder/file;b=dst/folder/file
                if folder=='A':require(digest(a)==digest(src/'B'/file),a)
                repeat=dst/'B'/file if folder=='A' else None
                data=compare_balance(a,b,series,repeat,changes) if balance else compare(a,b,series,repeat)
                offset=min(int(x['seed']) for x in data)-1
                require(folder!='Kontrolle' or offset==60000,folder)
                checks.append([offset,series,n,digest(a),digest(b)])
                if series=='four':
                    seconds=sorted((int(x['f'])-int(x['eliminated']))/60 for x in data)
                    wait.append([offset,n,statistics.median(seconds),seconds[math.ceil(n*.90)-1],seconds[math.ceil(n*.95)-1],
                        sum(x>=15 for x in seconds),sum(x>=20 for x in seconds),sum(int(x['visible']) for x in data),sum(int(x['f']) for x in data)])
                    target(offset,'Wartezeit',statistics.median(seconds),statistics.median(seconds)<10)
                if series in ('duels','clean','mirror'):
                    for level in sorted({x['level'] for x in data}):
                        tally=Counter(x['w'] for x in data if x['level']==level)
                        rate=100*tally['0']/(tally['0']+tally['1'])
                        target(offset,series+' P1 '+level,rate,47<=rate<=53)
                        draws=100*tally['-1']/sum(tally.values())
                        target(offset,series+' Remis '+level,draws,draws<1)
                if series=='intro':
                    rates=[sum(x['w']==str(i) and x['ab'[i]]=='0' for x in data)/10 for i in [0,1]]
                    target(offset,'Klaus Platzdifferenz',abs(rates[0]-rates[1]),abs(rates[0]-rates[1])<5)
                if series not in ('duels','clean'):continue
                aggregates=Counter(x['ab'[int(x['w'])]] for x in data if x['w']!='-1')
                rates=[aggregates[str(i)]/24 for i in range(11)]
                target(offset,series+' Min',min(rates),min(rates)>=40)
                target(offset,series+' Max',max(rates),max(rates)<=60)
                target(offset,series+' Spanne',max(rates)-min(rates),max(rates)-min(rates)<=20)
                for version,path in [('082',a),('090',b)]:
                    wins=Counter()
                    for x in load(path):
                        i,j,w,seed=(int(x[k]) for k in ('a','b','w','seed'))
                        wins[i,j,w]+=1
                        if i>j:i,j,w=j,i,1-w if w>=0 else w
                        windows[series,version,i,j,seed].append(w)
                    table=[[roles[i]]+['–' if i==j else '/'.join(str(wins[i,j,w]) for w in [0,1,-1]) for j in range(11)] for i in range(11)]
                    emit(out/f'{version}-{offset}-{series}.csv','P1 S/N/R,'+','.join(roles),table)
    groups=sorted(set(x[0] for x in checks))
    if len(pairs)>1:require(groups==[0,40000,50000,60000],groups)
    emit(out/'Gleichheit.csv','Versatz,Serie,N,SHA082,SHA090',checks)
    emit(out/'Zuschauer.csv','Versatz,N,Median_s,P90_s,P95_s,ab15,ab20,Marken,Frames',wait)
    emit(out/'Ziele090.csv','Versatz,Messung,Wert,Status',seats)
    rng=np.random.default_rng(20261219)
    seeds=sorted({key[-1] for key in windows})
    # One row per absolute seed. All 12 seat/arena pairs and both versions share each draw.
    index=rng.integers(len(seeds),size=(5000,len(seeds)))
    for series in ('duels','clean'):
        pairsOut=[]
        for i,j in itertools.combinations(range(11),2):
            row=[roles[i],roles[j],12*len(seeds)];scores=[]
            for version in ('082','090'):
                blocks=[windows[series,version,i,j,s] for s in seeds]
                require(all(len(g)==12 for g in blocks),(series,i,j))
                scores.append(np.array([g.count(0)*100/12 for g in blocks]))
                row.extend([sum(g.count(w) for g in blocks) for w in [0,1,-1]]+[round(scores[-1].mean(),5)])
            diff=scores[1]-scores[0]
            ci=lambda x:[round(a,5) for a in np.percentile(x[index].mean(axis=1),[2.5,97.5])]
            row+=[round(diff.mean(),5),*ci(diff),*ci(scores[1]),'Diagnose' if not 40<=scores[1].mean()<=60 else '']
            pairsOut.append(row)
        emit(out/(series+'-55.csv'),'Figur,Gegner,N,S082,N082,R082,Prozent082,S090,N090,R090,Prozent090,Delta_PP,Delta_lo,Delta_hi,090_lo,090_hi,Hinweis',pairsOut)
    if balance:
        emit(out/'Aenderungen.csv','series,seed,arena,level,mission,a,b,c,d,group,rotation,w_alt,w_neu,f_alt,f_neu,state_alt,state_neu,spezial_alt,spezial_neu',changes)
    print(groups,sum(x[2] for x in checks),f'{len(changes)} Änderungen' if balance else 'bytegleich',failed)
    return bool(failed)
if __name__=='__main__':
    balance=sys.argv[1:2]==['--balance']
    args=list(map(Path,sys.argv[2:] if balance else sys.argv[1:]))
    if len(args)<3 or len(args)%2==0:raise ValueError('Ausgabe, dann Ordnerpaare Basis Kandidat')
    sys.exit(int(evaluate(args[0],list(zip(args[1::2],args[2::2],strict=True)),balance)))
