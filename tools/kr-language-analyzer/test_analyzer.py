from pathlib import Path
import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET

import analyzer as a

compiler = Path(sys.argv.pop(1))


class Tests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.tmp.cleanup)
        a.compiler(compiler, cls.tmp.name)

    def test_mix(self):
        src = ('// Straße 🌍\r\nfn twice(n: i32) -> i32 { n * 2 }\r\n'
               'def square(n: int) -> int:\r\n    return n*n\r\n'
               'func plus(n int) int { return n+1 }\r\n'
               'int main() { return twice(1); }\r\n').encode()
        parts = list(a.split_kr('mixed.kr', src, self.tmp.name))
        self.assertEqual(b''.join(b for _, b in parts), src)
        self.assertEqual([k for k,_ in parts if k!='KR'], ['Rust','Python','Go','C++'])
        self.assertTrue(next(b for k,b in parts if k=='Rust').startswith(b'fn'))

    def test_comments(self):
        for source in (b'/*\ndef bad():\n    return 0\n*/', b'auto s=R"(\ndef bad():\n    pass\n)";'):
            self.assertFalse(list(a.python_ranges(source)))

    def test_project(self):
        rows = a.analyze(a.indexed(), self.tmp.name)
        parts = {r['path']:r['segments'] for r in rows if 'segments' in r}
        for path in ('KRVN/broker/main.kr.in','KRVN/examples/main.kr.in'):
            self.assertTrue({'C++','Python','Rust'} <= {s['language'] for s in parts[path]})
        self.assertIn('Rust', {s['language'] for s in parts['main.kr']})
        self.assertEqual(sum(v['bytes'] for _,v in a.totals(rows)),
                         sum(r['bytes'] for r in rows if not r['generated']))
        md, svg = a.report(rows)
        ET.fromstring(svg)
        self.assertIn('| Rust |',md)
        self.assertNotIn(' 0,0000 %',md)

    def test_build(self):
        rows = a.analyze([('KR_BUILD/module.rs',b'fn f(){}'),('a.rs',b'fn x(){}\n')],self.tmp.name)
        self.assertEqual(a.totals(rows)[0][1], dict(files=1,bytes=9,lines=1,functions=1))

    def test_definitions(self):
        for lang, source in [('C++', b'int f() {return 1;} // int x(){}'),
                             ('Go', b'func f() {}'), ('Rust', b'fn f(){}'),
                             ('Python', b'def f(): pass'), ('Shell', b'f() { true; }'),
                             ('PowerShell', b'function Test-One {}')]:
            self.assertEqual(a.metrics(lang,source)['functions'],1,lang)


unittest.main()
