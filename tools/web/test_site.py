from http.server import ThreadingHTTPServer,SimpleHTTPRequestHandler
from threading import Thread
from pathlib import Path
import json,re,sys
from playwright.sync_api import sync_playwright
class Handler(SimpleHTTPRequestHandler):
    def log_message(self,*args):pass
server=ThreadingHTTPServer(('127.0.0.1',0),Handler)
Thread(target=server.serve_forever,daemon=True).start()
url='http://127.0.0.1:%s/docs/'%server.server_port
langs=json.loads(Path('docs/locales.js').read_text('utf8').split('=',1)[1])
assert len(langs)==20
with sync_playwright() as pw:
    browser=pw.chromium.launch(channel='msedge',headless=True)
    page=browser.new_page()
    errors=[]
    page.on('pageerror',lambda e: errors.append(str(e)))
    page.on('response',lambda r: errors.append(r.url) if r.status>=400 else None)
    for lang in langs:
        if not Path('docs/library',lang,'book.json').exists() and len(sys.argv)>1:continue
        for route in ['index','developer']:
            page.goto(url+route+'.html?lang='+lang)
            if route=='index':
                page.wait_for_selector('#toc a',timeout=8000)
                assert page.locator('#toc a').count()==710
                page.locator('input').fill('710')
                page.locator('a[href="#p710"]').click()
                page.wait_for_selector('.pdf[href$="page=710"]')
                assert page.locator('#full .text').text_content()
            else:
                assert page.locator('.refs a').count()>50
            for width in [390,1280]:
                page.set_viewport_size(dict(width=width,height=820))
                assert page.evaluate('document.documentElement.scrollWidth <= innerWidth+1'),(lang,route,width)
            assert page.evaluate("document.documentElement.lang")==lang
            assert not page.locator('a[href*="undefined"]').count()
        print(lang,flush=True)
    browser.close()
    assert not errors,errors[:6]
server.shutdown()
