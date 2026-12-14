#!/usr/bin/env python3
"""Strict and negative tests for anonymous primary-TU data bindings.

Uses the receipt-bound `runtime-game-screen-position` build, whose function-
local static vector and guard have no MAP symbol. Mutated MAPs live in an
ephemeral analysis directory, never in the linked-output folder.
"""
import importlib.util
from pathlib import Path
import tempfile
import tomllib

from linked_image import PEImage

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location(
    "compare_linked_function", ROOT / "scripts/compare-linked-function.py")
compare = importlib.util.module_from_spec(spec)
spec.loader.exec_module(compare)
units = tomllib.loads((ROOT / "config/match-units.toml").read_text())["units"]
target = PEImage(ROOT / "resources/th11.exe")
NAME = "runtime-game-screen-position"


def rejects(call, label):
    try:
        call()
    except ValueError:
        print("rejected:", label)
        return
    raise AssertionError("accepted a false private data binding: " + label)


def mutated(unit, change):
    result = dict(unit)
    result["linkages"] = [dict(field) for field in unit["linkages"]]
    change(result["linkages"])
    return result


unit = units[NAME]
directory = ROOT / unit["output_dir"]
image = PEImage(directory / "source.exe")
map_path = directory / "source.map"
pdb_path = directory / "source.pdb"
private = [i for i, field in enumerate(unit["linkages"]) if field.get("private_data")]
assert len(private) == 6

result = compare.replay(unit, image, map_path, pdb_path, target)
assert result["result"] == "exact" and result["difference_count"] == 0
print("strict:", NAME, "exact with", len(private), "private data fields")

first = private[0]


def named(rows):
    rows[first]["symbol"] = "?output@?1??RuntimeGameScreenPosition@@4UScreenPosition@@A"


def relative(rows):
    rows[first]["type"] = "REL32"


def addend(rows):
    rows[first]["addend"] = 4


rejects(lambda: compare.fields(mutated(unit, named)), "private field with a symbol")
rejects(lambda: compare.fields(mutated(unit, relative)), "non-DIR32 private field")
rejects(lambda: compare.fields(mutated(unit, addend)), "private field with an addend")


def unmarked(rows):
    del rows[first]["private_data"]


rejects(lambda: compare.fields(mutated(unit, unmarked)), "unnamed field without the marker")


def broken_layout(rows):
    rows[private[-1]]["target"] += 4


rejects(lambda: compare.replay(mutated(unit, broken_layout), image, map_path, pdb_path, target),
        "private fields with inconsistent storage layout")


def into_code(rows):
    for index in private:
        rows[index]["target"] = rows[index]["target"] - 0x4C9AB0 + 0x401000


rejects(lambda: compare.replay(mutated(unit, into_code), image, map_path, pdb_path, target),
        "private data target in executable code")


def shifted(rows):
    for index in private:
        rows[index]["target"] += 0x10


replay = compare.replay(mutated(unit, shifted), image, map_path, pdb_path, target)
assert replay["result"] == "mismatch" and replay["difference_count"] > 0
print("rejected: consistently shifted native storage address")

original_map = map_path.read_text(encoding="cp1252")
anchor = [line for line in original_map.splitlines() if "__real@4040000000000000" in line]
assert len(anchor) == 1
section_offset = None
for contribution in compare.pdb_section_contributions(pdb_path)["contributions"]:
    if contribution["section_number"] == 3 and contribution["object"].lower().endswith("source.ltcg.obj"):
        section_offset = int(contribution["section_offset"])
        break
assert section_offset is not None
address = image.image_base + image.section(3).rva + section_offset
fake = f" 0003:{section_offset:08x}       ?g_Fake@@3HA {address:08x}     source.ltcg.obj"
with tempfile.TemporaryDirectory(dir=ROOT / ".analysis") as location:
    altered_map = Path(location) / "mutated.map"
    altered_map.write_text(original_map.replace(anchor[0], anchor[0] + "\n" + fake), encoding="cp1252")
    rejects(lambda: compare.replay(unit, image, altered_map, pdb_path, target),
            "private data contribution named by a MAP public")

print("private data strict replay and negative tests: PASS")
