// NIGHT SCORE 엔딩: GB 게이지 로고 + Find yours. + gymbasecamp.kr  (영상 마지막 장면)
const NS={INK:'#080B14',PANEL:'#0E1322',BONE:'#F1EDE4',SIG:'#FF5B2E',SUB:'#8E9BB8',MID:'#C9CFDC',
 BS:"'Big Shoulders','Noto Sans CJK KR',sans-serif", MONO:"'Geist Mono','DejaVu Sans Mono',monospace", ITAL:"'Instrument Serif','Crimson Text',serif", KR:"'Noto Sans CJK KR',sans-serif"};
function NS_LOGO(g,cx,cy,r,prog){ g.save(); g.fillStyle=NS.INK; g.beginPath(); g.arc(cx,cy,r,0,7); g.fill(); g.strokeStyle='rgba(241,237,228,.18)'; g.lineWidth=r*.05; g.beginPath(); g.arc(cx,cy,r*.83,0,7); g.stroke();
  const a0=-Math.PI/2, a1=a0+Math.PI*2*.83*prog; g.strokeStyle=NS.BONE; g.lineCap='round'; g.lineWidth=r*.05; g.beginPath(); g.arc(cx,cy,r*.83,a0,a1); g.stroke();
  g.fillStyle=NS.SIG; g.beginPath(); g.arc(cx+Math.cos(a1)*r*.83,cy+Math.sin(a1)*r*.83,r*.075,0,7); g.fill();
  g.fillStyle=NS.BONE; g.textAlign='center'; g.textBaseline='alphabetic'; g.font=`700 ${r*.78}px ${NS.BS}`; g.letterSpacing='0px'; g.fillText('GB',cx,cy+r*.27); g.font=`400 ${r*.1}px ${NS.MONO}`; g.letterSpacing=(r*.025)+'px'; g.fillStyle=NS.SUB; g.fillText('BASECAMP',cx,cy+r*.5); g.restore(); }
function NS_END(ctx,lt,sub){ const W=1080,H=1920; const cl=(v,a,b)=>Math.max(a,Math.min(b,v)); const a=cl(lt/.4,0,1);
  ctx.save(); ctx.setTransform(1,0,0,1,0,0); ctx.filter='none'; ctx.globalAlpha=1; ctx.fillStyle=NS.INK; ctx.fillRect(0,0,W,H);
  ctx.globalAlpha=a; ctx.textAlign='left'; ctx.font=`400 24px ${NS.MONO}`; ctx.letterSpacing='5px'; ctx.fillStyle=NS.SUB; ctx.fillText('GYM BASECAMP',70,200); ctx.textAlign='right'; ctx.fillText(sub,W-70,200);
  const p=cl((lt-.1)/1.1,0,1); NS_LOGO(ctx,W/2,640,230,1-Math.pow(1-p,3));
  ctx.globalAlpha=cl((lt-.5)/.4,0,1); ctx.textAlign='center'; ctx.letterSpacing='0px'; ctx.font=`italic 400 150px ${NS.ITAL}`; ctx.fillStyle=NS.BONE; ctx.fillText('Find yours.',W/2,1030);
  ctx.globalAlpha=cl((lt-.9)/.4,0,1); ctx.font=`400 34px ${NS.MONO}`; ctx.letterSpacing='3px'; ctx.fillStyle=NS.MID; ctx.fillText('gymbasecamp.kr',W/2,1140);
  ctx.font=`700 34px ${NS.KR}`; ctx.letterSpacing='-1px'; ctx.fillStyle=NS.BONE; ctx.fillText('광고가 아니라 점수로 고른 운동복 순위',W/2,1230);
  ctx.restore(); }
