#!/usr/bin/env python3
"""제출 범위의 컴파일러·VM 테스트를 새 결과 경로에서 실행한다."""

from __future__ import annotations

import argparse
from collections import Counter
from contextlib import contextmanager
import csv
from dataclasses import asdict, dataclass
import json
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
CH9 = ROOT / "tests/ch9"
sys.dont_write_bytecode = True
sys.path.insert(0, str(CH9 / "suite"))
from run import END, START, execution_sections, project_path, run_command, write_log


@dataclass
class Result:
    suite: str
    case: str
    source: str
    expected: str
    actual: str
    result: str
    compiler_exit: int | str = "—"
    vm_exit: int | str = "—"
    expected_compiler_exit: int | str = "—"
    expected_vm_exit: int | str = "—"
    stdin: str = "—"
    asm: str = "—"
    compiler_log: str = "—"
    vm_log: str = "—"
    detail: str = "—"


def recorded_command(args, log, *, cwd=ROOT, env=None):
    print(f"\n$ {shlex.join(args)}\n[실행 디렉터리 {cwd}]", file=log, flush=True)
    try:
        result = subprocess.run(
            args, cwd=cwd, env=env, stdin=subprocess.DEVNULL,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            text=True, errors="backslashreplace", timeout=180,
        )
    except subprocess.TimeoutExpired as exc:
        print(f"[타임아웃 180초]\n{exc.stdout!r}", file=log, flush=True)
        return 124
    print(result.stdout, end="" if result.stdout.endswith("\n") else "\n", file=log)
    print(f"[종료 코드 {result.returncode}]", file=log, flush=True)
    return result.returncode


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def semantic_tests(output, log):
    reports = output / "semantic"
    print(f"\nCH7_RESULTS_DIR={reports}", file=log)
    with fresh_default_asm() as default_asm:
        status = recorded_command(["make", "test"], log, env={**os.environ, "CH7_RESULTS_DIR": str(reports)})
        if default_asm.is_file():
            shutil.move(default_asm, reports / "unexpected.asm")
            raise RuntimeError("시멘틱 테스트에서 ASM이 생성됐습니다")
    if (reports / "build.log").exists():
        print("\n[컴파일러 클린 빌드 전문]", file=log)
        print((reports / "build.log").read_text(encoding="utf-8"), file=log)
    report = read_json(reports / "summary.json")
    if report["build"] != "PASS":
        raise RuntimeError("컴파일러 클린 빌드 실패")
    results = []
    for suite, key in (("CH7", "primary"), ("CH6", "regression")):
        for case in report[key]["cases"]:
            results.append(Result(
                suite, case["id"], case["file"],
                case.get("expected", f"시멘틱 분석 종료 코드 {case.get('expected_exit')}"),
                case.get("actual", f"시멘틱 분석 종료 코드 {case['analyzer_exit']}"),
                "PASS" if case["passed"] else "FAIL",
                compiler_exit=case["analyzer_exit"],
                expected_compiler_exit=case.get("expected_exit", int(case.get("kind") == "error")),
                compiler_log=project_path(reports / "test.log"),
                detail=" / ".join(case["reasons"]) or "—",
            ))
    for case in report["excluded"]:
        results.append(Result("CH7", case["id"], f"tests/ch7/cases/{case['file']}",
                              case["expected"], "미실행", "EXCLUDED", detail=case["reason"]))
    if (status == 0) != all(row.result != "FAIL" for row in results):
        raise RuntimeError(f"make test 종료 코드와 결과표 불일치 (종료 코드 {status})")
    return results


@contextmanager
def clean_interpreter(log):
    interpreter = ROOT / "interpreter"
    binary = interpreter / "a.out"
    with tempfile.TemporaryDirectory(prefix="w15-final-vm-") as scratch_name:
        scratch = Path(scratch_name)
        for filename in ("interp.y", "interp.l", "interp.c", "lib.c", "type.h"):
            shutil.copy2(interpreter / filename, scratch / filename)

        print("\n[인터프리터 클린 빌드]", file=log)
        for args in (["yacc", "-d", "interp.y"], ["lex", "interp.l"],
                     ["cc", "y.tab.c", "lex.yy.c", "interp.c", "lib.c"]):
            if recorded_command(args, log, cwd=scratch) != 0:
                raise RuntimeError("인터프리터 클린 빌드 실패")

        original = scratch / "previous-a.out"
        if os.path.lexists(binary):
            shutil.move(binary, original)
        try:
            shutil.copy2(scratch / "a.out", binary)
            print("클린 빌드한 VM을 interpreter/a.out 경로에서 사용합니다.", file=log)
            yield
        finally:
            binary.unlink(missing_ok=True)
            if os.path.lexists(original):
                shutil.move(original, binary)


def chapter9_tests(output, log):
    results = []
    runner = CH9 / "suite/run.py"
    for group, folder in [
        ("CH9", "suite"), ("초기화", "initializers"), ("STX 제거", "stx_removal"),
        ("재귀 타입", "type_recursion"), ("switch 미지원", "switch_removal"),
    ]:
        source_dir = CH9 / folder
        reports = output / "ch9" / folder
        if folder == "suite":
            command = [sys.executable, "-B", project_path(runner)]
        else:
            command = [sys.executable, "-B", "-c",
                       'import sys; from pathlib import Path; import run; '
                       'run.SUITE = Path(sys.argv.pop(1)).resolve(); raise SystemExit(run.main())',
                       project_path(source_dir)]
        status = recorded_command(command + ["--output", str(reports)], log,
                                  env={**os.environ, "PYTHONPATH": str(runner.parent)})
        specs = {item["case"]: item for item in read_json(source_dir / "expected.json")}
        visited = set()
        with (reports / "results.tsv").open(encoding="utf-8") as stream:
            rows = list(csv.DictReader(stream, delimiter="\t"))
            for row in rows:
                name = row["case"]
                spec = specs[name]
                visited.add(name)
                case_output = reports / name
                asm = case_output / "program.asm"
                vm_log = case_output / "vm.log"
                results.append(Result(
                    group, name, project_path(source_dir / f"cases/{name}.c"),
                    row["expected"], row["actual"], row["result"], row["compiler_exit"],
                    row["interpreter_exit"],
                    expected_compiler_exit="비0" if "diagnostic" in spec else 0,
                    expected_vm_exit="미실행" if "diagnostic" in spec else 0,
                    stdin=project_path(source_dir / spec["stdin"]) if "stdin" in spec else "—",
                    asm=project_path(asm) if asm.is_file() else "—",
                    compiler_log=project_path(case_output / "compile.log"),
                    vm_log=project_path(vm_log) if vm_log.is_file() else "—",
                    detail=row["failure_stage"],
                ))
        if (status == 0) != all(row["result"] == "PASS" for row in rows):
            raise RuntimeError(f"{group} 종료 코드와 결과표 불일치 (종료 코드 {status})")
        for name, spec in specs.items():
            if spec.get("historical"):
                if name in visited:
                    raise RuntimeError(f"{group}의 과거 케이스가 실행됐습니다 {name}")
                results.append(Result(group, name, project_path(source_dir / f"cases/{name}.c"),
                                      spec["stdout"], "미실행", "EXCLUDED",
                                      detail="switch 정상 실행을 기대하는 과거 케이스"))
            elif name not in visited:
                raise RuntimeError(f"{group} 실행 기록 누락 {name}")

    historical = CH9 / "switches"
    for spec in read_json(historical / "expected.json"):
        name = spec["case"]
        results.append(Result(
            "과거 switch", name, project_path(historical / f"cases/{name}.c"),
            spec.get("stdout", spec.get("diagnostic")), "미실행", "EXCLUDED",
            detail="switch 코드 생성에 의존한 정상 동작 또는 중복·표 한도 진단",
        ))
    return results


@contextmanager
def fresh_default_asm():
    path = ROOT / "a.asm"
    with tempfile.TemporaryDirectory(prefix="w15-final-asm-") as scratch:
        preserved = Path(scratch) / "a.asm"
        if os.path.lexists(path):
            shutil.move(path, preserved)
        try:
            yield path
        finally:
            path.unlink(missing_ok=True)
            if os.path.lexists(preserved):
                shutil.move(preserved, path)


def vm_test(output, name, asm, expected, vm_exit, source, compiler=None, note=None):
    prefix = output / name
    prefix.mkdir(parents=True, exist_ok=True)
    wants_output = vm_exit == 0
    bounds_expected = START + expected + (END if wants_output else "")
    row = Result("VM", name, project_path(source), bounds_expected, "미실행", "FAIL",
                 expected_compiler_exit=0 if compiler else "—", expected_vm_exit=vm_exit,
                 compiler_log=project_path(prefix / "compile.log") if compiler else "—")
    if compiler:
        row.compiler_exit = compiler.status
        if asm.is_file():
            row.asm = project_path(asm)
        if compiler.status != 0 or not asm.is_file() or not asm.stat().st_size:
            row.detail = "컴파일 또는 ASM 생성 실패"
            return row
    row.asm = project_path(asm)
    vm = run_command(["./interpreter/a.out", project_path(asm)])
    before, actual, after, _ = execution_sections(vm.stdout)
    write_log(prefix / "vm.log", vm, [
        ("기대 실행 구간", bounds_expected), ("기대 종료 상태", str(vm_exit)),
        ("실행 전 출력과 시작 표시", before), ("실행 구간", actual), ("종료 표시와 후속 출력", after),
    ])
    row.actual = (START if before.endswith(START) else "") + actual + after
    row.vm_exit = vm.status
    row.vm_log = project_path(prefix / "vm.log")
    passed = row.actual == bounds_expected and vm.stderr == "" and vm.status == vm_exit
    row.result = "PASS" if passed else "FAIL"
    row.detail = (note or "—") if passed else "실행 구간, 표준 오류 또는 종료 코드 불일치"
    return row


def vm_tests(output):
    reports = output / "vm"
    smoke = CH9 / "smoke.c"
    results = []
    expected = "result=42\n"
    for name in ("default_output", "explicit_output"):
        prefix = reports / name
        prefix.mkdir(parents=True)
        asm = prefix / "program.asm"
        unexpected = prefix / "unexpected-default.asm"
        with fresh_default_asm() as default_asm:
            args = ["./parser", project_path(smoke)]
            if name == "explicit_output":
                args[1:1] = ["-o", project_path(asm)]
            compiler = run_command(args)
            write_log(prefix / "compile.log", compiler, [("표준 출력", compiler.stdout)])
            if default_asm.is_file():
                generated = asm if name == "default_output" else unexpected
                shutil.move(default_asm, generated)
        row = vm_test(reports, name, asm, expected, 0, smoke, compiler)
        if unexpected.exists():
            row.result, row.detail = "FAIL", "지정 출력 외에 기본 a.asm이 생성됐습니다"
        results.append(row)

    asm = ROOT / "interpreter/smoke.asm"
    results.append(vm_test(reports, "interpreter_smoke", asm, expected, 0, asm))
    for op, text, pc in [
        ("ldi", "result=42", 4), ("ldx", "addr=48 result=42", 4),
        ("sto", "stored=42 next=99", 5), ("stx", "value=42 stored=42 next=99", 5),
    ]:
        for suffix in ("a0", "a1", "a2", "a-neg1"):
            name = f"{op}-{suffix}"
            asm = CH9 / "operands" / f"{name}.asm"
            valid = suffix in ("a0", "a1")
            expected_body = text if valid else f"runtime error at pc {pc} : illegal operand"
            results.append(vm_test(reports, name, asm, expected_body + "\n", 0 if valid else 1, asm,
                                   note="기존 VM 수동 작성 입력"))
    return results


def semantic_cli_test(output):
    reports = output / "cli"
    reports.mkdir()
    source = CH9 / "type_recursion/cases/01_self_pointer.c"
    with fresh_default_asm() as default_asm:
        process = run_command(["./parser", "--semantic-only", project_path(source)])
        asm = reports / "unexpected.asm"
        if default_asm.is_file():
            shutil.move(default_asm, asm)
    log = reports / "compile.log"
    write_log(log, process, [("표준 출력", process.stdout)])
    markers = ("=======  semantic tree  ==========", "STRUCT", "POINTER", "(DONE:")
    passed = process.status == 0 and all(marker in process.stdout for marker in markers)
    passed = passed and not asm.exists() and "start code generation" not in process.stdout
    return Result("CLI", "semantic_only_recursive_ast", project_path(source),
                  "재귀 타입 시멘틱 AST, ASM 없음, 종료 코드 0",
                  ", ".join(marker for marker in markers if marker in process.stdout),
                  "PASS" if passed else "FAIL", compiler_exit=process.status,
                  expected_compiler_exit=0, asm=project_path(asm) if asm.exists() else "—",
                  compiler_log=project_path(log),
                  detail="—" if passed else "시멘틱 모드 AST·출력 경로·종료 상태 불일치")


def check_signatures(log):
    scrub = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"', re.DOTALL)
    scopes = [
        ("semantic.c", ("sem_statement", "sem_statement_list"), 5, r"\b(?:BOOLEAN\s+sw|sw)\b"),
        ("code_gen.c", ("gen_statement", "gen_statement_list"), 3,
         r"\b(?:A_SWITCH|SWITCH_TABLE_SIZE|switch_addr|has_switch|gen_switch_label|SWITCH|SWVALUE|SWDEFAULT|SWLABEL|SWEND|sw|sn)\b"),
    ]
    passed = True
    for filename, functions, arity, forbidden in scopes:
        source = scrub.sub(" ", (ROOT / filename).read_text(encoding="utf-8"))
        stale = re.findall(forbidden, source)
        print(f"{filename}의 switch 전용 인자·상태 토큰 — {stale or '없음'}", file=log)
        passed = passed and not stale
        for function in functions:
            matches = list(re.finditer(rf"\b{function}\s*\(", source))
            counts = []
            for match in matches:
                depth, commas = 1, 0
                for char in source[match.end():]:
                    if char == "(":
                        depth += 1
                    elif char == ")":
                        depth -= 1
                        if depth == 0:
                            break
                    elif char == "," and depth == 1:
                        commas += 1
                counts.append(commas + 1 if depth == 0 else -1)
            ok = bool(counts) and all(count == arity for count in counts)
            print(f"{function} 선언·정의·호출 {len(counts)}개, 인자 수 {counts} — {'PASS' if ok else 'FAIL'}", file=log)
            passed = passed and ok
    return passed


def text_cell(value):
    return str(value).replace("\t", r"\t").replace("\n", r"\n").replace("\r", r"\r") or "(출력 없음)"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, help="새 결과를 기록할 디렉터리")
    args = parser.parse_args()
    output = args.output.resolve() if args.output else Path(tempfile.mkdtemp(prefix="w15-final-"))
    output.mkdir(parents=True, exist_ok=True)
    outputs = ("build.log", "scan.log", "results.tsv", "SUMMARY.md", "semantic", "ch9", "vm", "cli")
    if any(os.path.lexists(output / name) for name in outputs):
        parser.error(f"기존 결과를 보존합니다. 새 경로를 지정하세요. {output}")

    results = []
    build_status = "PASS"
    with (output / "build.log").open("x", encoding="utf-8") as log:
        print("w15 최종 제출 검증. 개별 테스트 타임아웃 5초.", file=log)
        try:
            results.extend(semantic_tests(output, log))
            results.append(semantic_cli_test(output))
            with clean_interpreter(log):
                results.extend(chapter9_tests(output, log))
                results.extend(vm_tests(output))
        except (OSError, RuntimeError) as exc:
            build_status = str(exc)
            print(f"[검증 중단] {exc}", file=log)

    with (output / "scan.log").open("x", encoding="utf-8") as scan:
        asm_status = recorded_command(
            [sys.executable, project_path(CH9 / "stx_removal/check_asm.py"), str(output)], scan
        )
        signatures = check_signatures(scan)
        print(f"문장 함수 시그니처 정적 검사 — {'PASS' if signatures else 'FAIL'}", file=scan)
    with (output / "results.tsv").open("x", encoding="utf-8", newline="") as stream:
        headers = list(Result.__dataclass_fields__)
        writer = csv.DictWriter(stream, headers, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        for row in results:
            writer.writerow({key: text_cell(value) for key, value in asdict(row).items()})

    counts = Counter(row.result for row in results)
    compiler_build, _, vm_build = (output / "build.log").read_text(encoding="utf-8").partition(
        "[인터프리터 클린 빌드]"
    )
    compiler_warnings = sum("warning:" in line for line in compiler_build.splitlines())
    vm_warnings = sum("warning:" in line for line in vm_build.splitlines())
    ok = build_status == "PASS" and asm_status == 0 and signatures and counts["FAIL"] == 0
    with (output / "SUMMARY.md").open("x", encoding="utf-8") as summary:
        print("# w15 최종 통합 검증", file=summary)
        print(f"\n**{'PASS' if ok else 'FAIL'}** — 통과 {counts['PASS']}개, 실패 {counts['FAIL']}개, 제외 {counts['EXCLUDED']}개.", file=summary)
        print(f"\n빌드·실행 진행 상태 {build_status}. 경고 진단은 컴파일러 {compiler_warnings}건, VM {vm_warnings}건. "
              f"STX 검사 종료 코드 {asm_status}. 문장 함수 정적 검사 {'PASS' if signatures else 'FAIL'}.",
              file=summary)
        print("\n| 실행군 | 통과 | 실패 | 제외 |\n| --- | ---: | ---: | ---: |", file=summary)
        for suite in dict.fromkeys(row.suite for row in results):
            group = Counter(row.result for row in results if row.suite == suite)
            print(f"| {suite} | {group['PASS']} | {group['FAIL']} | {group['EXCLUDED']} |", file=summary)
        if counts["FAIL"]:
            print("\n실패 케이스\n", file=summary)
            for row in results:
                if row.result == "FAIL":
                    print(f"- {row.suite} {row.case} — {row.detail}", file=summary)
        print("\n케이스별 소스, 기대값, 종료 코드, ASM 및 원본 로그 경로는 [결과표](results.tsv)에 있습니다. "
              "[빌드 로그](build.log)와 [정적 검사](scan.log)를 함께 보존합니다.", file=summary)
        print("\n## 범위와 로그 해석\n\n"
              "과거 switch ASM과 기대값은 각 테스트 디렉터리에 보존합니다. 종합 23번, CH7 TC31, 과거 switch 회귀는 "
              "switch의 정상 분석·실행이나 후속 중복·표 한도 진단을 요구합니다. CH7 TC34와 현행 switch 미지원 진단은 실행 대상입니다.\n\n"
              "CH6·CH7은 시멘틱 전용 실행입니다. 이 그룹은 ASM을 생성하지 않으며, 호스트 C 컴파일러 출력은 "
              "비교 자료로 semantic/test.log에 남깁니다. VM 수동 테스트의 ASM은 저장소의 입력 파일입니다.\n\n"
              "문자열을 이용한 배열 초기화, 공용체 초기화, 집합체 통째 복사, switch-case는 현재 제출 범위의 미지원 기능입니다. "
              "초기화와 대입의 관련 음성 테스트는 진단과 비정상 종료를 기대로 실행합니다. "
              "이전 기록의 CH6-5-10은 기준 저장소에 입력 파일이 없는 역사적 항목입니다.\n\n"
              "빌드의 경고 원문은 build.log에 있습니다. Bison의 dangling-else 충돌과 C 컴파일러의 기존 진단은 "
              "빌드 종료 코드와 구별해 기록했습니다.", file=summary)
    print(f"PASS {counts['PASS']}, FAIL {counts['FAIL']}, EXCLUDED {counts['EXCLUDED']}\n보고서 {output}")
    return int(not ok)


if __name__ == "__main__":
    raise SystemExit(main())
