'use strict'
const $=s=>document.querySelector(s)
const repo='https://github.com/kruemmel-python/E-POST-CHAOS'
const params=new URLSearchParams(location.search)
let pref
try{pref=localStorage.getItem('epost-lang')}catch{}
const lang=[params.get('lang'),pref,navigator.language,Object.keys(locales).find(x=>x.startsWith(navigator.language.split('-')[0]))].find(x=>Object.hasOwn(locales,x))||'de-DE'
const [name,play,dev,all,read,code,requirements,build,structure,contribute,how,pr,full,vote,predict,manual,search,next,back,language,wm,company,cheer,chat,controls,rooms,viewers,settings,coffee,staff,machines,quick]=locales[lang]
const escapeText=s=>String(s).replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;').replaceAll('"','&quot;')
const rtl=lang==='ar-SA'
document.documentElement.lang=lang
document.documentElement.dir=rtl?'rtl':'ltr'
const isDev=document.body.dataset.mode==='developer'
document.title=(isDev?dev:manual)+' · E-POST CHAOS'
const select=$('#lang'),content=$('#content')
select.setAttribute('aria-label',language)
for(const [id,[label]] of Object.entries(locales))select.add(new Option(label,id,false,id===lang))
select.onchange=()=>{
 try{localStorage.setItem('epost-lang',select.value)}catch{}
 const url=new URL(location.href);url.searchParams.set('lang',select.value);location.assign(url)
}
$('#brand').href='index.html?lang='+lang
$('nav').innerHTML='<a class="'+(!isDev?'active':'')+'" href="index.html?lang='+lang+'">'+manual+'</a><a class="'+(isDev?'active':'')+'" href="developer.html?lang='+lang+'">'+dev+'</a><a href="'+repo+'/releases/tag/v2.1.0">'+play+' ↗</a>'
const source=p=>'<a dir="ltr" href="'+repo+'/blob/main/'+p+'">'+p+'</a>'
const ref=p=>{
 const file=references[p]
 const path='reference/'+(lang==='de-DE'?'':lang+'/')+file
 return '<a href="'+path+'">'+escapeText(articleTitles[lang][file])+'<span dir="ltr">'+p+'</span></a>'
}
const cmd=s=>'<pre dir="ltr"><code>'+escapeText(s)+'</code></pre>'
const pic=p=>'<a href="'+p+'.png"><img loading="lazy" src="'+p+'.png" alt="E-POST CHAOS · '+p+'"></a>'
if(isDev){
 $('.cover').hidden=true
 content.innerHTML='<small>KR / SDK · 2.1.0</small><h1>'+dev+'</h1><div class="tabs">'+[requirements,build,structure,contribute,'API'].map((t,i)=>'<a href="#d'+i+'">'+t+'</a>').join('')+'</div>'+
 '<article id="d0"><h2>01 · '+requirements+'</h2><p>Windows x64 · PowerShell · Git · <a href="https://github.com/kruemmel-python/KR-Compiler-IDE">KR Compiler IDE 4.3.2</a> · JDK · C++20 · Rust / Cargo · SDL3 · Go · MSYS2 MinGW64 / OpenSSL 3.6 · Python 3</p>'+
 cmd('git clone '+repo+'.git\ncd E-POST-CHAOS\ngit switch -c feature/my-change')+source('EPostChaos.krproject')+' · '+ref('Linux/README.md')+'</article>'+
 '<article id="d1"><h2>02 · '+build+'</h2><p>'+how+'</p>'+cmd("$KR = 'C:/KR-Compiler'\n$SSL = 'C:/msys64/mingw64'\n./Bauen.ps1 -KR $KR -OpenSSL $SSL -Test\n./EPostChaos-2.1.0/EPostChaos.exe")+
 source('Bauen.ps1')+' · '+ref('Dokumentation/Entwicklung.md')+
 '<h3>KR Virtual Network 2.0</h3>'+cmd('./KRVN-Pruefen.ps1 -KR $KR -Work "$env:TEMP/KRVN" -OpenSSL "$SSL/bin/openssl.exe"')+ref('KRVN/docs/Betrieb210.md')+' · '+ref('KRVN/docs/API.md')+
 '<h3>'+manual+'</h3>'+cmd('./Handbuch/Erstellen.ps1 -KR $KR -Alle\npython Handbuch/online210.py')+source('Handbuch/Erstellen.ps1')+'</article>'+
 '<article id="d2"><h2>03 · '+structure+'</h2>'+cmd('EPostChaos.krproject → main.kr → spiel.hpp\n  ├─ grafik.hpp + figuren.hpp → SDL3\n  ├─ kampf.hpp → knockback → launch_speed (Rust)\n  ├─ simulation.hpp → TATARUS\n  └─ KRVN.dll → Go + Rust → Broker / Relay')+
 [['KR', 'main.kr','spiel.hpp'],[controls,'kampf.hpp','figuren.hpp','grafik.hpp'],[company,'simulation.hpp','netzfirma210.hpp'],[wm,'dauerwm210.hpp'],[rooms,'vermittlung210.hpp','KRVN/api/krvn.h','KRVN/protocol/codec.rs'],[language,'Lokalisierung/core.hpp','Sprachen/'+lang+'.json']].map(([t,...paths])=>'<p><b>'+t+'</b> · '+paths.map(source).join(' · ')+'</p>').join('')+
 cmd('Dokumentation/ → Bauen.ps1 → EPostChaos-2.1.0/docs/\nHandbuch/ → tools/web/ → docs/ → GitHub Pages')+'</article>'+
 '<article id="d3"><h2>04 · '+contribute+'</h2><p>'+pr+'</p>'+cmd('git status --short\ngit diff --check\ngit diff --cached --check')+ref('Labor/README.md')+' · '+ref('Dokumentation/Abnahme210.md')+' · '+ref('tools/kr-language-analyzer/README.md')+'</article>'+
 '<article id="d4"><h2>05 · API / '+code+' · '+Object.keys(references).length+'</h2><input id="filter" type="search" placeholder="'+search+' …" aria-label="'+search+'"><div class="refs">'+Object.keys(references).map(ref).join('')+'</div></article>'
 const filter=$('#filter')
 filter.oninput=()=>{
   const q=filter.value.trim().toLocaleLowerCase(lang)
   for(const a of document.querySelectorAll('#d4 .refs a'))a.hidden=!a.textContent.toLocaleLowerCase(lang).includes(q)
 }
 if(location.hash==='#d4')$('#d4').scrollIntoView()
}else{
 const base='library/'+lang+'/',pdf=base+'manual.pdf'
 content.innerHTML='<div class="tabs"><a href="#book">'+manual+' · 710</a><a href="#online">'+rooms+' · 2.1</a><a href="#wm">'+wm+'</a><a href="#company">'+company+'</a><a href="'+pdf+'">PDF ↓</a></div>'+
 '<section id="book"><small>2.0.0 / 710</small><h1>'+manual+'</h1><div class="reader"><aside><input type="search" aria-label="'+search+'" placeholder="'+search+' …"><div id="count" aria-live="polite"></div><div id="toc"></div></aside><article id="page"></article></div></section>'+
 '<details id="full"><summary>'+full+' · Ctrl + F</summary><div class="text"></div></details>'+
 '<section id="online"><small>KRVN 2.0 / 2.1.0</small>'+quick+pic(rtl?'Raumsuche210-AR':'Raumsuche210')+'</section>'+
 '<section id="wm"><h2>'+wm+' · 2.1.0</h2>'+pic('WM210')+'<p><kbd>F5 → P</kbd> '+rooms+' → '+viewers+' → TV-WM</p>'+cmd('7 → 150 + 31 → ↻     F7 → 100')+
 [['7 / 8 / 9',vote],['1 / 2',predict+' · 0–50 %'],['J',cheer],['C',chat]].map(([k,t])=>'<p><kbd>'+k+'</kbd> '+t+'</p>').join('')+'</section>'+
 '<section id="company"><h2>'+company+' · 2.1.0</h2>'+pic('Firma210')+'<p><kbd>8</kbd> '+company+' · 15 s</p><p><kbd>7</kbd> '+coffee+' · <kbd>8</kbd> '+staff+' · <kbd>9</kbd> '+machines+'</p></section>'
 async function open(){
 const res=await fetch(base+'book.json')
 if(!res.ok)throw Error(res.status)
 const {pages,text}=await res.json()
 $('#full .text').textContent=text
 const toc=$('#toc'),input=$('input'),panel=$('#page')
 const fold=s=>s.normalize('NFKC').toLocaleLowerCase(lang).replace(/\s+/g,' ')
 const index=pages.map(([t,s])=>fold(t+' '+s))
 const current=()=>Math.min(710,Math.max(1,Number(location.hash.match(/^#p(\d+)$/)?.[1])||1))
 function filter(){
   const q=fold(input.value.trim())
   toc.innerHTML=pages.map(([t],i)=>index[i].includes(q)?'<a href="#p'+(i+1)+'">'+escapeText(t)+'</a>':'').join('')
   $('#count').textContent=all+' · '+toc.childElementCount+' / 710'
   mark()
 }
 function mark(){
   toc.querySelector('.active')?.classList.remove('active')
   const el=toc.querySelector('[href="#p'+current()+'"]')
   if(el){el.classList.add('active');toc.scrollTop=el.offsetTop-60}
 }
 function show(){
   const n=current(),[t,s]=pages[n-1]
   const titleLinks=ids=>'<div class="refs shortcuts">'+ids.map(i=>'<a href="#p'+i+'">'+escapeText(pages[i-1][0])+'</a>').join('')+'</div>'
   const clean=s.replace(/E-POST\nE-POST\nE-POST\nE-POST CHAOS\nCHAOS\nCHAOS\nCHAOS/g,'E-POST CHAOS')
   const body=n===1?titleLinks([3,5,6,7,9,355,441,541,643,676,699,705]):''
   const links=n===2?titleLinks([...s.matchAll(/\b(\d{1,3})\s*>/g)].map(m=>Number(m[1])).filter(i=>i>2&&i<=710)):''
   panel.innerHTML='<div class="pager">'+(n>1?'<a href="#p'+(n-1)+'">‹ '+back+'</a>':'')+'<a class="pdf" href="'+pdf+'#page='+n+'">PDF · '+n+' ↗</a>'+(n<710?'<a href="#p'+(n+1)+'">'+next+' ›</a>':'')+'</div><h2>'+escapeText(t)+'</h2><div class="text">'+escapeText(clean)+'</div>'+body+links+([643,705].includes(n)?pic(n===643?'tutorial-start160':'KI-Marathon200'):'')
   mark()
   if(/^#p\d+$/.test(location.hash))panel.scrollIntoView({block:'start'})
 }
 input.oninput=filter
 filter();show()
 window.addEventListener('hashchange',()=>{if(location.hash.startsWith('#p'))show()})
 if(location.hash&&!location.hash.startsWith('#p'))document.getElementById(location.hash.slice(1))?.scrollIntoView()
 }
 open().catch(()=>{$('#page').innerHTML='<a href="'+pdf+'">'+manual+' PDF ↗</a>'})
}
