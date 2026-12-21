"""Local multi-process binary acceptance; never print invitations."""
import argparse, tempfile, subprocess as sp, os, time, json, concurrent.futures
from pathlib import Path
p=argparse.ArgumentParser()
p.add_argument('bin',type=Path)
p.add_argument('--openssl',default='openssl')
p.add_argument('--modes',nargs='+',default=['tcp','direct','relay'])
a=p.parse_args()
ext='.exe' if os.name=='nt' else ''
exe=a.bin.resolve()/('KrvnExample'+ext)
broker=a.bin.resolve()/('KrvnBroker'+ext)
def run(mode):
 start=time.monotonic()
 procs=[]
 def spawn(argv):
  child=sp.Popen(argv,stdin=sp.PIPE,stdout=sp.PIPE,stderr=sp.PIPE,creationflags=getattr(sp,'CREATE_NO_WINDOW',0))
  procs.append(child)
  return child
 with tempfile.TemporaryDirectory() as td,concurrent.futures.ThreadPoolExecutor(2) as pool:
  ca=Path(td)/'public.pem'
  key=Path(td)/'private.pem'
  sp.run([a.openssl,'req','-x509','-newkey','rsa:2048','-nodes','-days','1','-subj','/CN=localhost','-addext','subjectAltName=IP:127.0.0.1','-keyout',key,'-out',ca],check=True,capture_output=True)
  def line(c):
   s=pool.submit(c.stdout.readline).result(timeout=18)
   if not s:raise RuntimeError('no output, exit '+str(c.poll())+' '+c.stderr.read(180).decode(errors='replace'))
   return s
  try:
   b=spawn([broker,'-listen','127.0.0.1:0','-cert',ca,'-key',key])
   endpoint=line(b).split()[1].split(b'=')[1].decode()
   h=spawn([exe,'host',endpoint,ca,mode])
   ticket=line(h)
   assert ticket.startswith(b'KRVN1.')
   g=spawn([exe,'guest',endpoint,ca,mode])
   g.stdin.write(ticket);g.stdin.flush()
   for proc in (g,h):
    if proc.wait(timeout=125)!=0:raise RuntimeError(f'{mode} host={h.poll()} guest={g.poll()} error={proc.stderr.read(180)!r}')
    if line(proc).decode().strip()!=f'OK {mode} 16777216 16777216':raise ValueError('payload')
   print(json.dumps(dict(path=mode,bytes_per_direction=16777216,elapsed=time.monotonic()-start,status='PASS')),flush=True)
  finally:
   for c in reversed(procs):
    if c.poll() is None:c.kill()
    c.wait(timeout=6)
for mode in a.modes:run(mode)
