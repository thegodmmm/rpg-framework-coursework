# -*- coding: utf-8 -*-
"""Сборка итогового отчёта по заданию 3: PDF (PyMuPDF, собственная вёрстка)
и DOCX (python-docx) из общей блочной модели report_part1..report_part4.

Запуск:
    python -X utf8 scripts/build_report.py            # PDF и DOCX
    python -X utf8 scripts/build_report.py pdf        # только PDF
    python -X utf8 scripts/build_report.py docx       # только DOCX
"""
from __future__ import annotations

import os
import re
import sys
import time
from pathlib import Path

import pymupdf
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))

import report_part1  # noqa: E402
import report_part2  # noqa: E402
import report_part3  # noqa: E402
import report_part4  # noqa: E402

ASSETS = ROOT / "docs" / "report_assets"
OUT_PDF = ROOT / "docs" / "Отчёт_Задание_3_UML.pdf"
OUT_DOCX = ROOT / "docs" / "Отчёт_Задание_3_UML.docx"

FONT_DIR = Path(r"C:\Windows\Fonts")
FONT_FILES = {
    "r": "times.ttf", "b": "timesbd.ttf", "i": "timesi.ttf", "bi": "timesbi.ttf",
    "c": "consola.ttf", "cb": "consolab.ttf",
}
FONTS = {k: pymupdf.Font(fontfile=str(FONT_DIR / v)) for k, v in FONT_FILES.items()}
ASC = {k: f.ascender for k, f in FONTS.items()}
DESC = {k: f.descender for k, f in FONTS.items()}

# Геометрия A4 и поля (совпадают с полями DOCX-версии)
PW, PH = 595.28, 841.89
M_L, M_R, M_T, M_B = 70.9, 42.5, 56.7, 56.7       # 2.5 / 1.5 / 2.0 / 2.0 см
TEXT_X0, TEXT_Y0 = M_L, M_T
CM = 72.0 / 2.54

BODY = 13.0
LH = 1.36
IND = 24.0
TEXT_COLOR = (0.07, 0.07, 0.07)
FOOTER_COLOR = (0.35, 0.35, 0.35)
GRID_COLOR = (0.38, 0.38, 0.38)
HEADER_FILL = (0.862, 0.902, 0.957)

TITLE = "предметная область «Фреймворк для реализации ролевых компьютерных игр»"
DOC_TITLE = "Задание 3. UML-диаграммы: " + TITLE


# ============================================================================
#                         Общие функции работы с текстом
# ============================================================================
_MEAS: dict[tuple, float] = {}


def measure(text: str, key: str, size: float) -> float:
    k = (text, key, round(size, 3))
    w = _MEAS.get(k)
    if w is None:
        w = FONTS[key].text_length(text, fontsize=size)
        _MEAS[k] = w
    return w


def split_bold(text: str) -> list[tuple[str, bool]]:
    """Разбивает строку по маркерам **жирный** → [(кусок, жирный), ...]."""
    parts = text.split("**")
    if len(parts) % 2 == 0:
        raise ValueError(f"Непарный маркер ** в тексте: {text[:90]!r}")
    return [(p, bool(i % 2)) for i, p in enumerate(parts) if p]


def rich(text: str, key: str = "r", size: float = BODY) -> list[tuple[str, str, float]]:
    runs = []
    for part, bold in split_bold(text):
        k = key
        if bold:
            k = {"r": "b", "i": "bi", "b": "b"}.get(key, key)
        runs.append((part, k, size))
    return runs


def build_atoms(runs: list[tuple[str, str, float]]) -> list[dict]:
    """Собирает «атомы» — неразрывные куски текста (слова со знаками препинания
    и сменами начертания без пробела), для каждого хранит ширину и признак
    пробела перед ним."""
    atoms: list[dict] = []
    pending_space = False
    space_key, space_size = "r", BODY
    for text, key, size in runs:
        for part in re.split(r"(\s+)", text):
            if not part:
                continue
            if part.isspace():
                pending_space = True
                space_key, space_size = key, size
                continue
            if atoms and not pending_space:
                atoms[-1]["frags"].append((part, key, size))
            else:
                atoms.append({"frags": [(part, key, size)],
                              "space": pending_space and bool(atoms),
                              "sk": space_key, "ss": space_size})
            pending_space = False
    for a in atoms:
        a["w"] = sum(measure(t, k, s) for t, k, s in a["frags"])
        a["size"] = max(s for _, _, s in a["frags"])
        a["sp"] = measure(" ", a["sk"], a["ss"]) if a["space"] else 0.0
    return atoms


def split_long_atom(atom: dict, max_w: float) -> list[dict]:
    """Принудительно делит слишком длинный атом по символам."""
    chars: list[tuple[str, str, float]] = []
    for t, k, s in atom["frags"]:
        for ch in t:
            chars.append((ch, k, s))
    chunks: list[dict] = []
    cur: list[tuple[str, str, float]] = []
    cur_w = 0.0
    for ch, k, s in chars:
        cw = measure(ch, k, s)
        if cur and cur_w + cw > max_w + 0.01:
            chunks.append(_atom_from_chars(cur))
            cur, cur_w = [], 0.0
        cur.append((ch, k, s))
        cur_w += cw
    if cur:
        chunks.append(_atom_from_chars(cur))
    return chunks


def _atom_from_chars(chars: list[tuple[str, str, float]]) -> dict:
    frags: list[tuple[str, str, float]] = []
    for ch, k, s in chars:
        if frags and frags[-1][1] == k and frags[-1][2] == s:
            frags[-1] = (frags[-1][0] + ch, k, s)
        else:
            frags.append((ch, k, s))
    a = {"frags": frags, "space": False, "sk": "r", "ss": BODY}
    a["w"] = sum(measure(t, k, s) for t, k, s in frags)
    a["size"] = max(s for _, _, s in frags)
    a["sp"] = 0.0
    return a


def wrap_atoms(atoms: list[dict], first_width: float, rest_width: float) -> list[dict]:
    """Переносит атомы по строкам. Возвращает список строк:
    {"items": [(atom, пробел_перед), ...], "w": естественная ширина, "size": кегль}."""
    lines: list[dict] = []
    cur: list[tuple[dict, float]] = []
    cur_w = 0.0

    def close():
        nonlocal cur, cur_w
        if cur:
            lines.append({"items": cur, "w": cur_w,
                          "size": max(a["size"] for a, _ in cur)})
            cur, cur_w = [], 0.0

    for atom in atoms:
        limit = first_width if not lines else rest_width
        sp = atom["sp"] if cur else 0.0
        if cur and cur_w + sp + atom["w"] > limit + 0.05:
            close()
            limit = first_width if not lines else rest_width
            sp = 0.0
        if not cur and atom["w"] > limit + 0.05:
            chunks = split_long_atom(atom, max(limit, 4.0))
            for j, ch in enumerate(chunks):
                if j > 0:
                    close()
                cur, cur_w = [(ch, 0.0)], ch["w"]
                if j < len(chunks) - 1:
                    close()
            continue
        cur.append((atom, sp))
        cur_w += sp + atom["w"]
    close()
    return lines


def draw_atoms(tw, items, x: float, y: float, line_h: float, gap_extra: float = 0.0):
    """Рисует строку из атомов в TextWriter tw. Возвращает x конца строки."""
    size_max = max(a["size"] for a, _ in items)
    span = ASC["r"] - DESC["r"]
    base = y + (line_h - span * size_max) / 2.0 + ASC["r"] * size_max
    pen = x
    for i, (atom, sp) in enumerate(items):
        pen += sp + (gap_extra if i > 0 else 0.0)
        for t, k, s in atom["frags"]:
            tw.append((pen, base), t, font=FONTS[k], fontsize=s)
            pen += measure(t, k, s)
    return pen


# ============================================================================
#                           PDF-рендерер
# ============================================================================
class PdfBuilder:
    def __init__(self, doc: pymupdf.Document):
        self.doc = doc
        self.page = None
        self.tw = None
        self.kind = "portrait"
        self.page_no = 0
        self.x0 = self.x1 = self.y0 = self.y1 = 0.0
        self.y = 0.0
        self.toc: list[list] = []          # [level, text, page_no]
        self._need_flow_break = False
        self.toc_page_index = 1            # страница 2 (индекс 1) — содержание

    # -------- инфраструктура страниц --------
    def flush(self):
        if self.tw is not None:
            self.tw.write_text(self.page, color=TEXT_COLOR)
            self.tw = None

    def new_page(self, kind: str = "portrait", footer: bool = True):
        self.flush()
        w, h = (PW, PH) if kind == "portrait" else (PH, PW)
        page = self.doc.new_page(width=w, height=h)
        self.page = page
        self.kind = kind
        self.page_no = self.doc.page_count
        self.x0, self.x1 = M_L, w - M_R
        self.y0, self.y1 = M_T, h - M_B
        self.y = self.y0
        self.tw = pymupdf.TextWriter(page.rect)
        if footer:
            self._draw_footer(page, w, h, self.page_no)

    @staticmethod
    def _draw_footer(page, w, h, page_no):
        label = f"— {page_no} —"
        fw = pymupdf.TextWriter(page.rect)
        lw = measure(label, "r", 10.5)
        fw.append(((w - lw) / 2.0, h - 29.0), label, font=FONTS["r"], fontsize=10.5)
        fw.write_text(page, color=FOOTER_COLOR)

    def ensure_flow(self):
        if self._need_flow_break:
            self.new_page("portrait")
            self._need_flow_break = False

    @property
    def text_w(self) -> float:
        return self.x1 - self.x0

    @property
    def text_h(self) -> float:
        return self.y1 - self.y0

    # -------- титульный лист --------
    def title_page(self):
        page = self.doc.new_page(width=PW, height=PH)
        tw = pymupdf.TextWriter(page.rect)
        cx = PW / 2.0

        def cline(text, key, size, y, color=None):
            w = measure(text, key, size)
            tw.append((cx - w / 2.0, y), text, font=FONTS[key], fontsize=size)

        y = 150.0
        cline("ЗАДАНИЕ 3", "b", 13.0, y)
        y += 14.0
        page.draw_line((cx - 130, y), (cx + 130, y), color=(0.25, 0.25, 0.25), width=0.8)
        y += 78.0
        cline("UML-диаграммы", "b", 26.0, y)
        y += 36.0
        cline("предметной области", "r", 17.0, y)
        y += 32.0
        cline("«Фреймворк для реализации", "b", 18.0, y)
        y += 26.0
        cline("ролевых компьютерных игр»", "b", 18.0, y)
        y += 64.0
        page.draw_line((cx - 90, y), (cx + 90, y), color=(0.45, 0.45, 0.45), width=0.5)
        y += 38.0
        cline("Диаграмма вариантов использования", "r", 13.5, y)
        y += 21.0
        cline("Текстовые спецификации вариантов использования", "r", 13.5, y)
        y += 21.0
        cline("Диаграмма классов", "r", 13.5, y)
        y += 21.0
        cline("Таблица трассировки классов", "r", 13.5, y)
        y += 21.0
        cline("Проверка сценария вызовами методов", "r", 13.5, y)
        y += 46.0
        cline("Отчёт по заданию 3", "i", 13.0, y)
        y += 70.0
        cline("Выполнил: Максимов Максим Максимович", "r", 13.5, y)
        y += 22.0
        cline("Группа ПИ-51", "r", 13.5, y)

        cline("2026", "r", 13.0, PH - 86.0)
        tw.write_text(page, color=TEXT_COLOR)

    # -------- заголовки --------
    def add_h1(self, text: str, _id: str | None = None):
        self.new_page("portrait")
        self._need_flow_break = False
        self.add_heading(text, 16.0, "b", "center", 0.0, 15.0, level=1)

    def add_heading(self, text: str, size: float, key: str, align: str,
                    before: float, after: float, level: int | None = None):
        self.ensure_flow()
        atoms = build_atoms([(text, key, size)])
        width = self.text_w
        lines = wrap_atoms(atoms, width, width)
        lh = size * 1.24
        total = len(lines) * lh
        before_eff = before if self.y > self.y0 + 0.5 else 0.0
        keep = 0.0
        if level in (2, 3):
            keep = 2.0 * BODY * LH
        if self.y + before_eff + total + keep > self.y1 + 0.05:
            self.new_page("portrait")
            before_eff = 0.0
        y = self.y + before_eff
        for line in lines:
            if align == "center":
                x = self.x0 + (width - line["w"]) / 2.0
            elif align == "right":
                x = self.x1 - line["w"]
            else:
                x = self.x0
            draw_atoms(self.tw, line["items"], x, y, lh)
            y += lh
        self.y = y + after
        if level in (1, 2):
            self.toc.append([level, text, self.page_no])

    # -------- абзацы --------
    def add_par(self, runs, *, left: float = 0.0, first: float = 0.0,
                align: str = "justify", before: float = 0.0, after: float = 4.0,
                lh: float = LH):
        self.ensure_flow()
        atoms = build_atoms(runs)
        if not atoms:
            return
        left_x = self.x0 + left
        width = self.text_w - left
        first_w = width - first
        lines = wrap_atoms(atoms, first_w, width)
        if not lines:
            return
        heights = [line["size"] * lh for line in lines]
        before_eff = before if self.y > self.y0 + 0.5 else 0.0
        y = self.y + before_eff
        if y + heights[0] > self.y1 + 0.05:
            self.new_page("portrait")
            y = self.y0
        elif len(lines) > 1 and y + heights[0] + heights[1] > self.y1 + 0.05:
            self.new_page("portrait")
            y = self.y0
        n = len(lines)
        for i, line in enumerate(lines):
            h = heights[i]
            if y + h > self.y1 + 0.05:
                self.new_page("portrait")
                y = self.y0
            w_line = first_w if i == 0 else width
            x_line = left_x + (first if i == 0 else 0.0)
            is_last = (i == n - 1)
            gap_extra = 0.0
            if align == "justify" and not is_last:
                extra = w_line - line["w"]
                gaps = len(line["items"]) - 1
                if gaps > 0 and 0.0 < extra <= 14.0 * gaps:
                    gap_extra = extra / gaps
            if align == "center":
                x_draw = x_line + (w_line - line["w"]) / 2.0
            elif align == "right":
                x_draw = x_line + (w_line - line["w"])
            else:
                x_draw = x_line
            draw_atoms(self.tw, line["items"], x_draw, y, h, gap_extra)
            y += h
        self.y = y + after

    # -------- таблицы --------
    @staticmethod
    def _layout_table(blk: dict, total_w: float) -> dict:
        cols = blk["cols"]
        n = len(cols)
        fr = [float(f) for f in blk["widths"]]
        s = sum(fr)
        fr = [f / s for f in fr]
        col_w = [total_w * f for f in fr]
        col_w[-1] = total_w - sum(col_w[:-1])
        fs = float(blk.get("font", 9.0))
        lh = fs * 1.24
        pad_x, pad_y = 3.2, 2.4
        align = blk.get("align") or ("c" + "l" * (n - 1))

        def layout_row(cells, header: bool):
            out = []
            max_lines = 1
            for ci, raw in enumerate(cells):
                txt = raw.replace("\n", " ")
                key = "b" if header else "r"
                runs = rich(txt, key=key, size=fs)
                atoms = build_atoms(runs)
                cw = col_w[ci] - 2 * pad_x
                lines = wrap_atoms(atoms, cw, cw) if atoms else []
                if header and align[ci] == "c":
                    lines2 = []
                    for ln in lines:
                        lines2.append(ln)
                    lines = lines2
                out.append({"lines": lines, "cw": col_w[ci]})
                max_lines = max(max_lines, len(lines) or 1)
            # одинаковая высота строки: по максимуму строк во всех ячейках
            h = max_lines * lh + 2 * pad_y
            return {"cells": out, "h": h, "lines": max_lines}

        header = layout_row(cols, True)
        rows = [layout_row(r, False) for r in blk["rows"]]
        cap_runs = rich(blk["caption"], "r", 11.5)
        cap_atoms = build_atoms(cap_runs)
        cap_lines = wrap_atoms(cap_atoms, total_w, total_w)
        return {"col_w": col_w, "fs": fs, "lh": lh, "pad_x": pad_x, "pad_y": pad_y,
                "align": align, "header": header, "rows": rows,
                "cap_lines": cap_lines, "cap_lh": 11.5 * 1.26}

    def _draw_table_row(self, row: dict, y: float, lay: dict, is_header: bool):
        col_w = lay["col_w"]
        fs, lh, pad_x = lay["fs"], lay["lh"], lay["pad_x"]
        x = self.x0
        for ci in range(len(col_w)):
            cw = col_w[ci]
            rect = pymupdf.Rect(x, y, x + cw, y + row["h"])
            if is_header:
                self.page.draw_rect(rect, color=None, fill=HEADER_FILL, width=0)
            x += cw
        x = self.x0
        for ci, cell in enumerate(row["cells"]):
            cw = col_w[ci]
            rect = pymupdf.Rect(x, y, x + cw, y + row["h"])
            self.page.draw_rect(rect, color=GRID_COLOR, fill=None, width=0.5)
            a = "c" if is_header else lay["align"][ci]
            ly = y + lay["pad_y"]
            for line in cell["lines"]:
                if a == "c":
                    lx = x + (cw - line["w"]) / 2.0
                elif a == "r":
                    lx = x + cw - pad_x - line["w"]
                else:
                    lx = x + pad_x
                draw_atoms(self.tw, line["items"], lx, ly, lh)
                ly += lh
            x += cw

    def add_table(self, blk: dict):
        self.ensure_flow()
        if self.kind != "portrait":
            raise RuntimeError("Таблицы рассчитаны только на портретную вёрстку")
        lay = self._layout_table(blk, self.text_w)
        header, rows = lay["header"], lay["rows"]
        cap_lh = lay["cap_lh"]
        cap_h = len(lay["cap_lines"]) * cap_lh
        header_h = header["h"]
        body_h = sum(r["h"] for r in rows)
        before_eff = 7.0 if self.y > self.y0 + 0.5 else 0.0
        fits_all = cap_h + 3.0 + header_h + body_h <= self.text_h - 4.0
        if fits_all:
            need = cap_h + 3.0 + header_h + body_h
        else:
            need = cap_h + 3.0 + header_h + (rows[0]["h"] if rows else 0.0)
        if self.y + before_eff + need > self.y1 + 0.05:
            self.new_page("portrait")
            before_eff = 0.0
        y = self.y + before_eff
        for line in lay["cap_lines"]:
            draw_atoms(self.tw, line["items"], self.x0, y, cap_lh)
            y += cap_lh
        y += 3.0
        self._draw_table_row(header, y, lay, True)
        y += header_h
        m = re.match(r"\s*Таблица\s+(\d+)", blk["caption"])
        tno = m.group(1) if m else None
        for row in rows:
            if y + row["h"] > self.y1 + 0.05:
                self.new_page("portrait")
                y = self.y0
                if tno:
                    cont = f"Продолжение таблицы {tno}"
                    clh = 11.0 * 1.25
                    cont_atoms = build_atoms([(cont, "b", 11.0)])
                    cont_lines = wrap_atoms(cont_atoms, self.text_w, self.text_w)
                    for cl in cont_lines:
                        draw_atoms(self.tw, cl["items"], self.x0, y, clh)
                        y += clh
                    y += 3.0
                self._draw_table_row(header, y, lay, True)
                y += header_h
            self._draw_table_row(row, y, lay, False)
            y += row["h"]
        self.y = y + 7.0

    # -------- листинги (код) --------
    def add_code(self, blk: dict):
        self.ensure_flow()
        cap = blk.get("caption")
        src = blk["lines"]
        cs = 7.9
        clh = cs * 1.28
        pad_x, pad_y = 5.0, 4.5
        max_w = self.text_w - 2 * pad_x
        disp: list[str] = []
        for ln in src:
            ln = ln.rstrip()
            if measure(ln, "c", cs) <= max_w:
                disp.append(ln)
                continue
            cur = ""
            for w0 in ln.split(" "):
                trial = (cur + " " + w0) if cur else w0
                if measure(trial, "c", cs) <= max_w:
                    cur = trial
                    continue
                if cur:
                    disp.append(cur)
                cur = w0
                while measure(cur, "c", cs) > max_w:
                    k = len(cur)
                    while k > 1 and measure(cur[:k], "c", cs) > max_w:
                        k -= 1
                    disp.append(cur[:k])
                    cur = cur[k:]
            if cur:
                disp.append(cur)
        cap_lh = 11.5 * 1.26
        cap_lines = []
        if cap:
            cap_lines = wrap_atoms(build_atoms(rich(cap, "r", 11.5)), self.text_w, self.text_w)
        cap_h = len(cap_lines) * cap_lh + (3.0 if cap_lines else 0.0)
        before_eff = 7.0 if self.y > self.y0 + 0.5 else 0.0
        first_n = min(len(disp), 3)
        if self.y + before_eff + cap_h + first_n * clh + 2 * pad_y > self.y1 + 0.05:
            self.new_page("portrait")
            before_eff = 0.0
        y = self.y + before_eff
        for line in cap_lines:
            draw_atoms(self.tw, line["items"], self.x0, y, cap_lh)
            y += cap_lh
        y += 3.0 if cap_lines else 0.0
        idx = 0
        n_all = len(disp)
        first_chunk = True
        while idx < n_all:
            avail = self.y1 - y
            n_fit = int((avail - 2 * pad_y) // clh)
            if n_fit < 1:
                self.new_page("portrait")
                y = self.y0
                continue
            n = min(n_fit, n_all - idx)
            box_h = n * clh + 2 * pad_y
            rect = pymupdf.Rect(self.x0, y, self.x1, y + box_h)
            self.page.draw_rect(rect, color=(0.70, 0.70, 0.70), fill=(0.953, 0.953, 0.953), width=0.5)
            base_off = pad_y + (clh - (ASC["c"] - DESC["c"]) * cs) / 2.0 + ASC["c"] * cs
            for j in range(n):
                self.tw.append((self.x0 + pad_x, y + base_off + j * clh),
                               disp[idx + j], font=FONTS["c"], fontsize=cs)
            y += box_h
            idx += n
            first_chunk = False
            if idx < n_all:
                self.new_page("portrait")
                y = self.y0
        self.y = y + 8.0

    # -------- рисунки --------
    def _caption_lines(self, caption: str, width: float):
        return wrap_atoms(build_atoms(rich(caption, "r", 11.5)), width, width)

    def add_image(self, key: str, caption: str, width_cm: float, landscape: bool):
        path = ASSETS / f"{key}.png"
        if not path.exists():
            raise FileNotFoundError(path)
        with Image.open(path) as im:
            iw, ih = im.size
        ratio = ih / iw
        self.new_page("landscape" if landscape else "portrait")
        self._need_flow_break = True
        avail_w, avail_h = self.text_w, self.text_h
        cap_lh = 11.5 * 1.32
        cap_lines = self._caption_lines(caption, avail_w)
        cap_h = len(cap_lines) * cap_lh
        gap = 9.0
        w = avail_w if width_cm <= 0 else min(width_cm * CM, avail_w)
        h = w * ratio
        max_h = avail_h - cap_h - gap
        if h > max_h:
            k = max_h / h
            w *= k
            h *= k
        total = h + gap + cap_h
        y = self.y0 + max(0.0, (avail_h - total) / 2.0)
        x = self.x0 + (avail_w - w) / 2.0
        self.page.insert_image(pymupdf.Rect(x, y, x + w, y + h), filename=str(path))
        y += h + gap
        for line in cap_lines:
            draw_atoms(self.tw, line["items"], self.x0 + (avail_w - line["w"]) / 2.0, y, cap_lh)
            y += cap_lh

    def add_figpage(self, items: list[dict], landscape: bool):
        self.new_page("landscape" if landscape else "portrait")
        self._need_flow_break = True
        avail_w, avail_h = self.text_w, self.text_h
        cap_lh = 11.5 * 1.32
        data = []
        for it in items:
            path = ASSETS / f"{it['key']}.png"
            if not path.exists():
                raise FileNotFoundError(path)
            with Image.open(path) as im:
                iw, ih = im.size
            ratio = ih / iw
            w = avail_w if it["width_cm"] <= 0 else min(it["width_cm"] * CM, avail_w)
            cap_lines = self._caption_lines(it["caption"], avail_w)
            data.append({"path": path, "w": w, "ratio": ratio, "cap": cap_lines})
        fixed = sum(len(d["cap"]) * cap_lh for d in data) + 6.0 * len(data) + 14.0 * (len(data) - 1)
        sum_h = sum(d["w"] * d["ratio"] for d in data)
        k = 1.0
        if sum_h + fixed > avail_h:
            k = max(0.2, (avail_h - fixed) / sum_h)
        total = sum_h * k + fixed
        y = self.y0 + max(0.0, (avail_h - total) / 2.0)
        for idx, d in enumerate(data):
            w = d["w"] * k
            h = w * d["ratio"]
            x = self.x0 + (avail_w - w) / 2.0
            self.page.insert_image(pymupdf.Rect(x, y, x + w, y + h), filename=str(d["path"]))
            y += h + 6.0
            for line in d["cap"]:
                draw_atoms(self.tw, line["items"], self.x0 + (avail_w - line["w"]) / 2.0, y, cap_lh)
                y += cap_lh
            if idx < len(data) - 1:
                y += 14.0

    # -------- диспетчер блоков --------
    def add_block(self, blk: dict):
        t = blk["t"]
        if t == "h1":
            self.add_h1(blk["text"], blk.get("id"))
        elif t == "h2":
            self.add_heading(blk["text"], 14.0, "b", "left", 15.0, 7.0, level=2)
        elif t == "h3":
            self.add_heading(blk["text"], 12.5, "b", "left", 11.0, 3.0, level=3)
        elif t == "p":
            self.add_par(rich(blk["text"]), first=0.0 if blk.get("ni") else IND, after=5.0)
        elif t == "field":
            runs = [(blk["label"] + " ", "b", BODY)] + rich(blk["text"])
            self.add_par(runs, first=0.0, after=3.0)
        elif t == "sub":
            self.add_par(rich(blk["text"]), left=24.0, first=0.0, after=2.5)
        elif t == "ext":
            runs = [(blk["num"] + " ", "b", BODY)] + rich(blk["text"])
            self.add_par(runs, left=24.0, first=0.0, before=4.0, after=2.5)
        elif t == "ul":
            for item in blk["items"]:
                self._add_list_item(item, bullet=True)
        elif t == "ol":
            for i, item in enumerate(blk["items"], start=1):
                self._add_list_item(item, num=f"{i}.")
        elif t == "table":
            self.add_table(blk)
        elif t == "code":
            self.add_code(blk)
        elif t == "image":
            self.add_image(blk["key"], blk["caption"], blk["width_cm"], blk["landscape"])
        elif t == "figpage":
            self.add_figpage(blk["items"], blk["landscape"])
        else:
            raise ValueError(f"Неизвестный тип блока: {t}")

    def _add_list_item(self, text: str, bullet: bool = False, num: str | None = None):
        """Пункт списка с висячим отступом: маркер/номер у левого края, текст с отступом 22pt."""
        self.ensure_flow()
        left = 22.0
        prefix = "•" if bullet else num
        p_atoms = build_atoms([(prefix, "r", BODY)])
        pw = p_atoms[0]["w"] + measure(" ", "r", BODY)
        atoms = build_atoms(rich(text))
        if not atoms:
            return
        width = self.text_w - left
        first_w = width + left - pw
        lines = wrap_atoms(atoms, first_w, width)
        heights = [line["size"] * LH for line in lines]
        before_eff = 0.0
        y = self.y + before_eff
        if y + heights[0] > self.y1 + 0.05:
            self.new_page("portrait")
            y = self.y0
        elif len(lines) > 1 and y + heights[0] + heights[1] > self.y1 + 0.05:
            self.new_page("portrait")
            y = self.y0
        n = len(lines)
        # маркер на первой строке
        span = ASC["r"] - DESC["r"]
        base = y + (heights[0] - span * BODY) / 2.0 + ASC["r"] * BODY
        self.tw.append((self.x0, base), prefix, font=FONTS["r"], fontsize=BODY)
        for i, line in enumerate(lines):
            h = heights[i]
            if y + h > self.y1 + 0.05:
                self.new_page("portrait")
                y = self.y0
            is_last = (i == n - 1)
            gap_extra = 0.0
            w_line = first_w if i == 0 else width
            if not is_last:
                extra = w_line - line["w"]
                gaps = len(line["items"]) - 1
                if gaps > 0 and 0.0 < extra <= 14.0 * gaps:
                    gap_extra = extra / gaps
            x_draw = self.x0 + (pw if i == 0 else left)
            draw_atoms(self.tw, line["items"], x_draw, y, h, gap_extra)
            y += h
        self.y = y + 2.5

    # -------- содержание и завершение --------
    def draw_toc(self) -> float:
        self.flush()
        page = self.doc[self.toc_page_index]
        tw = pymupdf.TextWriter(page.rect)
        x0, x1 = M_L, PW - M_R
        size = 16.0
        title = "Содержание"
        ty = M_T + 8.0
        tw.append(((PW - measure(title, "b", size)) / 2.0, ty + 16.0 * 0.95), title,
                  font=FONTS["b"], fontsize=size)
        y = ty + 16.0 * 1.24 + 18.0
        es = 12.5
        lh = es * 1.32
        for level, text, pno in self.toc:
            fk = "b" if level == 1 else "r"
            left = x0 + (0.0 if level == 1 else 22.0)
            before = 7.0 if level == 1 else 1.5
            if y > ty + 45.0:
                y += before
            atoms = build_atoms([(text, fk, es)])
            maxw = x1 - 40.0 - left
            lines = wrap_atoms(atoms, maxw, maxw)
            for i, line in enumerate(lines):
                draw_atoms(tw, line["items"], left, y, lh)
                if i == len(lines) - 1:
                    label = str(pno)
                    pw = measure(label, "r", es)
                    dots_start = left + line["w"] + 4.0
                    dots_end = x1 - pw - 4.0
                    dot_w = measure(".", "r", es)
                    nd = int(max(0.0, dots_end - dots_start) / dot_w)
                    span = ASC["r"] - DESC["r"]
                    base = y + (lh - span * es) / 2.0 + ASC["r"] * es
                    if nd > 0:
                        tw.append((dots_start, base), "." * nd, font=FONTS["r"], fontsize=es)
                    tw.append((x1 - pw, base), label, font=FONTS["r"], fontsize=es)
                y += lh
        tw.write_text(page, color=TEXT_COLOR)
        return y

    def finish(self):
        self.flush()


# ============================================================================
#                           DOCX-рендерер
# ============================================================================
def build_docx(blocks: list[dict], toc_entries: list[list] | None = None):
    from docx import Document
    from docx.enum.section import WD_ORIENT, WD_SECTION
    from docx.enum.table import WD_ALIGN_VERTICAL, WD_TABLE_ALIGNMENT
    from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_TAB_ALIGNMENT, WD_TAB_LEADER
    from docx.oxml import OxmlElement
    from docx.oxml.ns import qn
    from docx.shared import Cm, Pt, RGBColor

    TNR = "Times New Roman"
    BODY_PT = 13.0
    PAGE_W, PAGE_H = 21.0, 29.7
    MAR_L, MAR_R, MAR_T, MAR_B = 2.5, 1.5, 2.0, 2.0
    TEXT_W_CM = PAGE_W - MAR_L - MAR_R
    BLACK = RGBColor(0x11, 0x11, 0x11)

    doc = Document()

    # ---------- вспомогательные ----------
    def set_rfonts(rpr, name):
        rf = rpr.find(qn("w:rFonts"))
        if rf is None:
            rf = OxmlElement("w:rFonts")
            rpr.insert(0, rf)
        for a in ("w:ascii", "w:hAnsi", "w:eastAsia", "w:cs"):
            rf.set(qn(a), name)
        for a in ("w:asciiTheme", "w:hAnsiTheme", "w:eastAsiaTheme", "w:cstheme"):
            if rf.get(qn(a)) is not None:
                del rf.attrib[qn(a)]

    def style_font(style, name, size, bold=None, italic=None, color=BLACK):
        style.font.name = name
        style.font.size = Pt(size)
        if bold is not None:
            style.font.bold = bold
        if italic is not None:
            style.font.italic = italic
        style.font.color.rgb = color
        rpr = style.element.get_or_add_rPr()
        set_rfonts(rpr, name)

    def run_font(run, name=TNR, size=BODY_PT, bold=None, italic=None, color=BLACK):
        run.font.name = name
        run.font.size = Pt(size)
        if bold is not None:
            run.bold = bold
        if italic is not None:
            run.italic = italic
        run.font.color.rgb = color
        set_rfonts(run._r.get_or_add_rPr(), name)

    def add_rich(par, text, size=BODY_PT, bold=False, italic=False, color=BLACK):
        for part, is_b in split_bold(text):
            r = par.add_run(part)
            run_font(r, TNR, size, bold or is_b, italic, color)
        return par

    def pf(par, align="justify", left=0.0, first=0.0, before=0.0, after=3.0,
           spacing=1.35, keep_next=False):
        fmt = par.paragraph_format
        fmt.alignment = {"justify": WD_ALIGN_PARAGRAPH.JUSTIFY,
                         "left": WD_ALIGN_PARAGRAPH.LEFT,
                         "center": WD_ALIGN_PARAGRAPH.CENTER,
                         "right": WD_ALIGN_PARAGRAPH.RIGHT}[align]
        fmt.left_indent = Cm(left)
        fmt.first_line_indent = Cm(first)
        fmt.space_before = Pt(before)
        fmt.space_after = Pt(after)
        fmt.line_spacing = spacing
        fmt.keep_with_next = keep_next
        return par

    # ---------- стили ----------
    st = doc.styles["Normal"]
    style_font(st, TNR, BODY_PT)
    st.paragraph_format.line_spacing = 1.35
    st.paragraph_format.space_after = Pt(3)
    st.paragraph_format.space_before = Pt(0)
    # язык русский для стилей (переносы и проверка орфографии)
    rpr = st.element.get_or_add_rPr()
    lang = OxmlElement("w:lang")
    lang.set(qn("w:val"), "ru-RU")
    lang.set(qn("w:eastAsia"), "ru-RU")
    lang.set(qn("w:bidi"), "ar-SA")
    rpr.append(lang)

    hcfg = {
        "Heading 1": dict(size=16.0, align="center", before=0.0, after=15.0),
        "Heading 2": dict(size=14.0, align="left", before=15.0, after=7.0),
        "Heading 3": dict(size=12.5, align="left", before=11.0, after=3.0),
    }
    for name, cfg in hcfg.items():
        hs = doc.styles[name]
        style_font(hs, TNR, cfg["size"], bold=True, italic=False, color=BLACK)
        hf = hs.paragraph_format
        hf.alignment = {"center": WD_ALIGN_PARAGRAPH.CENTER,
                        "left": WD_ALIGN_PARAGRAPH.LEFT}[cfg["align"]]
        hf.space_before = Pt(cfg["before"])
        hf.space_after = Pt(cfg["after"])
        hf.line_spacing = 1.15
        hf.keep_with_next = True
        hf.first_line_indent = Cm(0)
        hf.left_indent = Cm(0)

    # ---------- секции и колонтитулы ----------
    def configure_section(sec, landscape: bool):
        if landscape:
            sec.orientation = WD_ORIENT.LANDSCAPE
            sec.page_width, sec.page_height = Cm(PAGE_H), Cm(PAGE_W)
        else:
            sec.orientation = WD_ORIENT.PORTRAIT
            sec.page_width, sec.page_height = Cm(PAGE_W), Cm(PAGE_H)
        sec.left_margin = Cm(MAR_L)
        sec.right_margin = Cm(MAR_R)
        sec.top_margin = Cm(MAR_T)
        sec.bottom_margin = Cm(MAR_B)
        sec.footer_distance = Cm(1.0)
        sec.header_distance = Cm(1.0)
        sec.different_first_page_header_footer = False

    sec0 = doc.sections[0]
    configure_section(sec0, False)
    sec0.different_first_page_header_footer = True

    def add_field(par, instr, placeholder="1"):
        def fld(kind):
            r = par.add_run()
            el = OxmlElement("w:fldChar")
            el.set(qn("w:fldCharType"), kind)
            if kind == "begin":
                el.set(qn("w:dirty"), "true")
            r._r.append(el)
            return r
        fld("begin")
        r = par.add_run()
        it = OxmlElement("w:instrText")
        it.set(qn("xml:space"), "preserve")
        it.text = f" {instr} "
        r._r.append(it)
        fld("separate")
        rt = par.add_run(placeholder)
        fld("end")
        return rt

    fpar = sec0.footer.paragraphs[0]
    fpar.alignment = WD_ALIGN_PARAGRAPH.CENTER
    r1 = fpar.add_run("— ")
    run_font(r1, TNR, 10.5, color=RGBColor(0x55, 0x55, 0x55))
    rt = add_field(fpar, "PAGE", "2")
    run_font(rt, TNR, 10.5, color=RGBColor(0x55, 0x55, 0x55))
    r2 = fpar.add_run(" —")
    run_font(r2, TNR, 10.5, color=RGBColor(0x55, 0x55, 0x55))

    # ---------- титульный лист ----------
    def title_line(text, size, bold=False, italic=False, before=0.0, after=0.0):
        par = doc.add_paragraph()
        pf(par, "center", before=before, after=after, spacing=1.15)
        add_rich(par, text, size=size, bold=bold, italic=italic)
        return par

    title_line("ЗАДАНИЕ 3", 13.0, bold=True, before=100.0, after=110.0)
    title_line("UML-диаграммы", 26.0, bold=True, after=10.0)
    title_line("предметной области", 17.0, after=8.0)
    title_line("«Фреймворк для реализации", 18.0, bold=True, after=2.0)
    title_line("ролевых компьютерных игр»", 18.0, bold=True, after=70.0)
    for s in ("Диаграмма вариантов использования", "Текстовые спецификации вариантов использования",
              "Диаграмма классов", "Таблица трассировки классов",
              "Проверка сценария вызовами методов"):
        title_line(s, 13.5, after=3.0)
    title_line("Отчёт по заданию 3", 13.0, italic=True, before=38.0, after=0.0)
    title_line("Выполнил: Максимов Максим Максимович", 13.5, before=60.0, after=2.0)
    title_line("Группа ПИ-51", 13.5, after=0.0)
    title_line("2026", 13.0, before=50.0)

    # ---------- содержание (поле TOC с кэшированными строками) ----------
    toc_title = doc.add_paragraph()
    toc_title.paragraph_format.page_break_before = True
    pf(toc_title, "center", before=6.0, after=16.0, spacing=1.15, keep_next=True)
    add_rich(toc_title, "Содержание", size=16.0, bold=True)

    entries = toc_entries or []
    if not entries:
        for blk in blocks:
            if blk["t"] in ("h1", "h2"):
                entries.append([int(blk["t"][1]), blk["text"], ""])
    if entries:
        TAB_POS = Cm(TEXT_W_CM)
        first_par = None
        for idx, (level, text, pno) in enumerate(entries):
            par = doc.add_paragraph()
            pf(par, "left", left=0.0 if level == 1 else 0.6,
               after=2.0 if level == 1 else 0.0, spacing=1.25)
            par.paragraph_format.space_before = Pt(6.0 if level == 1 else 0.0)
            ts = par.paragraph_format.tab_stops
            ts.add_tab_stop(TAB_POS, WD_TAB_ALIGNMENT.RIGHT, WD_TAB_LEADER.DOTS)
            if idx == 0:
                first_par = par
                r = par.add_run()
                fc = OxmlElement("w:fldChar")
                fc.set(qn("w:fldCharType"), "begin")
                fc.set(qn("w:dirty"), "true")
                r._r.append(fc)
                r = par.add_run()
                it = OxmlElement("w:instrText")
                it.set(qn("xml:space"), "preserve")
                it.text = ' TOC \\o "1-2" \\h \\z \\u '
                r._r.append(it)
                r = par.add_run()
                fc = OxmlElement("w:fldChar")
                fc.set(qn("w:fldCharType"), "separate")
                r._r.append(fc)
            r = par.add_run(text)
            run_font(r, TNR, 12.5, bold=(level == 1))
            r = par.add_run("\t" + str(pno))
            run_font(r, TNR, 12.5, bold=False)
            if idx == len(entries) - 1:
                r = par.add_run()
                fc = OxmlElement("w:fldChar")
                fc.set(qn("w:fldCharType"), "end")
                r._r.append(fc)

    # обновление полей при открытии в Word
    settings = doc.settings.element
    uf = settings.find(qn("w:updateFields"))
    if uf is None:
        uf = OxmlElement("w:updateFields")
        settings.append(uf)
    uf.set(qn("w:val"), "true")

    # ---------- состояние секций ----------
    class State:
        def __init__(self):
            self.landscape = False
            self.page_has_content = True
            self.sections = [sec0]

        def ensure(self, landscape: bool):
            if landscape != self.landscape:
                sec = doc.add_section(WD_SECTION.NEW_PAGE)
                configure_section(sec, landscape)
                self.sections.append(sec)
                self.landscape = landscape
                self.page_has_content = False

        def break_if_needed(self):
            if self.page_has_content:
                doc.add_page_break()
                self.page_has_content = False

    state = State()

    def shade(cell, fill):
        tcpr = cell._tc.get_or_add_tcPr()
        shd = OxmlElement("w:shd")
        shd.set(qn("w:val"), "clear")
        shd.set(qn("w:color"), "auto")
        shd.set(qn("w:fill"), fill)
        tcpr.append(shd)

    def cell_text(cell, text, size, bold=False, align="left"):
        cell.vertical_alignment = WD_ALIGN_VERTICAL.TOP
        par = cell.paragraphs[0]
        fmt = par.paragraph_format
        fmt.alignment = {"left": WD_ALIGN_PARAGRAPH.LEFT, "l": WD_ALIGN_PARAGRAPH.LEFT,
                         "center": WD_ALIGN_PARAGRAPH.CENTER, "c": WD_ALIGN_PARAGRAPH.CENTER,
                         "right": WD_ALIGN_PARAGRAPH.RIGHT, "r": WD_ALIGN_PARAGRAPH.RIGHT}[align]
        fmt.space_before = Pt(1.5)
        fmt.space_after = Pt(1.5)
        fmt.line_spacing = 1.08
        fmt.first_line_indent = Cm(0)
        add_rich(par, text, size=size, bold=bold)

    def add_table_docx(blk):
        cols, rows = blk["cols"], blk["rows"]
        n = len(cols)
        fr = [float(f) for f in blk["widths"]]
        s = sum(fr)
        widths = [TEXT_W_CM * f / s for f in fr]
        fs = float(blk.get("font", 9.0))
        align = blk.get("align") or ("c" + "l" * (n - 1))

        cap = doc.add_paragraph()
        pf(cap, "left", before=7.0, after=2.5, spacing=1.2, keep_next=True)
        add_rich(cap, blk["caption"], size=11.5)

        tbl = doc.add_table(rows=1 + len(rows), cols=n)
        tbl.style = "Table Grid"
        tbl.alignment = WD_TABLE_ALIGNMENT.CENTER
        tbl.autofit = False
        tblpr = tbl._tbl.tblPr
        layout = OxmlElement("w:tblLayout")
        layout.set(qn("w:type"), "fixed")
        tblpr.append(layout)
        # минимальные внутренние отступы ячеек
        mar = OxmlElement("w:tblCellMar")
        for side, v in (("top", 30), ("left", 55), ("bottom", 30), ("right", 55)):
            el = OxmlElement(f"w:{side}")
            el.set(qn("w:w"), str(v))
            el.set(qn("w:type"), "dxa")
            mar.append(el)
        tblpr.append(mar)
        for i, w in enumerate(widths):
            tbl.columns[i].width = Cm(w)

        def fill_row(tr, values, header: bool):
            trpr = tr._tr.get_or_add_trPr()
            cs = OxmlElement("w:cantSplit")
            trpr.append(cs)
            if header:
                th = OxmlElement("w:tblHeader")
                trpr.append(th)
            for ci in range(n):
                cell = tr.cells[ci]
                cell.width = Cm(widths[ci])
                if header:
                    shade(cell, "DCE6F1")
                cell_text(cell, values[ci].replace("\n", " "), fs,
                          bold=header, align="center" if header else align[ci])

        fill_row(tbl.rows[0], cols, True)
        for ri, row in enumerate(rows, start=1):
            fill_row(tbl.rows[ri], row, False)
        # небольшой отступ после таблицы
        after = doc.add_paragraph()
        pf(after, "left", before=0.0, after=0.0, spacing=1.0)
        after.paragraph_format.space_after = Pt(2.0)
        r = after.add_run("")
        run_font(r, TNR, 4.0)

    def add_code_docx(blk):
        if blk.get("caption"):
            cap = doc.add_paragraph()
            pf(cap, "left", before=7.0, after=2.5, spacing=1.2, keep_next=True)
            add_rich(cap, blk["caption"], size=11.5)
        tbl = doc.add_table(rows=1, cols=1)
        tbl.style = "Table Grid"
        tbl.alignment = WD_TABLE_ALIGNMENT.CENTER
        tbl.autofit = False
        tbl.columns[0].width = Cm(TEXT_W_CM)
        cell = tbl.rows[0].cells[0]
        cell.width = Cm(TEXT_W_CM)
        shade(cell, "F2F2F2")
        first = True
        for ln in blk["lines"]:
            par = cell.paragraphs[0] if first else cell.add_paragraph()
            first = False
            fmt = par.paragraph_format
            fmt.space_before = Pt(0)
            fmt.space_after = Pt(0)
            fmt.line_spacing = 1.0
            fmt.first_line_indent = Cm(0)
            fmt.alignment = WD_ALIGN_PARAGRAPH.LEFT
            r = par.add_run(ln if ln else " ")
            run_font(r, "Consolas", 8.0)
        after = doc.add_paragraph()
        pf(after, "left", before=0.0, after=0.0, spacing=1.0)
        r = after.add_run("")
        run_font(r, TNR, 4.0)

    def add_picture_docx(path: Path, caption: str, width_cm: float, avail_w_cm: float):
        with Image.open(path) as im:
            iw, ih = im.size
        ratio = ih / iw
        wcm = avail_w_cm if width_cm <= 0 else min(width_cm, avail_w_cm)
        par = doc.add_paragraph()
        pf(par, "center", before=0.0, after=4.0, spacing=1.0, keep_next=True)
        run = par.add_run()
        run.add_picture(str(path), width=Cm(wcm))
        cap = doc.add_paragraph()
        pf(cap, "center", before=0.0, after=8.0, spacing=1.15)
        add_rich(cap, caption, size=11.5)

    def add_figure(blk, state: State):
        key = blk["key"]
        landscape = bool(blk["landscape"])
        state.ensure(landscape)
        state.break_if_needed()
        avail = PAGE_W - MAR_L - MAR_R if landscape else TEXT_W_CM
        add_picture_docx(ASSETS / f"{key}.png", blk["caption"], blk["width_cm"], avail)
        state.page_has_content = True

    def add_figpage_docx(blk, state: State):
        landscape = bool(blk["landscape"])
        state.ensure(landscape)
        state.break_if_needed()
        avail = PAGE_W - MAR_L - MAR_R if landscape else TEXT_W_CM
        for it in blk["items"]:
            add_picture_docx(ASSETS / f"{it['key']}.png", it["caption"], it["width_cm"], avail)
        state.page_has_content = True

    def add_list_item_docx(text, prefix):
        par = doc.add_paragraph()
        pf(par, "justify", left=1.0, first=-1.0, after=2.5, spacing=1.35)
        par.paragraph_format.tab_stops.add_tab_stop(Cm(1.0), WD_TAB_ALIGNMENT.LEFT)
        r = par.add_run(prefix + "\t")
        run_font(r, TNR, BODY_PT)
        add_rich(par, text, size=BODY_PT)

    # ---------- проход по блокам ----------
    for blk in blocks:
        t = blk["t"]
        if t in ("h1", "h2", "h3"):
            state.ensure(False)
            lvl = int(t[1])
            par = doc.add_paragraph(style=f"Heading {lvl}")
            add_rich(par, blk["text"], size={1: 16.0, 2: 14.0, 3: 12.5}[lvl], bold=True)
            if lvl == 1:
                par.paragraph_format.page_break_before = True
            state.page_has_content = True
        elif t == "p":
            state.ensure(False)
            par = doc.add_paragraph()
            pf(par, "justify", first=0.0 if blk.get("ni") else 0.85, after=5.0)
            add_rich(par, blk["text"])
            state.page_has_content = True
        elif t == "field":
            state.ensure(False)
            par = doc.add_paragraph()
            pf(par, "justify", first=0.0, after=3.0)
            r = par.add_run(blk["label"] + " ")
            run_font(r, TNR, BODY_PT, bold=True)
            add_rich(par, blk["text"])
            state.page_has_content = True
        elif t == "sub":
            state.ensure(False)
            par = doc.add_paragraph()
            pf(par, "justify", left=0.85, first=0.0, after=2.5)
            add_rich(par, blk["text"])
            state.page_has_content = True
        elif t == "ext":
            state.ensure(False)
            par = doc.add_paragraph()
            pf(par, "justify", left=0.85, first=0.0, before=3.0, after=2.5)
            r = par.add_run(blk["num"] + " ")
            run_font(r, TNR, BODY_PT, bold=True)
            add_rich(par, blk["text"])
            state.page_has_content = True
        elif t == "ul":
            state.ensure(False)
            for item in blk["items"]:
                add_list_item_docx(item, "•")
            state.page_has_content = True
        elif t == "ol":
            state.ensure(False)
            for i, item in enumerate(blk["items"], start=1):
                add_list_item_docx(item, f"{i}.")
            state.page_has_content = True
        elif t == "table":
            state.ensure(False)
            add_table_docx(blk)
            state.page_has_content = True
        elif t == "code":
            state.ensure(False)
            add_code_docx(blk)
            state.page_has_content = True
        elif t == "image":
            add_figure(blk, state)
        elif t == "figpage":
            add_figpage_docx(blk, state)
        else:
            raise ValueError(f"Неизвестный тип блока: {t}")

    # у всех секций после титульной колонтитул на первой странице не скрываем
    for sec in doc.sections[1:]:
        sec.different_first_page_header_footer = False

    cp = doc.core_properties
    cp.title = DOC_TITLE
    cp.subject = "Диаграмма вариантов использования, спецификации, диаграмма классов, трассировка, проверка сценарием"
    cp.author = "Максимов Максим Максимович (ПИ-51)"
    cp.comments = ""

    doc.save(str(OUT_DOCX))
    return len(doc.sections)


# ============================================================================
#                           Проверка и сборка
# ============================================================================
def check_blocks(blocks: list[dict]):
    """Контрольные проверки содержания перед рендером."""
    problems = []
    for bi, blk in enumerate(blocks):
        if blk["t"] == "table":
            cap = blk["caption"]
            for ri, row in enumerate(blk["rows"]):
                if len(row) != len(blk["cols"]):
                    problems.append(f"Таблица «{cap[:40]}», строка {ri}: {len(row)} ячеек вместо {len(blk['cols'])}")
            if abs(sum(blk["widths"]) - 1.0) > 0.02:
                problems.append(f"Таблица «{cap[:40]}»: сумма долей ширины {sum(blk['widths']):.3f}")
            if "Трассировка" in cap:
                for row in blk["rows"]:
                    resp = row[2]
                    if re.search(r"(?<![А-Яа-яЁё])и(?![А-Яа-яЁё])", resp):
                        problems.append(f"Трассировка, {row[0]}: союз «и» в ответственности")
                    if resp.count(".") != 1 or not resp.endswith("."):
                        problems.append(f"Трассировка, {row[0]}: не одно предложение")
        elif blk["t"] in ("image",):
            if not (ASSETS / f"{blk['key']}.png").exists():
                problems.append(f"Нет файла рисунка {blk['key']}.png")
        elif blk["t"] == "figpage":
            for it in blk["items"]:
                if not (ASSETS / f"{it['key']}.png").exists():
                    problems.append(f"Нет файла рисунка {it['key']}.png")
    # все ли рисунки и таблицы идут по порядку номеров
    fig_nums, tab_nums = [], []
    for blk in blocks:
        if blk["t"] == "image":
            m = re.match(r"Рисунок\s+(\d+)", blk["caption"])
            fig_nums.append(int(m.group(1)) if m else -1)
        elif blk["t"] == "figpage":
            for it in blk["items"]:
                m = re.match(r"Рисунок\s+(\d+)", it["caption"])
                fig_nums.append(int(m.group(1)) if m else -1)
        elif blk["t"] == "table":
            m = re.match(r"Таблица\s+(\d+)", blk["caption"])
            tab_nums.append(int(m.group(1)) if m else -1)
    if fig_nums != list(range(1, len(fig_nums) + 1)):
        problems.append(f"Нумерация рисунков сбита: {fig_nums}")
    if tab_nums != list(range(1, len(tab_nums) + 1)):
        problems.append(f"Нумерация таблиц сбита: {tab_nums}")
    return problems, len(fig_nums), len(tab_nums)


def assemble_blocks() -> list[dict]:
    blocks: list[dict] = []
    blocks += report_part1.part1()
    blocks += report_part2.part2()
    blocks += report_part3.part3()
    blocks += report_part4.part4()
    return blocks


def build_pdf(blocks: list[dict]):
    t0 = time.time()
    doc = pymupdf.open()
    b = PdfBuilder(doc)
    b.title_page()
    b.new_page("portrait", footer=True)        # страница 2 — содержание
    for blk in blocks:
        b.add_block(blk)
    b.finish()
    y_end = b.draw_toc()
    if y_end > b.y1 + 0.5:
        print(f"  ВНИМАНИЕ: содержание не помещается на одну страницу (низ {y_end:.1f} > {b.y1:.1f})")
    doc.set_toc([[int(lvl), text, int(pno)] for lvl, text, pno in b.toc])
    doc.set_metadata({
        "title": DOC_TITLE,
        "subject": "Диаграмма вариантов использования, спецификации UC, диаграмма классов, трассировка, проверка сценарием",
        "author": "Максимов Максим Максимович (ПИ-51)",
        "keywords": "UML, варианты использования, диаграмма классов, трассировка, игровой мир",
        "creator": "build_report.py (PyMuPDF)",
        "producer": "PyMuPDF",
    })
    try:
        doc.subset_fonts()
    except Exception as e:  # не критично
        print("  subset_fonts:", e)
    doc.save(str(OUT_PDF), garbage=3, deflate=True)
    info = {
        "pages": doc.page_count,
        "toc": list(b.toc),
        "landscape_pages": [i + 1 for i, p in enumerate(doc) if p.rect.width > p.rect.height],
        "size_kb": OUT_PDF.stat().st_size // 1024,
        "sec": round(time.time() - t0, 1),
    }
    doc.close()
    return info


def main():
    args = [a.lower() for a in sys.argv[1:]]
    do_pdf = not args or "pdf" in args
    do_docx = not args or "docx" in args
    blocks = assemble_blocks()
    problems, n_fig, n_tab = check_blocks(blocks)
    print(f"Блоков: {len(blocks)}; рисунков: {n_fig}; таблиц: {n_tab}")
    if problems:
        print("ПРОБЛЕМЫ:")
        for p_ in problems:
            print("  -", p_)
    else:
        print("Проверки содержания пройдены.")

    info = None
    toc_for_docx = None
    if do_pdf:
        info = build_pdf(blocks)
        print(f"PDF: {OUT_PDF.name}: страниц {info['pages']}, {info['size_kb']} КБ, "
              f"{info['sec']} с; альбомных страниц: {len(info['landscape_pages'])}")
        print("  Содержание:")
        for lvl, text, pno in info["toc"]:
            print(f"   {'  ' * (lvl - 1)}{text} .... {pno}")
        toc_for_docx = info["toc"]
    if do_docx and toc_for_docx is None and OUT_PDF.exists():
        try:
            src = pymupdf.open(str(OUT_PDF))
            toc_for_docx = [list(e) for e in src.get_toc()]
            src.close()
        except Exception as e:  # номера страниц будут проставлены Word при обновлении поля
            print("  не удалось прочитать закладки PDF:", e)
    if do_docx:
        n_sec = build_docx(blocks, toc_for_docx)
        print(f"DOCX: {OUT_DOCX.name}: секций {n_sec}, {OUT_DOCX.stat().st_size // 1024} КБ")


if __name__ == "__main__":
    main()
