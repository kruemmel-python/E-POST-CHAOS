"""Fault injection only in fresh scratch files. The shipped code is never rewritten."""
from pathlib import Path
import tempfile,sys,subprocess
from vergleich090 import compare,compare_balance,vest
base=Path(sys.argv[1])
source=base/'A/duels.csv'
def caught(name,check):
    try:check()
    except ValueError as err:print('BESTANDEN',name,str(err)[:110])
    else:raise RuntimeError('Unentdeckt '+name)
with tempfile.TemporaryDirectory() as work:
    cache=Path(work)
    body=source.read_text(encoding='utf-8-sig').splitlines(keepends=True)
    file=cache/'mutiert.csv'
    row=body[1].split(',')
    pos=body[0].split(',').index('w')
    row[pos]='0' if row[pos]!='0' else '1'
    for name,data in [('Sieger',[body[0],','.join(row),*body[2:]]),('Duplikat',[*body[:-1],body[1]]),('Lücke',body[:-1])]:
        file.write_text(''.join(data),encoding='utf8')
        caught(name,lambda:compare(file,source,'duels'))
        caught('Balance '+name,lambda:compare_balance(source,file,'duels',None,[]))
    # A new state fingerprint in an unaffected pairing must still fail.
    idx=next(i for i,row in enumerate(body[1:],1) if not {'1','5'}.intersection(row.split(',')[5:7]))
    row=body[idx].split(',')
    col=body[0].strip().split(',').index('state')
    row[col]=str(int(row[col])+1)
    file.write_text(''.join(body[:idx]+[','.join(row)]+body[idx+1:]),encoding='utf8')
    caught('Balance unbeteiligtes Paar',lambda:compare_balance(source,file,'duels',None,[]))
    caught('B abweichend',lambda:compare(source,source,'duels',file))
    file.write_text((base/'Weste.csv').read_text(encoding='utf-8-sig').replace('209,210','209,209',1),encoding='utf8')
    caught('Schutzdauer',lambda:vest(file))
    # Compile a faulty eligibility predicate against the same dynamic test, from a private copy.
    import shutil
    project=Path(sys.argv[3]).resolve() if len(sys.argv)>3 else Path(__file__).resolve().parents[1]
    for src in project.glob('*.hpp'):shutil.copyfile(src,cache/src.name)
    for name in ('kr_cpp.cpp','kr_bridge.h','rust_module/target/release/libkr_rust.a'):
        dst=cache/'KR_BUILD'/name
        dst.parent.mkdir(exist_ok=True,parents=True)
        shutil.copyfile(project/'KR_BUILD'/name,dst)
    path=cache/'funk.hpp'
    text=path.read_text(encoding='utf8')
    if text.count('&&!p[i].hp&&')!=1:raise RuntimeError('Mutationsanker')
    path.write_text(text.replace('&&!p[i].hp&&','&&'),encoding='utf8')
    subprocess.run(['pwsh','-NoProfile','-File',project/'Labor/Kern.ps1','-Job','schicht','-KR',sys.argv[2],'-Root',cache,'-Out',cache],check=True)
    bad=subprocess.run([cache/'schicht.exe'],cwd=cache,capture_output=True)
    if bad.returncode!=1 or b'FEHLER Aktiver Platz gesperrt' not in bad.stdout:raise RuntimeError('Zuschauerprüfung unwirksam')
    print('BESTANDEN aktive Zuschaueraktion erkannt')
