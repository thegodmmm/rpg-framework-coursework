# -*- coding: utf-8 -*-
"""Общие примитивы: отрисовка PNG через Pillow и сборка несжатого draw.io XML."""
from __future__ import annotations

import math
import os
from dataclasses import dataclass, field
from html import escape as html_escape
from typing import Iterable, Sequence
from xml.sax.saxutils import escape as xml_escape, quoteattr

from PIL import Image, ImageDraw, ImageFont

SCALE = 3

FONT_DIR = os.path.join(os.environ.get("WINDIR", r"C:\Windows"), "Fonts")
FONT_FILES = {
    "regular": os.path.join(FONT_DIR, "arial.ttf"),
    "bold": os.path.join(FONT_DIR, "arialbd.ttf"),
    "italic": os.path.join(FONT_DIR, "ariali.ttf"),
    "bolditalic": os.path.join(FONT_DIR, "arialbi.ttf"),
}

_font_cache: dict[tuple[str, int], ImageFont.FreeTypeFont] = {}

PALETTE = {
    "ink": "#111827",
    "muted": "#4B5563",
    "line": "#334155",
    "class_border": "#334155",
    "class_header": "#E8F0FB",
    "uc_fill": "#EEF5FF",
    "uc_border": "#2F4A6D",
    "boundary_border": "#475569",
    "note_fill": "#FFF9E6",
    "note_border": "#8A6A16",
    "extend": "#9A3412",
    "include": "#1D4ED8",
    "white": "#FFFFFF",
}


def font(style: str, size: float) -> ImageFont.FreeTypeFont:
    px = max(1, int(round(size * SCALE)))
    key = (style, px)
    if key not in _font_cache:
        _font_cache[key] = ImageFont.truetype(FONT_FILES[style], px)
    return _font_cache[key]


def text_width(text: str, style: str, size: float) -> float:
    return font(style, size).getlength(text) / SCALE


def wrap_text(text: str, max_width: float, style: str = "regular", size: float = 12) -> list[str]:
    """Перенос по словам; длинные неделимые токены оставляются как есть."""
    result: list[str] = []
    for raw in text.split("\n"):
        words = raw.split(" ")
        line = ""
        for word in words:
            candidate = word if not line else line + " " + word
            if text_width(candidate, style, size) <= max_width or not line:
                line = candidate
            else:
                result.append(line)
                line = word
        result.append(line)
    return result


def points_length(points: Sequence[tuple[float, float]]) -> float:
    return sum(math.dist(points[i], points[i + 1]) for i in range(len(points) - 1))


def point_along(points: Sequence[tuple[float, float]], dist: float) -> tuple[float, float]:
    remaining = dist
    for i in range(len(points) - 1):
        a, b = points[i], points[i + 1]
        seg = math.dist(a, b)
        if remaining <= seg or i == len(points) - 2:
            t = 0.0 if seg == 0 else max(0.0, min(1.0, remaining / seg))
            return (a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t)
        remaining -= seg
    return points[-1]


def _unit(a: tuple[float, float], b: tuple[float, float]) -> tuple[float, float]:
    dx, dy = b[0] - a[0], b[1] - a[1]
    d = math.hypot(dx, dy) or 1.0
    return dx / d, dy / d


def _shorten(points: list[tuple[float, float]], head: float, tail: float = 0.0) -> list[tuple[float, float]]:
    pts = list(points)
    if head > 0 and len(pts) >= 2:
        ux, uy = _unit(pts[-2], pts[-1])
        pts[-1] = (pts[-1][0] - ux * head, pts[-1][1] - uy * head)
    if tail > 0 and len(pts) >= 2:
        ux, uy = _unit(pts[1], pts[0])
        pts[0] = (pts[0][0] - ux * tail, pts[0][1] - uy * tail)
    return pts


def _dashed_segments(points, dash=7.0, gap=5.0):
    """Возвращает список отрезков пунктира вдоль ломаной."""
    out: list[tuple[tuple[float, float], tuple[float, float]]] = []
    phase = 0.0
    for i in range(len(points) - 1):
        a, b = points[i], points[i + 1]
        seg_len = math.dist(a, b)
        if seg_len == 0:
            continue
        ux, uy = _unit(a, b)
        pos = 0.0
        while pos < seg_len - 1e-6:
            cycle = phase % (dash + gap)
            if cycle < dash:
                step = min(dash - cycle, seg_len - pos)
                out.append(((a[0] + ux * pos, a[1] + uy * pos),
                            (a[0] + ux * (pos + step), a[1] + uy * (pos + step))))
            else:
                step = min(dash + gap - cycle, seg_len - pos)
            pos += step
            phase += step
    return out


class Canvas:
    def __init__(self, width: int, height: int, background: str = "#FFFFFF"):
        self.width = width
        self.height = height
        self.image = Image.new("RGB", (width * SCALE, height * SCALE), background)
        self.draw = ImageDraw.Draw(self.image)

    def _s(self, v: float) -> float:
        return v * SCALE

    def line(self, points, color="#334155", width=1.5, dashed=False, dash=7.0, gap=5.0):
        if len(points) < 2:
            return
        pts = [(p[0] * SCALE, p[1] * SCALE) for p in points]
        w = max(1, int(round(width * SCALE)))
        if dashed:
            for a, b in _dashed_segments(points, dash=dash, gap=gap):
                self.draw.line([(a[0] * SCALE, a[1] * SCALE), (b[0] * SCALE, b[1] * SCALE)], fill=color, width=w)
        else:
            self.draw.line(pts, fill=color, width=w, joint="curve")
            # аккуратные квадратные стыки на изломах
            r = w / 2
            for x, y in pts[1:-1]:
                self.draw.rectangle([x - r, y - r, x + r, y + r], fill=color)

    def polygon(self, points, fill=None, outline=None, width=1.5):
        pts = [(p[0] * SCALE, p[1] * SCALE) for p in points]
        if fill:
            self.draw.polygon(pts, fill=fill)
        if outline:
            w = max(1, int(round(width * SCALE)))
            self.draw.line(pts + [pts[0]], fill=outline, width=w, joint="curve")

    def rectangle(self, x, y, w, h, fill=None, outline=None, width=1.5, radius=0):
        box = [self._s(x), self._s(y), self._s(x + w), self._s(y + h)]
        lw = max(1, int(round(width * SCALE)))
        if radius > 0:
            self.draw.rounded_rectangle(box, radius=self._s(radius), fill=fill, outline=outline, width=lw)
        else:
            self.draw.rectangle(box, fill=fill, outline=outline, width=lw)

    def ellipse(self, x, y, w, h, fill=None, outline=None, width=1.5):
        box = [self._s(x), self._s(y), self._s(x + w), self._s(y + h)]
        lw = max(1, int(round(width * SCALE)))
        self.draw.ellipse(box, fill=fill, outline=outline, width=lw)

    def text(self, x, y, text, style="regular", size=12, color="#111827", anchor="la"):
        self.draw.text((self._s(x), self._s(y)), text, font=font(style, size), fill=color, anchor=anchor)

    def text_center(self, cx, cy, lines, style="regular", size=12, color="#111827", line_height=None):
        if isinstance(lines, str):
            lines = [lines]
        lh = line_height or (size * 1.28)
        total = lh * len(lines)
        top = cy - total / 2 + lh / 2
        for i, line in enumerate(lines):
            self.text(cx, top + i * lh, line, style=style, size=size, color=color, anchor="mm")


def arrow_head_polygon(points, kind: str, color: str, size=11.0):
    """Возвращает (polygon_points, shortened_points)."""
    (x0, y0), (x1, y1) = points[-2], points[-1]
    ux, uy = _unit((x0, y0), (x1, y1))
    px, py = -uy, ux
    if kind == "open":
        a = (x1 - ux * size + px * size * 0.45, y1 - uy * size + py * size * 0.45)
        b = (x1 - ux * size - px * size * 0.45, y1 - uy * size - py * size * 0.45)
        return (None, [a, (x1, y1), b])
    if kind == "triangle":  # полый треугольник обобщения
        a = (x1 - ux * size * 1.05 + px * size * 0.62, y1 - uy * size * 1.05 + py * size * 0.62)
        b = (x1 - ux * size * 1.05 - px * size * 0.62, y1 - uy * size * 1.05 - py * size * 0.62)
        return ([a, (x1, y1), b], None)
    if kind == "diamond":  # полый ромб агрегации
        a = (x1 - ux * size * 0.55, y1 - uy * size * 0.55)
        tip = (x1, y1)
        back = (x1 - ux * size * 1.25, y1 - uy * size * 1.25)
        left = (x1 - ux * size * 0.9 + px * size * 0.42, y1 - uy * size * 0.9 + py * size * 0.42)
        right = (x1 - ux * size * 0.9 - px * size * 0.42, y1 - uy * size * 0.9 - py * size * 0.42)
        return ([tip, left, back, right], None)
    if kind == "diamond_filled":  # закрашенный ромб композиции
        tip = (x1, y1)
        back = (x1 - ux * size * 1.15, y1 - uy * size * 1.15)
        left = (x1 - ux * size * 0.85 + px * size * 0.42, y1 - uy * size * 0.85 + py * size * 0.42)
        right = (x1 - ux * size * 0.85 - px * size * 0.42, y1 - uy * size * 0.85 - py * size * 0.42)
        return ([tip, left, back, right], None)
    return (None, None)


def draw_connector(canvas: Canvas, points, color="#334155", width=1.5, dashed=False,
                   start=None, end=None, trim_start=0.0, trim_end=0.0, size=11.0):
    """Рисует ломаную с наконечниками. start/end: open | triangle | diamond | diamond_filled | None."""
    pts = list(points)
    # обрезаем линию под наконечники
    if end in ("diamond", "diamond_filled"):
        ux, uy = _unit(pts[-2], pts[-1])
        pts[-1] = (pts[-1][0] - ux * size * 1.15, pts[-1][1] - uy * size * 1.15)
    elif end == "triangle":
        ux, uy = _unit(pts[-2], pts[-1])
        pts[-1] = (pts[-1][0] - ux * size * 1.0, pts[-1][1] - uy * size * 1.0)
    elif end == "open":
        ux, uy = _unit(pts[-2], pts[-1])
        pts[-1] = (pts[-1][0] - ux * size * 0.55, pts[-1][1] - uy * size * 0.55)
    if start in ("diamond", "diamond_filled"):
        ux, uy = _unit(pts[1], pts[0])
        pts[0] = (pts[0][0] - ux * size * 1.15, pts[0][1] - uy * size * 1.15)
    elif start == "open":
        ux, uy = _unit(pts[1], pts[0])
        pts[0] = (pts[0][0] - ux * size * 0.55, pts[0][1] - uy * size * 0.55)

    canvas.line(pts, color=color, width=width, dashed=dashed)

    # наконечники строим по исходным точкам
    for kind, which in ((start, "start"), (end, "end")):
        if not kind:
            continue
        if which == "end":
            local = [points[-2], points[-1]]
        else:
            local = [points[-1], points[-2]] if len(points) == 2 else [points[1], points[0]]
        poly, open_pts = arrow_head_polygon(local, kind, color, size=size)
        if poly:
            fill = color if kind == "diamond_filled" else "#FFFFFF"
            canvas.polygon(poly, fill=fill, outline=color, width=width)
        elif open_pts:
            canvas.line(open_pts, color=color, width=width)


def draw_label(canvas: Canvas, x, y, text, size=12, style="regular", color="#111827",
               anchor="mm", background=None, pad=2.0):
    if background:
        w = text_width(text, style, size)
        h = size * 1.25
        if anchor[0] == "m":
            lx = x - w / 2
        elif anchor[0] == "r":
            lx = x - w
        else:
            lx = x
        if anchor[1] == "m":
            ly = y - h / 2
        elif anchor[1] == "b":
            ly = y - h
        else:
            ly = y
        canvas.rectangle(lx - pad, ly - pad, w + 2 * pad, h + 2 * pad, fill=background)
    canvas.text(x, y, text, style=style, size=size, color=color, anchor=anchor)


# ------------------------- draw.io XML -------------------------

class DrawioDoc:
    def __init__(self, name: str, width: int, height: int, page_width: int | None = None, page_height: int | None = None):
        self.name = name
        self.width = width
        self.height = height
        self.page_width = page_width or width
        self.page_height = page_height or height
        self.cells: list[str] = []
        self._next = 2
        self.vertex_ids: set[str] = set()
        self.edge_ids: set[str] = set()

    def nid(self) -> str:
        i = self._next
        self._next += 1
        return str(i)

    def add_vertex(self, value: str, style: str, x: float, y: float, w: float, h: float, cid: str | None = None) -> str:
        cid = cid or self.nid()
        self.vertex_ids.add(cid)
        self.cells.append(
            f'<mxCell id={quoteattr(cid)} value={quoteattr(value)} style={quoteattr(style)} vertex="1" parent="1">'
            f'<mxGeometry x="{x:g}" y="{y:g}" width="{w:g}" height="{h:g}" as="geometry"/></mxCell>'
        )
        return cid

    def add_edge(self, value: str, style: str, source: str | None = None, target: str | None = None,
                 points: Sequence[tuple[float, float]] = (), cid: str | None = None,
                 source_point: tuple[float, float] | None = None,
                 target_point: tuple[float, float] | None = None) -> str:
        cid = cid or self.nid()
        self.edge_ids.add(cid)
        attrs = [f'id={quoteattr(cid)}', f'value={quoteattr(value)}', f'style={quoteattr(style)}', 'edge="1"', 'parent="1"']
        if source:
            attrs.append(f'source={quoteattr(source)}')
        if target:
            attrs.append(f'target={quoteattr(target)}')
        geo = '<mxGeometry relative="1" as="geometry">'
        if source_point:
            geo += f'<mxPoint x="{source_point[0]:g}" y="{source_point[1]:g}" as="sourcePoint"/>'
        if target_point:
            geo += f'<mxPoint x="{target_point[0]:g}" y="{target_point[1]:g}" as="targetPoint"/>'
        if points:
            pts = "".join(f'<mxPoint x="{p[0]:g}" y="{p[1]:g}"/>' for p in points)
            geo += f'<Array as="points">{pts}</Array>'
        geo += '</mxGeometry>'
        self.cells.append(f'<mxCell {" ".join(attrs)}>{geo}</mxCell>')
        return cid

    def add_note(self, text: str, x: float, y: float, w: float, h: float, cid: str | None = None,
                 dashed: bool = False) -> str:
        style = ("shape=note;whiteSpace=wrap;html=1;size=14;verticalAlign=middle;align=center;"
                 "spacing=5;fontSize=12;fontFamily=Arial;fillColor=" + PALETTE["note_fill"] +
                 ";strokeColor=" + PALETTE["note_border"] + ";fontColor=#3F2D0B;")
        if dashed:
            style += "dashed=1;"
        html = "<div style=\"line-height:1.25;\">" + html_escape(text).replace("\n", "<br>") + "</div>"
        return self.add_vertex(html, style, x, y, w, h, cid)

    def to_xml(self) -> str:
        return (
            '<?xml version="1.0" encoding="UTF-8"?>\n'
            '<mxfile host="app.diagrams.net" agent="OpenCode" version="24.0.0" type="device" compressed="false">\n'
            f'  <diagram id="{xml_escape(self.name)}" name="{xml_escape(self.name)}">\n'
            f'    <mxGraphModel dx="{self.width}" dy="{self.height}" grid="0" gridSize="10" guides="1" tooltips="1" '
            f'connect="1" arrows="1" fold="1" page="1" pageScale="1" pageWidth="{self.page_width}" '
            f'pageHeight="{self.page_height}" math="0" shadow="0">\n'
            '      <root>\n'
            '        <mxCell id="0"/>\n'
            '        <mxCell id="1" parent="0"/>\n'
            + "".join("        " + c + "\n" for c in self.cells) +
            '      </root>\n'
            '    </mxGraphModel>\n'
            '  </diagram>\n'
            '</mxfile>\n'
        )
