#!/usr/bin/env python3
"""9장 독립 C 테스트를 컴파일러와 VM에서 실행하고 원본 결과를 보존한다."""

from __future__ import annotations

import argparse
import csv
from dataclasses import dataclass
import json
import math
import os
from pathlib import Path
import re
import shlex
import subprocess
import tempfile

SUITE = Path(__file__).resolve().parent
PROJECT = SUITE.parents[2]
TIMEOUT_SECONDS = 5
START = "start execution\n"
END = "end execution\n"
DIAGNOSTIC = re.compile(r"\berror\b|illegal operand|undefined identifier", re.IGNORECASE)


@dataclass
class Process:
    command: str
    status: int | str
    stdout: str
    stderr: str


def decode(data: bytes | None) -> str:
    text = (data or b"").decode("utf-8", errors="backslashreplace")
    return re.sub(r"[\x00-\x08\x0b-\x0c\x0e-\x1f\x7f]", lambda match: repr(match[0])[1:-1], text)


def project_path(path: Path) -> str:
    return str(path.relative_to(PROJECT)) if path.is_relative_to(PROJECT) else str(path)


def run_command(args: list[str], stdin: Path | None = None) -> Process:
    command = shlex.join(args)
    if stdin is not None:
        command += " < " + shlex.quote(project_path(stdin))
    try:
        completed = subprocess.run(
            args,
            cwd=PROJECT,
            input=stdin.read_bytes() if stdin else b"",
            capture_output=True,
            timeout=TIMEOUT_SECONDS,
            env={**os.environ, "LC_ALL": "C"},
        )
    except subprocess.TimeoutExpired as exc:
        return Process(command, "timeout", decode(exc.stdout), decode(exc.stderr))
    except OSError as exc:
        return Process(command, "exec-error", "", str(exc))
    return Process(command, completed.returncode, decode(completed.stdout), decode(completed.stderr))


def write_log(path: Path, process: Process, stdout_sections: list[tuple[str, str]]) -> None:
    with path.open("x", encoding="utf-8") as log:
        log.write(f"$ {process.command}\n[종료 상태 {process.status}]\n")
        for label, content in [*stdout_sections, ("표준 오류", process.stderr)]:
            log.write(f"[{label}]\n{content or '(없음)'}")
            if not content.endswith("\n"):
                log.write("\n")


def execution_sections(stdout: str) -> tuple[str, str, str, bool]:
    lines = stdout.splitlines(keepends=True)
    if START not in lines:
        return stdout, "", "", False
    start = lines.index(START)
    end = lines.index(END, start + 1) if END in lines[start + 1 :] else len(lines)
    has_bounds = end < len(lines) and lines.count(START) == lines.count(END) == 1
    return "".join(lines[: start + 1]), "".join(lines[start + 1 : end]), "".join(lines[end:]), has_bounds


def output_matches(actual: str, expected: str, numeric: bool) -> bool:
    if not numeric:
        return actual == expected
    if actual.count("\n") != 1 or not actual.endswith("\n"):
        return False
    try:
        value = float(actual.rstrip("\n"))
    except ValueError:
        return False
    return math.isclose(value, float(expected), rel_tol=0.0, abs_tol=1e-5)


def compiler_failure(process: Process) -> str:
    if process.status == "timeout":
        return "compiler_timeout"
    if process.status == "exec-error":
        return "compiler_launch"
    if process.status < 0:
        return "compiler_signal"
    if "start code generation" in process.stdout:
        return "codegen"
    if "start semantic analysis" in process.stdout:
        return "compiler_semantic"
    return "compiler_syntax"


def diagnostics(process: Process) -> str:
    lines = (process.stdout + "\n" + process.stderr).splitlines()
    return "\n".join(line.strip() for line in lines if DIAGNOSTIC.search(line))


def run_case(spec: dict, output: Path) -> tuple:
    name = spec["case"]
    case_output = output / name
    case_output.mkdir()
    asm = case_output / "program.asm"
    source = SUITE / "cases" / f"{name}.c"
    compiler = run_command(["./parser", "-o", project_path(asm), project_path(source)])
    write_log(case_output / "compile.log", compiler, [("표준 출력", compiler.stdout)])
    compiler_diagnostic = diagnostics(compiler)

    if "diagnostic" in spec:
        expected = f"컴파일 종료 코드 비0, {spec['diagnostic']}"
        if isinstance(compiler.status, int) and compiler.status > 0 and spec["diagnostic"] in compiler_diagnostic:
            return expected, compiler_diagnostic, compiler.status, "미실행", "PASS", ""
        stage = compiler_failure(compiler) if compiler.status != 0 else "compiler_accepted_invalid"
        return expected, compiler_diagnostic, compiler.status, "미실행", "FAIL", stage

    expected = spec["stdout"]
    if compiler.status != 0:
        return expected, compiler_diagnostic, compiler.status, "미실행", "FAIL", compiler_failure(compiler)
    if not asm.is_file() or not asm.stat().st_size:
        return expected, "새 어셈블리 없음", 0, "미실행", "FAIL", "codegen_no_asm"

    stdin = SUITE / spec["stdin"] if "stdin" in spec else None
    vm = run_command(["./interpreter/a.out", project_path(asm)], stdin)
    before, actual, after, has_bounds = execution_sections(vm.stdout)
    write_log(case_output / "vm.log", vm, [
        ("실행 전 출력과 시작 표시", before),
        ("프로그램 출력 또는 실행 중 진단", actual),
        ("종료 표시와 후속 출력", after),
    ])
    if vm.status == "timeout":
        stage = "vm_timeout"
    elif vm.status == "exec-error":
        stage = "vm_launch"
    elif vm.status < 0:
        stage = "vm_signal"
    elif vm.status != 0:
        stage = "vm_runtime" if START in vm.stdout.splitlines(keepends=True) else "vm_assembler"
    elif not has_bounds:
        stage = "vm_markers"
    elif not output_matches(actual, expected, spec.get("float", False)):
        stage = "vm_output"
    else:
        return expected, actual, 0, vm.status, "PASS", ""
    return expected, actual or diagnostics(vm), 0, vm.status, "FAIL", stage


def tsv_cell(value: object) -> object:
    if isinstance(value, str):
        return value.replace("\\", "\\\\").replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t")
    return value


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, help="새 산출물 디렉터리")
    parser.add_argument("--results", type=Path, help="별도 새 TSV 경로")
    parser.add_argument("--case", action="append", help="이름이 일치하는 케이스만 실행. 반복 지정 가능")
    options = parser.parse_args()

    manifest = json.loads((SUITE / "expected.json").read_text(encoding="utf-8"))
    if options.case:
        selected = set(options.case)
        unknown = selected - {spec["case"] for spec in manifest}
        if unknown:
            parser.error("알 수 없는 케이스 " + ", ".join(sorted(unknown)))
        manifest = [spec for spec in manifest if spec["case"] in selected]
    else:
        manifest = [spec for spec in manifest if not spec.get("historical", False)]

    output = options.output.resolve() if options.output else Path(tempfile.mkdtemp(prefix="ch9-suite-"))
    results = options.results.resolve() if options.results else output / "results.tsv"
    if results.exists():
        parser.error(f"기존 결과 파일을 보존합니다. {results}")
    if options.output:
        output.mkdir(parents=True, exist_ok=False)

    counts = {"PASS": 0, "FAIL": 0}
    with results.open("x", encoding="utf-8", newline="") as result_file:
        writer = csv.writer(result_file, delimiter="\t", lineterminator="\n")
        writer.writerow(["case", "feature", "expected", "actual", "compiler_exit", "interpreter_exit", "result", "failure_stage"])
        for spec in manifest:
            expected, actual, compiler_exit, interpreter_exit, verdict, stage = run_case(spec, output)
            row = (spec["case"], spec["feature"], expected, actual, compiler_exit, interpreter_exit, verdict, stage or "—")
            writer.writerow([tsv_cell(value) for value in row])
            result_file.flush()
            counts[verdict] += 1
            print(f"{verdict} {spec['case']}" + (f" [{stage}]" if stage else ""))
    print(f"PASS {counts['PASS']}, FAIL {counts['FAIL']}, 미실행 0")
    print(f"산출물 {output}\n결과표 {results}")
    return int(counts["FAIL"] > 0)


if __name__ == "__main__":
    raise SystemExit(main())
