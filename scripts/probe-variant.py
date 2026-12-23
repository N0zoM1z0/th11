#!/usr/bin/env python3
"""Fast source-variant probe for one linked /GL unit. Diagnostic only.

A variant recompiles only the unit's primary TU and relinks it with the other
objects left by the unit's last build (build-match-unit.py or
check-frontier.py), which takes a few seconds instead of a full cold rebuild.
The result is the masked difference of the unit's first function against the
original, plus the frame size. It grants no exact credit: apply a winning edit
to src/ and check the frontier and the linked Oracle normally.

A variant is a list of (file name in src/, old text, new text) edits; every old
text must occur exactly once. Import this module to sweep many variants, or run

    scripts/repo-python scripts/probe-variant.py --unit NAME [--variant DIR] [--show TAG]

where DIR holds edited copies of src/ files (only the primary TU and headers it
includes are recompiled; edits to support sources need a real unit build).
"""
from __future__ import annotations

import argparse
import difflib
import re
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))

import ltcg_link  # noqa: E402
from linked_image import PEImage, linked_code_fields, linked_functions, map_publics  # noqa: E402

PROBES = ROOT / "build/probe-ltcg/variant"


class Unit:
    def __init__(self, name: str):
        with (ROOT / "config/match-units.toml").open("rb") as stream:
            self.unit = tomllib.load(stream)["units"][name]
        self.name = name
        self.base = ROOT / self.unit["output_dir"]
        if not (self.base / "source.exe").is_file():
            raise ValueError(f"build {name} once before probing variants")
        self.primary = Path(self.unit["source"]).name
        self.target = PEImage(ROOT / "resources/th11.exe")
        self.original = self.target.read_address(self.unit["target_address"], self.unit["size"])

    def retarget(self, symbol: str, address: int, size: int) -> None:
        self.unit = dict(self.unit, symbol=symbol, target_address=address, size=size)
        self.original = self.target.read_address(address, size)

    def build(self, tag: str, edits=(), overlay: Path | None = None,
              listing: bool = False) -> Path:
        directory = PROBES / self.name / tag
        if directory.exists():
            shutil.rmtree(directory)
        directory.mkdir(parents=True)
        for source in (ROOT / "src").iterdir():
            (directory / source.name).symlink_to(source)
        # compile-probe.sh resolves symlinks, so the primary TU and every edited
        # file must be real copies or the compiler silently reads src/.
        real = {name for name, _, _ in edits} | {self.primary}
        real |= {path.name for path in (ROOT / "src").glob(Path(self.primary).stem + "*.inc")}
        for name in real:
            (directory / name).unlink(missing_ok=True)
            shutil.copy(ROOT / "src" / name, directory / name)
        if overlay is not None:
            for path in overlay.iterdir():
                (directory / path.name).unlink(missing_ok=True)
                shutil.copy(path, directory / path.name)
        for name, old, new in edits:
            path = directory / name
            text = path.read_text()
            if text.count(old) != 1:
                raise ValueError(f"{name}: edit text occurs {text.count(old)} times: {old[:60]!r}")
            path.write_text(text.replace(old, new))
        obj = directory / "source.ltcg.obj"
        include = "/I" + str(directory.relative_to(ROOT))
        profile = [include if flag == "/Isrc" else flag for flag in self.unit["profile"]]
        ltcg_link.compile_source(directory / self.primary, obj, profile)
        linker, environment = ltcg_link.tool_environment()
        # Name the objects from the unit: the output directory keeps stale ones
        # whenever the support list is reordered.
        normal = set(self.unit.get("normal_support_sources", []))
        supports = [self.base / f"support-{index:02d}-{Path(source).stem}."
                    f"{'normal' if source in normal else 'ltcg'}.obj"
                    for index, source in enumerate(self.unit.get("support_sources", []))]
        anchor = self.base / "link-anchors.obj"
        aliases = self.base / "link-aliases.rsp"
        command = ltcg_link.link_command(
            linker, environment, [obj, *supports], self.unit["entry"],
            directory / "source.exe", directory / "source.map", directory / "source.pdb",
            anchor if anchor.is_file() else None, aliases if aliases.is_file() else None)
        if listing:
            # /GL code generation happens in the linker, which writes one
            # <source>.asm per object into its working directory.
            command.insert(command.index(str(linker)) + 1, "/d2:-FAs")
            linked = subprocess.run(command, cwd=directory, env=environment, text=True,
                                    errors="replace", stdout=subprocess.PIPE,
                                    stderr=subprocess.STDOUT)
        else:
            linked = ltcg_link.run(command, environment=environment)
        if linked.returncode != 0:
            raise ValueError(f"{tag}: link failed\n{linked.stdout[-3000:]}")
        return directory

    def measure(self, directory: Path) -> tuple[int, set[int], bytes]:
        image = PEImage(directory / "source.exe")
        linked = linked_functions(directory / "source.exe", directory / "source.map",
                                  directory / "source.pdb")
        matches = [f for f in linked["functions"] if f["symbol"] == self.unit["symbol"]]
        if len(matches) != 1:
            raise ValueError(f"{self.unit['symbol']} has {len(matches)} linked extents")
        start, length = int(matches[0]["address"], 0), int(matches[0]["size"])
        candidate = image.read_address(start, length)
        fields = linked_code_fields(image, map_publics(directory / "source.map"), start, length)["fields"]
        masked = {int(f["offset"]) + i for f in fields for i in range(int(f["width"]))}
        size = int(self.unit["size"])
        differing = {i for i in range(min(size, length))
                     if i not in masked and self.original[i] != candidate[i]}
        differing.update(range(min(size, length), max(size, length)))
        self.candidate_base = start
        return length, differing, candidate

    def summary(self, tag: str, edits=(), baseline: set[int] | None = None) -> str:
        """Build one variant and describe it in one line."""
        try:
            length, differing, candidate = self.measure(self.build(tag, edits))
        except (OSError, ValueError) as error:
            return f"{tag}: {str(error)[:300]}"
        text = f"{tag}: {length} bytes, {len(differing)} differ"
        # `sub esp, imm32` of an aligned x86 frame, when the prologue has one.
        at = candidate[:0x40].find(b"\x81\xec")
        if at >= 0:
            text += f", frame 0x{int.from_bytes(candidate[at + 2:at + 6], 'little'):X}"
        if baseline is not None:
            text += (f", fixed {len(baseline - differing)}, new {len(differing - baseline)}")
        return text


def instructions(code: bytes, base: int) -> list[tuple[int, str, str]]:
    """(offset, comparison key, text) rows; stack offsets and targets masked.

    Decoding stops at the first switch table that the code refers to.
    """
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.skipdata = True
    rows = []
    end = len(code)
    for item in md.disasm(code, 0):
        if item.address >= end:
            break
        for value in re.findall(r"\[\w+(?:\*4)? \+ (0x[0-9a-f]+)\]", item.op_str):
            offset = int(value, 16) - base
            if item.address < offset < end:
                end = offset
        text = f"{item.mnemonic} {item.op_str}"
        # Only ESP slots: optimized code often holds an object pointer in EBP.
        key = re.sub(r"(esp(?: \+ e\w\w(?:\*\d)?)?) ([+-]) (?:0x[0-9a-f]+|\d)\]", r"\1 \2 S]", text)
        key = re.sub(r"0x[0-9a-f]{6,}", "G", key)
        if item.mnemonic.startswith("j") or item.mnemonic == "call":
            key = item.mnemonic + " T"
        rows.append((item.address, key, text))
    return rows


def structural_diff(original: bytes, candidate: bytes, limit: int = 40,
                    bases: tuple[int, int] = (0, 0)) -> str:
    """Aligned instruction hunks that differ after masking layout-only operands."""
    a, b = instructions(original, bases[0]), instructions(candidate, bases[1])
    matcher = difflib.SequenceMatcher(None, [r[1] for r in a], [r[1] for r in b], autojunk=False)
    lines, hunks, removed, added = [], 0, 0, 0
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        if tag == "equal":
            continue
        hunks += 1
        removed += i2 - i1
        added += j2 - j1
        if hunks <= limit:
            at = a[min(i1, len(a) - 1)][0]
            lines.append(f"--- {tag} original +{at:X} candidate +{b[min(j1, len(b) - 1)][0]:X}")
            lines += [f"  -{r[0]:05X} {r[2]}" for r in a[i1:i2][:14]]
            lines += [f"  +{r[0]:05X} {r[2]}" for r in b[j1:j2][:14]]
    lines.append(f"{hunks} hunks: {removed} original / {added} candidate instructions of {len(a)}")
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--unit", required=True)
    parser.add_argument("--variant", type=Path, help="directory of edited src/ files")
    parser.add_argument("--tag", default="cli")
    parser.add_argument("--diff", type=int, metavar="HUNKS", help="print an instruction-level diff")
    parser.add_argument("--built", action="store_true", help="measure the unit's last real build")
    parser.add_argument("--listing", action="store_true",
                        help="also write the /GL assembly listings (stack slots by local name)")
    parser.add_argument("--function", nargs=3, metavar=("SYMBOL", "ADDRESS", "SIZE"),
                        help="measure another owner of the same image")
    args = parser.parse_args()
    unit = Unit(args.unit)
    if args.function:
        unit.retarget(args.function[0], int(args.function[1], 0), int(args.function[2], 0))
    directory = unit.base if args.built else unit.build(args.tag, overlay=args.variant,
                                                        listing=args.listing)
    length, differing, candidate = unit.measure(directory)
    shown = ",".join(f"{o:X}" for o in sorted(differing)[:40])
    print(f"{length} bytes, {len(differing)} differ" + (f": {shown}" if differing else ""))
    if args.diff is not None:
        print(structural_diff(unit.original, candidate, args.diff,
                              (unit.unit["target_address"], unit.candidate_base)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
