# -*- coding: utf-8 -*-
"""Диаграмма классов предметной области «Фреймворк ролевых компьютерных игр».

Скрипт формирует:
  docs/diagrams/src/class-model.drawio  (несжатый XML draw.io)
  docs/diagrams/export/class-model.png  (экспорт высокого разрешения)
"""
from __future__ import annotations

import html
import os
import sys
from dataclasses import dataclass, field

sys.path.insert(0, os.path.dirname(__file__))
from diagram_core import (Canvas, DrawioDoc, PALETTE, draw_connector, draw_label,
                          text_width, wrap_text, arrow_head_polygon)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "docs", "diagrams", "src", "class-model.drawio")
EXPORT = os.path.join(ROOT, "docs", "diagrams", "export", "class-model.png")

W, H = 2100, 1255
MEMBER_FONT = 12
NAME_FONT = 14
LINE_H = 16
HEADER_H = 34
PAD = 6


@dataclass
class ClassDef:
    id: str
    name: str
    x: int
    y: int
    w: int
    attrs: list[str] = field(default_factory=list)
    ops: list[str] = field(default_factory=list)
    abstract: bool = False
    # заполняется при расчёте
    attr_lines: list[str] = field(default_factory=list)
    op_lines: list[str] = field(default_factory=list)
    h: int = 0

    @property
    def bottom(self) -> int:
        return self.y + self.h

    @property
    def right(self) -> int:
        return self.x + self.w

    @property
    def cx(self) -> int:
        return self.x + self.w // 2

    def anchor(self, side: str, frac: float = 0.5):
        if side == "left":
            return (self.x, self.y + self.h * frac)
        if side == "right":
            return (self.x + self.w, self.y + self.h * frac)
        if side == "top":
            return (self.x + self.w * frac, self.y)
        if side == "bottom":
            return (self.x + self.w * frac, self.y + self.h)
        raise ValueError(side)


CLASSES: list[ClassDef] = [
    ClassDef("world", "ИгровойМир", 710, 20, 376,
             ["- название : string", "- описание : string"],
             ["+ СоздатьТип(in имя : string, in вид : ВидСущности) : ТипСущности",
              "+ СоздатьЭкземпляр(in тип : ТипСущности, in имя : string) : ЭкземплярСущности",
              "+ ЗарегистрироватьПравило(in правило : Правило) : bool",
              "+ СоздатьСценарий(in название : string, in условие : string) : Сценарий",
              "+ ПроверитьПравила(in действие : Действие, in цели : ЭкземплярСущности [1..*]) : РезультатПроверки",
              "+ ПроверитьМир(in сценарий : Сценарий) : РезультатПроверки",
              "+ ЗапуститьСессию(in сценарий : Сценарий) : ИгроваяСессия",
              "+ УдалитьЭкземпляр(in экземпляр : ЭкземплярСущности) : bool"]),
    ClassDef("type", "ТипСущности", 35, 80, 340,
             ["- имя : string", "- вид : ВидСущности"],
             ["+ ДобавитьСвойство(in имя : string, in единица : string, in поУмолчанию : double, in минимум : double, in максимум : double) : Свойство",
              "+ ДобавитьСостояние(in имя : string, in начальное : bool) : Состояние",
              "+ СоздатьЭкземпляр(in имя : string) : ЭкземплярСущности",
              "+ ДопустимоеСостояние(in состояние : Состояние) : bool {query}",
              "+ НачальноеСостояние() : Состояние {query}",
              "+ НайтиСвойство(in имя : string) : Свойство [0..1] {query}"]),
    ClassDef("property", "Свойство", 20, 390, 335,
             ["- имя : string", "- единицаИзмерения : string", "- значениеПоУмолчанию : double",
              "- минимум : double", "- максимум : double"],
             ["+ СоздатьЗначение(in экземпляр : ЭкземплярСущности) : ЗначениеСвойства",
              "+ ИзменитьУмолчание(in значение : double) : void"]),
    ClassDef("state", "Состояние", 400, 390, 300,
             ["- имя : string", "- начальное : bool"],
             ["+ СделатьНачальным() : void",
              "+ ВходитВПеречень(in тип : ТипСущности) : bool {query}"]),
    ClassDef("instance", "ЭкземплярСущности", 420, 620, 360,
             ["- имя : string"],
             ["+ ЗадатьЗначение(in свойство : Свойство, in значение : double) : bool",
              "+ ИзменитьЗначение(in свойство : Свойство, in дельта : double) : double",
              "+ Значение(in свойство : Свойство) : double {query}",
              "+ ИзменитьСостояние(in состояние : Состояние) : bool",
              "+ ПереместитьВ(in локация : ЭкземплярСущности [0..1]) : bool",
              "+ ВСостоянии(in состояние : Состояние) : bool {query}"]),
    ClassDef("value", "ЗначениеСвойства", 30, 620, 310,
             ["- значение : double"],
             ["+ Изменить(in дельта : double) : double",
              "+ УдовлетворяетДиапазону(in минимум : double, in максимум : double) : bool {query}",
              "+ Превышает(in предел : double) : bool {query}"]),
    ClassDef("inventory", "Инвентарь", 40, 870, 320,
             ["- вместимость : double {readOnly}"],
             ["+ СуммарныйВес() : double {query}",
              "+ МожноПоложить(in предмет : ЭкземплярСущности) : bool {query}",
              "+ Положить(in предмет : ЭкземплярСущности) : bool",
              "+ Изъять(in предмет : ЭкземплярСущности) : bool",
              "+ КоличествоВида(in тип : ТипСущности) : int {query}"]),
    ClassDef("rule", "Правило {abstract}", 1500, 850, 330,
             ["- формулировка : string"],
             ["+ Проверить(in мир : ИгровойМир, in действие : Действие, in цели : ЭкземплярСущности [1..*]) : РезультатПроверки {abstract}"],
             abstract=True),
    ClassDef("rule_forbid", "ПравилоЗапретаДействия", 1110, 1045, 300,
             [],
             ["+ Проверить(in мир : ИгровойМир, in действие : Действие, in цели : ЭкземплярСущности [1..*]) : РезультатПроверки"]),
    ClassDef("rule_capacity", "ПравилоВместимости", 1430, 1045, 300,
             [],
             ["+ Проверить(in мир : ИгровойМир, in действие : Действие, in цели : ЭкземплярСущности [1..*]) : РезультатПроверки"]),
    ClassDef("rule_range", "ПравилоДиапазона", 1750, 1045, 300,
             [],
             ["+ Проверить(in мир : ИгровойМир, in действие : Действие, in цели : ЭкземплярСущности [1..*]) : РезультатПроверки"]),
    ClassDef("action", "Действие", 1300, 650, 330,
             ["- название : string", "- вид : ВидДействия"],
             ["+ Применить(in цели : ЭкземплярСущности [1..*], in мир : ИгровойМир) : РезультатДействия",
              "+ Затрагивает(in экземпляр : ЭкземплярСущности) : bool {query}"]),
    ClassDef("scenario", "Сценарий", 720, 354, 330,
             ["- название : string", "- условиеЗавершения : string"],
             ["+ ДобавитьШаг(in действие : Действие, in цели : ЭкземплярСущности [1..*]) : ШагСценария",
              "+ ШагПоНомеру(in номер : int) : ШагСценария [0..1] {query}",
              "+ УсловиеВыполнено(in сессия : ИгроваяСессия) : bool {query}",
              "+ ПроверитьСсылки(in мир : ИгровойМир) : bool {query}",
              "+ СледующийШаг(in текущий : ШагСценария) : ШагСценария [0..1] {query}"]),
    ClassDef("step", "ШагСценария", 860, 650, 350,
             ["- номер : int", "- пояснение : string"],
             ["+ ПроверитьСсылки(in мир : ИгровойМир) : bool {query}",
              "+ Применить(in сессия : ИгроваяСессия) : РезультатДействия",
              "+ ИзменитьНомер(in номер : int) : void"]),
    ClassDef("session", "ИгроваяСессия", 1140, 350, 340,
             ["- статус : СтатусСессии", "- номерШага : int = 1", "- начата : ДатаВремя",
              "- завершена : ДатаВремя [0..1]", "- итоговыйСнимок : string [0..1]"],
             ["+ ВыполнитьДействие(in шаг : ШагСценария) : РезультатДействия",
              "+ ПерейтиКСледующемуШагу(in шаг : ШагСценария) : void",
              "+ ПроверитьЗавершение() : bool",
              "+ Завершить(in причина : string) : void",
              "+ Отклонить(in причина : string) : РезультатДействия"]),
]

BY_ID = {c.id: c for c in CLASSES}


def prepare() -> None:
    for c in CLASSES:
        c.attr_lines = []
        for a in c.attrs:
            c.attr_lines.extend(wrap_text(a, c.w - 20, "regular", MEMBER_FONT))
        c.op_lines = []
        for op in c.ops:
            c.op_lines.extend(wrap_text(op, c.w - 20, "regular", MEMBER_FONT))
        h = HEADER_H
        if c.attr_lines:
            h += 10 + LINE_H * len(c.attr_lines)
        if c.op_lines:
            h += 10 + LINE_H * len(c.op_lines)
        c.h = h


def xml_member(lines: list[str], italic: bool = False) -> str:
    body = "<br>".join(html.escape(x).replace("  ", "&nbsp;&nbsp;") for x in lines)
    style = "margin:0;padding:0;line-height:1.25;"
    if italic:
        style += "font-style:italic;"
    return f'<div style="{style}">{body}</div>'


def class_html(c: ClassDef) -> str:
    name_style = "font-weight:bold;font-size:14px;text-align:center;line-height:1.25;"
    if c.abstract:
        name_style += "font-style:italic;"
    parts = [f'<div style="{name_style}">{html.escape(c.name)}</div>']
    if c.attr_lines:
        parts.append('<hr style="border:none;border-top:1px solid #334155;margin:4px -6px 3px -6px;">')
        parts.append(xml_member(c.attr_lines))
    if c.op_lines:
        parts.append('<hr style="border:none;border-top:1px solid #334155;margin:4px -6px 3px -6px;">')
        parts.append(xml_member(c.op_lines))
    return "".join(parts)


def draw_class(canvas: Canvas, c: ClassDef) -> None:
    canvas.rectangle(c.x, c.y, c.w, c.h, fill="#FFFFFF", outline=PALETTE["class_border"], width=1.6)
    canvas.rectangle(c.x + 1, c.y + 1, c.w - 2, HEADER_H - 1, fill=PALETTE["class_header"], outline=None)
    canvas.line([(c.x, c.y + HEADER_H), (c.right, c.y + HEADER_H)], color=PALETTE["class_border"], width=1.3)
    name_style = "bolditalic" if c.abstract else "bold"
    canvas.text(c.cx, c.y + HEADER_H / 2 + 0.5, c.name, style=name_style, size=NAME_FONT,
                color=PALETTE["ink"], anchor="mm")
    cy = c.y + HEADER_H
    if c.attr_lines:
        cy += 5
        for line in c.attr_lines:
            canvas.text(c.x + 9, cy, line, style="regular", size=MEMBER_FONT, color=PALETTE["ink"], anchor="la")
            cy += LINE_H
        cy += 4
        canvas.line([(c.x, cy + 1), (c.right, cy + 1)], color=PALETTE["class_border"], width=1.1)
        cy += 2
    if c.op_lines:
        cy += 5
        for line in c.op_lines:
            canvas.text(c.x + 9, cy, line, style="regular", size=MEMBER_FONT, color=PALETTE["ink"], anchor="la")
            cy += LINE_H
        cy += 4


INNER = "#111827"


def label_width(lines_or_text: str, size: float, style: str) -> float:
    lines = lines_or_text.split("\n")
    return max(text_width(line, style, size) for line in lines)


def draw_block_label(canvas: Canvas, x: float, y: float, text: str, anchor: str = "mm",
                     size: float = 12, style: str = "regular", color: str = INNER, bg: bool = False) -> None:
    lines = text.split("\n")
    lh = size * 1.24
    w = label_width(text, size, style)
    total_h = lh * len(lines)
    ax, ay = anchor[0], anchor[1]
    left = x if ax == "l" else (x - w if ax == "r" else x - w / 2)
    top = y if ay == "t" else (y - total_h if ay == "b" else y - total_h / 2)
    if bg:
        canvas.rectangle(left - 2, top - 1, w + 4, total_h + 2, fill="#FFFFFF")
    for i, line in enumerate(lines):
        if ax == "l":
            canvas.text(left, top + i * lh + lh / 2, line, style=style, size=size, color=color, anchor="lm")
        elif ax == "r":
            canvas.text(left + w, top + i * lh + lh / 2, line, style=style, size=size, color=color, anchor="rm")
        else:
            canvas.text(x, top + i * lh + lh / 2, line, style=style, size=size, color=color, anchor="mm")


def add_text_vertex(doc: DrawioDoc, x: float, y: float, text: str, anchor="mm", size=12,
                    style="regular", color=INNER) -> str:
    lines = text.split("\n")
    lh = size * 1.24
    w = label_width(text, size, style) + 8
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
    vstyle = (f"text;html=1;strokeColor=none;fillColor=none;align={align};verticalAlign={valign};"
              f"whiteSpace=nowrap;rounded=0;fontFamily=Arial;fontSize={size};fontStyle={fstyle};fontColor={color};")
    return doc.add_vertex(val, vstyle, left, top, w, h)


def edge_fractions(source: ClassDef, target: ClassDef, src_pt, tgt_pt):
    return {
        "exitX": round((src_pt[0] - source.x) / source.w, 4),
        "exitY": round((src_pt[1] - source.y) / source.h, 4),
        "entryX": round((tgt_pt[0] - target.x) / target.w, 4),
        "entryY": round((tgt_pt[1] - target.y) / target.h, 4),
    }


def add_drawio_edge(doc: DrawioDoc, source: ClassDef, target: ClassDef, src_pt, tgt_pt,
                    points, start=None, end=None, color="#334155", dashed=False, width=1.5,
                    cid: str | None = None, arrows=True) -> str:
    fr = edge_fractions(source, target, src_pt, tgt_pt)
    style = (f"edgeStyle=none;rounded=0;html=1;strokeColor={color};strokeWidth={width};"
             f"exitX={fr['exitX']};exitY={fr['exitY']};exitDx=0;exitDy=0;"
             f"entryX={fr['entryX']};entryY={fr['entryY']};entryDx=0;entryDy=0;"
             "endArrow=none;startArrow=none;")
    if dashed:
        style += "dashed=1;dashPattern=5 4;"
    if arrows:
        if start == "diamond_filled":
            style += "startArrow=diamond;startFill=1;startSize=14;startDx=0;startDy=0;"
        elif start == "diamond":
            style += "startArrow=diamond;startFill=0;startSize=14;startDx=0;startDy=0;"
        elif start == "open":
            style += "startArrow=open;startFill=0;startSize=10;"
        if end == "open":
            style += "endArrow=open;endFill=0;endSize=10;"
        elif end == "triangle":
            style += "endArrow=block;endFill=0;endSize=14;"
        elif end == "diamond":
            style += "endArrow=diamond;endFill=0;endSize=14;"
        elif end == "diamond_filled":
            style += "endArrow=diamond;endFill=1;endSize=14;"
    return doc.add_edge("", style, source.id, target.id, points=points, cid=cid)


def build_drawio() -> None:
    doc = DrawioDoc("class-model", W, H)
    base_style = ("rounded=0;whiteSpace=wrap;html=1;fillColor=#FFFFFF;strokeColor=#334155;strokeWidth=1.5;"
                  "verticalAlign=top;align=left;spacingLeft=8;spacingRight=8;spacingTop=5;spacingBottom=4;"
                  "fontFamily=Arial;fontSize=12;fontColor=#111827;")
    for c in CLASSES:
        doc.add_vertex(class_html(c), base_style, c.x, c.y, c.w, c.h, cid=c.id)

    w, t, prop, st = BY_ID["world"], BY_ID["type"], BY_ID["property"], BY_ID["state"]
    ins, val, inv = BY_ID["instance"], BY_ID["value"], BY_ID["inventory"]
    rule, rf, rc, rr = BY_ID["rule"], BY_ID["rule_forbid"], BY_ID["rule_capacity"], BY_ID["rule_range"]
    act, scen, step, ses = BY_ID["action"], BY_ID["scenario"], BY_ID["step"], BY_ID["session"]
    ink = PALETTE["line"]

    # --- связи (координаты совпадают с PNG-рендером) ---
    add_drawio_edge(doc, w, t, (710, 100), (375, 100), [], start="diamond_filled", color=ink)
    add_drawio_edge(doc, w, rule, (1086, 95), (1680, 850), [(1680, 95)], start="diamond_filled", color=ink)
    add_drawio_edge(doc, w, scen, (850, 314), (850, 354), [], start="diamond_filled", color=ink)
    add_drawio_edge(doc, w, ses, (1086, 250), (1240, 350), [(1240, 250)], start="diamond_filled", color=ink)
    add_drawio_edge(doc, t, prop, (160, 342), (160, 390), [], start="diamond_filled", color=ink)
    add_drawio_edge(doc, t, st, (300, 342), (500, 390), [(300, 365), (500, 365)], start="diamond_filled", color=ink)
    add_drawio_edge(doc, t, ins, (375, 330), (710, 620), [(710, 330)], start="diamond_filled", color=ink)
    add_drawio_edge(doc, ins, st, (530, 620), (530, 524), [], end="open", color=ink)
    add_drawio_edge(doc, ins, val, (420, 655), (340, 655), [], start="diamond_filled", color=ink)
    add_drawio_edge(doc, val, prop, (180, 620), (180, 572), [], end="open", color=ink)
    add_drawio_edge(doc, ins, inv, (420, 800), (210, 870), [(388, 800), (388, 852), (210, 852)], start="diamond_filled", color=ink)
    add_drawio_edge(doc, inv, ins, (360, 960), (650, 818), [(405, 960), (405, 842), (650, 842)], start="diamond", color=ink)
    add_drawio_edge(doc, ins, ins, (745, 620), (780, 665), [(745, 606), (812, 606), (812, 665)], end="open", color=ink)
    add_drawio_edge(doc, step, ins, (860, 725), (780, 725), [], end="open", color=ink)
    add_drawio_edge(doc, scen, step, (1000, 584), (1000, 650), [], start="diamond_filled", color=ink)
    add_drawio_edge(doc, step, act, (1210, 725), (1300, 725), [], end="open", color=ink)
    add_drawio_edge(doc, ses, scen, (1140, 455), (1050, 455), [], end="open", color=ink)
    # обобщение: три ребра к одному родителю, общий ствол
    for child, cx in ((rf, 1260), (rc, 1580), (rr, 1900)):
        add_drawio_edge(doc, child, rule, (cx, child.y), (1665, rule.bottom), [(cx, 1000), (1665, 1000)],
                        end="triangle", color=ink, cid=f"gen-{child.id}")
    add_drawio_edge(doc, rr, prop, (1900, 1137), (20, 480), [(1900, 1205), (10, 1205), (10, 480)], end="open", color=ink)
    add_drawio_edge(doc, rf, st, (1110, 1095), (400, 465), [(390, 1095), (390, 465)], end="open", color=ink)
    add_drawio_edge(doc, rf, act, (1130, 1045), (1350, 800), [(1130, 825), (1350, 825)], end="open", color=ink)

    # --- подписи (роли, кратности, ограничения) ---
    texts = [
        (696, 92, "1", "rm"), (385, 92, "0..*", "lm"), (540, 112, "типы", "mm"),
        (1094, 86, "1", "lm"), (1690, 838, "0..*", "lm"), (1390, 105, "правила", "mm"),
        (858, 324, "1", "lm"), (858, 348, "0..*", "lm"), (842, 336, "сценарии", "rm"),
        (1094, 242, "1", "lm"), (1248, 336, "0..*", "lm"), (1168, 241, "сессии", "mm"),
        (168, 353, "1", "lm"), (168, 381, "1..*", "lm"), (152, 366, "свойства", "rm"),
        (292, 352, "1", "rm"), (508, 381, "1..*", "lm"), (516, 356, "допустимые состояния", "lm"),
        (386, 321, "1", "lm"), (718, 609, "0..*", "lm"), (555, 321, "экземпляры", "mm"),
        (522, 610, "0..*", "rm"), (522, 534, "1", "rm"), (538, 565, "текущее состояние", "lm"),
        (538, 583, "{из перечня типа}", "lm", 11, "italic", PALETTE["muted"]),
        (412, 647, "1", "rm"), (334, 647, "1..*", "rm"), (380, 665, "значения", "mm"),
        (172, 611, "0..*", "rm"), (172, 582, "1", "rm"), (188, 596, "свойство", "lm"),
        (410, 808, "1", "rm"), (218, 861, "0..1", "lm"), (300, 836, "инвентарь", "mm"),
        (369, 949, "0..1", "lm"), (658, 830, "0..*", "lm"), (520, 832, "предметы", "mm"),
        (756, 596, "0..*", "rm"), (762, 596, "содержимое", "lm"),
        (796, 686, "0..1", "lm"), (812, 672, "локация", "lm"),
        (853, 716, "0..*", "rm"), (789, 716, "1..*", "lm"), (820, 741, "цели", "mm"),
        (1008, 606, "1", "lm"), (1008, 642, "1..*", "lm"), (992, 607, "шаги {ordered}", "rm"),
        (1202, 716, "0..*", "lm"), (1292, 716, "1", "rm"), (1255, 741, "действие", "mm"),
        (1102, 446, "0..*", "rm"), (1058, 446, "1", "lm"), (1095, 469, "выполняет", "mm"),
        (1908, 1150, "0..*", "lm"), (13, 470, "1", "rm"), (600, 1195, "проверяемое свойство", "mm"),
        (1160, 1152, "0..*", "mm"), (396, 454, "1", "mm"), (700, 1112, "запрещающее состояние", "mm"),
        (1138, 1036, "0..*", "lm"), (1358, 811, "1", "lm"), (1240, 816, "ограничивает действие", "mm"),
    ]
    for item in texts:
        x, y, text, anchor = item[:4]
        size = item[4] if len(item) > 4 else 12
        style = item[5] if len(item) > 5 else "regular"
        color = item[6] if len(item) > 6 else INNER
        add_text_vertex(doc, x, y, text, anchor, size, style, color)

    # --- примечания с ограничениями ---
    notes = {
        "note-inv": (24, 1065, 335, 100,
                     "{суммарный вес предметов ≤ вместимость}\n{не более одного оружия в инвентаре}\n{в инвентаре только вид «Предмет»}"),
        "note-inst": (470, 848, 520, 92,
                      "{экземпляр находится не более чем в одной локации}\n{при переходе старая связь заменяется новой}\n{шаг ссылается только на существующие экземпляры}"),
        "note-rule": (500, 1012, 590, 70,
                      "{0 ≤ значение свойства ≤ максимум типа}\n{«сломан» запрещает действие «использовать»}\n{правило ссылается только на объекты своего мира}"),
        "note-ses": (1500, 520, 170, 72, "{завершена ≥ начата}"),
    }
    for nid, (x, y, nw, nh, nt) in notes.items():
        doc.add_note(nt, x, y, nw, nh, cid=nid)
    # пунктирные линии от примечаний к элементам
    note_styles = "edgeStyle=none;rounded=0;html=1;endArrow=none;startArrow=none;dashed=1;dashPattern=3 4;strokeColor=#8A6A16;strokeWidth=1.3;"
    doc.add_edge("", note_styles, "note-inv", "inventory", cid="n-inv-c")
    doc.cells[-1] = ('<mxCell id="n-inv-c" value="" style="edgeStyle=none;rounded=0;html=1;endArrow=none;startArrow=none;'
                     'dashed=1;dashPattern=3 4;strokeColor=#8A6A16;strokeWidth=1.3;exitX=0.4955;exitY=0;exitDx=0;exitDy=0;'
                     'entryX=0.4688;entryY=1;entryDx=0;entryDy=0;" edge="1" parent="1" source="note-inv" target="inventory">'
                     '<mxGeometry relative="1" as="geometry"/></mxCell>')
    doc.add_edge("", note_styles, "note-inst", "instance", cid="n-inst-c")
    # для note-inst и note-ses задаём выход/вход вручную
    doc.cells[-1] = ('<mxCell id="n-inst-c" value="" style="edgeStyle=none;rounded=0;html=1;endArrow=none;startArrow=none;'
                     'dashed=1;dashPattern=3 4;strokeColor=#8A6A16;strokeWidth=1.3;exitX=0.346;exitY=0;exitDx=0;exitDy=0;'
                     'entryX=0.639;entryY=1;entryDx=0;entryDy=0;" edge="1" parent="1" source="note-inst" target="instance">'
                     '<mxGeometry relative="1" as="geometry"/></mxCell>')
    doc.add_edge("", note_styles, "note-rule", "rule_forbid", cid="n-rule-c")
    doc.cells[-1] = ('<mxCell id="n-rule-c" value="" style="edgeStyle=none;rounded=0;html=1;endArrow=none;startArrow=none;'
                     'dashed=1;dashPattern=3 4;strokeColor=#8A6A16;strokeWidth=1.3;exitX=1;exitY=0.5;exitDx=0;exitDy=0;'
                     'entryX=0;entryY=0.0217;entryDx=0;entryDy=0;" edge="1" parent="1" source="note-rule" target="rule_forbid">'
                     '<mxGeometry relative="1" as="geometry"/></mxCell>')
    doc.add_edge("", note_styles, "note-ses", "session", cid="n-ses-c")
    ses_note_ey = (556 - ses.y) / ses.h
    doc.cells[-1] = ('<mxCell id="n-ses-c" value="" style="edgeStyle=none;rounded=0;html=1;endArrow=none;startArrow=none;'
                     'dashed=1;dashPattern=3 4;strokeColor=#8A6A16;strokeWidth=1.3;exitX=0;exitY=0.5;exitDx=0;exitDy=0;'
                     f'entryX=1;entryY={ses_note_ey:.4f};entryDx=0;entryDy=0;" edge="1" parent="1" source="note-ses" target="session">'
                     '<mxGeometry relative="1" as="geometry"/></mxCell>')

    # заголовок
    add_text_vertex(doc, 20, 28, "Фреймворк ролевых компьютерных игр — диаграмма классов", "lm", 20, "bold")
    add_text_vertex(doc, 20, 55, "15 классов · композиция, агрегация, обобщение · ограничения предметной области", "lm", 12, "regular", PALETTE["muted"])

    with open(SRC, "w", encoding="utf-8", newline="\n") as f:
        f.write(doc.to_xml())


def build_png_full() -> None:
    cv = Canvas(W, H)
    ink = PALETTE["line"]
    for c in CLASSES:
        draw_class(cv, c)

    # Заголовок
    draw_block_label(cv, 20, 28, "Фреймворк ролевых компьютерных игр — диаграмма классов", "lm", 20, "bold")
    draw_block_label(cv, 20, 55, "15 классов · композиция, агрегация, обобщение · ограничения предметной области", "lm", 12, "regular", PALETTE["muted"])

    w, t, prop, st = BY_ID["world"], BY_ID["type"], BY_ID["property"], BY_ID["state"]
    ins, val, inv = BY_ID["instance"], BY_ID["value"], BY_ID["inventory"]
    rule, rf, rc, rr = BY_ID["rule"], BY_ID["rule_forbid"], BY_ID["rule_capacity"], BY_ID["rule_range"]
    act, scen, step, ses = BY_ID["action"], BY_ID["scenario"], BY_ID["step"], BY_ID["session"]

    def conn(points, *, start=None, end=None, color=ink, dashed=False, width=1.7, size=12):
        draw_connector(cv, points, color=color, width=width, dashed=dashed, start=start, end=end, size=size)

    # Примечания и пунктир к ним — под связями
    note_color = PALETTE["note_border"]
    def note(x, y, nw, nh, text):
        cv.rectangle(x, y, nw, nh, fill=PALETTE["note_fill"], outline=note_color, width=1.4)
        cv.polygon([(x + nw - 14, y), (x + nw - 14, y + 14), (x + nw, y + 14)], fill="#F1E3B8", outline=note_color, width=1.2)
        cv.line([(x + nw - 14, y), (x + nw - 14, y + 14), (x + nw, y + 14)], color=note_color, width=1.2)
        draw_block_label(cv, x + nw / 2, y + nh / 2 + 3, text, "mm", 11.5, "regular", "#3F2D0B")

    cv.line([(190, 1065), (190, 1036)], color=note_color, width=1.3, dashed=True, dash=3.5, gap=4)
    cv.line([(650, 848), (650, 818)], color=note_color, width=1.3, dashed=True, dash=3.5, gap=4)
    cv.line([(1090, 1047), (1110, 1047)], color=note_color, width=1.3, dashed=True, dash=3.5, gap=4)
    cv.line([(1500, 556), (1480, 556)], color=note_color, width=1.3, dashed=True, dash=3.5, gap=4)
    note(24, 1065, 335, 100,
         "{суммарный вес предметов ≤ вместимость}\n{не более одного оружия в инвентаре}\n{в инвентаре только вид «Предмет»}")
    note(470, 848, 520, 92,
         "{экземпляр находится не более чем в одной локации}\n{при переходе старая связь заменяется новой}\n{шаг ссылается только на существующие экземпляры}")
    note(500, 1012, 590, 70,
         "{0 ≤ значение свойства ≤ максимум типа}\n{«сломан» запрещает действие «использовать»}\n{правило ссылается только на объекты своего мира}")
    note(1500, 520, 170, 72, "{завершена ≥ начата}")

    # Связи
    conn([(710, 100), (375, 100)], start="diamond_filled")
    conn([(1086, 95), (1680, 95), (1680, 850)], start="diamond_filled")
    conn([(850, 314), (850, 354)], start="diamond_filled")
    conn([(1086, 250), (1240, 250), (1240, 350)], start="diamond_filled")
    conn([(160, 342), (160, 390)], start="diamond_filled")
    conn([(300, 342), (300, 365), (500, 365), (500, 390)], start="diamond_filled")
    conn([(375, 330), (710, 330), (710, 620)], start="diamond_filled")
    conn([(530, 620), (530, 524)], end="open")
    conn([(420, 655), (340, 655)], start="diamond_filled")
    conn([(180, 620), (180, 572)], end="open")
    conn([(420, 800), (388, 800), (388, 852), (210, 852), (210, 870)], start="diamond_filled")
    conn([(360, 960), (405, 960), (405, 842), (650, 842), (650, 818)], start="diamond")
    conn([(745, 620), (745, 606), (812, 606), (812, 665), (780, 665)], end="open")
    conn([(860, 725), (780, 725)], end="open")
    conn([(1000, 584), (1000, 650)], start="diamond_filled")
    conn([(1210, 725), (1300, 725)], end="open")
    conn([(1140, 455), (1050, 455)], end="open")

    # Обобщение
    branch_y = 1000
    cv.line([(1665, rule.bottom), (1665, branch_y)], color=ink, width=1.7)
    cv.line([(1260, branch_y), (1900, branch_y)], color=ink, width=1.7)
    for cx in (1260, 1580, 1900):
        cv.line([(cx, branch_y), (cx, 1045)], color=ink, width=1.7)
    tri = [(1665, rule.bottom), (1657, rule.bottom + 13), (1673, rule.bottom + 13)]
    cv.polygon(tri, fill="#FFFFFF", outline=ink, width=1.7)
    for cx in (1260, 1580, 1900):
        cv.rectangle(cx - 4, branch_y - 4, 8, 8, fill=ink)

    conn([(1900, 1137), (1900, 1205), (10, 1205), (10, 480), (20, 480)], end="open")
    conn([(1110, 1095), (390, 1095), (390, 465), (400, 465)], end="open")
    conn([(1130, 1045), (1130, 825), (1350, 825), (1350, 800)], end="open")

    # Подписи
    labels = [
        ("1", 696, 92, "rm"), ("0..*", 385, 92, "lm"), ("типы", 540, 112, "mm"),
        ("1", 1094, 86, "lm"), ("0..*", 1690, 838, "lm"), ("правила", 1390, 105, "mm"),
        ("1", 858, 324, "lm"), ("0..*", 858, 348, "lm"), ("сценарии", 842, 336, "rm"),
        ("1", 1094, 242, "lm"), ("0..*", 1248, 336, "lm"), ("сессии", 1168, 241, "mm"),
        ("1", 168, 353, "lm"), ("1..*", 168, 381, "lm"), ("свойства", 152, 366, "rm"),
        ("1", 292, 352, "rm"), ("1..*", 508, 381, "lm"), ("допустимые состояния", 516, 356, "lm"),
        ("1", 386, 321, "lm"), ("0..*", 718, 609, "lm"), ("экземпляры", 555, 321, "mm"),
        ("0..*", 522, 610, "rm"), ("1", 522, 534, "rm"), ("текущее состояние", 538, 565, "lm"),
        ("1", 412, 647, "rm"), ("1..*", 334, 647, "rm"), ("значения", 380, 665, "mm"),
        ("0..*", 172, 611, "rm"), ("1", 172, 582, "rm"), ("свойство", 188, 596, "lm"),
        ("1", 410, 808, "rm"), ("0..1", 218, 861, "lm"), ("инвентарь", 300, 836, "mm"),
        ("0..1", 369, 949, "lm"), ("0..*", 658, 830, "lm"), ("предметы", 520, 832, "mm"),
        ("0..*", 756, 596, "rm"), ("содержимое", 762, 596, "lm"),
        ("0..1", 796, 686, "lm"), ("локация", 812, 672, "lm"),
        ("0..*", 853, 716, "rm"), ("1..*", 789, 716, "lm"), ("цели", 820, 741, "mm"),
        ("1", 1008, 606, "lm"), ("1..*", 1008, 642, "lm"), ("шаги {ordered}", 992, 607, "rm"),
        ("0..*", 1202, 716, "lm"), ("1", 1292, 716, "rm"), ("действие", 1255, 741, "mm"),
        ("0..*", 1132, 446, "rm"), ("1", 1058, 446, "lm"), ("выполняет", 1095, 469, "mm"),
        ("0..*", 1908, 1150, "lm"), ("1", 13, 470, "rm"), ("проверяемое свойство", 600, 1195, "mm"),
        ("0..*", 1160, 1152, "mm"), ("1", 396, 454, "mm"), ("запрещающее состояние", 700, 1112, "mm"),
        ("0..*", 1138, 1036, "lm"), ("1", 1358, 811, "lm"), ("ограничивает действие", 1240, 816, "mm"),
    ]
    for text, x, y, anchor in labels:
        draw_block_label(cv, x, y, text, anchor, 12, "regular", INNER, bg=False)
    draw_block_label(cv, 538, 583, "{из перечня типа}", "lm", 11, "italic", PALETTE["muted"])

    cv.image.save(EXPORT, "PNG", optimize=True)


def main() -> None:
    prepare()
    for c in CLASSES:
        print(f"{c.id:14s} x={c.x:4d} y={c.y:4d} w={c.w:3d} h={c.h:3d} right={c.right:4d} bottom={c.bottom:4d}")
    build_drawio()
    build_png_full()
    print("Saved:", SRC)
    print("Saved:", EXPORT)


if __name__ == "__main__":
    main()
