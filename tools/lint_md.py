"""Contrôle le dialecte Markdown commun à DocGen (md2docx) et MkDocs.

Règles (erreurs) :
  E1  frontmatter YAML absent ou sans clé module / version
  E2  pas exactement un H1
  E4  image SVG, distante (http) ou largeur autre qu'en px
  E5  titre plus profond que ####
  E6  balise <…> hors code (md2docx la supprime) : l'écrire entre backticks
  E7  liste imbriquée indentée autrement que par multiples de 4 espaces
  E8  référence au code source (fichier .c/.cpp/.h/.cs, n° de ligne) : la documentation est destinée aux utilisateurs
  E9  image (les fiches ne contiennent pas de capture d'écran)
Règles (avertissements) :
  W1  graphie du produit : « DevI/O » (hors code, liens et noms de fichiers)
  W2  [à confirmer] restant
  W3  syntaxe étendue MkDocs (!!!, ???, ===, {: …}) : autorisée pour le site, mais md2docx l'afficherait telle quelle dans le PDF

Usage : python tools/lint_md.py [fichiers ou dossiers…]   (défaut : fiches déclarées dans tools/ie_fiches.yml)
Code retour 1 s'il reste une erreur.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

import yaml

REPO = Path(__file__).resolve().parent.parent

FENCE_RE = re.compile(r"^\s*(```|~~~)")
CODE_SPAN_RE = re.compile(r"(`+)(.+?)\1")
LINK_TARGET_RE = re.compile(r"\]\((<[^>]*>|[^)\s]*)[^)]*\)")
IMG_RE = re.compile(r"!\[[^\]]*\]\((<[^>]*>|[^)\s]+)[^)]*\)(\{[^}]*\})?")
TAG_RE = re.compile(r"<(?!!--)/?[A-Za-z][^>]*>")
ALLOWED_TAGS = re.compile(r"^</?br\s*/?>$", re.I)  # <br> accepté dans les cellules de tableau
MKDOCS_RE = re.compile(r"^\s*(!!!|\?\?\?\+?|===)\s|\{:\s")
CODE_REF_RE = re.compile(r"\b\w{2,}\.(?:c|cpp|h|hpp|cs)\b(?::\d+)?|\blignes? \d+")
PRODUCT_RE = re.compile(r"(?<![\w\/.])Dev ?I/?O\b(?![\w/\.])")  # hors chemins et noms de fichiers


def strip_inline(line: str) -> str:
    """Retire spans de code, cibles de liens et commentaires HTML d'une ligne."""
    line = re.sub(r"<!--.*?-->", "", line)
    line = CODE_SPAN_RE.sub("", line)
    line = LINK_TARGET_RE.sub("]()", line)
    return line


def lint(path: Path) -> tuple[list[str], list[str]]:
    errs: list[str] = []
    warns: list[str] = []
    text = path.read_text(encoding="utf-8")
    lines = text.split("\n")
    body_start = 0
    if lines and lines[0].strip() == "---":
        try:
            end = lines.index("---", 1)
        except ValueError:
            end = -1
        if end < 0:
            errs.append("1: E1 frontmatter non fermé")
        else:
            fm = yaml.safe_load("\n".join(lines[1:end])) or {}
            for k in ("module", "version"):
                if k not in fm:
                    errs.append(f"1: E1 frontmatter sans clé '{k}'")
            body_start = end + 1
    else:
        errs.append("1: E1 frontmatter absent")

    in_fence = False
    in_comment = False
    h1 = 0
    for i in range(body_start, len(lines)):
        n = i + 1
        raw = lines[i]
        if FENCE_RE.match(raw):
            in_fence = not in_fence
            continue
        if in_fence:
            continue
        if in_comment:
            if "-->" in raw:
                in_comment = False
            continue
        if "<!--" in raw and "-->" not in raw.split("<!--", 1)[1]:
            in_comment = True
            raw = raw.split("<!--", 1)[0]

        hm = re.match(r"^(#+)\s", raw)
        if hm:
            if len(hm.group(1)) == 1:
                h1 += 1
            if len(hm.group(1)) > 4:
                errs.append(f"{n}: E5 titre de niveau {len(hm.group(1))} (maximum ####)")

        if MKDOCS_RE.search(raw):
            warns.append(f"{n}: W3 syntaxe MkDocs (non rendue par md2docx) : {raw.strip()[:60]}")

        for m8 in CODE_REF_RE.finditer(re.sub(r"<!--.*?-->", "", raw)):
            errs.append(f"{n}: E8 référence au code « {m8.group(0)} »")
        if IMG_RE.search(raw):
            errs.append(f"{n}: E9 image (pas de capture dans les fiches)")
        for im in IMG_RE.finditer(raw):
            target = im.group(1).strip("<>")
            if target.lower().startswith(("http://", "https://")):
                errs.append(f"{n}: E4 image distante {target}")
            if target.lower().endswith(".svg"):
                errs.append(f"{n}: E4 image SVG {target}")
            attrs = im.group(2) or ""
            for w in re.findall(r"width\s*=\s*([^\s}]+)", attrs):
                if not re.fullmatch(r"\d+px", w):
                    errs.append(f"{n}: E4 largeur d'image '{w}' (px uniquement)")

        lm = re.match(r"^( +)(?:[-*+]|\d+\.)\s", raw)
        if lm and len(lm.group(1)) % 4:
            errs.append(f"{n}: E7 liste indentée de {len(lm.group(1))} espaces (multiple de 4 attendu)")

        clean = strip_inline(raw)
        for t in TAG_RE.findall(clean):
            if not ALLOWED_TAGS.match(t):
                errs.append(f"{n}: E6 balise {t} hors code (l'écrire entre backticks)")

        for pm in PRODUCT_RE.finditer(clean):
            if pm.group(0) != "DevI/O":
                warns.append(f"{n}: W1 graphie « {pm.group(0)} » : écrire « DevI/O »")
        if re.search(r"\[à confirmer[^\]]*\]", raw):
            warns.append(f"{n}: W2 [à confirmer]")

    if h1 != 1:
        errs.append(f"1: E2 {h1} titre(s) H1 (exactement 1 attendu)")
    return errs, warns


def targets(args: list[str]) -> list[Path]:
    if not args:
        fiches = yaml.safe_load((REPO / "tools" / "ie_fiches.yml").read_text(encoding="utf-8")) or {}
        return [REPO / v for v in fiches.values()] + [REPO / "docs" / "Configuration" / "IE" / "parametres-communs.md", REPO / "docs" / "Configuration" / "IC" / "DEVIOICSocket.md", REPO / "docs" / "Configuration" / "IC" / "DEVIOICMqtt.md", REPO / "docs" / "Configuration" / "IA" / "DEVIOOPCUAServer.md", REPO / "docs" / "Configuration" / "IA" / "DEVIOIoTHubServer.md"] + sorted((REPO / "docs" / "Installation").glob("*.md")) + sorted((REPO / "docs" / "Commencer").glob("*.md")) + [REPO / "docs" / "index.md", REPO / "docs" / "disponibilite.md"] + sorted((REPO / "docs" / "Annexes").rglob("*.md")) + [REPO / "docs" / "Exploitation" / "commandes-en-ligne.md", REPO / "docs" / "Exploitation" / "Autoconfiguration.md"]
    paths = [Path(a) for a in args]
    out: list[Path] = []
    for p in paths:
        out += sorted(p.rglob("*.md")) if p.is_dir() else [p]
    return out


def main(argv=None) -> int:
    sys.stdout.reconfigure(encoding="utf-8")
    argv = sys.argv[1:] if argv is None else argv
    total_e = total_w = 0
    for f in targets(argv):
        errs, warns = lint(f)
        total_e += len(errs)
        total_w += len(warns)
        for m in errs + warns:
            print(f"{f.relative_to(REPO) if f.is_relative_to(REPO) else f}:{m}")
    print(f"{total_e} erreur(s), {total_w} avertissement(s)")
    return 1 if total_e else 0


if __name__ == "__main__":
    sys.exit(main())
