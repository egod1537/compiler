#!/usr/bin/env python3
"""Fail if any newly generated assembly contains an STX instruction."""

import argparse
from pathlib import Path
import re


STX = re.compile(r"^\s*STX(?:\s|$)", re.IGNORECASE)
STX_0_1 = re.compile(r"^\s*STX\s+0\s*,\s*1(?:\s|$)", re.IGNORECASE)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("paths", type=Path, nargs="+", help="generated .asm files or directories")
    args = parser.parse_args()
    files = set()
    for path in args.paths:
        if path.is_dir():
            found = {file.resolve() for file in path.rglob("*.asm") if file.is_file()}
        else:
            found = {path.resolve()} if path.is_file() and path.suffix == ".asm" else set()
        if not found:
            parser.error(f"no assembly files found in {path}")
        print(f"{path}: {len(found)} ASM files")
        files.update(found)

    total_stx = 0
    forbidden = 0
    for path in sorted(files):
        for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
            if STX.match(line):
                print(f"{path}:{line_number}: {line.strip()}")
                total_stx += 1
                forbidden += bool(STX_0_1.match(line))
    print(f"ASM files: {len(files)}, STX 0,1: {forbidden}, all STX: {total_stx}")
    return int(total_stx != 0)


if __name__ == "__main__":
    raise SystemExit(main())
