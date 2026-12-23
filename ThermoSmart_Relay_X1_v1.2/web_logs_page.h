#ifndef THERMOSMART_WEB_LOGS_PAGE_H
#define THERMOSMART_WEB_LOGS_PAGE_H

const char LOGS_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0d1117">
<title>ThermoSmart | Журнал</title>
<style>
:root{color-scheme:dark;--bg:#0d1117;--card:#161b22;--alt:#1f2631;--bd:#30363d;--tx:#e6edf3;--mt:#8b949e;--ac:#3b82f6;--ach:#2563eb;--ok:#3fb950;--oks:rgba(63,185,80,.14);--wn:#d29922;--wns:rgba(210,153,34,.14);--er:#f85149;--ers:rgba(248,81,73,.14);--in:#58a6ff;--ins:rgba(56,139,253,.14)}
*{box-sizing:border-box}
body{min-height:100vh;margin:0;padding:20px;background:var(--bg);color:var(--tx);font-family:system-ui,-apple-system,'Segoe UI',Roboto,sans-serif;line-height:1.45}
button,input{font:inherit;color:inherit}
.shell{width:min(1080px,100%);margin:0 auto}
.topbar{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:14px 18px;margin-bottom:20px;border:1px solid var(--bd);border-radius:14px;background:var(--card);flex-wrap:wrap}
.brand{display:flex;align-items:center;gap:12px;text-decoration:none;color:inherit}
.b-ico{display:grid;place-items:center;width:38px;height:38px;border-radius:10px;background:linear-gradient(135deg,#3b82f6,#1d4ed8)}
.b-ico svg{width:22px;height:22px}
.b-t{display:block;font-size:16px;font-weight:700}
.b-s{display:block;font-size:11px;color:var(--mt)}
.nav{display:flex;align-items:center;gap:8px;flex-wrap:wrap}
.nbtn{display:inline-flex;align-items:center;min-height:36px;padding:0 14px;border:1px solid var(--bd);border-radius:9px;background:var(--alt);color:var(--mt);font-size:13px;font-weight:600;text-decoration:none}
.nbtn:hover{color:var(--tx);border-color:#484f58}
.nbtn.act{color:#fff;background:var(--ac);border-color:var(--ac)}
.phead{display:flex;align-items:center;justify-content:space-between;gap:12px;margin-bottom:16px;flex-wrap:wrap}
.eyebrow{margin:0 0 2px;color:var(--in);font-size:10px;font-weight:700;letter-spacing:.12em;text-transform:uppercase}
.phead h1{margin:0;font-size:22px;font-weight:700}
.btn{display:inline-flex;align-items:center;justify-content:center;min-height:36px;padding:0 14px;border:1px solid var(--bd);border-radius:9px;background:var(--alt);font-size:13px;font-weight:600;cursor:pointer}
.btn:hover{border-color:#586069}
.btn.er{background:var(--ers);border-color:rgba(248,81,73,.4);color:var(--er)}
.stats{display:grid;grid-template-columns:repeat(2,1fr);margin-bottom:16px;border:1px solid var(--bd);border-radius:14px;background:var(--card);overflow:hidden}
.sitem{padding:14px 18px}
.sitem+.sitem{border-left:1px solid var(--bd)}
.slbl{display:block;color:var(--mt);font-size:11px;font-weight:700;text-transform:uppercase;letter-spacing:.04em}
.sval{display:block;margin-top:4px;font-size:18px;font-weight:700}
.card{border:1px solid var(--bd);border-radius:14px;background:var(--card);overflow:hidden}
.tbar{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:12px 16px;border-bottom:1px solid var(--bd);flex-wrap:wrap}
.fgrp{display:flex;gap:4px;padding:4px;border:1px solid var(--bd);border-radius:10px;background:var(--bg);flex-wrap:wrap}
.fbtn{padding:5px 12px;border:0;border-radius:7px;background:transparent;color:var(--mt);font-size:12px;font-weight:600;cursor:pointer}
.fbtn.act{background:var(--alt);color:#fff}
.sinp{min-height:34px;width:220px;padding:0 12px;border:1px solid var(--bd);border-radius:9px;background:var(--bg);font-size:13px;outline:none}
.sinp:focus{border-color:var(--ac)}
.list{max-height:50vh;overflow:auto}
.row{display:grid;grid-template-columns:150px 72px 1fr;gap:10px;padding:10px 16px;border-bottom:1px solid var(--bd);font-size:13px;align-items:center}
.row:last-child{border-bottom:0}
.time{color:var(--mt);font-family:ui-monospace,SFMono-Regular,Menlo,monospace;font-size:12px}
.lvl{display:inline-flex;justify-content:center;padding:3px 7px;border-radius:6px;background:var(--ins);color:var(--in);font-size:10px;font-weight:700}
.lvl.warn{background:var(--wns);color:var(--wn)}
.lvl.error{background:var(--ers);color:var(--er)}
.lvl.relay{background:var(--oks);color:var(--ok)}
.cfoot{display:flex;justify-content:space-between;padding:10px 16px;border-top:1px solid var(--bd);color:var(--mt);font-size:12px;flex-wrap:wrap;gap:8px}
.foot{display:flex;justify-content:space-between;align-items:center;margin-top:18px;padding:12px 16px;border:1px solid var(--bd);border-radius:12px;background:var(--card);color:var(--mt);font-size:12px;flex-wrap:wrap;gap:8px;font-family:ui-monospace,SFMono-Regular,Menlo,monospace}
@media(max-width:640px){body{padding:12px}.stats{grid-template-columns:1fr}.sitem+.sitem{border-left:0;border-top:1px solid var(--bd)}.row{grid-template-columns:1fr auto}.msg{grid-column:1/-1}.sinp{width:100%}}
</style>
</head>
<body>
<div class="shell">
<header class="topbar">
<a href="/" class="brand">
<div class="b-ico"><svg viewBox="0 0 42 42" fill="none"><path d="M16 23V12.5a5 5 0 0 1 10 0V23a8.5 8.5 0 1 1-10 0Z" stroke="#fff" stroke-width="2.6"/><circle cx="21" cy="31" r="2.8" fill="#fff"/></svg></div>
<div><span class="b-t">ThermoSmart</span><span class="b-s">Климат-контроль</span></div>
</a>
<div class="nav">
<a href="/" class="nbtn">Главная</a>
<a href="/stats" class="nbtn">Статистика</a>
<a href="/logs" class="nbtn act">Логи</a>
</div>
</header>

<main>
<div class="phead">
<div><p class="eyebrow">ДИАГНОСТИКА СИСТЕМЫ</p><h1>Журнал событий</h1></div>
<button class="btn er" onclick="clearLogs()">Очистить</button>
</div>

<section class="stats">
<div class="sitem"><span class="slbl">Записей в буфере</span><strong class="sval" id="cnt">—</strong></div>
<div class="sitem"><span class="slbl">Занято памяти</span><strong class="sval" id="sz">—</strong></div>
</section>

<section class="card">
<div class="tbar">
<div class="fgrp">
<button class="fbtn act" data-l="all" onclick="setFilt('all')">Все</button>
<button class="fbtn" data-l="INFO" onclick="setFilt('INFO')">Инфо</button>
<button class="fbtn" data-l="RELAY" onclick="setFilt('RELAY')">Реле</button>
<button class="fbtn" data-l="ISSUES" onclick="setFilt('ISSUES')">Сбои</button>
</div>
<input class="sinp" id="qInp" type="search" placeholder="Поиск по событиям..." oninput="render()">
</div>
<div class="list" id="list"></div>
<div class="cfoot"><span id="vis">Показано: 0</span><span>Кольцевой буфер RAM (последние 100 записей)</span></div>
</section>

<footer class="foot">
<span id="upd">Обновление: —</span>
<span>ThermoSmart_Relay_X1_v1.2</span>
</footer>
</main>
</div>

<script>
let items=[],lvl='all';
function esc(s){return s.replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;');}
function parseLine(l){
const m=l.match(/^\[([^\]]+)\]\s*\[([^\]]+)\]\s*(.*)$/);
return m?{t:m[1],l:m[2],m:m[3]}:{t:'',l:'INFO',m:l};
}
function setFilt(v){
lvl=v;
document.querySelectorAll('.fbtn').forEach(b=>b.classList.toggle('act',b.dataset.l===v));
render();
}
function matchLvl(itemLvl){
if(lvl==='all')return true;
if(lvl==='ISSUES')return itemLvl==='WARN'||itemLvl==='ERROR';
return itemLvl===lvl;
}
function render(){
const box=document.getElementById('list');
const q=document.getElementById('qInp').value.trim().toLowerCase();
const vis=items.filter(x=>matchLvl(x.l)&&(!q||(x.t+' '+x.m).toLowerCase().includes(q)));
if(!vis.length){
box.innerHTML='<div style="padding:40px;text-align:center;color:var(--mt)">Нет записей для отображения</div>';
}else{
const map={INFO:'ИНФО',WARN:'ВНИМ',ERROR:'ОШИБКА',RELAY:'РЕЛЕ'};
box.innerHTML=vis.map(x=>'<div class="row"><span class="time">'+esc(x.t)+'</span><span class="lvl '+x.l.toLowerCase()+'">'+(map[x.l]||esc(x.l))+'</span><span class="msg">'+esc(x.m)+'</span></div>').join('');
}
document.getElementById('vis').textContent='Показано: '+vis.length;
}
function canAutoPoll(){
const box=document.getElementById('list');
const q=document.getElementById('qInp').value.trim();
return !document.hidden&&!q&&box.scrollTop<10;
}
async function loadLogs(){
try{
const r1=await fetch('/api/logs?t='+Date.now());
if(!r1.ok)return;
const txt=await r1.text();
const lines=txt.split('\n').filter(l=>l.trim());
items=lines.map(parseLine).reverse();
render();

let count=items.length,bytes=new Blob([txt]).size;
try{
const r2=await fetch('/api/logs/info?t='+Date.now());
if(r2.ok){
const info=await r2.json();
if(typeof info.entries==='number')count=info.entries;
if(typeof info.size==='number')bytes=info.size;
}
}catch(e){}

document.getElementById('cnt').textContent=count;
document.getElementById('sz').textContent=(bytes/1024).toFixed(1)+' КБ';
document.getElementById('upd').textContent='Обновлено: '+new Date().toLocaleTimeString('ru-RU');
}catch(e){}
}
async function clearLogs(){
if(!confirm('Очистить журнал событий?'))return;
await fetch('/api/logs/clear',{method:'POST'});
loadLogs();
}
setInterval(()=>{
if(canAutoPoll())loadLogs();
},8000);
document.addEventListener('visibilitychange',()=>{
if(canAutoPoll())loadLogs();
});
document.addEventListener('DOMContentLoaded',loadLogs);
</script>
</body>
</html>
)rawliteral";

#endif
