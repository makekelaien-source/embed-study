/* Offline orthographic gimbal model. Coordinates are x-right, y-up, z-front. */
(() => {
  "use strict";
  const rad = angle => angle * Math.PI / 180;
  const mul = (a, s) => a.map(n => n * s);
  const add = (a, b) => a.map((n, i) => n + b[i]);
  const sub = (a, b) => a.map((n, i) => n - b[i]);
  const dot = (a, b) => a.reduce((sum, n, i) => sum + n * b[i], 0);
  const cross = (a, b) => [a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0]];
  const unit = a => mul(a, 1 / (Math.hypot(...a) || 1));
  const color = s => [1, 3, 5].map(i => parseInt(s.slice(i,i+2), 16) / 255);
  const blend = (c, gain) => c.map(v => Math.min(1, v * gain));
  const roll = (p, a) => [p[0]*Math.cos(a)-p[1]*Math.sin(a), p[0]*Math.sin(a)+p[1]*Math.cos(a), p[2]];
  const pitch = (p, a) => [p[0], p[1]*Math.cos(a)+p[2]*Math.sin(a), p[2]*Math.cos(a)-p[1]*Math.sin(a)];
  const pivot = [0, 63, 0];

  function chamferOutline(w, d, k) {
    const x=w/2, z=d/2;
    return [[-x+k,-z],[x-k,-z],[x,-z+k],[x,z-k],[x-k,z],[-x+k,z],[-x,z-k],[-x,-z+k]];
  }

  function makeModel() {
    const pieces = [];
    let layer = "base";
    const charcoal="#374348", black="#293137", rubber="#20292c", silver="#bdc6c7", alu="#a9b5b6";
    const brass="#d4a562", teal="#086555", ceramic="#394444", white="#e5e8dc";
    function face(points, c) {
      const n = unit(cross(sub(points[1],points[0]),sub(points[2],points[0])));
      pieces.push({points, n, c:typeof c === "string" ? color(c) : c, layer});
    }
    function skin(a,b,c) {
      for(let i=0;i<a.length;i++) {
        const j=(i+1)%a.length;
        face([a[i],a[j],b[j],b[i]],c);
      }
    }
    function plate(x,y,z,w,d,h,k,paint,bevel=0.5) {
      const outline=(width,depth,corner,level)=>chamferOutline(width,depth,corner).map(([u,v])=>[x+u,level,z+v]);
      const inset=Math.min(bevel,h*.3,w*.07,d*.07), c=color(paint);
      const bottom=outline(w-2*inset,d-2*inset,Math.max(.01,k-inset/2),y);
      const belt1=outline(w,d,k,y+inset), belt2=outline(w,d,k,y+h-inset);
      const top=outline(w-2*inset,d-2*inset,Math.max(.01,k-inset/2),y+h);
      face(bottom,c);skin(belt1,bottom,blend(c,.75));skin(belt2,belt1,c);
      skin(top,belt2,blend(c,1.05));face([...top].reverse(),c);
    }
    function cyl(start,end,r,paint,count=16, radius2=r) {
      const dir=unit(sub(end,start));
      const a=unit(cross(dir,Math.abs(dir[1])>.85?[1,0,0]:[0,1,0]));
      const b=cross(dir,a);
      const ring=(at,rr)=>Array.from({length:count},(_,i)=>{
        const t=2*Math.PI*i/count;
        return add(at,add(mul(a,rr*Math.cos(t)),mul(b,rr*Math.sin(t))));
      });
      const lo=ring(start,r), hi=ring(end,radius2);
      face([...lo].reverse(),paint);skin(lo,hi,paint);face(hi,paint);
    }
    function bolt(p,axis,r=1.7,mat=brass) {
      const top=add(p,mul(axis,.55));
      cyl(p,top,r,mat,12);cyl(top,add(top,mul(axis,.09)),r*.4,rubber,6);
    }
    function wire(points,paint,thickness=.5) {
      for(let i=1;i<points.length;i++)cyl(points[i-1],points[i],thickness,paint,7);
    }
    function frame(w,d,k,wi,di,ki,bottom,top,paint) {
      const out=chamferOutline(w,d,k), inside=chamferOutline(wi,di,ki);
      const points=(arr,h)=>arr.map(([x,z])=>[x,h,z]);
      const o=points(out,top),i=points(inside,top),ob=points(out,bottom),ib=points(inside,bottom);
      skin(o,ob,paint);skin(ib,i,paint);
      for(let t=0;t<8;t++) {
        const j=(t+1)%8;
        face([o[j],o[t],i[t],i[j]],paint);
        face([ob[t],ob[j],ib[j],ib[t]],paint);
      }
    }
    // Rubber feet, machined base, recessed seam and anodized top deck.
    for(const x of [-63,63])for(const z of [-44,44])cyl([x,-1,z],[x,4,z],7,rubber,18);
    plate(0,3,0,157,116,10,8,black,1.4);
    plate(0,13,0,155.4,114.8,1.1,7,rubber,.2);
    plate(0,14.1,0,156,115,2.8,7,charcoal,.55);
    for(const x of [-67,67])for(const z of [-48,48])bolt([x,17,z],[0,1,0],2.05,"#a7afb0");
    // Vent slots and a small six-position terminal on the left rear of the base.
    for(let j=0;j<7;j++)plate(-60,17,-22+j*4,18,1.6,.13,.55,rubber,.05);
    plate(-55,17,24,24,13,5,1.1,"#36564f");
    for(let j=0;j<4;j++)bolt([-63+j*5.3,22.1,24],[0,1,0],1.45,"#a9b5af");
    // The front and rear bearings carry the common roll axis (z axis).
    for(const z of [-47,47]) {
      plate(0,17,z,38,12,5,2.6,alu,.55);
      for(const x of [-14,14])bolt([x,22,z],[0,1,0],1.4,"#858f91");
      plate(0,21.5,z,20,8,35,1.8,silver,.65);
      plate(0,53,z,19.5,8.1,13,1.6,silver,.55);
      cyl([0,63,z-4.5],[0,63,z+4.5],9.9,silver,28);
    }
    cyl([0,63,-54],[0,63,-50],7.4,black,24);
    bolt([0,63,-54],[0,0,-1],3,"#aab3b3");
    // Fixed roll servo and its front cover / coaxial boss.
    plate(-6,44,55,31,13,26,2.1,black,.9);
    plate(-6,47,62,30.5,2.5,22,1.5,charcoal,.4);
    cyl([0,63,61],[0,63,64.4],6.3,rubber,24);
    cyl([0,63,64.4],[0,63,65.0],3.9,"#899597",20);
    bolt([0,63,65.05],[0,0,1],1.9);
    for(const x of [-18,6])for(const y of [48,67])bolt([x,y,63.35],[0,0,1],.8,"#9ca7a7");
    wire([[-19,47,54],[-24,40,56],[-25,30,53],[-22,19,49],[-34,18,40],[-46,20,27]],rubber,.9);
    wire([[-19,47,55.5],[-25.4,40,57],[-26,30,54],[-23,19,50],[-35,18,41],[-47,20,27]],"#aa7751",.55);
    // Outer silver gimbal is commanded about z; pitch motor rides on this frame.
    layer="roll";
    frame(114,84,9,101,71,6,-3.8,3.4,silver);
    for(const s of [-1,1]) {
      cyl([0,0,s*40],[0,0,s*46],4.25,"#616e71",20);
      plate(s*53.8,-4.1,0,7,21,10,1.8,alu);
      cyl([s*44,0,0],[s*56,0,0],4.3,"#606d70",20);
      for(const z of [-30,30])bolt([s*53.6,3.5,z],[0,1,0],1.4);
    }
    plate(59,-14,3,13,29,22,1.8,black,.65);
    plate(66,-11,3,2,28,18,1,charcoal,.4);
    cyl([64,0,0],[68.4,0,0],6.3,rubber,24);
    cyl([68.4,0,0],[69,0,0],3.7,"#909c9e",20);
    bolt([69,0,0],[1,0,0],1.8);
    for(const z of [-8,14])for(const y of [-8,5])bolt([67.05,y,z],[1,0,0],.75,"#9ba5a7");
    wire([[59,-11,14],[64,-17,19],[62,-25,23],[52,-31,25],[46,-32,22]],rubber,1.0);
    // Inner pitch platform, standoffs and a populated six-axis IMU breakout.
    layer="pitch";
    plate(0,-1.8,0,88,60,3.7,5,alu,.65);
    plate(0,1.88,0,85.5,57.5,.35,4.4,"#c5cecd",.08);
    for(const x of [-37,37])for(const z of [-23,23])bolt([x,2.3,z],[0,1,0],1.8,"#929d9e");
    for(const s of [-1,1]) {
      plate(s*42,-4.6,0,5.5,15,8.3,1.1,silver);
      cyl([s*43,0,0],[s*49.8,0,0],3.2,"#828e90",16);
    }
    const boardX=-2, boardZ=-1;
    for(const x of [-20,20])for(const z of [-12,12])cyl([boardX+x,2.24,boardZ+z],[boardX+x,5.3,boardZ+z],2.25,brass,6);
    plate(boardX,5.3,boardZ,48,32,1.7,2,teal,.24);
    for(const x of [-20,20])for(const z of [-12,12])bolt([boardX+x,7.05,boardZ+z],[0,1,0],1.55);
    plate(-4,7.08,0,12.4,10.5,1.6,.65,ceramic,.18);
    for(let j=0;j<5;j++) {
      for(const x of [-10.5,2.5])plate(x,7.08,-3.6+j*1.8,1.3,.55,.32,.15,"#c1cbc0",.07);
    }
    plate(-5,8.72,0,6.1,4.7,.08,.32,"#4c5757",.01);
    for(let j=0;j<4;j++) {
      plate(6.3+j*3.3,7.09,-5.5,1.4,3.6,.8,.17,"#beac8b",.15);
      plate(6.3+j*3.3,7.09,2.6,1.5,2.6,.6,.13,"#c1bcaa",.12);
    }
    for(let j=0;j<7;j++) {
      const x=-12+j*3.5;
      cyl([x,7.04,11],[x,7.12,11],1.0,"#d5b471",10);
      cyl([x,7.13,11],[x,7.16,11],.45,black,8);
    }
    plate(-9,7.06,-11.8,13,.6,.08,.15,white,.03);
    plate(3,7.06,-11.8,5,.6,.08,.15,white,.03);
    plate(-19,7.07,1.0,5.2,9.2,3.5,.6,"#e4e4d8");
    for(let j=0;j<4;j++)wire([[-21.3,8.7,-2+j*1.8],[-28,9.8,-3+j*1.7],[-32,7.8,-10+j],[-39,4.6,-17+j*.9],[-43,2,-20+j*.9]],["#b88053","#485553","#688782","#63776c"][j],.48);
    return pieces;
  }

  // Calculate the same projection for the hardware and software drawing paths.
  function makeCamera(yaw, elevation) {
    return {
      right:[Math.cos(yaw),0,-Math.sin(yaw)],
      up:[-Math.sin(yaw)*Math.sin(elevation),Math.cos(elevation),-Math.cos(yaw)*Math.sin(elevation)],
      eye:[Math.sin(yaw)*Math.cos(elevation),Math.sin(elevation),Math.cos(yaw)*Math.cos(elevation)]
    };
  }
  function createRigView(canvas) {
    const faces=makeModel(), light=unit([-0.6,.92,.52]);
    const initial={yaw:.55,elevation:.57};
    let {yaw,elevation}=initial, frameId=0, activePointer=null, previous=null;
    let state={basePitch:0,baseRoll:0,jointPitch:0,jointRoll:0};
    const gl=canvas.getContext("webgl",{alpha:true,antialias:true,depth:true,premultipliedAlpha:false});
    let drawGL=null, ctx=null;
    if(gl) {
      const program=gl.createProgram();
      const shaders=[
        [gl.VERTEX_SHADER,`attribute vec3 p,n;attribute vec4 c;varying lowp vec4 v;
          uniform mat3 spin;uniform vec3 origin,eye,cameraRight,cameraUp;
          uniform vec2 scale;uniform bool ground;
          void main(){
            vec3 world=spin*p+origin;
            vec3 delta=world-vec3(0.,37.,0.);
            gl_Position=vec4(dot(delta,cameraRight)*scale.x,dot(delta,cameraUp)*scale.y+.01,-dot(delta,eye)/320.,1.);
            if(ground){v=c;return;}
            vec3 norm=spin*n;if(dot(norm,eye)<0.)norm=-norm;
            vec3 light=normalize(vec3(-.6,.92,.52));
            float diffuse=.79+.23*max(0.,dot(norm,light))+.06*max(0.,norm.y);
            float shine=.035*pow(max(0.,dot(norm,normalize(light+eye))),12.);
            v=vec4(min(vec3(1.),c.rgb*diffuse+shine),1.);
          }`],
        [gl.FRAGMENT_SHADER,"precision mediump float;varying lowp vec4 v;void main(){gl_FragColor=v;}"]
      ];
      for(const [kind,source] of shaders) {
        const sh=gl.createShader(kind);gl.shaderSource(sh,source);gl.compileShader(sh);
        if(!gl.getShaderParameter(sh,gl.COMPILE_STATUS))throw new Error(gl.getShaderInfoLog(sh));
        gl.attachShader(program,sh);
      }
      gl.linkProgram(program);
      if(!gl.getProgramParameter(program,gl.LINK_STATUS))throw new Error(gl.getProgramInfoLog(program));
      gl.useProgram(program);
      const data=[], ranges={};
      function vertex(p,n,c,opacity=1){data.push(...p,...n,...c,opacity);}
      const rings=[[0,.18],[.54,.17],[.80,.11],[1,.025],[1.12,0]];
      function shadowVertex([r,a],i) {
        vertex([4+94*r*Math.cos(i/52*2*Math.PI),-2,4+67*r*Math.sin(i/52*2*Math.PI)],[0,1,0],[.11,.15,.15],a);
      }
      for(let b=1;b<rings.length;b++)for(let i=0;i<52;i++) {
        shadowVertex(rings[b-1],i);shadowVertex(rings[b],i);shadowVertex(rings[b],i+1);
        shadowVertex(rings[b-1],i);shadowVertex(rings[b],i+1);shadowVertex(rings[b-1],i+1);
      }
      ranges.floor=[0,data.length/10];
      for(const name of ["base","roll","pitch"]) {
        const start=data.length/10;
        for(const f of faces.filter(f=>f.layer===name))for(let i=1;i<f.points.length-1;i++){
          vertex(f.points[0],f.n,f.c);vertex(f.points[i],f.n,f.c);vertex(f.points[i+1],f.n,f.c);
        }
        ranges[name]=[start,data.length/10-start];
      }
      const buf=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,buf);
      gl.bufferData(gl.ARRAY_BUFFER,new Float32Array(data),gl.STATIC_DRAW);
      for(const [attr,size,offset] of [["p",3,0],["n",3,12],["c",4,24]]) {
        const idx=gl.getAttribLocation(program,attr);gl.enableVertexAttribArray(idx);
        gl.vertexAttribPointer(idx,size,gl.FLOAT,false,40,offset);
      }
      const loc=Object.fromEntries(["spin","origin","eye","cameraRight","cameraUp","scale","ground"].map(key=>[key,gl.getUniformLocation(program,key)]));
      drawGL=(cam,w,h,zoom,transforms)=>{
        gl.viewport(0,0,canvas.width,canvas.height);gl.clearColor(0,0,0,0);
        gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
        gl.uniform3fv(loc.eye,cam.eye);gl.uniform3fv(loc.cameraRight,cam.right);gl.uniform3fv(loc.cameraUp,cam.up);
        gl.uniform2f(loc.scale,2*zoom/w,2*zoom/h);
        gl.uniformMatrix3fv(loc.spin,false,[1,0,0,0,1,0,0,0,1]);gl.uniform3f(loc.origin,0,0,0);
        gl.uniform1i(loc.ground,1);gl.disable(gl.DEPTH_TEST);gl.disable(gl.BLEND);
        gl.drawArrays(gl.TRIANGLES,...ranges.floor);
        gl.uniform1i(loc.ground,0);gl.enable(gl.DEPTH_TEST);gl.depthFunc(gl.LEQUAL);
        for(const name of ["base","roll","pitch"]) {
          gl.uniformMatrix3fv(loc.spin,false,transforms[name].basis);gl.uniform3fv(loc.origin,transforms[name].off);
          gl.drawArrays(gl.TRIANGLES,...ranges[name]);
        }
      };
    } else ctx=canvas.getContext("2d");

    function draw() {
      frameId=0;
      const w=canvas.clientWidth,h=canvas.clientHeight;if(!w||!h)return;
      const dpr=Math.min(window.devicePixelRatio||1,2);
      if(canvas.width!==Math.round(w*dpr)||canvas.height!==Math.round(h*dpr)) {
        canvas.width=Math.round(w*dpr);canvas.height=Math.round(h*dpr);
      }
      const cam=makeCamera(yaw,elevation), zoom=Math.min(w/217,h/163);
      const midpoint=[0,37,0], offsetY=.005*h;
      function project(pt) {
        const delta=sub(pt,midpoint);
        return [zoom*dot(delta,cam.right)*2/w,(zoom*dot(delta,cam.up)+offsetY)*2/h,-dot(delta,cam.eye)/320];
      }
      const bp=rad(state.basePitch), br=rad(state.baseRoll), jp=rad(state.jointPitch), jr=rad(state.jointRoll);
      const transforms={};
      for(const layer of ["base","roll","pitch"]) {
        const rotate=v=>pitch(roll(layer==="base"?v:roll(layer==="pitch"?pitch(v,jp):v,jr),br),bp);
        const off=layer==="base"?[0,0,0]:pitch(roll(pivot,br),bp);
        const u=rotate([1,0,0]),v=rotate([0,1,0]),q=rotate([0,0,1]);
        const orient=([x,y,z])=>[x*u[0]+y*v[0]+z*q[0],x*u[1]+y*v[1]+z*q[1],x*u[2]+y*v[2]+z*q[2]];
        transforms[layer]={orient,position:p=>add(orient(p),off),off,basis:[...u,...v,...q]};
      }
      if(drawGL){drawGL(cam,w,h,zoom,transforms);return;}
      if(!ctx)return;
      const faces2d=[];
      for(const f of faces) {
        const tr=transforms[f.layer], normal=tr.orient(f.n);
        // Outlines are two-sided. Lighting follows their visible surface.
        const facing=dot(normal,cam.eye),n=facing<0?mul(normal,-1):normal;
        const diffuse=.79+.23*Math.max(0,dot(n,light))+.06*Math.max(0,n[1]);
        const shine=.035*Math.pow(Math.max(0,dot(n,unit(add(light,cam.eye)))),12);
        const tint=f.c.map(ch=>Math.min(1,ch*diffuse+shine));
        const points=f.points.map(p=>project(tr.position(p)));
        faces2d.push({points,tint,depth:points.reduce((s,p)=>s+p[2],0)/points.length});
      }
      {
        ctx.setTransform(dpr,0,0,dpr,0,0);ctx.clearRect(0,0,w,h);
        const px=p=>[(p[0]+1)*w*.5,(1-p[1])*h*.5];
        const center=px(project([4,-2,4]));ctx.save();ctx.translate(...center);ctx.scale(85*zoom,43*zoom);
        const gradient=ctx.createRadialGradient(0,0,.12,0,0,1);gradient.addColorStop(0,"rgba(30,40,39,.20)");gradient.addColorStop(1,"rgba(30,40,39,0)");
        ctx.fillStyle=gradient;ctx.fillRect(-1,-1,2,2);ctx.restore();
        for(const face of faces2d.sort((a,b)=>b.depth-a.depth)) {
          ctx.beginPath();face.points.forEach((p,i)=>i?ctx.lineTo(...px(p)):ctx.moveTo(...px(p)));ctx.closePath();
          ctx.fillStyle="rgb("+face.tint.map(v=>Math.round(v*255)).join(",")+")";ctx.fill();
        }
      }
    }
    const schedule=()=>{if(!frameId)frameId=window.requestAnimationFrame(draw);};
    const resetView=()=>{({yaw,elevation}=initial);schedule();};
    canvas.style.touchAction="none";canvas.style.cursor="grab";
    canvas.addEventListener("pointerdown",event=>{
      if(activePointer!==null||event.button!==0)return;
      activePointer=event.pointerId;previous=[event.clientX,event.clientY];canvas.setPointerCapture(event.pointerId);canvas.style.cursor="grabbing";
    });
    canvas.addEventListener("pointermove",event=>{
      if(activePointer!==event.pointerId)return;
      yaw-=(event.clientX-previous[0])*.009;elevation=Math.min(1.3,Math.max(.16,elevation+(event.clientY-previous[1])*.007));
      previous=[event.clientX,event.clientY];schedule();
    });
    const finish=event=>{if(event.pointerId===activePointer){activePointer=null;previous=null;canvas.style.cursor="grab";}};
    canvas.addEventListener("pointerup",finish);canvas.addEventListener("pointercancel",finish);canvas.addEventListener("lostpointercapture",finish);
    canvas.addEventListener("dblclick",resetView);
    if("ResizeObserver" in window)new ResizeObserver(schedule).observe(canvas);
    else window.addEventListener("resize",schedule);
    schedule();
    return {resetView,setState(next) {
      let changed=false;for(const key of Object.keys(state))if(Number.isFinite(next[key])&&next[key]!==state[key]){state[key]=next[key];changed=true;}
      if(changed)schedule();
    }};
  }
  window.createRigView=createRigView;
})();
