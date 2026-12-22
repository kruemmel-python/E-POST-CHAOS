"""Verify the rendered handbook and all internal PDF destinations with pypdf."""
from pathlib import Path
import re
import sys
from pypdf import PdfReader

root = Path(__file__).resolve().parents[1]
pdf = Path(sys.argv[1]) if len(sys.argv)>1 else root/'output/pdf/Spielanleitung.pdf'
book = PdfReader(pdf, strict=True)
plain = pdf.with_suffix('.txt').read_text('utf8')
assert len(book.pages)==len(book.outline)==710
ids = {p.indirect_reference.idnum:i for i,p in enumerate(book.pages,1)}
def values(file, symbol):
    body = (root/file).read_text('utf8').split(symbol+'[]={',1)[1].split('};',1)[0]
    return re.findall(r'"([^"]*)"',body)
def clean(s):
    return ''.join(s.upper().split())
pages,links = {},{}
for i,p in enumerate(book.pages,1):
    assert book.get_destination_page_number(book.outline[i-1])==i-1
    pages[i] = clean(p.extract_text())
    assert pages[i] and '\ufffd' not in pages[i], i
    links[i] = []
    for ref in p.get('/Annots',[]):
        a = ref.get_object()
        x,y,u,v = a['/Rect']
        assert 0<=x<u<=480 and 0<=y<v<=679,(i,a)
        links[i].append(ids[a['/Dest'][0].idnum])
    assert 355 in links[i] and 2 in links[i],i
    if 1<i<710:
        assert i+1 in links[i],i
    if 360<=i<=540 or i>=571:
        assert p['/Resources'].get('/XObject'),i
assert set(range(1,711))-{1} <= set(sum(links.values(),[]))
language=str(book.trailer["/Root"].get("/Lang","de-DE"))
assert '2.0.0' in book.metadata.title and '2.0.0' in plain and '1.8.0' not in plain
assert 705 in links[2]
for j in range(705,711):
    assert set(range(705,711))<=set(links[j]) and str(j) in plain
assert all(699 in links[k] for k in (2,25,26,27))
for j in range(699,705):
    assert set(range(699,705))<=set(links[j]) and str(j) in plain
assert len(book.pages[702]['/Resources']['/XObject'])>=2
if language!='de-DE':
    import json
    from lokal import LOCALES
    report=json.loads((pdf.parent/'Handbuchbericht.json').read_text('utf8'))
    assert language in LOCALES and language==report["locale"]
    assert report["total"]==len(json.loads((root/'Handbuch/segmente.json').read_text('utf8')))
    assert not report["draft"] and not report["missing"] and not report["glyphs"]
    assert plain.strip() and '\ufffd' not in plain
    assert [entry.title for entry in book.outline]==report['titles']
    assert len(book.pages)==report['pages']
    for ix in range(1,711):
        assert len(pages[ix])>=8,ix
    assert set(range(441,541))<=set(sum([links[i] for i in range(436,441)],[]))
    for n,count,first in [(356,16,360),(357,20,376),(358,20,396),(359,20,416)]:
        assert set(range(first,first+count))<=set(links[n])
    assert set(range(612,643))<=set(links[611])
    for i in range(612,643): assert 611 in links[i]
    for i in (2,3,355): assert 643 in links[i]
    assert {658,671,673,674}<=set(links[355]) and 658 in links[2]
    assert 676 in links[2] and {677,680,685,690,692,695}<=set(links[676])
    assert sum(map(len,links.values()))>=4695
    print(language,len(pages),'Seiten,',sum(map(len,links.values())),'interne Links,',report['total'],'Textsegmente geprüft.')
    sys.exit(0)
roles = values('figuren.hpp','roles')
gear = values('atelier.hpp','tools')
finals = values('figuren.hpp','finals')
mastery = values('personal.hpp','mastery')
people = set(sum([links[i] for i in range(436,441)],[]))
assert all(len(a)==100 for a in [gear,finals,mastery,roles[::4]])
for i in range(100):
    n = 441+i
    assert n in people
    for word in [roles[i*4],roles[i*4+1],roles[i*4+2],gear[i],finals[i],mastery[i]]:
        assert clean(word) in pages[n],(n,word)
        assert word in plain,(n,word)
for start,labels in [(541,values('regeln.hpp','rules')),(551,values('regeln.hpp','stages')),(561,values('campus.hpp','names'))]:
    assert len(labels)==100
    for i,name in enumerate(labels):
        n = start+i//10
        assert clean(name) in pages[n] and name in plain,(n,name)
        dest = links[n][4+i%10]
        if start==561 or start==551 and i>=56 or start==541 and i>=29:
            assert clean(name) in pages[dest],(n,dest,name)
for n,count,first in [(356,16,360),(357,20,376),(358,20,396),(359,20,416)]:
    assert set(range(first,first+count))<=set(links[n])
for i,name in enumerate(values('modidaten.hpp','sportNames')):
    assert clean(name) in pages[364+i],name
assert set(range(612,643))<=set(links[611])
for i in range(612,643): assert 611 in links[i]
for i,title in enumerate(values('vorstand160.hpp','tabs')): assert clean(title) in pages[612+i if i<20 else 685+i-20]
for i in (2,3,355): assert 643 in links[i]
for i in range(643,658):
    assert 'KAMPFTUTORIAL' in pages[i] and str(i)+'   ' in plain,i
    if i>=646: assert f'{i-645:02}/12' in pages[i],i
assert 'TASTENBELEGUNG' in pages[644] and 'STEUERUNGTESTEN' in pages[645]
assert {658,671,673,674}<=set(links[355]) and 658 in links[2]
for i,line in enumerate((root/'Handbuch/kampf.txt').read_text('utf-8-sig').splitlines(),658):
    title=line.split('|')[0]
    assert clean(title) in pages[i] and str(i)+'   '+title in plain,i
    if 659<=i<=670: assert f'{i-646}/24' in pages[i],i
assert 676 in links[2] and {677,680,685,690,692,695}<=set(links[676])
for i,line in enumerate((root/'Handbuch/mittwoch170.txt').read_text('utf-8-sig').splitlines(),676):
    title=line.split('|')[0]
    assert clean(title) in pages[i] and str(i)+'   '+title in plain,i
print(len(pages),'Seiten,',sum(map(len,links.values())),'interne Links, 100 Personalakten, 300 Registereinträge und 76 Praxisanleitungen geprüft.')
