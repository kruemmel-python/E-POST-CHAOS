"""Generate web manuals from the game's 20 illustrated PDF and text editions."""
from pathlib import Path
import json,sys,re,unicodedata
import pymupdf as pdf
from concurrent.futures import ProcessPoolExecutor

import pymupdf as pdf
def optimize(src):
    for i in range(1,src.xref_length()):
        if src.xref_get_key(i,"Subtype")[1]!="/Image" or src.xref_get_key(i,"ColorSpace")[1]!="/DeviceRGB":continue
        if src.xref_get_key(i,"Filter")[1]=="/DCTDecode":continue
        pm=pdf.Pixmap(src,i)
        while pm.width>1100 or pm.height>1100: pm.shrink(1)
        data=pm.tobytes("jpeg",jpg_quality=84)
        if len(data)>=len(src.xref_stream_raw(i)):continue
        src.update_stream(i,data,compress=False)
        src.xref_set_key(i,"Width",str(pm.width))
        src.xref_set_key(i,"Height",str(pm.height))
        src.xref_set_key(i,"Filter","/DCTDecode")
        src.xref_set_key(i,"DecodeParms","null")

def generate(folder):
    tag=folder.name
    target=Path("docs/library")/tag
    target.mkdir(exist_ok=True,parents=True)
    src=pdf.open(folder/"Spielanleitung.pdf")
    toc=src.get_toc()
    assert len(toc)==len(src)==710
    pages=[]
    for page,(_,title,n) in zip(src,toc):
        assert page.number+1==n
        txt=unicodedata.normalize("NFKC",page.get_text())
        pages.append([title,txt])
    data={'pages':pages,'text':(folder/"Spielanleitung.txt").read_text('utf-8-sig')}
    (target/"book.json").write_text(json.dumps(data,ensure_ascii=False),encoding="utf8")
    optimize(src)
    dest=target/"manual.pdf"
    src.save(dest,garbage=3,deflate=True,use_objstms=1)
    with pdf.open(dest) as book:
        assert len(book)==710 and book.get_toc()==toc
        for n in (0,10,109,354,440,709):
            assert book[n].get_text()==src[n].get_text()
            book[n].get_pixmap()
    print(tag,dest.stat().st_size,flush=True)

if __name__=="__main__":
    with ProcessPoolExecutor(4) as pool:
        list(pool.map(generate,sorted(d for d in Path(sys.argv[1]).iterdir() if (d/"Spielanleitung.pdf").exists())))
