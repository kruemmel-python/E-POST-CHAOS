"""Render and check a PDF containing every supported writing system."""
from lokal import *
from reportlab.pdfgen import canvas
from pypdf import PdfReader
from types import SimpleNamespace
import sys
examples=[
 'Spielanleitung für die Büroschicht','Choose your favourite character','Choose your favorite character',
 'Sélectionnez votre équipe','Elige a tu personaje','Scegli il tuo personaggio',
 'Selecione a sua personagem','Selecione seu personagem','Kies je personage',
 'Wybierz swoją postać','Vyberte si svou postavu','Karakterinizi seçin',
 'Виберіть свого персонажа','Выберите своего персонажа','Välj din figur','Vælg din figur',
 'キャラクターを選択してください','请选择你的角色','캐릭터를 선택하세요','اختر شخصيتك (F6) للبدء'
]
def probe(path):
 for f,file in [('R','segoeui.ttf'),('B','segoeuib.ttf')]:
  fm.registerFont(TTFont(f,'C:/Windows/Fonts/'+file))
 assert len(examples)==len(LOCALES)
 c=canvas.Canvas(str(path),pagesize=(490,700))
 for i,(tag,line) in enumerate(zip(LOCALES,examples)):
  cat=Catalog(SimpleNamespace(locale=tag,extract=True))
  cat.fonts()
  font=cat.choose(line,'R')
  lines=cat.wrap(line,font,14,310)
  assert len(lines)==1 and lines[0]==line
  assert len(cat.wrap(line*8,font,14,150))>1
  display=visual(line)
  assert all(ord(ch) in fm.getFont(font).face.charWidths for ch in display),(tag,font,display)
  c.setFont('B',12);c.drawString(22,660-i*33,tag)
  c.setFont(font,14)
  if tag=='ar-SA':
   assert display.startswith('ﺀ') and '(F6)' in display
   c.drawRightString(454,660-i*33,display)
  else:c.drawString(94,660-i*33,display)
 c.save()
 text=PdfReader(path).pages[0].extract_text()
 for tag in LOCALES:assert tag in text,tag
 assert '\ufffd' not in text
 print('20 Sprachen, Umbruch und Glyphen geprüft.')
if __name__=='__main__':probe(Path(sys.argv[1]))
