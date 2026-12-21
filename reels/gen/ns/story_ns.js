// NIGHT SCORE 시리즈 오버레이 (story.js 대체). STORY json: {season,ep,hook,next,ask}
window.__story=function(S){
  const base=window.frame, TOT=window.TOT, c=document.getElementById('c'), x=c.getContext('2d'), W0=c.width;
  const INK='#080B14',BONE='#F1EDE4',SIG='#FF5B2E',SUB='#8E9BB8',MID='#C9CFDC';
  const BS="'Big Shoulders','Noto Sans CJK KR'",MONO="'Geist Mono','DejaVu Sans Mono'",KR="'Noto Sans CJK KR'";
  const cl=(v,a,b)=>Math.max(a,Math.min(b,v)), e=t=>1-Math.pow(1-cl(t,0,1),3);
  function wrap(t,f,maxW){ x.font=f; const out=[]; let line=''; for(const w of t.split(' ')){ const tr=line?line+' '+w:w; if(x.measureText(tr).width>maxW&&line){ out.push(line); line=w; } else line=tr; } if(line) out.push(line); return out; }
  window.frame=function(t){ base(t); if(t>TOT-(window.END_T||3.2)) return; // 엔딩 장면에는 오버레이 없음
    x.save(); x.setTransform(1,0,0,1,0,0); x.filter='none'; x.letterSpacing='0px';
    x.globalAlpha=.9; x.font=`400 20px ${MONO}`; x.letterSpacing='4px'; x.textAlign='left'; x.fillStyle=SUB; x.fillText(S.season.toUpperCase().replace('정상 쟁탈전','SUMMIT'),70,240); x.letterSpacing='0px'; x.globalAlpha=1;
    if(S.hook&&t<2.4){ const a=Math.min(e(t/.12),e((2.4-t)/.25)); x.globalAlpha=a; x.font=`800 58px ${KR}`; x.textAlign='center';
      const tw=x.measureText(S.hook).width, bw=tw+80, bh=96, bx=(W0-bw)/2, by=820; x.fillStyle=BONE; x.fillRect(bx,by,bw,bh); x.fillStyle=SIG; x.fillRect(bx,by,10,bh);
      x.fillStyle=INK; x.fillText(S.hook,W0/2+4,by+66); x.globalAlpha=1; }
    const s0=TOT-(window.END_T||3.2)-(window.NEXT_LEAD||2.2); if(S.next&&t>s0){ const a=e((t-s0)/.35); x.globalAlpha=a; const f=`800 40px ${KR}`; const L=wrap(S.next,f,W0-200); const h=96+L.length*56+(S.ask?60:0);
      const y=1240-h/2; x.fillStyle='rgba(14,19,34,.95)'; x.fillRect(60,y,W0-120,h); x.strokeStyle='rgba(241,237,228,.35)'; x.lineWidth=2; x.strokeRect(60,y,W0-120,h);
      x.textAlign='center'; x.font=`400 24px ${MONO}`; x.letterSpacing='8px'; x.fillStyle=SUB; x.fillText('NEXT — EP.'+(S.ep+1),W0/2,y+48); x.letterSpacing='0px';
      x.font=f; x.fillStyle=BONE; L.forEach((l,i)=>x.fillText(l,W0/2,y+104+i*56)); if(S.ask){ x.font=`700 30px ${KR}`; x.fillStyle=MID; x.fillText(S.ask,W0/2,y+104+L.length*56+14); } }
    x.restore(); };
};
