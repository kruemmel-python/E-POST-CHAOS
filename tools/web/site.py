"""Run from the repository root after Handbuch/online210.py."""
from pathlib import Path
import json,re,shutil,html
from markdown_it import MarkdownIt
from urllib.parse import quote
from posixpath import normpath
root=Path("docs")
source=Path("Dokumentation")
online=(source/"Online210.html").read_text("utf8")
labels={}
for line in Path("tools/web/labels.txt").read_text('utf8').splitlines():
    tag,*values=line.split('|')
    assert len(values)==14,tag
    labels[tag]=values
labels['en-US']=[v.replace('behaviour','behavior') for v in labels['en-GB']]
labels['pt-BR']=[v.replace('ficheiros','arquivos').replace('pedido de integração','pull request') for v in labels['pt-PT']]
languages={}
for tag,name in re.findall(r'<a href="#([\w-]+)" lang="[^"]+">([^<]+)</a>',online):
    d=json.loads(Path('Sprachen',tag+'.json').read_text('utf-8-sig'))
    quick=online.split('<section id="'+tag+'"')[1].split('</section>')[0].split('>',1)[1].split('<footer>')[0]
    keys='Spielanleitung|Suche|Weiter|Zurück|Sprache|Dauer-WM|Gemeinsame Firma|Jubel|Tribünenchat|Steuerung|Öffentliche Räume|Zuschauer|Einstellungen|Kaffee|Personal|Maschinen'.split('|')
    languages[tag]=[html.unescape(name),*labels[tag],*[d[k] for k in keys],quick]
assert len(languages)==20
(root/'locales.js').write_text('const locales='+json.dumps(languages,ensure_ascii=False),encoding='utf8')
(root/'.nojekyll').touch()
for name in ['e-post-chaos','WM210','Firma210','Raumsuche210','Raumsuche210-AR','tutorial-start160','KI-Marathon200']:
    shutil.copyfile(source/'images'/(name+'.png'),root/(name+'.png'))
repo='https://github.com/kruemmel-python/E-POST-CHAOS/'
md=MarkdownIt('commonmark',{'html':False}).enable('table')
files=sorted(source.glob('*.md'))+sorted(Path('KRVN/docs').glob('*.md'))+[Path(p) for p in ['KRVN/README.md','Linux/README.md','Labor/README.md','tools/kr-language-analyzer/README.md','Lokalisierung/README.md']]
ref={p.as_posix():p.as_posix().replace('/','-')+'.html' for p in files}
out=root/'reference'
out.mkdir(exist_ok=True)
for p in files:
    def resolve(m):
        attr,url=m.groups()
        if url.startswith(('https:','http:','#','mailto:')):return m[0]
        path=normpath((p.parent/url.split('#')[0]).as_posix())
        if path in ref:target=ref[path]
        else:target=repo+('raw/' if attr=='src' else 'blob/')+'main/'+path
        return attr+'="'+target+'"'
    body=re.sub(r'(href|src)="([^"]+)"',resolve,md.render(p.read_text('utf-8-sig')))
    (out/ref[p.as_posix()]).write_text(f'<!doctype html><html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>{p.stem} · E-POST CHAOS</title><link rel="stylesheet" href="../style.css"><main class="reference"><a href="../developer.html">← E-POST CHAOS · Developer</a><article>{body}</article></main></html>',encoding='utf8')
(root/'refs.js').write_text('const references='+json.dumps(ref),encoding='utf8')
for mode in ['index','developer']:
    titles='<script defer src="titles.js"></script>' if mode=='developer' else ''
    (root/(mode+'.html')).write_text(f'''<!doctype html>
<html lang="de"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>E-POST CHAOS · {"Spielanleitung" if mode=="index" else "Developer"}</title>
<link rel="stylesheet" href="style.css"><script defer src="locales.js"></script>
<script defer src="refs.js"></script>{titles}<script defer src="app.js"></script></head>
<body data-mode="{mode}"><header><a id="brand" href="./">E-POST <b>CHAOS</b></a><nav></nav><select id="lang" aria-label="Language"></select></header>
<main><div class="cover"><img src="e-post-chaos.png" alt="E-POST CHAOS"></div><div id="content"></div></main>
<footer>E-POST CHAOS · 2.1.0 &nbsp; / &nbsp; Ralf Krümmel &nbsp; · &nbsp; <a href="{repo}">GitHub ↗</a></footer>
</body></html>''',encoding='utf8')
