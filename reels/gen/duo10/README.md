# 둘이서 10분 (새해 일출 옥상, 2026-12-29 제작)
w2027 엔진을 바꾼 두 번째 3D 릴스. 품질 기준은 ../w2027/README.md.
- `patch.py`가 w2027의 `r.c`에 env(하늘·도시·난간)·shade·flr(옥상 바닥)·shots(동작·카메라)·fx 조각을 넣어 `k.c`를 만든다(이 폴더로 `r.c`를 복사한 뒤 실행). 바로 쓰려면 `k.c`를 빌드하면 된다.
- 작업 경로 `/home/claude/duo`. 순서: `bash b.sh` → `python3 prev.py .4 a.png 1.1 2.9 ...` → `python3 r.py r 0 498` → `node ov.js all` → `python3 sfx.py` → `python3 enc.py` → ffmpeg로 sfx.wav 합치기. 전체 렌더 약 20분(2코어).
- 다음 영상에서 옥상 일출·하늘의 큰 초시계는 다시 쓰지 않는다. 자세 함수(plunge 런지, pjack 점핑잭, pback 등 대고 버티기, psitdown 앉아 쉬기, 하이파이브 손 위치 계산)는 재사용해도 된다.
