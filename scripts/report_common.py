# -*- coding: utf-8 -*-
"""Мини-язык разметки содержания отчёта (общий для PDF- и DOCX-рендереров)."""
from __future__ import annotations


def h1(id: str, text: str) -> dict:
    return {"t": "h1", "id": id, "text": text}


def h2(id: str, text: str) -> dict:
    return {"t": "h2", "id": id, "text": text}


def h3(text: str) -> dict:
    return {"t": "h3", "text": text}


def p(text: str, ni: bool = False) -> dict:
    return {"t": "p", "text": text, "ni": ni}


def field(label: str, text: str) -> dict:
    return {"t": "field", "label": label, "text": text}


def ul(items: list[str]) -> dict:
    return {"t": "ul", "items": items}


def ol(items: list[str], kind: str = "num") -> dict:
    return {"t": "ol", "items": items, "kind": kind}


def table(caption: str, cols: list[str], widths: list[float], rows: list[list[str]],
          align: str | None = None, font: float = 9.5, mono_cols: tuple[int, ...] = ()) -> dict:
    if align is None:
        align = "c" + "l" * (len(cols) - 1)
    return {"t": "table", "caption": caption, "cols": cols, "widths": widths,
            "rows": rows, "align": align, "font": font, "mono_cols": tuple(mono_cols)}


def image(key: str, caption: str, width_cm: float, landscape: bool = False) -> dict:
    return {"t": "image", "key": key, "caption": caption, "width_cm": width_cm,
            "landscape": landscape}


def figpage(items: list[tuple[str, str, float]], landscape: bool = False) -> dict:
    """Несколько рисунков на одной странице: (ключ, подпись, ширина в см)."""
    return {"t": "figpage", "landscape": landscape,
            "items": [{"key": k, "caption": c, "width_cm": w} for k, c, w in items]}


def code(caption: str | None, lines: list[str]) -> dict:
    return {"t": "code", "caption": caption, "lines": lines}


def ext(num: str, text: str) -> dict:
    return {"t": "ext", "num": num, "text": text}


def sub(text: str) -> dict:
    return {"t": "sub", "text": text}


def intro_paragraph(text: str) -> dict:
    return {"t": "p", "text": text, "ni": False}
