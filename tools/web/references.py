"""Build localized HTML articles from reviewed German HTML and local MT caches."""
from translate import base,source,read,pieces
from pathlib import Path
import re,html,json,hashlib
from urllib.parse import urlsplit
root=base.parent
def load(name):
    return json.loads((root/(name+'.js')).read_text('utf8').split('=',1)[1])
labels=load('locales')
refs=load('refs')
esc=html.escape
notice=dict(zip('de en fr es it pt nl pl cs tr uk ru sv da ja zh ko ar'.split(),
'Original|Machine translation|Traduction automatique|Traducción automática|Traduzione automatica|Tradução automática|Automatische vertaling|Tłumaczenie maszynowe|Strojový překlad|Makine çevirisi|Машинний переклад|Машинный перевод|Maskinöversättning|Maskinoversættelse|機械翻訳|机器翻译|기계 번역|ترجمة آلية'.split('|')))
glossary='Büro-Olympiade Einstellungen Entwickler Feierabend Firma Handbuch Hauptmenü Kampagne Kampf Netzwerk Optionen Original Punkte Rundgang Schnellspiel Spiel Spielen Spielmodus Sportmanager Sprachchat Sprache Stadt Suche Team Training Zurück Zuschauer Ergebnis Gerät Spielmodi Test Weltmeisterschaft Dauer-WM'.split()
def translate_article(src,language,lookup):
    result=[]
    for raw,key in pieces(src):
        if not key:
            result.append(raw)
            continue
        value=lookup[key]
        if language=='tr-TR':
            value=re.sub(r'Araştırma(?: Araştırma)+','Araştırma',value).replace('Araştırma ve araştırma ve araştırma','Araştırma ve')
            value={'Kopf':'Başlık','erzeugt':'oluşturur'}.get(key,value)
        value=re.sub(r'(\b\w{4,}\b)(?:\s+\1\b){2,}',r'\1',value)
        if "--" not in key:value=value.replace("--","– ")
        if key in ('Virtual Network','Language Analyzer','Developer Control Center','Combat Laboratory ·','i18Token','Visual Studio Code','PowerShell','ReportLab','CMake'):
            value=key
        if language=='en-GB':
            value=re.sub(r'\b(behavior|color|favorite|center)s?\b',lambda m:m[0].replace('behavior','behaviour').replace('color','colour').replace('favorite','favourite').replace('center','centre'),value)
        if key.startswith('" ') and not value.startswith('"'):
            value='" '+value.lstrip("‘’“”«» ")
        if key.startswith('-') and not value.startswith(('-', ' ')):
            value=' '+value
        if not key.endswith(('.','!','?',':',',')) and value.endswith(('.',':',',')):value=value[:-1]
        if key.startswith(('·','/','(',',')) and not value.startswith(key[0]):value=key[0]+' '+value
        if key.endswith((')',':')) and not value.endswith(key[-1]):value+=key[-1]
        result.append(raw.replace(raw.strip(),esc(value or key,quote=True),1))
    return ''.join(result)

def build():
    en=read('de_en')
    originals=source()
    assert len(originals)==len(refs)==76
    titles={}
    terms={s for b in originals.values() for _,s in pieces(b) if s}
    assert terms<=set(en),len(terms-set(en))
    for language,ui in labels.items():
        code='pb' if language=='pt-BR' else language[:2]
        de=code=='de'
        if not de:
            other=read('en_'+code) if code!='en' else {}
            lookup={s:(other[en[s]] if code!='en' else en[s]) for s in terms}
            catalog=json.loads(Path('Sprachen',language+'.json').read_text('utf-8-sig'))
            lookup.update({k:catalog[k] for k in glossary if k in catalog})
        dest=base if de else base/language
        dest.mkdir(exist_ok=True)
        up='../' if de else '../../'
        titles[language]={}
        for filename,src in originals.items():
            body=src if de else translate_article(src,language,lookup)
            title=html.unescape(re.sub('<[^>]+>','',body.split('<h1>',1)[1].split('</h1>')[0])).strip()
            titles[language][filename]=title
            select=''.join(f'<option value="{t}" {"selected" if language==t else ""}>{esc(v[0])}</option>' for t,v in labels.items())
            native='' if de else f' · <a href="../{filename}" lang="de">Deutsch</a>'
            direction='rtl' if language=='ar-SA' else 'ltr'
            page=f'''<!doctype html>
<html lang="{language}" dir="{direction}"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>{esc(title)} · E-POST CHAOS</title><link rel="stylesheet" href="{up}style.css">
<script defer src="{up}reference.js"></script></head><body>
<header><a id="brand" dir="ltr" href="{up}index.html?lang={language}">E-POST <b>CHAOS</b></a>
<nav><a href="{up}developer.html?lang={language}#d4">← {esc(ui[2])}</a><a href="{up}index.html?lang={language}">{esc(ui[15])}</a></nav>
<select id="lang" aria-label="{esc(ui[19])}">{select}</select></header>
<main class="reference"><small>{esc(ui[0])} · {notice[language[:2]]}{native}</small><article>{body}</article>
<a href="{up}developer.html?lang={language}#d4">← {esc(ui[2])}</a></main></body></html>'''
            (dest/filename).write_bytes(page.encode())
    (root/'titles.js').write_bytes(('const articleTitles='+json.dumps(titles,ensure_ascii=False)).encode())
if __name__=='__main__':build()
