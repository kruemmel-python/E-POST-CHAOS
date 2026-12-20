"""Validate a fresh run or a packaged set of measurements. Python 3.11+."""
from pathlib import Path
import collections,csv,gzip,statistics as st,math,sys,re
if not __debug__: raise RuntimeError("Assertions erforderlich")
root=Path(sys.argv[1])
logs=root/'F/binE/logs'
def rows(p):
    with (gzip.open(p,'rt') if p.suffix=='.gz' else p.open(encoding='utf-8-sig')) as f:
        return list(csv.DictReader(f))
def series(name,n):
    t=rows(logs/(name+'.csv.gz'))
    assert len(t)==n
    return t
def result(r):return int(r['abcd'[int(r['w'])]]) if r['w']!='-1' else -1
def sport(p):
    d=rows(p)
    assert len(d)==5200
    print(p.name,'ID P1 P2 Remis d_pp KI95_unten KI95_oben doppelt_P1 doppelt_P2')
    for i in range(-1,12):
        g=[r for r in d if int(r['sport'])==i]
        assert len(g)==400
        pairs=collections.defaultdict(list)
        for r in g:
            pairs[r['seed']].append(r)
            if i==11:
                for j in '01':
                    assert int(r['points'+j])==2*int(r['gates'+j])+int(r['hits'+j])
        assert len(pairs)==200
        diffs=[]
        for a,b in pairs.values():
            assert a['a']==b['b'] and a['b']==b['a'] and a['swap']!=b['swap']
            diffs.append(sum({'0':50,'1':-50,'-1':0}[r['winner']] for r in (a,b)))
        m=st.mean(diffs);err=1.96*st.stdev(diffs)/math.sqrt(len(diffs))
        c=collections.Counter(r['winner'] for r in g)
        print(i,c['0'],c['1'],c['-1'],round(m,2),round(m-err,2),round(m+err,2),diffs.count(100),diffs.count(-100))
        if i==10:
            print('0:0',sum(r['points0']==r['points1']=='0' for r in g),'max Stillstand',max(int(r['stalled']) for r in g),'Ballaktionen',sum(int(r['touches']) for r in g))
for i in range(10):series('Duelle'+str(i),4000)
for i in range(4):series('Feld'+str(i),9900)
for k in [80,89]:
    g=series('Probe'+str(k)+'clean',2376)+series('Probe'+str(k)+'duels',2376)
    print(k,'Siege',sum(result(r)==k for r in g),len(g))
four=series('Vier',2400)
wait=sorted((int(r['f'])-int(r['eliminated']))/60 for r in four if int(r['eliminated'])>0)
print('Vier',len(four),'Median',st.median(wait),'p90',wait[math.ceil(.9*len(wait))-1],'>=15s',sum(v>=15 for v in wait))
assert not sum(int(r['clash']) for r in four)
sport(root/'Frisch.csv')
for name,value in [('matrix','Errors 0'),('sonder','85 checks / 0 errors'),('figuren150','2168 Prüfungen, 0 Fehler'),('modi150','1738 Kriterien / 0 Fehler'),('modi150Matrix','397 abweichende festgelegte Bühnen / 0 Fehler'),('modi150Aktionen','777 Kriterien / 0 Fehler'),('modi150Effekte','394 Effekte / 0 Fehler'),('derby','Errors 0'),('sportprobe','Errors 0'),('profiltest','EPOST_BOOK_9'),('Server','24 Zuschauer')]:
    text=(logs/(name+'.txt')).read_text()
    assert value in text,name
    if name=='modi150':
        for n in (2,4):
            t=list(map(int,re.findall(f'Buch 6 KI {n} Kapitel .*?Frames (\\d+)',text)))
            assert len(t)==60
            print('Buch VI',n,'kurz',sum(x<300 for x in t),'min',min(t))
for name in ['Relay','sozial']:assert (logs/(name+'.txt')).stat().st_size>20
m=rows(root/'F/logs/Moral.csv')
assert len(m)==2304 and all(0<int(r[k])<=22 for r in m for k in ('from0','from100'))
bounds=(root/'Grenzen.txt').read_text()
assert 'Montag 2-4 OK' in bounds and bounds.count('Derby delta')==4 and bounds.count('10 x 480 OK')==12
assert '54 Mehrfachkontakte OK' in (root/'Kontakte153.txt').read_text()
assert 'Kernprobe für den Kandidaten bestanden' in (root/'FinalK/logs/Pruefung.txt').read_text()
fixed=rows(root/'Derby153.csv')
assert len(fixed)==200
for r in fixed:
    for j in ('0','1'):
        assert int(r['score'+j])==2*int(r['gates'+j])+int(r['hits'+j])
    if r['seed']=='824024' and r['a']=='88':
        assert (r['gates0'],r['hits0'],r['score0'])==('13','16','42')
assert len(rows(root/'Reichweite.csv'))==6048
stages=rows(root/'Buehnen.csv')
assert len(stages)==397 and len({(r['mode'],r['arena']) for r in stages})==397
assert {r['reason'] for r in stages}=={'sector','chapter','room','route'}
print('Messdaten geprüft')
