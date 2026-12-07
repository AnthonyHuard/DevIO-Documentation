"""Génère la page « Disponibilité des modules » d'une branche DevI/O.

Source unique : les kits réellement construits par BuildTools\\AllSetupSigned.bat (lignes ``iscc``)
et, pour chacun, le script Inno Setup (.iss) : nom d'application, exécutables, DLL et PDF livrés.
Les .iss présents dans DevIO\\install mais absents d'AllSetupSigned.bat sont listés à part (« non livrés »).
Aucune information n'est déduite : la catégorie vient uniquement du préfixe du nom du kit.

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

# Catégorie selon le préfixe du nom de kit (ordre significatif).
CATEGORIES = [
    (r"setup_devioie", "Interfaces d'échanges"),
    (r"setup_devioic", "Interfaces canaux"),
    (r"setup_devioac", "Interfaces applicatives"),
    (r"setup_devioarchives", "Modules d'archives"),
    (r"setup_devio(\.iss)?$", "Serveur DevI/O"),
    (r"setup_devio-studio", "DevI/O Studio"),
    (r"", "Autres kits"),
]


def category(iss: str) -> str:
    stem = iss.lower()
    for pat, name in CATEGORIES:
        if re.match(pat, stem):
            return name
    return "Autres kits"


def app_name(iss_path: Path) -> str:
    m = re.search(r"^\s*AppName\s*=\s*(.+?)\s*$", read_text(iss_path), re.M | re.I)
    return m.group(1) if m else iss_path.stem


def fmt(items: list[str]) -> str:
    items = sorted(set(items), key=str.lower)
    return "<br>".join(f"`{i}`" for i in items) if items else "—"


def build(src: Path, version: str) -> str:
    inst = src / "DevIO" / "install"
    kits = read_kits(src)
    shipped = {k.iss.lower() for k in kits}
    lines = [
        "---",
        "module: Disponibilité des modules",
        f"version: '{version}'",
        "---",
        "",
        "# Documentation DevIO — Disponibilité des modules",
        "",
        f"*Kits d'installation construits pour DevI/O {version}.*",
        "",
        "<!-- Page générée par tools/modules_table.py à partir de BuildTools/AllSetupSigned.bat"
        " et des scripts .iss : ne pas modifier à la main. -->",
        "",
        "Cette page liste les kits d'installation produits par la chaîne de construction de la branche,"
        " avec les exécutables, bibliothèques et documents PDF que chacun installe.",
        "",
    ]
    by_cat: dict[str, list] = {}
    for k in kits:
        by_cat.setdefault(category(k.iss), []).append(k)
    order = [c for _, c in CATEGORIES]
    n = 0
    for cat in order:
        if cat not in by_cat:
            continue
        n += 1
        lines += [f"## {n}. {cat}", "", "| Kit | Application | Exécutables | Bibliothèques | Documentation PDF |",
                  "|---|---|---|---|---|"]
        for k in sorted(by_cat[cat], key=lambda k: k.iss.lower()):
            lines.append(f"| `{Path(k.iss).stem}` | `{app_name(inst / k.iss)}` | {fmt(k.exes)} | {fmt(k.dlls)} | {fmt(k.pdfs)} |")
        lines.append("")
    others = sorted(p.name for p in inst.glob("setup_*.iss") if p.name.lower() not in shipped)
    if others:
        n += 1
        lines += [f"## {n}. Scripts présents mais non construits", "",
                  f"Ces scripts existent dans `DevIO/install` mais ne sont pas appelés par `AllSetupSigned.bat` :"
                  f" les modules correspondants ne sont pas livrés en DevI/O {version}.", ""]
        lines += [f"-   `{Path(o).stem}`" for o in others]
        lines.append("")
    return "\n".join(lines)


def main(argv=None) -> int:
    sys.stdout.reconfigure(encoding="utf-8")
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--src", required=True, type=Path, help="racine de la branche DevI/O (ex. C:\\workspace\\DevIONext17.5)")
    ap.add_argument("--version", default="17.5")
    ap.add_argument("--out", type=Path, default=REPO / "docs" / "disponibilite.md")
    a = ap.parse_args(argv)
    text = build(a.src, a.version)
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_text(text, encoding="utf-8", newline="\n")
    print(f"{a.out} écrit")
    return 0


if __name__ == "__main__":
    sys.exit(main())
