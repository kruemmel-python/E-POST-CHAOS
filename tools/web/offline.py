from pathlib import Path
import sys,os,ctypes,functools,time,json,re
root=Path(os.environ['EPC_MT_ROOT'])
ct=Path(os.environ.get('EPC_CT2',Path(os.environ.get('LOCALAPPDATA',''))/'Programs/Python/Python312/Lib/site-packages/ctranslate2'))
sys.path[:0]=[str(root/'tools'),str(ct)]
handle=os.add_dll_directory(str(ct)) if os.name=='nt' and ct.exists() else None
try: import _ext as engine
except ImportError: import ctranslate2 as engine
import sentencepiece as spm
class Model:
 def __init__(self,id):
  path=root/'models'/id
  self.t=engine.Translator(str(path/'model'),device='cpu',compute_type='int8',intra_threads=2,inter_threads=1)
  self.sp=None
  if (path/'sentencepiece.model').exists():
   self.sp=spm.SentencePieceProcessor(model_file=str(path/'sentencepiece.model'))
  else:self.bpe={tuple(p.split()):i for i,p in enumerate((path/'bpe.model').read_text('utf8').splitlines()[1:])}
 @functools.lru_cache(maxsize=50000)
 def cut(self,w):
  if len(w)<=1:return w
  a=list(w);a[-1]+='</w>'
  while len(a)>1:
   pair=min(zip(a,a[1:]),key=lambda k:self.bpe.get(k,1000000000))
   if pair not in self.bpe:break
   b=[];j=0
   while j<len(a):
    if tuple(a[j:j+2])==pair:b.append(''.join(pair));j+=2
    else:b.append(a[j]);j+=1
   a=b
  return '@@ '.join(a).removesuffix('</w>')
 def enc(self,s):
  if self.sp:return self.sp.encode(s,out_type=str)
  return ' '.join(map(self.cut,re.findall(r"\w+|[^\w\s]",s))).split()
 def dec(self,t):
  if self.sp:return ''.join(t).replace('▁',' ').strip()
  return re.sub(r'\s+([,.!?])',r'\1',' '.join(t).replace('@@ ','')).strip()
 def run(self,src):
  seq=[self.enc(s) for s in src]
  res=self.t.translate_batch(seq,beam_size=1,max_batch_size=512,batch_type='tokens',max_input_length=1024,max_decoding_length=min(1000,int(max(map(len,seq))*2.5+12),),disable_unk=False,replace_unknowns=True,repetition_penalty=1.04)
  return [self.dec(r.hypotheses[0]) for r in res]
