#!/usr/bin/env python3
"""Writes the guide as docs/auto-waaave-guide.md, .html and .pdf.

    docs/guide/make_guide.py

The text is in content.py. Edit that, never the three files made from it.
The PDF is printed by Google Chrome. Set CHROME if it is somewhere else.
"""
import base64
import html
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from content import BUTTONS, KNOBS, PAGES, PARTS, SLIDERS, SUBTITLE, TITLE

HERE = Path(__file__).resolve().parent
OUT = HERE.parent / "auto-waaave-guide"
CHROME = os.environ.get("CHROME", "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome")

KINDS = {"TAP": "#ff3d6e", "TURN": "#0a9fe0", "SLIDE": "#7a3cf0", "LOOK": "#14ad63", "DO": "#22222c"}

# ---- the drawing of the controller -----------------------------------------
# name: (x, y, width, height) of each button, and (x, y) of each knob and slider
BUTTON_AT = {"CLEAR": (22, 62, 34, 18), "RESET": (62, 62, 34, 18),
             "WRAP": (22, 104, 34, 18), "SET": (84, 104, 34, 18), "MARKL": (124, 104, 34, 18), "MARKR": (164, 104, 34, 18),
             "LOW": (22, 146, 34, 26), "MID": (58, 146, 34, 26), "HIGH": (94, 146, 34, 26),
             "PLAY": (130, 146, 34, 26), "REC": (166, 146, 34, 26)}
FACE = {"CLEAR": "◀", "RESET": "▶", "WRAP": "CYC", "SET": "SET", "MARKL": "◀", "MARKR": "▶",
        "LOW": "◀◀", "MID": "▶▶", "HIGH": "■", "PLAY": "▶", "REC": "●"}
KNOB_AT, SLIDER_AT = {}, {}
for n in range(8):
    left = 222 + n * 67
    KNOB_AT[f"K{n + 1}"] = (left + 40, 40)
    SLIDER_AT[f"F{n + 1}"] = (left + 46, 78, 104)        # x, top, travel
    for row, letter in enumerate("SMR"):
        BUTTON_AT[f"{letter}{n + 1}"] = (left + 4, 84 + row * 34, 22, 18)
        FACE[f"{letter}{n + 1}"] = letter


def controller(marks=(), lit=(), at=None, labels=False):
    """marks: (number, control, kind). at: positions 0 to 127, otherwise resting."""
    at = at or {}
    o = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 -26 772 238" font-family="Arial, Helvetica, sans-serif">',
         '<rect x="4" y="4" width="764" height="196" rx="14" fill="#eceef2" stroke="#22222c" stroke-width="3"/>',
         '<text x="22" y="34" font-size="13" font-weight="bold" fill="#555b68">nanoKONTROL2</text>']
    small = lambda x, y, t: f'<text x="{x}" y="{y}" font-size="9" fill="#555b68" text-anchor="middle">{t}</text>'
    o += [small(59, 56, "TRACK"), small(39, 98, "CYCLE"), small(141, 98, "MARKER")]
    for name, (x, y, w, h) in BUTTON_AT.items():
        on = name in lit
        o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="4" fill="{"#ff3b30" if on else "#33343f"}"'
                 f'{" stroke=%s stroke-width=%s" % (chr(34) + "#ffb3ad" + chr(34), chr(34) + "3" + chr(34)) if on else ""}/>')
        size = 9 if name in ("WRAP", "SET") else 11
        o.append(f'<text x="{x + w / 2}" y="{y + h / 2 + 4}" font-size="{size}" fill="#fff" text-anchor="middle">{FACE[name]}&#xFE0E;</text>'
                 if FACE[name] in "◀◀▶▶■●" else
                 f'<text x="{x + w / 2}" y="{y + h / 2 + 4}" font-size="{size}" font-weight="bold" fill="#fff" text-anchor="middle">{FACE[name]}</text>')
    two_way = {name for name, c in {**KNOBS, **SLIDERS}.items() if c["two_way"]}
    for name, (x, y) in KNOB_AT.items():
        v = at.get(name, 64 if name in two_way else 0)
        o.append(f'<circle cx="{x}" cy="{y}" r="16" fill="#33343f"/>'
                 f'<line x1="{x}" y1="{y - 4}" x2="{x}" y2="{y - 14}" stroke="{"#ffd23f" if name in at else "#fff"}" stroke-width="4" '
                 f'stroke-linecap="round" transform="rotate({-135 + 270 * v / 127:.0f} {x} {y})"/>')
    for name, (x, top, travel) in SLIDER_AT.items():
        v = at.get(name, 64 if name in two_way else 0)
        o.append(f'<rect x="{x - 2.5}" y="{top}" width="5" height="{travel + 6}" rx="2.5" fill="#9aa0ad"/>')
        if name in two_way:
            o.append(f'<line x1="{x - 11}" x2="{x + 11}" y1="{top + 3 + travel / 2}" y2="{top + 3 + travel / 2}" stroke="#9aa0ad" stroke-width="2"/>')
        o.append(f'<rect x="{x - 10}" y="{top + 3 + travel * (1 - v / 127) - 8:.0f}" width="20" height="16" rx="3" '
                 f'fill="{"#ffd23f" if name in at else "#33343f"}" stroke="#22222c"/>')
    if labels:
        for n in range(8):
            x = 222 + n * 67 + 40
            o.append(f'<text x="{x}" y="-8" font-size="16" font-weight="bold" fill="#ff6a1a" text-anchor="middle">{n + 1}</text>')
    badges = []                         # drawn last, so that no outline covers them
    for number, name, kind in marks:
        colour = KINDS[kind]
        if name in KNOB_AT:
            x, y = KNOB_AT[name]
            o.append(f'<circle cx="{x}" cy="{y}" r="21" fill="none" stroke="{colour}" stroke-width="4"/>')
            bx, by = x + 21, y - 21
        elif name in SLIDER_AT:
            x, top, travel = SLIDER_AT[name]
            o.append(f'<rect x="{x - 14}" y="{top - 8}" width="28" height="{travel + 22}" rx="8" fill="none" stroke="{colour}" stroke-width="4"/>')
            bx, by = x + 14, top - 6
        else:
            x, y, w, h = BUTTON_AT[name]
            o.append(f'<rect x="{x - 4}" y="{y - 4}" width="{w + 8}" height="{h + 8}" rx="7" fill="none" stroke="{colour}" stroke-width="4"/>')
            bx, by = (x - 11, y + h / 2) if x > 210 else (x + w / 2, y - 12)      # left of S, M and R
        badges.append(f'<circle cx="{bx}" cy="{by}" r="11" fill="{colour}" stroke="#fff" stroke-width="2"/>'
                 f'<text x="{bx}" y="{by + 5}" font-size="14" font-weight="bold" fill="#fff" text-anchor="middle">{number}</text>')
    return "".join(o + badges) + "</svg>"


# ---- text ------------------------------------------------------------------
def pill(name):
    if name in KNOBS:
        return "knob", f"KNOB {name[1]} {KNOBS[name]['short']}"
    if name in SLIDERS:
        return "slider", f"SLIDER {name[1]} {SLIDERS[name]['short']}"
    return "button", BUTTONS.get(name, name)


def to_html(text):
    text = html.escape(text, quote=False)
    text = re.sub(r"\{(\w+)\}", lambda m: '<span class="pill %s">%s</span>' % pill(m[1]), text)
    text = re.sub(r"`(.+?)`", r"<code>\1</code>", text)
    text = re.sub(r"\[(.+?)\]\((.+?)\)", r'<a href="\2">\1</a>', text)
    return re.sub(r"\*\*(.+?)\*\*", r"<b>\1</b>", text)


def to_md(text):
    return re.sub(r"\{(\w+)\}", lambda m: "`%s`" % pill(m[1])[1], text)


def to_plain(text):
    return html.escape(to_md(text).replace("`", "").replace("**", ""))


def data_uri(path, kind):
    return f"data:{kind};base64," + base64.b64encode(path.read_bytes()).decode()


# ---- blocks: each returns (html, markdown) ---------------------------------
def block(b, page, count):
    kind, a = b[0], b[1:]
    if kind == "p":
        return f"<p>{to_html(a[0])}</p>", to_md(a[0])
    if kind == "h":
        return f"<h3>{to_html(a[0])}</h3>", "### " + to_md(a[0])
    if kind == "steps":
        items = "".join(f'<li style="--c:{KINDS[k]}"><i>{n}</i><div><em>{k}</em> {to_html(t)}</div></li>' for n, (k, t) in enumerate(a[0], 1))
        return f'<ol class="steps">{items}</ol>', "\n".join(f"{n}. **{k}** {to_md(t)}" for n, (k, t) in enumerate(a[0], 1))
    if kind == "controller":
        svg = controller(**a[0])
        name = f"controller-{page}-{count}.svg"
        (HERE / "img" / name).write_text(svg)
        return f'<div class="controller">{svg}</div>', f"![{a[1]}](guide/img/{name})"
    if kind == "pictures":
        cells = "".join(f'<figure><img alt="{to_plain(c)}" src="{data_uri(HERE / "img" / (f + ".jpg"), "image/jpeg")}"><figcaption>{to_html(c)}</figcaption></figure>'
                        for f, c in a[0])
        md = ("| " + " | ".join(to_md(c) for _, c in a[0]) + " |\n|" + "---|" * len(a[0]) + "\n| "
              + " | ".join(f"![{to_plain(c)}](guide/img/{f}.jpg)" for f, c in a[0]) + " |")
        return f'<div class="pictures n{len(a[0])}">{cells}</div>', md
    if kind in ("tip", "oops"):
        sign = {"tip": "★", "oops": "!"}[kind]
        return (f'<div class="box {kind}"><h4>{sign} {to_html(a[0])}</h4><p>{to_html(a[1])}</p></div>',
                f"> **{sign} {to_md(a[0])}**\n>\n> {to_md(a[1])}")
    if kind == "try":
        items = "".join(f"<li>{to_html(t)}</li>" for t in a[1])
        return (f'<div class="box mission"><h4>★ TRY IT: {to_html(a[0])}</h4><ul>{items}</ul></div>',
                f"**★ TRY IT: {to_md(a[0])}**\n\n" + "\n".join(f"- [ ] {to_md(t)}" for t in a[1]))
    if kind == "cards":
        items = "".join(f"<div><h4>{to_html(t)}</h4><p>{to_html(x)}</p></div>" for t, x in a[0])
        return f'<div class="cards">{items}</div>', "\n".join(f"- **{to_md(t)}:** {to_md(x)}" for t, x in a[0])
    if kind == "table":
        head, rows = a[0], a[1]
        h = "".join(f"<th>{to_html(c)}</th>" for c in head)
        r = "".join("<tr>" + "".join(f"<td>{to_html(c)}</td>" for c in row) + "</tr>" for row in rows)
        md = "\n".join("| " + " | ".join(to_md(c) for c in row) + " |" for row in [head, ["---"] * len(head)] + rows)
        return f"<table><tr>{h}</tr>{r}</table>", md
    raise ValueError(kind)


CSS = """
@font-face{font-family:Fredoka;font-weight:600;src:url(%s)}
@font-face{font-family:Poppins;font-weight:400;src:url(%s)}
@font-face{font-family:Poppins;font-weight:600;src:url(%s)}
@page{size:A4;margin:0}
*{box-sizing:border-box;-webkit-print-color-adjust:exact;print-color-adjust:exact}
body{margin:0;background:#d9dbe2;color:#22222c;font:400 10.5pt/1.48 Poppins,sans-serif}
.page{position:relative;width:210mm;min-height:297mm;margin:8mm auto;padding:17mm 17mm 14mm;background:#fff;overflow:hidden}
.bar{position:absolute;inset:0 0 auto;height:9mm;background:var(--part);color:#fff;font:600 8pt/9mm Poppins;letter-spacing:.12em;padding-left:17mm;text-transform:uppercase}
.no{position:absolute;bottom:6mm;left:50%%;transform:translateX(-50%%);background:var(--part);color:#fff;border-radius:9px;padding:0 10px;font:600 8pt/18px Poppins}
h1,h2,h3,h4{font-family:Fredoka,sans-serif;font-weight:600;line-height:1.15;margin:0}
h2{font-size:28pt;margin-bottom:5mm}h2:after{content:"";display:block;width:22mm;height:2mm;border-radius:1mm;background:var(--part);margin-top:2.5mm}
h3{font-size:15pt;margin:5mm 0 2mm}p{margin:0 0 3mm}b{font-weight:600}
code{background:#111;color:#7dffb0;border-radius:3px;padding:1px 5px;font-size:.85em}
a{color:#1f5fe0}
.pill{display:inline-block;white-space:nowrap;font:600 .74em/1.5 Poppins;padding:0 7px;border-radius:5px;vertical-align:.08em;background:#33343f;color:#fff}
.pill.knob{background:#fff;color:#22222c;border-radius:12px;box-shadow:inset 0 0 0 1.5px #0a9fe0}
.pill.slider{background:#fff;color:#22222c;border-radius:4px;box-shadow:inset 0 0 0 1.5px #7a3cf0}
.steps{list-style:none;padding:0;margin:3mm 0;columns:2;column-gap:8mm}
.steps li{display:flex;gap:3mm;break-inside:avoid;margin-bottom:3mm}
.steps i{flex:none;width:8mm;height:8mm;border-radius:50%%;background:var(--c);color:#fff;font:600 12pt/8mm Fredoka;text-align:center}
.steps em{font:600 7.5pt/1.5 Poppins;color:var(--c);border:1.5px solid var(--c);border-radius:9px;padding:0 6px;margin-right:2px}
.controller{margin:3mm 0}.controller svg{display:block;width:100%%}
.pictures{display:grid;gap:4mm;margin:3mm 0}.n1{grid-template-columns:36%%;justify-content:center}.n2{grid-template-columns:36%% 36%%;justify-content:center}.n3{grid-template-columns:repeat(3,1fr)}.n4{grid-template-columns:repeat(4,1fr)}
figure{margin:0}img{display:block;width:100%%;border-radius:3mm}figcaption{text-align:center;font-size:9pt;margin-top:1mm}
.box{border:2px solid;border-radius:4mm;padding:3.5mm 5mm;margin:3.5mm 0;font-size:10pt;break-inside:avoid}.box h4{font-size:11.5pt;margin-bottom:1mm}.box p{margin:0}
.tip{background:#eaf3ff;border-color:#2f7bff}.tip h4{color:#1f5fe0}.oops{background:#ffefef;border-color:#ff3d6e}.oops h4{color:#d81e50}
.mission{background:#fff8df;border:2px dashed #dfa800}.mission h4{color:#8a6700}.mission ul{list-style:none;padding:0;margin:0}
.mission li{padding-left:7mm;position:relative;margin:1.2mm 0}.mission li:before{content:"";position:absolute;left:0;top:.9mm;width:3.6mm;height:3.6mm;border:1.6px solid #8a6700;border-radius:1mm}
.cards{display:grid;grid-template-columns:1fr 1fr;gap:4mm;margin:3mm 0}.cards div{border:1.5px solid #dcdee5;border-radius:4mm;padding:3.5mm 4.5mm}.cards h4{font-size:12.5pt;margin-bottom:1mm}.cards p{margin:0;font-size:10pt}
table{border-collapse:collapse;width:100%%;font-size:9pt;line-height:1.4;margin:2mm 0 3mm}th{text-align:left;font:600 9pt Poppins;border-bottom:2px solid var(--part);padding:1mm 2mm}td{border-bottom:1px solid #e3e5ea;padding:1.25mm 2mm;vertical-align:top}td:first-child{font-weight:600}
.cover,.part{color:#fff;background:var(--part)}
.cover{background:#0d0d12;text-align:center;padding-top:34mm}.cover h1{font-size:56pt}.cover p{font-size:15pt;color:#c9ccd6}.cover .n1{grid-template-columns:70%%;margin:12mm 0}.cover small{position:absolute;inset:auto 0 14mm;color:#8d91a0;font-size:9pt}
.part{padding-top:42mm}.part:before{content:"";position:absolute;right:-30mm;top:-30mm;width:120mm;height:120mm;border-radius:50%%;background:#fff2}.part>*{position:relative}
.part small{font:600 11pt Poppins;letter-spacing:.25em}.part h2{font-size:46pt;margin:4mm 0}.part h2:after{display:none}.part>p{font-size:14pt;max-width:130mm}
.part .will{background:#fff;color:#22222c;border-radius:5mm;padding:7mm;margin-top:22mm;max-width:140mm}.will h4{color:var(--part);font-size:12pt}.will ul{margin:2mm 0 0;padding-left:5mm}
@media print{body{background:none}.page{margin:0;height:297mm;break-after:page}}
@media screen and (max-width:820px){.page{width:auto;min-height:0;margin:0 0 4mm;padding:16mm 5mm 17mm}.bar{padding-left:5mm}.cover small{position:static}.steps{columns:1}.cards,.n2{grid-template-columns:1fr}.n4,.n3{grid-template-columns:1fr 1fr}h2{font-size:24pt}.cover h1,.part h2{font-size:38pt}table{display:block;overflow-x:auto}}
"""


def build():
    fonts = [data_uri(HERE / "fonts" / f, "font/woff2") for f in
             ("fredoka-latin-600-normal.woff2", "poppins-latin-400-normal.woff2", "poppins-latin-600-normal.woff2")]
    for old in (HERE / "img").glob("controller-*.svg"):
        old.unlink()
    pages, md = [], [f"# {TITLE}", SUBTITLE,
                     "Also as [PDF](auto-waaave-guide.pdf) to print and [web page](auto-waaave-guide.html) to download and open.",
                     "![Hue-cycling feedback spiral](guide/img/rainbow.jpg)"]
    cover = block(("pictures", [("rainbow", "")]), 0, 0)[0]
    pages.append(f'<section class="page cover"><h1>{TITLE}</h1><p>{SUBTITLE}</p>{cover}'
                 "<small>For auto_waaave 4.5 with a Korg nanoKONTROL2. Pictures were rendered by the app from a test scene.</small></section>")
    for number, page in enumerate(PAGES, 2):
        part = PARTS[page["part"]]
        style = f'style="--part:{part["colour"]}"'
        if "will" in page:
            items = "".join(f"<li>{to_html(t)}</li>" for t in page["will"])
            pages.append(f'<section class="page part" {style}><small>{part["label"]}</small><h2>{page["title"]}</h2><p>{to_html(page["intro"])}</p>'
                         f'<div class="will"><h4>IN THIS PART</h4><ul>{items}</ul></div></section>')
            md += [f'# {part["label"].capitalize()}: {page["title"]}', to_md(page["intro"])]
            continue
        made = [block(b, number, i) for i, b in enumerate(page["blocks"], 1)]
        pages.append(f'<section class="page" {style}><div class="bar">{part["label"]} · {part["name"]}</div><h2>{page["title"]}</h2>'
                     + "".join(h for h, _ in made) + f'<div class="no">{number}</div></section>')
        md += [f'## {page["title"]}'] + [m for _, m in made]
    OUT.with_suffix(".md").write_text("<!-- Made by guide/make_guide.py from guide/content.py. Edit content.py instead. -->\n\n" + "\n\n".join(md) + "\n")
    OUT.with_suffix(".html").write_text(
        f'<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>{TITLE}</title>'
        f"<style>{CSS % tuple(fonts)}</style>" + "\n".join(pages) + "</html>\n")


def chrome(*args):
    with tempfile.TemporaryDirectory() as profile:
        return subprocess.run([CHROME, "--headless", "--disable-gpu", f"--user-data-dir={profile}", *args],
                              check=True, capture_output=True, text=True, timeout=60).stdout


def check_fit():
    """A page with too much on it would be cut off in the PDF."""
    script = ("<script>document.fonts.ready.then(()=>{document.title='LONG:'+[...document.querySelectorAll('.page')]"
              ".map((p,i)=>[i+1,Math.round((p.scrollHeight-p.clientHeight)||p.offsetHeight-297*96/25.4)]).filter(x=>x[1]>1).join(' ')+';'})</script>")
    with tempfile.TemporaryDirectory() as d:
        f = Path(d) / "check.html"
        f.write_text(OUT.with_suffix(".html").read_text() + script)
        title = re.search(r"LONG:(.*?);", chrome("--window-size=1200,1000", "--virtual-time-budget=5000", "--dump-dom", f.as_uri()))
    if not title:
        sys.exit("could not measure the pages")
    if title[1]:
        sys.exit(f"these pages are too long (page,pixels): {title[1]}")


if __name__ == "__main__":
    build()
    check_fit()
    chrome("--no-pdf-header-footer", f"--print-to-pdf={OUT.with_suffix('.pdf')}", OUT.with_suffix(".html").as_uri())
    print(f"wrote {OUT}.md, .html and .pdf")
