#!/usr/bin/env python3
"""Inspect the original Terminal PNGs on their fixed-pitch pixel grid."""

import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import struct
import subprocess
import tempfile

from assemble import all_captures
from run import HERE, read_json


def bitmap(path, temp):
    subprocess.run(["sips", "-s", "format", "bmp", str(path), "--out", str(temp)],
                   stdout=subprocess.DEVNULL, check=True)
    data = temp.read_bytes()
    offset = struct.unpack_from("<I", data, 10)[0]
    width, height, _, depth = struct.unpack_from("<iiHH", data, 18)
    if depth != 32 or height >= 0:
        raise ValueError("sips did not deliver a top-down 32-bit bitmap")
    levels = bytes(1 if value > 145 else 0 for value in range(256))
    return width, abs(height), data[offset::4].translate(levels)


def glyphs(path, record, temp):
    width, height, pixels = bitmap(path, temp)
    # The report window uses the same 7×14-pixel monospaced cell on each image.
    cell_w, cell_h, left, top = 7, 14, 10, 39
    lines = [record["heading"], "", *record["lines"]]
    for row, line in enumerate(lines):
        y = top + row * cell_h
        if y + cell_h > height:
            raise ValueError(f"잠재적 세로 잘림: {path}:{row + 1}")
        for col, char in enumerate(line):
            x = left + col * cell_w
            if x + cell_w > width:
                raise ValueError(f"잠재적 가로 잘림: {path}:{row + 1}:{col + 1}")
            mask = b"".join(pixels[(y + k) * width + x:(y + k) * width + x + cell_w]
                            for k in range(cell_h))
            yield row, char, mask


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=HERE)
    parser.add_argument("--json", type=Path, required=True)
    args = parser.parse_args()
    output = args.output.resolve()
    rows = [(p.parent, read_json(p)) for p in output.glob("*/*/result.txt")]
    records = all_captures(output, rows)
    archive = {}
    shapes = defaultdict(Counter)
    with tempfile.TemporaryDirectory(prefix="terminal-pixel-grid-") as scratch:
        temp = Path(scratch) / "capture.bmp"
        for path, record in records.items():
            cells = list(glyphs(path, record, temp))
            archive[path] = cells
            for _, char, mask in cells:
                if char.isascii() and char != " " and any(mask):
                    shapes[char][mask] += 1
    # Learn the native glyphs from the most frequent repeated masks. This
    # compares the actual captured pixels across images, including the digits.
    canonical = {char: counts.most_common(1)[0][0] for char, counts in shapes.items()
                 if sum(counts.values()) >= 20}
    assert len({canonical[s] for s in "0123456789PASS" if s in canonical}) == 13
    with args.json.open("w", encoding="utf-8") as stream:
        for path, cells in sorted(archive.items()):
            total = sum(char != " " for _, char, _ in cells)
            missing = [row for row, char, mask in cells if char != " " and not any(mask)]
            samples = [(row, char, mask) for row, char, mask in cells if char in canonical]
            match = sum(canonical[char] == mask for _, char, mask in samples)
            by_line = defaultdict(lambda: [0, 0])
            for row, char, mask in cells:
                if char != " ":
                    by_line[row][0] += 1
                    by_line[row][1] += int(any(mask))
            blank = [row + 1 for row, (needed, ink) in by_line.items() if needed and not ink]
            lines = ["", "", *records[path]["lines"]]
            critical = {row for row, line in enumerate(lines)
                        if line.startswith(("Result: ", "VM exit: ", "reference exit: "))}
            marker_matches = all(char not in canonical or canonical[char] == mask
                                 for row, char, mask in cells if row in critical)
            print(json.dumps({"path": str(path), "cells": total, "blank_rows": blank,
                              "present": (total - len(missing)) / max(1, total),
                              "glyphs": match / max(1, len(samples)),
                              "markers_match": marker_matches}), file=stream)


if __name__ == "__main__":
    main()
