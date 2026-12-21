"""Localized handbook output. Catalogs contain source -> destination pairs.
Line fitting works on glyph widths. Windows Uniscribe supplies bidirectional levels.
"""
import ctypes as C
from functools import lru_cache
import json,re,unicodedata as U
from pathlib import Path
from reportlab.pdfbase import pdfmetrics as fm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.utils import simpleSplit

LOCALES='de-DE en-GB en-US fr-FR es-ES it-IT pt-PT pt-BR nl-NL pl-PL cs-CZ tr-TR uk-UA ru-RU sv-SE da-DK ja-JP zh-CN ko-KR ar-SA'.split()
ROOT=Path(__file__).resolve().parents[1]
CJK={'zh-CN':'msyh.ttc','ja-JP':'YuGothR.ttc','ko-KR':'malgun.ttf'}
class Catalog:
 def __init__(self,args):
  self.args=args
  self.locale=args.locale
  self.mapping={}
  self.missing=set()
  self.used={}
  if not args.extract and self.locale!='de-DE':
   p=args.translations or ROOT/'Sprachen'/f'{self.locale}.json'
   self.mapping=json.loads(p.read_text('utf-8-sig'))
   if not isinstance(self.mapping,dict):raise ValueError(f'Expected object in {p}')
 def __call__(self,s):
  s=str(s)
  if not any(ch.isalpha() for ch in s):return s
  v=s
  if self.locale!='de-DE' and not self.args.extract:
   v=self.mapping.get(s)
   if not isinstance(v,str) or not v.strip() or '\ufffd' in v:
    self.missing.add(s)
    v=s
  self.used[s]=v
  return v
 def fonts(self):
  if self.locale in CJK:
   fm.registerFont(TTFont('East'+self.locale,'C:/Windows/Fonts/'+CJK[self.locale]))
  fm.registerFont(TTFont('Symbols','C:/Windows/Fonts/seguisym.ttf'))
 def choose(self,s,f):
  if self.locale in CJK and any(ord(c)>=0x3000 for c in s):f='East'+self.locale
  if self.locale=='ar-SA' and arabic(s):f='R' if f=='R' else 'B'
  for variant in (f,'R','Symbols'):
   widths=fm.getFont(variant).face.charWidths
   if all(ord(c) in widths or c.isspace() for c in s):return variant
  return f
 def wrap(self,s,f,z,w):
  if self.locale not in CJK and self.locale!='ar-SA':
   lines=simpleSplit(s,f,z,w)
   if all(fm.stringWidth(line,f,z)<=w for line in lines):return lines
  out=[]
  for para in s.splitlines():
   line=''
   for word in re.findall(r'[\u3000-\u9fff\uf900-\ufaff\uff00-\uffef]|[^\s\u3000-\u9fff\uf900-\ufaff\uff00-\uffef]+|\s+',para):
    if fm.stringWidth(visual(line+word),f,z)>w and line.strip():
     out.append(line.rstrip());line=''
    if fm.stringWidth(visual(word),f,z)>w:
     for c in word:
      if fm.stringWidth(visual(line+c),f,z)>w and line:
       out.append(line);line=''
      line+=c
    elif line or word.strip():line+=word
   if line.strip():out.append(line.rstrip())
  return out

arabic=re.compile('[\u0600-\u06ff]').search
# Contextual glyphs from Unicode compatibility decompositions. Combining marks
# stay attached to their base when Windows reorders mixed Arabic and Latin runs.
forms={}
for n in range(0xfb50,0xff00):
 d=U.decomposition(chr(n)).split()
 if len(d)==2 and d[0] in ('<initial>','<medial>','<isolated>','<final>'):
  forms.setdefault(chr(int(d[1],16)),{})[d[0][1:-1]]=chr(n)
forms['ـ']={k:'ـ' for k in ('initial','medial','isolated','final')}
class Item(C.Structure):
 _fields_=[('start',C.c_int),('script',C.c_ushort),('flags',C.c_ushort)]
@lru_cache(maxsize=16384)
def visual(text):
 if not arabic(text):return text
 chars=[]
 for c in text:
  if U.combining(c) and chars:chars[-1]+=c
  else:chars.append(c)
 glyphs=[]
 for i,cl in enumerate(chars):
  c=cl[0];variants=forms.get(c,{})
  prev=i>0 and 'initial' in forms.get(chars[i-1][0],{}) and 'final' in variants
  nex=i+1<len(chars) and 'final' in forms.get(chars[i+1][0],{}) and 'initial' in variants
  form=('medial' if nex else 'final') if prev else ('initial' if nex else 'isolated')
  glyphs.append(variants.get(form,c)+cl[1:])
 src=''.join(c[0] for c in chars)
 if any(ord(c)>65535 for c in src):raise ValueError('Supplementary character in Arabic text')
 n=len(chars);items=(Item*(n+2))();count=C.c_int();base=C.c_ushort(1)
 usp=C.windll.usp10
 if usp.ScriptItemize(C.c_wchar_p(src),n,n+2,C.byref(C.c_uint(0)),C.byref(base),items,C.byref(count))!=0:
  raise ValueError('ScriptItemize')
 levels=(C.c_ubyte*n)();order=(C.c_int*n)()
 for i in range(count.value):
  for j in range(items[i].start,items[i+1].start):levels[j]=items[i].flags&31
 if usp.ScriptLayout(n,levels,order,None)!=0:raise ValueError('ScriptLayout')
 mirror=str.maketrans('()<>[]{}',')(><][}{')
 return ''.join(glyphs[j].translate(mirror) if levels[j]%2 else glyphs[j] for j in order)
