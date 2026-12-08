"""Hooks MkDocs : rendu web des fiches écrites dans le dialecte commun DocGen / MkDocs.

Les sources restent compatibles avec md2docx (DocGen) : pas d'admonition ni de syntaxe propre
à MkDocs dans les .md. Ce hook ajoute la mise en forme web au moment du build seulement :
  - paragraphes « **Remarque** / **Note** / **Attention** / **Important** » -> encadrés ;
  - marqueur [à confirmer] -> surligné (comme md2docx le surligne en jaune dans le Word) ;
  - frontmatter `revisions` -> encadré repliable « Historique des révisions » en fin de page ;
  - frontmatter `livraison: non-livree` -> bandeau d'avertissement.
"""
from __future__ import annotations

import re

ADMONITIONS = {
    "remarque": ("note", "Remarque"),
    "note": ("note", "Note"),
    "attention": ("warning", "Attention"),
    "important": ("warning", "Important"),
    "avertissement": ("warning", "Avertissement"),
}

LEAD_RE = re.compile(r"^\*\*(Remarques?|Notes?|Attention|Important|Avertissement)\*\*\s*[:\-–—]?\s*(.*)$", re.I)
FENCE_RE = re.compile(r"^\s*(```|~~~)")


def _admonitions(md: str) -> str:
    lines = md.split("\n")
    out: list[str] = []
    i, in_fence = 0, False
    while i < len(lines):
        line = lines[i]
        if FENCE_RE.match(line):
            in_fence = not in_fence
        m = None if in_fence else LEAD_RE.match(line)
        if m:
            word = m.group(1).lower().rstrip("s")
            kind, title = ADMONITIONS.get(word, ("note", m.group(1)))
            body = [m.group(2)] if m.group(2) else []
            j = i + 1
            # paragraphe : lignes non vides jusqu'à la prochaine ligne vide
            while j < len(lines) and lines[j].strip() != "" and not lines[j].startswith("#"):
                body.append(lines[j])
                j += 1
            out.append(f'!!! {kind} "{title}"')
            out.append("")
            out.extend("    " + b if b else "" for b in body)
            out.append("")
            i = j
            continue
        out.append(line)
        i += 1
    return "\n".join(out)


def _revisions(meta: dict) -> str:
    revs = meta.get("revisions") or []
    if not revs:
        return ""
    rows = ["| Date | Version | Auteur | Modification |", "|---|---|---|---|"]
    for r in revs:
        rows.append(f"| {r.get('date', '')} | {r.get('version', '')} | {r.get('auteur', '')} | "
                    f"{str(r.get('modification', '')).replace('|', '/')} |")
    body = "\n".join("    " + r for r in rows)
    return f'\n\n??? info "Historique des révisions (document v{meta.get("version", "?")})"\n\n{body}\n'


def on_page_markdown(markdown: str, page, config, files):
    meta = page.meta or {}
    md = _admonitions(markdown)
    md = re.sub(r"\[à confirmer[^\]]*\]", lambda m: f"=={m.group(0)}==", md)
    if str(meta.get("livraison", "")).lower() in ("non-livree", "non livrée", "non-livrée"):
        md = '!!! warning "Module non livré"\n\n    Ce module n\'est pas livré dans les kits de cette version.\n\n' + md
    return md + _revisions(meta)
