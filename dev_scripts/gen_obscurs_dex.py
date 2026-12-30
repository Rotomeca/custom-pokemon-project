#!/usr/bin/env python3
"""Génère src/data/obscurs_dex.h à partir de « Les 130 Pokémon Obscurs - Obscurs.csv ».
Lancer depuis la racine du dépôt : python3 dev_scripts/gen_obscurs_dex.py"""
import csv, glob, re, sys

CSV = "Les 130 Pokémon Obscurs - Obscurs.csv"
OUT = "src/data/obscurs_dex.h"

def parse_names(files, pattern, key):
    out = {}
    for f in files:
        cur = None
        text = open(f, encoding="utf-8").read()
        for blk in re.split(r"\n\s*\[(?=" + key + r"_)", text)[1:]:
            m = re.match(r"(" + key + r"_\w+)\]", blk)
            n = re.search(pattern, blk)
            if m and n:
                out.setdefault(n.group(1), []).append(m.group(1))
    return out

species = parse_names(glob.glob("src/data/pokemon/species_info/*.h") + ["src/data/pokemon/species_info.h"],
                      r'\.speciesName = _\("([^"]+)"\)', "SPECIES")
moves = parse_names(["src/data/moves_info.h"], r'\.name = COMPOUND_STRING\(\s*"([^"]+)"', "MOVE")

FORMS = {"d'Alola": "_ALOLA", "de Galar": "_GALAR", "de Hisui": "_HISUI"}
OVERRIDE = {
    "Mordudor (Coffre)": "SPECIES_GIMMIGHOUL_CHEST",
    "Meloetta Gloire Passée": "SPECIES_MELOETTA_GLOIRE_PASSE",
    "Bargantua Motif Blanc": "SPECIES_BASCULIN_WHITE_STRIPED",
    "Tauros de Paldea, Race Combative": "SPECIES_TAUROS_PALDEA_COMBAT",
    "Tauros de Paldea, Race Flamboyante": "SPECIES_TAUROS_PALDEA_BLAZE",
    "Tauros de Paldea, Race Aquatique": "SPECIES_TAUROS_PALDEA_AQUA",
    "Riolu (rival)": "SPECIES_RIOLU",
    "Sylveroy Obscur": "SPECIES_CALYREX_SHADOW",
}

def find_species(name):
    if name in OVERRIDE:
        return OVERRIDE[name]
    form = None
    for suffix, tag in FORMS.items():
        if name.endswith(" " + suffix):
            name, form = name[: -len(suffix) - 1], tag
    cands = species.get(name, [])
    if form:
        cands = [c for c in cands if c.endswith(form)]
    else:
        cands = [c for c in cands if not re.search(r"_(MEGA|GMAX|TOTEM|ALOLA|GALAR|HISUI)\w*$", c)] or cands
    return cands[0] if len(cands) >= 1 else None

MOVE_ALIAS = {"Force Chtonienne": "Force Chton.", "Hommage Posthume": "Hommg. Posthume", "Cœur de Rancœur": "Cœur Rancœur"}

def find_move(name):
    name = MOVE_ALIAS.get(name.strip(), name.strip())
    c = moves.get(name)
    return c[0] if c else None

rows = list(csv.reader(open(CSV, encoding="utf-8-sig")))[1:]
lines, bad = [], []
for r in rows:
    n, name, special = int(r[0]), r[1], r[12].split(",")[-1].strip()
    sp, mv = find_species(name), find_move(special)
    if not sp: bad.append((n, name))
    if not mv: bad.append((n, special))
    lines.append(f"    [{n - 1}] = {{ {sp}, {mv}, {int(r[3])} }}, // {n} {name}")
if bad:
    print("Introuvable :", bad); sys.exit(1)
open(OUT, "w", encoding="utf-8").write(
    "// Généré par dev_scripts/gen_obscurs_dex.py d'après le CSV. Ne pas modifier à la main.\n"
    "static const struct ObscursDexEntry sObscursDexEntries[MAX_SHADOW_ID] =\n{\n" + "\n".join(lines) + "\n};\n")
print("ok", len(lines))
