# -*- coding: utf-8 -*-
# 12/22 EP.36 러닝 · 12/24 EP.37 격투기 (순위 12.21 집계). 러닝은 fight/fight2.html 구조(라인업·멈칫·루프)에서 동작·무대만 바꿔 만든다.
import os, sys, json, subprocess, re
G = os.path.abspath(os.path.join(os.path.dirname(__file__), '..')); sys.path.insert(0, G + '/ns'); os.chdir(G)
def rep(s, a, b):
    assert a in s, a
    return s.replace(a, b)
def sub(s, a, b, new):  # a(포함)~b(제외) 구간 교체
    i = s.index(a); j = s.index(b, i); return s[:i] + new + s[j:]
def item(r, en, ko, s, ig): return dict(r=r, en=en, ko=ko, s=s, ig=ig)
# ---------- 러닝 원본 ----------
h = open('fight/fight2.html', encoding='utf-8').read()
h = sub(h, '// 격투기 파이트 나이트 v2', 'const D=', '// 러닝 트랙 레이스 v2 (2026-12-21, fight2.html 구조). 5위 조깅 / 4위 크라우치 스타트 / 3위 하이 니 드릴 / 2위 스프린트 / 1위 결승선 통과.\n')
h = rep(h, "g.fillText('FIGHT NIGHT',W/2,722)", "g.fillText('TRACK NIGHT',W/2,722)")
h = sub(h, '  // 뒤 코너 기둥', "  g.fillStyle='#070505'; g.fillRect(0,FL+260", "  g.strokeStyle='rgba(244,239,232,.28)'; g.lineWidth=3; for(let k=0;k<5;k++){ const y=FL-30+k*k*12+k*14; g.beginPath(); g.moveTo(0,y); g.lineTo(W,y); g.stroke(); }\n")
h = sub(h, 'const ST={', 'const mix=', """const ST={5:{h:452,bulk:.9,hair:'pony',mv:'jg'},4:{h:466,bulk:.97,hair:'short',mv:'st'},3:{h:480,bulk:1.03,hair:'band',mv:'hn'},2:{h:496,bulk:1.1,hair:'cap',mv:'sp'},1:{h:514,bulk:1.18,hair:'buzz',mv:'fn'}};
const MV={jg:['EASY JOG','조깅'],st:['CROUCH START','크라우치 스타트'],hn:['HIGH KNEES','하이 니 드릴'],sp:['SPRINT','스프린트'],fn:['FINISH LINE','결승선 통과']};
""")
h = rep(h, "const P={", """const P={
 j1:{h:[6,-166],n:[2,-150],p:[-2,-92],le:[-14,-122],lh:[2,-110],re:[14,-122],rh:[30,-132],lk:[22,-56],lf:[20,-12],rk:[-10,-46],rf:[-30,-14]},
 j2:{h:[6,-163],n:[2,-147],p:[-2,-90],le:[14,-119],lh:[30,-129],re:[-14,-119],rh:[2,-107],lk:[-10,-46],lf:[-30,-14],rk:[22,-56],rf:[20,-12]},
 s0:{h:[46,-98],n:[32,-90],p:[-20,-70],le:[34,-48],lh:[36,-4],re:[26,-50],rh:[24,-4],lk:[16,-38],lf:[-10,-4],rk:[-30,-16],rf:[-60,-2]},
 s1:{h:[48,-108],n:[34,-100],p:[-18,-92],le:[36,-54],lh:[38,-6],re:[28,-56],rh:[26,-6],lk:[14,-48],lf:[-10,-4],rk:[-36,-42],rf:[-62,-2]},
 s2:{h:[52,-142],n:[38,-130],p:[0,-88],le:[64,-118],lh:[76,-146],re:[8,-120],rh:[-16,-104],lk:[34,-62],lf:[18,-24],rk:[-24,-46],rf:[-50,-2]},
 h1:{h:[2,-170],n:[0,-153],p:[0,-94],le:[-16,-126],lh:[0,-112],re:[20,-130],rh:[30,-154],lk:[36,-96],lf:[28,-52],rk:[-4,-48],rf:[-6,-2]},
 h2:{h:[2,-170],n:[0,-153],p:[0,-94],le:[20,-130],lh:[30,-154],re:[-16,-126],rh:[0,-112],lk:[-4,-48],lf:[-6,-2],rk:[36,-96],rf:[28,-52]},
 r1:{h:[24,-162],n:[16,-146],p:[-2,-92],le:[-24,-128],lh:[-16,-100],re:[36,-128],rh:[50,-158],lk:[42,-82],lf:[36,-34],rk:[-28,-58],rf:[-68,-46]},
 r2:{h:[24,-162],n:[16,-146],p:[-2,-92],le:[36,-128],lh:[50,-158],re:[-24,-128],rh:[-16,-100],lk:[-28,-58],lf:[-68,-46],rk:[42,-82],rf:[36,-34]},
 tape:{h:[12,-166],n:[14,-148],p:[-4,-92],le:[-10,-172],lh:[-34,-204],re:[30,-172],rh:[52,-204],lk:[24,-52],lf:[34,-6],rk:[-24,-50],rf:[-50,-22]},
""")
h = sub(h, " guard:{h:[6,-166]", " jab:{h:", " guard:{h:[4,-168],n:[0,-151],p:[0,-92],le:[-10,-122],lh:[4,-108],re:[12,-122],rh:[24,-130],lk:[10,-50],lf:[8,-2],rk:[-8,-48],rf:[-12,-2]},\n")
h = sub(h, 'const SEQ={', '// ---------- 텍스트', """const SEQ={jg:[['j1',.3],['j2',.3]],st:[['s0',.3],['s1',.22],['s2',.14],['r1',.14],['r2',.14]],hn:[['h1',.22],['h2',.22]],sp:[['r1',.17],['r2',.17]],fn:[['r1',.17],['r2',.17]]};
const PK={jg:0,st:.2,hn:0,sp:0,fn:0};
const BAGX={};
function move(mv,t){ return {J:seq(SEQ[mv],t)}; }
function speed(x,t,n){ ctx.save(); ctx.strokeStyle='rgba(241,237,228,.22)'; ctx.lineWidth=3; for(let i=0;i<n;i++){ const y=FL-60-((i*83)%380), dx=((t*900+i*211)%700); ctx.beginPath(); ctx.moveTo(x-90-dx,y); ctx.lineTo(x-90-dx-90,y); ctx.stroke(); } ctx.restore(); }
function perform(it,t,x,rim,lit,hide){ const st=ST[it.r]; let J=move(st.mv,t).J, dx=0;
  if(st.mv==='fn'){ const k=cl((t-.1)/.35,0,1); J=mix(J,P.tape,eo(k)); }
  if(st.mv==='sp') speed(x,t,9); if(st.mv==='fn') speed(x,t,5); if(st.mv==='jg') speed(x,t*.4,3);
  athlete(ctx,x,FL,it,J,rim,1,lit,hide);
  if(st.mv==='fn'){ const k=cl((t-.4)/.4,0,1), y=FL-st.h*.72; ctx.save(); ctx.strokeStyle='#F1EDE4'; ctx.lineWidth=8; ctx.beginPath(); if(k<=0){ ctx.moveTo(90,y); ctx.lineTo(W-90,y); } else { ctx.moveTo(90,y); ctx.quadraticCurveTo(x-120,y+40*k,x-60-60*k,y+260*k); ctx.moveTo(W-90,y); ctx.quadraticCurveTo(x+160,y+40*k,x+90+60*k,y+260*k); } ctx.stroke(); ctx.restore(); } }
""")
h = rep(h, '(11.5+ex/2)*u,0,7); g.fill(); g.beginPath(); g.arc(X(J.rh),Y(J.rh),(11.5+ex/2)*u', '(6+ex/2)*u,0,7); g.fill(); g.beginPath(); g.arc(X(J.rh),Y(J.rh),(6+ex/2)*u')
h = rep(h, "[['격투기 운동복',0],['파이트 나이트',1]]", "[['러닝 운동복',0],['트랙 레이스',1]]")
h = rep(h, "'FIGHT SCORE · 점'", "'RUN SCORE · 점'")
os.makedirs('run', exist_ok=True); open('run/run2.html', 'w', encoding='utf-8').write(h)

DATA = {
 36: ('run/run2.html', 'ns/running_ep36.html', 'RUNNING', [
   item(5,'UVU','유브이유',77.6,'@uvu'), item(4,'CIELE ATHLETICS','씨엘 애슬레틱스',78.6,'@cieleathletics'),
   item(3,'ADIDAS','아디다스',79.1,'@adidaskr'), item(2,'HOKA','호카',80.6,'@hoka_kr'), item(1,'ASICS','아식스',82.9,'@asicskr')]),
 37: ('fight/fight2.html', 'ns/fight_ep37.html', 'FIGHT', [
   item(5,'HAYABUSA','하야부사',65.9,'@hayabusafight'), item(4,'YOKKAO','요카오',73.1,'@yokkao'),
   item(3,'FAIRTEX','페어텍스',73.1,'@fairtex'), item(2,'BLACK COMBAT','블랙컴뱃',75.4,'@blackcombat_official'), item(1,'VENUM','베넘',75.6,'@venum')])}
GRAY = "'#8E9BB8'"
for ep, (src, out, label, items) in DATA.items():
    subprocess.run([sys.executable, 'ns/skin.py', src, os.path.basename(out), str(ep), '12.21', label, json.dumps(items, ensure_ascii=False)], check=True)
    h = open(out, encoding='utf-8').read()
    h = rep(h, '"ep": %d, ' % ep, '"ep": %d, "fast": true, ' % ep)
    lines = h.split('\n')
    i = next(i for i, l in enumerate(lines) if l.startswith("  else if(ph==='end'){ const a=cl("))
    j = next(j for j in range(i + 1, len(lines)) if lines[j].startswith("  else { const it=IT[ph]"))
    lines[i:j] = ["  else if(ph==='end'){ NS_END(ctx,lt,'NO.'+D.ep+' — '+D.sport); }"]
    h = '\n'.join(lines)
    # 주황은 1위·점수에만
    h = h.replace("hl?PT:IV", "IV")
    h = rep(h, "`600 30px ${EN}`,PT,'left',6)", "`600 30px ${EN}`,%s,'left',6)" % GRAY)
    h = rep(h, "`700 32px ${EN}`,PT,'left',5)", "`700 32px ${EN}`,ph===4?PT:%s,'left',5)" % GRAY)
    h = rep(h, "ctx.shadowColor=PT; ctx.shadowBlur=50;", "ctx.shadowColor=ph===4?PT:'#080B14'; ctx.shadowBlur=50;")
    h = rep(h, "`700 32px ${KR}`,PT,'center',3)", "`700 32px ${KR}`,ph===4?PT:%s,'center',3)" % GRAY)
    h = h.replace("ctx.fillStyle=on?'rgba(255,91,46,.30)'", "ctx.fillStyle=on?'rgba(241,237,228,.22)'").replace("ctx.strokeStyle=on?PT:", "ctx.strokeStyle=on?IV:")
    h = h.replace("g.strokeStyle=PT; g.lineWidth=2.6*u", "g.strokeStyle=IV; g.lineWidth=2.6*u").replace("255,91,46,.75)'; g.fillRect(-14*BULK*u", "241,237,228,.6)'; g.fillRect(-14*BULK*u")
    h = rep(h, "g.fillStyle=PT; g.fillText(name,0,0)", "g.fillStyle=window.__rev&&name===IT[4].en?PT:IV; g.fillText(name,0,0)")
    h = rep(h, "  const LV=ph==='intro'", "  window.__rev=ph==='end'||(ph===4&&lt>=REV);\n  const LV=ph==='intro'")
    h = h.replace("(it.r===1?PT:'#e9c9b8')", "(it.r===1?PT:'#C9CFDC')")
    h = h.replace("k?'255,130,80':'150,185,255'", "k?'241,237,228':'150,185,255'").replace("[Math.round(L(150,255,LV)),Math.round(L(185,130,LV)),Math.round(L(255,80,LV))]", "[Math.round(L(150,241,LV)),Math.round(L(185,237,LV)),Math.round(L(255,228,LV))]")
    h = h.replace("'rgba(255,140,90,.98)'", "'rgba(241,237,228,.98)'").replace("'rgba(150,40,35,.85)'", "'rgba(142,155,184,.6)'").replace("255,200,150,", "241,237,228,").replace("255,190,140", "241,237,228")
    h = rep(h, 'window.TOT=TOT;', 'window.TOT=TOT; window.NEXT_LEAD=1.4;')
    open(out, 'w', encoding='utf-8').write(h)
import lib_ns as L
L.reel_cover('../covers/2026-12-22-running.jpg', 36, '러닝', 'RUNNING', 'Run it back', ['러닝 운동복 1위, 어디?', '5위부터 공개 →'], 82.9, '12.21')
L.reel_cover('../covers/2026-12-24-fight.jpg', 37, '격투기', 'FIGHT', 'Point two apart', ['격투기복 1·2위, 0.2점 차', '5위부터 공개 →'], 75.6, '12.21')
