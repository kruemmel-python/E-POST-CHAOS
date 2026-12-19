"""Audit the supplied 0.8.0 measurements as data, without executing archive content."""
import csv
import hashlib
from pathlib import Path
import sys
import zipfile

root = Path(sys.argv[1])
dest = root / 'Nachweise'
source = root / 'Auftrag/EPostChaos_0.8.0_Nachtest.zip'


def require(condition, msg):
    if not condition:
        raise ValueError(msg)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def records(data):
    return list(csv.DictReader(data.decode('utf-8-sig').splitlines()))


require(sha(source.read_bytes()) == '50850c80730c7ebb224da4a60cb13f2b05f3c816c53f1e0dc2959e2e5833dba7', source)
table = [['Serie','N','080_Sieger_diff','080_Dauer_diff','080_state_diff','080_andere_Felder_diff','081_Sieger_diff','081_Dauer_diff']]
with zipfile.ZipFile(source) as z:
    require(z.read('Nachtest/Labor/Originalgruppen.csv') == Path(__file__).with_name('Originalgruppen.csv').read_bytes(), 'Gruppen')
    ref = 'Auftrag/EPostChaos_0.7.0_Pruefstand.zip'
    require(z.read('Nachtest/'+ref) == (root / ref).read_bytes(), ref)
    index = records(z.read('Nachtest/Messung/AB.csv'))
    require(len(index) == len(set(r['Serie'] for r in index)) == 8, 'Anzahl')
    for item in index:
        name = item['Serie']
        raw = z.read('Nachtest/Messung/A/'+name)
        require(sha(raw) == item['SHA256_A'] == item['SHA256_B'], name)
        linux = records(raw)
        win = records((dest/'Zwischen/Stand080'/name).read_bytes())
        current = records((dest/'Zwischen/Stand081/A'/name).read_bytes())
        require(len(linux) == int(item['Zeilen']), name)
        diff = [0]*6
        keys = list(linux[0])[:11]
        other = set(linux[0])-{'state','w','f'}
        for i, (a,b,c) in enumerate(zip(linux, win, current, strict=True)):
            require(a.keys()==b.keys() and all(a[k]==b[k] for k in keys), (name,i))
            if name == 'career.csv':
                # Tour replaces the second lobby slot in setupPlayer on every mission.
                require(a['b']=='-1' and c['b']=='1', (name,i,'lobby'))
                actual = [k for k in keys if k!='b'] + ['realRule','realArena','startHp0','startHp1','frequency','chaos']
            else:
                actual = keys
            require(all(a[k]==c[k] for k in actual), (name,i,'081'))
            for j, field in enumerate(['w','f','state']):
                diff[j] += a[field]!=b[field]
            diff[3] += any(a[k]!=b[k] for k in other)
            diff[4] += a['w']!=c['w']
            diff[5] += a['f']!=c['f']
        table.append([name,len(linux),*diff])
with (dest/'Nachvergleich.csv').open('w', encoding='utf-8', newline='') as f:
    csv.writer(f).writerows(table)
for row in table:
    print(*row)
