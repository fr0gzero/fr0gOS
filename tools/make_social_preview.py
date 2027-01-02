#!/usr/bin/env python3
"""Draw docs/social-preview.png (1280x640) for the GitHub social preview."""

from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "docs" / "social-preview.png"

W, H = 1280, 640
BG = (10, 12, 11)
INK = (236, 239, 232)
MUTED = (154, 164, 150)
GREEN = (92, 214, 122)
GRID = (22, 28, 24)

FONT_BOLD = "/usr/share/fonts/truetype/macos/Inter-Bold.ttf"
FONT_REG = "/usr/share/fonts/truetype/macos/Inter-Regular.ttf"
FONT_MED = "/usr/share/fonts/truetype/macos/Inter-Medium.ttf"
FONT_MONO = "/usr/share/fonts/truetype/macos/JetBrainsMono-Regular.ttf"

# A simple printed-sheet motif: white margin, black square, a few cells.
SHEET = [
    "1111111111",
    "1000000001",
    "1011011101",
    "1010010101",
    "1001110001",
    "1010001101",
    "1011100101",
    "1000101001",
    "1000000001",
    "1111111111",
]


def draw_sheet(draw: ImageDraw.ImageDraw, origin: tuple[int, int], cell: int) -> None:
    ox, oy = origin
    n = len(SHEET)
    pad = cell
    draw.rectangle(
        [ox - pad, oy - pad, ox + n * cell + pad, oy + n * cell + pad],
        fill=(232, 232, 226),
    )
    for y, row in enumerate(SHEET):
        for x, bit in enumerate(row):
            if bit == "1":
                draw.rectangle(
                    [ox + x * cell, oy + y * cell, ox + (x + 1) * cell - 1, oy + (y + 1) * cell - 1],
                    fill=(12, 12, 12),
                )


def main() -> None:
    img = Image.new("RGB", (W, H), BG)
    draw = ImageDraw.Draw(img)

    for x in range(0, W, 40):
        draw.line([(x, 0), (x, H)], fill=GRID, width=1)
    for y in range(0, H, 40):
        draw.line([(0, y), (W, y)], fill=GRID, width=1)

    draw.rectangle([0, 0, 12, H], fill=GREEN)

    mark = ImageFont.truetype(FONT_MONO, 22)
    title = ImageFont.truetype(FONT_BOLD, 112)
    tag = ImageFont.truetype(FONT_MED, 34)
    sub = ImageFont.truetype(FONT_REG, 22)

    draw.text((88, 118), "> fr0gzero", font=mark, fill=GREEN)
    draw.text((84, 176), "fr0gOS", font=title, fill=INK)
    draw.text((88, 332), "DOOM monsters on real walls.", font=tag, fill=INK)
    draw.text((88, 382), "Paper sheets as race gates.", font=tag, fill=INK)
    draw.text((88, 478), "HDZero Goggle 2   ·   free and open source", font=sub, fill=MUTED)

    draw_sheet(draw, (930, 196), 22)

    OUT.parent.mkdir(parents=True, exist_ok=True)
    img.save(OUT, "PNG")
    print(f"wrote {OUT} ({OUT.stat().st_size} bytes)")


if __name__ == "__main__":
    main()
