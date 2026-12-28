# -*- coding: utf-8 -*-
# 12/29 EP.39 요가 · 12/30 수 저장형 카드 · 12/31 EP.40 HYROX (순위 12.28 집계, 9종목 TOP5 12.25와 동일)
import os, sys, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lib_ns as L
G = os.path.abspath(os.path.join(os.path.dirname(__file__), '..')); os.chdir(G)
def conv(src, dst, ep, old):
    h = open(f'ns/{src}', encoding='utf-8').read()
    assert f'"ep": {old}, "date": "12.07"' in h
    h = h.replace(f'"ep": {old}, "date": "12.07"', f'"ep": {ep}, "date": "12.28"')
    open(f'ns/{dst}', 'w', encoding='utf-8').write(h)
conv('yoga_ep30.html', 'yoga_ep39.html', 39, 30)
conv('hyrox_ep31.html', 'hyrox_ep40.html', 40, 31)
R = '..'
L.reel_cover(f'{R}/covers/2026-12-29-yoga.jpg', 39, '요가·필라테스', 'YOGA', 'Who is on top', ['요가 1위, 1.5점 차 뒤집힐까?', '5위부터 공개 →'], 85.1, '12.28')
L.reel_cover(f'{R}/covers/2026-12-31-hyrox.jpg', 40, 'HYROX', 'HYROX', 'Last race of the year', ['올해 마지막 HYROX 1위는?', '5위부터 공개 →'], 76.6, '12.28')
# ---------- 12/30 수 저장형 카드: 종목별 2위 ----------
C = f'{R}/cards/2026-12-30'; os.makedirs(C, exist_ok=True); NO = 'SAVE — RUNNERS-UP'; FOOT = '광고 아님 · 100점 채점 · 12.28 집계'
L.card_cover(f'{C}/s1.jpg', NO, ['새해 1위를', '노리는 2위'], 'Second place, ranked.', 83.6, FOOT, light=True)
L.card_msg(f'{C}/s2.jpg', NO, ['1위와 가장 가까운', '2위는 0.2점 차'], 'The headline.', '격투기 VENUM 75.6 · BLACK COMBAT 75.4', light=True)
L.card_nine(f'{C}/s3.jpg', NO, 'The runners-up.', '종목별 2위 · 오른쪽은 1위와의 점수 차',
    [('헬스', 'BRUNK', 81.8, '−0.8'), ('파워리프팅', 'SBD', 79.9, '−2.5'), ('크로스핏', 'PICSIL', 71.6, '−11.0'), ('HYROX', 'NIKE', 72.1, '−4.5'), ('요가·레깅스', 'SKULLPIG', 83.6, '−1.5'),
     ('러닝', 'HOKA', 80.6, '−2.3'), ('격투기', 'BLACK COMBAT', 75.4, '−0.2'), ('컴프레션', 'CW-X', 81.3, '−1.8'), ('종합 스포츠', 'UNDER ARMOUR', 83.4, '−1.7')], FOOT, score_col=L.INK)
L.card_msg(f'{C}/s4.jpg', NO, ['2위가 앞서는', '항목도 있어요'], 'Where they lead.', '1위보다 점수가 높은 세부 항목 (최대 배점은 항목마다 달라요)', light=True,
    blocks=[('격투기 · 국내 구매 편의', 'BLACK COMBAT : VENUM', '20 : 13', 0), ('헬스 · 정보 신뢰도', 'BRUNK : DRIX', '10 : 8', 0)])
L.card_last(f'{C}/s5.jpg', NO, '저장하고 새해에 비교하기', '내 종목 2위는 누구? 댓글로 알려 주세요')
