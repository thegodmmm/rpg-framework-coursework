# -*- coding: utf-8 -*-
"""Отчёт по лабораторной работе 2 (PDF + DOCX): короткий, по пунктам раздела «Что сдавать».

Запуск: python -X utf8 scripts/build_report.py
"""
from __future__ import annotations

import os
import re
import sys
from pathlib import Path

import pymupdf
from PIL import Image

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))

FONT_DIR = Path(r"C:\Windows\Fonts")
FONTS = {
    "r": pymupdf.Font(fontfile=str(FONT_DIR / "times.ttf")),
    "b": pymupdf.Font(fontfile=str(FONT_DIR / "timesbd.ttf")),
    "i": pymupdf.Font(fontfile=str(FONT_DIR / "timesi.ttf")),
    "c": pymupdf.Font(fontfile=str(FONT_DIR / "consola.ttf")),
}
ASC = {k: f.ascender for k, f in FONTS.items()}
DESC = {k: f.descender for k, f in FONTS.items()}

PW, PH = 595.28, 841.89
M_L, M_R, M_T, M_B = 70.9, 42.5, 56.7, 56.7
CM = 72.0 / 2.54
BODY = 13.0
LH = 1.36
IND = 24.0
TEXT_COLOR = (0.07, 0.07, 0.07)
GRID = (0.38, 0.38, 0.38)
HEAD_FILL = (0.862, 0.902, 0.957)
CODE_FILL = (0.953, 0.953, 0.953)

AUTHOR = "Максимов Максим Максимович"
GROUP = "ПИ-51"
OUT_PDF = ROOT / "docs" / "Отчёт_ЛР2.pdf"
OUT_DOCX = ROOT / "docs" / "Отчёт_ЛР2.docx"

OUTPUT_TXT = ROOT / "docs" / "output.txt"


# ============================================================================
#                         Текст отчёта (блочная модель)
# ============================================================================
def read_output() -> list[str]:
    return OUTPUT_TXT.read_text(encoding="utf-8-sig").replace("\r\n", "\n").rstrip("\n").split("\n")


def blocks() -> list[dict]:
    b: list[dict] = []
    b += [
        {"t": "h2", "text": "1. Тема проекта и выбранные классы"},
        {"t": "p", "text": "Тема курсового проекта — «Фреймворк для реализации ролевых компьютерных игр». "
                           "Для лабораторной работы выбраны четыре класса: `Property`, `EntityType`, `Item`, "
                           "`Inventory`."},
        {"t": "table", "caption": "Таблица 1 — Классы, их ответственность, поля и методы",
         "cols": ["Класс", "Ответственность одним предложением", "Поля", "Методы"],
         "widths": [0.14, 0.30, 0.24, 0.32], "align": "llll", "font": 8.4,
         "rows": [
             ["Property", "Хранит описание свойства типа сущности с границами допустимых значений.",
              "m_name, m_unit, m_defaultValue, m_minimum, m_maximum", "GetName, GetUnit, GetDefaultValue, "
              "GetMinimum, GetMaximum, IsInRange"],
             ["EntityType", "Описывает тип сущности и владеет его свойствами.",
              "m_name, m_kind, m_propertyCount, m_properties", "GetName, GetKind, AddProperty, "
              "GetPropertyCount, FindProperty, MakeDefaultValue"],
             ["Item", "Описывает предмет мира с весом, прочностью и состоянием «сломан».",
              "m_name, m_weight, m_strength, m_strengthLimit, m_broken", "GetName, GetWeight, GetStrength, "
              "GetStrengthLimit, IsBroken, TakeFrom, Wear, Repair, GetStatus"],
             ["Inventory", "Хранит ссылки на предметы персонажа и следит за вместимостью.",
              "m_capacity, m_itemCount, m_items", "GetCapacity, GetItemCount, GetTotalWeight, CanPut, Put, "
              "Take, GetContents"],
         ]},
        {"t": "h2", "text": "2. Проверяемые правила предметной области (задание 2)"},
        {"t": "table", "caption": "Таблица 2 — Правила предметной области и место проверки",
         "cols": ["Правило задания 2", "Где проверяется"],
         "widths": [0.55, 0.45], "align": "ll", "font": 9.0,
         "rows": [
             ["Правило 2: суммарный вес предметов в инвентаре не больше вместимости.",
              "Inventory::CanPut, Inventory::Put, Item::TakeFrom"],
             ["Правило 3: сломанный предмет нельзя использовать (взять).", "Item::TakeFrom"],
             ["Правило 5: при нулевой прочности предмет переходит в состояние «сломан» (и обратно после ремонта).",
              "Item::Wear, Item::Repair"],
             ["Значение свойства находится в диапазоне [минимум, максимум]; максимум не меньше минимума.",
              "Property (конструктор), Property::IsInRange, EntityType::MakeDefaultValue"],
             ["Вес предмета не отрицательный; предел прочности больше нуля.", "Item (конструктор)"],
         ]},
        {"t": "p", "text": "При нарушении правила метод отказывает в действии (возвращает false и печатает "
                           "сообщение «[Отказ]»), конструктор исправляет некорректные значения и печатает "
                           "«[Ошибка]». Исключения по условию работы не используются."},
        {"t": "h2", "text": "3. Композиция и агрегация"},
        {"t": "p", "text": "**Композиция — EntityType → Property.** Свойства являются частями типа сущности: "
                           "объекты Property создаются внутри EntityType (в AddProperty) и удаляются в его "
                           "деструкторе. Вопрос «если уничтожить целое, должен ли исчезнуть объект?» даёт ответ "
                           "«да»: тип без свойств не описан, свойство без типа не имеет смысла."},
        {"t": "p", "text": "**Агрегация — Inventory → Item.** Инвентарь хранит указатели на предметы "
                           "(Item* m_items[]), которые создаются снаружи и передаются в Put. Инвентарь не "
                           "создаёт и не удаляет предметы: в деструкторе Inventory предметы не трогаются. Ответ "
                           "на вопрос — «нет»: предмет существует без инвентаря (лежит в локации, переносится "
                           "в другой инвентарь)."},
        {"t": "h2", "text": "4. Фрагменты main.cpp"},
        {"t": "p", "text": "**Статическая инициализация.**", "ni": True},
        {"t": "code", "caption": "Листинг 1 — объекты в автоматической памяти", "lines": [
            "Inventory bag(10.0);          // локальный объект в стеке",
            "Item sword(\"меч\", 6.0, 5.0);   // локальный объект в стеке",
            "bag.Put(&sword);",
        ]},
        {"t": "p", "text": "Объекты создаются в стеке при входе в блок DemoRules и уничтожаются компилятором при "
                           "выходе из него в порядке, обратном созданию (сначала Inventory, затем Item).", "ni": True},
        {"t": "p", "text": "**Динамическая инициализация (new/delete).**", "ni": True},
        {"t": "code", "caption": "Листинг 2 — объекты в куче", "lines": [
            "Inventory* bag = new Inventory(10.0);",
            "Item* sword = new Item(\"меч\", 6.0, 5.0);",
            "bag->Put(sword);",
            "bag->Take(sword);",
            "sword->Wear(2.0);",
            "delete bag;     bag = nullptr;",
            "delete sword;   sword = nullptr;",
        ]},
        {"t": "p", "text": "Объекты размещаются в куче оператором new и уничтожаются только при вызове delete: "
                           "инвентарь удаляется первым, предмет продолжает существовать и уничтожается вторым "
                           "delete.", "ni": True},
        {"t": "p", "text": "**Работа по ссылке и по указателю.**", "ni": True},
        {"t": "code", "caption": "Листинг 3 — два способа обратиться к одному объекту", "lines": [
            "Item sword(\"меч\", 6.0, 5.0);",
            "Item& ref = sword;   // ссылка: другое имя того же объекта",
            "Item* ptr = &sword;  // указатель: хранит адрес объекта",
            "ref.Wear(1.0);       // обращение через ссылку — как к обычному объекту",
            "ptr->Wear(1.0);      // обращение через указатель — через стрелку",
        ]},
        {"t": "p", "text": "Объект создаётся в стеке, ссылка и указатель копии не делают; уничтожает объект "
                           "компилятор при выходе из функции.", "ni": True},
        {"t": "p", "text": "**Динамический массив объектов (new Item[n]).**", "ni": True},
        {"t": "code", "caption": "Листинг 4 — один блок памяти, объекты подряд", "lines": [
            "Item* row = new Item[3];   // нужен конструктор по умолчанию",
            "row[0].Wear(1.0);",
            "row[1].Wear(2.0);",
            "row[2].Wear(3.0);",
            "delete[] row;   row = nullptr;",
        ]},
        {"t": "p", "text": "Все три объекта создаются в одном блоке памяти конструктором по умолчанию и "
                           "уничтожаются компилятором при delete[] (в обратном порядке).", "ni": True},
        {"t": "p", "text": "**Массив динамических объектов (new Item*[n]).**", "ni": True},
        {"t": "code", "caption": "Листинг 5 — массив указателей, объекты созданы по отдельности", "lines": [
            "Item** shelf = new Item*[3];",
            "shelf[0] = new Item(\"меч\", 6.0, 5.0);",
            "shelf[1] = new Item(\"щит\", 5.0, 8.0);",
            "shelf[2] = new Item(\"сундук\", 8.0, 10.0);",
            "for (int i = 0; i < 3; ++i)",
            "{",
            "    delete shelf[i];   // сначала объекты",
            "    shelf[i] = nullptr;",
            "}",
            "delete[] shelf;   shelf = nullptr;   // потом сам массив",
        ]},
        {"t": "p", "text": "Объекты создаются в куче по отдельности и удаляются циклом (delete для каждого), "
                           "затем удаляется сам массив указателей (delete[]).", "ni": True},
        {"t": "h2", "text": "5. Вывод программы и порядок сообщений"},
        {"t": "p", "text": "Программа собрана g++ 16.2 (C++17, -Wall -Wextra -Wpedantic), вывод приведён полностью."},
        {"t": "code", "caption": "Листинг 6 — вывод программы", "lines": read_output()},
        {"t": "h2", "text": "6. Пояснение порядка конструкторов и деструкторов"},
        {"t": "table", "caption": "Таблица 3 — Порядок создания и уничтожения объектов",
         "cols": ["Раздел вывода", "Что происходит"],
         "widths": [0.30, 0.70], "align": "ll", "font": 8.6,
         "rows": [
             ["Композиция", "EntityType «Персонаж» создан, затем в AddProperty созданы Property «здоровье» и "
              "«сила». При выходе из блока {} вызван ~EntityType: он удаляет свойства (сначала «здоровье», затем "
              "«сила», в порядке создания) и только после этого завершается сам. Части не переживают целое."],
             ["Агрегация", "Item «меч» создан до блока, Inventory — внутри блока. При выходе из блока вызван "
              "~Inventory, но ~Item не появился: инвентарь не владеет предметом. Предмет жив и после блока "
              "(Wear изменил прочность 5 -> 3), ~Item вызван позже — при выходе из функции."],
             ["Проверка правил", "Сначала корректное действие (меч весом 10.0 помещается, суммарный вес 10.0), "
              "затем отказы: щит 5.0 не помещается (10.0 + 5.0 > 10.0, правило 2), сломанный меч нельзя взять "
              "(правило 3). После ремонта меч снова берётся. В конце функции деструкторы вызываются в порядке, "
              "обратном созданию: сначала ~Item «щит», затем ~Item «меч», затем ~Inventory."],
             ["Динамическая инициализация", "new Inventory и new Item создают объекты в куче. delete bag вызывает "
              "~Inventory (предмет не удаляется), delete sword — ~Item. Каждому new соответствует один delete."],
             ["Ссылка и указатель", "Один объект Item; ref.Wear и ptr->Wear меняют одну и ту же прочность "
              "(5 -> 4 -> 3). Один ~Item при выходе из функции."],
             ["new Item[n]", "Три конструктора Item() подряд (объекты лежат в одном блоке), затем три деструктора "
              "при delete[] (порядок, обратный созданию)."],
             ["new Item*[n]", "Три конструктора с параметрами (меч, щит, сундук), затем три delete в цикле "
              "(~Item меч, ~Item щит, ~Item сундук) и delete[] массива указателей."],
         ]},
    ]
    return b


# ============================================================================
#                           PDF-рендер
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
    parts = text.split("**")
    if len(parts) % 2 == 0:
        raise ValueError(f"Непарный маркер **: {text[:80]!r}")
    return [(p, bool(i % 2)) for i, p in enumerate(parts) if p]


def rich(text: str, key: str = "r", size: float = BODY) -> list[tuple[str, str, float]]:
    out = []
    for part, bold in split_bold(text):
        k = key
        if bold:
            k = {"r": "b", "i": "bi", "b": "b"}.get(key, key)
        out.append((part, k, size))
    return out


def build_atoms(runs):
    atoms = []
    pending = False
    sk, ss = "r", BODY
    for text, key, size in runs:
        for part in re.split(r"(\s+)", text):
            if not part:
                continue
            if part.isspace():
                pending = True
                sk, ss = key, size
                continue
            if atoms and not pending:
                atoms[-1]["frags"].append((part, key, size))
            else:
                atoms.append({"frags": [(part, key, size)], "space": pending and bool(atoms), "sk": sk, "ss": ss})
            pending = False
    for a in atoms:
        a["w"] = sum(measure(t, k, s) for t, k, s in a["frags"])
        a["size"] = max(s for _, _, s in a["frags"])
        a["sp"] = measure(" ", a["sk"], a["ss"]) if a["space"] else 0.0
    return atoms


def split_long(atom, max_w):
    chunks, cur, cur_w = [], [], 0.0
    for t, k, s in atom["frags"]:
        for ch in t:
            cw = measure(ch, k, s)
            if cur and cur_w + cw > max_w + 0.01:
                chunks.append(_atom(cur))
                cur, cur_w = [], 0.0
            cur.append((ch, k, s))
            cur_w += cw
    if cur:
        chunks.append(_atom(cur))
    return chunks


def _atom(chars):
    frags = []
    for ch, k, s in chars:
        if frags and frags[-1][1] == k and frags[-1][2] == s:
            frags[-1] = (frags[-1][0] + ch, k, s)
        else:
            frags.append((ch, k, s))
    return {"frags": frags, "space": False, "sk": "r", "ss": BODY,
            "w": sum(measure(t, k, s) for t, k, s in frags),
            "size": max(s for _, _, s in frags), "sp": 0.0}


def wrap(atoms, first_w, rest_w):
    lines, cur, cur_w = [], [], 0.0

    def close():
        nonlocal cur, cur_w
        if cur:
            lines.append({"items": cur, "w": cur_w, "size": max(a["size"] for a, _ in cur)})
            cur, cur_w = [], 0.0

    for atom in atoms:
        limit = first_w if not lines else rest_w
        sp = atom["sp"] if cur else 0.0
        if cur and cur_w + sp + atom["w"] > limit + 0.05:
            close()
            limit = first_w if not lines else rest_w
            sp = 0.0
        if not cur and atom["w"] > limit + 0.05:
            chunks = split_long(atom, max(limit, 4.0))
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


def draw_items(tw, items, x, y, line_h, gap_extra=0.0):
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


class Pdf:
    def __init__(self):
        self.doc = pymupdf.open()
        self.page = None
        self.tw = None
        self.no = 0
        self.x0 = self.x1 = self.y0 = self.y1 = 0.0
        self.y = 0.0
        self.toc = []
        self.flow_break = False

    def flush(self):
        if self.tw is not None:
            self.tw.write_text(self.page, color=TEXT_COLOR)
            self.tw = None

    def new_page(self, footer=True):
        self.flush()
        page = self.doc.new_page(width=PW, height=PH)
        self.page = page
        self.no = self.doc.page_count
        self.x0, self.x1 = M_L, PW - M_R
        self.y0, self.y1 = M_T, PH - M_B
        self.y = self.y0
        self.tw = pymupdf.TextWriter(page.rect)
        if footer:
            fw = pymupdf.TextWriter(page.rect)
            label = f"— {self.no} —"
            fw.append(((PW - measure(label, "r", 10.5)) / 2.0, PH - 29.0), label, font=FONTS["r"], fontsize=10.5)
            fw.write_text(page, color=(0.35, 0.35, 0.35))

    def ensure_flow(self):
        if self.flow_break:
            self.new_page()
            self.flow_break = False

    @property
    def text_w(self):
        return self.x1 - self.x0

    def title(self):
        page = self.doc.new_page(width=PW, height=PH)
        tw = pymupdf.TextWriter(page.rect)
        cx = PW / 2.0

        def cl(text, key, size, y, color=TEXT_COLOR):
            w = measure(text, key, size)
            tw.append((cx - w / 2.0, y), text, font=FONTS[key], fontsize=size)

        y = 150.0
        cl("ЛАБОРАТОРНАЯ РАБОТА 2", "b", 13.0, y)
        y += 14.0
        page.draw_line((cx - 130, y), (cx + 130, y), color=(0.25, 0.25, 0.25), width=0.8)
        y += 78.0
        cl("Классы, агрегация", "b", 26.0, y)
        y += 36.0
        cl("и композиция", "b", 26.0, y)
        y += 44.0
        cl("предметная область", "r", 17.0, y)
        y += 30.0
        cl("«Фреймворк для реализации", "b", 18.0, y)
        y += 26.0
        cl("ролевых компьютерных игр»", "b", 18.0, y)
        y += 64.0
        page.draw_line((cx - 90, y), (cx + 90, y), color=(0.45, 0.45, 0.45), width=0.5)
        y += 38.0
        for s in ("Классы: Property, EntityType, Item, Inventory", "Демонстрационная программа на C++",
                  "Отчёт по лабораторной работе"):
            cl(s, "r", 13.5, y)
            y += 22.0
        y += 34.0
        cl(f"Выполнил: {AUTHOR}", "r", 13.5, y)
        y += 22.0
        cl(f"Группа {GROUP}", "r", 13.5, y)
        cl("2026", "r", 13.0, PH - 86.0)
        tw.write_text(page, color=TEXT_COLOR)

    def heading(self, text, size, before, after, level, align="left"):
        self.ensure_flow()
        lines = wrap(build_atoms([(text, "b", size)]), self.text_w, self.text_w)
        lh = size * 1.24
        before_eff = before if self.y > self.y0 + 0.5 else 0.0
        keep = 2.0 * BODY * LH if level == 2 else 0.0
        if self.y + before_eff + len(lines) * lh + keep > self.y1 + 0.05:
            self.new_page()
            before_eff = 0.0
        y = self.y + before_eff
        for line in lines:
            x = self.x0 + ((self.text_w - line["w"]) / 2.0 if align == "center" else 0.0)
            draw_items(self.tw, line["items"], x, y, lh)
            y += lh
        self.y = y + after
        self.toc.append([level, text, self.no])

    def par(self, text, first=IND, after=5.0, left=0.0):
        self.ensure_flow()
        atoms = build_atoms(rich(text))
        if not atoms:
            return
        width = self.text_w - left
        first_w = width - first
        lines = wrap(atoms, first_w, width)
        heights = [ln["size"] * LH for ln in lines]
        y = self.y
        if y + heights[0] > self.y1 + 0.05:
            self.new_page()
            y = self.y0
        elif len(lines) > 1 and y + heights[0] + heights[1] > self.y1 + 0.05:
            self.new_page()
            y = self.y0
        n = len(lines)
        for i, ln in enumerate(lines):
            h = heights[i]
            if y + h > self.y1 + 0.05:
                self.new_page()
                y = self.y0
            w_line = first_w if i == 0 else width
            x_line = self.x0 + left + (first if i == 0 else 0.0)
            extra = 0.0
            if i != n - 1:
                e = w_line - ln["w"]
                gaps = len(ln["items"]) - 1
                if gaps > 0 and 0.0 < e <= 14.0 * gaps:
                    extra = e / gaps
            draw_items(self.tw, ln["items"], x_line, y, h, extra)
            y += h
        self.y = y + after

    def table(self, blk):
        self.ensure_flow()
        cols, rows = blk["cols"], blk["rows"]
        n = len(cols)
        fr = [float(f) for f in blk["widths"]]
        s = sum(fr)
        col_w = [self.text_w * f / s for f in fr]
        col_w[-1] = self.text_w - sum(col_w[:-1])
        fs = float(blk.get("font", 9.0))
        lh = fs * 1.24
        px, py = 3.2, 2.4
        align = blk.get("align", "l" * n)
        cap_lines = wrap(build_atoms(rich(blk["caption"], "r", 11.5)), self.text_w, self.text_w)
        cap_lh = 11.5 * 1.26

        def lay(cells, header):
            out, max_lines = [], 1
            for ci, raw in enumerate(cells):
                key = "b" if header else "r"
                atoms = build_atoms(rich(str(raw).replace("\n", " "), key, fs))
                cw = col_w[ci] - 2 * px
                lines = wrap(atoms, cw, cw) if atoms else []
                out.append({"lines": lines, "cw": col_w[ci]})
                max_lines = max(max_lines, len(lines) or 1)
            return {"cells": out, "h": max_lines * lh + 2 * py}

        header = lay(cols, True)
        body = [lay(r, False) for r in rows]

        def draw_row(row, y, is_header):
            x = self.x0
            for ci in range(n):
                rect = pymupdf.Rect(x, y, x + col_w[ci], y + row["h"])
                if is_header:
                    self.page.draw_rect(rect, color=None, fill=HEAD_FILL, width=0)
                self.page.draw_rect(rect, color=GRID, fill=None, width=0.5)
                a = "c" if is_header else align[ci]
                ly = y + py
                for ln in row["cells"][ci]["lines"]:
                    if a == "c":
                        lx = x + (col_w[ci] - ln["w"]) / 2.0
                    elif a == "r":
                        lx = x + col_w[ci] - px - ln["w"]
                    else:
                        lx = x + px
                    draw_items(self.tw, ln["items"], lx, ly, lh)
                    ly += lh
                x += col_w[ci]

        before = 7.0 if self.y > self.y0 + 0.5 else 0.0
        need = len(cap_lines) * cap_lh + 3.0 + header["h"] + (body[0]["h"] if body else 0.0)
        if self.y + before + need > self.y1 + 0.05:
            self.new_page()
            before = 0.0
        y = self.y + before
        for ln in cap_lines:
            draw_items(self.tw, ln["items"], self.x0, y, cap_lh)
            y += cap_lh
        y += 3.0
        draw_row(header, y, True)
        y += header["h"]
        for row in body:
            if y + row["h"] > self.y1 + 0.05:
                self.new_page()
                y = self.y0
                draw_row(header, y, True)
                y += header["h"]
            draw_row(row, y, False)
            y += row["h"]
        self.y = y + 7.0

    def code(self, blk):
        self.ensure_flow()
        cs = 7.9
        clh = cs * 1.28
        px, py = 5.0, 4.5
        max_w = self.text_w - 2 * px
        disp = []
        for raw in blk["lines"]:
            ln = raw.rstrip()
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
        cap = blk.get("caption")
        cap_lh = 11.5 * 1.26
        cap_lines = wrap(build_atoms(rich(cap, "r", 11.5)), self.text_w, self.text_w) if cap else []
        before = 7.0 if self.y > self.y0 + 0.5 else 0.0
        first_n = min(len(disp), 3)
        if self.y + before + len(cap_lines) * cap_lh + (3.0 if cap_lines else 0.0) + first_n * clh + 2 * py > self.y1 + 0.05:
            self.new_page()
            before = 0.0
        y = self.y + before
        for ln in cap_lines:
            draw_items(self.tw, ln["items"], self.x0, y, cap_lh)
            y += cap_lh
        if cap_lines:
            y += 3.0
        idx, total = 0, len(disp)
        while idx < total:
            n_fit = int((self.y1 - y - 2 * py) // clh)
            if n_fit < 1:
                self.new_page()
                y = self.y0
                continue
            n = min(n_fit, total - idx)
            box_h = n * clh + 2 * py
            self.page.draw_rect(pymupdf.Rect(self.x0, y, self.x1, y + box_h), color=(0.70, 0.70, 0.70),
                                fill=CODE_FILL, width=0.5)
            base_off = py + (clh - (ASC["c"] - DESC["c"]) * cs) / 2.0 + ASC["c"] * cs
            for j in range(n):
                self.tw.append((self.x0 + px, y + base_off + j * clh), disp[idx + j], font=FONTS["c"], fontsize=cs)
            y += box_h
            idx += n
            if idx < total:
                self.new_page()
                y = self.y0
        self.y = y + 8.0

    def add(self, blk):
        t = blk["t"]
        if t == "h2":
            self.heading(blk["text"], 13.5, 14.0, 6.0, 1)
        elif t == "p":
            self.par(blk["text"], first=0.0 if blk.get("ni") else IND)
        elif t == "table":
            self.table(blk)
        elif t == "code":
            self.code(blk)
        else:
            raise ValueError(t)

    def toc_page(self):
        self.flush()
        page = self.doc[1]
        tw = pymupdf.TextWriter(page.rect)
        x0, x1 = M_L, PW - M_R
        size = 16.0
        title = "Содержание"
        ty = M_T + 8.0
        tw.append(((PW - measure(title, "b", size)) / 2.0, ty + 16.0 * 0.95), title, font=FONTS["b"], fontsize=size)
        y = ty + 16.0 * 1.24 + 20.0
        es = 12.5
        lh = es * 1.5
        span = ASC["r"] - DESC["r"]
        for _lvl, text, pno in self.toc:
            line = wrap(build_atoms([(text, "r", es)]), x1 - 40.0 - x0, x1 - 40.0 - x0)
            for i, ln in enumerate(line):
                draw_items(tw, ln["items"], x0, y, lh)
                if i == len(line) - 1:
                    pw = measure(str(pno), "r", es)
                    ds = x0 + ln["w"] + 4.0
                    de = x1 - pw - 4.0
                    nd = int(max(0.0, de - ds) / measure(".", "r", es))
                    base = y + (lh - span * es) / 2.0 + ASC["r"] * es
                    if nd > 0:
                        tw.append((ds, base), "." * nd, font=FONTS["r"], fontsize=es)
                    tw.append((x1 - pw, base), str(pno), font=FONTS["r"], fontsize=es)
                y += lh
            y += 3.0
        tw.write_text(page, color=TEXT_COLOR)
        return y


def build_pdf(blks):
    p = Pdf()
    p.title()
    p.new_page()  # страница 2 — содержание
    p.new_page()  # страница 3 — начало текста
    for blk in blks:
        p.add(blk)
    p.flush()
    y_end = p.toc_page()
    if y_end > p.y1:
        print("  ВНИМАНИЕ: содержание не помещается:", round(y_end, 1), ">", p.y1)
    p.doc.set_toc([[int(l), t, int(n)] for l, t, n in p.toc])
    p.doc.set_metadata({
        "title": "Лабораторная работа 2. Классы, агрегация и композиция: отчёт",
        "author": f"{AUTHOR} ({GROUP})",
        "subject": "Курсовой проект: Фреймворк для реализации ролевых компьютерных игр",
        "keywords": "C++, классы, композиция, агрегация, время жизни",
        "creator": "scripts/build_report.py (PyMuPDF)",
        "producer": "PyMuPDF",
    })
    try:
        p.doc.subset_fonts()
    except Exception as e:
        print("  subset_fonts:", e)
    p.doc.save(str(OUT_PDF), garbage=3, deflate=True)
    n = p.doc.page_count
    p.doc.close()
    return n, p.toc


# ============================================================================
#                           DOCX-рендер
# ============================================================================
def build_docx(blks, toc):
    from docx import Document
    from docx.enum.table import WD_ALIGN_VERTICAL, WD_TABLE_ALIGNMENT
    from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_TAB_ALIGNMENT, WD_TAB_LEADER
    from docx.oxml import OxmlElement
    from docx.oxml.ns import qn
    from docx.shared import Cm, Pt, RGBColor

    TNR = "Times New Roman"
    BLACK = RGBColor(0x11, 0x11, 0x11)
    TEXT_W = 17.0

    doc = Document()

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

    def run_font(run, name=TNR, size=BODY, bold=None, italic=None, color=BLACK):
        run.font.name = name
        run.font.size = Pt(size)
        if bold is not None:
            run.bold = bold
        if italic is not None:
            run.italic = italic
        run.font.color.rgb = color
        set_rfonts(run._r.get_or_add_rPr(), name)

    def add_rich(par, text, size=BODY, bold=False, italic=False):
        for part, is_b in split_bold(text):
            r = par.add_run(part)
            run_font(r, TNR, size, bold or is_b, italic)

    def pf(par, align="justify", left=0.0, first=0.0, before=0.0, after=3.0, spacing=1.35, keep=False):
        f = par.paragraph_format
        f.alignment = {"justify": WD_ALIGN_PARAGRAPH.JUSTIFY, "left": WD_ALIGN_PARAGRAPH.LEFT,
                       "center": WD_ALIGN_PARAGRAPH.CENTER}[align]
        f.left_indent = Cm(left)
        f.first_line_indent = Cm(first)
        f.space_before = Pt(before)
        f.space_after = Pt(after)
        f.line_spacing = spacing
        f.keep_with_next = keep
        return par

    st = doc.styles["Normal"]
    st.font.name = TNR
    st.font.size = Pt(BODY)
    st.font.color.rgb = BLACK
    set_rfonts(st.element.get_or_add_rPr(), TNR)
    st.paragraph_format.line_spacing = 1.35
    st.paragraph_format.space_after = Pt(3)
    st.paragraph_format.space_before = Pt(0)
    rpr = st.element.get_or_add_rPr()
    lang = OxmlElement("w:lang")
    lang.set(qn("w:val"), "ru-RU")
    lang.set(qn("w:eastAsia"), "ru-RU")
    rpr.append(lang)

    for name, size, before, after in (("Heading 1", 16.0, 0.0, 12.0), ("Heading 2", 13.5, 14.0, 6.0)):
        hs = doc.styles[name]
        hs.font.name = TNR
        hs.font.size = Pt(size)
        hs.font.bold = True
        hs.font.italic = False
        hs.font.color.rgb = BLACK
        set_rfonts(hs.element.get_or_add_rPr(), TNR)
        hf = hs.paragraph_format
        hf.alignment = WD_ALIGN_PARAGRAPH.LEFT
        hf.space_before = Pt(before)
        hf.space_after = Pt(after)
        hf.line_spacing = 1.15
        hf.keep_with_next = True
        hf.first_line_indent = Cm(0)
        hf.left_indent = Cm(0)

    sec = doc.sections[0]
    sec.page_width, sec.page_height = Cm(21.0), Cm(29.7)
    sec.left_margin, sec.right_margin = Cm(2.5), Cm(1.5)
    sec.top_margin, sec.bottom_margin = Cm(2.0), Cm(2.0)
    sec.footer_distance = Cm(1.0)
    sec.different_first_page_header_footer = True

    def add_field(par, instr, placeholder="1"):
        def fld(kind):
            r = par.add_run()
            el = OxmlElement("w:fldChar")
            el.set(qn("w:fldCharType"), kind)
            if kind == "begin":
                el.set(qn("w:dirty"), "true")
            r._r.append(el)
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

    GREY = RGBColor(0x55, 0x55, 0x55)
    fp = sec.footer.paragraphs[0]
    fp.alignment = WD_ALIGN_PARAGRAPH.CENTER
    r1 = fp.add_run("— ")
    run_font(r1, TNR, 10.5, color=GREY)
    rt = add_field(fp, "PAGE", "2")
    run_font(rt, TNR, 10.5, color=GREY)
    r2 = fp.add_run(" —")
    run_font(r2, TNR, 10.5, color=GREY)

    def tline(text, size, bold=False, italic=False, before=0.0, after=0.0):
        par = doc.add_paragraph()
        pf(par, "center", before=before, after=after, spacing=1.15)
        add_rich(par, text, size=size, bold=bold, italic=italic)

    # титул
    tline("ЛАБОРАТОРНАЯ РАБОТА 2", 13.0, bold=True, before=90.0, after=110.0)
    tline("Классы, агрегация", 26.0, bold=True, after=2.0)
    tline("и композиция", 26.0, bold=True, after=14.0)
    tline("предметная область", 17.0, after=8.0)
    tline("«Фреймворк для реализации", 18.0, bold=True, after=2.0)
    tline("ролевых компьютерных игр»", 18.0, bold=True, after=60.0)
    for s in ("Классы: Property, EntityType, Item, Inventory", "Демонстрационная программа на C++",
              "Отчёт по лабораторной работе"):
        tline(s, 13.5, after=3.0)
    tline(f"Выполнил: {AUTHOR}", 13.5, before=50.0, after=3.0)
    tline(f"Группа {GROUP}", 13.5, after=0.0)
    tline("2026", 13.0, before=150.0)

    # содержание (поле TOC)
    toc_title = doc.add_paragraph()
    toc_title.paragraph_format.page_break_before = True
    pf(toc_title, "center", before=6.0, after=16.0, spacing=1.15, keep=True)
    add_rich(toc_title, "Содержание", size=16.0, bold=True)
    for idx, (_lvl, text, pno) in enumerate(toc):
        par = doc.add_paragraph()
        pf(par, "left", after=6.0, spacing=1.3)
        par.paragraph_format.tab_stops.add_tab_stop(Cm(TEXT_W), WD_TAB_ALIGNMENT.RIGHT, WD_TAB_LEADER.DOTS)
        if idx == 0:
            r = par.add_run()
            fc = OxmlElement("w:fldChar")
            fc.set(qn("w:fldCharType"), "begin")
            fc.set(qn("w:dirty"), "true")
            r._r.append(fc)
            r = par.add_run()
            it = OxmlElement("w:instrText")
            it.set(qn("xml:space"), "preserve")
            it.text = ' TOC \\o "1-1" \\h \\z \\u '
            r._r.append(it)
            r = par.add_run()
            fc = OxmlElement("w:fldChar")
            fc.set(qn("w:fldCharType"), "separate")
            r._r.append(fc)
        r = par.add_run(text)
        run_font(r, TNR, 12.5)
        r = par.add_run("\t" + str(pno))
        run_font(r, TNR, 12.5)
        if idx == len(toc) - 1:
            r = par.add_run()
            fc = OxmlElement("w:fldChar")
            fc.set(qn("w:fldCharType"), "end")
            r._r.append(fc)
    settings = doc.settings.element
    uf = OxmlElement("w:updateFields")
    uf.set(qn("w:val"), "true")
    settings.append(uf)

    def shade(cell, fill):
        tcpr = cell._tc.get_or_add_tcPr()
        shd = OxmlElement("w:shd")
        shd.set(qn("w:val"), "clear")
        shd.set(qn("w:color"), "auto")
        shd.set(qn("w:fill"), fill)
        tcpr.append(shd)

    def table_docx(blk):
        cols, rows = blk["cols"], blk["rows"]
        n = len(cols)
        fr = [float(f) for f in blk["widths"]]
        s = sum(fr)
        widths = [TEXT_W * f / s for f in fr]
        fs = float(blk.get("font", 9.0))
        align = blk.get("align", "l" * n)
        cap = doc.add_paragraph()
        pf(cap, "left", before=7.0, after=2.5, spacing=1.2, keep=True)
        add_rich(cap, blk["caption"], size=11.5)
        tbl = doc.add_table(rows=1 + len(rows), cols=n)
        tbl.style = "Table Grid"
        tbl.alignment = WD_TABLE_ALIGNMENT.CENTER
        tbl.autofit = False
        tblpr = tbl._tbl.tblPr
        layout = OxmlElement("w:tblLayout")
        layout.set(qn("w:type"), "fixed")
        tblpr.append(layout)
        mar = OxmlElement("w:tblCellMar")
        for side, v in (("top", 30), ("left", 55), ("bottom", 30), ("right", 55)):
            el = OxmlElement(f"w:{side}")
            el.set(qn("w:w"), str(v))
            el.set(qn("w:type"), "dxa")
            mar.append(el)
        tblpr.append(mar)
        for i, w in enumerate(widths):
            tbl.columns[i].width = Cm(w)

        def fill(tr, values, header):
            trpr = tr._tr.get_or_add_trPr()
            trpr.append(OxmlElement("w:cantSplit"))
            if header:
                trpr.append(OxmlElement("w:tblHeader"))
            for ci in range(n):
                cell = tr.cells[ci]
                cell.width = Cm(widths[ci])
                cell.vertical_alignment = WD_ALIGN_VERTICAL.TOP
                if header:
                    shade(cell, "DCE6F1")
                par = cell.paragraphs[0]
                f = par.paragraph_format
                f.alignment = {"l": WD_ALIGN_PARAGRAPH.LEFT, "c": WD_ALIGN_PARAGRAPH.CENTER,
                               "r": WD_ALIGN_PARAGRAPH.RIGHT}["c" if header else align[ci]]
                f.space_before = Pt(1.5)
                f.space_after = Pt(1.5)
                f.line_spacing = 1.08
                f.first_line_indent = Cm(0)
                add_rich(par, str(values[ci]).replace("\n", " "), size=fs, bold=header)

        fill(tbl.rows[0], cols, True)
        for ri, row in enumerate(rows, start=1):
            fill(tbl.rows[ri], row, False)
        after = doc.add_paragraph()
        pf(after, "left", before=0.0, after=2.0, spacing=1.0)
        run_font(after.add_run(""), TNR, 4.0)

    def code_docx(blk):
        if blk.get("caption"):
            cap = doc.add_paragraph()
            pf(cap, "left", before=7.0, after=2.5, spacing=1.2, keep=True)
            add_rich(cap, blk["caption"], size=11.5)
        tbl = doc.add_table(rows=1, cols=1)
        tbl.style = "Table Grid"
        tbl.alignment = WD_TABLE_ALIGNMENT.CENTER
        tbl.autofit = False
        tbl.columns[0].width = Cm(TEXT_W)
        cell = tbl.rows[0].cells[0]
        cell.width = Cm(TEXT_W)
        shade(cell, "F2F2F2")
        first = True
        for ln in blk["lines"]:
            par = cell.paragraphs[0] if first else cell.add_paragraph()
            first = False
            f = par.paragraph_format
            f.space_before = Pt(0)
            f.space_after = Pt(0)
            f.line_spacing = 1.0
            f.first_line_indent = Cm(0)
            f.alignment = WD_ALIGN_PARAGRAPH.LEFT
            run_font(par.add_run(ln if ln else " "), "Consolas", 8.0)
        after = doc.add_paragraph()
        pf(after, "left", before=0.0, after=2.0, spacing=1.0)
        run_font(after.add_run(""), TNR, 4.0)

    for blk in blks:
        t = blk["t"]
        if t == "h2":
            par = doc.add_paragraph(style="Heading 1")
            add_rich(par, blk["text"], size=13.5, bold=True)
        elif t == "p":
            par = doc.add_paragraph()
            pf(par, "justify", first=0.0 if blk.get("ni") else 0.85, after=5.0)
            add_rich(par, blk["text"])
        elif t == "table":
            table_docx(blk)
        elif t == "code":
            code_docx(blk)

    cp = doc.core_properties
    cp.title = "Лабораторная работа 2. Классы, агрегация и композиция: отчёт"
    cp.author = f"{AUTHOR} ({GROUP})"
    cp.subject = "Курсовой проект: Фреймворк для реализации ролевых компьютерных игр"
    cp.comments = ""
    doc.save(str(OUT_DOCX))


def main():
    blks = blocks()
    (ROOT / "docs").mkdir(exist_ok=True)
    n, toc = build_pdf(blks)
    print(f"PDF: {OUT_PDF.name}: страниц {n}, {OUT_PDF.stat().st_size // 1024} КБ")
    for _l, t, pno in toc:
        print(f"  {t} .... {pno}")
    build_docx(blks, toc)
    print(f"DOCX: {OUT_DOCX.name}: {OUT_DOCX.stat().st_size // 1024} КБ")


if __name__ == "__main__":
    main()
