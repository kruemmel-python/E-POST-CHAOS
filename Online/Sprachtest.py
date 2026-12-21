"""Verify the language chooser, actual catalogs and stable command IDs."""
import http.client
import json
from pathlib import Path
import tempfile
import threading
import tkinter as tk

import Serververwaltung
import Sprachen
import Vorstand


def check():
    assert len(Sprachen.NAMES)==20
    assert Sprachen.choose("pt-BR,pt;q=0.8")=="pt-BR"
    assert Sprachen.choose("en_US")=="en-US"
    assert Sprachen.choose("de-AT")=="de-DE"
    assert Sprachen.choose("unknown")=="de-DE"
    root = tk.Tk()
    root.withdraw()
    try:
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp)
            console = Serververwaltung.Console(root, path)
            console.fields["modus"].current(99)
            console.fields["arena"].current(64)
            console.flags["acht"][0].set(True)
            (path/"Vorstand.txt").write_text("Moral 57 %\n0|5|Kasse 70 €\n10|0|Kaffee",encoding='utf8')
            with Vorstand.server(path,port=0) as srv:
                th = threading.Thread(target=srv.serve_forever, daemon=True)
                th.start()
                try:
                    loaded = 0
                    for i,tag in enumerate(Sprachen.NAMES):
                        tr=Sprachen.Text(tag)
                        if tag=="de-DE" or Sprachen.catalog(tag):
                            loaded+=1
                        console.languages.current(i)
                        console.localize()
                        root.update_idletasks()
                        assert console.tr.tag==tag
                        assert console.fields["modus"].current()==99
                        assert console.fields["arena"].current()==64
                        assert console.flags["acht"][0].get()
                        assert console.start_button.cget("text")==tr("Starten")
                        assert console.table.heading("name")["text"]==tr("Name")
                        client=http.client.HTTPConnection(*srv.server_address,timeout=10)
                        client.request("GET","/?lang="+tag)
                        res=client.getresponse()
                        page=res.read().decode()
                        assert res.status==200 and f'lang="{tag}"' in page
                        assert page.count('<option value=')==20
                        assert ('dir="rtl"' in page)==(tag=='ar-SA')
                        client.request("POST","/state", "{}",{"Accept-Language":tag,"Authorization":"Bearer "+srv.keys["Finanzen"]})
                        res=client.getresponse()
                        data=json.loads(res.read())
                        client.close()
                        assert res.status==200 and data["role"]==tr("Finanzen")
                        assert data["pages"]==Vorstand.ROLES["Finanzen"]
                        assert data["rows"]==[[0,5,tr("Kasse")+" 70 €"],[10,0,tr("Kaffee")]]
                        assert data["summary"]==tr("Moral")+" 57 %"
                finally:
                    srv.shutdown()
                    th.join()
    finally:
        root.destroy()
    print(f"20 language options, {loaded} native or installed, {20-loaded} fallbacks. HTTP and Tk OK")


if __name__=="__main__":
    check()
