"""Browser seats for E-POST CHAOS co-management, Python >= 3.10."""
import argparse
import http.server
import json
import os
from pathlib import Path
import secrets
import ssl
import tempfile
import time

ROLES = {"Finanzen": [0, 1, 5, 7], "Produktion": [2, 3, 4, 8], "Personal": [9, 10, 11]}
UI = """<!doctype html><html lang="de"><meta charset=utf-8>
<meta name=viewport content="width=device-width, initial-scale=1">
<title>E-POST • Vorstand</title>
<style>
body{background:#121729;color:#fff9ed;font:17px system-ui;max-width:760px;margin:2em auto;padding:0 12px}
h1{color:#ffd322;font-size:26px}button,input,select{padding:.75em;margin:4px;border:none;border-radius:5px;font:inherit}
button{background:#ffd322;font-weight:bold;cursor:pointer}p{color:#61efc2}section{display:flex;align-items:center;background:#213750;margin:4px;padding:8px}span{flex:1}
</style>
<h1>E-POST CHAOS  /  Vorstand</h1>
<form><input aria-label="Rollenschlüssel" placeholder="Rollenschlüssel" type=password required><button>Verbinden</button></form>
<p id=summary></p><select aria-label="Bereich" hidden></select><p id=status></p><main></main>
<script>
const q=s=>document.querySelector(s), sel=q('select'), msg=q('#status');
const names=['Finanzen','Investitionen','Aufträge','Fuhrpark','Forschung','Standorte','Strategie','Konkurrenz','Kaffee','Personal','Privatleben','Betriebsrat','Nachrichten','Erfolge'];
names.forEach((name,i)=>sel.add(new Option(name,i)));
let token='',busy=false;
async function sync(cmd) {
 if(busy||!token)return;
 busy=true;
 try{
 const res=await fetch(cmd?'/act':'/state',{method:'POST',headers:{Authorization:'Bearer '+token},body:JSON.stringify(cmd||{})});
 const s=await res.json();
 if(!res.ok){msg.textContent=s.error;q('main').replaceChildren();return;}
 if(cmd)msg.textContent='Auftrag übermittelt. Das Spiel prüft die Ausführung.';
 q('#summary').textContent=s.role+' • '+s.summary;
 sel.hidden=false;
 const list=[];
 for(const [p,r,label] of s.rows) {
 if(p!==+sel.value)continue;
 const row=document.createElement('section'),text=document.createElement('span');text.textContent=label;row.append(text);
 if(s.pages.includes(p)&&(p!==0||[5,6,7].includes(r))&&(p!==10||r===0)&&(p!==2||r!==6)){
 for(const d of [-1,1]){
 const b=document.createElement('button');b.textContent=d===1?'→':'←';
 b.onclick=()=>{if(confirm(label+'   '+b.textContent+' ausführen?'))sync([p,r,d]);};row.append(b);
 }}
 list.push(row);
 }
 q('main').replaceChildren(...list);
 }catch(e){msg.textContent='Verbindung unterbrochen';q('main').replaceChildren();}
 finally{busy=false;}
}
q('form').onsubmit=e=>{e.preventDefault();if(!busy){token=q('input').value.trim();q('input').value='';msg.textContent='';sync();}};
sel.onchange=()=>sync();setInterval(()=>sync(),3000);
</script></html>"""


def queue(folder, values):
    with tempfile.NamedTemporaryFile(dir=folder, delete=False) as f:
        tmp = Path(f.name)
        f.write(("%d %d %d\n" % tuple(values)).encode("ascii"))
    try:
        # Windows rename and POSIX hardlink both fail when a request is pending.
        (os.rename if os.name == "nt" else os.link)(tmp, folder / "Auftrag160.txt")
    finally:
        tmp.unlink(missing_ok=True)


class Seat(http.server.BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def setup(self):
        self.request.settimeout(8)
        super().setup()

    def reply(self, status, payload):
        body = (UI if payload is None else json.dumps(payload)).encode()
        self.send_response(status)
        self.send_header("Content-Type", ("text/html" if payload is None else "application/json") + "; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Security-Policy", "default-src 'none'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; connect-src 'self'; frame-ancestors 'none'; form-action 'none'")
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        if self.path == "/":
            return self.reply(200, None)
        self.reply(404, {})

    def do_POST(self):
        auth = self.headers.get("Authorization", "").encode()
        role = next((name for name, token in self.server.keys.items()
                     if secrets.compare_digest(auth, ("Bearer " + token).encode())), None)
        if not role:
            return self.reply(401, {"error": "Schlüssel ungültig"})
        folder = self.server.folder
        try:
            path = folder / "Vorstand.txt"
            if time.time() - path.stat().st_mtime > 20:
                raise ValueError
            head, *lines = path.read_text(encoding="utf-8-sig").splitlines()
            rows = [[int(p), int(r), s] for p, r, s in (line.split("|", 2) for line in lines if line)]
        except (ValueError, OSError):
            return self.reply(503, {"error": "Im Spiel die gemeinsame Geschäftsführung öffnen."})
        if self.path == "/act":
            try:
                n = int(self.headers["Content-Length"])
                if not 0 < n <= 64:
                    raise ValueError
                cmd = json.loads(self.rfile.read(n))
                if type(cmd) is not list or any(type(i) is not int for i in cmd):
                    raise ValueError
                page, row, delta = cmd
                if page not in ROLES[role] or delta not in (-1, 1) or not any(a == page and b == row for a,b,_ in rows):
                    return self.reply(403, {"error": "Bereich oder Aktion nicht freigegeben"})
                queue(folder, cmd)
            except (TypeError, ValueError, RecursionError):
                return self.reply(400, {"error": "Auftrag ungültig"})
            except FileExistsError:
                return self.reply(409, {"error": "Ein Auftrag wartet bereits."})
            except OSError:
                return self.reply(503, {"error": "Profil nicht beschreibbar"})
        elif self.path != "/state":
            return self.reply(404, {})
        self.reply(200, dict(role=role, pages=ROLES[role], summary=head, rows=rows))


def server(folder, host="127.0.0.1", port=8160, cert=None, key=None):
    if host != "127.0.0.1" and not (cert and key):
        raise ValueError("Für Netzwerkzugriff --cert und --key angeben")
    context = None
    if cert or key:
        context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        context.load_cert_chain(cert, key)
    srv = http.server.ThreadingHTTPServer((host, port), Seat)
    srv.folder = folder
    srv.keys = {role: secrets.token_urlsafe(24) for role in ROLES}
    if context:
        srv.socket = context.wrap_socket(srv.socket, server_side=True)
    return srv


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("folder", type=Path)
    cli.add_argument("--host", default="127.0.0.1")
    cli.add_argument("--port", type=int, default=8160)
    cli.add_argument("--cert")
    cli.add_argument("--key")
    args = cli.parse_args()
    if not args.folder.is_dir():
        cli.error("Profilordner nicht gefunden")
    with server(**vars(args)) as srv:
        print(f"http{'s' if args.cert else ''}://{args.host}:{args.port}/")
        for role, token in srv.keys.items():
            print(role, token)
        try:
            srv.serve_forever()
        except KeyboardInterrupt:
            pass
