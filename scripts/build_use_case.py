# -*- coding: utf-8 -*-
"""Диаграмма вариантов использования «Фреймворк для реализации ролевых компьютерных игр».

Скрипт формирует:
  docs/diagrams/src/use-case.drawio   (несжатый XML draw.io)
  docs/diagrams/export/use-case.png   (экспорт высокого разрешения)
"""
from __future__ import annotations

import html
import math
import os
import sys
from dataclasses import dataclass, field

sys.path.insert(0, os.path.dirname(__file__))
from diagram_core import (Canvas, DrawioDoc, PALETTE, draw_connector,
                          text_width, wrap_text)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "docs", "diagrams", "src", "use-case.drawio")
EXPORT = os.path.join(ROOT, "docs", "diagrams", "export", "use-case.png")

W, H = 1600, 1120
BX, BY, BW, BH = 220, 95, 1150, 985
INK = PALETTE["ink"]
MUTED = PALETTE["muted"]
LINE = PALETTE["line"]
ACTOR_LINE = "#1F2937"
UC_FILL = PALETTE["uc_fill"]
UC_BORDER = PALETTE["uc_border"]
UC_ID = "#2F4A6D"
EXTEND_C = PALETTE["extend"]
INCLUDE_C = PALETTE["include"]
NOTE_BORDER = PALETTE["note_border"]
NOTE_FILL = PALETTE["note_fill"]
NOTE_INK = "#3F2D0B"

BOUNDARY_TITLE = "Фреймворк для реализации ролевых компьютерных игр"
DIAGRAM_TITLE = "Диаграмма вариантов использования — «Фреймворк для реализации ролевых компьютерных игр»"
DIAGRAM_SUBTITLE = "2 первичных актёра · 9 вариантов использования: 6 базовых, 1 включаемый, 2 расширяющих"


@dataclass
class UC:
    id: str
    num: str
    name: str
    cx: int
    cy: int
    rx: int
    ry: int
    ep: list[str] = field(default_factory=list)

    @property
    def x(self) -> float:
        return self.cx - self.rx

    @property
    def y(self) -> float:
        return self.cy - self.ry

    @property
    def w(self) -> float:
        return 2 * self.rx

    @property
    def h(self) -> float:
        return 2 * self.ry

    @property
    def left(self):
        return (self.cx - self.rx, self.cy)

    @property
    def right(self):
        return (self.cx + self.rx, self.cy)

    @property
    def top(self):
        return (self.cx, self.cy - self.ry)

    @property
    def bottom(self):
        return (self.cx, self.cy + self.ry)

    def right_at(self, y: float) -> float:
        dx = self.rx * math.sqrt(max(0.0, 1 - ((y - self.cy) / self.ry) ** 2))
        return self.cx + dx


@dataclass
class Actor:
    id: str
    label: str
    ax: int
    ay: int

    @property
    def x(self) -> float:
        return self.ax - 30

    @property
    def y(self) -> float:
        return self.ay - 50

    @property
    def w(self) -> float:
        return 60

    @property
    def h(self) -> float:
        return 100


UC1 = UC("uc1", "UC-1", "Спроектировать игровой мир", 390, 215, 136, 42)
UC2 = UC("uc2", "UC-2", "Настроить правила мира", 390, 370, 136, 42)
UC3 = UC("uc3", "UC-3", "Наполнить мир экземплярами", 390, 525, 136, 42)
UC4 = UC("uc4", "UC-4", "Составить игровой сценарий", 390, 680, 136, 42)
UC5 = UC("uc5", "UC-5", "Запустить игровую партию", 740, 215, 150, 42)
UC6 = UC("uc6", "UC-6", "Выполнить действие в партии", 740, 525, 150, 58,
         ep=["проверка правил", "после изменения состояния мира"])
UC7 = UC("uc7", "UC-7", "Проверить правила мира", 740, 890, 150, 45)
UC8 = UC("uc8", "UC-8", "Отклонить действие", 1120, 380, 140, 42)
UC9 = UC("uc9", "UC-9", "Завершить партию\nпо условию сценария", 1120, 650, 145, 48)

UCS = [UC1, UC2, UC3, UC4, UC5, UC6, UC7, UC8, UC9]
UC_BY_ID = {u.id: u for u in UCS}

DEV = Actor("dev", "Разработчик игры", 120, 470)
PLAYER = Actor("player", "Игрок", 1470, 215)
ACTORS = [DEV, PLAYER]
ACTOR_BY_ID = {a.id: a for a in ACTORS}

# ----------------------------- связи -----------------------------
# (source, target, [точка выхода, ...промежуточные..., точка входа], тип)
DEV_START = (146, 462)
PLAYER_L = (1444, 207)
PLAYER_R = (1496, 207)

ASSOCIATIONS = [
    ("dev", "uc1", [DEV_START, UC1.left]),
    ("dev", "uc2", [DEV_START, UC2.left]),
    ("dev", "uc3", [DEV_START, UC3.left]),
    ("dev", "uc4", [DEV_START, UC4.left]),
    ("player", "uc5", [PLAYER_L, UC5.right]),
    ("player", "uc6", [PLAYER_R, (1525, 207), (1525, 320), (1315, 320), (1315, 525), UC6.right]),
]

INCLUDES = [
    ("uc5", "uc7", [UC5.left, (560, 215), (560, 890), UC7.left]),
    ("uc6", "uc7", [UC6.bottom, UC7.top]),
]

EXTENDS = [
    ("uc8", "uc6", [UC8.left, (935, 380), (935, 500),
                    (UC6.right_at(500), 500)]),
    ("uc9", "uc6", [UC9.left, (935, 650), (935, 550),
                    (UC6.right_at(550), 550)]),
]

# подписи на пунктирных связях: (x, y, текст, цвет)
EDGE_LABELS = [
    (606, 640, "«include»", INCLUDE_C),
    (740, 714, "«include»", INCLUDE_C),
    (935, 440, "«extend»", EXTEND_C),
    (935, 600, "«extend»", EXTEND_C),
]

# примечания: (id, x, y, w, h, текст)
NOTES = [
    ("note-uc8", 962, 436, 316, 52,
     "Точка расширения: проверка правил\n{обнаружено нарушение правила мира}"),
    ("note-uc9", 962, 714, 316, 60,
     "Точка расширения: после изменения состояния мира\n{достигнуто условие завершения сценария}"),
    ("note-legend", 254, 800, 272, 100,
     "«include» — включаемый поток выполняется при каждом выполнении базового варианта.\n"
     "«extend» — расширяющий поток выполняется только при истинном условии в точке расширения."),
]


# ----------------------------- общие помощники -----------------------------

def label_width(text: str, size: float, style: str) -> float:
    return max(text_width(line, style, size) for line in text.split("\n"))


def draw_block_label(cv: Canvas, x: float, y: float, text: str, anchor: str = "mm",
                     size: float = 12, style: str = "regular", color: str = INK,
                     bg: str | None = None, pad: float = 2.0) -> None:
    lines = text.split("\n")
    lh = size * 1.24
    w = label_width(text, size, style)
    total_h = lh * len(lines)
    ax, ay = anchor[0], anchor[1]
    left = x if ax == "l" else (x - w if ax == "r" else x - w / 2)
    top = y if ay == "t" else (y - total_h if ay == "b" else y - total_h / 2)
    if bg:
        cv.rectangle(left - pad - 1, top - pad, w + 2 * pad + 2, total_h + 2 * pad, fill=bg)
    for i, line in enumerate(lines):
        if ax == "l":
            cv.text(left, top + i * lh + lh / 2, line, style=style, size=size, color=color, anchor="lm")
        elif ax == "r":
            cv.text(left + w, top + i * lh + lh / 2, line, style=style, size=size, color=color, anchor="rm")
        else:
            cv.text(x, top + i * lh + lh / 2, line, style=style, size=size, color=color, anchor="mm")


def add_label_vertex(doc: DrawioDoc, x: float, y: float, text: str, anchor: str = "mm",
                     size: float = 12, style: str = "regular", color: str = INK,
                     bg: str | None = None, cid: str | None = None) -> str:
    lines = text.split("\n")
    lh = size * 1.24
    pad = 8 if bg else 4
    w = label_width(text, size, style) + pad * 2
    h = lh * len(lines) + 4
    ax, ay = anchor[0], anchor[1]
    left = x if ax == "l" else (x - w if ax == "r" else x - w / 2)
    top = y if ay == "t" else (y - h if ay == "b" else y - h / 2)
    align = {"l": "left", "m": "center", "r": "right"}[ax]
    valign = {"t": "top", "m": "middle", "b": "bottom"}[ay]
    fstyle = {"regular": 0, "bold": 1, "italic": 2, "bolditalic": 3}.get(style, 0)
    css = f"font-family:Arial;font-size:{size}px;line-height:1.24;text-align:{align};"
    if fstyle & 2:
        css += "font-style:italic;"
    if fstyle & 1:
        css += "font-weight:bold;"
    val = f'<div style="{css}">' + "<br>".join(html.escape(l) for l in lines) + "</div>"
    fill = bg or "none"
    vstyle = (f"text;html=1;strokeColor=none;fillColor={fill};align={align};verticalAlign={valign};"
              f"whiteSpace=nowrap;rounded=0;fontFamily=Arial;fontSize={size};fontStyle={fstyle};"
              f"fontColor={color};")
    return doc.add_vertex(val, vstyle, left, top, w, h, cid=cid)


def wrap_note(text: str, width: float, size: float = 11.0) -> list[str]:
    out: list[str] = []
    for para in text.split("\n"):
        out.extend(wrap_text(para, width, "regular", size))
    return out


def note_lines(note, size: float = 11.0) -> list[str]:
    _nid, _x, _y, w, _h, text = note
    return wrap_note(text, w - 20, size)


def uc_box(box) -> tuple[float, float, float, float]:
    if isinstance(box, str):
        box = UC_BY_ID[box] if box in UC_BY_ID else ACTOR_BY_ID[box]
    return (box.x, box.y, box.w, box.h)


# ----------------------------- draw.io -----------------------------

def edge_style(src: str, tgt: str, pts, color: str, dashed: bool, arrow: bool) -> str:
    sx, sy, sw, sh = uc_box(src)
    tx, ty, tw, th = uc_box(tgt)
    ex = (pts[0][0] - sx) / sw
    ey = (pts[0][1] - sy) / sh
    nx = (pts[-1][0] - tx) / tw
    ny = (pts[-1][1] - ty) / th
    style = (f"edgeStyle=none;rounded=0;html=1;strokeColor={color};strokeWidth=1.6;"
             f"exitX={ex:.4f};exitY={ey:.4f};exitDx=0;exitDy=0;"
             f"entryX={nx:.4f};entryY={ny:.4f};entryDx=0;entryDy=0;"
             "startArrow=none;endArrow=none;")
    if dashed:
        style += "dashed=1;dashPattern=6 4;endArrow=open;endFill=0;endSize=11;"
    return style


def add_uc_edge(doc: DrawioDoc, src: str, tgt: str, pts, color: str = LINE,
                dashed: bool = False, arrow: bool = False, cid: str | None = None) -> str:
    style = edge_style(src, tgt, pts, color, dashed, arrow)
    return doc.add_edge("", style, src, tgt, points=pts[1:-1], cid=cid)


def uc_html(u: UC) -> str:
    if not u.ep:
        return (f'<div style="line-height:1.22;"><span style="font-size:12.5px;font-weight:bold;'
                f'color:{UC_ID};">{html.escape(u.num)}</span><br>'
                f'<span style="font-size:13.5px;">{html.escape(u.name).replace(chr(10), "<br>")}</span></div>')
    ep_lines = "<br>".join(html.escape(e) for e in u.ep)
    return (f'<div style="line-height:1.22;"><span style="font-size:12.5px;font-weight:bold;'
            f'color:{UC_ID};">{html.escape(u.num)}</span><br>'
            f'<span style="font-size:13.5px;">{html.escape(u.name)}</span>'
            f'<hr style="border:none;border-top:1px solid {UC_BORDER};margin:3px 22px 2px 22px;">'
            f'<span style="font-size:10.8px;color:{MUTED};">Точки расширения:</span><br>'
            f'<span style="font-size:10.8px;">{ep_lines}</span></div>')


def build_drawio() -> None:
    doc = DrawioDoc("use-case", W, H)

    # заголовок диаграммы
    add_label_vertex(doc, 20, 30, DIAGRAM_TITLE, "lm", 19, "bold", INK, cid="title")
    add_label_vertex(doc, 20, 57, DIAGRAM_SUBTITLE, "lm", 12, "regular", MUTED, cid="subtitle")

    # граница системы
    boundary_style = (f"rounded=0;whiteSpace=wrap;html=1;fillColor=none;strokeColor=#475569;strokeWidth=1.8;"
                      f"verticalAlign=top;align=center;spacingTop=12;fontFamily=Arial;fontSize=16;"
                      f"fontStyle=1;fontColor={UC_BORDER};")
    doc.add_vertex(html.escape(BOUNDARY_TITLE), boundary_style, BX, BY, BW, BH, cid="boundary")

    # актёры
    actor_style = (f"shape=umlActor;verticalLabelPosition=bottom;verticalAlign=top;html=1;outlineConnect=0;"
                   f"fillColor=none;strokeColor={ACTOR_LINE};strokeWidth=1.7;fontFamily=Arial;"
                   f"fontSize=13;fontStyle=1;fontColor={INK};")
    for a in ACTORS:
        doc.add_vertex(html.escape(a.label), actor_style, a.x, a.y, a.w, a.h, cid=a.id)

    # варианты использования
    uc_style = (f"ellipse;whiteSpace=wrap;html=1;fillColor={UC_FILL};strokeColor={UC_BORDER};"
                f"strokeWidth=1.6;fontFamily=Arial;fontSize=13.5;fontColor={INK};align=center;"
                f"verticalAlign=middle;")
    for u in UCS:
        doc.add_vertex(uc_html(u), uc_style, u.x, u.y, u.w, u.h, cid=u.id)

    # ассоциации
    for src, tgt, pts in ASSOCIATIONS:
        add_uc_edge(doc, src, tgt, pts, color=ACTOR_LINE)

    # include / extend
    for src, tgt, pts in INCLUDES:
        add_uc_edge(doc, src, tgt, pts, color=INCLUDE_C, dashed=True, arrow=True, cid=f"inc-{src}")
    for src, tgt, pts in EXTENDS:
        add_uc_edge(doc, src, tgt, pts, color=EXTEND_C, dashed=True, arrow=True, cid=f"ext-{src}")

    # подписи include / extend с белой подложкой
    for x, y, text, color in EDGE_LABELS:
        add_label_vertex(doc, x, y, text, "mm", 11.5, "bold", color, bg="#FFFFFF")

    # примечания
    for nid, x, y, nw, nh, text in NOTES:
        doc.add_note(text, x, y, nw, nh, cid=nid)

    # пунктир от примечаний к вариантам использования
    note_edge = ("edgeStyle=none;rounded=0;html=1;endArrow=none;startArrow=none;dashed=1;"
                 f"dashPattern=3 4;strokeColor={NOTE_BORDER};strokeWidth=1.3;")
    doc.add_edge("", note_edge + "exitX=0.5;exitY=0;exitDx=0;exitDy=0;entryX=0.5;entryY=1;entryDx=0;entryDy=0;",
                 "note-uc8", "uc8", cid="n-uc8")
    doc.add_edge("", note_edge + "exitX=0.5;exitY=0;exitDx=0;exitDy=0;entryX=0.5;entryY=1;entryDx=0;entryDy=0;",
                 "note-uc9", "uc9", cid="n-uc9")

    with open(SRC, "w", encoding="utf-8", newline="\n") as f:
        f.write(doc.to_xml())


# ----------------------------- PNG -----------------------------

def draw_actor(cv: Canvas, a: Actor) -> None:
    ax, ay = a.ax, a.ay
    col = ACTOR_LINE
    cv.ellipse(ax - 12, ay - 46, 24, 24, fill="#FFFFFF", outline=col, width=1.8)
    cv.line([(ax, ay - 22), (ax, ay + 12)], color=col, width=1.8)
    cv.line([(ax - 26, ay - 8), (ax + 26, ay - 8)], color=col, width=1.8)
    cv.line([(ax, ay + 12), (ax - 17, ay + 46)], color=col, width=1.8)
    cv.line([(ax, ay + 12), (ax + 17, ay + 46)], color=col, width=1.8)
    cv.text(ax, ay + 64, a.label, style="bold", size=13, color=INK, anchor="mm")


def draw_uc(cv: Canvas, u: UC) -> None:
    cv.ellipse(u.x, u.y, u.w, u.h, fill=UC_FILL, outline=UC_BORDER, width=1.6)
    if not u.ep:
        name_lines = u.name.split("\n")
        name_h = 18.5
        id_h = 17.0
        block = id_h + name_h * len(name_lines)
        top = u.cy - block / 2
        cv.text(u.cx, top + id_h / 2, u.num, style="bold", size=12.5, color=UC_ID, anchor="mm")
        for i, line in enumerate(name_lines):
            cv.text(u.cx, top + id_h + name_h * (i + 0.5), line, style="regular", size=13.5, color=INK, anchor="mm")
        return
    # UC-6: имя + секция точек расширения
    cv.text(u.cx, u.cy - 34, u.num, style="bold", size=12.5, color=UC_ID, anchor="mm")
    cv.text(u.cx, u.cy - 17, u.name, style="regular", size=13.5, color=INK, anchor="mm")
    cv.line([(u.cx - 103, u.cy - 2), (u.cx + 103, u.cy - 2)], color=UC_BORDER, width=1.0)
    cv.text(u.cx, u.cy + 11, "Точки расширения:", style="bold", size=10.6, color=MUTED, anchor="mm")
    cv.text(u.cx, u.cy + 24.5, u.ep[0], style="regular", size=10.8, color=INK, anchor="mm")
    cv.text(u.cx, u.cy + 38, u.ep[1], style="regular", size=10.8, color=INK, anchor="mm")


def draw_note_shape(cv: Canvas, x: float, y: float, w: float, h: float,
                    lines: list[str], size: float = 11.0) -> None:
    cv.rectangle(x, y, w, h, fill=NOTE_FILL, outline=NOTE_BORDER, width=1.5)
    cv.polygon([(x + w - 14, y), (x + w - 14, y + 14), (x + w, y + 14)], fill="#F1E3B8", outline=NOTE_BORDER, width=1.2)
    cv.line([(x + w - 14, y), (x + w - 14, y + 14), (x + w, y + 14)], color=NOTE_BORDER, width=1.2)
    lh = size * 1.3
    total = lh * len(lines)
    top = y + (h - total) / 2
    for i, line in enumerate(lines):
        cv.text(x + w / 2, top + lh * (i + 0.5), line, style="regular", size=size, color=NOTE_INK, anchor="mm")


def build_png() -> None:
    cv = Canvas(W, H)

    # заголовок
    draw_block_label(cv, 20, 30, DIAGRAM_TITLE, "lm", 19, "bold", INK)
    draw_block_label(cv, 20, 57, DIAGRAM_SUBTITLE, "lm", 12, "regular", MUTED)

    # граница системы
    cv.rectangle(BX, BY, BW, BH, fill=None, outline="#475569", width=1.8)
    cv.text(BX + BW / 2, BY + 30, BOUNDARY_TITLE, style="bold", size=16, color=UC_BORDER, anchor="mm")

    # актёры
    for a in ACTORS:
        draw_actor(cv, a)

    # варианты использования
    for u in UCS:
        draw_uc(cv, u)

    # ассоциации
    for _src, _tgt, pts in ASSOCIATIONS:
        draw_connector(cv, pts, color=ACTOR_LINE, width=1.6)

    # include / extend
    for _src, _tgt, pts in INCLUDES:
        draw_connector(cv, pts, color=INCLUDE_C, width=1.6, dashed=True, end="open", size=12)
    for _src, _tgt, pts in EXTENDS:
        draw_connector(cv, pts, color=EXTEND_C, width=1.6, dashed=True, end="open", size=12)

    # подписи include / extend с белой подложкой
    for x, y, text, color in EDGE_LABELS:
        cv.rectangle(x - 34, y - 9.5, 68, 19, fill="#FFFFFF")
        cv.text(x, y, text, style="bold", size=11.5, color=color, anchor="mm")

    # примечания и пунктир к ним
    for note in NOTES:
        _nid, x, y, nw, nh, _text = note
        draw_note_shape(cv, x, y, nw, nh, note_lines(note))
    cv.line([(1120, 436), (1120, UC8.bottom[1])], color=NOTE_BORDER, width=1.3, dashed=True, dash=3.5, gap=4)
    cv.line([(1120, 714), (1120, UC9.bottom[1])], color=NOTE_BORDER, width=1.3, dashed=True, dash=3.5, gap=4)

    cv.image.save(EXPORT, "PNG", optimize=True)


def main() -> None:
    for n in NOTES:
        print(n[0], "lines:", len(note_lines(n)), "h:", n[4], "->", note_lines(n))
    build_drawio()
    build_png()
    print("Saved:", SRC)
    print("Saved:", EXPORT)


if __name__ == "__main__":
    main()
