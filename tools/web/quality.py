from references import labels,base,source,load
import re,html
from collections import Counter
titles=load('titles')
count=0
issues=Counter()
for name,src in source().items():
    for lang in labels:
        path=(base if lang=='de-DE' else base/lang)/name
        body=path.read_text('utf8').split('<article>')[1].split('</article>')[0]
        assert titles[lang][name].strip()
        plain=html.unescape(re.sub('<[^>]*>',' ',body))
        for bad in re.findall(r'�|<0x[\dA-F]{2}>|<unk>|\[UNK\]|(\b\w{4,}\b)(?:\s+\1\b){2,}',plain):
            issues[lang,bad or name]+=1
        for tok in ('2²⁰','KRVN_AGAIN','KRVN_LIMIT','32768','8192','epci18n::load'):
            if tok in src:assert body.count(tok)>=src.count(tok),(path,tok)
        count+=1
print(count,issues.most_common(12))
assert count==1520 and not issues