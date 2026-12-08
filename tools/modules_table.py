"""Génère la page « Disponibilité des modules » d'une branche DevI/O.

Source unique : les kits réellement construits par BuildTools\\AllSetupSigned.bat (lignes ``iscc``)
et, pour chacun, le script Inno Setup (.iss) et ses #include : nom d'application, exécutables,
DLL et PDF livrés.
Les .iss présents dans DevIO\\install mais absents d'AllSetupSigned.bat sont signalés sur la sortie
standard (non livrés) ; ils ne figurent pas dans la page.
Aucune information n'est déduite : la catégorie vient uniquement du nom du kit.

Usage : python tools/modules_table.py --src C:\\workspace\\DevIONext17.5 [--version 17.5] [--out docs/disponibilite.md]
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from ie_params import read_kits, read_text  # noqa: E402

REPO = Path(__file__).resolve().parent.parent

# Catégorie selon le nom du kit (ordre significatif).
CATEGORIES = [
    (r"setup_devio\.iss$", "Serveur DevI/O"),
    (r"setup_devio(-studio|-passwordencryption|_configurationxml)", "DevI/O Studio et outils de configuration"),
    (r"setup_devioie", "Interfaces d'échanges"),
    (r"setup_devioic", "Interfaces canal"),
    (r"setup_devio_(\w*server|thingworx)\.iss$", "Interfaces applicatives"),
    (r"setup_devioarchives", "Modules d'archives"),
    (r"", "Autres modules"),
]
# Programme qui enchaîne les autres : décrit dans l'introduction de la page, pas dans les tableaux.
EXCLUDED = {"setup_all.iss"}

SOURCE_RE = re.compile(r"^[ \t]*Source:[ \t]*([^;]+?)[ \t]*;", re.M | re.I)
APPNAME_RE = re.compile(r"^[ \t]*AppName[ \t]*=[ \t]*(.+?)[ \t]*$", re.M | re.I)
INCLUDE_RE = re.compile(r'^[ \t]*#include[ \t]+"([^"]+)"', re.M)


def category(iss: str) -> str:
    stem = iss.lower()
    for pat, name in CATEGORIES:
        if re.match(pat, stem):
            return name
    return "Autres modules"


def iss_texts(iss_path: Path) -> list[str]:
    """Le script puis ses #include (récursivement), pour résoudre {#...} et {cm:...}."""
    out: list[str] = []
    seen: set[Path] = set()

    def walk(f: Path) -> None:
        if f in seen or not f.exists():
            return
        seen.add(f)
        t = read_text(f)
        out.append(t)
        for inc in INCLUDE_RE.findall(t):
            walk(f.parent / inc)

    walk(iss_path)
    return out


def app_name(iss_path: Path) -> str:
    texts = iss_texts(iss_path)
    raw = next((m.group(1) for t in texts for m in [APPNAME_RE.search(t)] if m), None)
    if raw is None:
        return iss_path.stem

    def define(mo: re.Match) -> str:
        pat = re.compile(r'^[ \t]*#define[ \t]+%s[ \t]+"([^"]*)"' % re.escape(mo.group(1)), re.M)
        return next((m.group(1) for t in texts for m in [pat.search(t)] if m), mo.group(0))

    def message(mo: re.Match) -> str:
        pat = re.compile(r"^[ \t]*(?:french\.)?%s[ \t]*=[ \t]*(.+?)[ \t]*$" % re.escape(mo.group(1)), re.M)
        for t in texts:
            for m in pat.finditer(t):
                if not m.group(1).startswith("{"):
                    return m.group(1)
        return mo.group(0)

    raw = re.sub(r"\{#(\w+)\}", define, raw)
    return re.sub(r"\{cm:(\w+)\}", message, raw)


def files(iss_path: Path) -> tuple[list[str], list[str], list[str]]:
    """Exécutables (tout dossier source), bibliothèques DevI/O (dossier ..\\bin) et PDF de documentation.
    Les lignes commentées, les sources génériques (*) et les fichiers tiers (dossier vendors) sont ignorés."""
    exes: list[str] = []
    dlls: list[str] = []
    pdfs: list[str] = []
    for src in SOURCE_RE.findall(read_text(iss_path)):
        src = src.strip('"')
        name = re.split(r"[\\/]", src)[-1]
        if "*" in name or re.search(r"[\\/]vendors[\\/]", src, re.I):
            continue  # sources génériques et outils tiers (redistribuables, utilitaires)
        low = name.lower()
        if low.endswith(".exe"):
            exes.append(name)
        elif low.endswith(".dll") and re.match(r"\.\.[\\/]bin[\\/]", src, re.I):
            dlls.append(name)
        elif low.endswith(".pdf") and "documentation" in src.lower():
            pdfs.append(name)
    return exes, dlls, pdfs


def fmt(items: list[str]) -> str:
    items = sorted(set(items), key=str.lower)
    return ", ".join(f"`{i}`" for i in items) if items else "—"


def build(src: Path, version: str) -> tuple[str, list[str]]:
    inst = src / "DevIO" / "install"
    all_kits = read_kits(src)
    kits = [k for k in all_kits if k.iss.lower() not in EXCLUDED]
    shipped = {k.iss.lower() for k in all_kits}
    lines = [
        "---",
        "module: Disponibilité des modules",
        f"version: '{version}'",
        "revisions:",
        "  - date: 2026-12",
        "    auteur: TECHNILOG",
        f"    modification: Liste établie à partir des programmes d'installation livrés en DevI/O {version}",
        f"    version: '{version}'",
        "---",
        "",
        "# Disponibilité des modules",
        "",
        f"Cette page liste les programmes d'installation livrés avec DevI/O {version}, avec les programmes,"
        " bibliothèques et documents PDF que chacun installe. Le programme `setup_all` installe DevI/O, puis"
        " tous les programmes du dossier `Interfaces` du kit : voir [Installation](Installation/Installation.md).",
        "",
        "**Remarque** : le contenu de votre kit dépend des options commandées ; il ne contient pas"
        " forcément tous les modules de cette liste.",
        "",
    ]
    by_cat: dict[str, list] = {}
    for k in kits:
        by_cat.setdefault(category(k.iss), []).append(k)
    n = 0
    for cat in [c for _, c in CATEGORIES]:
        if cat not in by_cat:
            continue
        n += 1
        lines += [f"## {n}. {cat}", "",
                  "| Programme d'installation | Module | Exécutables | Bibliothèques | Documentation PDF |",
                  "|---|---|---|---|---|"]
        for k in sorted(by_cat[cat], key=lambda k: k.iss.lower()):
            exes, dlls, pdfs = files(inst / k.iss)
            lines.append(f"| `{Path(k.iss).stem}` | `{app_name(inst / k.iss)}` | {fmt(exes)} | {fmt(dlls)} | {fmt(pdfs)} |")
        lines.append("")
    others = sorted(Path(p.name).stem for p in inst.glob("setup_*.iss") if p.name.lower() not in shipped)
    return "\n".join(lines), others


def main(argv=None) -> int:
    sys.stdout.reconfigure(encoding="utf-8")
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--src", required=True, type=Path, help="racine de la branche DevI/O (ex. C:\\workspace\\DevIONext17.5)")
    ap.add_argument("--version", default="17.5")
    ap.add_argument("--out", type=Path, default=REPO / "docs" / "disponibilite.md")
    a = ap.parse_args(argv)
    text, others = build(a.src, a.version)
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_text(text, encoding="utf-8", newline="\n")
    print(f"{a.out} écrit")
    if others:
        print("Scripts .iss non construits (modules non livrés) : " + ", ".join(others))
    return 0


if __name__ == "__main__":
    sys.exit(main())
