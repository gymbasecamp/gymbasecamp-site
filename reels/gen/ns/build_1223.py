# -*- coding: utf-8 -*-
# 12/23 수 저장형 카드 '새해에 시작하는 운동, 첫 운동복' (순위 12.21 집계)
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lib_ns as L
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
C = f'{R}/cards/2026-12-23'; os.makedirs(C, exist_ok=True); NO = 'NEW YEAR — STARTER'; FOOT = '광고 아님 · 100점 채점 · 12.21 집계'
L.card_cover(f'{C}/s1.jpg', NO, ['새해 운동,', '첫 옷은 뭐로?'], 'Start here.', 85.1, FOOT, light=True)
L.card_msg(f'{C}/s2.jpg', NO, ['내가 할 종목의', '순위부터'], 'Pick the sport first.', '종목이 다르면 1위도 달라요', blocks=[('헬스', '1위', 'DRIX', 0), ('러닝', '1위', 'ASICS', 0), ('요가·필라테스', '1위', 'XEXYMIX', 0)])
def table(n, ko, rows): L.card_table(f'{C}/s{n}.jpg', NO, 'The table.', ko, rows, foot=FOOT)
table(3, '헬스 시작 · 추천 3', [('1위', 'DRIX', 82.6, None), ('2위', 'BRUNK', 81.8, None), ('2위 동점', 'MUSCOLO', 81.8, None)])
table(4, '러닝 시작 · 추천 3', [('1위', 'ASICS', 82.9, None), ('2위', 'HOKA', 80.6, None), ('3위', 'ADIDAS', 79.1, None)])
table(5, '요가·필라테스 시작 · 추천 3', [('1위', 'XEXYMIX', 85.1, None), ('2위', 'SKULLPIG', 83.6, None), ('3위', 'ALO YOGA', 76.1, None)])
L.card_msg(f'{C}/s6.jpg', NO, ['사기 전에', '세 가지'], 'Before you buy.', blocks=[('일주일에 몇 번?', '횟수만큼 갈아입을 옷', '1', 0), ('교환·반품 조건', '공식몰에서 먼저 확인', '2', 0), ('풀세트는 천천히', '상·하의 한 벌부터', '3', 0)])
L.card_last(f'{C}/s7.jpg', NO, '저장해 두고 새해에 꺼내 보기', '다른 6개 종목 순위는 프로필 링크')
