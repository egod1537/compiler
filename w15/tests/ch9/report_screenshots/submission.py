#!/usr/bin/env python3
"""Recheck the 50 submission cases and link the existing Terminal captures."""

import argparse
import csv
from hashlib import sha256
from pathlib import Path
import re
import subprocess

from assemble import table
from capture import TerminalCapture, dimensions
from run import HERE, ROOT, STX, STX_01, build, cases, execute_case, read_json


SUITE = HERE / "suite"
PILOT = ROOT / "tests/final/screenshots/01_arithmetic-macos.png"
PILOT_SHA = "551f2d8eab07cf590332d399a3463f790eaa961c24da202b25bd5e9ec6359c43"
PILOT_SOURCE_REVISION = "6cf3af3223480a29d3a79d8140fc41e7360c0c17"
BUILD_INPUTS = ("Makefile", "c.y", "c.l", "support.c", "print.c", "semantic.c",
                "print_sem.c", "main.c", "code_gen.c", "type.h", "support.h",
                "interpreter/interp.y", "interpreter/interp.l", "interpreter/interp.c",
                "interpreter/lib.c", "interpreter/type.h")
RESULT_VALUES = ("expected", "kind", "compiler_exit", "reference_compile_exit",
                 "reference_exit", "vm_output", "vm_exit", "vm_block", "diagnostic", "status")
RESULT_FILES = ("input.c", "stdin.txt", "program.asm")


def digest(path):
    return sha256(path.read_bytes()).hexdigest()


def snapshot_matches(tree, before):
    return subprocess.run(["git", "diff", "--quiet", before, "HEAD", "--", *BUILD_INPUTS],
                          cwd=tree, check=False).returncode == 0


def reference_output(row):
    # Clang prefixes diagnostics with the absolute checkout path.
    value = row["reference_output"]
    return re.sub(r"(?m)^/[^\n]*?(/tests/ch9/suite/cases/)", r"\1", value)


def evidence(review, folder, fresh, row, same_build):
    original = read_json(folder / "result.txt")
    same_values = all(row.get(field) == original.get(field) for field in RESULT_VALUES)
    same_values = same_values and reference_output(row) == reference_output(original)
    same_files = all(
        (folder / name).exists() == (fresh / name).exists()
        and (not (folder / name).exists() or (folder / name).read_bytes() == (fresh / name).read_bytes())
        for name in RESULT_FILES
    )
    terminal = (folder / "terminal.txt").read_text(encoding="utf-8")
    transcript_matches = (f"Result: {row['status']}\n" in terminal and
                          (folder / "input.c").read_text(encoding="utf-8") in terminal)
    if (fresh / "program.asm").exists():
        transcript_matches = transcript_matches and (fresh / "program.asm").read_text(encoding="utf-8") in terminal
    if not all((same_build, same_values, same_files, transcript_matches)):
        return [], "비교 불일치", f"빌드 입력 {same_build}, 결과 {same_values}, 파일 {same_files}, 화면 기록 {transcript_matches}"
    if row["case_id"] == "01_arithmetic":
        if PILOT.is_file() and digest(PILOT) == PILOT_SHA and dimensions(PILOT) == (502, 824):
            return [PILOT], "시범 재사용", "승인된 맥 Terminal 원본"
        return [], "누락", "승인된 시범 PNG 해시 또는 크기 불일치"
    images = []
    for capture in original["captures"]:
        path = folder / capture["file"]
        checked = review.get(str(path.relative_to(HERE)))
        if (not path.is_file() or not checked or checked["review"] == "직접 확인 필요" or
                dimensions(path) != (capture["width"], capture["height"])):
            return [], "누락", f"캡처를 검증할 수 없음 {path.name}"
        images.append(path)
    return images, ("재사용" if images else "누락"), "이전 사진의 데이터와 재실행 결과 비교"


def recheck_logs(out, result_dir, row, confirmation):
    out.write(f"\n[{row['case_id']}] {row['status']} / {confirmation}\n")
    for name in ("reference.log", "compile.log", "vm.log", "compare.log"):
        path = result_dir / name
        if path.is_file():
            for line in path.read_text(encoding="utf-8").splitlines():
                if line.startswith(("$ ", "[종료 코드]")):
                    out.write(line + "\n")


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--tree", type=Path, required=True, help="격리한 저장소의 w15")
    cli.add_argument("--work", type=Path, required=True, help="새 빌드 및 실행 로그 디렉터리")
    args = cli.parse_args()
    tree, work = args.tree.resolve(), args.work.resolve()
    work.mkdir()
    revision = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=tree, text=True).strip()
    capture_revision = (HERE / "build/environment.log").read_text(encoding="utf-8").splitlines()[0]
    same_build = snapshot_matches(tree, capture_revision)
    pilot_matches = snapshot_matches(tree, PILOT_SOURCE_REVISION)
    listed = [spec for group, spec in cases() if group == "suite"]
    assert len(listed) == 50 and sum("diagnostic" in spec for spec in listed) == 3
    assert [int(spec["case"][:2]) for spec in listed] == [n for n in range(1, 52) if n != 23]
    capture = TerminalCapture(None)
    ok, _ = build(tree, work / "build", capture, "Submission compiler and VM build")
    if not ok:
        raise SystemExit(f"빌드 실패. {work / 'build/build.log'}")
    with (HERE / "visual_review.tsv").open(encoding="utf-8") as previous:
        review = {r["png"]: r for r in csv.DictReader(previous, delimiter="\t")}
    fields = ("case_id", "feature", "kind", "input", "stdin", "expected", "basis",
              "reference_output", "reference_compile_exit", "reference_exit", "compiler_exit",
              "compiler_diagnostic", "vm_output", "vm_exit", "status", "asm",
              "capture_status", "image_paths", "image_sizes", "image_sha256",
              "original_logs", "description", "verification")
    rows, count_stx, count_stx01, assembly_count = [], 0, 0, 0
    with (SUITE / "recheck.log").open("w", encoding="utf-8") as out:
        out.write(f"검증 커밋 {revision}\n캡처 빌드 커밋 {capture_revision}\n")
        environment = ["sw_vers", "uname -m", "clang --version"]
        for command in environment:
            out.write(subprocess.check_output(command.split(), text=True))
        out.write("\n[클린 빌드 실행 및 종료 상태]\n")
        out.write((work / "build/terminal.txt").read_text(encoding="utf-8"))
        out.write("\n[개별 실행 및 캡처 비교]\n")
        for spec in listed:
            name = spec["case"]
            fresh, scratch = work / name, work / "temporary" / name
            scratch.mkdir(parents=True)
            row = execute_case(tree, fresh, scratch, "suite", spec, capture)
            for asm in fresh.glob("*.asm"):
                code = asm.read_text(encoding="utf-8")
                count_stx += len(STX.findall(code))
                count_stx01 += len(STX_01.findall(code))
                assembly_count += 1
            old = SUITE / name
            images, mode, note = evidence(review, old, fresh, row,
                                          same_build and (name != "01_arithmetic" or pilot_matches))
            recheck_logs(out, fresh, row, mode)
            row.update(
                stdin=str(spec["input"].relative_to(ROOT)) if spec["input"] else "N/A",
                compiler_diagnostic=row.get("diagnostic", ""),
                asm=str((old / "program.asm").relative_to(ROOT)) if (old / "program.asm").exists() else row["asm"],
                capture_status=mode,
                image_paths=" ".join(str(path.relative_to(ROOT)) for path in images),
                image_sizes=" ".join(f"{w}x{h}" for w, h in map(dimensions, images)),
                image_sha256=" ".join(map(digest, images)),
                original_logs=" ".join(str(p.relative_to(ROOT)) for p in sorted(old.glob("*.log"))),
                verification=note,
            )
            rows.append(row)
        out.write(f"\n새 ASM {assembly_count}개, STX {count_stx}건, STX 0,1 {count_stx01}건\n")
    table(SUITE / "manifest.tsv", fields, rows)
    passes = sum(r["status"] == "PASS" for r in rows)
    reused = sum(bool(r["image_paths"]) for r in rows)
    image_count = sum(len(r["image_paths"].split()) for r in rows)
    print(f"{revision}\n{passes} PASS, {len(rows) - passes} FAIL, 재사용 {reused}/50, PNG {image_count}")
    print(f"새 ASM {assembly_count}개, STX {count_stx}건, STX 0,1 {count_stx01}건")
    return int(passes != 50 or reused != 50 or count_stx != 0)


if __name__ == "__main__":
    raise SystemExit(main())
