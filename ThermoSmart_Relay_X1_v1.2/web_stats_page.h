#ifndef THERMOSMART_WEB_STATS_PAGE_H
#define THERMOSMART_WEB_STATS_PAGE_H

const char STATS_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0d1117">
<title>ThermoSmart | Статистика</title>
<style>
:root{color-scheme:dark;--bg:#0d1117;--card:#161b22;--alt:#1f2631;--bd:#30363d;--tx:#e6edf3;--mt:#8b949e;--ac:#3b82f6;--ach:#2563eb;--er:#f85149;--ers:rgba(248,81,73,.14);--in:#58a6ff;--cy:#38bdf8}
*{box-sizing:border-box}
body{min-height:100vh;margin:0;padding:20px;background:var(--bg);color:var(--tx);font-family:system-ui,-apple-system,'Segoe UI',Roboto,sans-serif;line-height:1.45}
button{font:inherit;color:inherit}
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
.phead h1{margin:0;font-size:22px;font-weight:700}
.acts{display:flex;gap:8px;flex-wrap:wrap}
.btn{display:inline-flex;align-items:center;justify-content:center;min-height:36px;padding:0 14px;border:1px solid var(--bd);border-radius:9px;background:var(--alt);font-size:13px;font-weight:600;cursor:pointer}
.btn:hover{border-color:#586069}
.btn.pri{background:var(--ac);border-color:var(--ac);color:#fff}
.btn.pri:hover{background:var(--ach)}
.btn.er{background:var(--ers);border-color:rgba(248,81,73,.4);color:var(--er)}
.pbar{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:12px 18px;margin-bottom:16px;border:1px solid var(--bd);border-radius:14px;background:var(--card);flex-wrap:wrap}
.pgrp{display:flex;gap:4px;padding:4px;border:1px solid var(--bd);border-radius:10px;background:var(--bg)}
.pbtn{min-width:74px;min-height:32px;padding:0 12px;border:0;border-radius:7px;background:transparent;color:var(--mt);font-size:12px;font-weight:600;cursor:pointer}
.pbtn.act{background:var(--alt);color:#fff}
.charts{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:16px}
.card{border:1px solid var(--bd);border-radius:14px;background:var(--card);overflow:hidden}
.chead{display:flex;justify-content:space-between;align-items:flex-start;padding:16px 20px 10px}
.ctitle{margin:0;font-size:16px;font-weight:700}
.csub{margin:3px 0 0;color:var(--mt);font-size:11px}
.csum{text-align:right;color:var(--mt);font-size:11px;line-height:1.45}
.csum strong{color:var(--tx);font-size:15px}
.cbody{padding:0 16px 16px}
.svg{width:100%;height:220px;display:block;border-radius:10px;background:var(--bg);border:1px solid var(--bd)}
.empty{padding:48px 20px;text-align:center;border:1px solid var(--bd);border-radius:14px;background:var(--card)}
.empty h2{margin:0 0 8px;font-size:18px}
.empty p{margin:0;color:var(--mt);font-size:13px}
.foot{display:flex;justify-content:space-between;align-items:center;margin-top:18px;padding:12px 16px;border:1px solid var(--bd);border-radius:12px;background:var(--card);color:var(--mt);font-size:12px;flex-wrap:wrap;gap:8px;font-family:ui-monospace,SFMono-Regular,Menlo,monospace}
.hid{display:none!important}
@media(max-width:820px){.charts{grid-template-columns:1fr}}
@media(max-width:560px){body{padding:12px}.svg{height:185px}}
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
<a href="/" class="nbtn">Управление</a>
<a href="/stats" class="nbtn act">Статистика</a>
<a href="/logs" class="nbtn">Журнал</a>
</div>
</header>

<main>
<div class="phead">
<h1>История показателей</h1>
<div class="acts">
<button class="btn pri" onclick="load(days)">Обновить</button>
<button class="btn er" onclick="clr()">Очистить историю</button>
</div>
</div>

<section class="pbar">
<span style="font-size:13px;font-weight:700">Период отображения</span>
<div class="pgrp">
<button class="pbtn" data-d="1" onclick="setPer(1)">1 день</button>
<button class="pbtn act" data-d="7" onclick="setPer(7)">7 дней</button>
<button class="pbtn" data-d="30" onclick="setPer(30)">30 дней</button>
</div>
</section>

<section id="charts" class="charts hid">
<article class="card">
<div class="chead">
<div><h2 class="ctitle">Температура</h2><p class="csub">Градусы Цельсия (°C)</p></div>
<div class="csum" id="tSum"></div>
</div>
<div class="cbody"><svg id="tSvg" class="svg" viewBox="0 0 460 220" preserveAspectRatio="none"></svg></div>
</article>

<article class="card">
<div class="chead">
<div><h2 class="ctitle">Влажность</h2><p class="csub">Относительная влажность (%)</p></div>
<div class="csum" id="hSum"></div>
</div>
<div class="cbody"><svg id="hSvg" class="svg" viewBox="0 0 460 220" preserveAspectRatio="none"></svg></div>
</article>
</section>

<section id="empty" class="empty hid">
<h2>Пока нет данных за этот период</h2>
<p>Показания автоматически сохраняются в кольцевой буфер раз в час при синхронизированном времени NTP.</p>
</section>

<footer class="foot">
<span id="statFoot">Записей: 0 · Обновлено: --</span>
<span>ThermoSmart_Relay_X1_v1.2</span>
</footer>
</main>
</div>

<script>
let days=7;
function setPer(d){
days=d;
document.querySelectorAll('.pbtn').forEach(b=>b.classList.toggle('act',Number(b.dataset.d)===d));
load(d);
}
function sumHtml(vals,u){
const min=Math.min(...vals),max=Math.max(...vals),last=vals[vals.length-1];
return '<strong>'+last.toFixed(1)+' '+u+'</strong><br>Мин '+min.toFixed(1)+' · Макс '+max.toFixed(1);
}
function draw(id,pts,key,col,u,fMin,fMax){
const svg=document.getElementById(id);
if(!pts.length){svg.innerHTML='';return;}
const W=460,H=220,PX=14,PY=22;
const vals=pts.map(p=>Number(p[key]));
let min=fMin!==undefined?fMin:Math.min(...vals);
let max=fMax!==undefined?fMax:Math.max(...vals);
if(max-min<1){min-=0.5;max+=0.5;}
const rng=max-min,t0=pts[0].t,t1=pts[pts.length-1].t,tRng=(t1-t0)||1;
const xy=pts.map(p=>{
const x=pts.length===1?W/2:PX+((p.t-t0)/tRng)*(W-PX*2);
const y=H-PY-((Number(p[key])-min)/rng)*(H-PY*2);
return x.toFixed(1)+','+y.toFixed(1);
});
const lPts=xy.join(' ');
const x0=xy[0].split(',')[0],x1=xy[xy.length-1].split(',')[0];
const fPts=x0+','+(H-PY)+' '+lPts+' '+x1+','+(H-PY);
const fmt=ts=>new Date(ts*1000).toLocaleString('ru-RU',{day:'2-digit',month:'2-digit',hour:'2-digit',minute:'2-digit'});
svg.innerHTML=
'<line x1="'+PX+'" y1="'+PY+'" x2="'+(W-PX)+'" y2="'+PY+'" stroke="#30363d" stroke-dasharray="4"/>'+
'<line x1="'+PX+'" y1="'+(H/2)+'" x2="'+(W-PX)+'" y2="'+(H/2)+'" stroke="#30363d" stroke-opacity="0.5" stroke-dasharray="4"/>'+
'<line x1="'+PX+'" y1="'+(H-PY)+'" x2="'+(W-PX)+'" y2="'+(H-PY)+'" stroke="#30363d"/>'+
'<polygon points="'+fPts+'" fill="'+col+'" fill-opacity="0.16"/>'+
'<polyline points="'+lPts+'" fill="none" stroke="'+col+'" stroke-width="2.5" stroke-linejoin="round" stroke-linecap="round"/>'+
'<text x="'+PX+'" y="'+(PY-6)+'" fill="#8b949e" font-size="11" font-family="monospace">'+max.toFixed(1)+u+'</text>'+
'<text x="'+PX+'" y="'+(H-6)+'" fill="#8b949e" font-size="11" font-family="monospace">'+min.toFixed(1)+u+' · '+fmt(t0)+'</text>'+
'<text x="'+(W-PX)+'" y="'+(H-6)+'" text-anchor="end" fill="#8b949e" font-size="11" font-family="monospace">'+fmt(t1)+'</text>';
}
async function load(d){
try{
const r=await fetch('/api/stats?days='+d+'&t='+Date.now());
if(!r.ok)return;
const res=await r.json();
const rec=Array.isArray(res.data)?res.data:[];
const tm=new Date().toLocaleTimeString('ru-RU',{hour:'2-digit',minute:'2-digit',second:'2-digit'});
document.getElementById('statFoot').textContent='Записей: '+rec.length+' · Обновлено: '+tm;
const ok=rec.length>0;
document.getElementById('charts').classList.toggle('hid',!ok);
document.getElementById('empty').classList.toggle('hid',ok);
if(!ok)return;
document.getElementById('tSum').innerHTML=sumHtml(rec.map(x=>Number(x.tmp)),'°C');
document.getElementById('hSum').innerHTML=sumHtml(rec.map(x=>Number(x.hum)),'%');
draw('tSvg',rec,'tmp','#58a6ff','°C');
draw('hSvg',rec,'hum','#38bdf8','%',0,100);
}catch(e){}
}
async function clr(){
if(!confirm('Удалить всю историю показаний?'))return;
await fetch('/api/clear-stats',{method:'POST'});
load(days);
}
document.addEventListener('DOMContentLoaded',()=>load(days));
</script>
</body>
</html>
)rawliteral";

#endif
