#!/usr/bin/env python3
"""Build MANUAL.pdf from MANUAL.md using reportlab.

This is a small Markdown-subset renderer tailored to this manual:
headings, paragraphs, bullet/numbered lists, fenced code blocks, pipe tables,
horizontal rules, inline bold/italic/code, a title page, a table of contents
with page numbers, and page headers/footers.

Usage:
    pip install reportlab
    python scripts/build_manual_pdf.py [source.md] [output.pdf]

Fonts: Segoe UI and Consolas are used when present (Windows); otherwise the
built-in Helvetica/Courier are used.
"""

from __future__ import annotations

import os
import re
import sys
from pathlib import Path

try:
    from reportlab.lib import colors
    from reportlab.lib.enums import TA_CENTER, TA_LEFT
    from reportlab.lib.pagesizes import A4
    from reportlab.lib.styles import ParagraphStyle
    from reportlab.lib.units import mm
    from reportlab.pdfbase import pdfmetrics
    from reportlab.pdfbase.ttfonts import TTFont
    from reportlab.platypus import (
        BaseDocTemplate, Frame, KeepTogether, NextPageTemplate, PageBreak,
        PageTemplate, Paragraph, Preformatted, Spacer, Table, TableStyle,
        XPreformatted,
    )
    from reportlab.platypus.flowables import HRFlowable
    from reportlab.platypus.tableofcontents import TableOfContents
except ImportError:  # pragma: no cover
    sys.exit("reportlab is required: pip install reportlab")

ROOT = Path(__file__).resolve().parent.parent
SRC = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "MANUAL.md"
OUT = Path(sys.argv[2]) if len(sys.argv) > 2 else ROOT / "MANUAL.pdf"

PAGE_W, PAGE_H = A4
MARGIN = 18 * mm
AVAIL = PAGE_W - 2 * MARGIN

NAVY = colors.HexColor("#16324F")
BLUE = colors.HexColor("#1F4E79")
STEEL = colors.HexColor("#2E5C8A")
INK = colors.HexColor("#1F2328")
MUTED = colors.HexColor("#5B6770")
CODE_BG = colors.HexColor("#F6F8FA")
RULE = colors.HexColor("#C7D3DF")
ACCENT = colors.HexColor("#2E6DA4")


# ---------------------------------------------------------------------------
# Fonts
# ---------------------------------------------------------------------------
def register_fonts() -> tuple[str, str, str, str, str]:
    win = Path(os.environ.get("WINDIR", r"C:\Windows")) / "Fonts"
    regular = win / "segoeui.ttf"
    bold = win / "segoeuib.ttf"
    italic = win / "segoeuii.ttf"
    mono = win / "consola.ttf"
    if all(p.is_file() for p in (regular, bold, italic, mono)):
        pdfmetrics.registerFont(TTFont("Body", str(regular)))
        pdfmetrics.registerFont(TTFont("BodyBold", str(bold)))
        pdfmetrics.registerFont(TTFont("BodyItalic", str(italic)))
        pdfmetrics.registerFont(TTFont("Mono", str(mono)))
        pdfmetrics.registerFontFamily(
            "Body", normal="Body", bold="BodyBold",
            italic="BodyItalic", boldItalic="BodyBold",
        )
        return "Body", "BodyBold", "BodyItalic", "Mono", "Mono"
    return "Helvetica", "Helvetica-Bold", "Helvetica-Oblique", "Courier", "Courier"


BODY, BOLD, ITALIC, MONO, MONO_BOLD = register_fonts()


# ---------------------------------------------------------------------------
# Styles
# ---------------------------------------------------------------------------
styles = {
    "title": ParagraphStyle(
        "Title", fontName=BOLD, fontSize=30, leading=36, textColor=NAVY,
        alignment=TA_CENTER, spaceAfter=10,
    ),
    "subtitle": ParagraphStyle(
        "Subtitle", fontName=BODY, fontSize=13.5, leading=19,
        textColor=STEEL, alignment=TA_CENTER, spaceAfter=4,
    ),
    "titlenote": ParagraphStyle(
        "TitleNote", fontName=BODY, fontSize=9.5, leading=14,
        textColor=MUTED, alignment=TA_CENTER,
    ),
    "H1": ParagraphStyle(
        "H1", fontName=BOLD, fontSize=20, leading=25, textColor=NAVY,
        spaceBefore=2, spaceAfter=12, keepWithNext=1,
    ),
    "H2": ParagraphStyle(
        "H2", fontName=BOLD, fontSize=14, leading=18.5, textColor=BLUE,
        spaceBefore=15, spaceAfter=6, keepWithNext=1,
    ),
    "H3": ParagraphStyle(
        "H3", fontName=BOLD, fontSize=11.6, leading=15, textColor=STEEL,
        spaceBefore=11, spaceAfter=4, keepWithNext=1,
    ),
    "H4": ParagraphStyle(
        "H4", fontName=BOLD, fontSize=10.3, leading=13.5, textColor=STEEL,
        spaceBefore=8, spaceAfter=3, keepWithNext=1,
    ),
    "body": ParagraphStyle(
        "Body", fontName=BODY, fontSize=9.9, leading=14.2, textColor=INK,
        spaceAfter=6, alignment=TA_LEFT,
    ),
    "bullet": ParagraphStyle(
        "Bullet", fontName=BODY, fontSize=9.8, leading=13.8, textColor=INK,
        spaceAfter=2.5, leftIndent=16, bulletIndent=4,
    ),
    "number": ParagraphStyle(
        "Number", fontName=BODY, fontSize=9.8, leading=13.8, textColor=INK,
        spaceAfter=2.5, leftIndent=20, bulletIndent=4,
    ),
    "quote": ParagraphStyle(
        "Quote", fontName=ITALIC, fontSize=9.7, leading=14, textColor=MUTED,
        leftIndent=14, spaceAfter=7,
    ),
    "code": ParagraphStyle(
        "Code", fontName=MONO, fontSize=8.25, leading=10.3, textColor=INK,
    ),
    "cell": ParagraphStyle(
        "Cell", fontName=BODY, fontSize=8.0, leading=10.2, textColor=INK,
    ),
    "cellhdr": ParagraphStyle(
        "CellHdr", fontName=BOLD, fontSize=8.0, leading=10.2,
        textColor=colors.white,
    ),
    "tochead": ParagraphStyle(
        "TOCHead", fontName=BOLD, fontSize=20, leading=25, textColor=NAVY,
        spaceAfter=14,
    ),
    "toc0": ParagraphStyle(
        "TOC0", fontName=BOLD, fontSize=9.6, leading=15, textColor=NAVY,
        leftIndent=0, firstLineIndent=0, spaceBefore=3,
    ),
    "toc1": ParagraphStyle(
        "TOC1", fontName=BODY, fontSize=8.8, leading=12.6, textColor=INK,
        leftIndent=18, firstLineIndent=0,
    ),
}


# ---------------------------------------------------------------------------
# Inline markup
# ---------------------------------------------------------------------------
def esc(text: str) -> str:
    return (text.replace("&", "&amp;")
                .replace("<", "&lt;")
                .replace(">", "&gt;"))


def inline(text: str, code_color: str = "#A31515") -> str:
    """Convert `code`, **bold**, *italic* into reportlab markup, safely."""
    spans: list[str] = []

    def keep(match: re.Match[str]) -> str:
        spans.append(match.group(1))
        return f"\x00{len(spans) - 1}\x00"

    text = re.sub(r"`([^`]+)`", keep, text)
    text = esc(text)
    text = re.sub(r"\*\*(.+?)\*\*", r"<b>\1</b>", text)
    text = re.sub(r"(?<!\*)\*(?!\*)(.+?)(?<!\*)\*(?!\*)", r"<i>\1</i>", text)

    def restore(match: re.Match[str]) -> str:
        value = esc(spans[int(match.group(1))])
        return (f'<font face="{MONO}" color="{code_color}">'
                f'{value}</font>')

    return re.sub("\x00(\\d+)\x00", restore, text)


def plain(text: str) -> str:
    return re.sub(r"[`*]", "", text)


# ---------------------------------------------------------------------------
# Block parser
# ---------------------------------------------------------------------------
def wrap_code(code: str, width: int = 96) -> str:
    out: list[str] = []
    for line in code.split("\n"):
        if len(line) <= width:
            out.append(line)
            continue
        indent = len(line) - len(line.lstrip(" "))
        pad = " " * min(indent + 4, width - 20)
        rest = line
        first = True
        while len(rest) > width:
            cut = rest.rfind(" ", 0, width)
            if cut < width // 2:
                cut = width
            chunk, rest = rest[:cut], rest[cut:].lstrip(" ")
            out.append(chunk if first else pad + chunk)
            first = False
        out.append(rest if first else pad + rest)
    return "\n".join(out)


def is_list(line: str) -> bool:
    return bool(re.match(r"^\s*(?:[-*]|\d+\.)\s+", line))


def is_block_start(line: str) -> bool:
    s = line.strip()
    return (s == "---" or s.startswith("```") or line.lstrip().startswith("|")
            or re.match(r"^#{1,4}\s", line) is not None or is_list(line))


def parse(md: str):
    lines = md.replace("\r\n", "\n").split("\n")
    blocks = []
    i = 0
    n = len(lines)

    while i < n:
        line = lines[i]

        if line.strip() == "":
            i += 1
            continue

        if line.strip() == "---":
            blocks.append(("hr", None))
            i += 1
            continue

        if line.startswith("```"):
            i += 1
            code: list[str] = []
            while i < n and not lines[i].startswith("```"):
                code.append(lines[i])
                i += 1
            i += 1
            blocks.append(("code", "\n".join(code)))
            continue

        m = re.match(r"^(#{1,4})\s+(.*)$", line)
        if m:
            blocks.append((f"h{len(m.group(1))}", m.group(2).strip()))
            i += 1
            continue

        if line.lstrip().startswith("|"):
            rows: list[list[str]] = []
            while i < n and lines[i].lstrip().startswith("|"):
                raw = lines[i].strip()
                if raw.startswith("|"):
                    raw = raw[1:]
                if raw.endswith("|"):
                    raw = raw[:-1]
                cells = [c.strip() for c in raw.split("|")]
                rows.append(cells)
                i += 1
            # Drop the separator row (--- / :---:)
            if len(rows) >= 2 and all(
                re.fullmatch(r":?-{2,}:?", c) for c in rows[1] if c != ""
            ):
                rows.pop(1)
            blocks.append(("table", rows))
            continue

        if is_list(line):
            items = []
            while i < n:
                cur = lines[i]
                m2 = re.match(r"^(\s*)([-*]|\d+\.)\s+(.*)$", cur)
                if m2:
                    indent = len(m2.group(1))
                    ordered = m2.group(2)[0].isdigit()
                    text = m2.group(3).strip()
                    items.append([indent // 2, ordered, text, m2.group(2)])
                    i += 1
                elif (cur.strip() and not is_block_start(cur)
                      and cur.startswith(" ") and items):
                    items[-1][2] += " " + cur.strip()
                    i += 1
                else:
                    break
            blocks.append(("list", items))
            continue

        if line.startswith("> "):
            text = line[2:].strip()
            i += 1
            while i < n and lines[i].startswith("> "):
                text += " " + lines[i][2:].strip()
                i += 1
            blocks.append(("quote", text))
            continue

        # Paragraph: join until blank or a block opener
        parts = [line.strip()]
        i += 1
        while (i < n and lines[i].strip() != ""
               and not is_block_start(lines[i])):
            parts.append(lines[i].strip())
            i += 1
        blocks.append(("p", " ".join(parts)))

    return blocks


# ---------------------------------------------------------------------------
# Table rendering
# ---------------------------------------------------------------------------
def make_table(rows: list[list[str]]):
    ncols = max(len(r) for r in rows)
    rows = [r + [""] * (ncols - len(r)) for r in rows]

    weights = []
    for c in range(ncols):
        longest = max(len(plain(r[c])) for r in rows)
        weights.append(max(9, min(longest, 58)))
    total = sum(weights)
    widths = [AVAIL * w / total for w in weights]

    data = []
    for ridx, row in enumerate(rows):
        if ridx == 0:
            style = styles["cellhdr"]
            data.append([Paragraph(inline(cell, "#FFD9A0"), style) for cell in row])
        else:
            style = styles["cell"]
            data.append([Paragraph(inline(cell), style) for cell in row])

    table = Table(data, colWidths=widths, repeatRows=1, hAlign="LEFT")
    table.setStyle(TableStyle([
        ("BACKGROUND", (0, 0), (-1, 0), NAVY),
        ("TEXTCOLOR", (0, 0), (-1, 0), colors.white),
        ("ROWBACKGROUNDS", (0, 1), (-1, -1), [colors.white, colors.HexColor("#F2F6FA")]),
        ("GRID", (0, 0), (-1, -1), 0.4, RULE),
        ("VALIGN", (0, 0), (-1, -1), "TOP"),
        ("LEFTPADDING", (0, 0), (-1, -1), 4),
        ("RIGHTPADDING", (0, 0), (-1, -1), 4),
        ("TOPPADDING", (0, 0), (-1, -1), 3),
        ("BOTTOMPADDING", (0, 0), (-1, -1), 3),
    ]))
    return table


def make_code(code: str):
    """Chunk long code so every table row fits on a page."""
    lines = wrap_code(code).split("\n")
    chunks = [lines[k:k + 44] for k in range(0, len(lines), 44)] or [[""]]
    flow = []
    for chunk in chunks:
        text = XPreformatted(esc("\n".join(chunk)), styles["code"])
        table = Table([[text]], colWidths=[AVAIL], hAlign="LEFT")
        table.setStyle(TableStyle([
            ("BACKGROUND", (0, 0), (-1, -1), CODE_BG),
            ("LINEBEFORE", (0, 0), (0, -1), 2.4, ACCENT),
            ("LEFTPADDING", (0, 0), (-1, -1), 7),
            ("RIGHTPADDING", (0, 0), (-1, -1), 7),
            ("TOPPADDING", (0, 0), (-1, -1), 5),
            ("BOTTOMPADDING", (0, 0), (-1, -1), 5),
        ]))
        flow.append(table)
    flow.append(Spacer(1, 7))
    return flow


# ---------------------------------------------------------------------------
# Document with TOC support
# ---------------------------------------------------------------------------
class ManualDoc(BaseDocTemplate):
    def afterFlowable(self, flowable):
        if isinstance(flowable, Paragraph):
            name = flowable.style.name
            if name in ("H1", "H2"):
                level = 0 if name == "H1" else 1
                text = plain(flowable.getPlainText())
                self.notify("TOCEntry", (level, text, self.page))


def on_page(canvas, doc):
    canvas.saveState()
    if doc.page == 1:
        canvas.setFillColor(NAVY)
        canvas.rect(0, PAGE_H - 14 * mm, PAGE_W, 14 * mm, stroke=0, fill=1)
        canvas.setFillColor(colors.HexColor("#E8EEF5"))
        canvas.rect(0, PAGE_H - 16 * mm, PAGE_W, 2 * mm, stroke=0, fill=1)
    else:
        canvas.setFont(BODY, 7.5)
        canvas.setFillColor(MUTED)
        canvas.drawString(MARGIN, PAGE_H - 12 * mm,
                          "Face Identification on an FPGA - Student Manual")
        canvas.drawRightString(PAGE_W - MARGIN, PAGE_H - 12 * mm, "face_id_ise")
        canvas.setStrokeColor(RULE)
        canvas.setLineWidth(0.4)
        canvas.line(MARGIN, PAGE_H - 14.2 * mm, PAGE_W - MARGIN, PAGE_H - 14.2 * mm)
        canvas.setFont(BODY, 8)
        canvas.drawCentredString(PAGE_W / 2, 10 * mm, f"Page {doc.page}")
        canvas.setStrokeColor(RULE)
        canvas.line(MARGIN, 14 * mm, PAGE_W - MARGIN, 14 * mm)
    canvas.restoreState()


def build(md: str):
    lines = md.replace("\r\n", "\n").split("\n")
    title_lines: list[str] = []
    idx = 0
    while idx < len(lines) and lines[idx].startswith("% "):
        title_lines.append(lines[idx][2:].strip())
        idx += 1
    body = "\n".join(lines[idx:])
    blocks = parse(body)

    doc = ManualDoc(
        str(OUT), pagesize=A4,
        leftMargin=MARGIN, rightMargin=MARGIN,
        topMargin=20 * mm, bottomMargin=18 * mm,
        title="Face Identification on an FPGA - Student Manual",
        author="face_id_ise project manual",
        subject="VHDL, Xilinx ISE 14.7, SAD nearest-neighbour face identification",
    )
    frame = Frame(MARGIN, 18 * mm, AVAIL, PAGE_H - 38 * mm, id="normal")
    doc.addPageTemplates([PageTemplate(id="main", frames=[frame], onPage=on_page)])

    story: list = []

    # ---- title page ----
    if title_lines:
        story.append(Spacer(1, 58 * mm))
        story.append(Paragraph(esc(title_lines[0]), styles["title"]))
        story.append(Spacer(1, 4 * mm))
        for extra in title_lines[1:3]:
            story.append(Paragraph(esc(extra), styles["subtitle"]))
        story.append(Spacer(1, 6 * mm))
        story.append(HRFlowable(width="55%", thickness=1.2, color=ACCENT,
                                spaceBefore=4, spaceAfter=14, hAlign="CENTER"))
        if len(title_lines) > 3:
            story.append(Paragraph(esc(title_lines[3]), styles["titlenote"]))
        story.append(Spacer(1, 18 * mm))
        story.append(Paragraph(
            "A complete walkthrough: how the circuit works, how the VHDL is "
            "written, how to simulate it in Visual Studio Code, and how to "
            "synthesise and program it with Xilinx ISE 14.7.",
            styles["titlenote"]))
        story.append(Spacer(1, 10 * mm))
        story.append(Paragraph(
            "Verified on this machine: GHDL 6.0.0 - all 11 testbenches reach "
            "SIM OK - regression 192/200 = 96.00%.",
            styles["titlenote"]))
    story.append(PageBreak())

    # ---- contents ----
    story.append(Paragraph("Contents", styles["tochead"]))
    toc = TableOfContents()
    toc.levelStyles = [styles["toc0"], styles["toc1"]]
    toc.dotsMinLevel = 0
    story.append(toc)
    story.append(PageBreak())

    # ---- body ----
    first_h1 = True
    for kind, value in blocks:
        if kind == "h1":
            if not first_h1:
                story.append(PageBreak())
            first_h1 = False
            story.append(Paragraph(inline(value), styles["H1"]))
        elif kind == "h2":
            story.append(Paragraph(inline(value), styles["H2"]))
        elif kind == "h3":
            story.append(Paragraph(inline(value), styles["H3"]))
        elif kind == "h4":
            story.append(Paragraph(inline(value), styles["H4"]))
        elif kind == "p":
            story.append(Paragraph(inline(value), styles["body"]))
        elif kind == "quote":
            story.append(Paragraph(inline(value), styles["quote"]))
        elif kind == "hr":
            story.append(HRFlowable(width="100%", thickness=0.6, color=RULE,
                                    spaceBefore=5, spaceAfter=9))
        elif kind == "code":
            story.extend(make_code(value))
        elif kind == "table":
            if value:
                story.append(Spacer(1, 2))
                story.append(make_table(value))
                story.append(Spacer(1, 9))
        elif kind == "list":
            for level, ordered, text, marker in value:
                if ordered:
                    style = ParagraphStyle(
                        f"num{level}", parent=styles["number"],
                        leftIndent=20 + level * 14,
                        bulletIndent=4 + level * 14,
                    )
                    bullet = marker
                else:
                    style = ParagraphStyle(
                        f"bul{level}", parent=styles["bullet"],
                        leftIndent=16 + level * 14,
                        bulletIndent=4 + level * 14,
                    )
                    bullet = "\u2022" if level == 0 else "\u2013"
                story.append(Paragraph(inline(text), style, bulletText=bullet))

    doc.multiBuild(story)
    return doc


def main() -> int:
    if not SRC.is_file():
        sys.exit(f"Source not found: {SRC}")
    md = SRC.read_text(encoding="utf-8")
    build(md)
    size = OUT.stat().st_size
    print(f"Wrote {OUT} ({size / 1024:.1f} KiB)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
