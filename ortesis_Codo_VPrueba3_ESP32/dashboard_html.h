// ============================================================
// PAGINA DEL DASHBOARD (generada desde dashboard.html)
// No editar a mano: si se cambia dashboard.html, copiar su
// contenido completo entre R"DASH( y )DASH".
// ============================================================
#pragma once
const char DASHBOARD_HTML[] PROGMEM = R"DASH(<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Órtesis de codo · Dashboard</title>
<style>
:root{
  --bg:#f4f5f7; --card:#ffffff; --ink:#16181d; --ink2:#5b616e; --ink3:#8a909c;
  --line:#e3e5ea; --axis:#c2c2c2; --node:#f7f8fa; --node-line:#cfd3da;
  --accent:#2f6fde; --accent-soft:#e6eefc; --good:#0aac23; --good-text:#006c10;
  --warn:#fbb315; --crit:#dc3c3d; --crit-soft:#fdecec; --edge:#b9bec8;
  --shadow:0 1px 2px rgba(16,24,40,.06),0 1px 3px rgba(16,24,40,.08);
}
@media (prefers-color-scheme:dark){
  :root{
    --bg:#0f1012; --card:#191919; --ink:#eceef2; --ink2:#a8adb7; --ink3:#7b818c;
    --line:#2a2c31; --axis:#474747; --node:#202227; --node-line:#3a3d44;
    --accent:#5b8ef0; --accent-soft:#1d2a44; --good-text:#53c556;
    --crit-soft:#3a1c1d; --edge:#555a63; --shadow:none;
  }
}
*{box-sizing:border-box}
html,body{margin:0;background:var(--bg);color:var(--ink);
  font:15px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,Helvetica,Arial,sans-serif}
.tab{font-variant-numeric:tabular-nums}
header{display:flex;flex-wrap:wrap;align-items:center;gap:12px 20px;padding:16px 24px;
  background:var(--card);border-bottom:1px solid var(--line)}
header h1{font-size:19px;margin:0;font-weight:650;letter-spacing:-.01em}
header .sub{color:var(--ink2);font-size:13px}
.grow{flex:1}
.pill{display:inline-flex;align-items:center;gap:8px;padding:5px 12px;border-radius:999px;
  font-size:13px;font-weight:600;background:var(--node);border:1px solid var(--line);color:var(--ink2)}
.pill .dot{width:9px;height:9px;border-radius:50%;background:var(--ink3)}
.pill.on .dot{background:var(--good)} .pill.on{color:var(--good-text)}
.pill.stale .dot{background:var(--warn)}
button{font:inherit;font-weight:600;font-size:14px;border-radius:10px;padding:9px 16px;cursor:pointer;
  border:1px solid var(--node-line);background:var(--card);color:var(--ink)}
button:hover{background:var(--node)}
button:disabled{opacity:.45;cursor:not-allowed}
button.primary{background:var(--accent);border-color:var(--accent);color:#fff}
button.primary:hover{filter:brightness(1.06)}
button.danger{background:var(--crit);border-color:var(--crit);color:#fff}
button.danger:hover{filter:brightness(1.06)}
select{font:inherit;font-size:14px;padding:8px 10px;border-radius:10px;border:1px solid var(--node-line);
  background:var(--card);color:var(--ink)}
main{display:grid;grid-template-columns:minmax(0,1.65fr) minmax(300px,1fr);gap:18px;padding:18px 24px 28px;
  max-width:1500px;margin:0 auto}
@media (max-width:980px){main{grid-template-columns:1fr;padding:14px} main>.col:last-child{order:-1} #banner{order:-2}}
.card{background:var(--card);border:1px solid var(--line);border-radius:14px;box-shadow:var(--shadow);padding:16px 18px}
.card h2{font-size:13px;text-transform:uppercase;letter-spacing:.06em;color:var(--ink2);margin:0 0 10px;font-weight:650}
.col{display:flex;flex-direction:column;gap:18px;min-width:0}
#banner{display:none;grid-column:1/-1;align-items:center;gap:14px;padding:14px 18px;border-radius:14px;
  background:var(--crit-soft);border:1px solid var(--crit);color:var(--ink)}
#banner.show{display:flex}
#banner .ic{flex:none;width:30px;height:30px;border-radius:50%;background:var(--crit);color:#fff;
  display:grid;place-items:center;font-weight:800}
#banner b{font-size:16px}
/* maquina de estados */
#fsm{width:100%;height:auto;display:block}
.nd rect{fill:var(--node);stroke:var(--node-line);stroke-width:1.5;transition:fill .25s,stroke .25s}
.nd text{fill:var(--ink);font-size:14px;font-weight:600;text-anchor:middle;dominant-baseline:central}
.nd .k{fill:var(--ink3);font-size:10.5px;font-weight:600;letter-spacing:.04em}
.nd.act rect{fill:var(--accent);stroke:var(--accent)}
.nd.act text{fill:#fff}
.nd.act .k{fill:rgba(255,255,255,.8)}
.nd.mov.act rect{animation:pulse 1.1s ease-in-out infinite}
@keyframes pulse{50%{stroke-width:6;stroke-opacity:.35}}
.nd.em rect{stroke:var(--crit);stroke-dasharray:5 4}
.nd.em text{fill:var(--crit)}
.nd.em.act rect{fill:var(--crit);stroke:var(--crit);stroke-dasharray:none}
.nd.em.act text{fill:#fff}
.ed{fill:none;stroke:var(--edge);stroke-width:1.6;transition:stroke .3s}
.ed.dash{stroke-dasharray:5 5}
.ed.hot{stroke:var(--accent);stroke-width:3}
.el{fill:var(--ink2);font-size:11.5px}
.el.hot{fill:var(--accent);font-weight:700}
#ah path{fill:var(--edge)} #ahh path{fill:var(--accent)}
.legend{display:flex;flex-wrap:wrap;gap:16px;margin-top:8px;color:var(--ink2);font-size:12.5px}
.legend span{display:inline-flex;align-items:center;gap:6px}
.sw{width:14px;height:10px;border-radius:3px;display:inline-block}
/* tiles */
.tiles{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:12px}
@media (max-width:700px){.tiles{grid-template-columns:repeat(2,minmax(0,1fr))}}
.tile{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:14px 16px;box-shadow:var(--shadow);min-width:0}
.tile .lb{font-size:12.5px;color:var(--ink2);font-weight:600}
.tile .v{font-size:34px;font-weight:700;letter-spacing:-.02em;line-height:1.15;margin-top:4px;white-space:nowrap}
.tile .v small{font-size:18px;color:var(--ink3);font-weight:600}
.tile .hint{font-size:12px;color:var(--ink3);margin-top:2px}
.bar{height:8px;border-radius:999px;background:var(--line);overflow:hidden;margin-top:10px}
.bar>i{display:block;height:100%;width:0;background:var(--accent);border-radius:999px;transition:width .2s linear}
/* brazo */
#armwrap{display:flex;gap:16px;align-items:center}
#arm{width:200px;flex:none}
#armwrap .big{font-size:58px;font-weight:750;letter-spacing:-.03em;line-height:1}
#armwrap .big small{font-size:24px;color:var(--ink3)}
.phase{font-size:17px;font-weight:650;margin-top:8px}
.muted{color:var(--ink2);font-size:13px}
.note{font-size:12px;color:var(--ink3);margin-top:10px}
/* controles */
.ctrls{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.ctrls button{padding:13px 10px;font-size:15px}
.ctrls .wide{grid-column:1/-1}
/* log */
#log{list-style:none;margin:0;padding:0;max-height:260px;overflow:auto;font-size:13.5px}
#log li{display:flex;gap:10px;padding:6px 0;border-top:1px solid var(--line)}
#log li:first-child{border-top:none}
#log time{color:var(--ink3);flex:none;width:64px}
#log .emg{color:var(--crit);font-weight:700}
#log .ok{color:var(--good-text);font-weight:600}
details{margin-top:10px} summary{cursor:pointer;color:var(--ink2);font-size:13px}
#raw{font:12px/1.4 ui-monospace,Consolas,monospace;white-space:pre-wrap;max-height:180px;overflow:auto;
  background:var(--node);border-radius:8px;padding:8px;margin:8px 0 0;color:var(--ink2)}
.row{display:flex;gap:10px;align-items:center;flex-wrap:wrap}
</style>
</head>
<body>
<header>
  <div>
    <h1>Órtesis motorizada de codo</h1>
    <div class="sub">Prototipo · monitoreo en tiempo real de la sesión de ejercicio</div>
  </div>
  <div class="grow"></div>
  <span id="conn" class="pill"><span class="dot"></span><span id="connTxt">Sin conexión</span></span>
  <div class="row" id="srcCtrls">
    <button id="btnUsb" class="primary" title="Conectar a la ESP32 por cable USB (Chrome o Edge)">Conectar USB</button>
    <button id="btnSim" title="Simula la órtesis sin hardware">Simulación</button>
    <select id="simSpeed" title="Velocidad de la simulación" hidden>
      <option value="1">Simulación ×1</option><option value="4">×4</option><option value="10">×10</option>
    </select>
  </div>
</header>

<main>
  <div id="banner" role="alert">
    <div class="ic" aria-hidden="true">!</div>
    <div><b>EMERGENCIA</b> · servo suelto, sin fuerza. <span id="bannerCause"></span><br>
    <span class="muted">Para salir: pulsar y soltar el pulsador de emergencia, o «Salir de emergencia».</span></div>
  </div>

  <div class="col">
    <div class="card">
      <h2>Máquina de estados</h2>
      <svg id="fsm" viewBox="0 0 900 450" role="img" aria-label="Diagrama de la máquina de estados con el estado actual destacado">
        <defs>
          <marker id="ah" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path d="M0,0 L10,5 L0,10 z"/></marker>
          <marker id="ahh" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path d="M0,0 L10,5 L0,10 z"/></marker>
        </defs>
        <g id="edges"></g>
        <g id="nodes"></g>
      </svg>
      <div class="legend">
        <span><i class="sw" style="background:var(--accent)"></i>Estado actual</span>
        <span><i class="sw" style="background:var(--node);border:1px solid var(--node-line)"></i>Otros estados</span>
        <span><i class="sw" style="border:1.5px dashed var(--crit)"></i>Emergencia: desde cualquier estado (pulsador, comando E o timeout)</span>
        <span>DETENER: cualquier estado de la sesión → Espera</span>
      </div>
    </div>

    <div class="tiles">
      <div class="tile"><div class="lb">Serie</div><div class="v tab" id="tSerie">—</div><div class="hint" id="hSerie">&nbsp;</div></div>
      <div class="tile"><div class="lb">Repetición</div><div class="v tab" id="tRep">—</div><div class="hint" id="hRep">&nbsp;</div></div>
      <div class="tile"><div class="lb">Repeticiones de la sesión</div><div class="v tab" id="tTot">—</div>
        <div class="bar"><i id="bTot"></i></div></div>
      <div class="tile"><div class="lb">Tiempo de sesión</div><div class="v tab" id="tTime">—</div><div class="hint" id="hSes">&nbsp;</div></div>
    </div>
  </div>

  <div class="col">
    <div class="card">
      <h2>Codo</h2>
      <div id="armwrap">
        <svg id="arm" viewBox="0 0 200 230" aria-hidden="true">
          <path id="arcRange" fill="none" stroke="var(--accent-soft)" stroke-width="16" stroke-linecap="round"/>
          <line x1="70" y1="20" x2="70" y2="120" stroke="var(--ink3)" stroke-width="20" stroke-linecap="round"/>
          <g id="fore"><line x1="70" y1="120" x2="70" y2="230" stroke="var(--accent)" stroke-width="16" stroke-linecap="round" transform="translate(0,0)"/></g>
          <circle cx="70" cy="120" r="13" fill="var(--card)" stroke="var(--ink2)" stroke-width="4"/>
          <circle cx="70" cy="20" r="12" fill="var(--ink3)"/>
        </svg>
        <div>
          <div class="big tab"><span id="ang">—</span><small>°</small></div>
          <div class="muted">ángulo de codo (0° = estirado)</div>
          <div class="phase" id="phase">—</div>
          <div class="muted tab" id="phaseTime">&nbsp;</div>
        </div>
      </div>
      <div class="bar" title="Avance del estado actual"><i id="bPhase"></i></div>
      <div class="note">Ángulo enviado al servo. Este prototipo aún no mide la posición real del codo.</div>
    </div>

    <div class="card">
      <h2>Control</h2>
      <div class="ctrls">
        <button class="primary" id="cI">Iniciar sesión</button>
        <button id="cS">Salir de emergencia</button>
        <button class="danger wide" id="cE">EMERGENCIA</button>
      </div>
      <div class="note">El pulsador físico de emergencia sigue siendo la protección principal.</div>
    </div>

    <div class="card">
      <h2>Eventos</h2>
      <ul id="log"></ul>
      <details><summary>Monitor serie (texto de la ESP32)</summary><pre id="raw"></pre></details>
    </div>
  </div>
</main>

<script>
"use strict";
// ---------- Estados y diagrama ----------
const ST = {
  ARRANQUE:{t:"Arranque",x:105,y:55},
  ESPERA:{t:"Espera",x:105,y:205},
  EMERGENCIA:{t:"Emergencia",x:105,y:385,em:1},
  FLEXIONANDO:{t:"Flexionando",x:350,y:75,mov:1},
  PAUSA_FLEXION:{t:"Pausa en flexión",x:700,y:75},
  EXTENDIENDO:{t:"Extendiendo",x:700,y:255,mov:1},
  PAUSA_EXTENSION:{t:"Pausa en extensión",x:350,y:255},
  DESCANSO:{t:"Descanso",x:565,y:165},
  VOLVIENDO_A_DESCANSO:{t:"Volviendo a descanso",x:700,y:385,mov:1}
};
const W=170,H=48;
// [desde, hasta, etiqueta, path, posicion etiqueta, clase]
const EDGES = [
  ["ARRANQUE","ESPERA","posición inicial","M105,79 L105,181",[95,132,"end"]],
  ["ESPERA","FLEXIONANDO","INICIO","M190,195 C225,150 230,90 265,80",[176,150,"start"]],
  ["FLEXIONANDO","PAUSA_FLEXION","llegó a flexión","M435,75 L615,75",[525,64,"middle"]],
  ["PAUSA_FLEXION","EXTENDIENDO","fin de pausa","M700,99 L700,231",[710,170,"start"]],
  ["EXTENDIENDO","PAUSA_EXTENSION","llegó a extensión","M615,268 L435,268",[525,286,"middle"]],
  ["PAUSA_EXTENSION","FLEXIONANDO","siguiente repetición","M325,231 L325,99",[335,170,"start"]],
  ["PAUSA_EXTENSION","DESCANSO","fin de serie","M420,231 L510,189",[470,226,"start"]],
  ["DESCANSO","FLEXIONANDO","siguiente serie","M510,141 L420,99",[470,112,"start"]],
  ["PAUSA_EXTENSION","ESPERA","fin de sesión","M265,262 C225,262 215,215 190,210",[205,252,"end"]],
  ["VOLVIENDO_A_DESCANSO","DESCANSO","","M615,378 C592,372 590,300 600,189",null,"dash"],
  ["EMERGENCIA","ESPERA","salir (S o pulsador)","M105,361 L105,229",[115,300,"start"]]
];
const svgNS="http://www.w3.org/2000/svg";
const $=id=>document.getElementById(id);
function mk(tag,attrs,parent){const e=document.createElementNS(svgNS,tag);for(const k in attrs)e.setAttribute(k,attrs[k]);if(parent)parent.appendChild(e);return e;}
const nodeEls={}, edgeEls={};
(function draw(){
  const ge=$("edges"), gn=$("nodes");
  for(const [a,b,lab,d,lp,cls] of EDGES){
    const p=mk("path",{d,class:"ed"+(cls?" "+cls:""),"marker-end":"url(#ah)"},ge);
    let t=null;
    if(lab&&lp){t=mk("text",{x:lp[0],y:lp[1],class:"el","text-anchor":lp[2]},ge);t.textContent=lab;}
    edgeEls[a+">"+b]={p,t};
  }
  for(const k in ST){
    const s=ST[k];
    const g=mk("g",{class:"nd"+(s.mov?" mov":"")+(s.em?" em":"")},gn);
    mk("rect",{x:s.x-W/2,y:s.y-H/2,width:W,height:H,rx:12},g);
    const t=mk("text",{x:s.x,y:s.y},g); t.textContent=(s.em?"⚠ ":"")+s.t;
    nodeEls[k]=g;
  }
})();
let hotEdge=null, hotTimer=null;
function highlight(prev,cur){
  for(const k in nodeEls) nodeEls[k].classList.toggle("act",k===cur);
  if(hotEdge){hotEdge.p.classList.remove("hot");hotEdge.p.setAttribute("marker-end","url(#ah)");if(hotEdge.t)hotEdge.t.classList.remove("hot");}
  hotEdge=edgeEls[prev+">"+cur]||null;
  if(hotEdge){hotEdge.p.classList.add("hot");hotEdge.p.setAttribute("marker-end","url(#ahh)");if(hotEdge.t)hotEdge.t.classList.add("hot");
    clearTimeout(hotTimer);const he=hotEdge;hotTimer=setTimeout(()=>{he.p.classList.remove("hot");he.p.setAttribute("marker-end","url(#ah)");if(he.t)he.t.classList.remove("hot");},2500);}
}

// ---------- Brazo ----------
const EL={x:70,y:120}, FORE=110;
function polar(deg,r){const a=deg*Math.PI/180;return [EL.x+r*Math.sin(a),EL.y+r*Math.cos(a)];}
function setRange(ex,fl){
  const r=62,[x1,y1]=polar(ex,r),[x2,y2]=polar(fl,r);
  $("arcRange").setAttribute("d",`M${x1.toFixed(1)},${y1.toFixed(1)} A${r},${r} 0 ${fl-ex>180?1:0},0 ${x2.toFixed(1)},${y2.toFixed(1)}`);
}
let angShown=null, angTarget=null;
function animArm(){
  if(angTarget!==null){
    angShown = angShown===null ? angTarget : angShown+(angTarget-angShown)*0.25;
    const [x,y]=polar(angShown,FORE);
    const l=$("fore").firstElementChild; l.setAttribute("x2",x.toFixed(1)); l.setAttribute("y2",y.toFixed(1));
  }
  requestAnimationFrame(animArm);
}
requestAnimationFrame(animArm);
setRange(5,110);

// ---------- Presentacion ----------
const PHASE={ARRANQUE:"Yendo a la posición inicial",ESPERA:"Esperando INICIO",FLEXIONANDO:"Doblando el codo",
  PAUSA_FLEXION:"Pausa con el codo doblado",EXTENDIENDO:"Estirando el codo",PAUSA_EXTENSION:"Pausa con el codo estirado",
  VOLVIENDO_A_DESCANSO:"Volviendo a extensión",DESCANSO:"Descanso entre series",EMERGENCIA:"Emergencia: servo suelto"};
const CAUSA={pulsador:"Causa: pulsador de emergencia.",comando:"Causa: comando de emergencia.",timeout:"Causa: la serie superó el tiempo máximo."};
function mmss(ms){const s=Math.max(0,Math.floor(ms/1000));return Math.floor(s/60)+":"+String(s%60).padStart(2,"0");}
function hhmmss(){const d=new Date();return d.toTimeString().slice(0,8);}
function log(txt,cls){const li=document.createElement("li");li.innerHTML=`<time class="tab">${hhmmss()}</time><span class="${cls||""}"></span>`;li.lastChild.textContent=txt;
  const ul=$("log");ul.prepend(li);while(ul.children.length>80)ul.lastChild.remove();}
function raw(line){const r=$("raw");r.textContent+=line+"\n";if(r.textContent.length>12000)r.textContent=r.textContent.slice(-9000);r.scrollTop=r.scrollHeight;}

let last=null, lastRecv=0, prevState=null;
function render(d){
  lastRecv=performance.now(); last=d;
  if(d.e!==prevState){
    if(prevState!==null){
      const cls=d.e==="EMERGENCIA"?"emg":"";
      log((ST[prevState]?ST[prevState].t:prevState)+" → "+(ST[d.e]?ST[d.e].t:d.e)+(d.e==="EMERGENCIA"&&CAUSA[d.c]?"  ("+d.c+")":""),cls);
      if(prevState==="PAUSA_EXTENSION"&&d.e==="ESPERA"&&d.rs===d.ns*d.nr) log("Sesión completada: "+d.rs+" repeticiones","ok");
    } else log("Conectado. Estado: "+(ST[d.e]?ST[d.e].t:d.e));
    highlight(prevState,d.e); prevState=d.e;
  }
  angTarget=d.a; $("ang").textContent=Math.round(d.a);
  setRange(d.ex,d.fl);
  $("phase").textContent=PHASE[d.e]||d.e;
  const showSes = d.ses || d.s>0;
  const fin = d.rs===d.ns*d.nr;
  $("tSerie").innerHTML = showSes ? `${d.s}<small> / ${d.ns}</small>` : "—";
  $("tRep").innerHTML   = showSes ? `${d.r}<small> / ${d.nr}</small>` : "—";
  $("tTot").innerHTML   = showSes ? `${d.rs}<small> / ${d.ns*d.nr}</small>` : "—";
  $("bTot").style.width = (showSes ? 100*d.rs/(d.ns*d.nr) : 0)+"%";
  const h = d.ses ? "en curso" : (!showSes ? "\u00a0" : (fin ? "sesión completa" : "sesión interrumpida"));
  $("hSerie").textContent = h; $("hRep").textContent = h;
  $("hSes").textContent = "Sesiones completas: "+d.sc;
  if(d.ses) $("tTime").textContent=mmss(d.tt);
  $("banner").classList.toggle("show",d.e==="EMERGENCIA");
  $("bannerCause").textContent=CAUSA[d.c]||"";
  $("cI").disabled = d.e!=="ESPERA";
  $("cS").disabled = d.e!=="EMERGENCIA";
  $("cE").disabled = d.e==="EMERGENCIA";
}
// avance continuo entre paquetes
function tick(){
  if(last){
    const el=performance.now()-lastRecv;
    const k = source==="sim" ? sim.speed : 1;
    const te=last.te+el*k;
    if(last.de>0){
      $("bPhase").style.width=Math.min(100,100*te/last.de)+"%";
      $("phaseTime").textContent=(te/1000).toFixed(1)+" s de "+(last.de/1000).toFixed(1)+" s";
    } else {$("bPhase").style.width="0%";$("phaseTime").textContent=" ";}
    if(last.ses) $("tTime").textContent=mmss(last.tt+el*k);
    const stale = source!=="sim" && el>1500;
    $("conn").classList.toggle("stale",stale); $("conn").classList.toggle("on",!stale);
    if(stale) $("connTxt").textContent=srcName+" · sin datos";
    else $("connTxt").textContent=srcName;
  }
  requestAnimationFrame(tick);
}
requestAnimationFrame(tick);

// ---------- Fuentes de datos ----------
let source=null, srcName="Sin conexión", sendCmd=()=>{};
function setSource(s,name){source=s;srcName=name;$("connTxt").textContent=name;$("conn").classList.add("on");}

// USB (Web Serial)
let port=null, writer=null;
$("btnUsb").onclick=async()=>{
  if(!("serial" in navigator)){alert("Este navegador no permite USB. Usa Google Chrome o Microsoft Edge en un computador.");return;}
  try{
    stopSim(); prevState=null;
    port=await navigator.serial.requestPort();
    await port.open({baudRate:115200});
    try{await port.setSignals({dataTerminalReady:false,requestToSend:false});}catch(e){}
    setSource("usb","USB conectado");
    log("Puerto USB abierto (la ESP32 puede reiniciarse al conectar)");
    const enc=new TextEncoderStream(); enc.readable.pipeTo(port.writable); writer=enc.writable.getWriter();
    sendCmd=c=>writer.write(c+"\n");
    const reader=port.readable.pipeThrough(new TextDecoderStream()).getReader();
    let buf="";
    for(;;){
      const {value,done}=await reader.read(); if(done)break;
      buf+=value; let i;
      while((i=buf.indexOf("\n"))>=0){
        const line=buf.slice(0,i).replace(/\r$/,""); buf=buf.slice(i+1);
        if(line.startsWith("@{")){try{render(JSON.parse(line.slice(1)));}catch(e){}}
        else if(line.trim()) raw(line);
      }
    }
  }catch(e){
    if(e.name==="NotFoundError") return;                       // el usuario cerro la ventana
    if(e.name==="NetworkError"||/open/i.test(e.message)){
      log("No se pudo abrir el puerto: está ocupado. Cierra el monitor serie del Arduino IDE (o el IDE), otras pestañas del dashboard, y vuelve a intentar.","emg");
    } else log("USB: "+e.message,"emg");
    try{ if(port) await port.close(); }catch(_){}
  }
};

// WiFi (pagina servida por la ESP32)
function startWifi(){
  setSource("wifi","WiFi · ESP32");
  $("btnUsb").hidden=true;
  sendCmd=c=>fetch("/cmd?c="+c).catch(()=>{});
  const poll=async()=>{
    try{const r=await fetch("/estado",{cache:"no-store"}); if(r.ok) render(await r.json());}catch(e){}
    if(source==="wifi") setTimeout(poll,250);
  };
  poll();
}

// Simulacion (misma logica que el firmware, valores de config.h)
const sim={speed:1,timer:null};
const CFG={ns:2,nr:15,ex:5,fl:110,pFlex:100,pExt:5000,pSer:60000,msGrado:10};
function stopSim(){if(sim.timer){clearInterval(sim.timer);sim.timer=null;} $("simSpeed").hidden=true;}
function startSim(){
  stopSim(); source=null; prevState=null;
  const S={e:"ARRANQUE",a:40,s:0,r:0,rs:0,sc:0,ses:false,c:"",t0:0,tState:0,tSes:0,from:40,to:5,dur:350,clock:0};
  function go(e){S.e=e;S.tState=S.clock;}
  function move(to){S.from=S.a;S.to=to;S.dur=Math.abs(to-S.a)*CFG.msGrado;}
  function rep(){go("FLEXIONANDO");move(CFG.fl);}
  function endRep(){S.rs++; if(S.r<CFG.nr){S.r++;rep();} else if(S.s<CFG.ns){go("DESCANSO");} else {S.sc++;S.ses=false;go("ESPERA");}}
  sendCmd=c=>{
    if(c==="I"&&S.e==="ESPERA"){S.ses=true;S.s=1;S.r=1;S.rs=0;S.c="";S.tSes=S.clock;raw("*** INICIANDO ***");rep();}
    else if(c==="E"&&S.e!=="EMERGENCIA"){S.c="comando";S.ses=false;go("EMERGENCIA");raw("!! PARADA EMERGENCIA !!");}
    else if(c==="S"&&S.e==="EMERGENCIA"){go("ESPERA");raw("Emergencia liberada.");}
  };
  setSource("sim","Simulación (sin hardware)");
  $("simSpeed").hidden=false;
  move(CFG.ex); go("ARRANQUE"); S.a=40; S.from=40;
  let lastT=performance.now();
  sim.timer=setInterval(()=>{
    const now=performance.now(); S.clock+=(now-lastT)*sim.speed; lastT=now;
    const te=S.clock-S.tState;
    const moving=["ARRANQUE","FLEXIONANDO","EXTENDIENDO","VOLVIENDO_A_DESCANSO"].includes(S.e);
    if(moving){
      const u=S.dur>0?Math.min(1,te/S.dur):1, c=u*u*(3-2*u);
      S.a=S.from+(S.to-S.from)*c;
      if(u>=1){S.a=S.to;
        if(S.e==="ARRANQUE") go("ESPERA");
        else if(S.e==="FLEXIONANDO") go("PAUSA_FLEXION");
        else if(S.e==="EXTENDIENDO") go("PAUSA_EXTENSION");
        else go("DESCANSO");}
    } else if(S.e==="PAUSA_FLEXION"&&te>=CFG.pFlex){go("EXTENDIENDO");move(CFG.ex);}
    else if(S.e==="PAUSA_EXTENSION"&&te>=CFG.pExt){endRep();}
    else if(S.e==="DESCANSO"&&te>=CFG.pSer){S.s++;S.r=1;rep();}
    const de={ARRANQUE:S.dur,FLEXIONANDO:S.dur,EXTENDIENDO:S.dur,VOLVIENDO_A_DESCANSO:S.dur,PAUSA_FLEXION:CFG.pFlex,PAUSA_EXTENSION:CFG.pExt,DESCANSO:CFG.pSer}[S.e]||0;
    render({e:S.e,a:S.a,s:S.s,ns:CFG.ns,r:S.r,nr:CFG.nr,rs:S.rs,sc:S.sc,ses:S.ses?1:0,te:S.clock-S.tState,de,
      tt:S.ses?S.clock-S.tSes:0,c:S.c,ex:CFG.ex,fl:CFG.fl,t:S.clock});
  },100);
}
$("btnSim").onclick=()=>{ if(source==="usb"){alert("Ya hay una conexión USB. Recarga la página para cambiar a simulación.");return;} startSim(); };
$("simSpeed").onchange=e=>{sim.speed=+e.target.value;};

$("cI").onclick=()=>sendCmd("I");
$("cS").onclick=()=>sendCmd("S");
$("cE").onclick=()=>sendCmd("E");
["cI","cS","cE"].forEach(id=>$(id).disabled=true);

// Servida desde la ESP32 -> WiFi automatico
if(location.protocol.startsWith("http") && /^192\.168\.4\.1$/.test(location.hostname)) startWifi();
else if(new URLSearchParams(location.search).has("sim")) startSim();
</script>
</body>
</html>
)DASH";
