"""Produce i18Token text catalogs from the human-readable offline dictionaries."""
from pathlib import Path
import json,sys
ROOT=Path(__file__).resolve().parents[1]
LANGS="de-DE en-GB en-US fr-FR es-ES it-IT pt-PT pt-BR nl-NL pl-PL cs-CZ tr-TR uk-UA ru-RU sv-SE da-DK ja-JP zh-CN ko-KR ar-SA".split()
def token(s):
 h=14695981039346656037
 for b in s.encode():h=(h^b)*1099511628211 & 0xffffffffffffffff
 return f'{h:016x}'
def esc(s):
 if not s.strip() or '\0' in s:raise ValueError(repr(s))
 s=s.replace('\\','\\\\').replace('\t','\\t').replace('\n','\\n').replace('\r','\\r').replace('@','@@').replace('%','%%')
 return r'\s'*(len(s)-len(s.lstrip(' ')))+s.strip(' ')+r'\s'*(len(s)-len(s.rstrip(' ')))
def read(p):return json.loads(p.read_text('utf-8-sig'))
def build(locale):
 folder=ROOT/'Sprachen'
 m=read(folder/(locale+'.json'))
 if locale!='de-DE':
  keys=read(folder/'de-DE.json').keys()
  if m.keys()!=keys:raise ValueError('Key mismatch: '+locale)
 lines=['@meta locale='+locale]
 ids=set()
 for k,v in sorted(m.items()):
  id=token(k)
  if id in ids:raise ValueError(k)
  ids.add(id)
  lines.append(id+': '+esc(v))
 (folder/(locale+'.txt')).write_bytes(('\n'.join(lines)+'\n').encode())
 print(locale,len(m),flush=True)
if __name__=='__main__':
 for locale in sys.argv[1:] or LANGS:build(locale)
