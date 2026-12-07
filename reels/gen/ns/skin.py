# -*- coding: utf-8 -*-
"""기존 대회형 생성기(canvas)를 NIGHT SCORE 색·글씨·엔딩으로 바꿔 gen/ns/<out>.html 로 쓴다.
사용: python3 skin.py <원본.html> <out.html> <ep> <MM.DD> <종목 영문표기> '<items json>' """
import sys, re, json, os
src, out, ep, date, sport, items = sys.argv[1:7]
h = open(src, encoding='utf-8').read()
# 데이터 교체
D = '{"ep": %s, "date": "%s", "sport": "%s", "items": %s}' % (ep, date, sport, items)
h = re.sub(r'const D=(window\.DATA\|\|)?\{.*?\]\};?', lambda m: 'const D=' + D + ';', h, count=1, flags=re.S)
# 색
M = {'#FF6A3D': '#FF5B2E', 'rgba(255,106,61': 'rgba(255,91,46', '#F4EFE8': '#F1EDE4', 'rgba(244,239,232': 'rgba(241,237,228',
     '#ddd3c9': '#C9CFDC', '#d9d1c8': '#C9CFDC', 'rgba(221,211,201': 'rgba(201,207,220', '#7dffa0': '#F1EDE4', 'rgba(255,190,140,1)': 'rgba(241,237,228,1)',
     'rgba(255,170,110,.20)': 'rgba(142,155,184,.16)', 'rgba(255,120,70,.05)': 'rgba(142,155,184,.04)', 'rgba(255,230,210': 'rgba(241,237,228', '#fff': '#F1EDE4', '#FFF': '#F1EDE4'}
for k in ['#050405', '#060404', '#030202', '#030304', '#040303', '#0a0807', '#0a0909', '#0b0a0a', '#0d0806', '#0d0b0b', '#0d0c0c', '#000']:
    M[k] = '#080B14'
for k in ['#120d0a', '#121010', '#16110e', '#151313', '#1e1714']: M[k] = '#0E1322'
M['#2a1c13'] = '#161C2E'; M['#3b2418'] = '#1B2338'
for a, b in M.items(): h = h.replace(a, b)
h = h.replace('rgba(0,0,0,', 'rgba(8,11,20,')
# 스포트라이트 림 색(차가운 뼈색)
h = h.replace('[Math.round(L(255,255,LV)),Math.round(L(200,140,LV)),Math.round(L(150,80,LV))]', '[Math.round(L(241,142,LV)),Math.round(L(237,155,LV)),Math.round(L(228,184,LV))]')
# 길이 압축(12~15초) + 라벨 색
h = h.replace('const BEAT=60/83.333;', 'const BEAT=60/150;').replace('END=3.2, TOT=', 'END=2.6, TOT=')
h = h.replace('const INTRO=3.4, SEG=3.4, LAST=4.6,', 'const INTRO=1.9, SEG=2.0, LAST=2.8,')
h = h.replace("`600 26px ${EN}`,PT,'left',6)", "`600 26px ${EN}`,'#8E9BB8','left',6)")
h = h.replace("g.textBaseline='middle'; g.fillStyle=PT; g.fillText(it.en,cx,cy)", "g.textBaseline='middle'; g.fillStyle='#F1EDE4'; g.fillText(it.en,cx,cy)")
h = h.replace("on?PT:'rgba(241,237,228,.25)'", "on?'#F1EDE4':'rgba(241,237,228,.25)'")
h = h.replace('window.TOT=TOT;', 'window.TOT=TOT; window.END_T=END;')
# 글씨
h = h.replace("const SERIF=\"'Noto Serif CJK KR',serif\", EN=\"'Inter Display','Noto Sans CJK KR',sans-serif\"", "const SERIF=\"'Noto Sans CJK KR',sans-serif\", EN=\"'Big Shoulders','Noto Sans CJK KR',sans-serif\"")
h = re.sub(r"const SERIF=.*?EN=\"[^\"]*\"", "const SERIF=\"'Noto Sans CJK KR',sans-serif\", EN=\"'Big Shoulders','Noto Sans CJK KR',sans-serif\"", h, count=1)
h = h.replace("'Inter Display'", "'Big Shoulders'").replace("'Noto Serif CJK KR'", "'Noto Sans CJK KR'")
h = h.replace('600 24px ${EN}', '600 24px ${EN}')
# 상단 라벨
lab = "T('GYM BASECAMP',70,200,`400 24px 'Geist Mono','DejaVu Sans Mono'`,'#8E9BB8','left',5); T('NO.'+D.ep+' — '+D.sport,W-70,200,`400 24px 'Geist Mono','DejaVu Sans Mono'`,'#8E9BB8','right',5);"
h = re.sub(r"T\('BASECAMP RANK · EP\.'\+D\.ep,70,200,[^;]*;", lambda m: lab, h, count=1)
# 엔딩 교체(해당 줄 통째로)
lines = h.split('\n')
for i, l in enumerate(lines):
    if re.match(r"\s*else if\(ph==='end'\)\{ const a=cl\(lt/\.5", l):
        lines[i] = "  else if(ph==='end'){ NS_END(ctx,lt,'NO.'+D.ep+' — '+D.sport); }"
h = '\n'.join(lines)
# 폰트·엔딩 삽입
css = "<style>@font-face{font-family:'Big Shoulders';src:url(../fonts/BigShoulders-Regular.ttf);font-weight:100 500}@font-face{font-family:'Big Shoulders';src:url(../fonts/BigShoulders-Bold.ttf);font-weight:600 900}@font-face{font-family:'Geist Mono';src:url(../fonts/GeistMono-Regular.ttf);font-weight:100 500}@font-face{font-family:'Geist Mono';src:url(../fonts/GeistMono-Bold.ttf);font-weight:600 900}@font-face{font-family:'Crimson Text';src:url(../fonts/CrimsonText-Italic.ttf);font-style:italic}</style>"
end = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'NS_END.js'), encoding='utf-8').read()
h = h.replace('<canvas id=c', css + '<canvas id=c', 1)
h = h.replace('<script>', '<script>\n' + end + '\n', 1)
open(os.path.join(os.path.dirname(os.path.abspath(__file__)), out), 'w', encoding='utf-8').write(h)
print('ok', out, len(h))
