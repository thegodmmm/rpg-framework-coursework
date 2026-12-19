# -*- coding: utf-8 -*-
"""Нарезка экспортированных диаграмм (x3 PNG) на фрагменты для отчёта.

Вход:  docs/diagrams/export/use-case.png   (4800x3360 = 3x от 1600x1120)
       docs/diagrams/export/class-model.png (6300x3765 = 3x от 2100x1255)
Выход: docs/report_assets/*.png
       - uc_full / class_full — уменьшенные копии полных видов (2700 px по ширине);
       - uc_left, uc_right, class_f1..class_f4 — фрагменты в 3x;
       - class_f2a — фрагмент с маскированием части соседнего класса «ШагСценария».
"""
import os
from PIL import Image, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXPORT = os.path.join(ROOT, "docs", "diagrams", "export")
ASSETS = os.path.join(ROOT, "docs", "report_assets")
os.makedirs(ASSETS, exist_ok=True)

SCALE = 3
PAD = 9  # px (3 единицы макета) с каждой стороны

# имя: (x0, y0, x1, y1, mask_rect | None); координаты в единицах макета
UC_CROPS = [
    ("uc_left", 44, 158, 540, 916, None),
    ("uc_right", 536, 160, 1540, 956, None),
]

CLASS_CROPS = [
    ("class_f1", 2, 10, 1132, 618, None),
    # «ШагСценария» (x>=860, y>=650) исключается маской, чтобы не разрезать класс
    ("class_f2a", 2, 592, 898, 844, (858, 647, 3000, 3000)),
    ("class_f2b", 858, 600, 1668, 844, None),
    ("class_f3", 12, 846, 1100, 1185, None),
    ("class_f4", 1100, 825, 2100, 1185, None),
]


def crop(src: Image.Image, box, mask_rect=None, pad: int = PAD) -> Image.Image:
    x0, y0, x1, y1 = box
    px0 = max(0, x0 * SCALE - pad)
    py0 = max(0, y0 * SCALE - pad)
    px1 = min(src.width, x1 * SCALE + pad)
    py1 = min(src.height, y1 * SCALE + pad)
    c = src.crop((px0, py0, px1, py1))
    if c.mode in ("RGBA", "LA"):
        bg = Image.new("RGB", c.size, "#FFFFFF")
        bg.paste(c, mask=c.split()[-1])
        c = bg
    c = c.convert("RGB")
    if mask_rect is not None:
        mx0, my0, mx1, my1 = mask_rect
        a = max(0, mx0 * SCALE - px0)
        b = max(0, my0 * SCALE - py0)
        e = min(c.width, mx1 * SCALE - px0)
        f = min(c.height, my1 * SCALE - py0)
        if e > a and f > b:
            ImageDraw.Draw(c).rectangle([a, b, e - 1, f - 1], fill="#FFFFFF")
    return c


def main() -> None:
    uc = Image.open(os.path.join(EXPORT, "use-case.png")).convert("RGB")
    cm = Image.open(os.path.join(EXPORT, "class-model.png")).convert("RGB")
    print("uc", uc.size, "class", cm.size)

    for name, im in (("uc_full", uc), ("class_full", cm)):
        k = 2700 / im.width
        small = im.resize((2700, round(im.height * k)), Image.LANCZOS)
        out = os.path.join(ASSETS, name + ".png")
        small.save(out, optimize=True)
        print(name, small.size, os.path.getsize(out))

    for name, x0, y0, x1, y1, mask in UC_CROPS + CLASS_CROPS:
        c = crop(uc if name.startswith("uc_") else cm, (x0, y0, x1, y1), mask)
        out = os.path.join(ASSETS, name + ".png")
        c.save(out, optimize=True)
        print(name, c.size, "ratio w/h=%.3f" % (c.width / c.height))

    # служебные превью для визуальной проверки (вне состава сдаваемых файлов)
    import tempfile
    prev_dir = os.path.join(tempfile.gettempdir(), "opencode", "assets_preview")
    os.makedirs(prev_dir, exist_ok=True)
    for name in [n for n, *_ in UC_CROPS + CLASS_CROPS]:
        im = Image.open(os.path.join(ASSETS, name + ".png"))
        im.thumbnail((1100, 1100), Image.LANCZOS)
        im.save(os.path.join(prev_dir, "_preview_" + name + ".png"))
    print("previews:", prev_dir)


if __name__ == "__main__":
    main()
