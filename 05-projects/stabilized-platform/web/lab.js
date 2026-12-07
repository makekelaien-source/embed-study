(() => {
  "use strict";
  const $ = selector => document.querySelector(selector);
  const $$ = selector => Array.from(document.querySelectorAll(selector));
  const sim = window.PlatformSim.create();
  const state = sim.state;
  const rig = window.createRigView($("#rig-canvas"));
  const plot = $("#plot");
  const names = {single:"单轴俯仰", dual:"双轴手动", auto:"自动稳平"};
  const samples = [];
  let paused = false, activeTab = "bench", lastFrame = 0, lastPaint = 0;
  const signed = value => (Math.abs(value)<0.05 ? "0.0" : (value>0?"+":"")+value.toFixed(1));
  const rangeSpecs = [
    ["knobPitch","俯仰","knobs"],["knobRoll","横滚","knobs"],
    ["basePitch","前缘倾角","base"],["baseRoll","右缘倾角","base"]
  ];
  rangeSpecs.forEach(([key,label,group]) => {
    const row = document.createElement("div");
    row.className = "range-line";
    row.innerHTML = '<label class="range-label" for="'+key+'">'+label+'<output for="'+key+'"></output></label>'+
      '<input type="range" id="'+key+'" min="-15" max="15" step="0.5" value="0">';
    row.style.setProperty("--track",key.endsWith("Roll")?"#c17846":"#238273");
    $("#"+group).append(row);
    row.querySelector("input").oninput = e => { sim.setInput(key, Number(e.target.value)); render(); };
  });
  const metricNames = ["托盘俯仰角","托盘横滚角","IMU 样本年龄"];
  $("#metrics").innerHTML = metricNames.map(name=>'<div class="metric"><span class="metric-name">'+name+
    '</span><strong><b></b><small></small></strong><span class="subread"></span></div>').join("");
  const metrics = $$(".metric");
  function updateMetric(index,value,unit,sub) {
    const card=metrics[index];
    card.querySelector("b").textContent=value; card.querySelector("small").textContent=unit;
    card.querySelector(".subread").textContent=sub;
  }
  function record() {
    samples.push({t:state.time,p:state.trayPitch,r:state.trayRoll,bp:state.basePitch,br:state.baseRoll,
      cp:state.commandPitch,cr:state.commandRoll,ip:state.imuPitch,ir:state.imuRoll,mode:state.mode,fault:state.fault});
    while(samples.length>1 && samples[0].t<state.time-12) samples.shift();
  }
  function render() {
    for(const [key] of rangeSpecs) {
      const input=$("#"+key), row=input.closest(".range-line"), value=state[key];
      const locked=key.startsWith("knob") && (state.mode==="auto" || (key==="knobRoll" && state.mode==="single"));
      input.disabled=locked; row.classList.toggle("off",locked);
      input.value=value; input.setAttribute("aria-valuetext",value+" 度");
      row.querySelector("output").textContent=signed(value)+"°";
      const p=50+value/30*100;
      row.style.setProperty("--lo",Math.min(50,p)+"%");row.style.setProperty("--hi",Math.max(50,p)+"%");
    }
    $$("[data-mode]").forEach(b=>{
      b.setAttribute("aria-pressed",String(b.dataset.mode===state.mode));
      b.disabled=b.dataset.mode==="auto" && !state.imuLive && state.mode!=="auto";
    });
    $("#imu").checked=state.imuLive;
    $("#restart").disabled=!state.imuLive;
    $("#fault-message").hidden=!state.fault;
    $("#mode-in-view").textContent=names[state.mode];
    const badge=$("#run-state");
    const status=state.fault?"故障锁存":paused?"仿真已暂停":"仿真运行中";
    badge.classList.toggle("warn",state.fault||paused);
    badge.lastChild.nodeValue=status;
    updateMetric(0,signed(state.trayPitch),"°","关节指令 "+signed(state.commandPitch)+"°");
    updateMetric(1,signed(state.trayRoll),"°","关节指令 "+signed(state.commandRoll)+"°");
    updateMetric(2,Math.round(state.sampleAge).toString(),"ms",state.imuLive?"反馈更新中":"保持最后一帧");
    $("#elapsed").textContent="t = "+state.time.toFixed(1)+" s";
    const pause=$("#pause");pause.title=paused?"继续仿真":"暂停仿真";pause.setAttribute("aria-label",pause.title);
    pause.querySelector("use").setAttribute("href",paused?"#playicon":"#pauseicon");
    rig.setState(state);
    if(activeTab==="bench") drawPlot();
  }
  const plotContext=plot.getContext("2d");
  function drawPlot() {
    const w=plot.clientWidth,h=plot.clientHeight;
    if(!w || !h)return;
    const dpi=Math.min(window.devicePixelRatio||1,2);
    if(plot.width!==Math.round(w*dpi) || plot.height!==Math.round(h*dpi)) {
      plot.width=Math.round(w*dpi);plot.height=Math.round(h*dpi);
    }
    const ctx=plotContext;ctx.setTransform(dpi,0,0,dpi,0,0);ctx.clearRect(0,0,w,h);
    const l=36,r=w-9,t=8,b=h-19, end=Math.max(12,state.time), start=end-12;
    const peak=samples.reduce((v,n)=>Math.max(v,Math.abs(n.p),Math.abs(n.r)),0);
    const limit=peak>15?30:15;
    const x=ms=>l+(r-l)*(ms-start)/12, y=val=>b-(b-t)*(val+limit)/(2*limit);
    ctx.font='10px Consolas, monospace';ctx.lineWidth=1;
    for(const level of [-limit,-limit/2,0,limit/2,limit]) {
      const yy=y(level);ctx.strokeStyle=level===0?"#bccdc6":"#e1e8e3";
      ctx.beginPath();ctx.moveTo(l,yy);ctx.lineTo(r,yy);ctx.stroke();
      ctx.fillStyle="#62746c";ctx.textAlign="right";ctx.fillText(level+"°",l-6,yy+3);
    }
    const interval=w<480?3:2;
    for(let sec=Math.ceil(start/interval)*interval;sec<=end;sec+=interval) {
      const xx=x(sec);ctx.strokeStyle="#e6ece8";ctx.beginPath();ctx.moveTo(xx,t);ctx.lineTo(xx,b);ctx.stroke();
      ctx.textAlign=xx>r-12?"right":"center";ctx.fillStyle="#6a7e74";ctx.fillText(sec+"s",xx,b+13);
    }
    for(const [key,col] of [["p","#198577"],["r","#c17641"]]) {
      ctx.strokeStyle=col;ctx.lineWidth=2;ctx.beginPath();
      samples.forEach((s,i)=>i?ctx.lineTo(x(s.t),y(s[key])):ctx.moveTo(x(s.t),y(s[key])));
      ctx.stroke();const s=samples.at(-1);
      if(s){ctx.fillStyle=col;ctx.beginPath();ctx.arc(x(s.t),y(s[key]),2.7,0,2*Math.PI);ctx.fill();}
    }
  }
  function navigate() {
    const hash=location.hash.slice(1);
    activeTab=["cases","guide"].includes(hash)?hash:"bench";
    $$(".tabpage").forEach(s=>s.hidden=s.id!==activeTab);
    $$("[data-tab]").forEach(a=>{
      if(a.dataset.tab===activeTab)a.setAttribute("aria-current","page");else a.removeAttribute("aria-current");
    });
    if(activeTab==="bench")render();
  }
  window.addEventListener("hashchange",navigate);
  $$("[data-mode]").forEach(b=>b.onclick=()=>{sim.setMode(b.dataset.mode);render();});
  $("#tilt").onclick=()=>{sim.setInput("baseRoll",10);render();};
  $("#imu").onchange=e=>{sim.setInput("imuLive",e.target.checked);render();};
  $("#restart").onclick=()=>{sim.restart();render();};
  $("#camera-reset").onclick=()=>rig.resetView();
  $("#pause").onclick=()=>{paused=!paused;render();};
  $("#reset-all").onclick=()=>{
    sim.reset();sim.setMode("dual");paused=false;samples.length=0;record();rig.resetView();render();
  };
  $("#export").onclick=()=>{
    const columns=["sim_time_s","mode","base_pitch_deg","base_roll_deg","joint_command_pitch_deg","joint_command_roll_deg","tray_pitch_deg","tray_roll_deg","imu_pitch_deg","imu_roll_deg","fault"];
    const csv=[columns.join(","),...samples.map(s=>[s.t.toFixed(3),s.mode,...[s.bp,s.br,s.cp,s.cr,s.p,s.r,s.ip,s.ir].map(x=>x.toFixed(3)),Number(s.fault)].join(","))].join("\r\n");
    const url=URL.createObjectURL(new Blob([csv],{type:"text/csv;charset=utf-8"}));
    const a=document.createElement("a");a.href=url;a.download="motion-lab-simulation.csv";a.click();setTimeout(()=>URL.revokeObjectURL(url),1500);
  };
  const cases=[
    ["单轴与回中","俯仰经过 +10° 和 −10° 再回中，横滚保持零位。",s=>{
      s.setMode("single");s.setInput("knobRoll",12);
      for(const val of [10,-10,0]){
        s.setInput("knobPitch",val);s.step(1.2);
        if(Math.abs(s.state.trayPitch-val)>.01 || Math.abs(s.state.trayRoll)>.01)return false;
      }return true;}],
    ["双轴手动","同时给出俯仰 +5°、横滚 −10°，检查两轴方向。",s=>{
      s.setMode("dual");s.setInput("knobPitch",5);s.setInput("knobRoll",-10);s.step(1);
      return Math.abs(s.state.trayPitch-5)<.01 && Math.abs(s.state.trayRoll+10)<.01;}],
    ["固定中位基线","底座右倾 10°，关节保持中位，检查托盘是否随底座倾斜。",s=>{
      s.setMode("dual");s.setInput("baseRoll",10);s.step(.2);return s.state.trayRoll===10 && s.state.jointRoll===0;}],
    ["稳平与切回手动","底座右倾时切入稳平，回正后切手动，检查目标交接。",s=>{
      s.setMode("dual");s.setInput("baseRoll",10);s.step(.2);s.setMode("auto");s.step(2);
      const level=Math.abs(s.state.trayRoll)<1 && s.state.commandRoll<0;
      s.setInput("knobRoll",4);s.setMode("dual");s.step(1);return level && Math.abs(s.state.commandRoll-4)<.01;}],
    ["俯仰反向纠偏","把底座前缘降低 10°，检查自动模式是否抬高内轴。",s=>{
      s.setInput("basePitch",-10);s.setMode("auto");s.step(2);return s.state.jointPitch>9 && Math.abs(s.state.trayPitch)<1;}],
    ["超时锁存与恢复","自动模式停更满 100 ms，恢复数据后仍须显式重新使能。",s=>{
      s.setMode("auto");s.setInput("imuLive",false);s.step(.099);if(s.state.fault)return false;
      s.step(.001);if(!s.state.fault)return false;s.setInput("imuLive",true);s.step(.04);
      return s.state.fault && s.restart() && !s.state.fault;}],
    ["异步停更","两次控制更新之间中断 IMU，核对首次超时检查。",s=>{
      s.setMode("auto");s.step(.01);s.setInput("imuLive",false);s.step(.1);
      if(s.state.fault)return false;s.step(.01);return s.state.fault && Math.abs(s.state.sampleAge-110)<.01;}]
  ];
  const list=$("#test-list");
  for(const [title,note] of cases){
    const div=document.createElement("div");div.className="case";div.innerHTML="<h3>"+title+"</h3><p>"+note+"</p><output>待运行</output>";list.append(div);
  }
  $("#run-tests").onclick=()=>{
    let pass=0;cases.forEach((row,i)=>{
      let ok=false;try{ok=row[2](window.PlatformSim.create());}catch(error){console.error(error);}
      const out=list.children[i].querySelector("output");out.textContent=ok?"通过":"失败";out.className=ok?"pass":"fail";if(ok)pass++;
    });$("#test-summary").textContent=pass+" / "+cases.length+" 个仿真用例通过";
  };
  function frame(time) {
    const dt=lastFrame?Math.min((time-lastFrame)/1000,.05):0;lastFrame=time;
    if(!paused && activeTab==="bench" && !document.hidden) {
      sim.step(dt);
      if(!samples.length||state.time-samples.at(-1).t>=.05)record();
    }
    if(activeTab==="bench" && time-lastPaint>=75){render();lastPaint=time;}
    requestAnimationFrame(frame);
  }
  // A reproducible starting pose and its model-generated history.
  sim.setMode("dual");record();
  for(let i=0;i<70;i++){
    if(i===10)sim.setInput("knobPitch",8);
    if(i===25)sim.setInput("knobRoll",-5);
    sim.step(.05);record();
  }
  navigate();requestAnimationFrame(frame);
})();
