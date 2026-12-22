"""KR Language Analyzer. Read the Git index without executing project sources."""
import argparse
import collections
import functools
import importlib
import json
from pathlib import Path
import re
import subprocess as sp
import tempfile

from tree_sitter import Language, Parser, Query, QueryCursor

HERE = Path(__file__).resolve().parent
REV = '05b9bc107d8948ab23f38bb52104b4b511fc6c17'
EXT = {'.cpp':'C++', '.hpp':'C++', '.h':'C++', '.c':'C', '.go':'Go',
       '.rs':'Rust', '.py':'Python', '.sh':'Shell', '.ps1':'PowerShell',
       '.java':'Java', '.kr':'KR'}
DEFS = {'Go':'function_declaration method_declaration', 'Rust':'function_item',
        'PowerShell':'function_statement', 'Java':'method_declaration constructor_declaration'}
MODULE = {'C++':'cpp', 'Shell':'bash'}
KR = {'CPP':'C++', 'GO':'Go', 'PYTHON':'Python', 'RUST':'Rust'}
START, END = '<!-- KR:BEGIN -->', '<!-- KR:END -->'


@functools.cache
def grammar(name):
    module = importlib.import_module('tree_sitter_' + MODULE.get(name, name.lower()))
    lang = Language(module.language())
    query = ' '.join('(' + kind + ') @def' for kind in DEFS.get(name, 'function_definition').split())
    return Parser(lang), Query(lang, query)


def metrics(name, data):
    n = 0
    errors = False
    if name not in ('KR', 'HTML'):
        parser, query = grammar(name)
        root = parser.parse(data).root_node
        n = len(QueryCursor(query).captures(root).get('def', []))
        errors = root.has_error
    return dict(language=name, bytes=len(data), lines=data.count(b'\n') +
                int(bool(data) and not data.endswith(b'\n')), functions=n, recovery=errors)


def compiler(path, target):
    sha = sp.check_output(['git', '-C', path, 'rev-parse', 'HEAD'], text=True).strip()
    if sha != REV:
        raise ValueError('KR-Compiler revision required: ' + REV)
    src = path / 'windows/src'
    sp.run(['javac', '-encoding', 'UTF-8', '-d', target, '-sourcepath', src,
            src / 'kr/compile/KrParser.java', HERE / 'Segments.java'], check=True)


def python_ranges(data):
    # KR templates allow Python def blocks before C++ preprocessing.
    root = grammar('C++')[0].parse(data).root_node
    for m in re.finditer(rb'(?m)^def[ \t]+\w+[ \t]*\(', data):
        node = root.descendant_for_byte_range(m.start(), m.start()+1)
        while node and node.type not in ('comment','raw_string_literal','string_literal'):
            node = node.parent
        if node:
            continue
        tree = grammar('Python')[0].parse(data[m.start():])
        first = tree.root_node.named_children[0]
        if first.type == 'function_definition' and not first.has_error:
            yield m.start(), m.start() + first.end_byte


def split_kr(path, data, target):
    # Keep offsets stable for the compiler, including non-BMP characters.
    spans = []
    masked = bytearray(data)
    for a, b in python_ranges(data):
        spans.append((a, b, 'Python'))
        masked[a:b] = re.sub(rb'[^\r\n]', b' ', data[a:b])
    text = masked.decode()
    output = sp.check_output(['java', '-cp', target, 'Segments', path], input=masked)
    for row in output.decode().splitlines():
        lang, a, b = row.split()
        left, right = (len(text[:int(i)].encode()) for i in (a,b))
        # The compiler can coalesce C++ on both sides of a masked block.
        for start, end, _ in sorted(spans):
            if end <= left or start >= right:
                continue
            if left < start:
                spans.append((left, start, KR[lang]))
            left = end
        if left < right:
            spans.append((left, right, KR[lang]))
    last = 0
    for a, b, name in sorted(spans):
        if not last <= a < b <= len(data):
            raise ValueError(path + ' invalid offsets')
        if a > last:
            yield 'KR', data[last:a]
        yield name, data[a:b]
        last = b
    if last < len(data):
        yield 'KR', data[last:]


def classify(path):
    if path == 'KRVN/api/krvn.h':
        return 'C'
    if path.endswith('.kr.in'):
        return 'KR'
    if path == 'Dokumentation/Online210.html':
        return 'HTML'
    return EXT.get(Path(path).suffix.lower())


def indexed():
    entries = sp.check_output(['git','ls-files','-s','-z']).split(b'\0')
    files = []
    for entry in entries:
        if not entry:
            continue
        meta, raw = entry.split(b'\t', 1)
        mode, sha, stage = meta.split()
        if stage != b'0':
            raise ValueError('Unmerged index')
        path = raw.decode()
        if mode.startswith(b'100') and classify(path):
            files.append((path, sha))
    with sp.Popen(['git','cat-file','--batch'], stdin=sp.PIPE, stdout=sp.PIPE) as git:
        for path, sha in files:
            git.stdin.write(sha + b'\n')
            git.stdin.flush()
            _, kind, size = git.stdout.readline().split()
            data = git.stdout.read(int(size))
            if kind != b'blob' or len(data) != int(size) or git.stdout.read(1) != b'\n':
                raise IOError(path)
            yield path, data


def analyze(inputs, target):
    rows = []
    for path, data in inputs:
        name = classify(path)
        row = dict(path=path, generated=name == 'HTML' or path.startswith('KR_BUILD/'),
                   **metrics(name, data))
        if name == 'KR':
            row['segments'] = [metrics(lang, block) for lang, block in split_kr(path, data, target)]
            if sum(s['bytes'] for s in row['segments']) != len(data):
                raise ValueError(path)
            row['functions'] = sum(s['functions'] for s in row['segments'])
        rows.append(row)
    return rows


def totals(rows):
    bylang = collections.defaultdict(collections.Counter)
    for r in rows:
        if r['generated']:
            continue
        group = bylang[r['language']]
        group['files'] += 1
        for key in ('bytes','lines','functions'):
            group[key] += r[key]
    return sorted(bylang.items(), key=lambda pair: (-pair[1]['bytes'], pair[0]))


def report(rows):
    groups = totals(rows)
    total = sum(v['bytes'] for _,v in groups)
    lines = [START, '## KR Language Analyzer', '',
             '![Quellcode nach Dateisprache](Dokumentation/kr-languages.svg)', '',
             '| Dateisprache | Dateien | Bytes | Anteil | Zeilen | Funktionen |',
             '|---|---:|---:|---:|---:|---:|']
    svg = ['<svg xmlns="http://www.w3.org/2000/svg" width="720" height="%d" font-family="monospace" font-size="15">' % (36*len(groups)+20),
           '<rect width="100%" height="100%" fill="#14182b" rx="10"/>']
    for i, (name, counts) in enumerate(groups):
        pct = 100 * counts['bytes'] / total
        share = ('%.4f' % pct).replace('.', ',') + ' %' if pct >= .00005 else '<0,0001 %'
        lines.append(('| %s | {files} | {bytes} | %s | {lines} | {functions} |' % (name,share)).format(**counts))
        y = 16 + 36*i
        color = '#ffda24' if name == 'KR' else '#52e5cf'
        svg.extend([f'<text x="16" y="{y+16}" fill="white">{name}</text>',
                    f'<rect x="142" y="{y}" width="{pct*4.4:.4f}" height="18" fill="{color}"/>',
                    f'<text x="700" y="{y+16}" text-anchor="end" fill="{color}">{share.replace("<","&lt;")}</text>'])
    lines.extend(['', '**Sprachen innerhalb von KR** · Aufteilung der bereits gezählten KR-Dateien und Vorlagen in Bytes.',
                  '', '| Datei | C++ | Rust | Python | Go | Zwischenraum und Kommentare |',
                  '|---|---:|---:|---:|---:|---:|'])
    for r in rows:
        if r['language'] != 'KR' or r['generated']:
            continue
        parts = collections.Counter()
        for s in r['segments']:
            parts[s['language']] += s['bytes']
        lines.append('| ['+r['path']+']('+r['path']+') | '+' | '.join(str(parts[k]) for k in ('C++','Rust','Python','Go','KR'))+' |')
    lines.extend(['', 'Die Statistik zählt Quellcode aus dem Git-Index. Generierte Dateien bleiben separat. '
                  'Funktionszahlen sind syntaktische Näherungen. GitHub Linguist verwendet eigene Regeln.',
                  '', '[Messmethode und lokaler Start](tools/kr-language-analyzer/) · '
                  '[Einzelwerte in GitHub Actions](https://github.com/kruemmel-python/E-POST-CHAOS/actions/workflows/kr-languages.yml)', END])
    return '\n'.join(lines), '\n'.join(svg+['</svg>',''])


def main():
    cli = argparse.ArgumentParser()
    cli.add_argument('--compiler', required=True, type=Path)
    cli.add_argument('--json', type=Path, required=True)
    cli.add_argument('--build', type=Path)
    cli.add_argument('--check', action='store_true')
    args = cli.parse_args()
    with tempfile.TemporaryDirectory() as target:
        compiler(args.compiler, target)
        rows = analyze(indexed(), target)
        if args.build:
            if not args.build.is_dir():
                cli.error('missing build directory')
            rows.extend(analyze((('KR_BUILD/'+p.relative_to(args.build).as_posix(), p.read_bytes())
                                 for p in sorted(args.build.rglob('*')) if p.is_file()
                                 and classify(p.name) and 'target' not in p.parts), target))
    args.json.write_bytes((json.dumps(dict(compiler=REV, totals=totals(rows), files=rows),
                                      ensure_ascii=False, indent=2)+'\n').encode())
    md, svg = report(rows)
    readme = Path('README.md')
    old = readme.read_text('utf8')
    if old.count(START)!=1 or old.count(END)!=1 or old.index(START)>old.index(END):
        raise ValueError('Invalid README markers')
    new = old.split(START)[0]+md+old.split(END)[1]
    for path, content in ((readme,new),(Path('Dokumentation/kr-languages.svg'),svg)):
        if not path.exists() or path.read_text('utf8') != content:
            if args.check:
                raise SystemExit('Outdated: '+str(path))
            path.write_bytes(content.encode())
    print(md)


if __name__ == '__main__':
    main()
