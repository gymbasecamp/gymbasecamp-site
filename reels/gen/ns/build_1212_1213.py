# -*- coding: utf-8 -*-
# 12/12 토 순위 변동 카드 · 12/13 EP.32 크로스핏 표지 (순위 12.11 집계)
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lib_ns as L
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
L.reel_cover(f'{R}/covers/2026-12-13-crossfit.jpg', 32, '크로스핏', 'CROSSFIT', 'Anyone close', ['크로스핏 1위, 어느 브랜드?', '5위부터 공개 →'], 82.6, '12.11')
C = f'{R}/cards/2026-12-12'; os.makedirs(C, exist_ok=True); NO = 'WEEKLY — MOVES'; FOOT = '광고 아님 · 100점 채점 · 12.11 집계'
L.weekly_cover(f'{C}/s1.jpg', ['이번 주 운동복', '순위 변동'], 'Nobody moved.', '12.05 – 12.12', 85.1, FOOT)
W = '수성 2주'
L.card_nine(f'{C}/s2.jpg', NO, 'The table.', '9개 종목 1위 · 모두 그대로', [('헬스', 'DRIX', 82.6, W), ('파워리프팅', 'A7', 82.4, W), ('크로스핏', 'REEBOK', 82.6, W), ('HYROX', 'REEBOK', 76.6, W), ('요가·레깅스', 'XEXYMIX', 85.1, W), ('러닝', 'ASICS', 82.9, W), ('격투기', 'VENUM', 75.6, W), ('컴프레션', 'VOLANTE', 83.1, W), ('종합 스포츠', 'ADIDAS', 85.1, W)], FOOT)
L.card_msg(f'{C}/s3.jpg', NO, ['격투기', '0.2점 차'], 'Next to watch.', 'VENUM 75.6 vs BLACK COMBAT 75.4', light=True, blocks=[('제품 구성', 'VENUM : BLACK COMBAT', '13.6 : 10.4', 0), ('국내 구매 편의', 'VENUM : BLACK COMBAT', '13 : 20', 0), ('에디터 평가', 'VENUM : BLACK COMBAT', '4 : 0', 0)])
L.card_msg(f'{C}/s4.jpg', NO, ['헬스', '0.8점 차'], 'Right behind.', 'DRIX 82.6 vs BRUNK 81.8 (MUSCOLO도 81.8)', light=True, blocks=[('종목 특화', 'DRIX : BRUNK', '24 : 23', 0), ('제품 구성', 'DRIX : BRUNK', '16.3 : 14.3', 0), ('정보 신뢰도', 'DRIX : BRUNK', '8 : 10', 0)])
L.card_last(f'{C}/s5.jpg', NO, '저장하고 다음 주와 비교하기', '다음 주도 토요일 12:30 · 전체 순위는 프로필 링크')
