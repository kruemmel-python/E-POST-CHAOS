"""Verify JSON, engine catalogs and manual inputs, or make isolated long-text test data."""
from pathlib import Path
import argparse, csv, json, re, sys
root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'Lokalisierung'))
from katalog import LANGS, token, esc, read
parser=argparse.ArgumentParser()
parser.add_argument('--report',type=Path,required=True)
parser.add_argument('--pseudo',type=Path)
opts=parser.parse_args()
source=root/'Sprachen'
de=read(source/'de-DE.json')
hand=read(root/'Handbuch/segmente.json')
assert len(hand)==len(set(hand)) and not set(hand)-de.keys()
jobs=re.findall(r'^\s*\{"([^"]+)","([^"]+)","([^"]+)","([^"]+)",0x',(root/'figuren.hpp').read_text('utf8'),re.M)
rules=re.findall(r'"([^"]+)"',(root/'regeln.hpp').read_text('utf8').split('rules[]={')[1].split('};')[0])
assert len(jobs)==len(rules)==100
assert len(set(map(token,de)))==len(de)
def checkfiles(text):
 return sorted(re.findall(r'(?:\b[A-Za-z0-9_-]+\.(?:exe|dll|pdf|txt|epmod|ps1)|alle_tanzen|chef_urlaub|rita_wutmodus|EPOST_BOOK_3|TATARUS-1[45]0)\b',text))
def pseudo(s):
 return '［'+s+' '+'·'*max(1,len(s)//2)+'］'
if opts.pseudo:
 if opts.pseudo.resolve().is_relative_to(root):raise ValueError('Use an isolated test directory')
 dest=opts.pseudo/'Sprachen'
 dest.mkdir(parents=True,exist_ok=True)
 with (dest/'fr-FR.txt').open('x',encoding='utf8') as fp:
  fp.write('@meta locale=fr-FR\n')
  for k in sorted(de):fp.write(f'{token(k)}: {esc(pseudo(k))}\n')
failures=[]
with opts.report.open('w',encoding='utf8',newline='') as f:
 out=csv.writer(f,delimiter=';')
 out.writerow(['locale','keys','book','modes','staff','identical','errors'])
 for lang in LANGS:
  m=read(source/(lang+'.json'))
  def error(what,key):failures.append((lang,what,key))
  n=len(failures)
  if m.keys()!=de.keys():error('key set',lang)
  expected='@meta locale='+lang+'\n'+''.join(token(k)+': '+esc(m[k])+'\n' for k in sorted(m))
  if (source/(lang+'.txt')).read_text('utf8')!=expected:error('catalog outdated',lang)
  for s in hand:
   if not m.get(s,'').strip():error('book',s)
   if checkfiles(s)!=checkfiles(m.get(s,'')):error('filename or command',s)
  for s in set(rules+[v for role in jobs for v in role[1:]]):
   if not m.get(s,'').strip():error('game',s)
  for k in ['ENTER','TAB']:
   if m[k]!=k:error('key label',k)
  out.writerow([lang,len(m),len(hand),len(rules),len(jobs),sum(k==v for k,v in m.items()),len(failures)-n])
for row in failures:print(*row)
print('catalogs',len(LANGS),'errors',len(failures))
sys.exit(bool(failures))
