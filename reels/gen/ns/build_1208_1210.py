# -*- coding: utf-8 -*-
# 12/8 EP.30 요가 · 12/9 저장형 카드 · 12/10 EP.31 HYROX 표지·카드 (순위 12.07 집계)
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lib_ns as L
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
L.reel_cover(f'{R}/covers/2026-12-08-yoga.jpg', 30, '요가·필라테스', 'YOGA', 'Who is on top', ['요가 1위, 어느 브랜드?', '5위부터 공개 →'], 85.1, '12.07')
L.reel_cover(f'{R}/covers/2026-12-10-hyrox.jpg', 31, 'HYROX', 'HYROX', 'Who crosses first', ['HYROX 1위, 어느 브랜드?', '5위부터 공개 →'], 76.6, '12.07')
C = f'{R}/cards/2026-12-09'; NO = 'SAVE — 9 SPORTS'; FOOT = '광고 아님 · 100점 채점 · 12.07 집계'
L.card_cover(f'{C}/s1.jpg', NO, ['내 종목 1위,', '한 장에 저장'], 'Nine sports. Nine on top.', 85.1, FOOT, light=True)
L.card_msg(f'{C}/s2.jpg', NO, ['1위 점수 최고는', '85.1점'], 'The headline.', '요가 XEXYMIX와 종합 스포츠 ADIDAS가 동점', light=True)
L.card_table(f'{C}/s3.jpg', NO, 'The table.', '종목별 1위 (1/2)', [('헬스', 'DRIX', 82.6, '헬스·보디빌딩'), ('파워', 'A7', 82.4, '스트렝스·파워리프팅'), ('크로스핏', 'REEBOK', 82.6, ''), ('HYROX', 'REEBOK', 76.6, ''), ('요가', 'XEXYMIX', 85.1, '요가·필라테스·레깅스')], light=True)
L.card_table(f'{C}/s4.jpg', NO, 'The table.', '종목별 1위 (2/2)', [('러닝', 'ASICS', 82.9, ''), ('격투기', 'VENUM', 75.6, ''), ('컴프레션', 'VOLANTE', 83.1, '컴프레션·기능성'), ('종합', 'ADIDAS', 85.1, '종합 스포츠')], light=True, foot='점수는 브랜드의 종목 기준 · 매주 다시 채점')
L.card_msg(f'{C}/s5.jpg', NO, ['1위가 아슬아슬한', '3곳'], 'Too close to call.', None, light=True, blocks=[('격투기', 'VENUM 75.6 · BLACK COMBAT 75.4', '0.2', 1), ('헬스', 'DRIX 82.6 · BRUNK 81.8', '0.8', 0), ('요가', 'XEXYMIX 85.1 · SKULLPIG 83.6', '1.5', 0)])
L.card_msg(f'{C}/s6.jpg', NO, ['1위가 앞서가는', '3곳'], 'Out in front.', None, light=True, blocks=[('크로스핏', 'REEBOK 82.6 · PICSIL 71.6', '11.0', 1), ('HYROX', 'REEBOK 76.6 · NIKE 72.1', '4.5', 0), ('파워', 'A7 82.4 · SBD 79.9', '2.5', 0)])
L.card_last(f'{C}/s7.jpg', NO, '저장해 두고 비교하기', '내 종목은? 댓글로 알려 주세요')
