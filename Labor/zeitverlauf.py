"""Plot measured tick-to-present time and full present intervals. No interpolation or clipping."""
import csv
from pathlib import Path
import math
import statistics
import sys
import xml.etree.ElementTree as ET

root = Path(sys.argv[1])
def load(path):
    with (root/path).open(encoding='utf-8-sig', newline='') as src:
        return list(csv.DictReader(src))

current = load('Praxis/Bilderzeit.csv')
old = load('Zwischen/Stand081/Praxis/Bilderzeit.csv')
timing = load('Praxis/Bildabstand.csv')
for i,(a,b,c) in enumerate(zip(current,old,timing,strict=True)):
    if str(i)!=a['step'] or c['step']!=a['step'] or any(a[k]!=b[k] for k in ('step','scene','voice','fx')):
        raise ValueError(('Abweichende Last',i))

def ms(values):
    return [sum(float(row[k]) for k in ('tick_us','render_us','present_us'))/1000 for row in values]
cur = ms(current)
prior = ms(old)
period = [int(x['interval_ns'])/1e6 for x in timing]
limit = 1000/60
peak = max(25, math.ceil(max(*prior,*cur,*period)/5)*5)
def de(v):
    return f'{v:.2f}'.replace('.',',')

svg = ET.Element('svg',xmlns='http://www.w3.org/2000/svg',viewBox='0 0 1160 685',width='1160',height='685')
def tag(t,**attrs):
    return ET.SubElement(svg,t,{k.replace('_','-'):str(v) for k,v in attrs.items()})
ink='#14162b'
def label(x,y,s,size=15,color=ink,weight=400,anchor='start'):
    tag('text',x=x,y=y,fill=color,font_size=size,font_weight=weight,font_family='Segoe UI, Arial, sans-serif',text_anchor=anchor).text=s

tag('rect',width=1160,height=685,fill='#fffbef')
tag('rect',width=1160,height=81,fill=ink)
label(35,32,'E-POST CHAOS    /    WINDOWS x64    /    DIRECT3D 11    /    VSYNC 1',14,'#ffd322',700)
label(35,64,'Wie lange dauert ein Bild?',27,'white',700)
label(1128,54,'2.160 Schritte   ·   60 Hz',18,'white',600,'end')
def x(j):
    return 78 + j*800/2160
for i,(name,series,clr) in enumerate([('0.8.1   ·   Simulation bis Ende der Ausgabe',prior,'#45577b'),
                                       ('0.8.2   ·   Simulation bis Ende der Ausgabe',cur,'#007570'),
                                       ('0.8.2   ·   Abstand zwischen zwei Rückgaben einschließlich Eingabepause',period,'#72409a')]):
    top = 151+165*i
    def y(v):
        return top+98-v*98/peak
    label(35,top-29,name,17,ink,700)
    for start,end,shade,phase in [(0,780,'#edeadd','ohne Sprache'),(780,1560,'#e1ebed','mit Sprache'),(1560,2160,'#efe5d7','Rückblick')]:
        tag('rect',x=x(start),y=top,width=x(end)-x(start),height=98,fill=shade)
        label(x((start+end)/2),top-7,phase,13,anchor='middle')
    for v in [0,limit,peak]:
        label(68,y(v)+4,'16,67' if v==limit else str(v),12,'#b22327' if v==limit else ink,600,'end')
    tag('polyline',points=' '.join(f'{x(j):.2f},{y(v):.2f}' for j,v in enumerate(series)),fill='none',stroke=clr,stroke_width=1.2)
    tag('line',x1=x(0),x2=x(2160),y1=y(limit),y2=y(limit),stroke='#b22327',stroke_dasharray='6 5',stroke_width=1)
    for j,v in enumerate(series):
        if v>limit and (i==1 or v>limit+1):
            tag('circle',cx=x(j),cy=y(v),r=2.7,fill='#b22327')
    label(910,top+18,f'{sum(v>limit for v in series)} über dem Limit',18,ink,700)
    label(910,top+50,'Median   '+de(statistics.median(series))+' ms')
    label(910,top+76,'Maximum   '+de(max(series))+' ms')
label(35,630,'Alle Zeiten in ms. Die gestrichelte Linie liegt bei 1.000/60 ms. Jeder Datenpunkt entspricht einem Messschritt.',15,ink,600)
label(35,656,'Die dritte Reihe umfasst auch das Warten vor der Eingabe. Gemessen wurden Rückgaben im Programm, keine Monitorbilder.',14)
ET.ElementTree(svg).write(root/'Praxis/Zeitverlauf.svg',encoding='utf-8',xml_declaration=True)
