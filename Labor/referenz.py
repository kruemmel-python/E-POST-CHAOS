"""Export measured rows in the evaluator's formats and verify the unmodified baseline."""
from pathlib import Path
import csv, hashlib, sys, zipfile, io
from collections import Counter
import itertools

def ensure(cond, msg):
    if not cond:
        raise ValueError(msg)

def table(file):
    with file.open(encoding="utf-8-sig") as src:
        return list(csv.DictReader(src))

def verify_groups(file):
    rows = table(file)
    order = table(Path(__file__).with_name("Originalgruppen.csv"))
    ensure(len(rows)==len(order)==2400, "Anzahl Vierergruppen")
    for j,(a,b) in enumerate(zip(rows,order)):
        actual = [b[k] for k in ("arena","seed","rotation","a","b","c","d")]
        expected = [a[k] for k in ("arena","seed","shift","a","b","c","d")]
        ensure(actual==expected and int(b["group"])==j//4%100, f"Originalgruppe {j}")
    print("2400/2400 Originalbelegungen in Originalreihenfolge geprüft")

def extract(archive,dest):
    name="EPostChaos_0.7.0_Pruefstand.zip"
    expected="f4231797641559c316214acedb78d93c77f05a8b6ced31a55ba60cff4f905b34"
    def digest(b):return hashlib.sha256(b).hexdigest()
    data=archive.read_bytes()
    if digest(data)!=expected:
        with zipfile.ZipFile(io.BytesIO(data)) as z:
            info=z.getinfo("Auftrag/"+name)
            ensure(info.file_size==410281,"Größe des Originalarchivs")
            data=z.read(info)
    ensure(digest(data)==expected,"SHA-256 Originalarchiv")
    print("SHA256",digest(data),name)
    with zipfile.ZipFile(io.BytesIO(data)) as z:z.extractall(dest)
    verify_groups(dest/'Labor/messdaten/four.csv')

def export(root,folder):
    target=root/'Formate'/folder
    target.mkdir(parents=True,exist_ok=True)
    data = {}
    for test,name in enumerate(('duels','clean','intro','career')):
        for x in table(root/folder/(name+'.csv')):
            fields=[x[c] for c in ('seed','a','b','arena','level','mission')]
            key=(test,*map(int,fields))
            ensure(key not in data,'Doppelter Schlüssel')
            data[key]=[test,*fields[:4],7 if test==3 else 0,*fields[4:],*[x[c] for c in
                       ('w','f','first','hits0','hits1','hp0','hp1','chief')]]
    def save(name,header,rows):
        with (target/name).open("w",encoding='utf-8',newline='') as f:
            w=csv.writer(f,lineterminator='\n')
            w.writerow(header.split(','))
            w.writerows(rows)
    def ordered():
        for seed in range(1,1001):
            for a in range(2):yield data.pop((2,seed,a,1-a,0,1,0))
        for seed,ch in itertools.product(range(1,101),range(6)):
            yield data.pop((3,seed,0,1,0,1,ch))
        for test,seed,s,a,b in itertools.product(range(2),range(1,21),range(6),range(11),range(11)):
            if a!=b:yield data.pop((test,seed,a,b,s,1,0))
    save("data.csv","test,seed,a,b,arena,r,diff,ch,w,f,t1,h0,h1,hp0,hp1,boss",ordered())
    ensure(not data,"Zusätzliche Fälle")
    for series,file in [('mirror','mir'),('swap','reverse'),('sync','same')]:
        records=table(root/folder/(series+'.csv'))
        records.sort(key=lambda x:((1,0,2).index(int(x['level'])),int(x['a']),int(x['arena']),int(x['seed'])))
        save(file+'.csv','d,a,s,seed,w',([x[k] for k in ('level','a','arena','seed','w')] for x in records))
    # clash in the original file measures raw anchors. Final rectangles have a separate column in the lab.
    save('four.csv','arena,seed,shift,a,b,c,d,w,f,t1,eliminated,events,clash,fxmax',
         ([x[k] for k in ('arena','seed','rotation','a','b','c','d','w','f','first','eliminated','effect','raw','fxmax')]
          for x in table(root/folder/'four.csv')))
    return target

def check(ref,root):
    verify_groups(ref/'four.csv')
    for folder in ('Alt','A','B'):
        dest=export(root,folder)
        for file in ('data.csv','mir.csv','same.csv','reverse.csv','four.csv','inputs.txt'):
            observed=(dest/file).read_bytes().replace(b'\r\n',b'\n')
            original=(ref/file).read_bytes().replace(b'\r\n',b'\n')
            if folder=='Alt' and observed!=original:
                diff=next((i,a,b) for i,(a,b) in enumerate(itertools.zip_longest(original.splitlines(),observed.splitlines()),1) if a!=b)
                raise ValueError(f"{file} erste Differenz, Zeile und Werte {diff}")
            if folder!='Alt':
                if file!='inputs.txt':
                    width={'data.csv':8,'four.csv':7}.get(file,4)
                    keys=lambda data:[line.split(b',')[:width] for line in data.splitlines()]
                    ensure(keys(observed)==keys(original),file+' Schlüssel')
                if folder=='B':ensure(observed==(root/'Formate/A'/file).read_bytes().replace(b'\r\n',b'\n'),file+' A/B')
            print(folder,file,len(observed.splitlines()),hashlib.sha256(observed).hexdigest(),
                  'Inhalt identisch' if folder=='Alt' else 'A/B identisch' if folder=='B' else 'Produktmessung')
    # Comparing the historic driver and the independent direct assertions avoids a zero/zero false positive.
    result=(root/'Formate/A/inputs.txt').read_text().splitlines()
    ensure(result==['neutral attack P1 P2 ties 0 0 22','guard on first active tick P1 P2 22 22',
                    'block 89 1','block 90 stun 32'],result)
    ensure('Errors 0' in (root/'Eingaben.log').read_text(encoding='utf-8'),'Direkte Eingaben')
if __name__=="__main__":
    {'extract':extract,'check':check}[sys.argv[1]](*map(Path,sys.argv[2:]))
