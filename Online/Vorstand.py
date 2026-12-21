"""Browser seats for E-POST CHAOS co-management, Python >= 3.10."""
import argparse
import html
from urllib.parse import urlsplit, parse_qs
import Sprachen
import threading
import subprocess
import http.server
import json
import os
from pathlib import Path
import secrets
import ssl
import tempfile
import time

ROLES = {
    "Geschäftsführung": [0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 20, 21, 22, 24],
    "Finanzen": [0, 1, 5, 7, 20, 22], "Produktion": [2, 3, 4, 8], "Personal": [9, 10, 11],
    "Forschung": [4, 21], "Logistik": [2, 3, 5], "Sport": [24], "Betriebsrat": [11], "IT": [21]
}


def metrics(folder):
    try:
        values = [int(x) for x in (folder / "Kennzahlen170.txt").read_text().split()]
        if len(values) == 6:
            return values
    except (ValueError, OSError):
        pass
    return None


def audit(folder, role, cmd, summary):
    path = folder / "Beschluesse.jsonl"
    if path.exists() and path.stat().st_size > 2000000:
        path.replace(folder / "Beschluesse-alt.jsonl")
    with path.open("a", encoding="utf-8") as log:
        log.write(json.dumps([int(time.time()), role, cmd, summary[:160]], ensure_ascii=False) + "\n")


def offline(srv, role, login):
    with srv.guard:
        now = metrics(srv.folder)
        if not now:
            return ""
        file = srv.folder / ("Stand-" + role + ".json")
        if login:
            old = None
            try:
                old = json.loads(file.read_text())
            except (ValueError, OSError):
                pass
            msg = "Erste Anmeldung"
            if isinstance(old, list) and len(old) == 6 and all(type(x) is int for x in old):
                day, minute, budget, morale, goods, decisions = (a-b for a,b in zip(now, old))
                msg = (f"Seit dem letzten Besuch • {day*1440+minute} Firmenminuten • "
                       f"{budget:+} € • Moral {morale:+} • Post {goods:+} • Beschlüsse {decisions:+}")
            srv.reports[role] = msg
        if srv.last.get(role) != now:
            tmp = file.with_suffix(".tmp")
            tmp.write_text(json.dumps(now))
            tmp.replace(file)
            srv.last[role] = now
        return srv.reports.get(role, "")


UI = """<!doctype html><html lang="de"><meta charset=utf-8>
<meta name=viewport content="width=device-width, initial-scale=1">
<title>E-POST • Vorstand</title>
<style>
body{background:#121729;color:#fff9ed;font:17px system-ui;max-width:760px;margin:2em auto;padding:0 12px}
h1{color:#ffd322;font-size:26px}button,input,select{padding:.75em;margin:4px;border:none;border-radius:5px;font:inherit}
button{background:#ffd322;font-weight:bold;cursor:pointer}p{color:#61efc2}section{display:flex;align-items:center;background:#213750;margin:4px;padding:8px}span{flex:1}
</style>
<h1>E-POST CHAOS  /  Vorstand</h1>
<label>Sprache <select id=language><!--options--></select></label>
<form><input aria-label="Rollenschlüssel" placeholder="Rollenschlüssel" type=password required><button>Verbinden</button></form>
<p id=summary></p><p id=offline></p><select id=area aria-label="Bereich" hidden></select><p id=status></p><main></main>
<script>
const q=s=>document.querySelector(s), sel=q('#area'), msg=q('#status');
const names=['Finanzen','Investitionen','Aufträge','Fuhrpark','Forschung','Standorte','Strategie','Konkurrenz','Kaffee','Personal','Privatleben','Betriebsrat','Nachrichten','Erfolge','Bau','Campus','Szenarien','Spiele','Lage','Teams','Zukunftsfonds','KR Research Labs','Weltmarkt','Jahresbericht','Betriebssport'];
const words=/*dictionary*/{};
const tr=k=>Object.prototype.hasOwnProperty.call(words,k)?words[k]:k;
q('#language').onchange=e=>location.assign('/?lang='+encodeURIComponent(e.target.value));
names.forEach((name,i)=>{if(i<14||i>=20)sel.add(new Option(tr(name),i));});
let token='',busy=false;
async function sync(cmd,login=false) {
 if(busy||!token)return;
 busy=true;
 try{
 const res=await fetch(cmd?'/act':'/state',{method:'POST',headers:{'Accept-Language':document.documentElement.lang,Authorization:'Bearer '+token,'X-Login':login?'1':'0'},body:JSON.stringify(cmd||{})});
 const s=await res.json();
 if(!res.ok){msg.textContent=s.error;q('main').replaceChildren();return;}
 if(cmd)msg.textContent=tr('Auftrag übermittelt. Das Spiel prüft die Ausführung.');
 q('#summary').textContent=s.role+' • '+s.summary;
 q('#offline').textContent=s.offline;sel.hidden=false;
 const list=[];
 for(const [p,r,label] of s.rows) {
 if(p!==+sel.value)continue;
 const row=document.createElement('section'),text=document.createElement('span');text.textContent=label;row.append(text);
 if(s.pages.includes(p)&&(p!==0||[5,6,7].includes(r))&&(p!==10||r===0)&&(p!==2||r!==6)&&(p!==21||r!==8)){
 for(const d of [-1,1]){
 const b=document.createElement('button');b.textContent=d===1?'→':'←';
 b.onclick=()=>{if(confirm(label+'   '+b.textContent+'   '+tr('Aktion ausführen?')))sync([p,r,d]);};row.append(b);
 }}
 list.push(row);
 }
 q('main').replaceChildren(...list);
 }catch(e){msg.textContent=tr('Verbindung unterbrochen');q('main').replaceChildren();}
 finally{busy=false;}
}
q('form').onsubmit=e=>{e.preventDefault();if(!busy){token=q('input').value.trim();q('input').value='';msg.textContent='';sync(null,true);}};
sel.onchange=()=>sync();setInterval(()=>sync(),3000);
</script></html>"""


def page(tag):
    tr = Sprachen.Text(tag)
    doc = UI.replace('lang="de"', f'lang="{tr.tag}" dir="{"rtl" if tr.tag=="ar-SA" else "ltr"}"')
    for key in ('E-POST CHAOS  /  Vorstand', 'E-POST • Vorstand', 'Sprache', 'Rollenschlüssel', 'Verbinden', 'Bereich'):
        doc = doc.replace(key, html.escape(tr(key)))
    options = ''.join(f'<option value="{code}"{" selected" if code==tr.tag else ""}>{name}</option>'
                      for code,name in Sprachen.NAMES.items())
    doc = doc.replace('<!--options-->', options)
    names = json.loads(UI.split('const names=',1)[1].split(';',1)[0].replace("'", '"'))
    keys = names + ['Auftrag übermittelt. Das Spiel prüft die Ausführung.', 'Aktion ausführen?', 'Verbindung unterbrochen']
    words = json.dumps({k: tr(k) for k in keys}).replace('<', r'\u003c')
    return doc.replace('/*dictionary*/{}', words)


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
        tag = self.headers.get("Accept-Language", "de-DE")
        if payload is None:
            tag = parse_qs(urlsplit(self.path).query).get('lang', [tag])[0]
            body = page(tag).encode()
        else:
            body = json.dumps(Sprachen.Text(tag).view(payload)).encode()
        self.send_response(status)
        self.send_header("Content-Type", ("text/html" if payload is None else "application/json") + "; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Security-Policy", "default-src 'none'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; connect-src 'self'; frame-ancestors 'none'; form-action 'none'")
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        if self.path == "/" or self.path.startswith("/?lang="):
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
                if (page,row) == (21,8) or page not in ROLES[role] or delta not in (-1, 1) or not any(a == page and b == row for a,b,_ in rows):
                    return self.reply(403, {"error": "Bereich oder Aktion nicht freigegeben"})
                with self.server.guard:
                    queue(folder, cmd)
                    try:
                        audit(folder, role, cmd, head)
                    except OSError:
                        return self.reply(202, {"role":role, "summary":"Auftrag eingereiht. Protokoll nicht verfügbar.", "rows":rows,"pages":ROLES[role]})
            except (TypeError, ValueError, RecursionError):
                return self.reply(400, {"error": "Auftrag ungültig"})
            except FileExistsError:
                return self.reply(409, {"error": "Ein Auftrag wartet bereits."})
            except OSError:
                return self.reply(503, {"error": "Profil nicht beschreibbar"})
        elif self.path != "/state":
            return self.reply(404, {})
        try:
            report = offline(self.server, role, self.headers.get("X-Login") == "1")
        except OSError:
            report = "Offline-Bericht nicht verfügbar"
        self.reply(200, dict(role=role, pages=ROLES[role], summary=head, rows=rows, offline=report))


def server(folder, host="127.0.0.1", port=8160, cert=None, key=None):
    if host != "127.0.0.1" and not (cert and key):
        raise ValueError("Für Netzwerkzugriff --cert und --key angeben")
    context = None
    if cert or key:
        context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        context.load_cert_chain(cert, key)
    srv = http.server.ThreadingHTTPServer((host, port), Seat)
    srv.folder = folder
    srv.guard = threading.Lock()
    srv.reports = {}
    srv.last = {}
    srv.keys = {role: secrets.token_urlsafe(24) for role in ROLES}
    if context:
        srv.socket = context.wrap_socket(srv.socket, server_side=True)
    return srv


if __name__ == "__main__":
    tr = Sprachen.Text(Sprachen.system())
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("folder", type=Path)
    cli.add_argument("--host", default="127.0.0.1")
    cli.add_argument("--port", type=int, default=8160)
    cli.add_argument("--cert")
    cli.add_argument("--key")
    cli.add_argument("--spiel", type=Path, help="Start EPostChaos.exe as the permanent company engine")
    cli.add_argument("--tempo", type=int, default=10, choices=[1, 10, 60, 100, 250])
    args = cli.parse_args()
    game = vars(args).pop("spiel")
    speed = vars(args).pop("tempo")
    if not args.folder.is_dir():
        cli.error(tr("Profilordner nicht gefunden"))
    if game:
        game = game.resolve(strict=True)
        args.folder = args.folder.resolve() / "Vorstand170"
        if args.folder.is_symlink() or args.folder.resolve() != args.folder:
            cli.error(tr("Kein verknüpfter Serverordner"))
        args.folder.mkdir(exist_ok=True)
    with server(**vars(args)) as srv:
        engine = None
        if game:
            stop = args.folder / "Stopp170.txt"
            stop.unlink(missing_ok=True)
            (args.folder / "Dienst170.txt").write_text(f"EPC170 {speed}\n")
            engine = subprocess.Popen([str(game)], cwd=args.folder,
                                      env=dict(os.environ, EPOST_BOARD_DIR=str(args.folder)))
            def monitor():
                engine.wait()
                srv.shutdown()
            threading.Thread(target=monitor, daemon=True).start()
        print(f"http{'s' if args.cert else ''}://{args.host}:{args.port}/")
        for role, token in srv.keys.items():
            print(tr(role), token)
        try:
            srv.serve_forever()
        except KeyboardInterrupt:
            pass
        finally:
            if engine:
                if engine.poll() is None:
                    stop.touch()
                if engine.wait(timeout=45):
                    raise SystemExit(f"Firmenkern beendet mit Status {engine.returncode}")
