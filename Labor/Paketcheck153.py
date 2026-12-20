"""Run after extraction from any working directory."""
import hashlib,sys,subprocess,zipfile
from pathlib import Path
if not __debug__:raise RuntimeError('Assertions erforderlich')
root=Path(__file__).resolve().parents[2]
def digest(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
m=root/'SHA256SUMS.txt'
names=set()
for line in m.read_text('utf8').splitlines():
    value,path=line.split('  ',1)
    assert path not in names and (root/path).resolve().is_relative_to(root)
    assert digest(root/path)==value,path
    names.add(path)
assert names=={p.relative_to(root).as_posix() for p in root.rglob('*') if p.is_file() and p!=m}
print(len(names),'Dateien geprüft',flush=True)
d=root/'Messdaten'
with zipfile.ZipFile(root/'EPostChaos-1.5.3-Windows-x64.zip') as z:
    assert z.testzip() is None
    for name in ['Spielanleitung.txt','Spielanleitung.pdf']:
        assert z.read(name)==(root/name).read_bytes()==(root/'Quellcode'/name).read_bytes()
    exe=hashlib.sha256(z.read('EPostChaos.exe')).hexdigest()
    assert exe==(d/'RCDauer/Build.txt').read_text().strip().lower()
    print('EXE',exe)
for script,args in [(root/'Auftrag/Kernprobe.py',[d/'FinalK/logs','kandidat']),(Path(__file__).with_name('Bilanz153.py'),[d]),(Path(__file__).with_name('Vergleich153.py'),[d]),(Path(__file__).with_name('Bildmessung153.py'),[d])]:
    subprocess.run([sys.executable,'-B',script,*args],check=True)
