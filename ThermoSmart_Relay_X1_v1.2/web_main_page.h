#ifndef THERMOSMART_WEB_MAIN_PAGE_H
#define THERMOSMART_WEB_MAIN_PAGE_H

const char MAIN_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0d1117">
<title>ThermoSmart | Управление</title>
<style>
:root{color-scheme:dark;--bg:#0d1117;--card:#161b22;--alt:#1f2631;--bd:#30363d;--tx:#e6edf3;--mt:#8b949e;--ac:#3b82f6;--ach:#2563eb;--ok:#3fb950;--oks:rgba(63,185,80,.14);--wn:#d29922;--er:#f85149;--ers:rgba(248,81,73,.14);--in:#58a6ff}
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
.badge{display:inline-flex;align-items:center;gap:7px;padding:4px 10px;border:1px solid var(--bd);border-radius:8px;background:var(--alt);color:var(--mt);font-size:11px;font-weight:700;letter-spacing:.03em}
.badge.on{border-color:rgba(63,185,80,.4);background:var(--oks);color:var(--ok)}
.dot{width:7px;height:7px;border-radius:50%;background:var(--mt)}
.badge.on .dot{background:var(--ok)}
.alert{padding:12px 16px;margin-bottom:16px;border:1px solid rgba(248,81,73,.4);border-radius:12px;background:var(--ers);color:var(--er);font-size:13px}
.metrics{display:grid;grid-template-columns:repeat(3,1fr);gap:14px;margin-bottom:18px}
.mcard{padding:18px 20px;border:1px solid var(--bd);border-radius:14px;background:var(--card)}
.mhead{display:flex;justify-content:space-between;color:var(--mt);font-size:11px;font-weight:700;text-transform:uppercase;letter-spacing:.05em}
.mval{margin-top:10px;font-size:40px;font-weight:700;line-height:1}
.mval small{margin-left:4px;color:var(--mt);font-size:16px;font-weight:600}
.mfoot{display:flex;align-items:flex-end;justify-content:space-between;gap:10px;margin-top:10px}
.mfoot .mval{margin-top:0}
.grid{display:grid;grid-template-columns:1.25fr 1fr;gap:16px;align-items:start}
.card{border:1px solid var(--bd);border-radius:14px;background:var(--card);overflow:hidden}
.chead{padding:18px 20px 12px;border-bottom:1px solid var(--bd)}
.ctitle{margin:0;font-size:16px;font-weight:700}
.csub{margin:4px 0 0;color:var(--mt);font-size:12px}
.cbody{padding:16px 20px 20px}
.modes{display:grid;grid-template-columns:repeat(3,1fr);gap:4px;padding:4px;border:1px solid var(--bd);border-radius:10px;background:var(--bg)}
.mbtn{min-height:36px;border:0;border-radius:7px;background:transparent;color:var(--mt);font-size:13px;font-weight:600;cursor:pointer}
.mbtn.act{background:var(--alt);color:#fff}
.pinfo{margin-top:12px;padding:9px 12px;border-radius:8px;background:rgba(59,130,246,.14);color:var(--in);font-size:12px;font-weight:600}
.srow{display:flex;align-items:center;justify-content:space-between;padding:12px 0;border-bottom:1px solid var(--bd)}
.srow:last-child{border-bottom:0;padding-bottom:0}
.slbl{font-size:14px;font-weight:600}
.slbl small{display:block;color:var(--mt);font-size:11px;font-weight:400}
.sval{display:flex;align-items:center;gap:10px}
.sval span{min-width:46px;text-align:center;font-size:18px;font-weight:700;color:var(--in)}
.ibtn{width:36px;height:36px;border:1px solid var(--bd);border-radius:8px;background:var(--alt);font-size:18px;cursor:pointer}
.ibtn:hover{border-color:#586069}
.tinp{width:76px;height:36px;border:1px solid var(--bd);border-radius:8px;background:var(--bg);text-align:center;font-size:13px}
.mgrp{display:grid;grid-template-columns:1fr 1fr;gap:10px;padding:12px 0}
.btn{display:inline-flex;align-items:center;justify-content:center;min-height:38px;padding:0 14px;border:1px solid var(--bd);border-radius:9px;background:var(--alt);font-size:13px;font-weight:600;cursor:pointer}
.btn:hover{border-color:#586069}
.btn.pri{background:var(--ac);border-color:var(--ac);color:#fff}
.btn.pri:hover{background:var(--ach)}
.btn.ok{background:var(--oks);border-color:rgba(63,185,80,.4);color:var(--ok)}
.btn.er{background:var(--ers);border-color:rgba(248,81,73,.4);color:var(--er)}
.btn.wn{color:var(--wn)}
.acc-head{display:flex;align-items:center;justify-content:space-between;width:100%;padding:18px 20px;border:0;background:transparent;text-align:left;cursor:pointer}
.acc-head:hover{background:rgba(255,255,255,.02)}
.acc-arrow{font-size:14px;color:var(--mt);transition:transform .2s}
.acc-head.open .acc-arrow{transform:rotate(180deg)}
.acc-head.open{border-bottom:1px solid var(--bd)}
.acc-body{display:none}
.acc-body.open{display:block}
.blk{padding:14px 20px;border-bottom:1px solid var(--bd)}
.blk:last-child{border-bottom:0}
.btitle{display:block;margin-bottom:10px;font-size:13px;font-weight:700}
.g2{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.inp{width:100%;height:38px;padding:0 12px;border:1px solid var(--bd);border-radius:9px;background:var(--bg);font-size:13px;outline:none}
.inp:focus{border-color:var(--ac)}
.wlist{display:flex;flex-direction:column;gap:6px;margin-top:8px;max-height:130px;overflow:auto}
.wlist button{display:flex;justify-content:space-between;padding:8px 10px;border:1px solid var(--bd);border-radius:8px;background:var(--bg);cursor:pointer;font-size:12px}
.foot{display:flex;justify-content:space-between;align-items:center;margin-top:18px;padding:12px 16px;border:1px solid var(--bd);border-radius:12px;background:var(--card);color:var(--mt);font-size:12px;flex-wrap:wrap;gap:8px;font-family:ui-monospace,SFMono-Regular,Menlo,monospace}
.hid{display:none!important}
.toast{position:fixed;bottom:20px;left:50%;transform:translateX(-50%);padding:10px 18px;border:1px solid var(--bd);border-radius:10px;background:var(--alt);color:#fff;font-size:13px;opacity:0;pointer-events:none;transition:.2s;z-index:50}
.toast.show{opacity:1}
@media(max-width:820px){.grid{grid-template-columns:1fr}}
@media(max-width:560px){body{padding:12px}.metrics{grid-template-columns:1fr}.mval{font-size:32px}}
</style>
</head>
<body>
<div class="shell">
<div id="toast" class="toast"></div>
<header class="topbar">
<a href="/" class="brand">
<div class="b-ico"><svg viewBox="0 0 42 42" fill="none"><path d="M16 23V12.5a5 5 0 0 1 10 0V23a8.5 8.5 0 1 1-10 0Z" stroke="#fff" stroke-width="2.6"/><circle cx="21" cy="31" r="2.8" fill="#fff"/></svg></div>
<div><span class="b-t">ThermoSmart</span><span class="b-s">Климат-контроль</span></div>
</a>
<div class="nav">
<a href="/" class="nbtn act">Главная</a>
<a href="/stats" class="nbtn">Статистика</a>
<a href="/logs" class="nbtn">Логи</a>
</div>
</header>

<main>
<section class="alert hid" id="faultBox"><strong>Ошибка датчика SHTC3:</strong> <span id="faultMsg"></span></section>

<section class="metrics">
<div class="mcard"><div class="mhead"><span>Температура</span><span>сейчас</span></div><div class="mval"><span id="tVal">--</span><small>°C</small></div></div>
<div class="mcard"><div class="mhead"><span>Влажность</span><span>воздух</span></div><div class="mval"><span id="hVal">--</span><small>%</small></div></div>
<div class="mcard">
<div class="mhead"><span id="trgLbl">Задано</span><span id="trgSub">цель</span></div>
<div class="mfoot">
<div class="mval"><span id="trgVal">--</span><small id="trgUnit">°C</small></div>
<span class="badge" id="relayBadge"><span class="dot"></span>ВЫКЛ</span>
</div>
</div>
</section>

<div class="grid">
<section class="card">
<div class="chead"><h2 class="ctitle">Режим работы</h2><p class="csub">Активный: <span id="modeName">Авто</span></p></div>
<div class="cbody">
<div class="modes">
<button class="mbtn act" data-m="auto" onclick="setMode('auto')">Авто</button>
<button class="mbtn" data-m="daynight" onclick="setMode('daynight')">День / ночь</button>
<button class="mbtn" data-m="manual" onclick="setMode('manual')">Ручной</button>
</div>
<div id="perBox" class="pinfo hid"></div>

<div id="boxAuto">
<div class="srow"><div class="slbl">Целевая температура</div><div class="sval"><button class="ibtn" onclick="adj('autoTarget',-0.5)">−</button><span id="v_autoTarget">22.0</span><button class="ibtn" onclick="adj('autoTarget',0.5)">+</button></div></div>
</div>

<div id="boxDayNight" class="hid">
<div class="srow"><div class="slbl">Дневная температура</div><div class="sval"><button class="ibtn" onclick="adj('dayTemp',-0.5)">−</button><span id="v_dayTemp">22.0</span><button class="ibtn" onclick="adj('dayTemp',0.5)">+</button></div></div>
<div class="srow"><div class="slbl">Ночная температура</div><div class="sval"><button class="ibtn" onclick="adj('nightTemp',-0.5)">−</button><span id="v_nightTemp">18.0</span><button class="ibtn" onclick="adj('nightTemp',0.5)">+</button></div></div>
<div class="srow"><label class="slbl">Начало дня</label><input class="tinp" id="inDay" value="07:00" maxlength="5"></div>
<div class="srow"><label class="slbl">Начало ночи</label><input class="tinp" id="inNight" value="23:00" maxlength="5"></div>
</div>

<div id="boxManual" class="hid">
<div class="mgrp"><button class="btn ok" onclick="setMan(true)">Включить реле</button><button class="btn er" onclick="setMan(false)">Выключить реле</button></div>
</div>

<div class="srow"><div class="slbl">Гистерезис<small>Порог переключения (°C)</small></div><div class="sval"><button class="ibtn" onclick="adj('hysteresis',-0.1)">−</button><span id="v_hysteresis">0.5</span><button class="ibtn" onclick="adj('hysteresis',0.1)">+</button></div></div>
</div>
</section>

<section class="card">
<button type="button" class="acc-head" id="setToggle" onclick="togSettings()">
<div>
<h2 class="ctitle">Настройки устройства</h2>
<p class="csub">Сеть, безопасность и прошивка</p>
</div>
<span class="acc-arrow">▼</span>
</button>
<div class="acc-body" id="setBody">
<div class="blk" style="display:flex;justify-content:space-between;align-items:center">
<span class="slbl">Звуковой сигнал</span>
<button class="btn" id="buzBtn" onclick="togBuz()">Вкл</button>
</div>
<div class="blk">
<span class="btitle">Сеть Wi-Fi</span>
<button class="btn" style="width:100%;margin-bottom:8px" onclick="scanWifi()">Найти сети</button>
<div class="g2">
<input class="inp" id="wSsid" placeholder="SSID">
<input class="inp" type="password" id="wPass" placeholder="Пароль">
</div>
<button class="btn pri" style="width:100%;margin-top:8px" onclick="connWifi()">Подключить</button>
<div id="wList" class="wlist"></div>
<div id="wInfo" style="font-size:12px;color:var(--mt);margin-top:6px"></div>
</div>
<div class="blk">
<span class="btitle">Пароль администратора (логин: admin)</span>
<div class="g2">
<input class="inp" type="password" id="pOld" placeholder="Текущий">
<input class="inp" type="password" id="pNew" placeholder="Новый (от 4 симв.)">
</div>
<button class="btn pri" style="width:100%;margin-top:8px" onclick="chgPass()">Изменить пароль</button>
</div>
<div class="blk">
<span class="btitle">Обновление прошивки (OTA)</span>
<div class="g2">
<label class="btn" style="cursor:pointer">Выбрать .bin<input type="file" id="otaF" accept=".bin" style="display:none" onchange="document.getElementById('otaB').disabled=!this.files.length"></label>
<button class="btn pri" id="otaB" disabled onclick="upOta()">Прошить</button>
</div>
</div>
<div class="blk">
<span class="btitle">Система</span>
<div class="g2">
<button class="btn" onclick="sysReboot()">Перезагрузка</button>
<button class="btn wn" onclick="sysResetWifi()">Сброс Wi-Fi</button>
</div>
<button class="btn er" style="width:100%;margin-top:8px" onclick="sysFactoryReset()">Сброс до заводских</button>
</div>
</div>
</section>
</div>

<footer class="foot">
<span id="sysFoot">--</span>
<span>ThermoSmart_Relay_X1_v1.2</span>
</footer>
</main>
</div>

<script>
const H={'Content-Type':'application/json'};
function toast(m){const t=document.getElementById('toast');t.textContent=m;t.classList.add('show');clearTimeout(t._t);t._t=setTimeout(()=>t.classList.remove('show'),2500);}
let buz=true,tm=null,netMode='STA',netIp='0.0.0.0',upSec=0;

function togSettings(){
document.getElementById('setToggle').classList.toggle('open');
document.getElementById('setBody').classList.toggle('open');
}

function p2(n){return n<10?'0'+n:String(n);}

function updateFooter(){
const now=new Date();
const dt=p2(now.getDate())+'-'+p2(now.getMonth()+1)+'-'+now.getFullYear()+' '+p2(now.getHours())+':'+p2(now.getMinutes());
const d=Math.floor(upSec/86400),h=Math.floor((upSec%86400)/3600),m=Math.floor((upSec%3600)/60);
document.getElementById('sysFoot').textContent=dt+' | режим: '+netMode+' | IP: '+netIp+' | uptime: '+p2(d)+':'+p2(h)+':'+p2(m);
}

async function load(){
try{
const r=await fetch('/api/state?t='+Date.now());
if(!r.ok)return;
const d=await r.json();
document.getElementById('faultBox').classList.toggle('hid',!d.sensorFault);
if(d.sensorFault)document.getElementById('faultMsg').textContent='нет ответа ('+d.sensorReadFailures+' сбоев)';
document.getElementById('tVal').textContent=d.temp.toFixed(1);
document.getElementById('hVal').textContent=d.hum.toFixed(0);
const man=d.mode==='manual';
document.getElementById('trgLbl').textContent=man?'Реле':(d.mode==='daynight'?'Период':'Задано');
document.getElementById('trgSub').textContent=man?'ручной':(d.mode==='daynight'?(d.period==='day'?'день':'ночь'):'цель');
document.getElementById('trgVal').textContent=man?(d.manualRelay?'ВКЛ':'ВЫКЛ'):d.currentTarget.toFixed(1);
document.getElementById('trgUnit').classList.toggle('hid',man);
document.querySelectorAll('.mbtn').forEach(b=>b.classList.toggle('act',b.dataset.m===d.mode));
document.getElementById('boxAuto').classList.toggle('hid',d.mode!=='auto');
document.getElementById('boxDayNight').classList.toggle('hid',d.mode!=='daynight');
document.getElementById('boxManual').classList.toggle('hid',d.mode!=='manual');
const nm={auto:'Автоматический',daynight:'День / Ночь',manual:'Ручной'};
document.getElementById('modeName').textContent=nm[d.mode]||d.mode;
const pb=document.getElementById('perBox');
pb.classList.toggle('hid',d.mode!=='daynight');
if(d.mode==='daynight')pb.textContent='Текущий период: '+(d.period==='day'?'День':'Ночь');
const rb=document.getElementById('relayBadge');
rb.className='badge'+(d.relay?' on':'');
rb.innerHTML='<span class="dot"></span>'+(d.relay?'ВКЛ':'ВЫКЛ');
['autoTarget','dayTemp','nightTemp','hysteresis'].forEach(k=>document.getElementById('v_'+k).textContent=d[k].toFixed(1));
if(document.activeElement.id!=='inDay')document.getElementById('inDay').value=d.dayStart;
if(document.activeElement.id!=='inNight')document.getElementById('inNight').value=d.nightStart;
upSec=d.uptime||0;
updateFooter();
}catch(e){}
}

async function setMode(m){await fetch('/api/set',{method:'POST',headers:H,body:JSON.stringify({mode:m})});load();}
async function setMan(s){await fetch('/api/set',{method:'POST',headers:H,body:JSON.stringify({manualRelay:s})});load();}

function adj(k,s){
const lim={autoTarget:[1,30],dayTemp:[1,30],nightTemp:[1,30],hysteresis:[0.1,2.0]};
const el=document.getElementById('v_'+k);
let v=Math.round((parseFloat(el.textContent)+s)*10)/10;
v=Math.max(lim[k][0],Math.min(lim[k][1],v));
el.textContent=v.toFixed(1);
clearTimeout(tm);
tm=setTimeout(async()=>{await fetch('/api/set',{method:'POST',headers:H,body:JSON.stringify({[k]:v})});toast('Сохранено');},350);
}

['inDay','inNight'].forEach(id=>document.getElementById(id).addEventListener('change',async function(){
const k=id==='inDay'?'dayStart':'nightStart';
await fetch('/api/set',{method:'POST',headers:H,body:JSON.stringify({[k]:this.value})});
toast('Время сохранено');
}));

async function loadBuz(){const r=await fetch('/api/buzzer');const d=await r.json();buz=d.enabled;document.getElementById('buzBtn').textContent=buz?'Вкл':'Выкл';}
async function togBuz(){buz=!buz;await fetch('/api/buzzer',{method:'POST',headers:H,body:JSON.stringify({enabled:buz})});document.getElementById('buzBtn').textContent=buz?'Вкл':'Выкл';toast(buz?'Звук включён':'Звук выключен');}

async function wifiStat(){
try{
const r=await fetch('/api/wifi/status');
const d=await r.json();
netMode=d.status==='ap'?'AP':'STA';
netIp=d.ip||location.hostname||'0.0.0.0';
document.getElementById('wInfo').textContent=d.status==='connected'?'Подключено: '+d.ssid+' ('+netIp+')':'Точка доступа: '+(d.ssid||'ThermoSmart')+' ('+netIp+')';
updateFooter();
}catch(e){}
}

async function scanWifi(){
const l=document.getElementById('wList');l.innerHTML='<div style="font-size:12px;color:var(--mt)">Поиск сетей...</div>';
const poll=async()=>{const r=await fetch('/api/wifi/scan');const d=await r.json();if(d.scanning){setTimeout(poll,1000);return;}
l.innerHTML=(d.networks||[]).map(n=>'<button type="button" onclick="document.getElementById(\'wSsid\').value=\''+n.ssid.replace(/'/g,"\\'")+'\'"><span>'+n.ssid+'</span><span>'+n.rssi+' dBm</span></button>').join('')||'Сети не найдены';};
poll();
}
async function connWifi(){const ssid=document.getElementById('wSsid').value.trim(),password=document.getElementById('wPass').value;if(!ssid)return;await fetch('/api/wifi/connect',{method:'POST',headers:H,body:JSON.stringify({ssid,password})});toast('Сохранено. Перезагрузка...');}

async function chgPass(){
const o=document.getElementById('pOld').value,n=document.getElementById('pNew').value;
const r=await fetch('/change-password',{method:'POST',headers:H,body:JSON.stringify({old:o,new:n})});
const d=await r.json();
if(d.status==='ok'){toast('Пароль изменён');setTimeout(()=>location.reload(),800);}else toast(d.message||'Ошибка');
}

function upOta(){
const f=document.getElementById('otaF').files[0];if(!f)return;
const fd=new FormData();fd.append('firmware',f);
const x=new XMLHttpRequest();x.open('POST','/update');
x.onload=()=>toast(x.status===200?'Прошито! Перезагрузка...':'Ошибка OTA');
x.send(fd);toast('Загрузка...');
}

async function sysReboot(){
if(!confirm('Перезагрузить?'))return;
toast('Перезагрузка устройства...');
try{await fetch('/restart');}catch(e){}
}

async function sysResetWifi(){
if(!confirm('Сбросить Wi-Fi?'))return;
toast('Настройки Wi-Fi сброшены. Перезагрузка...');
try{await fetch('/reset-wifi',{method:'POST'});}catch(e){}
}

async function sysFactoryReset(){
if(!confirm('Сбросить все настройки?'))return;
toast('Сброс до заводских настроек. Перезагрузка...');
try{await fetch('/factory-reset');}catch(e){}
}

document.addEventListener('DOMContentLoaded',()=>{
load();
loadBuz();
wifiStat();
setInterval(()=>{if(!document.hidden)load();},5000);
setInterval(()=>{if(!document.hidden)wifiStat();},15000);
document.addEventListener('visibilitychange',()=>{
if(!document.hidden){load();wifiStat();}
});
});
</script>
</body>
</html>
)rawliteral";

#endif
