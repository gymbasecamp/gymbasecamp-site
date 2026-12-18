# -*- coding: utf-8 -*-
# 12/15 EP.33 컴프레션 · 12/17 EP.34 종합 스포츠(새 포맷) — 순위 12.14 집계
import os, sys, json, subprocess
G = os.path.abspath(os.path.join(os.path.dirname(__file__), '..')); sys.path.insert(0, G + '/ns'); os.chdir(G)
def rep(s, a, b):
    assert a in s, a
    return s.replace(a, b)
def item(r, en, ko, s, ig): return dict(r=r, en=en, ko=ko, s=s, ig=ig)
DATA = {
 35: ('powerlifting/pl3.html', 'ns/powerlifting_ep35.html', 'POWERLIFTING', [
   item(5,'ELITEFTS','엘리트FTS',62.9,'@elitefts'), item(4,'KATAMU CO','카타무',70.2,'@katamugear'),
   item(3,'GYMREAPERS','짐리퍼스',71.8,'@gymreapers'), item(2,'SBD','에스비디',79.9,'@sbd_korea'), item(1,'A7','에이세븐',82.4,'@a7korea')])}
for ep, (src, out, label, items) in DATA.items():
    # skin.py 는 ns/ 기준 파일명을 받는다
    subprocess.run([sys.executable, 'ns/skin.py', src, os.path.basename(out), str(ep), '12.18', label, json.dumps(items, ensure_ascii=False)], check=True)
    h = open(out, encoding='utf-8').read()
    h = rep(h, '"ep": %d, ' % ep, '"ep": %d, "fast": true, ' % ep)
    # 엔딩 장면 = NS_END
    lines = h.split('\n')
    i = next(i for i, l in enumerate(lines) if l.startswith("  else if(ph==='end'){ const a=cl("))
    j = next(j for j in range(i + 1, len(lines)) if lines[j].startswith("  else { const it=IT[ph]"))
    lines[i:j] = ["  else if(ph==='end'){ NS_END(ctx,lt,'NO.'+D.ep+' — '+D.sport); }"]
    h = '\n'.join(lines)
    # 주황은 1위·점수에만
    h = h.replace("hl?PT:IV", "IV").replace("`700 32px ${EN}`,PT,'left',5)", "`700 32px ${EN}`,ph===4?PT:'#8E9BB8','left',5)")
    h = h.replace("`600 30px ${EN}`,PT,'left',6)", "`600 30px ${EN}`,'#8E9BB8','left',6)")
    h = h.replace("ctx.fillStyle=on?'rgba(255,91,46,.30)'", "ctx.fillStyle=on?'rgba(241,237,228,.22)'").replace("ctx.strokeStyle=on?PT:", "ctx.strokeStyle=on?IV:")
    h = h.replace("ctx.shadowColor=PT; ctx.shadowBlur=50;", "ctx.shadowColor=ph===4?PT:'#080B14'; ctx.shadowBlur=50;").replace("ctx.fillStyle=PT; ctx.beginPath(); ctx.roundRect(gx,gy", "ctx.fillStyle=ph===4?PT:IV; ctx.beginPath(); ctx.roundRect(gx,gy")
    h = h.replace("g.strokeStyle=PT; g.lineWidth=2.6*u", "g.strokeStyle=IV; g.lineWidth=2.6*u").replace("g.strokeStyle='rgba(255,91,46,.62)'", "g.strokeStyle='rgba(241,237,228,.55)'")
    h = h.replace("g.fillStyle=PT; g.fillText(name,0,0)", "g.fillStyle=window.__rev&&name===IT[4].en?PT:IV; g.fillText(name,0,0)")
    # 1위 공개 전에는 주황·이름 숨김
    h = rep(h, "  const LV=ph==='intro'", "  window.__rev=ph==='end'||(ph===4&&lt>=REV); window.__pre=ph===4&&lt<REV;\n  const LV=ph==='intro'")
    h = rep(h, "shirt(g,x,y,h,J,it.en)", "shirt(g,x,y,h,J,window.__pre&&it.r===1?'?':it.en)")
    h = h.replace("g.strokeStyle=PT; g.lineWidth=2.6*u", "g.strokeStyle=IV; g.lineWidth=2.6*u")
    h = h.replace("ctx.fillStyle=PT; ctx.beginPath(); ctx.arc(bx-(n-1)*3*u", "ctx.fillStyle=IV; ctx.beginPath(); ctx.arc(bx-(n-1)*3*u")
    h = h.replace("(it.r===1?PT:'#e9c9b8')", "(it.r===1?PT:'#C9CFDC')")
    h = rep(h, "255,91,46,.75)'; g.fillRect(-14*BULK*u", "241,237,228,.6)'; g.fillRect(-14*BULK*u")
    h = rep(h, "k?'255,130,80':'150,185,255'", "k?'241,237,228':'150,185,255'")
    h = rep(h, "[Math.round(L(150,255,LV)),Math.round(L(185,130,LV)),Math.round(L(255,80,LV))]", "[Math.round(L(150,241,LV)),Math.round(L(185,237,LV)),Math.round(L(255,228,LV))]")
    h = rep(h, "GOOD LIFT · ${it.s.toFixed(1)}점`,0,52,`700 32px ${KR}`,PT,", "GOOD LIFT · ${it.s.toFixed(1)}점`,0,52,`700 32px ${KR}`,ph===4?PT:'#8E9BB8',")
    open(out, 'w', encoding='utf-8').write(h)
import lib_ns as L
L.reel_cover('../covers/2026-12-20-powerlifting.jpg', 35, '파워리프팅', 'POWERLIFTING', 'Heavy lifting', ['파워리프팅 1위, 어느 브랜드?', '5위부터 공개 →'], 82.4, '12.18')
