"""Compare the supplied Linux cases with the two Windows builds by scenario key."""
import csv
import hashlib
import io
import sys
import zipfile
from pathlib import Path

root = Path(sys.argv[1])
folder = root / 'Nachweise'
source = root / 'Auftrag/EPostChaos_081_Gesamtpaket.zip'
prior = folder / 'Zwischen/Stand081'
def check(ok, message):
    if not ok:
        raise ValueError(message)

def sha(raw):
    return hashlib.sha256(raw).hexdigest()

def rows(raw):
    return list(csv.DictReader(io.StringIO(raw.decode('utf-8-sig'))))

check(sha(source.read_bytes()) == '2c13db429246bab604d06f6d05a1e4a740ac3ed97ba94878116a7e2cf6deaf53', source)
data = {}
with zipfile.ZipFile(source) as bundle:
    for name in bundle.namelist():
        with zipfile.ZipFile(io.BytesIO(bundle.read(name))) as part:
            for path in part.namelist():
                key = path.removeprefix('Nachtest81/Messung/')
                check(key not in data, key)
                data[key] = part.read(path)
check(len(data)==59, 'Gesamtpaket')
for expected, measured in [('weste.csv',folder/'Takt/WesteVorher.csv'), ('westeFix.csv',folder/'Weste.csv')]:
    check(rows(data[expected])==rows(measured.read_bytes()), measured)
index = rows(data['AB.csv'])
check(len(index)==len(set(x['Serie'] for x in index))==8, 'A/B')
result = [['Version','Gruppe','Serie','N','Sieger_diff','Dauer_diff','state_diff','weitere_Felder_diff']]
def compare(version, group, file, linux, win):
    left = rows(linux)
    right = rows(win.read_bytes())
    check(left and left[0].keys()==right[0].keys(), win)
    keys = list(left[0])[:11]
    fields = set(left[0]) - {'w','f','state'}
    diffs = [0]*4
    for i,(a,b) in enumerate(zip(left,right,strict=True)):
        check(all(a[k]==b[k] for k in keys), (win,i,'Schlüssel'))
        for j,k in enumerate(['w','f','state']):
            diffs[j] += a[k]!=b[k]
        diffs[3] += any(a[k]!=b[k] for k in fields)
    result.append([version,group,file,len(left),*diffs])
    check(diffs[:2]==[0,0] and not diffs[3],result[-1])

for entry in index:
    f=entry['Serie']
    original=data['A/'+f]
    fixed=data['FixA-four.csv'] if f=='four.csv' else original
    check(sha(original)==entry['OriginalA']==entry['OriginalB'], f)
    check(sha(fixed)==entry['PatchA']==entry['PatchB']==entry['PatchFinal'], f)
    check(len(rows(fixed))==int(entry['Zeilen']), f)
    compare('0.8.1','A',f,original,prior/'A'/f)
    compare('0.8.2','A',f,fixed,folder/'A'/f)
    if f!='four.csv':
        check((prior/'A'/f).read_bytes()==(folder/'A'/f).read_bytes(), f)
    if 'Kontrolle/'+f in data:
        compare('0.8.1','40000',f,data['Kontrolle/'+f],prior/'Kontrolle'/f)
for group, name in [(40000,'Kontrolle'),(50000,'Fresh')]:
    compare('0.8.2',group,'four.csv',data['Fix'+name+'-four.csv'],folder/'Takt'/str(group)/'four.csv')
with (folder/'Vergleich081.csv').open('w',newline='',encoding='utf-8') as out:
    csv.writer(out).writerows(result)
before=rows((prior/'A/four.csv').read_bytes())
after=rows((folder/'A/four.csv').read_bytes())
print('Verglichene Szenarien',sum(r[3] for r in result[1:]))
print('Abweichende Verlaufssignaturen',sum(r[6] for r in result[1:]))
print('Vierer 0.8.1 zu 0.8.2, geändertes Ergebnis',sum(a['w']!=b['w'] for a,b in zip(before,after,strict=True)))
print('Wechsel zwischen zwei Siegern',sum(a['w']!=b['w'] and '-1' not in (a['w'],b['w']) for a,b in zip(before,after,strict=True)))
