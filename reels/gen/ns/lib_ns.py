# -*- coding: utf-8 -*-
"""NIGHT SCORE 공용: 토큰·글꼴·스코어 라인·릴스 표지·카드 템플릿 (가이드 v2, 2026-12-06)
Instrument Serif Italic 미보유 → Crimson Text Italic 대체 / Pretendard 미보유 → Noto Sans CJK KR"""
import os
from PIL import Image, ImageDraw, ImageFont
HERE = os.path.dirname(os.path.abspath(__file__)); FD = os.path.join(HERE, '..', 'fonts')
INK, PANEL, BONE, SIG, SIG_L = (8,11,20), (14,19,34), (241,237,228), (255,91,46), (232,71,26)
SUB_D, SUB_M, SUB_L = (142,155,184), (201,207,220), (90,98,117)
NOTO_B = '/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc'; NOTO_K = '/usr/share/fonts/opentype/noto/NotoSansCJK-Black.ttc'
def kr(sz, black=True): return ImageFont.truetype(NOTO_K if black else NOTO_B, sz, index=1)
def bs(sz): return ImageFont.truetype(os.path.join(FD, 'BigShoulders-Bold.ttf'), sz)
def mono(sz, bold=False): return ImageFont.truetype(os.path.join(FD, 'GeistMono-Bold.ttf' if bold else 'GeistMono-Regular.ttf'), sz)
def ital(sz): return ImageFont.truetype(os.path.join(FD, 'CrimsonText-Italic.ttf'), sz)
def _hang(ch): return ord(ch) >= 0x1100
def _f(ch, f): return ImageFont.truetype(NOTO_B, f.size, index=1) if _hang(ch) and 'Noto' not in str(getattr(f, 'path', '')) else f
def tw(d, t, f, sp=0): return sum(d.textlength(c, font=_f(c, f)) for c in t) + sp * max(0, len(t) - 1)
def text(d, xy, t, f, fill, anchor='l', sp=0):
    """anchor l/m/r (세로는 baseline 'ls'), sp=자간 px. 한글이 섞이면 글자별로 Noto Sans KR 대체(Geist Mono·Big Shoulders·Crimson에 한글 없음)"""
    x, y = xy; w = tw(d, t, f, sp)
    x0 = x if anchor == 'l' else x - w / 2 if anchor == 'm' else x - w
    for ch in t: ff = _f(ch, f); d.text((x0, y), ch, font=ff, fill=fill, anchor='ls'); x0 += d.textlength(ch, font=ff) + sp
def labels(d, W, y, no, light=False, y2=None):
    c = SUB_L if light else SUB_D; f = mono(22)
    text(d, (70, y), 'GYM BASECAMP', f, c, 'l', 4); text(d, (W - 70, y), no, f, c, 'r', 4)
def scoreline(d, W, y, score, light=False, mark_label=True):
    """화면 끝까지 0~100 눈금선 + 점수 위치 주황 마커"""
    c = INK if light else BONE; sub = SUB_L if light else SUB_D; sg = SIG_L if light else SIG
    d.line((0, y, W, y), fill=c, width=2)
    for i in range(0, 101, 2):
        x = i / 100 * W; hh = 22 if i % 10 == 0 else 10
        d.line((x, y, x, y - hh), fill=c if i % 10 == 0 else sub, width=2 if i % 10 == 0 else 1)
    f = mono(18)
    for i in range(0, 101, 20):
        x = min(max(i / 100 * W, 24), W - 30); text(d, (x, y + 34), str(i), f, sub, 'm', 2)
    mx = score / 100 * W; d.rectangle((mx - 5, y - 64, mx + 5, y + 8), fill=sg)
    if mark_label: text(d, (mx - 18 if mx > W - 140 else mx + 18, y - 40), f'{score:.1f}', bs(46), sg, 'r' if mx > W - 140 else 'l', 1)
def gb_logo(im, cx, cy, r, bg=INK, fg=BONE):
    import math
    d = ImageDraw.Draw(im); d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=bg)
    R = r * .83; d.ellipse((cx - R, cy - R, cx + R, cy + R), outline=(60, 66, 84) if bg == INK else (200, 196, 186), width=max(2, int(r * .05)))
    d.arc((cx - R, cy - R, cx + R, cy + R), -90, -90 + 360 * .83, fill=fg, width=max(2, int(r * .05)))
    a = math.radians(-90 + 360 * .83); px, py = cx + R * math.cos(a), cy + R * math.sin(a); k = r * .075
    d.ellipse((px - k, py - k, px + k, py + k), fill=SIG)
    text(d, (cx, cy + r * .27), 'GB', bs(int(r * .84)), fg, 'm'); text(d, (cx, cy + r * .5), 'BASECAMP', mono(max(10, int(r * .1))), SUB_D, 'm', r * .025)
# ---------- 릴스 표지 (INK, 1080×1920, 그리드 3:4 크롭 y240~1680) ----------
def reel_cover(out, ep, sport_kr, sport_en_label, hook_en, hook_kr, score1, date_md):
    W, H = 1080, 1920; im = Image.new('RGB', (W, H), INK); d = ImageDraw.Draw(im)
    text(d, (W / 2 + 60, 1130), '?', bs(900), (30, 38, 62), 'm')   # 배경 거대 '?' (INK보다 살짝 밝은 톤)
    labels(d, W, 300, f'NO.{ep} — {sport_en_label}')
    text(d, (W / 2, 720), f'EP.{ep}', bs(400), BONE, 'm', 4)
    text(d, (W / 2, 870), sport_kr, kr(112), BONE, 'm', -3)
    text(d, (W / 2 - 40, 1010), hook_en, ital(112), BONE, 'm'); text(d, (W / 2 + tw(d, hook_en, ital(112)) / 2 - 20, 1010), '?', bs(130), SIG, 'l')
    scoreline(d, W, 1219, score1)
    for i, l in enumerate(hook_kr): text(d, (W / 2, 1355 + i * 92), l, kr(66), BONE if i == 0 else SUB_M, 'm', -2)
    text(d, (W / 2, 1560), f'광고 아님 · 100점 채점 · {date_md} 집계', mono(22), SUB_D, 'm', 3)
    text(d, (W / 2 + 255, 1560), '?', bs(70), SIG, 'm') if False else None
    d.polygon([(W - 120, 1536), (W - 80, 1552), (W - 120, 1568)], fill=SIG)
    im.save(out, quality=93); return out
# ---------- 카드 (1080×1350) ----------
CW, CH = 1080, 1350; SL = 918
def card_canvas(light): return Image.new('RGB', (CW, CH), BONE if light else INK)
def card_cover(out, no, title_kr, title_en, score, foot, light=True, cta='넘겨서'):
    im = card_canvas(light); d = ImageDraw.Draw(im); fg = INK if light else BONE; sg = SIG_L if light else SIG
    labels(d, CW, 84, no, light)
    for i, l in enumerate(title_kr): text(d, (70, 330 + i * 150), l, kr(124), fg, 'l', -4)
    text(d, (70, 330 + len(title_kr) * 150 + 20), title_en, ital(86), SUB_L if light else SUB_M, 'l')
    scoreline(d, CW, SL, score, light)
    text(d, (70, 1190), foot, mono(22), SUB_L if light else SUB_D, 'l', 3)
    text(d, (CW - 110, 1290), cta, kr(34, False), fg, 'r', -1); d.polygon([(CW - 96, 1268), (CW - 56, 1284), (CW - 96, 1300)], fill=sg)
    im.save(out, quality=93); return out
def card_table(out, no, title_en, sub_kr, rows, light=True, foot=None):
    """rows: [(라벨, 브랜드, 점수, 비고)] — 1번 행(1위 의미)만 주황"""
    im = card_canvas(light); d = ImageDraw.Draw(im); fg = INK if light else BONE; sg = SIG_L if light else SIG; sub = SUB_L if light else SUB_D
    labels(d, CW, 84, no, light)
    text(d, (70, 250), title_en, ital(120), fg, 'l'); text(d, (70, 316), sub_kr, kr(36, False), sub, 'l', -1)
    y = 400; rh = min(150, int(760 / max(1, len(rows))))
    for i, (lab, brand, sc, note) in enumerate(rows):
        d.line((70, y, CW - 70, y), fill=(200, 195, 184) if light else (40, 48, 70), width=2)
        text(d, (70, y + rh * .62), lab, kr(36), fg, 'l', -1)
        if note: text(d, (70, y + rh * .62 + 38), note, mono(20), sub, 'l', 2)
        text(d, (470, y + rh * .68), brand, bs(78), fg, 'l', 1)
        text(d, (CW - 70, y + rh * .68), f'{sc:.1f}', bs(78), sg if i == 0 else fg, 'r', 1)
        bx0, bx1 = 470, CW - 70; by = y + rh - 20
        d.rectangle((bx0, by, bx1, by + 6), fill=(214, 209, 198) if light else (30, 38, 60)); d.rectangle((bx0, by, bx0 + (bx1 - bx0) * sc / 100, by + 6), fill=sg if i == 0 else fg)
        y += rh
    d.line((70, y, CW - 70, y), fill=(200, 195, 184) if light else (40, 48, 70), width=2)
    if foot: text(d, (70, 1290), foot, mono(20), sub, 'l', 3)
    im.save(out, quality=93); return out
def card_msg(out, no, big_kr, en, small=None, light=True, blocks=None):
    im = card_canvas(light); d = ImageDraw.Draw(im); fg = INK if light else BONE; sg = SIG_L if light else SIG; sub = SUB_L if light else SUB_D
    labels(d, CW, 84, no, light)
    text(d, (70, 250), en, ital(110), sub, 'l')
    for i, l in enumerate(big_kr): text(d, (70, 420 + i * 130), l, kr(104), fg, 'l', -4)
    if small: text(d, (70, 420 + len(big_kr) * 130 + 20), small, kr(38, False), sub, 'l', -1)
    if blocks:
        y = 800
        for (a, b, c2, sc) in blocks:
            d.line((70, y, CW - 70, y), fill=(200, 195, 184) if light else (40, 48, 70), width=2)
            text(d, (70, y + 70), a, kr(44), fg, 'l', -1); text(d, (70, y + 112), b, mono(22), sub, 'l', 2)
            text(d, (CW - 70, y + 90), c2, bs(96), sg if sc else fg, 'r', 1); y += 150
    im.save(out, quality=93); return out
def card_last(out, no, action, ask):
    im = card_canvas(False); d = ImageDraw.Draw(im); labels(d, CW, 84, no)
    gb_logo(im, CW // 2, 430, 190); d = ImageDraw.Draw(im)
    text(d, (CW / 2, 800), 'Find yours.', ital(170), BONE, 'm')
    d.rectangle((140, 880, CW - 140, 1040), fill=PANEL, outline=(60, 68, 92)); text(d, (CW / 2, 975), action, kr(50), BONE, 'm', -1)
    text(d, (CW / 2, 1110), ask, kr(34, False), SUB_M, 'm', -1)
    text(d, (CW / 2, 1250), 'gymbasecamp.kr', mono(30), SUB_M, 'm', 3)
    im.save(out, quality=93); return out
# ---------- 토요일 '이번 주 순위 변동' (SIGNAL 표지 · 9종목 1위 표) ----------
def weekly_cover(out, title_kr, title_en, period, score, foot):
    im = Image.new('RGB', (CW, CH), SIG); d = ImageDraw.Draw(im); f = mono(22)
    text(d, (70, 84), 'GYM BASECAMP', f, INK, 'l', 4); text(d, (CW - 70, 84), 'WEEKLY — MOVES', f, INK, 'r', 4)
    for i, l in enumerate(title_kr): text(d, (70, 330 + i * 150), l, kr(124), INK, 'l', -4)
    text(d, (70, 650), title_en, ital(96), INK, 'l'); text(d, (70, 750), period, bs(72), INK, 'l', 2)
    d.line((0, SL, CW, SL), fill=INK, width=2)
    for i in range(0, 101, 2):
        x = i / 100 * CW; d.line((x, SL, x, SL - (22 if i % 10 == 0 else 10)), fill=INK, width=2 if i % 10 == 0 else 1)
    for i in range(0, 101, 20): text(d, (min(max(i / 100 * CW, 24), CW - 30), SL + 34), str(i), mono(18), INK, 'm', 2)
    mx = score / 100 * CW; d.rectangle((mx - 5, SL - 64, mx + 5, SL + 8), fill=BONE)
    text(d, (70, 1190), foot, f, INK, 'l', 3)
    text(d, (CW - 110, 1290), '넘겨서', kr(34, False), INK, 'r', -1); d.polygon([(CW - 96, 1268), (CW - 56, 1284), (CW - 96, 1300)], fill=INK)
    im.save(out, quality=93); return out
def card_nine(out, no, title_en, sub_kr, rows, foot, score_col=None):
    """rows: [(종목, 브랜드, 점수, 상태)] 9행, BONE"""
    im = card_canvas(True); d = ImageDraw.Draw(im); labels(d, CW, 84, no, True)
    text(d, (70, 220), title_en, ital(104), INK, 'l'); text(d, (70, 280), sub_kr, kr(34, False), SUB_L, 'l', -1)
    y = 320
    for sp, brand, sc, st in rows:
        d.line((70, y, CW - 70, y), fill=(200, 195, 184), width=2)
        text(d, (70, y + 62), sp, kr(34), INK, 'l', -1); text(d, (320, y + 68), brand, bs(60), INK, 'l', 1)
        text(d, (840, y + 68), f'{sc:.1f}', bs(60), score_col or SIG_L, 'r', 1)
        text(d, (CW - 70, y + 60), st, kr(26, False), SIG_L if st == 'NEW' else SUB_L, 'r', 0); y += 100
    d.line((70, y, CW - 70, y), fill=(200, 195, 184), width=2); text(d, (70, 1290), foot, mono(20), SUB_L, 'l', 3)
    im.save(out, quality=93); return out
