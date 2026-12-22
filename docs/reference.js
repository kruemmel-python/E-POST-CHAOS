'use strict'
const select=document.querySelector('#lang')
select.onchange=()=>{
 const lang=select.value
 try{localStorage.setItem('epost-lang',lang)}catch{}
 const base=document.documentElement.lang==='de-DE'?'./':'../'
 const file=location.pathname.split('/').pop()
 location.assign(base+(lang==='de-DE'?'':lang+'/')+file+location.hash)
}
