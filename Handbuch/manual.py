from pathlib import Path
from math import sin,cos,pi
from reportlab.pdfgen import canvas
from reportlab import rl_config
rl_config.useA85=0
from reportlab.pdfbase import pdfmetrics as fm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor
import re
import argparse,json
from lokal import Catalog,LOCALES,visual,arabic,ROOT
parser=argparse.ArgumentParser()
parser.add_argument('--locale',choices=LOCALES,default='de-DE')
parser.add_argument('--translations',type=Path)
parser.add_argument('--output',type=Path)
parser.add_argument('--art',type=Path)
parser.add_argument('--extract',action='store_true')
parser.add_argument('--draft',action='store_true',help='allow missing source texts for local review only')
args=parser.parse_args()
root=ROOT
local=Catalog(args)
art=args.art or root/'tmp/pdfs/art'
outdir=args.output or root/'output/pdf'
if args.locale!='de-DE':
 if not args.art:art=root/'tmp/pdfs'/args.locale/'art'
 if not args.output:outdir/=args.locale
out=outdir/'Spielanleitung.pdf'
if not args.extract:out.parent.mkdir(exist_ok=True,parents=True)
local.fonts()
unmapped=set()
outline_titles=[]
for font,name in zip('TBHIMR',['impact','segoeuib','seguibl','segoeuiz','consolab','segoeui']):
 fm.registerFont(TTFont(font,'C:/Windows/Fonts/'+name+'.ttf'))
W,H=480,679
c=canvas.Canvas(str(out),pagesize=(W,H),pageCompression=1,lang=args.locale)
c.setTitle(local('E-POST CHAOS | Spielanleitung 2.0.0'))
c.setAuthor('Ralf Krümmel')
c.setSubject(local('Feierabend oder Eskalation! • Windows x64'))
c.setViewerPreference('DisplayDocTitle','true')
c.setLineJoin(1)
K='#15172F';Y='#FFD323';A='#FF453C';P='#FFFBEE';G='#39EBCE';B='#333958';L='#DCE1ED';D='#A9212E';white='#FFFFFF'
def fill(q):c.setFillColor(HexColor(q))
def box(x,y,w,h,q):
 fill(q);c.rect(x,H-y-h,w,h,fill=1,stroke=0)
def poly(a,q):
 fill(q);path=c.beginPath();path.moveTo(a[0][0],H-a[0][1])
 for x,y in a[1:]:path.lineTo(x,H-y)
 path.close();c.drawPath(path,stroke=0,fill=1)
def sl(x,y,w,h,q,d=8):poly([(x+d,y),(x+w+d,y),(x+w,y+h),(x,y+h)],q)
def dot(x,y,r,q):
 fill(q);c.circle(x,H-y,r,fill=1,stroke=0)
def txt(s,x,y,size=12,f='B',q=K,w=None,align='l',raw=False):
 s=str(s) if raw else local(s)
 if args.extract:return
 s=s.replace('\n',' ').replace('\r','')
 rtl=bool(arabic(s))
 f=local.choose(s,f)
 s=visual(s)
 chunks=[]
 for ch in s:
  glyph=f if ord(ch) in fm.getFont(f).face.charWidths else local.choose(ch,f)
  if ord(ch) not in fm.getFont(glyph).face.charWidths and not ch.isspace():unmapped.add(ch)
  if chunks and chunks[-1][0]==glyph:chunks[-1][1]+=ch
  else:chunks.append([glyph,ch])
 wide=sum(fm.stringWidth(v,k,size) for k,v in chunks)
 explicit_width=w is not None
 if not w and args.locale!='de-DE':
  w=min(W-x,x)*2 if align=='c' else x if align=='r' else W-x
 if w and wide>w:
  if wide>w*1.14:print(n,'shrink',s,round(w/wide,2))
  size*=w/wide;wide=w
 if rtl and explicit_width and w and align=='l':x+=w-wide
 x-={'l':0,'r':wide,'c':wide/2}[align]
 fill(q)
 for k,v in chunks:
  c.setFont(k,size);c.drawString(x,H-y-size*.82,v)
  x+=fm.stringWidth(v,k,size)
def body(s,x,y,w,z=12,f='R',q=K,lines=0):
 s=local(s)
 if args.extract:return y
 f=local.choose(s,f)
 a=local.wrap(s,f,z,w)
 while lines and len(a)>lines and z>6:
  z-=.25;a=local.wrap(s,f,z,w)
 if lines and len(a)>lines:raise ValueError((n,'overflow',len(a),lines,s))
 for j,line in enumerate(a):txt(line,x,y+j*z*1.32,z,f,q,w,raw=True)
 return y+len(a)*z*1.32
def link(i,x,y,w,h):c.linkRect('','p%d'%i,(x,H-y-h,x+w,H-y),relative=1,thickness=0)
def image(key,x,y,w,h=None,region=None,flip=False):
 if args.extract:return
 if h==None:h=w*836/900
 c.saveState()
 path=c.beginPath();path.rect(x,H-y-h,w,h);c.clipPath(path,stroke=0)
 if flip:c.translate(2*x+w,0);c.scale(-1,1)
 if region:
  a,b,r,t=region;s=max(w/r,h/t)
  x+=(w-r*s)/2-a*s;y+=(h-t*s)/2-b*s;w,h=1280*s,720*s
 c.drawImage(str(art/(key+'.png')),x,H-y-h,w,h,mask='auto')
 c.restoreState()
def shot(key,x=27,y=105,w=426,h=None,region=None):
 if h==None:h=w*9/16
 box(x+2,y+3,w+3,h+3,B);box(x-2,y-2,w+4,h+4,K);image(key,x,y,w,h,region)
def rays(x,y,color):
 for i in range(24):
  a=i*pi/12
  poly([(x,y),(x+880*cos(a),y+880*sin(a)),(x+880*cos(a+.135),y+880*sin(a+.135))],color)
def dots(x,y,q):
 for i in range(14):
  for j in range(6):dot(x+8*i,y+8*j,max(.25,2.1-.12*i-.18*j),q)
def mark(i,x,y,q=Y):
 dot(x,y,13,K);dot(x,y,10.5,q);txt(i,x,y-6,14,'H',K,20,'c')
def row(i,y,title,desc,lines=2,x=28,w=424):
 mark(i,x+11,y+10);txt(title,x+36,y,16,'H',K,w-36);body(desc,x+36,y+23,w-36,11.8,'R',K,lines)
def note(s,top=561,h=62,cap='SCHICHTTIPP'):
 box(24,top,432,h,K);box(24,top,6,h,Y);txt(cap,41,top+8,11,'H',Y)
 body(s,41,top+24,395,11.4,'B',P,int((h-23)/14.5))
def jump(s,i,x,y,w):
 if n==2 and y>=555:
  sl(x,y,w-6,29,K,6)
  txt(s,x+w/2,y+2,11,'H',P,w-15,'c')
  txt('%02d >'%i,x+w/2,y+16,10.5,'M',Y,w-14,'c')
  link(i,x,y,w,29)
  return
 sl(x,y,w-6,27,K,6);txt(s,x+11,y+7,11,'H',P,w-54);txt('%02d >'%i,x+w-10,y+6,13,'M',Y,None,'r');link(i,x,y,w,27)
n=0
def page(ch,title,tag='',dark=False):
 global n
 if n:c.showPage()
 n+=1;outline_titles.append('%02d  %s'%(n,local(title)));c.bookmarkPage('p%d'%n);c.addOutlineEntry(outline_titles[-1],'p%d'%n,0)
 bg=K if dark else P;ink=P if dark else K
 box(0,0,W,H,bg)
 if n==1:return
 box(0,0,W,7,Y);sl(-12,7,215,24,Y);txt(ch.upper(),25,12,11,'H',K,171)
 sl(211,8,56,20,Y,5);txt('FINDEN',241,13,10,'H',K,None,'c');link(355,210,8,62,24)
 if 181<=n<=196 or 251<=n<=270:
  dest=441+(64+n-181 if n<=196 else 80+n-251)
  txt('PERSONALAKTE   /   '+str(dest)+' >',454,12,11,'H',D,None,'r');link(dest,280,8,178,24)
 elif n in (25,26,27):
  txt('KRVN   /   699  >',454,13,10,'H',D,None,'r');link(699,282,8,178,24)
 elif n>=699:
  txt('KRVN   /   699  >',454,13,10,'H',D,None,'r');link(699,282,8,178,24)
 elif n>=676:
  txt('MITTWOCH   /   676  >',454,13,10,'H',D,None,'r');link(676,282,8,178,24)
 elif n>658:
  txt('AUFBAUKURS   /   658  >',454,13,10,'H',D,None,'r');link(658,282,8,178,24)
 elif n in (33,35,36,39) or n>643:
  txt('KAMPFTUTORIAL   /   643  >',454,13,10,'H',D,None,'r');link(643,282,8,178,24)
 elif n!=225:txt('E-POST CHAOS   /   2.0.0',454,13,10.5,'M',ink,None,'r')
 txt(title.upper(),25,43,38,'T',ink,428)
 if tag:txt(tag,27,84,11.2,'I',G if dark else D,428)
 box(24,640,432,1.3,ink)
 txt('INHALT',26,651,10,'H',ink);link(2,20,643,70,30)
 if n>2:txt('<  ZURÜCK',130,651,10,'B',ink);link(n-1,116,643,90,30)
 if n<710:txt('WEITER  >',266,651,10,'B',ink);link(n+1,254,643,90,30)
 sl(396,642,52,37,Y);txt('%02d'%n,425,648,19,'T',K,None,'c')
def word(s,x,y,z,q):
 for off,col in ((-5,K),(0,q)):
  c.setLineWidth(6);c.setStrokeColor(HexColor(K));fill(col)
  a=c.beginText(x,y+off);a.setFont('T',z);a.setTextRenderMode(2);a.textOut(s);c.drawText(a)
  c.setFont('T',z);c.drawString(x,y+off,s)
page('','Spielanleitung')
box(0,0,480,679,Y);rays(244,357,'#FFB91B');dots(5,9,'#DC8512');dots(369,517,'#CD7416')
sl(24,18,202,26,K);txt('WINDOWS   /   VERSION 2.0.0',128,25,11,'H',Y,None,'c')
sl(246,18,201,26,K);txt('SUCHEN & REGISTER   >',351,25,11,'H',P,None,'c')
c.saveState();c.translate(21,H-142);c.rotate(3)
z=423/fm.stringWidth('E-POST CHAOS','T',1)
word('E-POST',0,0,z,P);word('CHAOS',fm.stringWidth('E-POST ','T',z),0,z,A);c.restoreState()
sl(54,158,366,29,K);txt('FEIERABEND ODER ESKALATION!',240,163,17,'I',P,None,'c')
image('f1',-12,200,192);image('f2',299,204,192,flip=True)
image('a0',-1,372,157);image('a7',316,368,161,flip=True)
image('f10',86,255,318)
poly([(0,561),(480,517),(480,679),(0,679)],K)
c.saveState();c.translate(28,H-632);c.rotate(5);txt('SPIELANLEITUNG',0,H-52,60,'T',P,426);c.restoreState()
txt('100 FIGUREN    /    100 MODI    /    1 FEIERABEND',240,644,13,'H',Y,None,'c')
link(2,0,48,W,H-48);link(355,246,14,212,34)
page('Willkommen','Der Schichtplan','Spring direkt zu einem Thema. Mit INHALT kommst du hierher zurück.')
for i,(num,name) in enumerate([(3,'Schnellstart'),(4,'Plätze & Figuren'),(5,'Kampfanzeige'),(6,'Tastatur'),(7,'Gamepad'),(8,'Nahkampf'),(9,'Rettung & Finale'),(10,'Team im Porträt'),(15,'Ralf & seine Mäuse'),(16,'Gegenstände'),(17,'Arenen'),(19,'Regeln & Ereignisse'),(20,'Mehrspielermodi'),(21,'Solo & Computer'),(22,'Karriere'),(23,'Chefvisite'),(24,'Werkstatt'),(25,'Raum eröffnen'),(26,'Online beitreten'),(27,'Sprachchat'),(28,'Stempel & Replay'),(29,'Hilfe'),(30,'Entwickler'),(31,'Forschung'),(32,'Übungsplan'),(33,'Tasten belegen'),(34,'Einstellungen'),(35,'Personalakten'),(39,'Tastenspiegel'),(40,'Die Zentrale')]):
 x=25+(i//15)*219;y=113+(i%15)*29
 jump(name,num,x,y,207)

jump('Firma',52,26,555,105);jump('Studio',74,141,555,94);jump('Nacht',116,242,555,84);jump('Konzern',611,333,555,61)
jump('Grundkurs',643,26,588,88);jump('Aufbaukurs',658,116,588,88);jump('Mittwoch',676,206,588,88);jump('Register',355,296,588,78);jump('KRVN',699,376,588,80);jump('2.0.0',705,397,555,58)
page('01   /   Schichtbeginn','Die erste Runde','In unter einer Minute vom Desktop ans Förderband.')
shot('hud',y=115)
row(1,379,'Alles auspacken','Entpacke das gesamte Archiv in einen Ordner. Lass alle DLLs dort liegen und starte EPostChaos.exe.')
row(2,445,'Schnellspiel und Enter','Du spielst Kaffee-Klaus gegen Torsten. Beide haben drei Leben. Mit A und D läufst du, mit W springst du.')
row(3,511,'Torsten rausbefördern','Triff ihn mit F. Je mehr Stress er hat, desto weiter fliegt er. Setze mit G zum Sprint an, sobald er nahe am Rand steht.')
jump('Kampftutorial',643,25,592,208);jump('Lieber zuschauen? F6',21,245,592,208)
jump('Suchen & Register',355,294,588,162)
page('01   /   Schichtbeginn','Wer spielt mit?','Vier Plätze, 100 Figuren. Eine gemeinsame Tastatur reicht für zwei.')
shot('ralf',y=115)
for i,x,y in [(1,294,257),(2,150,472),(3,893,599),(4,784,685)]:mark(i,27+x*.333,115+y*.333)
row(1,378,'Platz anwählen','Wechsle mit Links und Rechts zwischen P1 bis P4. Die helle Umrandung verrät, welcher Platz gerade ausgewählt ist.')
row(2,442,'Steuerung zuweisen','Drücke die Leertaste oder klicke auf die Pfeile im Gerätefeld. Für zwei wählt ihr bei P2 „Tastatur 2“. „Aus“ lässt den Platz frei.')
row(3,506,'Figur aussuchen','Nutze Oben und Unten oder klicke auf ein kleines Porträt. Ralf ist die elfte Figur. Für vier Personen auch P3 und P4 besetzen.')
row(4,570,'Einsteigen','F2 öffnet die Regeln. Bestätige mit Enter. Im Schichtplan startet Enter die Runde, F6 lässt den Computer spielen.')
jump('Suchen & Register',355,294,588,162)
page('01   /   Schichtbeginn','Lies den Kampf','100 % Stress? Noch lange kein Grund zum Ausstempeln.')
shot('hud',y=114)
shot('hud',89,377,302,86,(337,621,300,88))
for i,x,y in [(1,144,431),(2,331,425),(3,371,398),(4,234,451)]:mark(i,x,y)
for j,(a,b) in enumerate([('Leben','Zwei Briefe bleiben Klaus. Erst beim Rausfliegen verliert er einen.'),('Stress','42 % bedeuten mehr Rückstoß. Auch über 100 % spielst du weiter.'),('Bereit','Punkt in deiner Farbe sichtbar? Dein Angriff ist wieder bereit.'),('Finale','Treffer füllen die gelbe Leiste. Ist sie voll, drücke Spezial.')]):
 x=26+j%2*222;y=483+j//2*77;mark(j+1,x+12,y+9);txt(a,x+32,y,15,'H');body(b,x,y+24,203,11.2,'R',K,3)
def key(s,x,y,q=Y,w=36):
 box(x,y+3,w,32,K);box(x+1.5,y+1.5,w-3,28,q);txt(s,x+w/2,y+7,17,'H',K,w-6,'c')
page('02   /   Steuerung','Eine Tastatur für zwei','Standardtasten. Mit F12 änderst du die Belegung. Mehr dazu auf Seite 33.')
moves=['Laufen','Springen','Angreifen','Spezial','Aufladen','Blocken']
for j,keys in enumerate([['A   D','W','F','G','H','S'],['<   >','Oben','K','L','J','Unten']]):
 x=25+j*220;q=[Y,G][j]
 box(x,117,210,356,K);sl(x,117,149,32,q)
 txt('TASTATUR '+str(j+1),x+14,124,16,'H')
 for i,k in enumerate(keys):
  y=165+i*51;key(k,x+13,y,q,69);txt(moves[i],x+94,y+6,15,'B',P)
image('a0',300,474,142)
txt('PFEILE FÜR P2',26,495,22,'T')
body('Auf Tastatur 2 läufst du mit der linken und rechten Pfeiltaste. Oben springt, Unten blockt.',26,528,265,12,'R',K,3)
body('Fehlen Eingaben bei gleichzeitigen Aktionen? Probiert ein Gamepad für den zweiten Platz.',26,583,275,11.3,'B',D,3)
page('02   /   Steuerung','Mit dem Gamepad','Die Zeichnung zeigt die Tastenpositionen eines Xbox-Controllers.')
box(24,118,432,246,B)
for x in [130,350]:
 box(x-36,138,72,37,K)
 dot(x,231,76,K);dot(x+(-23 if x==130 else 23),292,46,K)
box(127,158,228,124,K)
for x,y in [(131,215),(273,269)]:
 dot(x,y,29,B);dot(x,y,22,L);dot(x,y,17,B)
box(153,263,51,16,L);box(171,245,16,52,L)
for k,x,y,q in [('X',320,214,'#62C5FF'),('Y',351,185,Y),('A',351,243,G),('B',382,214,'#FF786A')]:
 dot(x,y,15,q);txt(k,x,y-9,17,'H',K,None,'c')
txt('RB',350,141,14,'H',Y,None,'c');txt('LB',130,141,14,'H',P,None,'c')
txt('START',237,201,11,'H',Y,None,'c')
txt('LAUFEN',129,211,8.5,'H',P,None,'c');txt('LAUFEN',178,265,9,'H',K,None,'c')
for j,(k,s) in enumerate([('A','Springen'),('X','Angreifen'),('Y','Spezial'),('B','Blocken'),('RB','Aufladen'),('Start','Pause')]):
 x=27+j%2*222;y=386+j//2*49
 key(k,x,y,G,57);txt(s,x+70,y+6,15,'B')
note('Steuerkreuz zum Auswählen, X zum Gerätewechsel, A zum Starten. Mit LB oder RB blätterst du im Menü. B geht zurück.',551,72,'IM SCHICHTPLAN')
page('02   /   Steuerung','Ganz nah dran','Pausenregel Nummer eins. Wer dauernd blockt, braucht eine Auszeit.')
for j,(keypic,a,b,region) in enumerate([
 ('hit','F   /   Schlag','Schau zum Gegner. Der kurze Schlag trifft vor dir. Bleib dran, solange der Gegner noch auf der Bühne steht.',(440,314,356,264)),
 ('guard','S   /   Block','Halte S am Boden. Löse den Block zwischen Angriffen, bevor sich deine Figur erschöpft.',(391,308,356,264)),
 ('charge','H   /   Ladeschlag','Halte H und lass im richtigen Moment los. Bei voller Ladung schlägst du automatisch zu.',(391,308,356,264)),
 ('throw','S + F   /   Wurf','Steh am Boden dicht vor dem Ziel. Block und Angriff werfen es hinter dich, auch wenn es selbst blockt.',(391,308,356,264))]):
 x=26+j%2*220;y=118+j//2*256;shot(keypic,x,y,205,142,region)
 txt(a,x,y+155,17,'H',K,205);body(b,x,y+181,205,11.4,'R',K,5)
page('02   /   Steuerung','Zurück auf die Bühne','Rettung geht vor. Selbst dann, wenn dein Finale schon bereit ist.')
for j,(a,b) in enumerate([('edge','1   /   Neben der Kante'),('back','2   /   Zur Mitte')]):
 x=27+j*220;shot(a,x,118,205,141,(0,245,484,333));txt(b,x,272,15,'H')
body('Drücke W in der Luft ein zweites Mal. Reicht das nicht, drücke G neben der Bühne oder unterhalb des Bodens. Du schießt schräg nach oben zur Mitte. Nach der Landung ist die Rettung wieder verfügbar.',27,301,427,12,'R',K,4)
shot('final',27,390,212,151,(381,265,628,435))
txt('FINALE!',258,390,27,'T',D)
body('Fülle die gelbe Leiste durch Treffer. Sobald „FINALE!“ erscheint, drücke G auf der Bühne. Eine goldene Stempelkarte schaltet den Angriff ebenfalls frei.',258,429,192,11.7,'R',K,7)
note('Halte S und laufe für eine Rolle. Drücke auf einer oberen Plattform S und W zusammen, um nach unten durchzufallen.',564,62,'WEG HIER!')
source=(root/'figuren.hpp').read_text(encoding='utf-8-sig')
roles=re.findall(r'\{"([^"]+)","([^"]+)","([^"]+)","([^"]+)",0x(\w+),0x(\w+),(\d+),(\d+)\}',source)
finals=re.findall('"([^"]+)"',source.split('const string finals[]=')[1].split('};')[0])
tips=['Mit Anlauf quer über den Boden. Ziele zur Mitte, wenn du selbst am Rand stehst.',
 'Der Schraubenschlüssel wirbelt Gegner nach oben. Stell dich direkt unter ihr Sprungziel.',
 'Der Brief trifft auf dem Hin- und Rückweg. Bleib so stehen, dass beide Wege dein Ziel kreuzen.',
 'Die Welle dehnt sich um dich aus. Lass die anderen herankommen und triff beide Seiten.',
 'Der 404-Fehler bremst und sperrt kurz das Spezial. Nutze das Zeitfenster zum Nachsetzen.',
 'Der Mopp trägt dich schräg nach oben. Fang damit Gegner auf der nächsten Plattform ab.',
 'Das Paket fliegt im Bogen. Wirf etwas früher, damit es am Landeplatz des Gegners ankommt.',
 'Post für beide Seiten. Stell dich zwischen zwei Gegner und schick beide gleichzeitig in CC.',
 'Drei Tonerbälle fächern auseinander. Schieße auf springende Gegner, bevor sie landen.',
 'Du wechselst blitzschnell die Position und schlägst rückwärts zu. Starte kurz vor dem Gegner.']
def profile(i,y):
 a,b,s,v,q,shade,m,tempo=roles[i];q='#'+q;shade='#'+shade
 box(24,y,432,245,K);box(24,y,165,245,q)
 poly([(24,y+105),(189,y+44),(189,y+245),(24,y+245)],shade)
 for j in [0,1,2]:poly([(24,y+113+j*9),(189,y+48+j*9),(24,y+117+j*9)],P)
 image('f'+str(i),17,y+31,182)
 sl(31,y+10,47,24,K);txt('%02d'%(i+1),57,y+14,16,'T',P,None,'c')
 txt(a,203,y+10,32,'T',q,239);txt(b,204,y+44,11,'H',P)
 txt(s,204,y+71,16,'H',Y,238);body(tips[i],204,y+97,232,11.6,'R',P,5)
 txt('FINALE   /   '+finals[i],204,y+177,11.2,'H',q,235)
 advice=['Sprint nach vorn. Überspring ihn.','Wirbel nach oben. Geh auf Abstand.','Doppelbrief. Blocke auch den Rückflug.','Wachsender Ring. Rolle nach außen.','Zwei Störsignale. Spring darüber.','Salto nach oben. Weiche seitlich aus.','Fünf Pakete. Such die Lücke.','Zwei Expressbriefe. Spring rechtzeitig.','Fünf Strahlen. Halte den Block.','Sprung hinter dich. Blocke oder rolle.']
 txt(advice[i],204,y+195,10.4,'B',P,235)
 txt('„'+v+'“',204,y+218,10.2,'I',P,235)
 for j,(k,val,high) in enumerate([('TEMPO',tempo,400),('GEWICHT',m,130)]):
  yy=y+202+17*j;txt(k,34,yy,9,'H',P);box(88,yy+3,63,6,K);box(88,yy+3,int(val)/high*63,6,Y);txt(val,179,yy-1,11,'M',P,None,'r')
for j,title in enumerate(['Kaffee & Werkzeug','Post & Planung','Support & Sauberkeit','Pakete & Rundmails','Druck & Durchblick']):
 page('03   /   Team im Porträt',title,'Mehr Tempo hilft beim Laufen. Mehr Gewicht mindert den Rückstoß.')
 profile(j*2,115);profile(j*2+1,376)
page('03   /   Team im Porträt','Ralf Krümmel','11   /   DEVELOPER                              „Zwei Mäuse. Kein einziger Bug.“',True)
box(25,114,430,221,G);poly([(25,315),(455,129),(455,335),(25,335)],'#138C91')
image('f10',25,115,228);sl(229,135,202,36,K);txt('DOPPELKLICK',334,140,25,'T',Y,None,'c')
box(243,181,199,107,'#86F6DD')
body('Einmal G drücken genügt. Die beiden Mäuse fliegen gleichzeitig nach links und rechts. Auf dem Rückweg können sie erneut treffen.',252,188,183,12,'B',K,7)
txt('TEMPO 322   /   GEWICHT 101',252,300,11.6,'M',P,190)
shot('mice',26,350,428,132,(263,337,752,232))
txt('TATARUS!',27,505,25,'T',G)
body('Mit voller Leiste kündigt G TATARUS an. Nach 18 Schritten schießen beide Mäuse los. Bleib beim Rückflug in Bewegung. Gegner können beide Wege blocken.',27,542,424,12,'R',P,4)
jump('Zum Entwicklerprofil',30,28,599,230)
page('04   /   Ausstattung','Zehn kleine Helfer','Berühre das Symbol. In der Einarbeitung ruft I den nächsten Gegenstand.')
items=['Kaffee','Pausenbrot','Warnweste','Energy-Drink','Krankenschein','Megafon','Hubwagen','Stempelkarte','Papierstapel','Feuerlöscher']
effects=['Sieben Sekunden lang läufst du 50 % schneller.','Der Stress sinkt um 20 Prozentpunkte.','Schützt dich für 3,5 Sekunden vor Treffern.','Erlaubt vorübergehend einen dritten Sprung.','Der Stress sinkt um 40 Prozentpunkte.','Eine Schallwelle stößt Gegner in der Nähe weg.','Schiebt dich mit Schwung in Blickrichtung.','Löse innerhalb von zwölf Sekunden mit G dein Finale aus.','Verschickt Briefe nach links und rechts.','Katapultiert dich senkrecht in die Luft.']
for j,(a,b) in enumerate(zip(items,effects)):
 y=112+j*51
 box(24,y,432,48,white if j%2==0 else '#F6ECD4');image('i'+str(j),28,y-1,50,50)
 txt(a,86,y+4,15,'H');txt(b,86,y+25,11.5,'R',K,357)
maps=[('Kuvertierhalle','Alle sechs Sekunden kehrt das Förderband um. Die Pfeile verraten die Richtung. Lauf gegen das Band, um am Rand zu bleiben.'),
 ('Pausenraum','Die beiden Tische rollen seitlich. Spring ab, wenn der Abstand klein ist, und nutze den oberen Tisch als Zwischenstopp.'),
 ('Servernacht','Der Datenlift fährt auf und ab. Lass ihn zu dir kommen, wenn du den zweiten Sprung für die Flucht brauchst.'),
 ('Laderampe','Seitenwind verschiebt dich in der Luft. Beachte die Windanzeige und steuere beim Sprung früh dagegen.'),
 ('Drucksaal','Das Band läuft doppelt so schnell wie in der Halle. Wechsle auf die bewegliche Plattform, bevor du den Schlag lädst.'),
 ('Direktion','Der Konferenztisch bietet Platz für Sprünge über den Chef. Bleib beim roten Stempelsignal in Bewegung.')]
for j,title in enumerate(['Vom Band zum Server','Bis in die Chefetage']):
 page('04   /   Arenen',title,'F2   /   Arena wählen. Die Karriere gibt die Schauplätze vor.')
 for k in range(3):
  i=j*3+k;y=117+k*174;a,b=maps[i]
  shot('map'+str(i),26,y,257,146,(124,32,1032,586))
  txt('0'+str(i+1),301,y,13,'M',D);txt(a,300,y+21,21,'T',K,153)
  body(b,301,y+51,151,11,'R',K,7)
page('05   /   Spielregeln','Du machst die Regeln','F2   /   Mit Oben und Unten eine Zeile wählen. Links und Rechts ändern den Wert.')
shot('rules',y=115)
body('Wähle 1 bis 5 Leben oder 30 bis 180 Sekunden. Stelle KI, Gegenstände, Schwerkraft und Musik ein. Bei aktivem Chaos kann eines der vier klassischen Ereignisse den Anfang machen. Danach wechselt das Ereignis jedes Mal.',26,372,428,11.8,'R',K,4)
shot('paper',27,455,150,149,(280,102,514,511))
for j,(a,b) in enumerate([('Papierstau','Weiche fallenden Papierstapeln aus.'),('Schichtwechsel','Alle Aktiven tauschen die Positionen.'),('Überstunden','Alle erhalten 25 Prozentpunkte Stress.'),('Feierabendsprint','Du läufst vorübergehend 55 % schneller.')]):
 y=451+44*j;txt(a,195,y,13,'H');txt(b,195,y+19,11.3,'R',K,258)
page('05   /   Spielmodi','Alle an die Arbeit','Zu viert lost ihr bei Feierabend, Zeitvertrag und Portojagd die Startpunkte aus.')
shot('team',27,118,204);shot('coins',249,118,204)
for j,(a,b) in enumerate([('Feierabend','Wer zuletzt übrig ist, gewinnt. Nach deinem Aus zeigt dein Feld den K. o. und im Wechsel den Stress der übrigen Plätze.'),('Zeitvertrag','Ein K. o. bringt einen Punkt, ein eigener Absturz kostet einen. Bei Ablauf der Uhr zählt der höchste Punktestand.'),('Schichtduell','P1 und P3 bilden ein Team gegen P2 und P4. Eigene Treffer schaden den Kollegen im selben Team nicht.'),('Portojagd','Sammle bis zum Zeitende die meisten Marken. Pro Treffer verlierst du eine. Ein Absturz halbiert deinen Vorrat.'),('Chefvisite','Alle gegen den Produktionsleiter. Zerlegt gemeinsam den mechanischen Bürostuhl, bevor euch die Leben ausgehen.')]):
 row(j+1,258+j*66,a,b)
jump('Die Angriffe des Chefs',23,234,597,219)
page('05   /   Spielmodi','Allein oder nur KI','P1 übernimmt den Einsatz. Die übrigen Plätze pausieren in diesen vier Modi.')
shot('training',27,118,204);shot('target',249,118,204)
for j,(a,b) in enumerate([('Einarbeitung','Trainiere ohne Zeitlimit. T wechselt zwischen Dummy und KI, I ruft den nächsten Gegenstand und R beginnt von vorn.'),('Express-Check','Triff zehn rote Zielbriefe vor Ablauf der Zeit. Schau nach jedem Treffer gleich zur nächsten Plattform.'),('Karriere','Sechs Einsätze führen bis zur Chefetage. Deine Figur auf P1 bleibt dabei. Die Route findest du auf Seite 22.'),('Dauerschicht','Nach jedem Rauswurf kommt ein neuer Gegner. Versuche, fünf Kollegen in einem Durchgang zu besiegen.')]):
 row(j+1,255+j*65,a,b)
box(25,517,430,108,K);txt('F6   /   NUR COMPUTER',39,528,19,'T',Y)
body('Starte jeden der 100 Modi mit F6 im Schichtplan oder in den Regeln. Für vier Computer aktiviere vorher P3 und P4. Die Gerätebelegung bleibt erhalten. In der Einarbeitung kämpft der Partner sofort mit. Esc und dann Q beenden die Runde.',39,555,397,11.3,'B',P,4)
page('05   /   Spielmodi','Deine Karriere','Sechs Einsätze mit derselben Figur. Leg vor dem Start P1 fest.')
shot('tour',27,115,426,149,(0,150,1280,448))
for j,(a,b,f) in enumerate([('Probezeit','Besiege Alex im Pausenraum.',9),('Nachtschicht','Setz dich in der Servernacht gegen Ingo durch.',4),('Expressauftrag','Triff an der Laderampe zehn Briefe in 45 Sekunden.',2),('Doppelschicht','Lutz und Dieter haben im Drucksaal je ein Leben.',6),('Die Chefetage','Stefan in der Halle. F2 bietet die Ein-Leben-Variante.',3),('Letzte Abmahnung','Zerlege den Bürostuhl in der Direktion.',-1)]):
 y=282+j*45;mark(j+1,38,y+15);image('f'+str(f) if f>=0 else 'boss',60,y-4,46,42 if f>=0 else 34)
 txt(a,117,y-1,13.4,'H');txt(b,117,y+18,11.3,'R',K,336)
note('Dein Sieg speichert den nächsten Einsatz. Beim erneuten Start setzt Enter fort, R wiederholt und N löscht den Fortschritt für einen Neustart.',556,73,'NACH DEM EINSATZ')
page('05   /   Spielmodi','Chefvisite','Ein Bürostuhl mit sechs Armen. Und ausgerechnet heute ist Personalgespräch.')
image('boss',22,120,210,147);txt('ALLE AUF DEN STUHL!',241,133,21,'T',D,210)
body('Triff den Chef im Sprung. Solange er blinkt, ist er geschützt. Unter halber Energie warnt er kürzer. Er wechselt nach jedem Angriff.',242,169,208,12,'R',K,6)
for i,(a,b) in enumerate([('Stempel','Raus aus dem roten Streifen! Weiche zur Seite aus, sobald der Chef eine Position markiert.'),('Aktenregen','Die Ausrufezeichen kündigen Papierstapel an. Stell dich zwischen zwei markierte Spalten.'),('Bodenwelle','Zwei Wellen laufen auseinander. Spring darüber und greife beim Landen an.')]):
 y=294+i*111;shot('chief'+str(i),27,y,168);txt(a,214,y+1,18,'H')
 body(b,214,y+28,237,11.7,'R',K,4)
page('06   /   Eigene Arena','Die Werkstatt','F3   /   Drei Plattformen, ein fester Boden und reichlich Platz für Unfug.')
shot('build',y=115)
row(1,374,'Plattform auswählen','Die Leertaste schaltet zwischen den drei oberen Plattformen um. Die gelbe Fläche ist ausgewählt.')
row(2,439,'Grundriss verändern','Verschiebe die Plattform mit den Pfeiltasten. Q und E ändern die Breite, am Gamepad LB und RB. R setzt den Grundriss zurück.')
shot('own',27,516,185,104)
txt('3   /   Speichern',231,517,16,'H')
body('1–5 wählen den Platz. L lädt, N benennt um. Enter speichert. Überschreiben und Löschen mit Entf brauchen dein OK.',231,544,216,11.6,'R',K,5)
page('07   /   Online','Einen Raum eröffnen','F5   /   Der Host leitet die Runde. Bis zu 24 Zuschauer können dabei sein.')
shot('host',y=114)
row(1,370,'Plätze freimachen','Alle brauchen Version 2.0.0. Stelle freie Plätze ab P2 im Schichtplan auf „Aus“ oder „Computer“.')
row(2,432,'F5 drücken, dann H','Der Host muss im gemeinsamen Netz über IPv4 und TCP-Port 47931 erreichbar sein. Ein privates Relay ist optional.')
row(3,494,'Zugangsdaten privat teilen','Wähle die IPv4 mit Pfeil rechts. C kopiert die Einladung. Teile sie privat über einen vertrauten Kanal. Esc führt zurück.')
note('TLS 1.3 schützt den Raum. Nutzt LAN oder VPN. Die Einladung öffnet keine Routerports. Die Abbildung zeigt eine Beispieladresse.',560,70,'NETZWERK')
page('07   /   Online','Der Schicht beitreten','Für den ersten Beitritt wartet ihr am besten im Schichtplan.')
shot('join',y=115)
row(1,372,'F5 und Strg + V','Ziel vor Enter prüfen. Bei B mit IP und Code den Fingerabdruck separat vergleichen. Nur bei Gleichheit J drücken.')
row(2,434,'Figur wählen','Nutze Oben und Unten oder das Porträt. Als Gast spielst du immer mit Tastatur 1 oder dem ersten Gamepad, auch auf P2, P3 oder P4.')
row(3,496,'Auf den Host warten','Der Host wählt mit F2 die Regeln und startet mit Enter. Er steuert Pause und Revanche. Bei Solo und F6 schaust du als Gast zu.')
note('Mit F5 und „Verlassen“ steigst du aus. Im Kampf übernimmt die KI. Für die Rückkehr warte auf den Schichtplan. Der Host kann dort den Raum schließen.',561,70,'AUSSTEMPELN')
page('07   /   Online','Reden per Headset','F5   /   Raum- oder Teamkanal für die Spieler. Die Tribüne hat einen eigenen Sprachkanal.')
shot('chat',y=115)
row(1,370,'Headset einrichten','Wähle mit O dein Headset und Mikrofon aus (Seite 34). Halte zum Sprechen C oder LT. Mit F12 änderst du die Tasten.')
row(2,433,'Ohne Taste sprechen','Drücke im F5-Raum die 5 für Automatik. Der PC prüft den Ton lokal. „DU SENDEST“ zeigt die Übertragung an. Taste 6 ändert die Empfindlichkeit. Auch Geräusche können auslösen.',3)
row(3,507,'Stimmen regeln','F9 schaltet den Chat um. F10 regelt die Lautstärke. Ein Klick auf einen anderen Platz schaltet diese Stimme für dich stumm.',2)
note('Die Automatik gilt für diesen Raum. Stimmen und Spiel laufen über dieselbe TLS-Verbindung. Der Host verteilt die Stimmen.',571,60,'IM RAUM')
page('08   /   Nach der Runde','Stempel sammeln','F4   /   Der Stempelpass merkt sich deine besten Schichten auf diesem PC.')
shot('pass',y=115)
txt('NEUN ABZEICHEN',27,374,21,'T')
body('Hol dir den ersten Stempel für eine beendete Runde. Für „Multitalent“ spielst du mit elf verschiedenen Figuren. Reine Computerpartien zählen nicht. Der Stempelpass und die Werkstatt teilen sich eine Datei.',27,407,422,11.9,'R',K,4)
txt(r'%APPDATA%\KR\EPostChaos\Stempelpass.txt',27,479,12,'M',D)
shot('result',27,510,190)
txt('NOCH MAL!',236,509,20,'T')
body('R oder RB zeigt bis zu acht Sekunden in Zeitlupe. Esc beendet das Replay. Am Ergebnis startet Enter die Revanche und Esc führt zum Schichtplan.',236,540,214,11.2,'R',K,6)
page('08   /   Hilfe','Wenn es hakt','F1 öffnet die Spielhilfe. Die folgenden Handgriffe lösen häufige Probleme.')
for j,(a,b,keypic) in enumerate([
 ('Die EXE startet nicht.','Entpacke das ZIP vollständig. Neben EPostChaos.exe müssen SDL3.dll, libiconv-2.dll und EPostTLS.dll liegen.','f4'),
 ('Die Runde startet nicht.','Aktiviere für ein Duell zwei Plätze. Für Solo brauchst du P1. Prüfe, ob das zugewiesene Gamepad angeschlossen ist.','f1'),
 ('Der Raum ist nicht erreichbar.','Vergleicht Version, IPv4, Code, freie Plätze und TCP 47931. Die Adresse 127.0.0.1 gilt nur auf demselben PC. Der Host muss im Schichtplan sein.','f10'),
 ('Warum schaue ich nur zu?','Bei F6 und den vier Solo-Modi schauen Gäste zu. Wählt einen der fünf gemeinsamen Modi auf Seite 20 und startet mit Enter.','f9'),
 ('Die Anleitung öffnet sich nicht.','Drücke F8 im Schichtplan. Prüfe, ob Spielanleitung.pdf neben der EXE liegt und sich in Windows per Doppelklick öffnen lässt.','f7')]):
 y=115+j*103;box(25,y,430,94,white);image(keypic,25,y+4,92)
 txt(a,125,y+9,14,'H',K,317);body(b,125,y+32,312,11.1,'R',K,4)
page('09   /   Spielinfo','Ralf Krümmel','F7   /   Entwickler von E-POST CHAOS und der KR Compiler IDE.',True)
shot('info',y=115)
txt('VOM CODE ZUR SPIELFIGUR',26,383,25,'T',Y)
body('Ralf Krümmel entwickelt Software und Spiele. Für E-POST CHAOS hat er den Büroalltag in eine Kampfarena verwandelt. In der elften Figur tritt er selbst an, mit einer PC-Maus in jeder Hand.',27,427,421,12.5,'R',P,4)
body('Das Spiel entsteht in der KR Compiler IDE. Das Projekt verbindet KR Unified Language, C++20 und Rust. SDL3 übernimmt unter anderem die Grafik und die Eingaben.',27,510,421,12.5,'R',P,4)
jump('Ralf spielen',15,27,595,194);jump('Forschung',31,248,595,204)
page('09   /   Spielinfo','Forschung','Öffne im Schichtplan Info und klicke auf Forschung oder drücke die rechte Pfeiltaste.')
shot('research',y=114)
for j,(a,b) in enumerate([('TATARUS','Wie bildet ein künstlicher Agent Erinnerungen? Ralf untersucht, welche Rolle der Kontext beim Speichern von Erfahrungen spielt.'),('KR Mycelia Memory','Ein lokales Gedächtnis für KI. Es soll frühere Inhalte zusammen mit den zugehörigen Quellen wieder auffindbar machen.'),('AURELIS','Welche Muster erlauben Vorhersagen in Zeitreihen? Ralf prüft Modelle mit Daten, die er für den Test zurückgehalten hat.'),('Sub Quanten Gravitation','Mit Computersimulationen untersucht Ralf die Frage, ob Gravitation aus Beziehungen im Raum entstehen könnte.')]):
 row(j+1,370+j*66,a,b)
page('10   /   Training','Drei Übungen für Ralf','F2   /   Einarbeitung wählen. Starte mit Ralf auf P1 und dem Dummy als Ziel.')
for i,(a,b,keypic,clip) in enumerate([
 ('Abstand finden','Stell dich auf dieselbe Ebene wie der Dummy. Drücke G einmal. Geh vor dem nächsten Versuch ein paar Schritte zurück. Wie weit reicht die Maus noch?','mice',(524,315,500,280)),
 ('Ausweichen','Schalte mit T die KI ein. Halte S und drücke A oder D. Rolle am Gegner vorbei und lass S los. Versuch danach, mit F zu treffen.','roll',(353,309,460,258)),
 ('Die Kante retten','Spring mit W über die Kante. Dreh in der Luft zur Bühne und drücke G. Lande auf dem Boden. Klappt das auf beiden Seiten?','back',(0,235,512,288))]):
 y=120+i*148;shot(keypic,27,y,191,118,clip);txt(str(i+1)+'   /   '+a,236,y,15,'H',K,213)
 body(b,236,y+28,214,11.4,'R',K,6)
note('Starte die Einarbeitung mit R neu. Mit Esc und dann Q kehrst du in den Schichtplan zurück. Probier jetzt ein Duell gegen einen Azubi.',564,65,'BEREIT FÜR DIE SCHICHT?')
page('10   /   Steuerung','Tasten belegen','F12 im Schichtplan und in der Pause. Im Kampftutorial auch mit Y erreichbar.')
shot('keys',y=115)
row(1,370,'Feld auswählen','Klicke zum Beispiel in der Zeile „Springen“ auf das Feld unter „Tastatur 1“. Mit den Pfeilen und Enter geht es auch.')
row(2,434,'Neue Taste drücken','Drücke die Leertaste, um damit zu springen. Belegte Tasten werden getauscht. Menü- und Trainingskürzel bleiben reserviert.')
row(3,500,'Speichern oder zurücksetzen','F2 oder Start speichert. Esc oder Back bricht die Eingabe ab. Esc oder B verwirft den Entwurf. Entf oder Y lädt die Standardtasten. Speichere danach erneut.',3)
note('Die Sprechtaste gilt für beide Tastaturplätze. Alle Pads teilen sich eine Belegung. Stick und Steuerkreuz bleiben fest.',571,60,'GEMEINSAME STEUERUNG')
page('10   /   Einstellungen','Headset testen','O   /   Einstellungen im Schichtplan, in der Pause oder im Online-Menü öffnen.')
shot('settings',y=115)
row(1,370,'Ausgabe und Mikrofon wählen','Klicke auf die Gerätenamen. F5 aktualisiert die Liste. K spielt zwei Testtöne über die gewählte Ausgabe ab.')
row(2,433,'T drücken und sprechen','Du hast sechs Sekunden. Grün zeigt erkannte Sprache. Mit P hörst du nur die erkannten Abschnitte. Bleibt es still, erhöhe die Empfindlichkeit. Bei Störgeräuschen senke sie.',3)
row(3,507,'Mit F2 speichern','Tab wechselt zu den Spieloptionen. Esc verwirft Änderungen. Automatik gilt für den aktuellen oder nächsten Raum.',2)
note('Der Sprachchat pausiert im Menü. Die Probe bleibt auf deinem PC und wird beim Schließen der Einstellungen gelöscht.',571,60,'AUCH OFFLINE')
page('11   /   Einarbeitung','Erster Arbeitstag','F9 oder Back im lokalen Schichtplan. Das freie Training bleibt in den Regeln.')
shot('course',y=115)
row(1,370,'Goldene Plattformen','Laufe nach links und springe. Beim zweiten Ziel drückst du am höchsten Punkt noch einmal die Sprungtaste.')
row(2,434,'Beschwerde? Retourensendung!','Erst schlagen, dann auf das Signal hin blocken. Für den Wurf neben Torsten ohne Richtung blocken und gleichzeitig angreifen.')
row(3,498,'Rettung, Finale und Probezeit','Am Rand sofort Spezial drücken. Triff im nächsten Schritt zweimal mit Spezial. Gewinne das letzte Leben gegen die Einsteiger-KI.',3)
note('R wiederholt, Tab überspringt. Esc und Q beenden den Kurs. F9 führt zur zuletzt gespeicherten Station.',571,60,'KEIN PFLICHTPROGRAMM')
page('11   /   Stempelpass','Deine Personalakte','F4 und Leertaste oder X öffnen die 100 Akten auf diesem PC.')
shot('dossier',y=115)
row(1,370,'Ziel aussuchen','Mit Links und Rechts blätterst du zwischen Figuren. Oben und unten zeigen die drei Aufgaben mit einer Vorschau.')
row(2,435,'Mit echten Treffern punkten','Beende eine reguläre Partie gegen Menschen oder die KI. Technik braucht einen wirksamen Spezialtreffer. Für die Meisteraufgabe gilt der Text in der Akte.',3)
row(3,508,'Uniform anprobieren','Enter oder A legt verdiente Extras an und wieder ab. Werte, Reichweite und Schutz bleiben gleich.')
note('Das Windows-Profil teilt die Akte der lokalen Plätze. Die Akten der Gäste bleiben privat. F6 und Training zählen nicht.',571,60,'GEMEINSAM IM BÜRO')
page('11   /   Mehrspieler','Der Betriebsrat','Das letzte Leben ist weg und andere kämpfen noch? Du kannst mitreden.')
shot('council',y=115)
row(1,370,'Reagieren','Angriff applaudiert. Spezial, Sprung, Ladeschlag und Block senden feste Bürosprüche. Eine Reaktion alle drei Sekunden reicht.')
row(2,435,'Nächste Arena vorschlagen','Links oder rechts ändert deine Stimme. Bei Gleichstand stehen alle Spitzenreiter im Ergebnis. Die Spielleitung übernimmt mit F3 oder Y.',3)
row(3,508,'Abrechnung ansehen','Tab oder X zeigt die Auszeichnungen. Enter startet direkt die nächste Runde. R zeigt die letzten Sekunden in Zeitlupe.')
note('Nur im Feierabend, Schichtduell und bei der Chefvisite. Die laufende Arena bleibt unverändert.',571,60,'FREIWILLIG')
page('11   /   Darstellung','Ruhe im Büro','O und zweimal Tab öffnen die Effekte. F2 speichert deine Auswahl.')
shot('effects',y=115)
row(1,370,'Untertitel und Ansagen','Unter Spiel schaltest du eigene Clips um. Unter Effekte stellst du Untertitel und Witzabstand separat ein.')
row(2,435,'Weniger Bewegung','Schalte das Wackeln ab oder reduziere Bewegung, Blitze und Partikel. Die Spielermarken und Warnungen bleiben sichtbar.')
row(3,500,'Ton mischen','Passe Musik, Effekte und Durchsagen getrennt an. Die Stimme deiner Mitspieler regelst du weiter unter Headset.')
note('Der Schalter Betriebsrat blendet Reaktionen aus und deaktiviert die eigenen Zuschauertasten.',571,60,'KONZENTRATION')
page('Schnellzugriff','Tastenspiegel','E-POST CHAOS   /   Feierabend oder Eskalation!',True)
for j,line in enumerate([('AKTION','TASTATUR 1','TASTATUR 2','PAD'),('Laufen','A / D','Links / Rechts','Stick / Kreuz'),('Sprung','W','Oben','A'),('Angriff','F','K','X'),('Spezial','G','L','Y'),('Ladeschlag','H','J','RB'),('Block','S','Unten','B')]):
 y=115+j*34;box(25,y,430,33,Y if not j else B if j%2 else '#232843')
 for i,s in enumerate(line):txt(s,[36,164,278,399][i],y+9,11.5 if not j else 12,'H' if i==0 else 'B',K if not j else P,98,'l' if i==0 else 'c')
for j,(k,s) in enumerate([('F1','Spielhilfe'),('F2','Regeln'),('F3','Werkstatt'),('F4','Stempelpass'),('F5','Online'),('F6','Nur Computer'),('F7','Info'),('F8','Handbuch'),('F9','Sprachchat an / aus'),('F10','Stimmenlautstärke'),('F11','Vollbild'),('F12','Tasten belegen'),('O','Einstellungen'),('M / V','Ton / Ansagen'),('Esc','Pause'),('R','Replay am Ende'),('5 / 6','Automatik im Raum'),('T / P','Sprachtest / Anhören')]):
 x=27+j//9*221;y=364+j%9*20;txt(k,x,y,14,'M',Y);txt(s,x+55,y,12,'B',P)
box(25,553,430,71,Y);image('f10',365,545,82)
txt('E-POST CHAOS',37,560,26,'T')
txt('ENTWICKLUNG   /   RALF KRÜMMEL',38,596,11,'H')
def feature(title,tag,key,rows,tip):
 page('23   /   Leben' if n>=156 else '19   /   Die Nachtschicht' if n>=115 else '18   /   Technik' if n>=112 else '14   /   Retouren-Rebellion' if n>=74 else '13   /   Erweiterung' if n>=52 else '12   /   Zentrale',title,tag)
 shot(key,y=111)
 for j,(head,copy) in enumerate(rows):row(j+1,369+62*j,head,copy)
 note(tip,562,67)
feature('Die Zentrale','Mit Pfeilen, Gamepad oder Maus durch die sieben Bereiche.','start100',[
 ('Spielen','Direkt im Startmenü öffnet 1 die lokale Runde, 2 die Kampagne und 3 Ritas Testkopie. F6 startet eine KI-Partie.'),
 ('Extras','Öffne Personalakten, Ausweis, Zeitung, Erfolge oder die Editoren. Hier findest du auch das Replay-Studio.'),
 ('Zentrale','Passe Audio, Tasten, Bild und Kommentar an. Die Jukebox spielt die Lieder der Schicht. Mit F11 wechselst du ins Vollbild.')],
 'Im lokalen Schichtplan führen Esc und F10 zurück ins Hauptmenü. Online ist F10 für die Sprachlautstärke reserviert.')
feature('Operation Feierabend','15:56 Uhr. P.O.S.T. hat die Türen verriegelt und alle Pausen gestrichen.','modus18',[
 ('Mit wem gehst du?','Besetze im Schichtplan bis zu vier Plätze. Ein einzelner aktiver Platz kann die zehn Kapitel auch allein spielen.'),
 ('Unterschreiben oder vorpreschen?','Die Unterschrift schützt am Anfang. Vorpreschen beschleunigt die Arbeit oder verstärkt Treffer. Die Zahl der Unterschriften bestimmt das Ende.'),
 ('Das Ziel im Blick','Triff Umschläge und Schalter, liefere Pakete ab und achte bei Bossen auf die Warnleiste. Für jedes Kapitel hast du 90 Sekunden.')],
 'Nach dem letzten Stempel wartet eine Zugabe im TATARUS-Labor. N und dann Enter beginnen die Kampagne von vorn.')
feature('Pokal und Nacht','F6 spielt auch diese beiden Modi als eigenständige Vorführung.','modus9',[
 ('Firmenpokal','Wähle mit Links und Rechts 4, 8, 16, 32 oder 64 Teilnehmende. Die KI ergänzt fehlende Plätze. Tab zeigt den Turnierbaum.'),
 ('Wer zieht weiter?','Nach 90 Sekunden zählen zuerst Leben, dann niedriger Stress und schließlich Treffer. Bei Gleichstand wird das Duell wiederholt.'),
 ('Nachtschicht','Schafft gemeinsam eine Welle in 75 Sekunden und wählt eine Verstärkung. Jede fünfte Welle bringt einen Boss.')],
 'Nach einer Niederlage in der Nachtschicht bleiben eure Verstärkungen erhalten. Computer-Vorführungen ändern den Spielstand nicht.')
feature('Teamgeist','F2 öffnet die Modusauswahl. Enter bringt dich zur Besetzung.','arena13',[
 ('Paket-Raubzug','Bringe das Paket ins eigene Tor. Treffer können es dem Träger entreißen. Fünf Lieferungen oder die Führung bei Zeitablauf entscheiden.'),
 ('Büro-Fußball','Schlage den Papierball ins gegnerische Tor. Blocken bremst den Ball. Es zählen fünf Tore oder die Führung beim Abpfiff.'),
 ('Kollegen-Kombo','Treffer laden die Teamleiste. Bei 100 Prozent lösen Block und Ladeschlag gemeinsam einen geschützten Teamangriff aus.')],
 'In diesen Teamspielen und im Schichtduell steht online der Teamkanal zur Verfügung. Öffne F5, dann L und drücke T.')
feature('Verdächtige Kollegen','Eine Amtszeit, ein geheimer Auftrag und ständig neue Gesichter.','arena11',[
 ('Der Saboteur','Lest die Karten einzeln. Sabotiere vier Schalter oder bleib unentdeckt. Das Team braucht acht Schalter oder meldet den Saboteur aus der Nähe.'),
 ('Chef für einen Tag','Die Krone gibt zusätzliche Kraft und Tempo. Wer den Chef hinauswirft, übernimmt. Die längste gesammelte Amtszeit gewinnt.'),
 ('Schichtroulette','Alle 30 Sekunden wechseln Figuren und Regeln. Sammle K.-o.-Punkte und nutze die Phase mit doppeltem Porto.')],
 'Den Saboteur meldest du mit Block und Ladeschlag. Eine falsche Beschuldigung kostet euch einen Schalter.')
feature('Chaos-Sandbox','Alles im Griff? Dann versuch es mit einem Büro in Schwerelosigkeit.','modus17',[
 ('Regeln mischen','Wähle Größe, Tempo, Schaden, Schwerkraft und Lieferungen. Lege eines der 600 Ereignisse fest oder lass den Zufall entscheiden.'),
 ('Finale ausprobieren','Starte bei Bedarf mit voller Spezialleiste. Bei unbegrenzten Leben zählen K. o. abzüglich eigener Stürze.'),
 ('Außerhalb der Sandbox','Unter F2 wählst du klassische Ereignisse, alle 600 oder keine. G schaltet die Bühnengefahren um.')],
 'Die Sandbox hat einen eigenen Regelsatz. Proberunden, Sandbox und reine KI-Runden bringen keine Punkte auf dem Ausweis.')
feature('Deine Figur','Extras   /   Figureneditor. Der Kampfstil legt die spielerischen Werte fest.','editor100',[
 ('Aussehen und Siegeston','Passe Kopf, Bart, Brille und Kostüm an. Rufname und Spruch lassen sich mit Enter bearbeiten. Enter außerhalb der Textfelder speichert.'),
 ('Ralfs Kombinationen','Spezial und Block kontern, mit Richtung ziehst du Gegner heran. Spezial und Sprung setzen dich drei Sekunden zurück.'),
 ('Weitere Werkzeuge','Spezial und Schlag feuern Code. Mit Richtung bremst der Task-Manager das Ziel. Spezial und Ladeschlag lösen den Bluescreen aus.')],
 'Tab zeigt Ralfs Kombinationen. Ein anderes Werkzeug ändert die Optik. Kostüme schaltest du mit Runden und K. o. frei.')
for start in (11,16):
 page('12   /   Version 2.0.0','Verstärkung '+('I' if start==11 else 'II'),'Jede Rolle bringt ein eigenes Spezial und ein eigenes Finale mit.')
 for j,(name,job,move,end) in enumerate([
  ('Horst','Hausmeister','Rohrbruch','Land unter'),('Dagmar','Datenschutz','DSGVO-Tornado','Löschfrist'),('Bernd','Betriebsrat','Zwangspause','Streik'),('Karin','Kantine','Currywurst-Regen','Großküche'),('Pascal','Praktikum','Fehlerhafte Kopie','Kopierschwarm'),
  ('Siggi','Werkschutz','Zutritt verweigert','Sperrzone'),('Bodo','Buchhaltung','Kostenexplosion','Kassensturz'),('Petra','Personal','Abmahnungswelle','Kündigungswelle'),('Fred','Transport','Expresszustellung','Eilfracht'),('Kevin','Digitalisierung','Automatisierung','KI-Übernahme')][start-11:start-6]):
  y=110+104*j
  box(25,y,430,97,K if j%2==0 else B);image('f'+str(start+j),37,y+1,100)
  txt(name.upper(),153,y+12,23,'T',Y);txt(job,433,y+19,12,'H',G,153,'r')
  txt('Spezial   /   '+move,153,y+46,12,'B',P);txt('Finale    /   '+end,153,y+68,12,'B',P)
page('12   /   Version 2.0.0','Zwölf Schauplätze','F3 für eigene Bühnen. Mit T testest du deinen Entwurf und mit Esc kehrst du zurück.')
for i,name in enumerate(['Großraumbüro','Kantine','Parkplatz','Dachterrasse','Personalabteilung','Aufzug','Förderbandzentrum','Weihnachtsfeier','Homeoffice','TATARUS-Labor','Serverfarm','Geschäftsführung']):
 x=26+146*(i%3);y=113+i//3*106
 shot('arena'+str(i+7),x,y,134);txt(name,x+67,y+80,10.6,'B',K,137,'c')
note('B wechselt die Kulisse, P die Bewegung, G die Falle und J den Song. X exportiert Arena.epc, I importiert sie. F öffnet den Ordner.',554,72,'WERKSTATT')
feature('Ausweis und Erfolge','Vier getrennte Profile unter Extras. Wechsle das Profil vor der Schicht.','hub10',[
 ('Karriere aufbauen','Gewertete Schichten, Siege und K. o. bringen XP. Der erste lokale Mensch sammelt die Ausweispunkte am Host-PC.'),
 ('2.500 Erfolge','Mit den Pfeilen blätterst du durch den Schrank. Jede Aufgabe zeigt das Ziel und deinen aktuellen Stand. Die Jukebox öffnet weitere Titel.'),
 ('Firmenzeitung','Sieh dir die letzte Schicht, die fiktive Gehaltsabrechnung und die Rangliste an. Wer führt diesen Monat?')],
 'Online öffnet F5 und dann L den Browser oder die Raumübersicht. Z wählt vor dem Beitritt die Tribüne. R meldet dich in der Übersicht bereit.')
feature('Replay-Studio','Lokale Schichten und vom eigenen PC geleitete Runden, ohne Sprachaufzeichnung.','studio100',[
 ('Sichern oder laden','Nach einer Schicht unter Extras das Studio öffnen. Tab wählt einen der fünf Plätze. S speichert, L lädt. F öffnet den Profilordner.'),
 ('Den Moment finden','Leertaste startet und pausiert. Links und Rechts gehen bildweise weiter, Oben und Unten ändern das Tempo. N springt, A zeigt Höhepunkte.'),
 ('Kamera und Export','Q / E zoomen. J, I, U und K steuern die Kamera. R zentriert, H verbirgt Anzeigen. P speichert ein PNG, V bis zu acht Sekunden AVI.')],
 'Das Studio merkt sich bis zu 30 Minuten der letzten Runde. Sichere sie vor dem nächsten Start. Acht Sekunden Video brauchen rund 166 MB.')
assert n==51
new_staff=[('MONIKA', 'SEKRETARIAT', 'Terminkollision', 'KALENDER DES GRAUENS!'), ('UWE', 'PFÖRTNER', 'Schrankenhieb', 'ZUTRITT ENDGÜLTIG VERWEIGERT!'), ('HEINZ', 'ELEKTRIKER', 'Kurzschluss', 'STROMAUSFALL!'), ('SABINE', 'QUALITÄTSKONTROLLE', 'Reklamation', 'KOMPLETTRETOURE!'), ('GÜNTHER', 'BRANDSCHUTZ', 'Pulverkanone', 'EVAKUIERUNG!'), ('OLAF', 'FUHRPARK', 'Reifenwurf', 'MASSENKARAMBOLAGE!'), ('MANDY', 'EMPFANG', 'Besucheransturm', 'TAG DER OFFENEN TÜR!'), ('WOLFGANG', 'ARBEITSSCHUTZ', 'Sicherheitskegel', 'GEFÄHRDUNGSBEURTEILUNG!'), ('RENATE', 'PERSONALPLANUNG', 'Schichttausch', 'ZWANGSWOCHENENDE!'), ('JENS', 'NETZWERKADMIN', 'Paketverlust', 'NETZWERKZUSAMMENBRUCH!'), ('HERBERT', 'RENTNER AUF AUSHILFE', 'Früher war alles besser', 'DIE GUTE ALTE ZEIT!'), ('CHAT-BERT', 'FIRMEN-KI', 'Halluzination', 'DIGITALE TRANSFORMATION!')]
page('13   /   Erweiterung','Firma und Karriere','F10 öffnet die Firma direkt im Hauptmenü. Die bekannten Bereiche bleiben erhalten.')
shot('firma22',y=110)
for j,(num,name) in enumerate([(53,'Firmenrundgang'),(54,'Bürosimulation'),(55,'Karriere'),(56,'Sammelkarten'),(57,'Statistik'),(58,'Kampagne II'),(59,'Neue Spielmodi'),(64,'Neues Personal'),(67,'Arenen'),(68,'Kampftechniken'),(69,'KI-Training'),(70,'Mods'),(71,'Sprachstudio'),(72,'Technik'),(73,'Profilsicherung')]):
 jump(name,num,26+j//8*219,371+j%8*31,207)
feature('Zwölf Türen','Firma   /   Firmenrundgang. Dein Ausweisfoto bestimmt die Figur auf dem Flur.','firma22',[
 ('Den Weg finden','Gehe mit WASD oder dem linken Stick durch die beiden Flure. Die Pfeile wählen eine Tür direkt. Enter oder ein Klick öffnet den Raum.'),
 ('Kollegen treffen','Sprich mit der Leertaste oder per Rechtsklick mit der Person an der Tür. Sie erinnert sich an frühere Begegnungen.'),
 ('Pause einlegen','Die Kantine startet ein Duell um die Kontrollzone. Auf dem Parkplatz warten Stapler. F6 lässt den Computer spielen.')],
 'X wechselt am Empfang zu den Aufgaben und im Archiv zu den Erfolgen. Mit Tab kommst du direkt zur Bürosimulation.')
feature('Firmenwahnsinn','Acht Stunden, vier Entscheidungen pro Stunde zur Auswahl. Die Stimmung zählt.','firma26',[
 ('Beginne um acht','Klaus leert die Kaffeekanne. Wähle mit Oben und Unten eine Reaktion. Enter führt sie aus. F6 startet oder stoppt die KI.'),
 ('Dienst nach Gefühl','Wischen hilft Rita. Eine Pause hebt die Stimmung, verärgert aber Stefan. Zu viele Bugs und leerer Kaffeevorrat kosten gute Laune.'),
 ('Lies das Schichtblatt','Nach acht Entscheidungen erscheint die Ausgabe des Tages. Tab blättert zwischen Zeitung und laufender Schicht.')],
 'Die Firma merkt sich Uhrzeit, Beziehungen und die vorige Ausgabe pro Profil. F10 führt dich zurück in den Flur.')
feature('Karriere und Ziele','Firma   /   Karriere & Aufträge. Die Uhr des PCs bestimmt den Aufgabenwechsel.','firma25',[
 ('Tagesaufträge','Die ersten vier Ziele gelten bis Mitternacht. Je Ziel bekommst du 80 XP und eine Karte. Gewertet wird der erste lokale Mensch am Host-PC.'),
 ('Wochenaufträge','Bis Montag zählen vier längere Ziele. Erkunde zehn Arenen oder überlebe 300 % Stress. Jedes Ziel bringt 200 XP und eine Karte.'),
 ('Büro einrichten','Oben und Unten wählen die Kategorie. Links und Rechts ändern Rahmen, Namensfarbe, Bürodeko und Trefferstil. Beförderungen schalten Stile frei.')],
 'An Weihnachten, zu Halloween, Ostern und am 1. April winkt beim ersten gewerteten Sieg im Aktionszeitraum eine Goldkarte.')
feature('Das Kartenalbum','1.500 Karten mit Figuren, Schauplätzen und Nachtakten.','firma24',[
 ('Verdienen','Schließe eine gewertete Schicht ab. Die Karte wird automatisch eingeklebt. Reine KI-Partien, Training, Sandbox und Mods bringen keine Karten.'),
 ('Blättern','Die Pfeile bewegen die Auswahl, Tab springt zur nächsten Seite. Auf der rechten Seite findest du das Motiv und die Seltenheit.'),
 ('Tauschen','Auf einer Lücke tauscht Enter drei bis sechs doppelte Karten ein. Dein letztes Exemplar einer Karte bleibt immer im Album.')],
 'Für jede vollständig gesammelte Figur gibt es einen eigenen Erfolg. Schau unter Extras in den Trophäenschrank.')
feature('Die Schichtbilanz','Firma   /   Statistikbüro. Mit Links und Rechts wechselst du zwischen vier Ansichten.','firma23',[
 ('Zeit und Treffer','Die Trefferquote zählt Angriffe mit mindestens einem Treffer. Mehrere Kontakte eines einzigen Angriffs erhöhen die Quote nur einmal.'),
 ('Wer liegt vorn?','Blättere in der Duellliste mit Oben und Unten. Die eigene Siegquote mit der Figur steht neben der Spielzeit. Darunter siehst du die direkte Bilanz.'),
 ('Trefferorte','Die Karte teilt das Feld in zwölf Spalten und sechs Zeilen. Orange markiert die Zonen, in denen du am häufigsten getroffen hast.')],
 'Enter exportiert Statistik.csv in dein Profil. Frühere Spiele bleiben im Ausweis erhalten. Die detaillierte Erfassung beginnt mit Version 1.1.')
feature('Betriebsstillstand','Die Firmen-KI PLUS 300 hat die Belegschaft zum Störfaktor erklärt.','story110',[
 ('Die zweite Kampagne','Wähle Operation Feierabend. Tab auf der Kapitelkarte oder B im Schichtplan wechselt zwischen den beiden Geschichten.'),
 ('Deine Entscheidung','Links gibt deinem Team Schutz, rechts gewinnt ihr Tempo oder Angriffskraft. Enter bestätigt. Die zweite Kampagne umfasst 15 Kapitel.'),
 ('Auf Spurensuche','Achte auf Nebenaufträge und suche sechs Geheimarchive. Das Spiel speichert beide Kampagnen getrennt. N und Enter starten die aktive neu.')],
 'F6 startet eine eigene KI-Vorführung. Dein persönlicher Kampagnenstand bleibt erhalten. Esc beendet die Vorführung in der Abrechnung.')
for title,key,a,ta,b,tb,tip in [
 ('Nacht und Nebel',19,'Zombie-Nachtschicht','Übersteht gemeinsam sechs Wellen in 90 Sekunden. Sichert den Ausgang und sammelt Bauteile.','Wer hat den Kaffee geklaut?','Sammelt Hinweise zu den Verdächtigen. Befragt die Zeugen, bevor ihr euch auf einen Namen festlegt.','Bleibt in der Nachtschicht auf beiden Seiten des Ausgangs.'),
 ('Kantine und Kurier',21,'König der Kantine','Bleibe allein in der Zone. Sie wechselt alle neun Sekunden. Sammle 20 Sekunden Kontrolle.','Das letzte Paket','Gib das tickende Paket durch Berührung oder Treffer weiter. Der Countdown verschwindet zeitweise.','Mitspieler in der Kontrollzone stoppen deine Uhr.'),
 ('Würfel und Stapler',24,'Würfelwahnsinn','Alle 20 Sekunden ändern sich die Regeln. Achte auf die nächste Ansage und nutze den Effekt, solange er gilt.','Gabelstapler-Rennen','Rechts gibt Gas, Links bremst. Sprung wechselt nach oben, Block nach unten. Fahre drei Runden.','Halte die Spur frei und weiche rot-weißen Absperrungen aus.'),
 ('Buffet und Bosse',25,'Verteidigt die Kantine!','Block und Schlag bauen am Kreuz für drei Teile einen Imbiss. Rüste die Anlage bis Stufe drei auf.','Boss-Rush','Vierzehn Bosse hintereinander. Nach jedem Sieg sinkt dein Stress. Nutze das Schutzfenster zur Vorbereitung.','Verteile die Imbisse so, dass Gäste schon vor dem Buffet satt werden.'),
 ('Ziele und Stühle',28,'Präzisionsschicht','Treffe zehn bewegliche Ziele in 75 Sekunden. Farbe und Nummer zeigen dir dein eigenes Ziel.','Bürostuhl-Battle-Royale','Bleibe im schrumpfenden Kreis. Lenke mit Links und Rechts. Sprung gibt Schub nach oben, Block nach unten.','16 Stühle treten an. Der Computer besetzt die übrigen Plätze.')]:
 feature(title,'F2   /   Spielregeln. Wähle den Modus und bestätige im Schichtplan mit Enter.','neu'+str(key),[(a,ta),(b,tb),('Zuschauen','F6 startet eine Partie mit Computersteuerung. Die Zuordnung von Tastaturen und Gamepads bleibt erhalten.')],tip)
for start in (21,25,29):
 page('13   /   Erweiterung','Neues Personal '+('I','II','III')[(start-21)//4],'Die Porträts zeigen die Standardkleidung. Im Editor kannst du den Look ändern.')
 for j,(name,job,move,end) in enumerate(new_staff[start-21:start-17]):
  y=110+127*j
  box(25,y,430,119,K if j%2==0 else B);image('f'+str(start+j),30,y+1,123)
  txt(name,161,y+16,23,'T',Y,156);txt(job,433,y+22,11,'H',G,119,'r')
  txt('Spezial   /   '+move,161,y+57,12,'B',P,270);txt('Finale    /   '+end,161,y+82,12,'B',P,270)
page('13   /   Erweiterung','Zehn neue Arenen','Beobachte bewegte Hindernisse. Die Werkstatt bietet auch diese Hintergründe an.')
for i,name in enumerate(['Tiefgarage','Paketzentrum','Raucherpause','Betriebsfest','Weihnachtsmarkt','Rechenzentrum','Lohnbuchhaltung','Baustelle','Forschungsreaktor','Feierabendexpress']):
 x=26+146*(i%3);y=113+i//3*106
 shot('arena'+str(i+19),x,y,134);txt(name,x+67,y+80,10.6,'B',K,137,'c')
note('Zerstörte Gegenstände verändern das Feld. Torsten repariert sie schneller, wenn er in der Nähe blockt.',551,74,'HAUSTECHNIK')
feature('Neue Kampftechniken','Aktionen gelten auch für eigene Belegungen. F12 zeigt die gewählten Tasten.','editor100',[
 ('Luftangriffe','Kombiniere Schlag in der Luft mit Richtung, Sprung oder Block. Der Abwärtsschlag drückt schwebende Gegner nach unten.'),
 ('Wandsprung','Springe knapp unter der Oberkante einer Plattform von der Wand weg. Das funktioniert auch ohne verbleibenden Luftsprung.'),
 ('Team-Finale','Steht nahe beieinander auf gleicher Höhe. Mit zwei vollen Leisten drückt ihr gleichzeitig Spezial. Beide müssen handlungsfähig sein.')],
 'Im Editor führt Tab durch die Kampfhilfe und Ralfs Forschungsformen. In der goldenen Form kann Ralf sein Finale in der KR-IDE auslösen.')
feature('Training für die KI','Extras   /   Figureneditor   /   F2. Du entscheidest, ob die KI lernen darf.','ki110',[
 ('Lernen aktivieren','Wähle Lokales Lernen und drücke Enter. Die KI merkt sich ab der nächsten abgeschlossenen lokalen Schicht, welche Techniken du bevorzugst.'),
 ('Erfahrung einsetzen','Teamleitung, Vorstand und Haus-KI verwenden die gespeicherten Muster in späteren lokalen Partien. Probiere einen anderen Stil aus.'),
 ('Liga','Lass die Figuren gegeneinander antreten. Bei 100 Figuren gibt es 4.950 verschiedene Paarungen. Die Liga zeigt die Ergebnisse im Spiel.')],
 'Wechsle vor dem Training zum richtigen Ausweis. Die Lerndaten liegen im jeweiligen Profil.')
feature('Eigene Schichten','Firma   /   Mod-Verwaltung. Die Beispielkampagne heißt Nachtschalter 13.','firma27',[
 ('Spielen','Wähle eine Kampagne. Enter startet mit einem Menschen, F6 mit Computersteuerung. Nach einer Runde führt Enter weiter.'),
 ('Gestalten','Kopiere Nachtschalter.epmod in den Ordner Mods beim ersten Profil. Ändere Titel, Figur, Musik und Kapitel und speichere als UTF-8.'),
 ('Prüfen','Tab liest die Dateien neu. Ungültige Pakete werden gezählt. Der Leitfaden im Ordner docs erklärt die erlaubten Werte und Dateigrenzen.')],
 'Mods laufen lokal ohne Ausweiswertung. Esc und dann Q beenden das Spiel und stellen die vorherige Besetzung wieder her.')
feature('Das Sprachstudio','Zentrale   /   Einstellungen. Mit Tab wechselst du zwischen den Bereichen.','voice110',[
 ('Geräte','Wähle Mikrofon und Kopfhörer. Teste zunächst das Signal und stelle die Schwelle für die automatische Aktivierung ein.'),
 ('Klang','Prüfe die Stimme mit den gewählten Effekten. Bei Rückkopplung beende den Test und verwende Kopfhörer.'),
 ('Im Raum','F9 schaltet die Sprache im Raum um. F10 passt die Lautstärke an. Für private Absprachen wählt ihr denselben Gruppenkanal.')],
 'Eine neue Einladung ist nach einem Versionswechsel erforderlich. Hinweise zu eigenen Servern findest du in docs/Mehrspieler.md.')
feature('Bild und System','Firma   /   Technik & Sicherung. Tab wechselt die Seite.','firma28',[
 ('Ausgabe','Wähle Monitor und Bildlimit. Die Simulation läuft mit 60 Schritten pro Sekunde. Das Limit kann die Bildausgabe des Monitors nur begrenzen.'),
 ('Lesbarkeit','In Technik wählst du eine von 20 Sprachen. Links und rechts wechseln sofort. F8 öffnet das Handbuch in deiner Sprache.'),
 ('Effekte','Schalte Schatten, Wetter, Publikum oder Kamerazoom einzeln um. Die Bewegungsreduktion hat Vorrang vor den Animationen.')],
 'Die automatische Versionsprüfung ist freiwillig. Sie fragt GitHub nach der neuesten Freigabe und installiert keine Dateien.')
feature('Sicher ins Wochenende','Firma   /   Technik & Sicherung   /   Sicherungen. Wähle zuerst den richtigen Ausweis.','backup110',[
 ('Exportieren','Bestätige die Auswahl zweimal. Kopiere den Ordner Export mit allen enthaltenen Dateien an einen sicheren Ort.'),
 ('Wieder einlesen','Lege den vollständigen Export beim gewünschten Profil ab. Bestätige den Import zweimal. Beschädigte Daten werden abgelehnt.'),
 ('Frühere Stände','Beim Profilstart wechseln drei Sicherungen durch. VorImport enthält den Stand vor dem letzten Import.')],
 'Der Export umfasst Spielstände und KI-Training. Sichere Replay-Dateien, Tasten, Geräteoptionen und Mods gesondert.')
assert n==73,n
page('14   /   Retouren-Rebellion','Die Retouren-Rebellion','Zustellung fehlgeschlagen. Empfänger wehrt sich.')
shot('bereich29',y=110)
for j,(num,name) in enumerate([(75,'Tour und Aufträge'),(76,'Acht Plätze'),(77,'Großkampf'),(78,'Fernsehen'),(79,'Liga und Pokal'),(80,'Meisterschule'),(81,'Mein Büro'),(82,'Forschungslabor'),(83,'Chaos Studio'),(89,'Kampagne III'),(90,'15 neue Modi'),(105,'Neue Figuren'),(109,'Schauplätze'),(113,'Sprachstudio'),(114,'Technik'),(115,'Spielnetz')]):
 jump(name,num,26+j//8*219,371+j%8*31,207)
def guide(title,img,tag,one,two,three,tip):
 feature(title,tag,img,[tuple(item.split('|',1)) for item in (one,two,three)],tip)
guide('Aufzug bitte!','tour1','F10 öffnet den Rundgang. Ein kleiner Stern zeigt deine Figur.',
 'Unterwegs|WASD oder der linke Stick bewegen dich. Die Pfeiltasten springen zur nächsten Tür. Enter öffnet sie. Mit Q und E wechselst du die Ebene.',
 'Lieferungen|M holt einen Auftrag. Folge dem Etagen- und Türnamen. Am Ziel übergibst du das Paket mit M oder Enter und erhältst eine Sammelkarte.',
 'Zu zweit|Im Spielnetz öffnet W die Firma. Am Ziel darf ein Mitspieler die Lieferung für dich annehmen. Bleibt dazu auf derselben Ebene.',
 'Ein Gespräch mit Ralf in der Forschung hat Folgen für die nächste Fahrt. Tab öffnet offline die Betriebssimulation.')
guide('Acht Plätze','bereich35','Studio   /   Großkampf. Eine Runde dauert höchstens zwei Minuten.',
 'Aufstellen|Wähle mit Oben und Unten einen Platz. Links und Rechts wechseln die Figur. Ein Klick ändert die Auswahl ebenfalls.',
 'Solo|Enter startet mit dir auf P1 und sieben Computern. Tastatur 1 und das erste Gamepad stehen dir zur Verfügung.',
 'Vorführung|F6 überlässt alle acht Figuren dem Computer. Esc bringt dich zur Auswahl zurück. Für acht aktive Menschen nutze das Spielnetz.',
 'Die regulären Modi bieten bis zu vier Plätze. Den Achtkampf findest du als eigene Variante im Studio.')
guide('Eine gegen sieben','acht','Drei Leben. Mit zunehmendem Stress fliegst du immer weiter.',
 'Rettung|Springe ein zweites Mal in der Luft und lenke zum nächsten Boden. Wer die Bühne seitlich oder unten verlässt, verliert ein Leben.',
 'Angriff|Schlag ist schnell, der schwere Angriff wirft weiter. Ab 50 Energie reicht der Spezialangriff über beide Seiten. Block schützt nur kurz.',
 'Auswertung|Wer allein übrig bleibt, gewinnt. Läuft die Zeit ab, fließen Leben, K. o. und Reststress in die Wertung ein.',
 'Die Nummer über dem Kopf passt zur Leiste am unteren Rand. Ein gelber Balken zeigt einen verfügbaren Spezialangriff.')
guide('Live aus dem Betrieb','live120','Studio   /   E-POST CHAOS TV. Alle Begegnungen laufen im Spiel.',
 'Dein Tipp|Mit 1 oder 2 wählst du einen Favoriten. Die Prognose nutzt Tabellenpunkte und frühere Siege. Du kannst bis zur Halbzeit umtippen.',
 'Regie|Enter zeigt eine Begegnung, F6 startet den Dauerbetrieb. Die Leertaste schaltet die Automatik um. Bei Gleichstand gibt es zehn Sekunden extra.',
 'Nach dem Spiel|R wiederholt den Schluss. Im TV-Menü öffnet H die Höhepunkte der zuletzt aufgezeichneten Partie im Replay-Studio.',
 'Ein Tipp ist kostenlos und beeinflusst den Ausgang nicht. Vor dem nächsten Anpfiff kannst du die Aufnahme im Replay-Studio sichern.')
guide('Acht Ligen, ein Pokal','bereich30','Studio   /   Firmenliga. Tab wechselt zwischen Tabelle und TV.',
 'Ligabetrieb|Eine neue TV-Saison hat acht Ligen mit je acht Figuren. Drei Punkte für einen Sieg, ein Punkt für ein Unentschieden.',
 'Pokal|Die acht Gruppensieger spielen sieben K.-o.-Partien. Bei Gleichstand entscheiden Treffer und danach die kleinere Personalnummer.',
 'Saisonwechsel|Zwischen benachbarten Ligen tauschen der letzte und der erste Platz. Das Archiv zeigt die jüngsten sechs Meister und Pokalsieger.',
 'Mit Links und Rechts blätterst du durch die Ligen. Die nächste Begegnung folgt dem gemeinsamen Spielplan aller 64 Figuren.')
guide('Meisterschule','bereich31','Spiele reguläre Runden mit Menschen, um Erfahrung für jede Figur zu sammeln.',
 'Fortschritt|100 XP bringen ein Level, 300 XP einen Talentpunkt. Pro Zweig kannst du zehn Punkte einsetzen. Wähle die Figur mit Links und Rechts.',
 'Talentwahl|Enter verstärkt einen Zweig. Im Auftrag bringen die Zweige Startenergie, Schutzzeit oder Tempo. Die Leertaste startet den Auftrag.',
 'Prüfung|Ab Level 100 darfst du ohne Boni antreten. Bestehe die Prüfung selbst. Prestige startet danach einen neuen Lehrgang für dieselbe Figur.',
 'Ralf hat eigene Forschungszweige. Ein Punkt im ersten Zweig bringt fünf Startenergie. Im normalen Wettkampf bleiben diese Boni aus.')
guide('Das eigene Büro','bereich33','Studio   /   Mein Büro. Dein Ausweisfoto sitzt am Schreibtisch.',
 'Einrichten|Wähle mit Oben und Unten eine der sechs Kategorien. Links und Rechts wechseln Material, Menge oder Farbe. Änderungen werden gespeichert.',
 'Freischalten|Vier abgeschlossene Schichten oder zwei Lieferaufträge öffnen jeweils eine weitere Auswahl. Es gibt bis zu sechs Stile pro Kategorie.',
 'Rivalen|Tab startet ein Büroduell mit deiner Profilfigur. Mit F6 siehst du zwei Computern zu. Das Büro zeigt auch den Monatssieger.',
 'Sammelkarten und Möbel sind vom Profil abhängig. Wechsle den Ausweis, bevor du den Schreibtisch einer anderen Person umgestaltest.')
guide('Labor unter der Firma','bereich34','Studio   /   Forschungslabor. Wähle einen Versuch mit den Pfeiltasten.',
 'Archiv|Klaus und Torsten liefern sich ein klassisches Duell. Die modernen Techniken sind für diesen Versuch ausgeschaltet.',
 'Entwicklerduell|Bei Git Merge Conflict tritt Ralf gegen sich selbst an. Mit zwei Mäusen pro Person wird der Platz auf dem Schreibtisch knapp.',
 'Geheime Versuche|Der Drucker rechts im Hauptmenü reagiert auf Klicks. Ein Update im Rundgang öffnet einen weiteren Ort.',
 'Enter startet einen Versuch. F6 lässt zwei Computer spielen. Das Archiv ist eine spielbare Hommage an die Anfänge des Spiels.')
guide('Studio   /   Arena','studio0','Entwirf eine Kampagne. Tab wechselt zwischen sechs Werkzeugen.',
 'Plattformen|Ziehe eine der drei oberen Plattformen mit der Maus. Q und E ändern ihre Breite. Die untere Ebene bleibt als Sicherheitsboden fest.',
 'Bühnenbild|Wähle Kulisse, Bewegung und Gefahr mit den Pfeilen. Wetter, Licht, Kisten und ein Fahrzeug lassen sich getrennt anpassen.',
 'Schreibfelder|Drücke Enter auf Titel oder Autor. Ändere den Text, bestätige mit Enter oder brich mit Esc ab. Der Export prüft die Plattformabstände.',
 'X speichert unter Mods / MeinStudio.epmod im Spielverzeichnis der Benutzerdaten. Bewahre eigene Varianten unter weiteren Namen auf.')
guide('Studio   /   Figur','studio1','Kostüme und Werkzeuge gelten innerhalb dieses Projekts.',
 'Vorlage|Beginne mit einem Kampfstil. Beim Wechsel der Vorlage lädt das Studio die persönlichen Voreinstellungen dieser Figur.',
 'Aussehen|Statur, Frisur, Haarfarbe, Bart, Haut und Brille lassen sich einzeln wählen. Die Vorschau zeigt sofort, wie die Kombination aussieht.',
 'Werkzeug|Das Werkzeug verändert den Auftritt. Die eigentliche Spezialtechnik stellst du im nächsten Bereich ein.',
 'Enter auf Rufname beginnt die Eingabe. Halte den Namen kurz. Im Projekt stehen dafür 20 UTF-8-Bytes zur Verfügung.')
guide('Studio   /   Talente','studio2','Jede Figur hat vier Spezialvarianten und zwei Finalvarianten.',
 'Aktive Fähigkeiten|Stelle Spezial und Finale getrennt ein. Prüfe mit T, ob Reichweite und Startdauer zu den Plattformabständen passen.',
 'Passive Fähigkeit|Übernimm eine andere Rollenpassive für deinen Entwurf. Die Änderung bleibt im Projekt und betrifft die Originalfigur nicht.',
 'Auftritt|Jubel und Siegeston verändern die Darbietung. Die Gegner-KI bestimmt die Schwierigkeit. Tempo stellt die Geschwindigkeit der Musik ein.',
 'F6 startet eine Vorschau mit Computern. Projektpartien vergeben keine Karrierepunkte. Deine ursprüngliche Aufstellung wird wiederhergestellt.')
guide('Studio   /   Drehbuch','studio3','N fügt ein Kapitel hinzu. Entf entfernt das letzte. Bis zu 24 sind möglich.',
 'Szene|Wähle Dialog, Gegner und Regel. Chefvisite ist der Bosskampf. Die Filmstufe bestimmt, wer vor dem Kampf im Bild erscheint.',
 'Ziel|Verlange einen Sieg, einen Sieg ohne Sturz, mindestens fünf Treffer beim Sieg oder einen Erfolg innerhalb einer Minute.',
 'Verzweigung|Lege fest, welches spätere Kapitel nach einem Sieg oder einer Niederlage folgt. Ohne Ziel geht es weiter oder zurück zum selben Versuch.',
 'Füge die Zielkapitel zuerst ein. Das Studio verhindert Rücksprünge. Enter im Ergebnisbild führt die Geschichte fort.')
guide('Studio   /   Chaos','studio4','Entscheide, welche Störung regelmäßig auf deiner Bühne eintritt.',
 'Auswählen|Mit Links und Rechts blätterst du durch die Ereignisse. Wähle zuerst die Wirkung und gib der Meldung dann einen eigenen Titel.',
 'Abstand|Die Zeit zwischen zwei Lieferungen liegt zwischen sechs und 60 Sekunden. Teste kurze Abstände mit mehreren Figuren.',
 'Paket|Bestimme einen Gegenstand und seine Beschriftung. Er fällt in der Mitte. Ist der Weg versperrt, ändere die Plattformen.',
 'Auslöser, Text und Gegenstand werden im Projekt gespeichert. Die Datei enthält ausschließlich Daten und keine eigenen Programme.')
guide('Studio   /   Musik','studio5','Acht Noten bilden das wiederkehrende Motiv deiner Kampagne.',
 'Komponieren|Oben und Unten wählen die Note. Links und Rechts ändern die Tonhöhe. Der Wert null lässt eine Pause.',
 'Probehören|Wähle unter Talente ein Tempo zwischen 72 und 172. Mit T hörst du die Melodie zusammen mit dem Bass und den Spielgeräuschen.',
 'Teilen|X exportiert, I liest deinen eigenen Entwurf wieder ein. Andere Kampagnen legst du als epmod-Dateien in Mods ab und öffnest die Mod-Verwaltung.',
 'Vorschau und Export verwenden denselben Dateinamen. Sichere eine ältere Fassung vor dem nächsten Test unter einem anderen Namen.')
guide('Die dritte Operation','story120','Freitag, 15:58 Uhr. Der Praktikant öffnet ein herrenloses Paket.',
 'Kapitelkarte|Wähle Operation Feierabend und wechsle zweimal mit Tab. Links und Rechts entscheiden über das Vorgehen. Enter startet das Kapitel.',
 'Vertrauen|Die linke Wahl schützt kurz, rechts erleichtert die Aufgabe. Nach einem Sieg bleibt die Entscheidung erhalten. Mit vier Punkten hilft ein Kontakt.',
 'Finale|Spielt 25 Kapitel mit acht neuen Bossen. F öffnet auf der dritten Kapitelkarte die Galerie der acht Enden und zeigt die Bedingungen.',
 'F6 startet eine eigene Vorführung. Die KI trifft ihre Entscheidungen selbst und verändert deinen persönlichen Fortschritt nicht.')

assert n==89,n
entries=[row.split('|')[1:3] for row in (root/'Dokumentation/Modi120.md').read_text('utf8').splitlines() if row.startswith('| ')]
modes=entries[next(i for i,v in enumerate(entries) if v[0].strip()=='Feierabend-Royale'):][:15]
tricks=['Lenke in kurzen Stößen. Wer immer weiter beschleunigt, hat am Kreisrand kaum noch Zeit zu korrigieren.',
 'Öffne die Rollenkarte verdeckt. Sprich dich mit deinem Team erst ab, nachdem alle die eigene Aufgabe gelesen haben.',
 'Plant einen Fluchtweg zum Ausgang, bevor ihr den letzten Schlüssel einsammelt.',
 'Visiere eine Gruppe von der Seite an. Ein geblockter Wurf unterbricht die ganze Serie.',
 'Greift von zwei Seiten an. Wer schon viel Stress hat, wechselt mit einem Mitspieler die Position.',
 'Nutze den ersten Sprung für die nächste Plattform. Der zweite ist deine Reserve, wenn die Flut weiter steigt.',
 'Fehlt euch Durchhaltevermögen, hilft die Erholung. Bei vielen kleinen Gegnern lohnt sich dagegen mehr Kraft.',
 'Wechsle die Richtung und warte nach dem ersten Schlag kurz. Dann fällt dir die Bewegung deiner Kopie leichter auf.',
 'Schaltet zuerst die Gegner aus, die eure Spezialaktionen blockieren. Deckt euch dabei gegenseitig.',
 'Behalte die Anweisung im Auge. Die Aktion aus der letzten Disziplin bringt jetzt nicht unbedingt Punkte.',
 'Wechsle das Versteck, bevor der Sucher die Reihe erreicht. Eine leere Suche verschafft dem Team Zeit.',
 'Sichere auf der letzten Strecke die Kanne. Auf dem Weg zur Mühle hast du noch keine fertige Lieferung zu verlieren.',
 'Nutze die erste Rückgabe zum Ausrichten. Setze den Schlag erst ein, wenn das Paket nah am Schläger ist.',
 'Bremse mit einem Gegenimpuls. In der Schwerelosigkeit trägt dich dein letzter Schub sonst bis zum Rand.',
 'Beobachte den Fortschritt des Azubis. Ein weiterer Treffer kann sein nächstes Finale auslösen.']
for j,(name,rules) in enumerate(modes):
 page('15   /   Spielmodi',name.strip(),'F2   /   Spielregeln. Wähle den Modus und bestätige im Schichtplan mit Enter.')
 shot('neu'+str(29+j),y=111)
 txt('SO SPIELT IHR',28,371,15,'H',D)
 y=body(rules.strip().replace('**',''),28,400,421,12.5,'R',K,6)
 body('F6 startet die Vorführung. F12 zeigt deine Tasten und Gamepad-Aktionen.',28,max(507,y+7),420,11,'B',K,2)
 note(tricks[j],562,67)
def arr(file,sym):
 src=(root/file).read_text('utf8').split(sym+'[]={',1)[1].split('};',1)[0]
 return re.findall(r'"([^"]*)"',src)
people=arr('figuren.hpp','roles')
fin=arr('figuren.hpp','finals')
for start in (33,37,41,45):
 page('16   /   Personal','Team '+str(1+(start-33)//4),'Grundausstattung. Im Chaos Studio kannst du andere Fähigkeiten einstellen.')
 for j in range(min(4,48-start)):
  k=start+j;name,job,move=people[4*k:4*k+3];job={45:"PERSONAL",47:"PROGRAMMFEHLER"}.get(k,job);y=110+127*j
  box(25,y,430,119,K if j%2==0 else B);image('f'+str(k),30,y+1,123)
  txt(name,161,y+16,23,'T',Y,156);txt(job,433,y+22,11,'H',G,119,'r')
  txt('Spezial   /   '+move,161,y+57,12,'B',P,270);txt('Finale    /   '+fin[k],161,y+82,12,'B',P,270)
 if start==45:note('Zu jeder Figur findest du im Menü Extras die Personalakte. Dort kannst du auch mit der gewählten Rolle üben.',523,89)
venues=arr('regeln.hpp','stages')
details=['Halte dich bei Wind an die unteren Plattformen. Die Wirbel bewegen vor allem Figuren in der Luft.',
 'Achte auf die Wasserlinie. Unter Wasser verlierst du Tempo und sinkst langsamer.',
 'Wechsle die Seite, wenn die Herdplatte glüht. Die nächsten Geschosse kommen direkt aus der Küche.',
 'Regalböden sacken ab. Weiche den herabfallenden Paketen schon vor dem Sprung aus.',
 'Die Laufbänder schieben dich zur Mitte. Genau dort kommen die Gewichte herunter.',
 'Links stimmt ihr für eine Schutzpause, rechts für Finalenergie. Die Mehrheit auf der Bühne entscheidet.',
 'Folge dem Geschenk mit den Augen. Bevor es explodiert, bleibt Zeit, den Bereich zu verlassen.',
 'Der Code bewegt die Plattformen in zwei Richtungen. Warte auf die Lieferung oben.',
 'Wechselnde Schwerkraft verändert die Sprunghöhe. Orientiere dich am Pfeil im Hintergrund.',
 'Die leuchtende Linie tastet das Feld ab. Ein Treffer verpixelt deine Figur kurzzeitig.',
 'Die Ladung verschiebt sich mit den Wellen. Springe von der Seite zur Mitte, solange sie nahe liegt.',
 'Blockiere beim Haltewunsch. Sonst wirft dich die Bremsung nach vorne.']
for group in range(4):
 page('17   /   Arenen','Schauplätze '+str(group+1),'F2   /   Arena. Mit G lassen sich die Bühnengefahren umschalten.')
 for j in range(3):
  k=29+3*group+j;y=121+j*166
  shot('arena'+str(k),25,y,210)
  txt(venues[k],251,y+4,17,'T',K,197)
  body(details[k-29],251,y+33,199,11.4,'R',K,6)
guide('Eigene Ansagen','voice110','Eine Probe wird erst durch ausdrückliches Speichern zur Aufnahme.',
 'Aufnehmen|Wähle im Sprachstudio einen Auslöser. Sprich eine kurze Probe und speichere sie mit F3. Bestätige das Überschreiben separat.',
 'Auslöser|Start, erster K. o., Verlängerung und Sieg besitzen getrennte Plätze. Die Ansagen laufen lokal. Aktiver Sprachchat hat Vorrang.',
 'Dateien|Pro Platz sind bis zu sechs Sekunden möglich. Die WAV-Datei verwendet 16 kHz, Mono und 16-Bit-PCM.',
 'Deaktivieren behält die Datei. Benutze online nur freigegebene Aufnahmen. Das Abschalten des Mikrofons bleibt unabhängig davon möglich.')
guide('Bild und Sicherungen','effekte110','Firma   /   Technik & Sicherung. Tab wechselt die Ansicht.',
 'Grafikprofile|Wähle auf der Effektseite mit 1, 2 oder 3 die sparsame, normale oder volle Ausstattung. Einzelne Effekte bleiben separat wählbar.',
 'Reduzierte Bewegung|Die Einstellung für weniger Bewegung hat Vorrang vor den Effekten. Wähle zusätzlich ein Farbprofil für die Platzmarkierungen.',
 'Sicherungen|Vor einem Import prüft das Spiel die Dateien. Neue Sicherungen tragen zusätzlich eine Prüfsumme. Der vorherige Stand bleibt unter VorImport.',
 'Sichere vor dem ersten Start einer neuen Version eine Kopie deines Profilordners. Alte Versionen können neu gespeicherte Daten nicht unbedingt lesen.')
guide('Spielnetz','netz120','F5 öffnet die Verbindung. D führt zur Leitstelle und V zum Spielnetz.',
 'Raum|Der Host erstellt mit H einen Raum und aktiviert in der Leitstelle mit 8 die acht Plätze. Nach der Einladung startet der zweite Druck auf 8.',
 'Besetzung|Im Spielnetz wechseln Q und E die Figur. J erlaubt späteres Nachrücken. W öffnet vor der Runde die gemeinsame Firmenwelt.',
 'Rückkehr|Esc beendet den Großkampf beim Host. Mit 0 geht es zurück zu vier Plätzen, sobald die Plätze fünf bis acht frei sind.',
 'Für den Serverbetrieb, Sprachoptionen und die Grenzen beim Hostwechsel liegt dem Spiel die ausführliche Datei docs / Mehrspieler.md bei.')
assert n==115,n
page('19   /   Die Nachtschicht','Nacht auf dem Campus','Der sechste Bereich im Hauptmenü heißt Nacht.')
shot('start130',y=111)
for i,(num,name) in enumerate([(117,'Campus'),(118,'Eilpost'),(119,'KR-Labor'),(120,'Geheimarchiv'),(121,'Sportredaktion'),(122,'Bühnenregie'),(123,'Storypfade'),(124,'Projekt Nachtschicht'),(125,'Arbeitstag'),(126,'20 neue Modi'),(146,'16 neue Kollegen'),(150,'15 neue Bühnen'),(155,'Pausen-Arcade'),(156,'Soundtrack')]):
 jump(name,num,25+219*(i//7),369+(i%7)*35,208)
guide('Nachts im Betrieb','campus130','Nacht   /   Nacht auf dem Campus. Online-Treffen sind auf Seite 433 erklärt.',
 'Bewegen|Laufe mit WASD oder dem linken Stick durch die Räume. An einer Kante mit Pfeil wechselst du in den nächsten Raum. Tab zeigt den Plan.',
 'Kollegen|Geh nahe heran und drücke die Leertaste für ein Gespräch. G bietet Hilfe an, X beginnt Streit. Die Kollegen merken sich den letzten Ort.',
 'Arbeitszeiten|Jede Sekunde vergeht eine Firmenminute. Die Belegschaft wechselt zwischen Arbeit, Essen, Pause und Heimweg.',
 'Die Figuren auf dem Campus folgen dem Tagesplan. Rita sucht nach schmutzigen Schuhen und Stefan möchte abends mit dir reden.')
guide('Kurierdienst','karte130','Wähle im Plan einen Raum mit der Maus. Die Figur läuft selbstständig bis zum Ziel.',
 'Abholen|Am Empfang oder im Logistikzentrum holst du mit Enter eine Lieferung ab. Das Ziel steht links oben.',
 'Liefern|Betritt die richtige Abteilung. Du bekommst eine Sammelkarte. Die Lieferung zählt als zugestellt. Der Auftrag selbst gilt für diesen Besuch.',
 'Schneller|Nimm mit Enter in der Tiefgarage den Dienstwagen oder starte von der Dachterrasse einen Rundflug zum Empfang.',
 'F6 führt dich automatisch durch die Abteilungen. Drücke erneut F6, um die Steuerung zurückzunehmen.')
guide('Ralfs Labor','nacht38','Jeder erforschte Knoten kostet einen Punkt. Ein Punkt ist von Anfang an verfügbar.',
 'Sammeln|Erkunde zwei neue Räume, stelle eine Eilsendung zu oder schließe vier gewertete Spiele ab.',
 'Entwickeln|Wechsle mit den Pfeiltasten den Zweig. Lerne die Projekte von oben nach unten. Für KR-Architekt brauchst du alle drei Zweige.',
 'Testen|Leertaste startet ein Duell gegen BUG-404. F6 erlaubt einen automatischen Test. Mit Developer Mode startest du mit voller Finalleiste.',
 'Die Vorteile gelten für den Laborkampf. Sie ändern die gemeinsamen Wettbewerbsregeln nicht. Tab öffnet das Büro.')
guide('Geheimarchiv','nacht39','Entdeckungen werden mit deinem Profil gespeichert.',
 'Suchen|Bewege die Markierung mit den Pfeiltasten. Die Einträge 33 bis 72 verraten dir, in welchem Raum du suchen kannst.',
 'Räume|Drücke dort Enter. Jeder Ort hat eine eigene Aktion, von der Essensausgabe über die Dienstkleidung bis zum Labor.',
 'Fundstücke|Einige Entdeckungen hängen von der Uhrzeit ab, andere von deiner Karriere. Schau nach ungewöhnlichen Begegnungen wieder vorbei.',
 'Tipp für Nachteulen. Die Uhr im Campus läuft schneller als deine Windows-Uhr. Besuche Ralf früh am Morgen.')
guide('Sportredaktion','nacht40','Mit Tab wechselst du zwischen Birgit und Chat-Bert.',
 'Ressorts|Oben und unten blättern durch acht Themen. Die Redaktion übernimmt Ergebnisse aus deiner Firmenliga.',
 'Transfer|Links und rechts wählen einen Platz. G wechselt den Tauschpartner. Vor der ersten Begegnung tauscht Enter die beiden Plätze.',
 'Übertragung|Leertaste geht ins Stadion. F6 zeigt mehrere Spiele hintereinander. H öffnet den Zusammenschnitt, wenn eine Aufzeichnung vorliegt.',
 'Acht Ligen mit je acht Figuren spielen 224 Ligaspiele und sieben Pokalspiele. Angefangene alte Spielzeiten laufen mit sechs Figuren je Liga zu Ende.')
guide('Bühnenregie','regie130','Teilt sich ein Projekt mit dem Chaos Studio. B bringt dich zu den übrigen Werkzeugen.',
 'Platzieren|Wähle rechts ein Objekt oder nutze oben, unten und N. 97 Zusätze ergänzen die drei verschiebbaren Plattformen über dem Grundboden.',
 'Bearbeiten|Ziehe Teile mit der Maus oder benutze WASD. Q und E ändern die Breite, G die Gruppe. Entf entfernt ein Teil.',
 'Verbinden|Schlage auf einen Schalter, um Türen derselben Gruppe zu öffnen. Ein Auslöser stellt dagegen das ausgewählte Paket bereit.',
 'T startet einen Test, F6 übernimmt die Plätze. Beim Export mit X sichert das Spiel die vorige Projektdatei. I liest die gespeicherte Fassung ein.')
guide('Verzweigungen','pfad130','Mit Tab wechselst du zwischen Bühne und Kapitelplan.',
 'Kapitel|N legt eine neue Szene an. Im Chaos Studio bestimmst du mit B die Gegner, Ziele, Texte und die Regeln für das ausgewählte Kapitel.',
 'Wege|Wähle das Ausgangskapitel. Rechtsklick auf ein späteres Kapitel verbindet den Sieg. Leertaste wechselt zum Weg bei einer Niederlage.',
 'Korrektur|Entf löst die aktive Verbindung. Die Null bezeichnet den Standardweg. Eine Niederlage wiederholt das Kapitel, ein Sieg führt weiter.',
 'Rücksprünge werden beim Import abgewiesen. Die Projekte enthalten ausschließlich beschreibende Daten.')
guide('Projekt Nachtschicht','story130','Freitag, 21:59 Uhr. Ralf installiert ein Update. Die Ausgänge verriegeln sich.',
 'Start|Öffne Operation Feierabend und drücke Tab bis zur vierten Geschichte. Wähle mit den Pfeiltasten einen Vorschlag und bestätige mit Enter.',
 'Entscheidungen|Behalte die Folgen für deine Verbündeten im Blick. Die Handlung führt durch 30 Kapitel mit zehn Bossen.',
 'Ausgänge|F zeigt die Endengalerie. N und Enter beginnen die Kampagne erneut. Die entdeckten Enden bleiben erhalten.',
 'Die sechs Kampagnen enthalten zusammen 181 spielbare Kapitel. Die KI-Vorführung verändert den eigenen Kampagnenfortschritt nicht.')
guide('Ein normaler Arbeitstag','tag130','06:00 Uhr. Du möchtest heute einfach nur pünktlich nach Hause.',
 'Dienstbeginn|Der Kaffee fehlt, der Drucker streikt und selbst der Flur ist gefährlich. Behalte die Uhr und die aktuelle Aufgabe im Blick.',
 'Eskalation|Nach dem Update häufen sich die Ausfälle. Befolge die Anweisungen auf der Bühne und spare Kraft für die nächste Störung.',
 'Dienstschluss|Die Ausgangstür ist schon in Sicht. Wenn Stefan nach fünf Minuten fragt, lass die Finger auf den Tasten.',
 'Du findest den Arbeitstag direkt unter Nacht. F6 startet ihn mit Computerbesetzung.')
assert n==125,n
entries=[row.split('|')[1:3] for row in (root/'Dokumentation/Modi130.md').read_text('utf8').splitlines() if row.startswith('| ')]
modes=entries[next(i for i,v in enumerate(entries) if v[0].strip()=='Der große Betriebsausflug'):][:20]
tips=['Teilt euch auf. Wer am Bus bleibt, kann die Anzeige der nächsten Aufgabe verfolgen.',
 'Ein kleiner Schub genügt für eine Kurskorrektur. Hebe den Rammstoß für den Rand auf.',
 'Decke den Rückweg. Der nächste Treffer kostet den Träger die gesamte Ladung.',
 'Warte auf dem Weg zum Tor. Die letzte Übernahme ist oft die entscheidende.',
 'Beobachte den Branchenwechsel, bevor du dein Geld ausgibst.',
 'Die Zeit bleibt erhalten. Du musst die Bohne nicht eine ganze Minute am Stück tragen.',
 'Auch nach dem Ausscheiden kannst du am Automaten eingreifen.',
 'Entscheide am Regal, ob du Punkte sammeln oder die anderen durcheinanderbringen willst.',
 'Teste die drei Fahrzeuge mit denselben Kurven. Die Abkürzung lohnt sich bei freier Spur.',
 'Plane den nächsten Sprung, bevor sich der Boden rot färbt.',
 'Legt vor der ersten Runde fest, wer die Leitung übernimmt.',
 'Nehmt zuerst die Programme ins Visier, die eure Spezialaktionen stören.',
 'Nach einem Kontakt bleibt kurz Zeit, um Abstand zum Team zu gewinnen.',
 'Kurz vor dem Ziel ist ein Putt präziser als ein aufgeladener Schlag.',
 'Springt gemeinsam zurück auf die Bühne. Der Abstand entscheidet über den Zug am Kabel.',
 'Beobachte die Landestellen und achte auf Schritte. Auch ein eigener Angriff verrät dich.',
 'Nutze den verlangsamten Moment nach einem Treffer, um die nächste Richtung zu wählen.',
 'Wechsle die Höhe, bevor du die nächste Salve abfeuerst.',
 'Vor jeder vierten Tür lohnt sich ein Blick auf eure verbleibenden Leben.',
 'Eine gewonnene Prügelei reicht nicht. Bleibt in der markierten Zone in der Mehrheit.']
for j,(name,rules) in enumerate(modes):
 page('20   /   Neue Spielmodi',name.strip(),'F2   /   Regeln wählen. F6 startet dieselbe Aufgabe mit Computerbesetzung.')
 shot('neu'+str(44+j),y=111)
 txt('SO SPIELT IHR',28,371,15,'H',D)
 body(rules.strip().replace('**',''),28,400,421,12.4,'R',K,8)
 note(tips[j],562,67)
for start in (48,52,56,60):
 page('21   /   Personal','Nachtdienst '+str(1+(start-48)//4),'F4 öffnet die Personalakten. Nach einem Kampf führt F4 zum KI-Trainer.')
 for j in range(4):
  k=start+j;name,job,move=people[4*k:4*k+3];y=110+127*j
  box(25,y,430,119,K if j%2==0 else B);image('f'+str(k),30,y+1,123)
  txt(name,161,y+12,21,'T',Y,270);txt(job,161,y+41,11,'H',G,255)
  txt('Spezial   /   '+move,161,y+61,12,'B',P,270);txt('Finale    /   '+fin[k],161,y+86,12,'B',P,270)
details=arr('regeln.hpp','taglines')
for group in range(5):
 page('22   /   Nachtschicht','Schauplätze '+str(group+1),'F2   /   Arena. Mit G lassen sich die Bühnengefahren umschalten.')
 for j in range(3):
  k=41+3*group+j;y=121+j*166
  shot('arena'+str(k),25,y,210);txt(venues[k],251,y+4,17,'T',K,197)
  body(details[k]+'.',251,y+33,199,11.4,'R',K,6)
guide('Pausen-Arcade','nacht42','Bei der Nachtschicht bleibt immer Zeit für eine schnelle Runde.',
 'Fangen|Steuere mit Links und Rechts die Figur auf die Spur, auf der das Paket landet.',
 'Ausweichen|Tab startet das Tonerspiel. Wechsle rechtzeitig auf eine freie Bahn. Je länger du durchhältst, desto schneller wird das Spiel.',
 'Sortieren|Noch einmal Tab. Stelle dich auf die Spur, deren Nummer auf dem Paket steht. Die erste Spur liegt links.',
 'Jedes Spiel hat seinen eigenen Rekord. Der Autopilot mit F6 zählt dafür nicht.')
guide('Soundtrack','nacht16','Zentrale   /   Jukebox. Die Musik wird auf deinem PC aus Instrumentenaufnahmen gemischt.',
 'Hören|Blättere mit den Pfeiltasten. Beim ersten Titel schaltet G den Liedtext zum Mitlesen ein und aus.',
 'Mischen|Unter Bild und Sprache regelst du Effekte, Musik und Kommentar getrennt. Der Sprachchat bekommt im Kampf Vorrang.',
 'Abwechslung|Die Musik reagiert auf die Schlussphase und auf besondere Treffer. Eigene Projekte können Tempo und Noten vorgeben.',
 'Die Musikbank gehört zum Spielordner. Entpacke immer das vollständige Archiv zusammen mit dem Unterordner assets.')
assert n==156,n
page('23   /   Montag','Der Montag des Grauens','Operation Feierabend   /   Tab bis zur fünften Geschichte. F6 startet mit Computern.')
shot('story140',y=110)
for j,(name,pno) in enumerate([('Live-Monitor',158),('Firma leiten',159),('Beobachten',160),('Forschungswelten',161),('Kollegen',162),('Schichtschau',163),('Spiele finden',164),('16 neue Modi',165),('Neue Kollegen',181),('Neue Arenen',197)]):
 jump(name,pno,25+219*(j//5),366+34*(j%5),208)
note('40 Kapitel und vier Ausgänge. Wähle Teamschutz oder Tempo. Sichere in den ersten 25 Sekunden die goldene Post. Die Entscheidungen und geretteten Briefe zählen im Finale gegen Dark Ralf.',542,86)
guide('TATARUS live','leben43','Leben   /   Live-Monitor. Auf dem Campus führt L direkt hierher.',
 'Beobachten|Mit den Pfeilen wechselst du zwischen 100 Organismen. Die Kurve zeigt die letzten Pulsproben der gewählten Person.',
 'Begegnen|G hilft, X beginnt Streit, C klärt eine Situation. Die Kontakte wirken auf die soziale Bewertung. Tab zeigt das persönliche Umfeld.',
 'Speichern|S merkt die Sicherung vor. Warte auf „Gesichert“. Beim Profilwechsel und beim Beenden speichert das Spiel automatisch.',
 'Die Werte stammen aus der Simulation. Im Online-Spiel und in Wiederholungen ruht die lokale Simulation.')
guide('Firma leiten','leben44','Mit M kommst du vom Campus in die Firmenleitung.',
 'Investieren|Wähle mit Oben und Unten eine Zeile. Rechts erhöht den Wert, links senkt ihn. Enter kauft oder erhöht um eine Stufe.',
 'Engpässe|Jede funktionierende Linie schafft fünf Arbeitsplätze. Mehr Leute allein helfen wenig, wenn Maschinen ausfallen. Wartung hilft sofort.',
 'Bilanz|Alle 30 Firmenminuten werden die Briefe gezählt. Löhne kosten Geld. Die Kantine und längere Pausen stärken die Moral.',
 'Bei null Moral streikt das Team. Sorge zuerst für Kaffee und plane einen Betriebsausflug ein.')
guide('Zusehen und einsteigen','leben45','Die Zahl im Raum zeigt, wie viele Personen sich gerade dort aufhalten.',
 'Folgen|Wähle eine Person mit den Pfeiltasten. Ihr Raum ist gelb. Enter bringt dich als Besucher dorthin.',
 'Übernehmen|Mit der Leertaste spielst du die gewählte Figur selbst. Tab zeigt im Campus den Plan. Klicke ein Ziel an, um loszulaufen.',
 'Zeitraffer|F6 wechselt zwischen einfachem, zehnfachem, sechzigfachem und hundertfachem Tempo der Firmenuhr. G wechselt das Wetter.',
 'Eine Jahreszeit dauert sieben Firmentage. Der Zeitraffer beschleunigt den Dienstplan. Der Organismus behält seinen eigenen Zeitschritt.')
guide('Forschungswelten','leben46','Jedes Projekt kombiniert eine Bühne mit einem Spielziel.',
 'Wählen|Wechsle die Karte mit den Pfeilen. Unter den Karten siehst du die zugehörige Arena und Regel.',
 'Antreten|Enter startet das Experiment mit Ralf gegen Dr. Bug. Mit F6 übernehmen beide Computer. Esc bringt dich zurück.',
 'Besuchen|Tab bringt dich an den passenden Ort im Campus. Im TATARUS-Zentrum öffnet Enter den Monitor deiner Spielfigur.',
 'Die sechs Versuche gehören zum Spiel. Der TATARUS-Kern steuert die Organismen auch außerhalb der Forschungswelten.')
guide('Kollegen finden','leben47','Mit Links und Rechts blätterst du einzeln, mit Oben und Unten in Achtergruppen.',
 'Personalakte|Die zehn Balken zeigen die Charaktermerkmale. Sie beeinflussen beispielsweise, wie oft jemand Hilfe anbietet.',
 'Erinnerung|Unten siehst du Freundschaften und Streit. Die Gesprächszähler gehören zu deinen Begegnungen auf dem Campus.',
 'Vergleich|Mit Tab wechselst du zum Messbild derselben Person. Beobachte nach einem Streit die Entwicklung von Vorsicht und Initiative.',
 'Probiere es mit Rita und Torsten. Besuche die beiden auf dem Campus und beobachte, wie der Alltag ihre Kontakte verändert.')
guide('Die Schichtschau','leben48','Die Redaktion berichtet über den laufenden Betrieb.',
 'Ressort|Wechsle mit den Pfeilen zwischen zehn Themen. Prüfe bei der Kaffeekrise den Vorrat und in der Werkstatt die Reparaturen.',
 'Nachrichten|Die neuesten Ereignisse erscheinen oben. Lass mit F6 die Zeit schneller laufen und beobachte, wer wem hilft.',
 'Sport|Enter schaltet in die Sportredaktion. H öffnet den Zusammenschnitt, wenn bereits Szenen im Replay-Studio vorliegen.',
 'Die Meldungen entstehen während der laufenden Sitzung. M führt zur Firmenleitung, wo du zum Beispiel den Kaffeepreis ändern kannst.')
guide('Spielsuche','leben49','Für die Suche reichen einige Buchstaben aus dem Namen.',
 'Filtern|Tippe RIT unter Person. Oben und unten blättern durch die Treffer. Entf löscht die Suche. Tab wechselt die Kategorie.',
 'Merken|F2 speichert den markierten Treffer als Favoriten für die aktuelle Kategorie. F3 ruft ihn wieder auf.',
 'Starten|Enter übernimmt die Auswahl und wechselt von Modus zu Person oder Arena. F6 startet mit Computern.',
 'Probiere mit einem neuen Kollegen deine Lieblingsarena aus. Spielmodi mit einer festen Bühne behalten ihren Schauplatz.')
assert n==164,n
doc=(root/'Dokumentation/Modi140.md').read_text('utf8')
modes=[tuple(x.strip() for x in line.split('|')[1:3]) for line in doc.split('## Die 16 neuen Spielmodi')[1].split('## Neue Arenen')[0].splitlines() if line.startswith('| ')][2:]
assert len(modes)==16
tips140=[
 'Verteilt euch auf beide Seiten der Mitte. Plant nach jeder zweiten Antwort Zeit für den zusätzlichen Brief ein.',
 'Ein Partner räumt den Weg zur Tür frei. Sobald sie wechselt, sammelt ihr euch wieder in der Mitte.',
 'Einen umkämpften Tisch zu zweit zu sichern kann mehr Punkte bringen, als sich auf drei Tische aufzuteilen.',
 'Zähle die Tassen in Dreiergruppen. Prüfe nach jedem Schluck deine Steuerung mit einer kurzen Bewegung.',
 'Wenn du den Router erreichen kannst, übernimm die Reparatur. Die anderen bleiben bei ihrem Kamerafeld.',
 'Bleib zwischen Gegner und Kabine. So fällt die Rolle nach einem Treffer auf deinen Rückweg.',
 'Achte nach einer vollen Reihe besonders auf die Pakete über der eigenen Spur.',
 'Lies zuerst den Stationsnamen, dann schlage zu. Ein Fehlversuch kostet mehr Zeit als ein kurzer Stopp.',
 'Wenn Rita näher kommt, wechsle vorübergehend auf eine Plattform. Kehre nach ihrer Passage auf den Boden zurück.',
 'Behalte die rote Fläche im Auge. Beim Rückweg kann sich ein Sprung besser eignen als ein längerer Block.',
 'Lies die Frage vollständig. Schon der erste Treffer am Pult legt deine Antwort fest.',
 'Merke dir die Reihenfolge der Zutaten. Setze den letzten Schlag, wenn jemand in Reichweite ist.',
 'Spiele nach der Einblendung. Du kannst den richtigen Zeitpunkt auch ohne Ton erkennen.',
 'Vergleicht eure Markierungen vor dem Start. Bei gleichen Silhouetten verliert man leicht die eigene Figur aus dem Blick.',
 'Nimm vor der Rückkehr zur linken Seite das Attest mit. Beobachte die Kontrolle bis zum Ende der Visite.',
 'Ralf kann die nächste Ladung abwarten. Die anderen greifen am besten von zwei Seiten gleichzeitig an.']
for j,(name,how) in enumerate(modes):
 page('24   /   Neue Modi',name,'F2   /   Regeln wählen. Mit F6 kannst du eine Runde beobachten.')
 shot('neu'+str(64+j),y=111)
 txt('SPIELZIEL',28,371,15,'H',D)
 body(how,28,400,421,13,'R',K,7)
 note(tips140[j],548,80)
staff=[tuple(v.strip() for v in x.split('|')[1:6]) for x in (root/'Dokumentation/Figuren140.md').read_text('utf8').split('## Ralfs Rücksprung')[0].splitlines() if x.startswith('| ')][2:]
assert len(staff)==16
warnings=arr('figuren.hpp','warning')
for j,(name,move,variants,passive,finish) in enumerate(staff):
 k=64+j
 page('25   /   Personal',name,people[4*k+1]+'    /    PERSONALNUMMER '+str(k+1))
 box(25,112,430,245,B);image('a'+str(k),100,114,260)
 txt('„'+people[4*k+3]+'“',240,373,14,'I',D,421,'c')
 row(1,407,'Spezial   /   '+move,'Alternativen im Figureneditor   •   '+variants)
 row(2,472,'Passiv   /   '+passive,'Finales   •   '+finish)
 note(warnings[k].replace('·','   /   '),552,72,'WARNUNG UND GEGENMITTEL')
guidance=[
 'Behalte die Rohre unter deiner Plattform im Blick. Wechsle rechtzeitig auf den Nachbarsteg.',
 'Warte auf den Moment, in dem beide Aufzüge gleich hoch stehen. So bleibt der zweite Sprung als Reserve.',
 'Halte dich bei hohem Stress auf der Innenseite. Die nächste Welle drückt dich in Richtung Rand.',
 'Nutze den Aufwind zur Rettung. Wer zu früh abspringt, landet über der gewünschten Plattform.',
 'Wähle das nächste Fenster nach seiner Bewegungsrichtung. Springe dorthin, wo es bei der Landung sein wird.',
 'Halte Abstand zum Rand der Trommel. Nutze ihren Schwung nur mit einer freien Landebahn.',
 'Weiche nach einem Treffer unter das nächste Dach aus. An der Spitze bist du besonders leicht zu treffen.',
 'Springe erst vom Steg, wenn er auf dein Ziel zudreht. Plane bei der Landung seine Bewegung mit ein.',
 'Verkürze den Anlauf zur Mitte. Ein früher Richtungswechsel lässt dir mehr Platz zum Abbremsen.',
 'Halte den Rückweg aus der roten Säule frei. Nutze die andere Seite, solange der Alarm läuft.',
 'Rechne beim Aufsetzen mit einem weiteren Sprung. Verlege den nächsten Angriff in die Luft.',
 'Springe gegen den Wind etwas früher. Hebe deinen zweiten Sprung für die Korrektur am Rand auf.',
 'Achte beim Angriff auf die Markierungen unter deinen Füßen. Unterbrich eine Schlagfolge für den nächsten Stern.',
 'Vergleiche bei der Landung beide Seiten. Ein steigender Steg bedeutet auf der Gegenseite eine tiefere Landung.',
 'Kämpfe um die grüne Mitte. Verdränge den Gegner zuerst, bevor du dort deinen eigenen Stress abbaust.',
 'Wechsle die Höhe, sobald die nächste Maus ansetzt. Halte den Sprung bis zur Schussbahn bereit.',
 'Beobachte beide Ränder. Nach dem ersten Lichtbogen kann der nächste Angriff von der anderen Seite kommen.',
 'Lass dir neben jeder Wurzel einen Ausweg. Nutze ihre Bewegung, um eine höhere Ebene zu erreichen.',
 'Sieh vor der Landung nach dem Greifer. Direkt über der Maschine kreuzen die Pakete deine Flugbahn.',
 'Zähle die Impulse. Nutze den Abstand zwischen zwei Pulsen zum Wechsel auf einen anderen Kern.',
 'Bei der Ankündigung sofort die untere Ebene verlassen. Warte oben, bis der Zug durchgefahren ist.',
 'Lass die Welle den ersten Teil der Rettung übernehmen. Steuere am höchsten Punkt zur Bühne zurück.',
 'Gehe früh von der sinkenden Galerie zur Mitte. Von unten ist der Rückweg länger.',
 'Beobachte den Abstand der Stege. Wechsle zur stabileren Seite, solange der Sprung noch kurz ist.']
for j,advice in enumerate(guidance):
 k=56+j
 page('26   /   Bühnen',venues[k],'ARENA '+str(k+1)+'    /    F2 öffnet die Auswahl. G schaltet die Gefahren um.')
 shot('arena'+str(k),y=111)
 txt(details[k],27,376,20,'T',K,426)
 body(advice,28,416,420,13,'R',K,6)
 chapters=[l.split('|') for l in doc.split('## Alle 40 Kapitel')[1].splitlines() if '| '+venues[k]+' |' in l]
 if chapters:
  note('   •   '.join(x[1].strip()+'   '+x[2].strip() for x in chapters),544,84,'IN KAMPAGNE V')
 else:note('Wähle diese Bühne im freien Kampf. Vergleiche die Laufwege mit und ohne eingeschaltete Gefahren.',544,84,'TRAINING')
assert n==220,n
def chapter(title,key,tag,items,tip):
 page('27   /   Dienstag',title,tag)
 shot(key,y=110)
 for i,(name,how) in enumerate(items):row(i+1,369+i*62,name,how)
 note(tip,558,69)
chapter('Willkommen am Dienstag','dienstag54','Der achte Reiter führt zu sieben neuen Bereichen.',[
 ('Die Stadt','Nacht öffnet den Campus. Tab zeigt hundert Orte. Ein Klick startet die Route.'),
 ('Die Zeitschleife','Spielstart über Operation Feierabend. Mit Tab erreichst du das sechste Buch.'),
 ('Der Versuch','Im Neurozentrum liest du Livewerte ab. Im Vergleichslabor laufen zwei eigene Firmen.')],
 '')
for j,pno in enumerate([231,251,271,291]):jump(['Modi','Team','Arenen','Stadt'][j],pno,36+j*102,586,99)
chapter('Neurozentrum','dienstag50','Zehn Stationen mit echten Messwerten aus der laufenden Simulation.',[
 ('Auswahl','Links und rechts wechseln die Person. Oben und unten blättern durch die Stationen.'),
 ('Vergleichen','C merkt die aktuelle Person. Wechsle zur zweiten und öffne die letzte Station.'),
 ('Signale','G sendet Hilfe, X sendet Streit. E schreibt die Messwerte aller Rollen als CSV.')],
 'Die Grafik zeigt bis zu 96 Neuronen und 768 Verbindungen. Die Anordnung ist eine Darstellungshilfe. V pausiert den Dienst.')
chapter('Lebensgeschichten','dienstag51','Die letzten 64 Einträge je Rolle gehören zum jeweiligen Profil.',[
 ('Rückblick','Oben und unten blättern in Achtergruppen. Der jüngste Eintrag steht oben.'),
 ('Besuch','Enter wechselt zum Standort der ausgewählten Person. Gehe für ein Gespräch näher heran.'),
 ('Export','E schreibt die Chroniken aller Mitarbeiter nach Lebenslauf.csv.')],
 'Die Chronik protokolliert Spielereignisse. Den Kontextspeicher des Organismus liest du getrennt im Neurozentrum ab.')
chapter('Ein Kaffee mehr','dienstag52','Zwei getrennte Firmen starten mit denselben Bedingungen.',[
 ('Versuchsaufbau','Wähle mit den Pfeilen die Person und den Startwert. Enter beginnt den Versuch.'),
 ('Einziger Eingriff','Am ersten Tag erhält nur die Person in Firma B zusätzlichen Zuspruch und einen Reiz.'),
 ('Auswertung','Rechts siehst du die Zahl geänderter Antriebswerte. Daneben steht die Pulsdifferenz B minus A.')],
 'Der Puls gehört nur zur gewählten Person. Die Anzeige rundet auf fünf Nachkommastellen. E exportiert beide Reihen in Zeitlinien.csv.')
chapter('Die Sportabteilung','dienstag53','Vier Plätze im Kader, zwölf Wettkämpfe pro Saison.',[
 ('Transfer','Wähle den Kaderplatz und blättere mit Tab durch Kandidaten. T verpflichtet für fünf Credits.'),
 ('Training','G kostet zwei Credits. Jede Stufe gibt zusätzliche Startenergie und Schutz.'),
 ('Wettkampf','Links und rechts wählen die Disziplin. Enter spielt selbst, F6 übernimmt der Computer.')],
 'Ein Sieg gibt drei Punkte, ein Remis einen Punkt. Ab 24 Punkten kommt der Pokal in den Schrank.')
sl(281,8,170,22,K);txt('SPORTARTEN   356 >',368,12,11,'H',Y,None,'c');link(356,281,8,176,23)
chapter('Der Sendeplan','dienstag54','Die Uhr rechts oben zeigt die aktuelle Firmenzeit.',[
 ('Programm','Tab springt zur aktuellen Sendung. Oben und unten wählen einen anderen Termin aus.'),
 ('Zeit','Links und rechts steuern die Uhr mit einfacher, zehnfacher, sechzigfacher oder hundertfacher Geschwindigkeit.'),
 ('Einschalten','Enter startet die gewählte Vorführung, F6 die laufende Sendung.')],
 'Die Firmenzeit gilt für die Spielwelt. Die Körper der Organismen rechnen unabhängig davon in eigenen Schritten.')
chapter('Stadtwerkstatt','dienstag55','Du kannst jeder Rolle einen Termin und einen eigenen Satz geben.',[
 ('Termin','Links und rechts wählen die Rolle. Tab stellt die Stunde ein. Der Termin dauert eine Stunde.'),
 ('Ort','Oben und unten ändern das Ziel. Verletzte Mitarbeiter gehen zuerst zur Behandlung.'),
 ('Dialog','Tippe deinen Satz ein und drücke Enter. Entf löscht Termin und Text.')],
 'Triff die Figur vor Ort. Stelle dich in ihre Nähe und drücke die Leertaste, um mit ihr zu sprechen.')
chapter('KR Developer Control Center','dienstag56','Öffne Dienstag oder tippe ADMIN im Hauptmenü.',[
 ('Ausprobieren','Warte auf TESTKOPIE. Klicke auf eine Zeile für Hilfe. Mit Ein oder Start führst du die Aktion aus.'),
 ('Tippen','Tippe kaff und drücke Tab. Ergänze 999 und bestätige mit Enter. Mit F9 läufst du auf dem Campus im Eiltempo.'),
 ('Beenden','F9 führt zurück. Esc leert die Eingabe, schließt die Hilfe oder beendet den Test.')],
 'Alle 100 Organismen arbeiten hier in einer Kopie. Nur ein angeforderter Export bleibt erhalten. Übungen findest du ab Seite 351.')
chapter('Eigene Musik','nacht16','Die Jukebox bietet 150 Arrangements und eigene Musikplätze.',[
 ('Vorbereiten','Installiere FFmpeg und öffne PowerShell im Spielordner. Verwende eigene WAV-, OGG- oder MP3-Dateien.'),
 ('Importieren','Beispiel für Platz 1 in Profil 1   .\\Musikimport.ps1 -Datei "D:\\Musik\\Lied.ogg" -Titel 1'),
 ('Anhören','I wechselt zwischen Import und Spielmusik. Z wählt einen zufälligen freigeschalteten Titel.')],
 'Der Import speichert bis zu zehn Minuten als lokale Kopie. Weitere Profile wählst du mit -Profil 2, 3 oder 4.')
chapter('Die zweite Zeitlinie','story150','Buch VI enthält sechs Akte mit je zehn Missionen.',[
 ('Abzweigung','T kopiert den Fortschritt im sechsten Buch einmal und wechselt anschließend zwischen beiden Ständen.'),
 ('Entscheidung','Team erhöht den Schutz. Tempo hilft an Schaltern und beim Boss. Sammle die Uhr in den ersten 25 Sekunden.'),
 ('Acht Enden','Entscheidend sind 30 Teamstimmen, 15 gerettete Minuten und die letzte Wahl. F öffnet die Galerie.')],
 'N und Enter starten nur die aktive Zeitlinie neu. Die Kampagnenkopie enthält keine Kopie deiner TATARUS-Organismen.')
def table(src,start,end):
 return [[field.strip().replace('**','') for field in line.split('|')[1:-1]] for line in (root/src).read_text('utf8').split(start,1)[1].split(end,1)[0].splitlines() if line.startswith('| ')][2:]
rules150=table('Dokumentation/Modi150.md','### Die zwanzig','### Büro')
staff150=table('Dokumentation/Figuren150.md','## Neue Kollegen','## Kleiderschrank')
assert len(staff150)==len(rules150)==20
tips=['Nach dem dritten Pult lohnt der direkte Rückweg zum Tor.','Merke dir eine obere Plattform für die nächste Flut.','Lies deine Rolle, ehe du die Tastatur weitergibst.','Warte nach sieben Sekunden in der Mitte auf das nächste Feld.','Halte die Angriffstaste beim Wechsel kurz frei.','Drehe dich vor dem Wurf zum Ziel.','Prüfe erst das Etikett. Eine falsche Abgabe kostet Punkte.','Blocke schon beim ersten roten Signal.','Warte nach dem Sprung mit dem Richtungswechsel bis zur Marke.','Teste eine Disziplin einzeln, bevor du den Zehnkampf startest.','Vermeide den Gang zum Chef mit nur einem Argument.','Wechsle die Plattform, wenn dich die Verfolger einkreisen.','Löse den Angriff kurz vor dem höchsten Punkt aus.','Teilt die Maschinen unter euch auf.','Ein fester Weg durch die erste Minute macht den Vergleich leichter.','Verteilt euch an den beiden Außenseiten.','Beobachte zuvor im Neurozentrum die Initiative der Gegner.','Plane vor jeder neuen Phase eine sichere Landung.','Jede Trainingsphase zählt. Beobachte zwischen den Runden deinen Kader.','Teilt die Aufgaben auf und geht rechtzeitig zur nächsten Station.']
for j,(name,how) in enumerate(rules150):
 page('28   /   Regeln',name,'MODUS '+str(81+j)+'    /    F2 im Schichtplan. F6 startet mit Computerbesetzung.')
 shot('sportwahl' if j==9 else 'neu'+str(80+j),y=111)
 jump('Alle Sportarten' if j==9 else 'So spielst du',356 if j==9 else 376+j,260,361,190)
 txt('SPIELZIEL',28,371,15,'H',D)
 if j==9:how='Wähle eine von zwölf Sportarten oder den Zehnkampf. Alle Anleitungen findest du über die Schaltfläche oben.'
 body(how,28,400,421,12.5,'R',K,8)
 note(tips[j],550,79)
for j,(name,tool,move,finish) in enumerate(staff150):
 k=j+80
 page('29   /   Personal',name,people[4*k+1]+'    /    PERSONALNUMMER '+str(k+1))
 box(25,112,430,245,B);image('a'+str(k),100,114,260)
 txt('„'+people[4*k+3]+'“',240,373,14,'I',D,421,'c')
 row(1,407,'Ausrüstung',tool)
 row(2,472,move,'Finale   /   '+finish)
 note(warnings[k].replace('·','   /   '),552,72,'WARNUNG UND GEGENMITTEL')
for k in range(80,100):
 page('30   /   Schauplätze',venues[k],'ARENA '+str(k+1)+'    /    F2 im Schichtplan. G schaltet die Gefahren um.')
 shot('arena'+str(k),y=111)
 txt(details[k],27,376,20,'T',K,426)
 body(tips[k-80],28,421,420,13,'R',K,5)
 note('Trainingsidee   /   '+rules150[k-80][0]+'. Die zugehörigen Regeln findest du auf Seite '+str(k+151)+'.',545,80)
places=arr('campus.hpp','names')
tasks=arr('campus.hpp','tasks')
assert len(places)==len(tasks)==100
def cityBonus(k):
 for indexes,text in [
  ((46,43,69),'Du bekommst ein Fahrzeug. Prüfe danach deine Fortbewegung.'),
  ((61,),'Die Wohnung wechselt zur nächsten Einrichtung.'),
  ((55,76),'Deine aktuelle Figur erholt sich von einer Verletzung.'),
  ((51,52,59),'Die Vorräte steigen um bis zu 15 Einheiten.'),
  ((62,66,75),'Der Bedarf deiner Figur sinkt auf null.'),
  ((57,78),'Du wechselst zur nächsten Spielfigur.'),
  ((48,65,82,85,91,98),'Die Station behebt eine Störung, falls eine vorliegt.'),
  ((47,63,74,79),'Du setzt die Verschmutzung auf null.'),
  ((53,77),'Die nächste Person in der Figurenliste erhält ein Lob.'),
  ((94,),'Beim allerersten Einsatz vor 6 Uhr gibt es 75 Euro zusätzlich.'),
  ((58,),'Eine Vorratseinheit bringt dir zwei Euro, solange das Lager gefüllt ist.')]:
  if k in indexes:return text
 if k<50 or k in (60,87):return 'Die Produktion steigt um '+str(1+(k-40)%7)+'.'
 if 80<=k<90:return 'Du führst ein Experiment durch und meldest der Figur einen Erfolg.'
 if 70<=k<80:return 'Die Figur wechselt ihre Pose und erhält ein Lob.'
 return 'Die Moral steigt um einen Punkt.' if k%5==0 else 'Die Moral steigt um bis zu '+str(1+(k-40)%5)+' Punkte.'
for k in range(40,100):
 end=40+(k-40+17)%60
 page('31   /   Stadtplan',places[k],'ZEILE '+str(k//10+1)+'    /    SPALTE '+str(k%10+1)+'    /    Tab öffnet den Plan.')
 shot('stadt'+str(k),y=111)
 row(1,370,tasks[k],'Drücke Enter. '+cityBonus(k))
 row(2,445,'Express nach '+places[end],'Ohne laufenden Auftrag erhältst du dieses Ziel. Die Zustellung bringt 25 Euro.')
 note('Links oder rechts   /   '+places[k-1 if k%10 else k+1]+'     •     Eine Reihe höher   /   '+places[k-10],542,79,'ORIENTIERUNG')
assert n==350,n
chapter('Vom Flur ins Büro','firma151-6','Öffne Firma und wähle Firmenrundgang. C führt durch die ausgewählte Tür.',[
 ('Orientieren','Die gelbe Markierung zeigt deine Figur. Mit WASD läufst du. Klicke auf eine freie Stelle, um dorthin zu gehen.'),
 ('Ausprobieren','In der Personalabteilung beantragst du mit Enter Urlaub. Alternativ klickst du auf die Pinnwand in der Mitte.'),
 ('Weitergehen','Tab zeigt den Plan. Klicke auf ein Ziel für die Route. Mit WASD übernimmst du wieder selbst.')],
 'Die Personalabteilung hat Nummer 07. Rechts daneben liegt der Betriebsrat. Dort setzt du eine Pause von 15 Minuten durch.')
chapter('Ein Auftrag im Team','firma151-7','Die Kollegen haben eigene Wege, Aufgaben und Pausen.',[
 ('Kontakt','Klicke einen Kollegen an. In seiner Nähe öffnet die Leertaste das Gespräch. G hilft, X beginnt einen Streit.'),
 ('Botendienst','R nimmt einen Auftrag an. Drücke erneut R, um automatisch zum Ziel zu laufen. Dort schließt Enter den Auftrag ab.'),
 ('Lohn','Du erhältst 35 Euro und verbesserst die Beziehung. Wenn die Arbeit erledigt ist, holst du mit R den nächsten Auftrag.')],
 'Ein Rechtsklick folgt einer Person. Mit WASD löst du die Kamera. L zeigt ihre Werte. Im Test bringt L dich zurück zur Personenauswahl.')
chapter('Ritas Reaktion beobachten','personal151','Öffne im Rundgang mit F9 das Control Center.',[
 ('Auswählen','Tippe person rita und bestätige mit Enter. Mit Bild auf und Bild ab wechselst du zwischen allen 100 Personen.'),
 ('Beobachten','Gib lob ein. Warte einige Sekunden und beobachte Puls und Kontakte. Probiere danach streit und klaeren aus.'),
 ('Vergleichen','Mit folgen begleitest du Rita. F9 führt zurück. Unter Diagnose schreibt export Messwerte und Protokoll ins Profil.')],
 'Im Startmenü zeigt 3 die Deckungsneigung für denselben Angriff vor und nach Streit. Enter löst den Streit aus. Esc verwirft den Versuch.')
chapter('Ein Testduell starten','kampf151','Beide Plätze werden vom Computer gespielt.',[
 ('Besetzen','Gib nacheinander person rita und gegner torsten ein. Bestätige jede Zeile einzeln mit Enter.'),
 ('Vorbereiten','Wähle arena 3 und ereignis 600. Die Pfeile neben den Werten ändern deine Auswahl.'),
 ('Anpfiff','chaos startet den Kampf mit dem gewählten Ereignis. duell startet ohne Chaosereignis. Esc beendet den Kampf.')],
 'Zweimal Zurücksetzen innerhalb von sechs Sekunden lädt eine neue Kopie. Mit Esc im leeren Control Center verlässt du den Test.')
assert n==354,n

# Praxisband. All page numbers below are one-based PDF destinations.
import textwrap
def cards(file):
 return [line.split('|') for line in (root/'Handbuch'/file).read_text('utf8').splitlines() if line.strip()]
names=arr('regeln.hpp','rules')
goals=arr('regeln.hpp','goals')
goals[89]='Zwölf Sportarten oder zehn Disziplinen im Zehnkampf.'
tools=arr('atelier.hpp','tools')
mastery=arr('personal.hpp','mastery')
stats=re.findall(r'0x\w+,0x\w+,(\d+),(\d+)\}',source)
style=re.findall(r'\{(\d+),(\d+),(\d+)\}',source.split('Style style[]={')[1].split('};')[0])
roster=people[::4]
assert all(len(a)==100 for a in (roster,names,goals,tools,mastery,stats,style,warnings,fin,places,venues,details))
groups=[
 ('Sport',360,cards('sport.txt')),
 ('Modi',376,[[names[80+j],'neu'+str(80+j)]+a for j,a in enumerate(cards('modes.txt'))]),
 ('Firma',396,cards('life.txt')),
 ('Praxis',416,cards('play.txt'))]
assert [len(g[2]) for g in groups]==[16,20,20,20]
def az(s):
 return s.upper().replace('Ä','A').replace('Ö','O').replace('Ü','U')
order=sorted(range(100),key=lambda j:az(roster[j]))
def tab(title,num,x,y,w):
 sl(x,y,w-5,24,K,5)
 txt(title,x+w/2,y+6,10.8,'H',Y,w-10,'c')
 link(num,x,y,w,24)
def nav():
 for j,(label,dest) in enumerate([('SPORT',356),('MODI',357),('FIRMA',358),('PRAXIS',359),('TEAM',436)]):
  tab(label,dest,25+j*87,598,82)
def entry(title,num,x,y,w,subtitle='',height=36):
 box(x,y,w,height,K)
 box(x,y,4,height,Y)
 txt(title,x+11,y+7,12.4,'B',P,w-52)
 txt(num,x+w-8,y+7,12,'M',Y,None,'r')
 if subtitle:txt(subtitle,x+11,y+25,10.8,'R',L,w-20)
 link(num,x,y,w,height)
page('Wegweiser','Was suchst du?','Klicke auf eine Zeile. FINDEN führt von jeder Seite hierher zurück.')
directory=[
 ('Alle 100 Personen',436,'Porträts und Meisteraufgaben von A bis Z'),
 ('Alle 100 Spielmodi',541,'Regeln und Ziele in Menüfolge'),
 ('Alle 100 Arenen',551,'Bühnen und Besonderheiten'),
 ('Alle 100 Campusorte',561,'Kartenpositionen und Aktionen'),
 ('Sportmanager',356,'Alle zwölf Disziplinen und Zehnkampf'),
 ('Die 20 neuen Modi',357,'Schritt für Schritt von Modus 81 bis 100'),
 ('Dienstag und TATARUS',358,'Kampagne, Campus und Control Center'),
 ('Kampf, Studio und Online',359,'Techniken, Musik, Headset und Mehrspieler'),
 ('Kampftutorial',643,'Tasten testen und zwölf Übungen spielen'),
 ('Welche Taste war das?',39,'Tastenspiegel und Schnellzugriff'),
 ('Wie ändere ich Tasten?',33,'Persönliche Belegung'),
 ('Wie geht es mit Ralf weiter?',421,'Bart, Compiler und Forschungsformen'),
 ('Wie teste ich die KI?',414,'Zwei Testduelle im Control Center'),
 ('Warum zählt der Sieg nicht?',416,'Voraussetzungen für Personalaufgaben'),
 ('Wie spiele ich zu acht?',432,'Großkampf einrichten'),
 ('Wo ist mein Spielstand?',435,'Profil und Wiederverbindung'),
 ('Aufbaukurs',658,'Stationen 13 bis 24'),
 ('Eingabepuffer',671,'Timing und Kampfzeichen'),
 ('Schild im Großkampf',673,'Block, Wurf und Energie'),
 ('Spielzentrale',674,'Suche, Verlauf und Favoriten')]
for j,(title,num,sub) in enumerate(directory):
 entry(title,num,25+219*(j%2),105+49*(j//2),211,sub,45)
nav()
plain=['PRAXISHANDBUCH UND REGISTER','Die Zahlen verweisen auf die Seiten der bebilderten Ausgabe.','']
plain.extend(f'{num:3}   {title}' for title,num,_ in directory)
for g,(label,start,items) in enumerate(groups):
 page('Wegweiser   /   '+label,['Büro-Olympiade','Neue Spielmodi','Dienstag und TATARUS','Kampf, Studio und Online'][g],
      ['Wähle die Anleitung zu deiner Disziplin.','Über F2 im Schichtplan zur gewünschten Regel.','Vom ersten Termin bis zum unabhängigen Test.','Wähle eine Übung oder eine Frage aus.'][g])
 plain.extend(['',label.upper(),''])
 for j,(title,key,tag,*_) in enumerate(items):
  x=25+219*(j//10);y=109+48*(j%10)
  entry(title,start+j,x,y,211,'',41)
  plain.append(f'{start+j}   {title}')
 if g==0:
  for j,key in enumerate(['sport8','sport11']):
   shot(key,246,399+93*j,207,85,(70,197,1140,465));link(372+3*j,246,399+93*j,207,85)
 nav()
def prose(s):
 plain.append(textwrap.fill(s,76,break_long_words=False,break_on_hyphens=False))
for g,(label,start,items) in enumerate(groups):
 assert n+1==start
 for j,(title,key,tag,a,b,d,tip) in enumerate(items):
  page('Praxis   /   '+label,title,tag)
  shot(key,y=108)
  plain.extend(['',str(n)+'   '+title.upper(),tag,''])
  for ix,line in enumerate((a,b,d)):
   yy=366+55*ix
   mark(ix+1,38,yy+11)
   body(line,63,yy,390,11.9,'R',K,3)
   prose(str(ix+1)+'. '+line)
  note(tip,532,68,'BEFEHL' if key=='nacht16' else 'GUT ZU WISSEN')
  prose('Tipp  '+tip)
  tab('Zur Auswahl',356+g,26,607,116)
  tab('Sport' if n==385 else 'Wegweiser',356 if n==385 else 355,155,607,113)
  if g==1:tab('Kurzregel   '+str(231+j),231+j,283,607,169)
  elif g==0:tab('Tasten   39',39,283,607,169)
  else:tab('Personen   A bis Z',436,283,607,169)
plain.extend(['','ALLE PERSONEN VON A BIS Z',''])
for group in range(5):
 chunk=order[20*group:20*group+20]
 page('Register   /   Personen','Team von A bis Z','Die Nummer rechts öffnet die vollständige Personalakte.')
 for j,i in enumerate(chunk):
  x=25+219*(j//10);y=109+(j%10)*47
  box(x,y,211,43,K);image('f'+str(i),x+1,y+1,44)
  txt(roster[i],x+47,y+7,12.3,'T',P,127)
  txt(people[i*4+1],x+47,y+24,9,'B',L,155)
  txt(441+i,x+204,y+7,12,'M',Y,None,'r')
  link(441+i,x,y,211,43)
  plain.append(f'{441+i}   {roster[i]}  /  {people[i*4+1]}')
 for j in range(5):
  a,b=order[j*20],order[j*20+19]
  tab(roster[a][:3]+' – '+roster[b][:3],436+j,25+j*87,595,82)
for i,name in enumerate(roster):
 job,move,quote=people[4*i+1:4*i+4]
 weight,speed=stats[i]
 reach,recovery,power=style[i]
 page('Personalakte   /   %03d'%(i+1),name,job+'    /    Standardausstattung')
 box(25,109,430,221,K)
 image('f'+str(i),20,126,207)
 for j,(label,value) in enumerate([('WERKZEUG',tools[i]),('SPEZIAL   /   G',move),('FINALE   /   VOLLE LEISTE + G',fin[i])]):
  y=135+j*61
  txt(label,231,y,10.2,'H',G,211)
  txt(value,231,y+17,17,'T',P,210)
 txt('„'+quote+'“',240,341,13,'I',D,424,'c')
 values=[('Tempo',speed),('Gewicht',weight),('Reichweite',reach),('Erholung',recovery),('Kraft',power)]
 for j,(label,value) in enumerate(values):
  x=25+j*87
  box(x,369,82,48,B);txt(label,x+41,375,10.5,'B',P,76,'c');txt(value,x+41,391,18,'T',Y,None,'c')
 txt('Grundwerte   /   Erholung in Spielschritten. Kleinere Werte sind schneller.',26,424,10.8,'B',K,425)
 row(1,455,'Meisteraufgabe',mastery[i])
 cue,_,response=warnings[i].partition('·')
 note(cue.strip()+'    /    '+response.strip(),521,65,'GEGEN '+name+'   •   WARNUNG UND REAKTION')
 tab('A bis Z',436+order.index(i)//20,25,600,94)
 tab('Aufträge',416,127,600,95)
 tab('Atelier',417,230,600,92)
 tab('Teamfinale',420,330,600,125)
 plain.extend(['',str(n)+'   '+name+'   /   '+job,'„'+quote+'“','Werkzeug   '+tools[i],'Spezial   '+move,'Finale   '+fin[i], '   '.join(k+' '+v for k,v in values),'Meisteraufgabe   '+mastery[i],'Gegenmittel   '+warnings[i]])
# Cross-links use the existing chapter pages to preserve external bookmarks.
modePages=[20,20,20,20,21,21,23,22,21,42,42,44,43,44,43,44,43,45,41]
modePages += [59+i//2 for i in range(10)]+list(range(90,105))+list(range(126,146))+list(range(165,181))+list(range(376,396))
arenaPages=[17]*3+[18]*3+[24]+[49]*12+[67]*10+[109+i//3 for i in range(12)]+[150+i//3 for i in range(15)]+list(range(197,221))+list(range(271,291))
cityPages=list(range(571,611))+list(range(291,351))
assert len(modePages)==len(arenaPages)==len(cityPages)==100
cityEffects=(root/'Handbuch/rooms.txt').read_text('utf8').splitlines()
assert len(cityEffects)==40
for g,(heading,titles,desc) in enumerate([('Spielmodi',names,goals),('Arenen',venues,details),('Campusorte',places,tasks)]):
 start=541+10*g
 plain.extend(['',heading.upper(),''])
 for j in range(10):
  page('Register   /   '+heading,heading+'  %02d – %02d'%(10*j+1,10*j+10),
       ['F2 im Schichtplan   /   Die letzten 20 Modi haben zusätzliche Praxisanleitungen.','F2 im Schichtplan   /   G schaltet Bühnengefahren um.','Tab auf dem Campus   /   Reihe '+str(j+1)+' von 10. Die Zahl links gibt den Ort an.'][g])
  for k in range(10):
   i=10*j+k;y=109+47*k
   dest=(modePages,arenaPages,cityPages)[g][i]
   box(25,y,430,43,K if k%2==0 else B)
   txt('%02d'%(i+1),48,y+11,18,'T',Y,None,'c')
   txt(titles[i],77,y+4,13,'H',P,300)
   txt(desc[i],77,y+23,10.6,'R',L,367)
   if dest:
    txt(str(dest)+' >',443,y+6,11.4,'M',G,None,'r');link(dest,25,y,430,43)
   plain.append(f'{i+1:3}   {titles[i]}   /   {desc[i]}   /   S. {dest}')
   if g==2 and i>=40:prose(cityBonus(i)+' Expressziel   '+places[40+(i-40+17)%60]+'.')
  for k in range(10):tab(str(k*10+1),start+k,25+k*43.5,594,39)
assert n==570,n
plain.extend(['','DIE ERSTEN VIER KARTENREIHEN   /   AKTIONEN IM LOKALEN SPIEL',''])
for k,effect in enumerate(cityEffects):
 page('Stadtplan   /   %02d'%(k+1),places[k],'REIHE '+str(k//10+1)+'    /    SPALTE '+str(k%10+1)+'    /    Tab öffnet den Plan.')
 shot('stadt'+str(k),y=109)
 row(1,370,tasks[k],effect,3)
 row(2,450,'Station benutzen','Drücke vor Ort Enter oder klicke auf die Station. Ist dies dein Botenziel, liefert Enter zuerst den Auftrag ab.')
 txt('DIREKT ZU DEN NACHBARN',26,526,11,'H',D)
 for j,(dir,idx) in enumerate([('Links',k-1 if k%10 else -1),('Rechts',k+1 if k%10<9 else -1),('Oben',k-10),('Unten',k+10)]):
  if idx>=0:
   x=25+(j%2)*219;y=547+(j//2)*40
   entry(dir+'   /   '+places[idx],cityPages[idx],x,y,211,'',35)
 plain.append(str(n)+'   '+places[k]+'   /   '+tasks[k])
 prose(effect)
assert n==610,n
chapters=[s.split('|') for s in (root/'Handbuch/konzern160.txt').read_text('utf8').splitlines() if s]
assert len(chapters)==21
games=[s.strip('|').split('|') for s in (root/'Dokumentation/Personal160.md').read_text('utf8').split('## Zehn Minispiele')[1].splitlines() if s.startswith('| ')][1:]
assert len(games)==10
for name,instructions,bonus in games:
 chapters.append([name.strip(),instructions.strip(),'Mit Enter selbst starten oder mit F6 die CPU übernehmen lassen. Fünf Treffer in 35 Sekunden bringen den Bonus. Drei Fehler beenden die Runde.','Gewinn bei Erfolg   /   '+bonus.strip()])
page('Konzern 2.0.0','Die Konzernzentrale','B in der Firmenleitung oder im Beobachtermodus öffnet die Zentrale.')
plain.append('KONZERNZENTRALE   /   2.0.0')
for i,(title,first,second,tip) in enumerate(chapters):
 entry(title,612+i,25+(i//16)*219,105+(i%16)*33,211,'',30)
 plain.append(str(612+i)+'   '+title)
image('f10',332,602,28)
for i,(title,first,second,tip) in enumerate(chapters):
 page('Konzern 2.0.0',title,'Q und E wechseln die Seite. Esc führt zurück. Für die Übersicht unten auf Konzern klicken.')
 shot('konzern'+(str(i) if i<20 else 'Welt' if i==20 else 'spiel'+str(i-21)))
 row(1,362,'So geht es',first,4)
 row(2,456,'Am Zug',second,4)
 note(tip,549,78)
 txt('KONZERN   /   611',175,13,9,'H',K,65,'c');link(611,141,8,66,21)
 plain.append(str(n)+'   '+title)
 for s in (first,second,tip):prose(s)
assert n==642,n
# Tutorial screenshots come from the same training states as the live game.
course_pages=[
 ('Gerät wählen','kursWahl','Spielen  /  Kampftutorial  /  Vor dem ersten Schlag',
  'Dein Platz','Öffne unter Spielen den ersten Eintrag Kampftutorial. Die Auswahl schlägt das verfügbare Gerät von P1 vor. Ohne passende Zuordnung beginnt sie mit Tastatur 1.',
  'Deine Wahl','Wechsle mit den Pfeilen zwischen Tastatur 1, Tastatur 2 und angeschlossenen Controllern. Enter oder A startet den Kurs. Diese Gerätewahl gilt nur für die Übungen.',
  'F12 oder Y öffnet die Belegung. Mit F3 oder X kannst du die Tasten vor dem ersten Kampf testen.'),
 ('Tastenbelegung','kursTasten','F12 oder Y  /  Auch über Zentrale und Tastenbelegung erreichbar',
  'Eine Aktion ändern','Die passende Spalte ist vorausgewählt. Klicke ein Feld an oder wähle es mit Steuerkreuz und A. Drücke die neue Taste. Eine bereits belegte Taste tauscht ihre Aktion.',
  'Speichern oder verwerfen','F2 oder Start speichert für das gesamte Spiel. Esc oder Back bricht eine laufende Eingabe ab. Danach verwirft Esc oder B den Entwurf. Entf oder Y lädt den Standard zum Speichern.',
  'Alle Controller teilen eine Belegung. Stick und Steuerkreuz bleiben fest. Die Sprechtaste erlaubt am Pad LT, RT, LS oder RS.'),
 ('Steuerung testen','kursTest','F3 oder X  /  Sieben Aktionen ohne Gegner ausprobieren',
  'Prüfe deine Eingaben','Halte nacheinander jede Taste. Das passende Feld leuchtet auf. Probiere dann Block und Angriff gemeinsam. Beide Felder sollten gleichzeitig reagieren.',
  'Zurück zum Start','Esc oder Back führt zur Gerätewahl. Ändere bei Bedarf mit F12 oder Y die Belegung erneut. Mit Enter oder A beginnst du das Tutorial mit deinen gespeicherten Tasten.',
  'Die nächsten Seiten zeigen die Standardbelegung. Bei eigenen Tasten gilt immer die Anzeige oben im Spiel.'),
 ('Nach links laufen','kurs1','01 / 12    •    A    /    Pfeil links    /    Stick oder Kreuz links',
  'Finde Klaus','Du steuerst den roten P1. Die senkrechte gelbe Linie links von Klaus ist dein Ziel. Torsten wartet auf der anderen Seite.',
  'Laufen statt tippen','Halte die Richtung links, bis Klaus die Linie erreicht. Lass die Taste danach los. Bei Erfolg füllt sich ein Abschnitt der Fortschrittsanzeige.',
  'Reagiert Klaus nicht? Prüfe oben die gewählte Tastatur. Esc oder Start pausiert. Q oder B führt aus der Pause zum Schichtplan.'),
 ('Nach rechts laufen','kurs2','02 / 12    •    D    /    Pfeil rechts    /    Stick oder Kreuz rechts',
  'Wechsle die Richtung','Die Markierung steht jetzt rechts von Klaus. Lass links los und halte rechts bis zur Linie. Auf dem Controller genügt der linke Stick oder das Steuerkreuz.',
  'Orientiere dich am Ziel','Bei jeder neuen Übung werden die Figuren neu aufgestellt. Achte auf den roten P1 und lies die nächste Aufgabe am oberen Bildschirmrand.',
  'R wiederholt eine Station. Am Controller drückst du erst Start für die Pause und dann X für einen neuen Versuch.'),
 ('Der erste Sprung','kurs3','03 / 12    •    W    /    Pfeil oben    /    A am Controller',
  'Hebe ab','Lass die Richtung los und drücke einmal auf Springen. Für diese Übung reicht es, den Boden zu verlassen. Du musst keine Plattform treffen.',
  'Lass wieder los','Ein gehaltener Knopf zählt als ein Sprung. Erst wenn du loslässt, kann das Spiel den nächsten Tastendruck erkennen.',
  'Am Controller ist A die Standardtaste zum Springen. Das Steuerkreuz nach oben ersetzt sie im Kampf nicht.'),
 ('Doppelsprung','kurs4','04 / 12    •    Springen, loslassen und in der Luft erneut springen',
  'Nutze den zweiten Sprung','Drücke die Sprungtaste kurz und lass sie los. Drücke sie nahe dem höchsten Punkt erneut. Klaus bekommt noch in der Luft neuen Auftrieb.',
  'Wenn der zweite Sprung fehlt','Wartest du bis zur Landung, zählt die Eingabe als neuer erster Sprung. Probiere beide Tastendrücke mit einer kürzeren Pause.',
  'Später hilft dir der zweite Sprung bei der Rückkehr zur Bühne. Bewahre ihn dafür auf, wenn du nahe am Rand kämpfst.'),
 ('Der erste Treffer','kurs5','05 / 12    •    F    /    K    /    X',
  'Halte Blickkontakt','Klaus steht bereits vor Torsten. Drücke Angriff einmal, ohne wegzulaufen. Der Kurs zählt einen Treffer. Ein Schlag in die Luft reicht nicht.',
  'Lies den Stresswert','Die Prozentzahl unter Torsten zeigt seinen Stress. Mit wachsendem Stress fliegt er weiter. Erst wenn er das Spielfeld verlässt, verliert er ein Leben.',
  'Hast du dich weggedreht? Gehe kurz auf Torsten zu, lass die Richtung los und drücke die Angriffstaste erneut.'),
 ('Ladeschlag','kurs6','06 / 12    •    H    /    J    /    RB',
  'Baue Kraft auf','Bleib bei Torsten und halte Ladeschlag. Der schmale Balken unter der Aufgabenanzeige wächst. Warte auf die Aufforderung zum Loslassen.',
  'Triff mit Schwung','Lass die Taste los, während Torsten in Reichweite steht. Ein zu kurzer Schlag kann treffen, ohne die Aufgabe zu erfüllen. Wiederhole die Station bei Bedarf mit R.',
  'Halte nur Ladeschlag. Drückst du gleichzeitig Angriff, kann Klaus eine andere Technik ausführen.'),
 ('Blocken','kurs7','07 / 12    •    S    /    Pfeil unten    /    B',
  'Warte auf Torsten','Bleibe am Boden und lass beide Richtungen los. Halte ab dem Ende des Countdowns Block, bis Torstens Schlag am Schild abprallt.',
  'Schütze dich gezielt','Der Kurs zählt den abgewehrten Treffer. Wer zu früh loslässt, kassiert den Schlag. Bewegst du dich gleichzeitig, rollst du aus dem Weg.',
  'Ein dauerhafter Block bricht. Lass nach dem Treffer kurz los, damit sich die Verteidigung wieder erholt.'),
 ('Ausweichrolle','kurs8','08 / 12    •    S + D    /    Unten + Rechts    /    B + rechts',
  'Erst schützen','Halte am Boden die Blocktaste. Drücke dann eine Richtung, während der Block noch aktiv ist. Klaus rollt schnell zur Seite.',
  'Wieder auf die Füße','Lass die Tasten nach der Rolle los. Prüfe, auf welcher Seite der Gegner steht, bevor du den nächsten Schlag ansetzt.',
  'Läufst du nur, war der Block noch nicht aktiv. Bleib kurz stehen und beginne mit der Blocktaste.'),
 ('Einen Block knacken','kurs9','09 / 12    •    S + F    /    Unten + K    /    B + X',
  'Torsten macht dicht','Bleibe direkt vor Torsten. Lass die Richtung los. Halte nach dem Countdown Block und drücke sofort Angriff dazu, solange Torsten selbst blockt.',
  'Wurf statt Schlag','Der Wurf durchbricht den gegnerischen Block. Für diese Aufgabe muss der Wurf Torsten während seines Blocks erwischen.',
  'Rollst du vorbei? Bring den Stick in die Mitte. Auf der Tastatur darf weder links noch rechts gedrückt sein.'),
 ('Spezial und Finale','kurs10','10 / 12    •    G    /    L    /    Y',
  'Spezial landen','Drücke Spezial einmal und triff Torsten. Lass danach los. Für den zweiten Teil der Übung füllt das Spiel die gelbe Leiste auf.',
  'Das Finale auslösen','Sobald die Leiste voll ist und der Hinweis wechselt, drücke Spezial erneut. Auch das Finale muss treffen. In normalen Runden baust du die Leiste durch Treffer auf.',
  'Keine zweite Taste nötig. Spezial und Finale teilen sich einen Knopf. Entscheidend ist der Füllstand.'),
 ('Rettung am Rand','kurs11','11 / 12    •    G und D    /    L und Rechts    /    Y und rechts',
  'Reagiere bei LOS','Klaus beginnt links außerhalb der Bühne. Warte auf das Startsignal und drücke sofort Spezial. Halte dabei die Richtung nach rechts zur Bühne.',
  'Sicher landen','Steuere weiter nach rechts, bis du wieder auf einer Plattform stehst. Die Aufgabe zählt erst nach dem Rettungsmanöver und der Landung.',
  'Zu früh gedrückt? Lass Spezial vor dem nächsten Startsignal los. Ein durchgehend gehaltener Knopf löst keinen neuen Versuch aus.'),
 ('Probezeit bestehen','kurs12','12 / 12    •    Klaus gegen Torsten    /    Ein Leben pro Figur',
  'Kämpfe um die Bühne','Treibe Torsten mit kurzen Treffern zum Rand. Blocke seinen Gegenschlag und nutze einen Ladeschlag oder ein Spezial, wenn er vor dir steht.',
  'Dein erster Feierabend','Befördere Torsten aus dem Feld und bleib selbst im Spiel. Bei einer Niederlage kannst du es erneut versuchen. Nach dem Sieg geht es zum Schichtplan.',
  'Tab oder Back überspringt eine Station. Erster Arbeitstag bleibt als eigener Kurs mit getrenntem Fortschritt erhalten.')]
assert len(course_pages)==15
plain.extend(['','KAMPFTUTORIAL   /   643–657'])
for title,keyname,tag,h1,s1,h2,s2,tip in course_pages:
 page('Kampftutorial',title,tag)
 shot(keyname,y=111)
 row(1,367,h1,s1,4)
 row(2,458,h2,s2,4)
 note(tip,549,78)
 plain.extend(['',str(n)+'   '+title,tag,h1,s1,h2,s2,tip])
assert n==657,n
more=[line.split('|') for line in (root/'Handbuch/kampf.txt').read_text('utf-8-sig').splitlines() if line]
assert len(more)==18
plain.extend(['','AUFBAUKURS, KAMPFHILFEN UND SPIELZENTRALE   /   658–675'])
for title,keyname,tag,h1,s1,h2,s2,tip in more:
 page('Aufbaukurs' if n<670 else 'Kampfhilfen' if n<673 else 'Spielzentrale',title,tag)
 shot(keyname,y=111)
 row(1,367,h1,s1,4)
 row(2,458,h2,s2,4)
 note(tip,549,78)
 plain.extend(['',str(n)+'   '+title,tag,h1,s1,h2,s2,tip])
assert n==675,n
days=[line.split('|') for line in (root/'Handbuch/mittwoch170.txt').read_text('utf-8-sig').splitlines() if line]
plain.extend(['','MITTWOCH   /   VERSION 2.0.0'])
for i,(title,keyname,tag,h1,s1,h2,s2,tip) in enumerate(days):
 page('Mittwoch   /   2.0.0',title,tag)
 shot(keyname,y=111)
 row(1,367,h1,s1,4)
 row(2,458,h2,s2,4)
 note(tip,549,78)
 plain.extend(['',str(n)+'   '+title,tag,h1,s1,h2,s2,tip])
 if i==0:
  for j,(name,pg) in enumerate([('Stadt',677),('Karriere',680),('Fonds',685),('Kampagne',690),('Liga',692),('Labor',695)]):
   xx=24+j*72;box(xx,334,70,23,K);txt(name,xx+35,339,10,'H',Y,65,'c');link(pg,xx,334,70,23)
assert n==698,n
edition=json.loads((root/'Handbuch/Neu190.json').read_text('utf8'))
assert len(edition)==42
for i,key in enumerate(['create190','join190','voice110','action190','closed190','lang190']):
 title,tag,h1,s1,h2,s2,tip=edition[i*7:i*7+7]
 page('2.0.0',title,tag)
 if i==4:
  shot('safe190',27,108,426,120,(0,0,1280,361))
  shot('closed190',27,234,426,100,(0,0,1280,300))
 else:shot(key,y=108)
 for j in range(6):
  xx=26+72*j
  box(xx,349,69,16,Y if i==j else K)
  txt(str(699+j),xx+34,351,10,'B',K if i==j else P,62,'c')
  link(699+j,xx,349,69,16)
 row(1,370,h1,s1,4)
 row(2,458,h2,s2,4)
 note(tip,549,78)
 plain.extend(['',str(n),title,tag,h1,s1,h2,s2,tip])
assert n==704,n
for i,(title,tag,key,controls,tip) in enumerate(json.loads((root/'Handbuch/Neu200.json').read_text('utf8'))):
 page('2.0.0',title,tag)
 shot(key,y=105)
 for j in range(6):
  xx=26+72*j
  box(xx,349,69,16,Y if i==j else K)
  txt(str(705+j),xx+34,351,10,'B',K if i==j else P,62,'c')
  link(705+j,xx,349,69,16)
 plain.extend(['',str(n),title,tag])
 for m,(keycap,label) in enumerate(controls):
  xx=26+216*(m%2);yy=381+40*(m//2)
  box(xx,yy,207,33,K)
  box(xx,yy,66,33,Y)
  txt(keycap,xx+33,yy+11,11,'B',K,60,'c')
  txt(label,xx+137,yy+10,12,'B',P,130,'c')
  plain.extend([keycap,label])
 note(tip,549,78)
 plain.append(tip)
assert n==710,n

prefix=(root/'Handbuch/Einstieg.txt').read_text('utf8').split('\nPRAXISHANDBUCH UND REGISTER\n',1)[0].rstrip()
prefix='\n\n'.join(('LAN   /   EPOST14    •    KRVN   >   699\n' if p.startswith('Alle verwenden Version') else '')+local(p) for p in prefix.split('\n\n'))
plain=[local(v) for v in plain]
prefix='E-POST CHAOS   /   2.0.0\n705   '+local('KI-Marathon')+'   /   710   '+local('Firmenrundgang')+'\n699   '+local(edition[0])+'   /   702   '+local(edition[21])+'   /   703   '+local(edition[28])+'   /   704   '+local(edition[35])+'\n\n'+prefix
if args.extract:
 (root/'Handbuch/segmente.json').write_text(json.dumps(list(local.used),ensure_ascii=False,indent=1)+'\n','utf8')
 print(len(local.used),'unique segments')
else:
 report={'locale':args.locale,'total':len(local.used),'missing':sorted(local.missing),'glyphs':sorted(unmapped),'pages':n,'titles':outline_titles,'draft':args.draft}
 (outdir/'Handbuchbericht.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),'utf8')
 if (local.missing or unmapped) and not args.draft:
  raise ValueError(f"{len(local.missing)} missing segments, unsupported characters {sorted(unmapped)}")
 (out.parent/'Spielanleitung.txt').write_bytes((prefix+'\n\n'+'\n'.join(plain)+'\n').encode('utf8'))
 c.save()
