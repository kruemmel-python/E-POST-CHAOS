"""Generate the offline multilingual quick reference, using the game's own catalogs."""
from pathlib import Path
import json
from html import escape
root=Path(__file__).resolve().parents[1]
langs="de-DE en-GB en-US fr-FR es-ES it-IT pt-PT pt-BR nl-NL pl-PL cs-CZ tr-TR uk-UA ru-RU sv-SE da-DK ja-JP zh-CN ko-KR ar-SA".split()
names="Deutsch|English (UK)|English (US)|Français|Español|Italiano|Português (Portugal)|Português (Brasil)|Nederlands|Polski|Čeština|Türkçe|Українська|Русский|Svenska|Dansk|日本語|简体中文|한국어|العربية".split('|')
data={
    "Öffentliche Räume":[("F5 → P","Öffentliche Räume"),("B","Vermittler speichern"),("Tab","Vermittler wechseln"),("F6","Aktualisieren"),("Q","Schnellspiel"),("↑ ↓ Enter","Raum wählen"),("F","Favoriten"),("N","Freunden folgen"),("Z","Zuschauen"),("R","Nur Relay"),("F1","Hilfe")],
    "Raum veröffentlichen":[("D → N","Raumname"),("D → P","Passwort"),("P → H","Öffentlicher Raum"),("P → K","Privater Kurzcode"),("C","Kurzcode kopieren"),("P → V","Kurzcode einfügen"),("F5 → W","Weltrangliste")],
    "Zuschauer":[("F7","TV"),("7","Dauer-WM"),("8","Gemeinsame Firma")],
    "Gemeinsame Firma":[("7","Kaffee"),("8","Personal"),("9","Maschinen")]
}
parts=['''<!doctype html><html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1"><title>E-POST CHAOS 2.1.0 · KRVN 2.0</title>
<style>
*{box-sizing:border-box}body{margin:auto;max-width:1100px;background:#14172b;color:#fff9ed;font:17px/1.5 system-ui;padding:24px}header{display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap;border-bottom:4px solid #ff5049}b,h1,kbd{color:#ffd329}nav{display:flex;flex-wrap:wrap;gap:6px;padding:18px 0}a{color:#eee;background:#2c3554;text-decoration:none;padding:6px 11px}a:hover,a:focus{color:#14172b;background:#ffdc43}h2{font-size:1.28rem;margin-top:0;color:#6aefce}article{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,390px),1fr));gap:16px}div{background:#242944;padding:22px;border-top:4px solid #56b5df}p{display:flex;justify-content:space-between;gap:10px;margin:6px 0;padding:4px 0;border-bottom:1px solid #495572}kbd{white-space:nowrap;font:bold 16px system-ui}aside{margin:18px 0;padding:16px;background:#303653;border-inline-start:5px solid #ffce25}section{display:none}section:target{display:block}main:not(:has(:target)) section:first-child{display:block}section:target{scroll-margin:20px}footer{margin-top:24px}@media print{body,div,aside,kbd,h1,h2{color:black;background:white}nav,footer{display:none}article{grid-template-columns:1fr 1fr}div{break-inside:avoid}}
</style><header id="top"><b>E-POST CHAOS · 2.1.0</b>KR VIRTUAL NETWORK 2.0</header><nav>''']
for tag,n in zip(langs,names):
    parts.append(f'<a href="#{tag}" lang="{tag}">{escape(n)}</a>')
parts.append('</nav><main>')
for tag in langs:
    a=json.loads((root/'Sprachen'/f'{tag}.json').read_text('utf-8-sig'))
    def tr(key):return escape(a[key]) if key!='TV' else 'TV'
    d='rtl' if tag=='ar-SA' else 'ltr'
    parts.append(f'<section id="{tag}" lang="{tag}" dir="{d}"><h1>{tr("Öffentliche Räume")}</h1><aside>{tr("Zuerst eine Brokeradresse mit Port kopieren.")} <kbd dir="ltr">B</kbd> · {tr("Vermittler speichern")}<br>{tr("Die Raumsuche übernimmt die Stärke aus deinem Profil.")} {tr("Namen sind nicht verifiziert.")}</aside><article>')
    for i,(title,rows) in enumerate(data.items(),1):
        parts.append(f'<div><h2>0{i} / {tr(title)}</h2>')
        for key,label in rows:parts.append(f'<p><kbd dir="ltr">{key}</kbd>{tr(label)}</p>')
        parts.append('</div>')
    parts.append(f'</article><aside>{tr("Der Broker sieht deine IP-Adresse.")} {tr("Nur mit Zustimmung direkt verbinden. Die Gegenstelle sieht dann deine IP.")}</aside><footer><a href="#top">↑ {tr("Sprache")}</a></footer></section>')
parts.append('</main></html>')
(root/'Dokumentation'/'Online210.html').write_bytes(('\n'.join(parts)+'\n').encode())
