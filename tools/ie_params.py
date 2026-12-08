#!/usr/bin/env python3
"""Extraction des paramètres des interfaces d'échanges (IE) DevI/O depuis le code source.

Principe : aucune déduction. Tout ce qui est écrit dans la documentation générée provient
littéralement du code (tableaux DevIOParameterDescription, lectures .in()/.orIn(), comparaisons
de chaînes), avec sa référence fichier:ligne dans le rapport d'audit. Ce qui ne peut pas être
établi par le code est marqué [à confirmer].

Usage :
  python tools/ie_params.py --src C:\\workspace\\DevIONext17.5               # JSON + rapport
  python tools/ie_params.py --src ... --update docs/.../fiche.md --ie DevIOIEModbus
  python tools/ie_params.py --src ... --check                               # fiches à jour ?
"""
from __future__ import annotations

import argparse
import json
import re
import sys
import xml.etree.ElementTree as ET
from dataclasses import dataclass, field, asdict
from pathlib import Path

try:
    import yaml  # fourni avec mkdocs
except ImportError:  # pragma: no cover
    yaml = None

HERE = Path(__file__).resolve().parent
REPO = HERE.parent
OUT = HERE / "out"
OVERRIDES = HERE / "ie"

A_CONFIRMER = "[à confirmer]"

# --------------------------------------------------------------------------------------------
# Lecture des fichiers
# --------------------------------------------------------------------------------------------
_cache: dict[Path, str] = {}


def read_text(path: Path) -> str:
    """UTF-8 strict (BOM toléré), sinon cp1252 : les sources DevI/O mélangent les deux."""
    if path not in _cache:
        raw = path.read_bytes()
        try:
            txt = raw.decode("utf-8-sig")
        except UnicodeDecodeError:
            txt = raw.decode("cp1252", errors="replace")
        _cache[path] = txt.replace("\r\n", "\n").replace("\r", "\n")
    return _cache[path]


@dataclass
class Comment:
    line: int
    text: str
    standalone: bool  # seul sur sa ligne (pas de code avant)


@dataclass
class Lexed:
    path: Path
    code: str               # texte avec commentaires remplacés par des espaces (positions conservées)
    comments: list[Comment]
    line_starts: list[int]

    def line_of(self, pos: int) -> int:
        lo, hi = 0, len(self.line_starts) - 1
        while lo < hi:
            mid = (lo + hi + 1) // 2
            if self.line_starts[mid] <= pos:
                lo = mid
            else:
                hi = mid - 1
        return lo + 1


_lex_cache: dict[Path, Lexed] = {}


def lex(path: Path) -> Lexed:
    """Retire les commentaires C/C++ (en gardant leur texte et leur ligne) sans toucher aux chaînes."""
    if path in _lex_cache:
        return _lex_cache[path]
    src = read_text(path)
    out = list(src)
    comments: list[Comment] = []
    i, n = 0, len(src)
    line = 1
    line_start_pos = 0
    line_starts = [0]
    while i < n:
        c = src[i]
        if c == "\n":
            line += 1
            line_starts.append(i + 1)
            line_start_pos = i + 1
            i += 1
            continue
        if c in "\"'":
            q = c
            j = i + 1
            while j < n and src[j] != q and src[j] != "\n":
                j += 2 if src[j] == "\\" else 1
            i = j + 1
            continue
        if src.startswith("//", i):
            j = src.find("\n", i)
            j = n if j < 0 else j
            before = src[line_start_pos:i].strip()
            comments.append(Comment(line, src[i + 2:j].strip(), standalone=(before == "")))
            for k in range(i, j):
                out[k] = " "
            i = j
            continue
        if src.startswith("/*", i):
            j = src.find("*/", i + 2)
            j = n if j < 0 else j + 2
            before = src[line_start_pos:i].strip()
            body = src[i + 2:j - 2]
            comments.append(Comment(line, " ".join(body.split()), standalone=(before == "")))
            for k in range(i, j):
                if src[k] == "\n":
                    line += 1
                    line_starts.append(k + 1)
                    line_start_pos = k + 1
                else:
                    out[k] = " "
            i = j
            continue
        i += 1
    lx = Lexed(path, "".join(out), comments, line_starts)
    _lex_cache[path] = lx
    return lx


STRING_RE = re.compile(r'L?"((?:[^"\\\n]|\\.)*)"')


def concat_strings(expr: str) -> tuple[str | None, bool]:
    """'"-A" "B"' -> ('-AB', True). Renvoie (None, False) si l'expression n'est pas que des chaînes."""
    parts = []
    pos = 0
    e = expr.strip()
    while pos < len(e):
        m = STRING_RE.match(e, pos)
        if not m:
            return None, False
        parts.append(m.group(1))
        pos = m.end()
        while pos < len(e) and e[pos].isspace():
            pos += 1
    if not parts:
        return None, False
    return "".join(parts), len(parts) > 1


def split_top(s: str, sep: str = ",") -> list[str]:
    """Découpe aux séparateurs de niveau 0 (hors parenthèses, accolades, crochets, chaînes)."""
    parts, depth, cur, i = [], 0, [], 0
    while i < len(s):
        c = s[i]
        if c == '"':
            m = STRING_RE.match(s, i)
            if m:
                cur.append(m.group(0))
                i = m.end()
                continue
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        if c == sep and depth == 0:
            parts.append("".join(cur))
            cur = []
        else:
            cur.append(c)
        i += 1
    parts.append("".join(cur))
    return parts


def match_brace(s: str, start: int, open_c: str = "{", close_c: str = "}") -> int:
    """Position du caractère fermant correspondant à s[start] (qui doit être open_c)."""
    depth = 0
    i = start
    while i < len(s):
        c = s[i]
        if c == '"':
            m = STRING_RE.match(s, i)
            if m:
                i = m.end()
                continue
        if c == open_c:
            depth += 1
        elif c == close_c:
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


# --------------------------------------------------------------------------------------------
# Inventaire : kits -> exécutables -> projets -> sources
# --------------------------------------------------------------------------------------------
@dataclass
class Project:
    vcxproj: Path
    target: str
    sources: list[Path]
    include_dirs: list[Path]


def find_projects(root: Path) -> dict[str, list[Project]]:
    index: dict[str, list[Project]] = {}
    for vcx in (root / "DevIO" / "sources").rglob("*.vcxproj"):
        txt = read_text(vcx)
        m = re.search(r"<TargetName[^>]*>([^<$]+)</TargetName>", txt) or re.search(r"<ProjectName>([^<$]+)</ProjectName>", txt)
        target = m.group(1).strip() if m else vcx.stem
        srcs = []
        for inc in re.findall(r'<Cl(?:Compile|Include)\s+Include="([^"]+)"', txt):
            p = (vcx.parent / inc.replace("\\", "/")).resolve()
            if p.exists():
                srcs.append(p)
        dirs = []
        for grp in re.findall(r"<AdditionalIncludeDirectories>([^<]+)</AdditionalIncludeDirectories>", txt):
            for d in grp.split(";"):
                d = d.strip()
                if not d or "%(" in d or "$(" in d or "vendors" in d.lower():
                    continue
                p = (vcx.parent / d.replace("\\", "/")).resolve()
                if p.is_dir() and p not in dirs:
                    dirs.append(p)
        index.setdefault(target.lower(), []).append(Project(vcx, target, srcs, dirs))
    return index


@dataclass
class Kit:
    iss: str
    exes: list[str]
    dlls: list[str]
    pdfs: list[str]


def read_kits(root: Path) -> list[Kit]:
    inst = root / "DevIO" / "install"
    bat = read_text(root / "BuildTools" / "AllSetupSigned.bat")
    kits = []
    isses = re.findall(r"iscc\s+(\S+\.iss)", bat)
    for iss in isses:
        p = inst / iss
        if not p.exists():
            continue
        t = read_text(p)
        exes = re.findall(r"^\s*Source:\s*\.\.\\bin\\x64\\release\\([^;\s]+?\.exe)(?=[;\s])", t, re.M | re.I)
        dlls = re.findall(r"^\s*Source:\s*\.\.\\bin\\x64\\release\\([^;\s]+?\.dll)(?=[;\s])", t, re.M | re.I)
        pdfs = re.findall(r"^\s*Source:\s*devio\\DOCUMENTATION\\[^;]*?\\([^\\;]+\.pdf)", t, re.M | re.I)
        kits.append(Kit(iss, exes, dlls, pdfs))
    return kits


def is_ie_kit(k: Kit) -> bool:
    return bool(re.match(r"setup_devioie", k.iss, re.I))


# --------------------------------------------------------------------------------------------
# Macros
# --------------------------------------------------------------------------------------------
DEFINE_RE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)(?![\w(])[ \t]*(.*?)[ \t]*$", re.M)
INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)[">]', re.M)


class Macros:
    def __init__(self, files: list[Path]):
        self.defs: dict[str, list[tuple[str, Path, int]]] = {}
        for f in files:
            lx = lex(f)
            for m in DEFINE_RE.finditer(lx.code):
                val = m.group(2).strip()
                self.defs.setdefault(m.group(1), []).append((val, f, lx.line_of(m.start())))

    def resolve(self, name: str, depth: int = 0) -> tuple[str | None, str]:
        """Renvoie (valeur, note). note non vide = ambiguïté ou échec, à signaler."""
        if depth > 10 or name not in self.defs:
            return None, f"macro {name} introuvable"
        vals = {v for v, _, _ in self.defs[name]}
        note = ""
        if len(vals) > 1:
            where = ", ".join(f"{p.name}:{l}={v}" for v, p, l in self.defs[name])
            note = f"macro {name} définie plusieurs fois avec des valeurs différentes ({where})"
            return None, note
        val = next(iter(vals))
        s, _ = concat_strings(val)
        if s is not None:
            return s, note
        if re.fullmatch(r"\w+", val) and val in self.defs:
            return self.resolve(val, depth + 1)
        return val, note


def collect_files(proj: Project, root: Path) -> list[Path]:
    """Sources du projet + en-têtes inclus (hors vendors), récursivement."""
    seen: list[Path] = []
    todo = list(proj.sources)
    search = [proj.vcxproj.parent] + proj.include_dirs + [root / "DevIO" / "include"]
    while todo:
        f = todo.pop()
        if f in seen or not f.exists() or "vendors" in str(f).lower():
            continue
        seen.append(f)
        for inc in INCLUDE_RE.findall(read_text(f)):
            for d in [f.parent] + search:
                p = (d / inc.replace("\\", "/")).resolve()
                if p.exists():
                    todo.append(p)
                    break
    return seen


# --------------------------------------------------------------------------------------------
# Catégorie A : tableaux DevIOParameterDescription
# --------------------------------------------------------------------------------------------
TABLE_RE = re.compile(r"DevIOParameterDescription\s+(?:[\w:]+::)?(\w+)\s*\[\s*\w*\s*\]\s*=\s*\{")
INTERNAL_KEYS = {"-SERVER", "-NAME", "-HANDLE", "-NUMBER"}


@dataclass
class Read:
    level: str
    expr: str
    file: str
    line: int


@dataclass
class Param:
    key: str
    ident: str
    default: str          # texte affichable
    default_kind: str     # aucune | drapeau | nombre | chaine | non-resolu
    group: str
    file: str
    line: int
    notes: list[str] = field(default_factory=list)
    reads: list[Read] = field(default_factory=list)
    key_uses: list[str] = field(default_factory=list)   # usages de .key (génération d'adresses...)
    code_comment: str = ""
    studio: dict = field(default_factory=dict)
    source: str = "tableau"   # tableau | lecture manuelle | xml


def parse_default(raw: str, macros: Macros, proj_text: str) -> tuple[str, str, list[str]]:
    raw = raw.strip()
    notes: list[str] = []
    if raw == "":
        return "aucune", "aucune", notes
    if re.fullmatch(r"(?:DevIOParameterDescription::)?NoValue", raw):
        return "sans valeur", "drapeau", notes
    m = re.fullmatch(r"DEVIO_PARAMETER_NUMBER\s*\(\s*(.+?)\s*\)", raw, re.S)
    if m:
        x = m.group(1)
        if re.fullmatch(r"[-+]?(0x[0-9A-Fa-f]+|\d+)", x):
            v = int(x, 0)
            return (f"{x} ({v})" if x.lower().startswith(("0x", "-0x")) else x), "nombre", notes
        if re.fullmatch(r"\w+", x):
            val, note = macros.resolve(x)
            if val is not None and re.fullmatch(r"[-+]?(0x[0-9A-Fa-f]+|\d+)", val.strip("() ")):
                return val.strip("() "), "nombre", notes
            notes.append(note or f"{x} n'est pas une macro : le préprocesseur le transforme en chaîne \"{x}\"")
            return f"`{x}` (non résolu)", "non-resolu", notes
        notes.append(f"expression non évaluée : {x}")
        return f"`{x}` (non résolu)", "non-resolu", notes
    s, _ = concat_strings(raw)
    if s is not None:
        return (f"`{s}`" if s else "chaîne vide"), "chaine", notes
    if re.fullmatch(r"\w+", raw):
        mm = re.search(r"PCSTR\s+[\w:]*\b" + re.escape(raw) + r'\s*=\s*"([^"]*)"', proj_text)
        if mm:
            return f"`{mm.group(1)}`", "chaine", notes
        val, note = macros.resolve(raw)
        if val is not None:
            return f"`{val}`", "chaine", notes
        notes.append(note or f"valeur par défaut {raw} non résolue")
        return f"`{raw}` (non résolu)", "non-resolu", notes
    notes.append(f"valeur par défaut non évaluée : {raw}")
    return f"`{raw}` (non résolu)", "non-resolu", notes


def parse_tables(files: list[Path], macros: Macros, root: Path) -> tuple[list[Param], list[str]]:
    params: list[Param] = []
    warnings: list[str] = []
    proj_text = "\n".join(lex(f).code for f in files)
    for f in files:
        lx = lex(f)
        for m in TABLE_RE.finditer(lx.code):
            b = m.end() - 1
            e = match_brace(lx.code, b)
            body_start = b + 1
            pos = body_start
            # parcours des entrées { ... }
            while True:
                s = lx.code.find("{", pos, e)
                if s < 0:
                    break
                t = match_brace(lx.code, s)
                inner = lx.code[s + 1:t]
                fields = [x.strip() for x in split_top(inner)]
                line = lx.line_of(s)
                pos = t + 1
                if not fields or not fields[0] or fields[0].endswith("ParamLast"):
                    continue
                ident = fields[0].split("::")[-1]
                key_raw = fields[1] if len(fields) > 1 else ""
                def_raw = fields[2] if len(fields) > 2 else ""
                notes: list[str] = []
                key, concatenated = concat_strings(key_raw)
                if key is None and re.fullmatch(r"\w+", key_raw):
                    key, note = macros.resolve(key_raw)
                    if note:
                        notes.append(note)
                if key is None:
                    warnings.append(f"{rel(f, root)}:{line} clé non résolue : {key_raw!r}")
                    key = key_raw
                if concatenated:
                    notes.append(f"clé formée par concaténation de chaînes adjacentes ({key_raw}) : clé réelle {key}")
                dflt, kind, dnotes = parse_default(def_raw, macros, proj_text)
                notes += dnotes
                group = ""
                for c in lx.comments:
                    if c.standalone and lx.line_of(body_start) <= c.line < line:
                        group = c.text
                trailing = next((c.text for c in lx.comments if c.line == lx.line_of(t) and not c.standalone), "")
                params.append(Param(key, ident, dflt, kind, group, rel(f, root), line, notes,
                                    code_comment=trailing))
    return params, warnings


def enum_comments(files: list[Path]) -> dict[str, str]:
    """Commentaires ///< (ou //) portés par les énumérateurs Param* des en-têtes du projet."""
    out: dict[str, str] = {}
    for f in files:
        lx = lex(f)
        by_line: dict[int, list[Comment]] = {}
        for c in lx.comments:
            by_line.setdefault(c.line, []).append(c)
        for m in re.finditer(r"\benum\b[^{;]*\{", lx.code):
            b = m.end() - 1
            e = match_brace(lx.code, b)
            for em in re.finditer(r"\b(Param\w+)\b\s*(?:=\s*[^,}]+)?\s*,?", lx.code[b:e]):
                name = em.group(1)
                ln = lx.line_of(b + em.start())
                texts = [c.text.lstrip("/<! ").strip() for c in by_line.get(ln, []) if not c.standalone]
                k = ln + 1
                while texts and any(c.standalone and c.text.startswith("/<") for c in by_line.get(k, [])):
                    texts += [c.text.lstrip("/<! ").strip() for c in by_line[k]]
                    k += 1
                txt = " ".join(t for t in texts if t)
                if txt and name not in out:
                    out[name] = txt
    return out


LEVEL_RULES = [
    (r"\bargc\b|\b[aA]rgv\b|aucArguments", "Interface"),
    (r"aucEquipmentCallAddress", "Adresse d'appel"),
    (r"achDiscoveryArguments", "Autodécouverte"),
    (r"aucBlocParameters|\bblocParameters\b", "Bloc"),
    (r"aucBlocAddress", "Adresse de bloc"),
    (r"aucEquipmentParameters", "Équipement"),
    (r"aucDataAddress", "Adresse de donnée"),
    (r"[Hh]istoricalRequest\s*->\s*aucParameters", "Historique"),
    (r"sEquipment\s*\[[^\]]*\]\s*\.\s*aucParameters|\bequipParameters\b|m_equipmentParameters\b"
     r"|\bequipmentParameters\s*\(|actualEquipmentParameters", "Équipement"),
    (r"sEquipment\s*\[[^\]]*\]\s*\.\s*aucAddress", "Adresse de l'équipement"),
    (r"sObject\s*\[[^\]]*\]\s*\.\s*aucParameters|\bobject\s*\.\s*aucParameters|\bdataParameters\b", "Donnée"),
    (r"sObject\s*\[[^\]]*\]\s*\.\s*aucAddress|sHeaderIO\s*\.\s*aucAddress|\bfullAddress\b|\bdataAddress\b",
     "Adresse de donnée"),
]


def classify(expr: str) -> str:
    for rx, lvl in LEVEL_RULES:
        if re.search(rx, expr):
            return lvl
    return ""


def trace_level(expr: str, files: list[Path], root: Path, depth: int = 0) -> tuple[str, str]:
    """Niveau d'une expression non classée : on suit l'affectation de la variable (sans se fier à son nom).

    Renvoie (niveau, trace) ; niveau vide si la chaîne d'affectations ne mène pas à un champ connu.
    """
    lvl = classify(expr)
    if lvl or depth > 3:
        return lvl, ""
    # champ d'une structure de l'API DevI/O : le type déclaré de la variable fait foi
    fm = re.search(r"\b(\w+)\s*(?:\.|->)\s*(aucAddress|aucParameters)\b", expr)
    if fm:
        var, fld = fm.groups()
        for f in files:
            lx = lex(f)
            dm = re.search(r"\b(_?DEVIO_SRV_OBJECT|_?DEVIO_SRV_EQUIPMENT|_?DEVIO_SRV_BLOC\w*)\s*[&*]?\s*\b"
                           + re.escape(var) + r"\b\s*[=;,)]", lx.code)
            if dm:
                t = dm.group(1).lstrip("_")
                kind = {"DEVIO_SRV_OBJECT": ("Donnée", "Adresse de donnée"),
                        "DEVIO_SRV_EQUIPMENT": ("Équipement", "Adresse de l'équipement")}.get(t)
                if kind:
                    lv = kind[0] if fld == "aucParameters" else kind[1]
                    return lv, f"{var} est de type {t} ({rel(f, root).split('/')[-1]}:{lx.line_of(dm.start())})"
    m = re.search(r"([A-Za-z_]\w*)\s*(?:\.\s*c_str\s*\(\s*\)|\(\s*\))?\s*$", expr.replace("->", "."))
    if not m:
        return "", ""
    ident = m.group(1)
    if ident in ("c_str", "str", "data"):
        return "", ""
    for f in files:
        lx = lex(f)
        for am in re.finditer(r"\b" + re.escape(ident) + r"\s*(?:=(?!=)|\.\s*assign\s*\()\s*([^;]+);", lx.code):
            rhs = " ".join(am.group(1).split())
            sub, tr = trace_level(rhs, files, root, depth + 1)
            if sub:
                return sub, f"{ident} ← `{rhs[:60]}` ({rel(f, root).split('/')[-1]}:{lx.line_of(am.start())})" + (f" ; {tr}" if tr else "")
        # retour de méthode : std::string Xxx::ident() const { return m_x; }
        for am in re.finditer(r"\b" + re.escape(ident) + r"\s*\([^)]*\)\s*(?:const\s*)?\{\s*return\s+([^;]+);", lx.code):
            rhs = " ".join(am.group(1).split())
            sub, tr = trace_level(rhs, files, root, depth + 1)
            if sub:
                return sub, f"{ident}() renvoie `{rhs[:60]}` ({rel(f, root).split('/')[-1]}:{lx.line_of(am.start())})" + (f" ; {tr}" if tr else "")
    return "", ""


def find_reads(files: list[Path], params: list[Param], root: Path) -> None:
    by_ident: dict[str, list[Param]] = {}
    for p in params:
        by_ident.setdefault(p.ident, []).append(p)
    for f in files:
        lx = lex(f)
        code = lx.code
        for m in re.finditer(r"\[\s*(?:\w+::)*(Param\w+)\s*\]", code):
            ident = m.group(1)
            if ident not in by_ident:
                continue
            pos = m.end()
            while True:
                mm = re.match(r"\s*(?:\.|->)\s*(\w+)\s*", code[pos:])
                if not mm:
                    break
                name = mm.group(1)
                pos += mm.end()
                if pos < len(code) and code[pos] == "(":
                    end = match_brace(code, pos, "(", ")")
                    arg = " ".join(code[pos + 1:end].split())
                    if name in ("in", "orIn"):
                        lvl, tr = trace_level(arg, files, root)
                        for p in by_ident[ident]:
                            p.reads.append(Read(lvl, arg + (f"  [{tr}]" if tr else ""), rel(f, root), lx.line_of(pos)))
                    pos = end + 1
                else:
                    if name == "key":
                        for p in by_ident[ident]:
                            p.key_uses.append(f"{rel(f, root)}:{lx.line_of(m.start())}")
                    break


# --------------------------------------------------------------------------------------------
# Catégorie C (et lectures complémentaires) : comparaisons de chaînes écrites à la main
# --------------------------------------------------------------------------------------------
MANUAL_RE = re.compile(
    r"\b(_?str(?:n)?(?:i)?cmp|_?stricmp|_?strnicmp|strstr|_tcsstr|_tcsicmp|_tcscmp)\s*\(\s*"
    r"(?P<a>[^,;]+?)\s*,\s*(?P<k>L?\"[^\"]*\"|[A-Z_][A-Z0-9_]*)\s*[,)]"
)
CONTAINS_RE = re.compile(r"(?P<a>[\w\]\)>.-]+)\s*->\s*Contains\s*\(\s*(?P<k>L?\"[^\"]*\")")
EXTRACT_RE = re.compile(
    r"\b(DevIOStringParameter2Int(?:Base)?|DevIOExtractParameterInt\w*|ModbusExtractParameterInt)\s*\(\s*"
    r"(?P<a>[^,;]+?)\s*,\s*(?P<k>L?\"[^\"]*\"|[A-Z_][A-Z0-9_]*)"
)


def manual_reads(files: list[Path], macros: Macros, root: Path) -> list[tuple[str, Read]]:
    found = []
    for f in files:
        lx = lex(f)
        for rx in (MANUAL_RE, CONTAINS_RE, EXTRACT_RE):
            for m in rx.finditer(lx.code):
                k = m.group("k")
                key, _ = concat_strings(k.lstrip("L"))
                if key is None:
                    key, _ = macros.resolve(k)
                if not key or not key.startswith("-") or "%" in key or " " in key.strip():
                    continue
                if not re.fullmatch(r"-[A-Za-z_][\w]*", key):
                    continue
                a = " ".join(m.group("a").split())
                lvl, tr = trace_level(a, files, root)
                found.append((key, Read(lvl, a + (f"  [{tr}]" if tr else ""), rel(f, root), lx.line_of(m.start()))))
    return found


# --------------------------------------------------------------------------------------------
# Catalogue Studio (options.xml) : source secondaire de libellés, jamais de vérité
# --------------------------------------------------------------------------------------------
def studio_catalog(root: Path) -> dict[str, dict]:
    p = root / "DevIOStudio" / "DevIO.Options.Compiled" / "options.xml"
    if not p.exists():
        return {}
    tree = ET.fromstring(read_text(p).encode("utf-8"))
    cat: dict[str, dict] = {}

    def walk(el, path, opts):
        for ch in el:
            tag = ch.tag
            if tag == "OptionDesc":
                name = ch.get("Name", "")
                key = ("-" + name) if ch.get("HasDash", "true").lower() != "false" else name
                opts.append({
                    "key": key, "niveau": "/".join(path) or "Interface",
                    "libelle": ch.get("DisplayName", ""), "description": ch.get("Description", ""),
                    "type": ch.get("OptionType", ""), "defaut": (ch.findtext("DefaultValue") or "").strip(),
                })
            elif tag in ("Equipment", "Bloc", "History", "Data", "Address", "Historical"):
                walk(ch, path + [tag if tag != "Address" else "Adresse"], opts)
            else:
                walk(ch, path, opts)

    for ie in tree.iter("EquipmentInterface"):
        opts: list[dict] = []
        walk(ie, [], opts)
        cat[ie.get("Name", "")] = {"options": opts}
    for d in tree.iter("DefaultEquipmentInterface"):
        opts = []
        walk(d, [], opts)
        cat["__default__"] = {"options": opts}
    return cat


def studio_entry(cat: dict, exe_stem: str) -> tuple[str | None, dict | None]:
    """Studio cherche le type 'DevIOIE'+Name à partir du nom d'exécutable : on ne fait que cette jointure."""
    for name, v in cat.items():
        if ("devioie" + name).lower() == exe_stem.lower():
            return name, v
    return None, None


# --------------------------------------------------------------------------------------------
# Assemblage par IE
# --------------------------------------------------------------------------------------------
@dataclass
class IE:
    exe: str
    kit: str
    dlls: list[str]
    pdfs: list[str]
    vcxproj: str
    mechanism: str
    params: list[Param]
    manual_only: list[dict]
    warnings: list[str]
    studio_name: str | None
    studio_only: list[dict]


def rel(p: Path, root: Path) -> str:
    try:
        return str(p.relative_to(root)).replace("\\", "/")
    except ValueError:
        return str(p)


def analyse(root: Path, only: str | None = None) -> list[IE]:
    projects = find_projects(root)
    kits = read_kits(root)
    cat = studio_catalog(root)
    ies: list[IE] = []
    targets: list[tuple[str, Kit]] = []
    for k in kits:
        if is_ie_kit(k):
            exes = [e for e in k.exes if re.match(r"devioie", e, re.I)]
            if not exes:  # IE livrée sous forme de DLL (ex. DLLThingworx)
                exes = [d for d in k.dlls if re.match(r"devioie", d, re.I)][:1]
            for exe in dict.fromkeys(exes):
                targets.append((exe, k))
    # IE du kit cœur
    core = root / "DevIO" / "install" / "setup_DevIO.iss"
    if core.exists() and re.search(r"DevIOIENull2\.exe", read_text(core), re.I):
        targets.append(("DevIOIENull2.exe", Kit("setup_DevIO.iss", ["DevIOIENull2.exe"], [], [])))
    for exe, kit in targets:
        stem = Path(exe).stem
        if only and stem.lower() != only.lower():
            continue
        warnings: list[str] = []
        cands = projects.get(stem.lower(), [])
        if not cands:
            ies.append(IE(exe, kit.iss, kit.dlls, kit.pdfs, "", "introuvable", [], [],
                          [f"aucun projet .vcxproj de cible {stem}"], None, []))
            continue
        if len(cands) > 1:
            warnings.append("plusieurs projets pour cette cible : " + ", ".join(rel(c.vcxproj, root) for c in cands))
        proj = cands[0]
        files = collect_files(proj, root)
        macros = Macros(files)
        params, w = parse_tables(files, macros, root)
        warnings += w
        params = [p for p in params if p.key not in INTERNAL_KEYS]
        comments = enum_comments(files)
        for p in params:
            if p.ident in comments:
                p.code_comment = comments[p.ident] if not p.code_comment else p.code_comment + " — " + comments[p.ident]
        find_reads(files, params, root)
        manual = manual_reads(files, macros, root)
        known = {p.key for p in params}
        manual_only: dict[str, dict] = {}
        for key, rd in manual:
            if key in INTERNAL_KEYS:
                continue
            if key in known:
                for p in params:
                    if p.key == key:
                        p.reads.append(rd)
                continue
            manual_only.setdefault(key, {"key": key, "reads": []})["reads"].append(asdict(rd))
        mech = "A" if params else ("C" if manual_only else "D")
        if stem.lower() == "devioiedllthingworx":
            mech = "B"
        # doublons d'identifiant
        seen: dict[str, Param] = {}
        for p in params:
            if p.ident in seen:
                p.notes.append(f"identifiant {p.ident} déclaré deux fois (aussi ligne {seen[p.ident].line})")
            seen[p.ident] = p
        sname, sentry = studio_entry(cat, stem)
        studio_only = []
        if sentry:
            for o in sentry["options"]:
                hit = [p for p in params if p.key.lower() == o["key"].lower()]
                for p in hit:
                    p.studio.setdefault("entries", []).append(o)
                if not hit and o["key"] not in manual_only and o["key"].startswith("-") and "Adresse" not in o["niveau"]:
                    studio_only.append(o)
        ies.append(IE(exe, kit.iss, kit.dlls, kit.pdfs, rel(proj.vcxproj, root), mech, params,
                      list(manual_only.values()), warnings, sname, studio_only))
    return ies


# --------------------------------------------------------------------------------------------
# Sorties
# --------------------------------------------------------------------------------------------
LEVEL_SECTIONS = [
    ("Interface", "#### Arguments de l'interface d'échanges"),
    ("Équipement", "#### Arguments de l'équipement"),
    ("Adresse de l'équipement", "#### Mots-clés de l'adresse de l'équipement"),
    ("Bloc", "#### Arguments des blocs"),
    ("Adresse de bloc", "#### Mots-clés de l'adresse des blocs"),
    ("Donnée", "#### Paramètres des données"),
    ("Adresse de donnée", "#### Mots-clés de l'adresse des données"),
    ("Historique", "#### Paramètres des historiques"),
    ("Autodécouverte", "#### Arguments d'autodécouverte"),
    ("", "#### Arguments dont le niveau n'est pas établi par le code"),
]


def load_overrides(stem: str) -> dict:
    p = OVERRIDES / f"{stem}.yml"
    if p.exists() and yaml:
        return yaml.safe_load(p.read_text(encoding="utf-8")) or {}
    return {}


def esc(s: str) -> str:
    return s.replace("|", "\\|").replace("<", "`<").replace(">", ">`") if "<" in s and "`" not in s else s.replace("|", "\\|")


def description(p: Param, ov: dict) -> str:
    o = (ov.get("options") or {}).get(p.key) or {}
    if o.get("description"):
        return o["description"]
    if p.code_comment:
        return p.code_comment
    for e in p.studio.get("entries", []):
        txt = e["description"] or e["libelle"]
        if txt:
            return f"{txt} (libellé DevI/O Studio)"
    return A_CONFIRMER


def levels_of(p: Param, ov: dict) -> list[str]:
    o = (ov.get("options") or {}).get(p.key) or {}
    if o.get("niveau"):
        return [o["niveau"]] if isinstance(o["niveau"], str) else list(o["niveau"])
    lv = []
    for r in p.reads:
        if r.level and r.level not in lv:
            lv.append(r.level)
    return lv


def render_tables(ie: IE) -> dict[str, str]:
    """Corps markdown de chaque section #### générée."""
    ov = load_overrides(Path(ie.exe).stem)
    hidden = set(ov.get("masquer") or [])
    rows: dict[str, list[str]] = {h: [] for _, h in LEVEL_SECTIONS}
    for p in sorted(ie.params, key=lambda x: x.key):
        if p.key in hidden:
            continue
        lv = levels_of(p, ov)
        o = (ov.get("options") or {}).get(p.key) or {}
        targets = [h for l, h in LEVEL_SECTIONS if l and l in lv] or [LEVEL_SECTIONS[-1][1]]
        other = [l for l in lv]
        for h in targets:
            also = ", ".join(x for x in other if h != dict(LEVEL_SECTIONS).get(x)) if len(other) > 1 else ""
            d = description(p, ov)
            if also:
                d += f" Également accepté au niveau : {also}."
            rows[h].append(f"| `{p.key}` | {esc(d)} | {o.get('defaut', p.default)} |")
    # options lues par une DLL livrée dans le kit (ex. DLL Modbus RTU), ajoutées à la main avec leur source
    for a in ov.get("ajouts") or []:
        lv = a.get("niveau", "")
        lv = [lv] if isinstance(lv, str) else list(lv)
        targets = [h for l, h in LEVEL_SECTIONS if l and l in lv] or [LEVEL_SECTIONS[-1][1]]
        for h in targets:
            rows[h].append(f"| `{a['key']}` | {esc(a.get('description', A_CONFIRMER))} | {a.get('defaut', A_CONFIRMER)} |")
    for m in ie.manual_only:
        if m["key"] in hidden:
            continue
        o = (ov.get("options") or {}).get(m["key"]) or {}
        if o.get("niveau"):
            lv = [o["niveau"]] if isinstance(o["niveau"], str) else list(o["niveau"])
        else:
            lv = [r["level"] for r in m["reads"] if r["level"]]
        targets = [h for l, h in LEVEL_SECTIONS if l and l in lv] or [LEVEL_SECTIONS[-1][1]]
        for h in dict.fromkeys(targets):
            rows[h].append(f"| `{m['key']}` | {esc(o.get('description', A_CONFIRMER))} | {o.get('defaut', A_CONFIRMER)} |")
    out = {}
    for h, r in rows.items():
        if r:
            out[h] = "| Option | Description | Valeur par défaut |\n|---|---|---|\n" + "\n".join(r)
        else:
            out[h] = "Sans objet."
    return out


def update_fiche(md: Path, ie: IE, check: bool) -> bool:
    """Réécrit le corps des titres #### générés présents dans la fiche.

    Une section vide n'a pas à figurer dans la fiche ; une section non vide dont le titre manque
    est signalée (et fait échouer --check). Renvoie True si le fichier est (était) à jour et complet.
    """
    text = md.read_text(encoding="utf-8")
    tables = render_tables(ie)
    new = text
    ok = True
    for heading, body in tables.items():
        pat = re.compile(r"(^" + re.escape(heading) + r"[ \t]*\n)(.*?)(?=^#{1,4} |\Z)", re.M | re.S)
        if pat.search(new):
            new = pat.sub(lambda m: m.group(1) + "\n" + body + "\n\n", new, count=1)
        elif body != "Sans objet.":
            ok = False
            print(f"{md.name} : titre manquant pour des options extraites du code : {heading}")
    if check:
        return ok and new == text
    if new != text:
        md.write_text(new, encoding="utf-8", newline="\n")
    return ok


def report(ies: list[IE], root: Path) -> str:
    L = ["# Rapport d'extraction des paramètres IE", "",
         f"Source : `{root}` — {len(ies)} IE analysées.", "",
         "| IE | Kit | Mécanisme | Options (tableau) | Lectures manuelles hors tableau | Niveau non établi | Jamais lues | Catalogue Studio |",
         "|---|---|---|---|---|---|---|---|"]
    for ie in ies:
        nolvl = sum(1 for p in ie.params if not levels_of(p, {}) and p.reads)
        never = sum(1 for p in ie.params if not p.reads and not p.key_uses)
        L.append(f"| {Path(ie.exe).stem} | {ie.kit} | {ie.mechanism} | {len(ie.params)} | {len(ie.manual_only)} | "
                 f"{nolvl} | {never} | {ie.studio_name or '—'} |")
    for ie in ies:
        L += ["", f"## {Path(ie.exe).stem}", "", f"- Kit : `{ie.kit}` ; projet : `{ie.vcxproj}` ; mécanisme : {ie.mechanism}",
              f"- DLL du kit : {', '.join(ie.dlls) or '—'}", f"- PDF du kit : {', '.join(ie.pdfs) or '—'}",
              f"- Catalogue Studio : {ie.studio_name or 'absent (aucun type DevIOIE<Nom> = exécutable)'}"]
        for w in ie.warnings:
            L.append(f"- ⚠ {w}")
        if ie.params:
            L += ["", "| Option | Défaut | Déclaré | Groupe (commentaire) | Lu à | Commentaire code | Studio | Remarques |",
                  "|---|---|---|---|---|---|---|---|"]
            for p in ie.params:
                reads = "<br>".join(f"{r.level or '?'} : `{r.expr[:60]}` ({r.file.split('/')[-1]}:{r.line})" for r in p.reads) \
                    or ("`.key` seulement : " + ", ".join(p.key_uses[:3]) if p.key_uses else "**jamais lu**")
                st = "<br>".join(f"{e['niveau']} : {e['libelle']}" for e in p.studio.get("entries", [])) or "—"
                L.append(f"| `{p.key}` | {p.default} | {p.file.split('/')[-1]}:{p.line} | {p.group[:50]} | {reads} | "
                         f"{p.code_comment[:80].replace('|', '/')} | {st} | {'; '.join(p.notes)} |")
        if ie.manual_only:
            L += ["", "Lectures manuelles (hors tableau) :", ""]
            for m in ie.manual_only:
                rs = "; ".join(f"{r['level'] or '?'} `{r['expr'][:50]}` ({r['file'].split('/')[-1]}:{r['line']})" for r in m["reads"])
                L.append(f"- `{m['key']}` : {rs}")
        if ie.studio_only:
            L += ["", "Options présentes dans le catalogue Studio mais absentes du code :", ""]
            for o in ie.studio_only:
                L.append(f"- `{o['key']}` ({o['niveau']}) : {o['libelle']}")
    return "\n".join(L) + "\n"


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--src", required=True, help="racine de la branche DevI/O (ex. C:\\workspace\\DevIONext17.5)")
    ap.add_argument("--ie", help="limiter à un exécutable (ex. DevIOIEModbus)")
    ap.add_argument("--update", help="fiche .md dont réécrire les tableaux générés (avec --ie)")
    ap.add_argument("--check", action="store_true", help="vérifier que les fiches déclarées dans tools/ie_fiches.yml sont à jour")
    a = ap.parse_args(argv)
    root = Path(a.src).resolve()
    ies = analyse(root, a.ie)
    OUT.mkdir(exist_ok=True)
    if a.update:
        if len(ies) != 1:
            print("--update exige --ie désignant une seule IE", file=sys.stderr)
            return 2
        update_fiche(Path(a.update), ies[0], check=False)
        print(f"ok {a.update}")
        return 0
    if a.check:
        mapping = yaml.safe_load((HERE / "ie_fiches.yml").read_text(encoding="utf-8")) if yaml else {}
        bad = 0
        byname = {Path(i.exe).stem.lower(): i for i in ies}
        for stem, md in (mapping or {}).items():
            ie = byname.get(stem.lower())
            if ie and not update_fiche(REPO / md, ie, check=True):
                print(f"PÉRIMÉ : {md} (relancer --update)")
                bad += 1
        print("ie_params --check :", "OK" if not bad else f"{bad} fiche(s) à régénérer")
        return 1 if bad else 0
    (OUT / "ie_params.json").write_text(json.dumps([asdict(i) for i in ies], ensure_ascii=False, indent=1), encoding="utf-8")
    (OUT / "ie_params_report.md").write_text(report(ies, root), encoding="utf-8")
    for ie in ies:
        print(f"{Path(ie.exe).stem:28} {ie.mechanism}  options={len(ie.params):3}  manuelles={len(ie.manual_only):2}  "
              f"studio={ie.studio_name or '-'}  {'; '.join(ie.warnings)[:80]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
