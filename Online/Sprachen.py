"""Local UI text for the browser and the server manager. No wire IDs are localized."""
from functools import lru_cache
import json
import locale
from pathlib import Path
import re

NAMES = {
    'de-DE':'Deutsch', 'en-GB':'English (UK)', 'en-US':'English (US)',
    'fr-FR':'Français', 'es-ES':'Español', 'it-IT':'Italiano',
    'pt-PT':'Português (Portugal)', 'pt-BR':'Português (Brasil)', 'nl-NL':'Nederlands',
    'pl-PL':'Polski', 'cs-CZ':'Čeština', 'tr-TR':'Türkçe', 'uk-UA':'Українська',
    'ru-RU':'Русский', 'sv-SE':'Svenska', 'da-DK':'Dansk', 'ja-JP':'日本語',
    'zh-CN':'简体中文', 'ko-KR':'한국어', 'ar-SA':'العربية'
}
ROOT = Path(__file__).resolve().parents[1] / 'Sprachen'


def choose(preference):
    for option in preference.split(','):
        token = option.split(';', 1)[0].strip().lower().replace('_', '-')
        for tag in NAMES:
            if token == tag.lower():
                return tag
        for tag in NAMES:
            if token.split('-')[0] == tag.split('-')[0]:
                return tag
    return 'de-DE'


def system():
    return choose(locale.getlocale()[0] or 'de-DE')


@lru_cache(maxsize=6)
def catalog(tag):
    if tag not in NAMES or tag == 'de-DE':
        return {}
    try:
        table = json.loads((ROOT / (tag + '.json')).read_text('utf-8-sig'))
        if isinstance(table, dict):
            return {k:v for k,v in table.items() if isinstance(v,str) and v.strip()}
    except (OSError, ValueError):
        pass
    return {}


class Text:
    def __init__(self, tag):
        self.tag = choose(tag)
        self.catalogs = [catalog(self.tag)]
        if self.tag == 'pt-BR':
            self.catalogs.append(catalog('pt-PT'))
        if self.tag not in ('de-DE', 'en-GB'):
            self.catalogs.append(catalog('en-GB'))

    def __call__(self, key):
        return next((t[key] for t in self.catalogs if key in t), key)

    def report(self, line):
        """Keep amounts, punctuation, time, IDs and signed deltas intact."""
        if self.tag == 'de-DE':
            return line
        # The board emits a German label with interleaved account figures.
        # Only the textual fields are candidates for translation.
        def field(match):
            original = match[0]
            direct = self(original)
            if direct != original:
                return direct
            return re.sub(r'[^\W\d_]+',lambda m:self(m[0]),original)
        return re.sub(r'[^\W\d_]+(?:[ -][^\W\d_]+)*',field,line)

    def view(self, data):
        if self.tag == 'de-DE':
            return data
        out = dict(data)
        for key in ('error','role','summary','offline'):
            if key in out:
                direct = self(out[key])
                out[key] = self.report(out[key]) if direct == out[key] else direct
        if 'rows' in data:
            out['rows'] = [[p,r,self.report(label)] for p,r,label in data['rows']]
        return out
