import os
CSS = """
*{box-sizing:border-box}body{margin:0;width:1080px;height:1350px;overflow:hidden}
.s{width:1080px;height:1350px;position:relative;overflow:hidden;font-family:'Noto Sans CJK KR',sans-serif}
.ink{background:#080B14;color:#F1EDE4}.bone{background:#F1EDE4;color:#080B14}
.top{position:absolute;left:80px;right:80px;top:72px;display:flex;justify-content:space-between;font-family:'DejaVu Sans Mono',monospace;font-size:24px;letter-spacing:.16em}
.ink .top,.ink .lab{color:#8E9BB8}.bone .top,.bone .lab{color:#5A6275}
.num{font-family:'Anton',sans-serif}.it{font-family:'Lora',serif;font-style:italic;font-weight:400}
.mono{font-family:'DejaVu Sans Mono',monospace;letter-spacing:.12em}
.line{position:absolute;left:0;right:0;height:2px}
.ticks{position:absolute;left:0;right:0;height:25px}
.ink .line{background:rgba(241,237,228,.5)}.ink .ticks{background:repeating-linear-gradient(90deg,rgba(241,237,228,.4) 0 2px,transparent 2px 10%)}
.bone .line{background:rgba(8,11,20,.4)}.bone .ticks{background:repeating-linear-gradient(90deg,rgba(8,11,20,.3) 0 2px,transparent 2px 10%)}
.foot{position:absolute;left:80px;right:80px;bottom:80px;display:flex;justify-content:space-between;align-items:flex-end}
.page{font-family:'DejaVu Sans Mono',monospace;font-size:22px;letter-spacing:.12em}
"""
def score(y): return f'<div class="line" style="top:{y}px"></div><div class="ticks" style="top:{y-12}px"></div>'
def page(n,cls,tag,body):
    return f'<!doctype html><html><head><meta charset="utf-8"><style>{CSS}</style></head><body><div class="s {cls}"><div class="top"><span>GYM BASECAMP</span><span>{tag}</span></div>{body}</div></body></html>'
arrow='<svg width="40" height="40" viewBox="0 0 24 24" fill="none" stroke="#FF5B2E" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 12h14M13 6l6 6-6 6"/></svg>'
S=[]
# 1 cover
S.append(page(1,'ink','NEW SEASON',f'''
<span class="num" style="position:absolute;right:-60px;top:20px;font-size:1150px;line-height:.85;color:transparent;-webkit-text-stroke:2px rgba(241,237,228,.14)">100</span>
<div style="position:absolute;left:80px;top:280px;max-width:920px">
<h1 style="margin:0;font-size:100px;font-weight:900;line-height:1.1;letter-spacing:-.04em">운동복,<br>광고 말고<br>점수로 고르세요.</h1>
<p class="it" style="margin:36px 0 0;font-size:72px;line-height:1;color:#C9CFDC">Scored, not sold.</p></div>
{score(918)}<div style="position:absolute;left:82.6%;top:900px;width:5px;height:38px;background:#FF5B2E"></div>
<div class="lab mono" style="position:absolute;left:80px;top:956px;font-size:22px">0 ─ 100 · 9개 종목 · 매주 재채점</div>
<div class="foot"><span class="page lab" style="color:#8E9BB8">광고 아님 · 100점 채점</span><span style="font-size:34px;font-weight:700;display:flex;gap:14px;align-items:center">넘겨서 기준 보기 {arrow}</span></div>'''))
# 2 scoring
items=[("종목 특화도",25,"그 종목 전용 라인·필수 아이템"),("제품 구성",20,"아이템·핏·남녀 구성"),("국내 구매 편의",20,"국내 공식몰부터 해외 직구까지"),("사용자 반응",20,"사이트 방문자의 조회·공식몰 클릭"),("정보 신뢰도",10,"공식몰·가격대·대표 상품 확인"),("에디터 평가",5,"운영자 평가")]
rows="".join(f'''<div style="display:flex;align-items:center;gap:28px;height:128px;border-bottom:1px solid rgba(8,11,20,.18)">
<span class="num" style="width:120px;font-size:84px;line-height:1">{p}</span>
<div style="flex:1;display:flex;flex-direction:column;gap:10px"><span style="font-size:38px;font-weight:800;letter-spacing:-.02em">{n}</span><span style="font-size:24px;color:#5A6275">{d}</span></div>
<div style="width:250px;height:10px;background:rgba(8,11,20,.12)"><div style="width:{p*4}%;height:10px;background:#080B14"></div></div></div>''' for n,p,d in items)
S.append(page(2,'bone','HOW WE SCORE',f'''
<div style="position:absolute;left:80px;right:80px;top:150px">
<h2 class="it" style="margin:0;font-size:120px;line-height:.95">100 points.</h2>
<p style="margin:14px 0 30px;font-size:40px;font-weight:800;letter-spacing:-.02em">100점, 이렇게 매겨요</p>
<div style="border-top:2px solid #080B14">{rows}</div></div>
<div class="foot"><span class="page lab">동점 없음 · 세부 항목 순으로 판정</span><span class="page lab">02 / 06</span></div>'''))
# 3 nine #1 (preview placeholders except 헬스)
sports=["헬스·보디빌딩","러닝","요가·필라테스","격투기","HYROX","크로스핏","파워리프팅","컴프레션","종합 스포츠"]
kings=[("DRIX","82.6"),("ASICS","82.9"),("XEXYMIX","85.1"),("VENUM","75.6"),("REEBOK","76.6"),("REEBOK","82.6"),("A7","82.4"),("VOLANTE","83.1"),("adidas","85.1")]
r3="".join(f'''<div style="display:flex;align-items:center;justify-content:space-between;height:94px;border-bottom:1px solid rgba(8,11,20,.18)">
<span style="font-size:32px;font-weight:700">{s}</span>
<span style="display:flex;gap:26px;align-items:baseline"><span class="num" style="font-size:52px">{k[0]}</span><span class="num" style="font-size:52px;color:#E8471A">{k[1]}</span></span>
</div>''' for s,k in zip(sports,kings))
S.append(page(3,'bone','THE KINGS',f'''
<div style="position:absolute;left:80px;right:80px;top:150px">
<h2 class="it" style="margin:0;font-size:120px;line-height:.95">The kings.</h2>
<p style="margin:14px 0 30px;font-size:40px;font-weight:800;letter-spacing:-.02em">지금 9개 종목 1위</p>
<div style="border-top:2px solid #080B14">{r3}</div></div>
<div class="foot"><span class="page lab">12.06 집계 · 매주 다시 채점</span><span class="page lab">03 / 06</span></div>'''))
# 4 buy in korea
lv=[("20","국내 공식몰","바로 주문, 국내 배송"),("17","국내 판매처","무신사 등 공식 판매처"),("13","해외 직배송","해외 공식몰에서 한국으로"),("7","해외 직구 · 확인 필요","배송 조건 직접 확인")]
r4="".join(f'''<div style="display:flex;align-items:center;gap:30px;height:150px;border-bottom:1px solid rgba(8,11,20,.18)">
<span class="num" style="width:110px;font-size:90px;line-height:1">{p}</span>
<div style="display:flex;flex-direction:column;gap:10px"><span style="font-size:40px;font-weight:800;letter-spacing:-.02em">{n}</span><span style="font-size:26px;color:#5A6275">{d}</span></div></div>''' for p,n,d in lv)
S.append(page(4,'bone','BUY IN KOREA',f'''
<div style="position:absolute;left:80px;right:80px;top:150px">
<h2 class="it" style="margin:0;font-size:120px;line-height:.95">Where to buy.</h2>
<p style="margin:14px 0 30px;font-size:40px;font-weight:800;letter-spacing:-.02em">한국에서 사기 쉬울수록 점수가 높아요</p>
<div style="border-top:2px solid #080B14">{r4}</div>
<p style="margin:34px 0 0;font-size:30px;line-height:1.5;font-weight:600">브랜드마다 국내 구매처 링크와<br>공식몰 바로가기 버튼이 있어요.</p></div>
<div class="foot"><span class="page lab">국내 구매 편의 · 20점</span><span class="page lab">04 / 06</span></div>'''))
# 5 schedule
sch=[("TUE · THU · SUN","21:00","정상 쟁탈전","종목별 5위부터 1위까지"),("WED","12:30","저장용 카드","비교표 · 추천 3 · 체크리스트"),("SAT","12:30","이번 주 순위 변동","9개 종목 1위 표와 가장 큰 변화")]
r5="".join(f'''<div style="display:flex;align-items:center;gap:36px;height:190px;border-bottom:1px solid rgba(241,237,228,.18)">
<div style="width:300px;display:flex;flex-direction:column;gap:8px"><span class="mono" style="font-size:22px;color:#8E9BB8">{d}</span><span class="num" style="font-size:88px;line-height:1">{t}</span></div>
<div style="display:flex;flex-direction:column;gap:10px"><span style="font-size:44px;font-weight:800;letter-spacing:-.02em">{n}</span><span style="font-size:28px;color:#C9CFDC">{x}</span></div></div>''' for d,t,n,x in sch)
S.append(page(5,'ink','EVERY WEEK',f'''
<div style="position:absolute;left:80px;right:80px;top:150px">
<h2 class="it" style="margin:0;font-size:120px;line-height:.95">Every week.</h2>
<p style="margin:14px 0 40px;font-size:40px;font-weight:800;letter-spacing:-.02em">매주 다시 채점하고, 이렇게 보여 드려요</p>
<div style="border-top:2px solid #F1EDE4">{r5}</div></div>
<div class="foot"><span class="page" style="color:#8E9BB8">SEASON 1 · 정상 쟁탈전</span><span class="page" style="color:#8E9BB8">05 / 06</span></div>'''))
# 6 end
S.append(page(6,'ink','END',f'''
<div style="position:absolute;left:0;right:0;top:200px;display:flex;flex-direction:column;align-items:center">
<svg width="400" height="400" viewBox="0 0 200 200"><circle cx="100" cy="100" r="84" fill="none" stroke="#F1EDE4" stroke-opacity=".18" stroke-width="1"/><path d="M100 16 A84 84 0 1 1 30.6 52.7" fill="none" stroke="#F1EDE4" stroke-width="1.4" stroke-opacity=".7"/><circle cx="30.6" cy="52.7" r="4.5" fill="#FF5B2E"/><text x="100" y="125" text-anchor="middle" font-family="Anton" font-size="68" fill="#F1EDE4">GB</text><text x="100" y="146" text-anchor="middle" font-family="DejaVu Sans Mono" font-size="7" fill="#8E9BB8" letter-spacing="3">BASECAMP</text></svg>
<h2 class="it" style="margin:50px 0 0;font-size:130px;line-height:.95">Find yours.</h2>
<p style="margin:30px 0 0;font-size:40px;line-height:1.45;font-weight:700;text-align:center;letter-spacing:-.02em">프로필 링크에서<br>내 종목 1위와 공식몰 바로가기</p></div>
<div style="position:absolute;left:80px;right:80px;bottom:80px;display:flex;flex-direction:column;gap:28px">
<div style="border:1px solid rgba(241,237,228,.3);border-radius:6px;padding:28px 32px;display:flex;justify-content:space-between;align-items:center"><span style="font-size:34px;font-weight:700">당신의 종목은?</span><span class="mono" style="font-size:22px;color:#FF5B2E">댓글로 하나</span></div>
<div style="display:flex;justify-content:space-between" class="page"><span style="color:#8E9BB8">gymbasecamp.kr</span><span style="color:#8E9BB8">06 / 06</span></div></div>'''))
for i,h in enumerate(S,1):
    open(f's{i}.html','w').write(h)
