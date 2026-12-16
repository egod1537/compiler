#!/usr/bin/env python3
"""Build the report inventory from the original case records and image review."""

import argparse
from collections import Counter
import csv
from difflib import SequenceMatcher
import json
from pathlib import Path
import re
import unicodedata

from capture import dimensions
from run import GROUPS, HERE, LABELS, LEGACY_TOTAL, TOTAL, cases, read_json, tsv_cell


def table(path, fields, rows):
    with path.open("w", encoding="utf-8", newline="") as output:
        writer = csv.writer(output, delimiter="\t", lineterminator="\n")
        writer.writerow(fields)
        for row in rows:
            writer.writerow([tsv_cell(row.get(field, "")) for field in fields])


def normalized(value):
    return "".join(c.casefold() for c in unicodedata.normalize("NFKC", value) if c.isalnum())


def all_captures(output, results):
    records = {}
    for folder, row in results:
        for record in row["captures"]:
            records[folder / record["file"]] = record
    for pattern in ("**/captures.json", "historical/**/history.json"):
        for path in output.glob(pattern):
            info = read_json(path)
            entries = info["captures"] if isinstance(info, dict) else info
            for record in entries:
                records[path.parent / record["file"]] = record
    assert set(records) == set(output.rglob("*.png")), "PNG 및 기록 목록 불일치"
    return records


def review(output, records, ocr_paths, grid_path):
    observations = {}
    for path in ocr_paths:
        with path.open(encoding="utf-8") as source:
            for line in source:
                item = json.loads(line)
                observations[Path(item["path"])] = item
    assert set(observations) == set(records), "OCR 디코딩 목록과 PNG가 일치하지 않음"
    with grid_path.open(encoding="utf-8") as source:
        grid = {Path(item["path"]): item for item in map(json.loads, source)}
    assert set(grid) == set(records), "픽셀 검사 목록과 PNG가 일치하지 않음"
    rows = []
    suspect = []
    for path, expected in sorted(records.items()):
        ocr = observations[path]
        size = dimensions(path)
        assert size == (expected["width"], expected["height"]) == (ocr["width"], ocr["height"]), path
        lines = sorted(ocr["lines"], key=lambda line: (-round(line["y"], 3), line["x"]))
        seen = [line["text"] for line in lines]
        visible = "\n".join(seen)
        heading = normalized(expected["heading"])
        heading_score = max((SequenceMatcher(None, heading, normalized(line)).ratio()
                             for line in seen[:5]), default=0)
        expected_body = normalized(expected["heading"] + "\n" + "\n".join(expected["lines"]))
        observed_body = normalized("\n".join(seen[1:]))
        score = SequenceMatcher(None, expected_body, observed_body, autojunk=False).ratio()
        final = next((s for s in expected["lines"] if s.startswith("Result: ")), "")
        verified_final = not final or normalized(final) in normalized(visible)
        relative = str(path.relative_to(output))
        pixels = grid[path]
        valid_grid = (pixels["present"] >= .995 and pixels["glyphs"] >= .95
                      and not pixels["blank_rows"] and pixels["markers_match"])
        verified_ocr = heading_score >= .65 and score >= .72 and verified_final
        status = "열기·OCR·픽셀 확인" if valid_grid and verified_ocr else (
            "열기·픽셀 확인, OCR 일부 오인식" if valid_grid else "직접 확인 필요")
        if status == "직접 확인 필요":
            suspect.append((relative, heading_score, score, final, visible[-270:]))
        rows.append({"png": relative, "size": f"{size[0]}x{size[1]}", "heading": f"{heading_score:.3f}",
                     "transcript": f"{score:.3f}", "visible_cells": f"{pixels['present']:.3f}",
                     "glyph_match": f"{pixels['glyphs']:.3f}", "result_marker": final, "review": status})
    table(output / "visual_review.tsv",
          ("png", "size", "heading", "transcript", "visible_cells", "glyph_match", "result_marker", "review"), rows)
    return suspect


def summary(output, results, count, history):
    counts = Counter((row["group"], row["status"]) for _, row in results)
    kinds = Counter(row["kind"] for _, row in results)
    passing = sum(value for (_, status), value in counts.items() if status == "PASS")
    terminal = sum(len(row["captures"]) for _, row in results)
    build_log = (output / "build/build.log").read_text(encoding="utf-8")
    warnings = len(re.findall(r": warning:", build_log))
    original = (output / "build/environment.log").read_text(encoding="utf-8").splitlines()[0]
    result = [
        "# 최종 과제 테스트 실행·캡처",
        "",
        f"빌드 기준 커밋은 `{original}`이다. macOS arm64에서 Apple Clang과 새로 빌드한 parser·VM으로 실행했다.",
        f"기존 {LEGACY_TOTAL}건과 최신 원격 w15 커밋에서 추가된 종합 36~51번 16건을 실행해 "
        f"**{passing} PASS, {len(results) - passing} FAIL, 0 미실행**을 기록했다.",
        f"PNG는 전체 **{count}장**, 최종 {TOTAL}건의 실행 캡처는 **{terminal}장**이다.",
        "",
        "| 실행군 | 실행 | 캡처 완료 케이스 | PASS | FAIL | PNG |",
        "| --- | ---: | ---: | ---: | ---: | ---: |",
    ]
    for group in (*GROUPS, "smoke_vm"):
        members = [row for _, row in results if row["group"] == group]
        result.append(f"| {LABELS[group]} | {len(members)} | {sum(bool(r['captures']) for r in members)} | "
                      f"{counts[group, 'PASS']} | {counts[group, 'FAIL']} | {sum(len(r['captures']) for r in members)} |")
    result += [
        "",
        f"C 정상 실행 {kinds['C + VM']}건, C 기대 오류 {kinds['negative C']}건, "
        f"수동 ASM {kinds['manual VM ASM']}건이다. 수동 ASM은 정상 9건, 기대 피연산자 오류 8건이다.",
        "스모크의 기본·지정 출력은 별도 실행했다. 종합 23번과 과거 정상 switch 테스트는 최종 집계에서 제외했다.",
        "원격 커밋 ca09c47은 종합 입력 16개만 추가했으며 컴파일러·VM 소스와 기존 83건의 기대값은 같다. 새 커밋으로 클린 빌드하고 99건을 모두 다시 실행했다.",
        "재귀 타입·CH6·CH7·CLI는 이번 범위 밖이며 기존 최종 검증 기록을 보존했다.",
        "시범과 같은 입력을 새 클린 빌드에서 실행해 실캡처했다. 이전 Google Docs 시범 탭은 보존했다.",
        "",
        "## 빌드와 검증",
        "",
        f"- 컴파일러와 VM 클린 빌드 성공. 기존 Bison 충돌 및 C 원형·형식 관련 경고를 포함해 `warning:` 진단 {warnings}건을 [빌드 로그](build/build.log)에 보존했다.",
        "- 피연산자 a=0과 1의 ASM 차이 및 실행 구간 4쌍을 [별도 비교](smoke_vm/equivalence/comparison.log)에 기록했다.",
        f"- [생성 ASM 검사](scan.log)에서 {(output / 'scan.log').read_text().splitlines()[0]}.",
        "- [manifest.tsv](manifest.tsv)에 명령 로그, 입력, 기대값, 실제 출력·종료 코드, 이미지 경로·크기를 연결했다. TSV의 탭·줄바꿈·역슬래시는 이스케이프했다.",
        "- 실제 macOS Terminal 창에서 자동 실행기가 기록한 명령과 출력이 표시된 화면을 macOS `screencapture`로 찍었다. 경로는 화면에서 변수로 줄였으며 전체 명령은 각 로그에 있다. PNG마다 디코딩, 크기, OCR 및 실제 글자 픽셀을 대조해 제목, 실행 내용, 판정 표기와 잘림 여부를 [검토](visual_review.tsv)했다.",
        "- 현재 테스트를 처음 집계할 때 Clang 진단의 따옴표와 switch 기준 실행의 반환값 20 때문에 비교 규칙에서 5건을 오분류했다. [첫 비교 결과](build/comparison_corrections.log)를 보존하고 러너만 고친 뒤 같은 클린 빌드에서 해당 케이스를 재실행했다.",
        "",
        "## 기준 실행과의 차이",
        "",
    ]
    for folder, row in results:
        if row["basis"] in ("수치 비교", "VM ABI 독립 기대값; 호스트 참고") or row["status"] == "FAIL":
            result.append(f"- [{row['group']}/{row['case_id']}]({folder.relative_to(output)}/result.txt) {row['description']}")
    result += [
        "- 표준 C에서 실행되는 switch, 문자열 배열 초기화 및 구조체 통째 대입은 교육용 컴파일러의 기존 미지원 진단으로 별도 판정했다. switch 기준 프로그램이 반환하는 20은 입력에 명시된 값이다.",
        "- 구문 오류, 미선언 변수, 반복문·switch 문맥 오류는 Clang과 제작 컴파일러의 진단 유형 및 비정상 종료를 함께 확인했다. C 음성 입력의 부분 ASM은 있을 때만 보존했고 VM에서 실행하지 않았다.",
        "- 수동 ASM에는 역사적인 STX 입력이 포함된다. 생성 ASM 검사에서는 수동 입력을 제외했다.",
        "",
        "## 과거 오류 기록",
        "",
        f"[역사적 결과표](historical/results.tsv)에 재빌드·실행 기록 {len(history)}개를 정리했다. 이 기록은 최종 {TOTAL}건에 포함하지 않는다.",
        "구문·의미 음성 입력의 기대 진단, 인터프리터 빌드 경로와 호환성, 포인터 변환 빌드 오류, STO·정상 종료, 구조체 코드 생성, 문자열 입력, 초기화, 후위 증감과 STX 변경을 커밋별로 비교했다.",
        "커밋에 없는 switch char 중간 구현은 원본 로그·ASM으로 보존했다. 기록된 바이너리를 대체하지 않고, 과거 정상 switch 버전의 VM에서 보존 ASM을 재실행했다. switch 구현은 과거 검증 항목이다.",
        "",
        "| 사례 | 수정 전 관측 | 수정 후 관측 |",
        "| --- | --- | --- |",
        "| 인터프리터 빌드 | 상위 디렉터리에서 입력 경로 오류. 4ce0e8d 호환성 오류 13건, fcc80bd 4건 | 올바른 경로에서 b17c5fa 빌드 종료 0 |",
        "| 코드 생성기 포인터 변환 | 51585d4 오류 8건 | 5c88426 오류 0건 |",
        "| STO 스모크·종료 상태 | a1dd120에서 출력 직후 PC 14의 피연산자 오류와 종료 1. 88e6b94에서 종료 14 | 9496329에서 result=42, 종료 0 |",
        "| 구조체 및 문자열 입력 | 197d2c5 구조체 미구현 진단. 문자열은 빈 출력 | 8dd88ff에서 7, hello |",
        "| 지역·전역 초기화 | 8dd88ff에서 두 값 모두 0 | e16cc2b에서 각각 10, 8 |",
        "| 후위 증감과 STX | 1c36fb4에서 10,30,4,10,21,30,39. 연쇄 대입의 ASM에 STX 4건 | 9db2bf5에서 10,20,2,11,19,30,40, 연쇄 대입 ASM STX 0건 |",
        "| 과거 switch char 상수·선택식 | 원본 중간 ASM 재실행에서 832000, 256,90, 90,11,layout | 1c36fb4에서 48000, 256,20, 20,11,layout |",
        "",
        "## 재현",
        "",
        "다음은 저장소 루트에서 새 격리 빌드와 결과를 여는 예다. `--window`에는 실행 중인 macOS Terminal 창의 ID를 넣는다. 창을 지정하지 않으면 로그만 기록한다.",
        "",
        "```sh",
        'scratch=$(mktemp -d)',
        'git worktree add --detach "$scratch/source" ' + original,
        'python3 -B w15/tests/ch9/report_screenshots/run.py --tree "$scratch/source/w15" --output "$scratch/report" --window <Terminal-window-id>',
        "```",
        "",
        "과거 검증은 `historical.py --worktrees`에 사용한 SHA별 격리 작업 트리의 상위 경로를 넘긴다. 캡처 PNG의 OCR 도구는 `inspect.swift`, 결과표 및 파일 검증은 `assemble.py`에 있다.",
    ]
    (output / "SUMMARY.md").write_text("\n".join(result) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=HERE)
    parser.add_argument("--ocr", type=Path, action="append", required=True)
    parser.add_argument("--grid", type=Path, required=True)
    args = parser.parse_args()
    output = args.output.resolve()
    rows = []
    for group, spec in cases():
        folder = output / group / spec["case"]
        row = read_json(folder / "result.txt")
        assert row["group"] == group and row["case_id"] == spec["case"]
        assert row["status"] in ("PASS", "FAIL") and row["execution"] == "재실행"
        source = folder / f"input{spec['source'].suffix}"
        assert source.read_bytes() == spec["source"].read_bytes(), source
        if spec["input"]:
            assert (folder / "stdin.txt").read_bytes() == spec["input"].read_bytes(), source
        c_mode = source.suffix == ".c"
        assert (folder / "reference.log").is_file() == c_mode and (folder / "compile.log").is_file() == c_mode
        assert (folder / "vm.log").is_file() == (row["vm_exit"] != "미실행")
        assert (folder / "program.asm").is_file() == (row["asm"] == "program.asm")
        assert row["captures"], folder
        row.update(
            saved_input=str(source.relative_to(output)),
            stdin=str((folder / "stdin.txt").relative_to(output)) if spec["input"] else "N/A",
            asm=str((folder / "program.asm").relative_to(output)) if row["asm"] == "program.asm" else row["asm"],
            capture_files=" ".join(str((folder / p["file"]).relative_to(output)) for p in row["captures"]),
            capture_sizes=" ".join(f"{p['width']}x{p['height']}" for p in row["captures"]),
            logs=" ".join(str(p.relative_to(output)) for p in sorted(folder.glob("*.log"))),
        )
        rows.append((folder, row))
    assert len(rows) == TOTAL
    assert sum(row["scope"] == "기존 83건" for _, row in rows) == LEGACY_TOTAL
    assert len(list(output.glob("*/*/result.txt"))) == len(rows)
    history = []
    for path in sorted((output / "historical").rglob("history.json")):
        item = read_json(path)
        item.update(record=str(path.relative_to(output)),
                    images=" ".join(str((path.parent / i["file"]).relative_to(output)) for i in item["captures"]))
        history.append(item)
    table(output / "historical/results.tsv",
          ("record", "revision", "expected", "observed", "diagnostic", "compiler_exit",
           "vm_exit", "description", "images"), history)
    records = all_captures(output, rows)
    suspect = review(output, records, args.ocr, args.grid)
    table(output / "manifest.tsv",
          ("group", "case_id", "feature", "scope", "kind", "input", "saved_input", "stdin", "basis",
           "expected", "reference_output", "reference_compile_exit", "reference_exit", "compiler_exit",
           "vm_output", "vm_exit", "status", "asm", "logs", "capture_files", "capture_sizes",
           "description", "note", "execution"), [row for _, row in rows])
    summary(output, rows, len(records), history)
    print(json.dumps({"cases": len(rows), "final_png": sum(len(row["captures"]) for _, row in rows),
                      "all_png": len(records), "review": suspect}, ensure_ascii=False, indent=2))
    return int(bool(suspect))


if __name__ == "__main__":
    raise SystemExit(main())
