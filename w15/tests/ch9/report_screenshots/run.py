#!/usr/bin/env python3
"""Execute the current report cases and capture the live Terminal transcript."""

from __future__ import annotations

import argparse
from collections import Counter
import csv
from dataclasses import dataclass
import difflib
import json
import importlib.util
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys
import tempfile

from capture import TerminalCapture


HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
CH9 = ROOT / "tests/ch9"
sys.dont_write_bytecode = True
runner_spec = importlib.util.spec_from_file_location("chapter9_runner", CH9 / "suite/run.py")
chapter9 = importlib.util.module_from_spec(runner_spec)
sys.modules[runner_spec.name] = chapter9
runner_spec.loader.exec_module(chapter9)
END, START = chapter9.END, chapter9.START
diagnostics, execution_sections = chapter9.diagnostics, chapter9.execution_sections
output_matches, tsv_cell = chapter9.output_matches, chapter9.tsv_cell


GROUPS = {"suite": 50, "initializers": 12, "stx_removal": 12, "switch_removal": 6}
LEGACY_TOTAL = 83
TOTAL = sum(GROUPS.values()) + 19
LABELS = {"suite": "9장 기본 종합", "initializers": "초기화", "stx_removal": "STX 제거",
          "switch_removal": "switch 미지원·반복문", "smoke_vm": "스모크·VM 피연산자"}
HOST_ERRORS = {
    ("suite", "33_missing_semicolon"): "expected ';'",
    ("suite", "34_undeclared"): "undeclared identifier",
    ("suite", "35_invalid_break"): "'break' statement not in",
    ("initializers", "11_nonconstant_global"): "initializer element is not a compile-time constant",
    ("switch_removal", "02_unsupported_case"): "'case' statement not in switch",
    ("switch_removal", "03_unsupported_default"): "'default' statement not in switch",
    ("switch_removal", "06_continue_outside_loop"): "'continue' statement not in",
}
HOST_EXIT = {("switch_removal", "01_unsupported_switch"): 20}
ABI_NOTES = {
    ("suite", "21_cast_sizeof"): "호스트의 sizeof(int)는 size_t이며 %d와 타입이 다르므로 호스트 출력은 참고용이다. VM 기대값은 3,4이다.",
    ("initializers", "07_global_constants"): "호스트의 sizeof(3.75)는 double 크기 8이고 VM의 실수 워드는 4바이트다.",
}
STX = re.compile(r"^\s*STX(?=\s|$)", re.MULTILINE)
STX_01 = re.compile(r"^\s*STX\s+0\s*,\s*1\s*$", re.MULTILINE)


@dataclass
class Process:
    command: str
    status: int | str
    stdout: str
    stderr: str


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def write_json(path, value):
    path.write_text(json.dumps(value, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def text(value):
    return (value or b"").decode("utf-8", errors="backslashreplace")


def cases():
    for group, count in GROUPS.items():
        directory = CH9 / group
        specs = read_json(directory / "expected.json")
        excluded = [s["case"] for s in specs if s.get("historical")]
        assert excluded == (["23_switch"] if group == "suite" else []), excluded
        active = [s for s in specs if not s.get("historical")]
        assert len(active) == count, (group, len(active), count)
        for spec in active:
            yield group, spec | {"source": directory / "cases" / (spec["case"] + ".c"),
                                 "input": directory / spec["stdin"] if "stdin" in spec else None}
    with (ROOT / "tests/final/results.tsv").open(encoding="utf-8") as original:
        vm_rows = [r for r in csv.DictReader(original, delimiter="\t") if r["suite"] == "VM"]
    wanted = ["default_output", "explicit_output", "interpreter_smoke"] + [
        f"{op}-{operand}" for op in ("ldi", "ldx", "sto", "stx")
        for operand in ("a0", "a1", "a2", "a-neg1")]
    assert [r["case"] for r in vm_rows] == wanted
    for row in vm_rows:
        name = row["case"]
        source = ROOT / row["source"]
        expected_block = row["expected"].replace("\\n", "\n")
        status = int(row["expected_vm_exit"])
        assert expected_block.startswith(START) and expected_block.endswith(END) == (status == 0)
        yield "smoke_vm", {"case": name, "feature": name, "source": source, "input": None,
                           "stdout": expected_block.removeprefix(START).removesuffix(END),
                           "vm_status": status, "vm_block": expected_block,
                           "default": name == "default_output"}


def excerpt(process):
    return [part for part in (process.stdout.rstrip("\n"), process.stderr.rstrip("\n")) if part]


def command(cwd, args, *, stdin=None, timeout=5):
    shown = shlex.join([str(x) for x in args])
    if stdin:
        shown += " < " + shlex.quote(str(stdin))
    try:
        process = subprocess.run(args, cwd=cwd, input=stdin.read_bytes() if stdin else b"",
                                 capture_output=True, timeout=timeout,
                                 env={**os.environ, "LC_ALL": "C"})
    except subprocess.TimeoutExpired as error:
        return Process(shown, "timeout", text(error.stdout), text(error.stderr))
    except OSError as error:
        return Process(shown, "exec-error", "", str(error))
    return Process(shown, process.returncode, text(process.stdout), text(process.stderr))


def log(path, process, mode="w"):
    with path.open(mode, encoding="utf-8") as stream:
        stream.write(f"$ {process.command}\n[종료 코드] {process.status}\n")
        for label, value in (("stdout", process.stdout), ("stderr", process.stderr)):
            stream.write(f"[{label}]\n{value}")
            if not value.endswith("\n"):
                stream.write("\n")


def build(tree, folder, capture, title):
    folder.mkdir(parents=True, exist_ok=True)
    report = []
    for cwd, args in (
        (tree, ["make", "clean"]), (tree, ["make"]),
        (tree / "interpreter", ["yacc", "-d", "interp.y"]),
        (tree / "interpreter", ["lex", "interp.l"]),
        (tree / "interpreter", ["cc", "y.tab.c", "lex.yy.c", "interp.c", "lib.c"]),
    ):
        result = command(cwd, args, timeout=180)
        with (folder / "build.log").open("a", encoding="utf-8") as stream:
            stream.write(f"\n[cwd] {cwd}\n")
        log(folder / "build.log", result, "a")
        prefix = "$ " if cwd == tree else "interpreter $ "
        report += [prefix + shlex.join(args), f"exit: {result.status}"]
        output = "\n".join(excerpt(result))
        notices = [line for line in output.splitlines() if "warning:" in line]
        errors = [line for line in output.splitlines() if re.search(r"error:|\*\*\*", line)]
        if notices:
            report.append(f"{len(notices)} warnings (full output in build.log)")
        report += errors if result.status != 0 else notices[:1]
        if result.status != 0:
            if not errors:
                report += excerpt(result)
            return False, capture.save(folder, title, report)
    return True, capture.save(folder, title, report)


def compiler(tree, spec, folder, source, transcript):
    asm = folder / "program.asm"
    if spec.get("default"):
        default = tree / "a.asm"
        assert not default.exists(), "격리된 기본 ASM 경로가 비어 있지 않습니다."
        args = ["./parser", str(source)]
        shown = "./parser \"$s\""
    else:
        args = ["./parser", "-o", str(asm), str(source)]
        shown = "./parser -o \"$d/program.asm\" \"$s\""
    process = command(tree, args)
    log(folder / "compile.log", process)
    transcript += ["$ " + shown, *excerpt(process), f"parser exit: {process.status}"]
    if spec.get("default") and default.is_file():
        shutil.move(default, asm)
    elif not spec.get("default") and (tree / "a.asm").is_file():
        shutil.move(tree / "a.asm", folder / "unexpected-default.asm")
    if asm.is_file():
        name = "a.asm" if spec.get("default") else '"$d/program.asm"'
        transcript += ["$ cat " + name, asm.read_text(encoding="utf-8")]
    else:
        transcript.append("ASM: none")
    return process, asm


def vm(tree, asm, folder, stdin, transcript, shown):
    result = command(tree, ["./interpreter/a.out", str(asm)], stdin=stdin)
    log(folder / "vm.log", result)
    before, body, after, marked = execution_sections(result.stdout)
    block = START + body + after if before.endswith(START) else ""
    transcript += ["$ ./interpreter/a.out " + shown + (' < "$in"' if stdin else ""),
                   block.rstrip("\n") if block else result.stdout.rstrip("\n")]
    if result.stderr:
        transcript.append(result.stderr.rstrip("\n"))
    transcript.append(f"VM exit: {result.status}")
    return result, block, body, marked and after == END


def reference(tree, source, folder, scratch, stdin, transcript):
    binary = scratch / "reference"
    result = command(tree, ["clang", "-std=c11", "-fno-color-diagnostics",
                             "-include", "stdio.h", "-include", "stdlib.h",
                             str(source), "-o", str(binary)], timeout=20)
    log(folder / "reference.log", result)
    transcript += ['$ clang -std=c11 -fno-color-diagnostics \\',
                   '  -include stdio.h -include stdlib.h "$s" -o "$ref"',
                   *excerpt(result), f"Clang build exit: {result.status}"]
    if result.status != 0:
        return result, None
    execution = command(tree, [str(binary)], stdin=stdin)
    log(folder / "reference.log", execution, "a")
    transcript += ['$ "$ref"' + (' < "$in"' if stdin else ""), *excerpt(execution),
                   f"reference exit: {execution.status}"]
    return result, execution


def output_comparison(tree, folder, scratch, host, actual, spec, transcript):
    expected = spec["stdout"]
    passed = output_matches(actual, expected, spec.get("float", False))
    note = ABI_NOTES.get((spec["group"], spec["case"]))
    if host is None or host.status != 0:
        return False, "기준 프로그램이 정상 종료하지 않았다.", "호스트 실행 실패"
    if note:
        return passed, note, "VM ABI 독립 기대값; 호스트 참고"
    host_expected = output_matches(host.stdout, expected, spec.get("float", False))
    if spec.get("float", False):
        agreement = output_matches(actual, host.stdout, True)
        transcript.append("Numeric comparison: abs_tol=1e-5")
        note = "원문 일치, 수치 비교 절대 오차 1e-5 적용." if actual == host.stdout else "원문 표기는 다르며 수치만 절대 오차 1e-5로 비교했다."
        return passed and host_expected and agreement, note, "수치 비교"
    comparison = []
    for name, value in (("reference.out", host.stdout), ("vm.out", actual), ("expected.out", expected)):
        (scratch / name).write_bytes(value.encode("utf-8"))
    for left, right in (("reference.out", "vm.out"), ("expected.out", "vm.out")):
        check = command(scratch, ["cmp", "-s", left, right])
        log(folder / "compare.log", check, "a")
        transcript.append(f"$ cmp -s {left} {right}  [exit {check.status}]")
        comparison.append(check.status == 0)
    return passed and host_expected and all(comparison), "출력 바이트 비교", "cmp 및 기존 기대값"


def execute_case(tree, folder, scratch, group, spec, capture):
    folder.mkdir(parents=True)
    spec = spec | {"group": group}
    name = spec["case"]
    source = tree / spec["source"].relative_to(ROOT)
    stdin = tree / spec["input"].relative_to(ROOT) if spec["input"] else None
    is_c = source.suffix == ".c"
    expected = spec.get("diagnostic", spec.get("vm_block", spec.get("stdout")))
    mode = "negative C" if "diagnostic" in spec else "C + VM" if is_c else "manual VM ASM"
    shutil.copyfile(source, folder / ("input.c" if is_c else "input.asm"))
    transcript = [f"$ s={source.relative_to(tree)}", '$ cat "$s"', source.read_text(encoding="utf-8")]
    if stdin:
        shutil.copyfile(stdin, folder / "stdin.txt")
        transcript += [f"$ in={stdin.relative_to(tree)}", '$ cat "$in"', stdin.read_text(encoding="utf-8")]
    row = {"group": group, "case_id": name, "feature": spec["feature"], "kind": mode,
           "scope": "추가 16건" if group == "suite" and int(name[:2]) >= 36 else "기존 83건",
           "input": str(source.relative_to(tree)), "expected": expected,
           "reference_output": "N/A", "reference_compile_exit": "N/A", "reference_exit": "N/A",
           "compiler_exit": "N/A", "vm_output": "N/A", "vm_exit": "N/A",
           "vm_block": "", "asm": "N/A", "status": "FAIL", "execution": "재실행"}
    if not is_c:
        transcript.append("Clang: N/A (manual ASM)")
        result, block, body, _ = vm(tree, source, folder, stdin, transcript, '"$s"')
        row.update(vm_output=body, vm_block=block, vm_exit=result.status,
                   basis="기존 VM 기대 실행 구간·종료 코드",
                   note="수동 ASM 입력. C 기준 실행 및 생성 ASM은 N/A.")
        ok = result.status == spec["vm_status"] and block == expected and not result.stderr
        summary = (f"VM 출력 또는 기대 진단 {body.strip()!r}, 종료 코드 {result.status}."
                   + (" 오류를 의도한 VM 테스트." if spec["vm_status"] else ""))
    else:
        host_compile, host = reference(tree, source, folder, scratch, stdin, transcript)
        compile_result, asm = compiler(tree, spec, folder, source, transcript)
        host_result = host.stdout if host is not None else host_compile.stderr
        row.update(reference_output=host_result, reference_compile_exit=host_compile.status,
                   reference_exit=host.status if host is not None else "미실행",
                   compiler_exit=compile_result.status,
                   asm="program.asm" if asm.is_file() else "미생성")
        if "diagnostic" in spec:
            observed = diagnostics(compile_result)
            host_diagnostic = HOST_ERRORS.get((group, name))
            if host_diagnostic:
                host_ok = isinstance(host_compile.status, int) and host_compile.status > 0
                host_ok = host_ok and host_diagnostic in host_compile.stderr
                note = "Clang과 제작 컴파일러에서 같은 유형의 기대 오류를 확인했다."
            else:
                expected_host_exit = HOST_EXIT.get((group, name), 0)
                host_ok = host is not None and host.status == expected_host_exit
                note = (f"표준 C 기준 실행의 기대 종료 코드는 {expected_host_exit}이다. "
                        "제작 컴파일러의 미지원 진단은 별도 검증했다.")
            ok = (host_ok and isinstance(compile_result.status, int) and compile_result.status > 0
                  and expected in observed)
            row.update(vm_output="미실행", vm_exit="미실행", diagnostic=observed,
                       basis="기존 기대 진단 및 종료 상태", note=note)
            transcript += ["VM: not run (expected compile error)", f"Expected diagnostic: {expected}"]
            summary = f"컴파일러 종료 코드 {compile_result.status}. {note}"
        elif compile_result.status == 0 and asm.is_file() and asm.stat().st_size:
            shown = "a.asm" if spec.get("default") else '"$d/program.asm"'
            # Keep the default-output invocation identical to the existing regression.
            if spec.get("default"):
                shutil.copyfile(asm, tree / "a.asm")
                try:
                    result, block, body, marked = vm(tree, tree / "a.asm", folder, stdin, transcript, shown)
                finally:
                    (tree / "a.asm").unlink()
            else:
                result, block, body, marked = vm(tree, asm, folder, stdin, transcript, shown)
            agree, note, basis = output_comparison(tree, folder, scratch, host, body, spec, transcript)
            ok = (agree and marked and result.status == 0 and not result.stderr
                  and not (folder / "unexpected-default.asm").exists())
            row.update(vm_output=body, vm_block=block, vm_exit=result.status, basis=basis, note=note)
            summary = (f"Clang 출력 {host_result.strip()!r}, VM 출력 {body.strip()!r}."
                       f" 종료 코드 Clang {row['reference_exit']}, VM {result.status}. {note}")
        else:
            ok = False
            row.update(basis="기존 기대 출력", note="컴파일 실패 또는 ASM 미생성.",
                       vm_output="미실행", vm_exit="미실행", diagnostic=diagnostics(compile_result))
            transcript.append("VM: not run (no successful compilation)")
            summary = f"컴파일러 종료 코드 {compile_result.status}. {row['note']}"
    row["status"] = "PASS" if ok else "FAIL"
    row["description"] = summary
    transcript += [f"Expected: {expected!r}", f"Result: {row['status']}"]
    row["captures"] = capture.save(folder, f"{group}/{name}", transcript)
    write_json(folder / "result.txt", row)
    return row


def compare_operands(output, indexed, capture):
    path = output / "smoke_vm" / "equivalence"
    path.mkdir()
    messages = []
    for op in ("ldi", "ldx", "sto", "stx"):
        a0, a1 = (path.parent / f"{op}-{suffix}" / "input.asm" for suffix in ("a0", "a1"))
        left, right = (p.read_text(encoding="utf-8") for p in (a0, a1))
        initial, updated = (indexed[("smoke_vm", f"{op}-{suffix}")] for suffix in ("a0", "a1"))
        vm_equal = initial["vm_block"] == updated["vm_block"] and initial["vm_exit"] == updated["vm_exit"] == 0
        source_equal = left.count(f"{op.upper()} 0, 0\n") == 1 and left.replace(
            f"{op.upper()} 0, 0\n", f"{op.upper()} 0, 1\n", 1) == right
        passed = vm_equal and source_equal
        messages += [f"{op.upper()} a0/a1: {'PASS' if passed else 'FAIL'}",
                     *[line.rstrip("\n") for line in difflib.unified_diff(
                         left.splitlines(True), right.splitlines(True), a0.name, a1.name)],
                     initial["vm_block"].rstrip(), ""]
    (path / "comparison.log").write_text("\n".join(messages), encoding="utf-8")
    write_json(path / "captures.json", capture.save(path, "VM a0-a1 equivalence", messages))


def scan_asm(output):
    generated = sorted(p for group in (*GROUPS, "smoke_vm")
                       for p in (output / group).glob("*/*.asm") if p.name != "input.asm")
    stx, stx01 = 0, 0
    files = []
    for path in generated:
        data = path.read_text(encoding="utf-8")
        a, b = len(STX.findall(data)), len(STX_01.findall(data))
        stx, stx01 = stx + a, stx01 + b
        files.append(f"{path.relative_to(output)}\t{a}\t{b}")
    (output / "scan.log").write_text(
        f"생성 ASM {len(generated)}개, STX {stx}건, STX 0,1 {stx01}건\n"
        "수동 input.asm 및 historical 제외. 컴파일 실패 시 생긴 부분 ASM은 포함.\n"
        "asm\tSTX\tSTX 0,1\n" + "\n".join(files) + "\n", encoding="utf-8")
    return len(generated), stx, stx01


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tree", type=Path, required=True, help="클린 빌드할 격리 작업 트리의 w15 경로")
    parser.add_argument("--output", type=Path, required=True, help="새 결과 디렉터리")
    parser.add_argument("--window", type=int, help="실제 macOS Terminal 캡처 창 ID")
    parser.add_argument("--case", action="append", default=[], help="같은 클린 빌드에서 group/case 재실행")
    args = parser.parse_args()
    tree, output = args.tree.resolve(), args.output.resolve()
    listed = list(cases())
    assert len(listed) == TOTAL and len({(g, s["case"]) for g, s in listed}) == TOTAL
    capture = TerminalCapture(args.window)
    if args.case:
        requested = set(args.case)
        listed = [(g, s) for g, s in listed if f"{g}/{s['case']}" in requested]
        if len(listed) != len(requested) or not (tree / "parser").is_file():
            parser.error("알 수 없는 케이스이거나 클린 빌드가 없습니다.")
    else:
        ok, build_captures = build(tree, output / "build", capture, "Final compiler and VM build")
        write_json(output / "build/captures.json", build_captures)
        if not ok:
            raise RuntimeError("클린 빌드 실패. build.log 참조.")
    indexed = {}
    with tempfile.TemporaryDirectory(prefix="w15-reference-") as scratch:
        for group, spec in listed:
            temporary = Path(scratch) / group / spec["case"]
            temporary.mkdir(parents=True)
            folder = output / group / spec["case"]
            row = execute_case(tree, folder, temporary, group, spec, capture)
            indexed[(group, spec["case"])] = row
    if not args.case:
        compare_operands(output, indexed, capture)
    scan = scan_asm(output)
    print("\n" + repr(Counter((group, r["status"]) for (group, name), r in indexed.items())) + f"\nASM: {scan}")
    return int(any(r["status"] != "PASS" for r in indexed.values()) or scan[1] != 0)


if __name__ == "__main__":
    raise SystemExit(main())
