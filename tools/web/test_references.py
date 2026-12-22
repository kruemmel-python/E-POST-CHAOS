"""Verify every edition, then exercise language switching and filtering in Edge."""
from pathlib import Path
import re,json,html
from html.parser import HTMLParser
from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from threading import Thread
from playwright.sync_api import sync_playwright
from references import labels,refs,base,source,load
from translate import pieces

def signature(body):
    return [s for s,k in pieces(body) if not k and s.strip() and not s.isspace()]
class Parser(HTMLParser):
    def __init__(self,path):
        super().__init__()
        self.path=path
        self.links=0
        self.elements=[]
    def handle_starttag(self,tag,attrs):
        self.elements.append(tag)
        for key,value in attrs:
            if key not in ('href','src') or value.startswith(('https:','http:','mailto:','#')):continue
            local=value.split('#')[0].split('?')[0]
            assert (self.path.parent/local).is_file(),(self.path,local)
            self.links+=1
def check():
    titles=load('titles')
    src=source()
    total=links=0
    for lang in labels:
        folder=base if lang=='de-DE' else base/lang
        assert set(titles[lang])==set(src)
        for name,body in src.items():
            path=folder/name
            data=path.read_text("utf8")
            assert f'lang="{lang}"' in data and '<select' in data and data.count('<option ')==20
            if lang=='ar-SA':assert 'dir="rtl"' in data
            parser=Parser(path)
            parser.feed(data)
            links+=parser.links
            text=data.split('<article>')[1].split('</article>')[0]
            assert text!=body or lang=='de-DE',(lang,name)
            original=Parser(base/name)
            original.feed(body)
            checkbody=Parser(path)
            checkbody.feed(text)
            assert original.elements==checkbody.elements,(lang,name)
            for pattern in [r'<code>.*?</code>',r'<pre>.*?</pre>',r'(?:src|href)="[^"]+"',r'--[a-zA-Z][\w-]*']:
                assert re.findall(pattern,body,re.S)==re.findall(pattern,text,re.S),(lang,name,pattern)
            total+=1
    print('verified',total,'pages and',links,'local links',flush=True)

class Handler(SimpleHTTPRequestHandler):
    def log_message(self,*args):pass
def browser_test():
    server=ThreadingHTTPServer(('127.0.0.1',0),Handler)
    Thread(target=server.serve_forever,daemon=True).start()
    url='http://127.0.0.1:%s/docs/'%server.server_port
    with sync_playwright() as pw:
        browser=pw.chromium.launch(channel='msedge',headless=True)
        page=browser.new_page()
        errors=[]
        page.on('pageerror',lambda e: errors.append(str(e)))
        page.on('response',lambda r: errors.append(r.url) if r.status>=400 else None)
        for lang in labels:
            page.goto(url+'developer.html?lang='+lang+'#d4')
            assert page.locator('#d4 .refs a').count()==76
            page.locator('#filter').fill('KRVN/docs/API.md')
            page.locator('#d4 .refs a:visible').click()
            page.wait_for_selector('article')
            assert page.locator('html').get_attribute('lang')==lang
            for width in [390,1280]:
                page.set_viewport_size(dict(width=width,height=820))
                assert page.evaluate('document.documentElement.scrollWidth <= innerWidth+1'),lang
            switch='de-DE' if lang!='de-DE' else 'ar-SA'
            page.select_option('select',switch)
            page.wait_for_selector('html[lang="'+switch+'"]')
            assert page.url.endswith('KRVN-docs-API.md.html')
        browser.close()
        assert not errors,errors[:6]
    server.shutdown()
    print('20 browser checks passed')
if __name__=='__main__':
    check()
    browser_test()
