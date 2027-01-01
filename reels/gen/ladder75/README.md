# 75번 챌린지 (낮 실내 체육관, 2027-01-01 제작) + 카드 '헬스장 첫날'
w2027 → duo10 엔진을 바꾼 세 번째 3D 릴스. 품질 기준은 ../w2027/README.md.
- 작업 경로 `/home/claude/lad`. `../duo10/k.c`를 복사해 두고 `python3 patch2.py`(env2.c 실내 벽·창·낮 하늘, shots2.c 동작·카메라·소품 적용) → `gcc ... k2.c -o k.lib` → `python3 prev.py .4 a.png 0.9 3.2 ...` → `python3 r.py r 0 522`(약 20분, 2코어) → `node ov.js all` → `python3 sfx.py` → `python3 enc.py` → ffmpeg로 sfx.wav 합치기.
- 카드: `patch_card.py`로 `card/kc.lib`(setcard 모드 1~5 장면) → `card/rc.py`로 장면 렌더 → `card/c.html#N` + `card/shot.js`로 1080x1350 6장.
- 다음 영상에서는 실내 체육관·창·같은 5동작 구성을 다시 쓰지 않는다(장소·시간대·조명을 바꾼다). 동작 함수(act)는 재사용 가능.
