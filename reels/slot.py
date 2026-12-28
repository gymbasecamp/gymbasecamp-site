"""게시 시간 지킴이 (2026-12-28). GitHub 예약 실행이 5~6시간씩 밀려 21시 게시물이 새벽 2시에 처리되던 문제 해결.
하루 여러 번 깨어나서: 지금 올릴 시간이면 바로, 3시간 안에 시간이 오면 기다렸다가, 아니면 그냥 끝낸다.
카드 12:30~20:00 / 릴스 21:00~다음 날 02:00 (KST). 새벽에는 전날 릴스만 올린다(다음 날 것을 미리 올리지 않음).
출력: "날짜 종류 기다릴초" 또는 빈 줄."""
import datetime as D, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
def pick(now, exists, wait=3 * 3600):
    best = None
    for back in (1, 0):
        d = (now - D.timedelta(days=back)).replace(hour=0, minute=0, second=0, microsecond=0)
        for kind, a, b in (('card', 12.5, 20), ('reel', 21, 26)):
            s, e = d + D.timedelta(hours=a), d + D.timedelta(hours=b)
            day = d.strftime('%Y-%m-%d')
            if now >= e or not exists(day + ('-card' if kind == 'card' else '')): continue
            w = max(0, int((s - now).total_seconds()))
            if w <= wait and (best is None or w < best[2]): best = (day, kind, w)
    return best
if __name__ == '__main__':
    now = D.datetime.now(D.timezone.utc).replace(tzinfo=None) + D.timedelta(hours=9)
    r = pick(now, lambda n: os.path.exists(os.path.join(ROOT, 'reels/queue', n + '.json')))
    print(*r) if r else print('')
