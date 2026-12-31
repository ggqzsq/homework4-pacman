from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
OUTPUTS = ROOT / "doc" / "outputs"
FIGURES = ROOT / "doc" / "figures"
FIGURES.mkdir(parents=True, exist_ok=True)

FONT_PATH = Path(r"C:\Windows\Fonts\consola.ttf")
BOLD_PATH = Path(r"C:\Windows\Fonts\consolab.ttf")

BG = (12, 12, 12)
PANEL = (32, 34, 38)
WHITE = (232, 232, 232)
BLUE = (86, 156, 255)
GREEN = (110, 220, 120)
YELLOW = (255, 216, 77)
RED = (255, 95, 95)
GHOST_COLORS = [RED, (95, 175, 255), YELLOW, WHITE]


def text_color(kind, line, index):
    if kind in ("start", "play") and line and all(ch in "|-.+ CG" for ch in line):
        return None
    if kind == "leaderboard":
        if "Leaderboard" in line:
            return BLUE
        if line.startswith("|") and "Bob" in line:
            return YELLOW
        return WHITE
    if kind == "skilltree":
        if line.startswith("+") or line.startswith("+"):
            return BLUE
        if line.startswith("RootSkill"):
            return YELLOW
        if "Total Skills" in line or "Skills Level" in line or "Real Powerful" in line:
            return GREEN
        return WHITE
    if kind == "test":
        if "0 failed" in line:
            return GREEN
        return WHITE
    return WHITE


def render(src, dst, kind, title):
    raw = src.read_bytes()
    try:
        content = raw.decode("utf-8-sig")
    except UnicodeDecodeError:
        content = raw.decode("utf-16")
    lines = content.splitlines()
    while lines and not lines[-1].strip():
        lines.pop()
    font = ImageFont.truetype(str(FONT_PATH), 28)
    bold = ImageFont.truetype(str(BOLD_PATH), 28)
    title_font = ImageFont.truetype(str(BOLD_PATH), 17)
    cell_w = font.getlength("M")
    line_h = 36
    pad = 28
    header_h = 46
    cols = max((len(line) for line in lines), default=1)
    width = max(920, int(cols * cell_w + pad * 2 + 8))
    height = header_h + pad + len(lines) * line_h + pad
    image = Image.new("RGB", (width, height), BG)
    draw = ImageDraw.Draw(image)
    draw.rectangle((0, 0, width, header_h), fill=PANEL)
    for i, color in enumerate(((255, 95, 86), (255, 189, 46), (39, 201, 63))):
        draw.ellipse((18 + i * 22, 16, 30 + i * 22, 28), fill=color)
    draw.text((91, 13), title, font=title_font, fill=(205, 210, 218))
    y = header_h + pad
    for row, line in enumerate(lines):
        color = text_color(kind, line, row)
        if color is None:
            ghost_index = 0
            x = pad
            for ch in line:
                if ch == "C":
                    draw.text((x, y), ch, font=bold, fill=YELLOW)
                elif ch == "G":
                    draw.text((x, y), ch, font=bold, fill=GHOST_COLORS[ghost_index % 4])
                    ghost_index += 1
                elif ch in "|-.+":
                    draw.text((x, y), ch, font=font, fill=BLUE if ch in "|+" else (150, 197, 255))
                elif ch == ".":
                    draw.text((x, y), ch, font=bold, fill=WHITE)
                else:
                    draw.text((x, y), ch, font=font, fill=(60, 60, 60))
                x += cell_w
        else:
            x = pad
            if kind == "skilltree" and ch_has_digits(line):
                for ch in line:
                    c = GREEN if ch.isdigit() else color
                    draw.text((x, y), ch, font=font, fill=c)
                    x += cell_w
            elif kind in ("start", "play") and (line.startswith("Name:") or line.startswith("Dots left:")):
                for ch in line:
                    c = GREEN if ch.isdigit() else color
                    draw.text((x, y), ch, font=font, fill=c)
                    x += cell_w
            else:
                draw.text((pad, y), line, font=font, fill=color)
        y += line_h
    image.save(dst)


def ch_has_digits(line):
    return any(ch.isdigit() for ch in line)


def main():
    jobs = [
        ("demo_start.txt", "fig1_game_start.png", "start", "Pacman Data Structure Edition - Initial Frame"),
        ("demo_play.txt", "fig2_game_play.png", "play", "Pacman Data Structure Edition - After Eating Dots"),
        ("demo_leaderboard.txt", "fig3_leaderboard.png", "leaderboard", "Leaderboard - Descending Score Order"),
        ("demo_skilltree.txt", "fig4_skilltree.png", "skilltree", "Binary Skill Tree - Traversal and Statistics"),
        ("selftest.txt", "fig5_selftest.png", "test", "Automated Self-Test Summary"),
    ]
    for src_name, dst_name, kind, title in jobs:
        render(OUTPUTS / src_name, FIGURES / dst_name, kind, title)
        print(FIGURES / dst_name)


if __name__ == "__main__":
    main()
