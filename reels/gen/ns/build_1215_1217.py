# -*- coding: utf-8 -*-
# 12/15 EP.33 컴프레션 · 12/17 EP.34 종합 스포츠(새 포맷) — 순위 12.14 집계
import os, sys, json, subprocess
G = os.path.abspath(os.path.join(os.path.dirname(__file__), '..')); sys.path.insert(0, G + '/ns'); os.chdir(G)
def rep(s, a, b):
    assert a in s, a
    return s.replace(a, b)
def item(r, en, ko, s, ig): return dict(r=r, en=en, ko=ko, s=s, ig=ig)
# ---------- 종합 스포츠 원본: 컴프레션 생성기에서 종목·동작·장비만 바꾼다 ----------
h = open('compression/compression.html', encoding='utf-8').read()
a = h.index('// 컴프레션 랩 테스트'); b = h.index('const D=window.DATA')
h = h[:a] + "// 종합 스포츠 5종 경기 (2026-12-14 제작, compression.html 기반). 5위 줄넘기 / 4위 케틀벨 / 3위 러닝 / 2위 박스 점프 / 1위 바벨 스러스터.\n" + h[b:]
a = h.index('  // 컴프레션 패널 봉제선'); b = h.index('function shirt(')
h = h[:a] + '  }\n' + h[b:]
a = h.index('const ST={'); b = h.index('const mix=')
h = h[:a] + """const ST={5:{h:456,bulk:.9,hair:'pony',mv:'du'},4:{h:470,bulk:.98,hair:'short',mv:'kb'},3:{h:484,bulk:1.05,hair:'band',mv:'run'},2:{h:498,bulk:1.13,hair:'cap',mv:'box'},1:{h:516,bulk:1.22,hair:'buzz',mv:'thr'}};
const MV={du:['JUMP ROPE','줄넘기'],kb:['KETTLEBELL SWING','케틀벨 스윙'],run:['TREADMILL RUN','트레드밀 러닝'],box:['BOX JUMP','박스 점프'],thr:['BARBELL THRUSTER','바벨 스러스터']};
""" + h[b:]
h = rep(h, "  athlete(ctx,m.x,m.y,it,m.J,rim,scale,lit);\n\n}", """  if(st.mv==='du') rope(m.J,m.x,m.y,u,m.th,rim);
  athlete(ctx,m.x,m.y,it,m.J,rim,scale,lit);
  if(st.mv==='kb') kbell(m.x+(m.J.lh[0]+m.J.rh[0])/2*u, m.y+(m.J.lh[1]+m.J.rh[1])/2*u-6*u, u*1.25, rim);
  if(st.mv==='thr'){ const hx=m.x+(m.J.lh[0]+m.J.rh[0])/2*u, hy=m.y+(m.J.lh[1]+m.J.rh[1])/2*u; ctx.save(); ctx.strokeStyle='#cfc6bc'; ctx.lineWidth=5*u; ctx.beginPath(); ctx.moveTo(hx-82*u,hy); ctx.lineTo(hx+82*u,hy); ctx.stroke(); ctx.restore(); plate(hx-74*u,hy,22*u,rim); plate(hx+74*u,hy,22*u,rim); }
}""")
h = rep(h, "BASECAMP LAB", "BASECAMP GAMES")
h = rep(h, "[['컴프레션 운동복',0],['랩 테스트',1]]", "[['종합 스포츠',0],['5종 경기',1]]")
h = rep(h, "'컴프레션복 1위'", "'종합 스포츠 1위'")
h = rep(h, "'LAB SCORE · 점'", "'SCORE · 점'")
open('allsport/allsport.html', 'w', encoding='utf-8').write(h)

DATA = {
 33: ('compression/compression.html', 'ns/compression_ep33.html', 'COMPRESSION', [
   item(5,'C3FIT','씨쓰리핏',76.7,'@goldwin_global'), item(4,'COMPRESSPORT','컴프레스포트',80.1,'@compressport_kr'),
   item(3,'CEP','씨이피',81.1,'@cepsports'), item(2,'CW-X','씨더블유엑스',81.3,'@venus.korea'), item(1,'VOLANTE','볼란테',83.1,'@volante.kr')]),
 34: ('allsport/allsport.html', 'ns/allsport_ep34.html', 'ALL SPORTS', [
   item(5,'MIZUNO','미즈노',80.1,'@mizunokr'), item(4,'NIKE','나이키',83.1,'@nike'), item(3,'NEW BALANCE','뉴발란스',83.1,'@newbalance'),
   item(2,'UNDER ARMOUR','언더아머',83.4,'@underarmourkr'), item(1,'ADIDAS','아디다스',85.1,'@adidaskr')])}
for ep, (src, out, label, items) in DATA.items():
    # skin.py 는 ns/ 기준 파일명을 받는다
    subprocess.run([sys.executable, 'ns/skin.py', src, os.path.basename(out), str(ep), '12.14', label, json.dumps(items, ensure_ascii=False)], check=True)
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
    import re
    h, n = re.subn(r"(SCORE · 점',0,56,`[^`]*`,)([^,]+),", r"\1ph===4?PT:'#8E9BB8',", h); assert n == 1
    open(out, 'w', encoding='utf-8').write(h)
import lib_ns as L
L.reel_cover('../covers/2026-12-15-compression.jpg', 33, '컴프레션', 'COMPRESSION', 'Under pressure', ['컴프레션 1위, 어느 브랜드?', '5위부터 공개 →'], 83.1, '12.14')
L.reel_cover('../covers/2026-12-17-allsport.jpg', 34, '종합 스포츠', 'ALL SPORTS', 'All-rounder', ['아디다스? 나이키? 1위는', '5위부터 공개 →'], 85.1, '12.14')
