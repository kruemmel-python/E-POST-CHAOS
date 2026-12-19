"""Measure game round trips through a fixed, loopback-only delay. No TLS termination."""
import queue,csv,os,socket,subprocess,sys,tempfile,threading,time,statistics,shutil
from pathlib import Path
exe=Path(sys.argv[1]).resolve(strict=True)
dest=Path(sys.argv[2])
dest.mkdir(parents=True,exist_ok=False)
port=47931
delay=int(sys.argv[3])/2000 if len(sys.argv)>3 else .020
vary=len(sys.argv)>4 and sys.argv[4]=='jitter'
if not 0<=delay<=.1:raise ValueError(delay)
def copy_delayed(src,dst):
    pending=queue.Queue(256);count=0
    def deliver():
        try:
            while item:=pending.get():
                deadline,packet=item
                time.sleep(max(0,deadline-time.monotonic()))
                dst.sendall(packet)
        except OSError:
            pass # End-of-session closure is checked using both logs and all 240 reply IDs.
        finally:
            try:dst.shutdown(socket.SHUT_WR)
            except OSError:pass
    worker=threading.Thread(target=deliver,daemon=True)
    worker.start()
    try:
        while packet:=src.recv(65536):
            # Delay relative to reception. Adjacent voice and game records can be in flight together.
            count+=1
            added=(.09 if count%113==0 else .002*(count%7)) if vary else 0
            pending.put((time.monotonic()+delay+added,packet),timeout=2)
    except OSError:
        pass
    finally:
        pending.put(None)
        worker.join(2)

def launch(name):
    env=dict(os.environ,EPOST_NET_TEST=name,APPDATA=str(work))
    for key in ('EPOST_TEST','EPOST_WINDOW_TEST'):env.pop(key,None)
    return subprocess.Popen([str(exe)],cwd=work,env=env,creationflags=subprocess.CREATE_NO_WINDOW)

with tempfile.TemporaryDirectory() as tmp,socket.socket(socket.AF_INET,socket.SOCK_STREAM) as listener:
    work=Path(tmp)
    listener.setsockopt(socket.SOL_SOCKET,socket.SO_EXCLUSIVEADDRUSE,1)
    listener.bind(('127.0.0.2',port))
    listener.listen(1)
    listener.settimeout(8)
    host=launch('Pruefhost')
    guest=None
    try:
        invite=work/'Aktuell.tmp'
        for j in range(250):
            if invite.exists() and invite.stat().st_size>=93:break
            time.sleep(.02)
        address=invite.read_text().split('|')
        if len(address)!=5 or address[1]!='127.0.0.1':raise RuntimeError('Kein lokaler Testraum')
        address[1]='127.0.0.2'
        invite.write_text('|'.join(address))
        (work/'Messen.tmp').touch()
        guest=launch('Messung')
        incoming,peer=listener.accept()
        with incoming,socket.create_connection(('127.0.0.1',port),timeout=6) as upstream:
            for stream in (incoming,upstream):
                stream.settimeout(10)
                stream.setsockopt(socket.IPPROTO_TCP,socket.TCP_NODELAY,1)
            workers=[threading.Thread(target=copy_delayed,args=pair,daemon=True) for pair in [(incoming,upstream),(upstream,incoming)]]
            for t in workers:t.start()
            if guest.wait(80):raise RuntimeError('Messgast')
            (work/'Ende.tmp').touch()
            if host.wait(5):raise RuntimeError('Messhost')
            for t in workers:t.join(2)
        for f in ['Host.csv','Gast.csv','Netz-Messung.txt','Netz-Pruefhost.txt']:shutil.copy2(work/f,dest/f)
    finally:
        for proc in (guest,host):
            if proc and proc.poll() is None:proc.kill();proc.wait()
def load(name):
    with (dest/name).open() as f:return list(csv.DictReader(f))
host=load('Host.csv')
guest=load('Gast.csv')
if len(host)!=240 or len(guest)!=480 or '240 Antworten TLS 1.3' not in (dest/'Netz-Messung.txt').read_text(encoding="utf-8"):
    raise RuntimeError("Unvollständige Messung")
with (dest/'Zeiten.csv').open('w',newline='') as f:
    w=csv.writer(f)
    w.writerow(['Sprachlast','Messung','N','P50_ms','P95_ms','P99_ms','QueueMaxBytes','AudioLostKumuliert'])
    for voice in range(2):
        one,back=[],[]
        for n in range(voice*120,(voice+1)*120):
            a,h,b=guest[2*n],host[n],guest[2*n+1]
            if any(row['n']!=str(n) or row['voice']!=str(voice) for row in (a,h,b)):raise ValueError(n)
            scale=1000/int(a['ticks_per_second'])
            one.append((int(h['clock'])-int(a['clock']))*scale)
            back.append((int(b['clock'])-int(a['clock']))*scale)
        for label,samples in [('Eingabe',one),('Zustand',back)]:
            q=statistics.quantiles(samples,n=100,method='inclusive')
            selected=[x for x in host+guest if x['voice']==str(voice)]
            w.writerow([voice,label,len(samples),*[round(q[j],4) for j in (49,94,98)],max(int(x['queue']) for x in selected),max(int(x['lost']) for x in selected)])
        if statistics.median(back)<2000*delay-1:raise RuntimeError('Verzögerung nicht wirksam')
print('240 vollständige TLS-Antworten, nominal',1000*delay,'ms je Richtung, Jitter',vary,'lokaler Test')
