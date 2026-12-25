# -*- coding: utf-8 -*-
# 12/26 토 순위 변동 카드(#5) · 12/27 EP.38 헬스 (순위 12.25 집계, 비교 기준 12/18 시점 = 변동 없음)
import os, sys, json, subprocess
G = os.path.abspath(os.path.join(os.path.dirname(__file__), '..')); sys.path.insert(0, G + '/ns'); os.chdir(G)
import lib_ns as L
def rep(s, a, b):
    assert a in s, a
    return s.replace(a, b)
# ---------- EP.38 헬스: bb.html(포징 대회)을 NIGHT SCORE로 ----------
h = open('bodybuilding/bb.html', encoding='utf-8').read()
h = rep(h, "const a=cl(lt/.3,0,1); ctx.globalAlpha=a; T('운동복,'", "const a=cl(lt/.5,0,1); ctx.globalAlpha=a; T('운동복,'")
h = rep(h, "T('BASECAMP RANK · EP.'+D.ep,70,285,`700 34px ${EN}`,PT,'left',5);", "T('GYM BASECAMP',70,200,`400 24px 'Geist Mono','DejaVu Sans Mono'`,'#8E9BB8','left',5); T('NO.'+D.ep+' — 헬스',W-70,200,`400 24px 'Geist Mono','DejaVu Sans Mono'`,'#8E9BB8','right',5);")
for a, b in [('#070D20', '#080B14'), ('#121D45', '#0E1322'), ('#0B1430', '#080B14'), ('#2A3B72', '#161C2E'), ('#0F1838', '#0E1322'), ('#14100e', '#0E1322'), ('#151313', '#0E1322'),
             ('#A9CCF5', '#8E9BB8'), ('#dfe9fb', '#C9CFDC'), ('#FF7A50', '#FF5B2E'), ('rgba(7,13,32', 'rgba(8,11,20'), ("'255,190,140'", "'241,237,228'"), ("'160,180,255'", "'142,155,184'"),
             ("T('브랜드 5명의 포징 대회',70,525,`900 68px ${KR}`,PT)", "T('브랜드 5명의 포징 대회',70,525,`900 68px ${KR}`,'#C9CFDC')"),
             ("T('BRUNK 81.8 보다 위',W/2,710,`700 56px ${KR}`,PT,'center')", "T('BRUNK 81.8 보다 위',W/2,710,`700 56px ${KR}`,'#C9CFDC','center')")]:
    h = h.replace(a, b)
h = h.replace('const D={"ep": 29, "date": "12.04"', 'const D={"ep": 38, "date": "12.25", "sport": "HEALTH"')
open('bodybuilding/bb_tmp.html', 'w', encoding='utf-8').write(h)
items = [json.loads('{"r":%d,"en":"%s","ko":"%s","s":%s,"ig":"%s"}' % x) for x in [(5,'PHYSICAL GARMENTS','피지컬가먼츠','80.6','@physicalgarments'),(4,'MIHAK','미학','81.1','@mihk_official'),(3,'MUSCOLO','머스콜로','81.8','@muscolo_company'),(2,'BRUNK','브렁크','81.8','@brunk.official'),(1,'DRIX','드릭스','82.6','')]]
subprocess.run([sys.executable, 'ns/skin.py', 'bodybuilding/bb_tmp.html', 'bodybuilding_ep38.html', '38', '12.25', 'HEALTH', json.dumps(items, ensure_ascii=False)], check=True)
os.remove('bodybuilding/bb_tmp.html')
o = open('ns/bodybuilding_ep38.html', encoding='utf-8').read()
o = rep(o, '"ep": 38, ', '"ep": 38, "fast": true, ')
o = rep(o, 'window.TOT=TOT;', 'window.TOT=TOT; window.NEXT_LEAD=1.4;')
open('ns/bodybuilding_ep38.html', 'w', encoding='utf-8').write(o)
R = '..'
L.reel_cover(f'{R}/covers/2026-12-27-health.jpg', 38, '헬스', 'HEALTH', 'Close behind', ['헬스 1위, 2위와 0.8점 차', '5위부터 공개 →'], 82.6, '12.25')
# ---------- 토 카드 ----------
C = f'{R}/cards/2026-12-26'; os.makedirs(C, exist_ok=True); NO = 'WEEKLY — MOVES'; FOOT = '광고 아님 · 100점 채점 · 12.25 집계'
L.weekly_cover(f'{C}/s1.jpg', ['이번 주 운동복', '순위 변동'], 'Still standing.', '12.19 – 12.26', 85.1, FOOT)
W = '수성 4주'
L.card_nine(f'{C}/s2.jpg', NO, 'The table.', '9개 종목 1위 · 모두 그대로', [('헬스', 'DRIX', 82.6, W), ('파워리프팅', 'A7', 82.4, W), ('크로스핏', 'REEBOK', 82.6, W), ('HYROX', 'REEBOK', 76.6, W), ('요가·레깅스', 'XEXYMIX', 85.1, W), ('러닝', 'ASICS', 82.9, W), ('격투기', 'VENUM', 75.6, W), ('컴프레션', 'VOLANTE', 83.1, W), ('종합 스포츠', 'ADIDAS', 85.1, W)], FOOT)
L.card_msg(f'{C}/s3.jpg', NO, ['격투기', '0.2점 차'], 'Next to watch.', 'VENUM 75.6 vs BLACK COMBAT 75.4', light=True, blocks=[('제품 구성', 'VENUM : BLACK COMBAT', '13.6 : 10.4', 0), ('국내 구매 편의', 'VENUM : BLACK COMBAT', '13 : 20', 0), ('에디터 평가', 'VENUM : BLACK COMBAT', '4 : 0', 0)])
L.card_msg(f'{C}/s4.jpg', NO, ['헬스', '0.8점 차'], 'Right behind.', 'DRIX 82.6 vs BRUNK 81.8 (MUSCOLO도 81.8)', light=True, blocks=[('종목 특화', 'DRIX : BRUNK', '24 : 23', 0), ('제품 구성', 'DRIX : BRUNK', '16.3 : 14.3', 0), ('정보 신뢰도', 'DRIX : BRUNK', '8 : 10', 0)])
L.card_last(f'{C}/s5.jpg', NO, '저장하고 다음 주와 비교하기', '다음 주도 토요일 12:30 · 전체 순위는 프로필 링크')
