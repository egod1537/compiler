#!/usr/bin/env python3
"""Replay historical compiler issues without changing a source or branch."""

import argparse
from pathlib import Path
import re
import shutil

from capture import TerminalCapture
from run import CH9, HERE, ROOT, STX, build, command, compiler, excerpt, log, vm, write_json


def preserve(folder, sources):
    originals = folder / "original"
    originals.mkdir(exist_ok=True)
    for name, source in sources.items():
        shutil.copyfile(source, originals / name)


def record(folder, capture, title, transcript, detail, **fields):
    write_json(folder / "history.json", {"description": detail, **fields,
                                       "captures": capture.save(folder, title, transcript)})


def vm_build(tree, folder, capture, title):
    folder.mkdir(parents=True, exist_ok=True)
    commands = [["yacc", "-d", "interp.y"], ["lex", "interp.l"],
                ["cc", "y.tab.c", "lex.yy.c", "interp.c", "lib.c"]]
    transcript = []
    for args in commands:
        result = command(tree / "interpreter", args, timeout=120)
        log(folder / "build.log", result, "a")
        transcript += ["$ " + " ".join(args), f"exit: {result.status}"]
        lines = "\n".join(excerpt(result)).splitlines()
        relevant = [l for l in lines if re.search(r"error:|\*\*\*", l)]
        warnings = sum("warning:" in l for l in lines)
        transcript += relevant
        if warnings:
            transcript.append(f"{warnings} warnings; see build.log")
        if result.status != 0:
            break
    record(folder, capture, title, transcript, f"인터프리터 빌드 종료 코드 {result.status}.",
           status=result.status, errors=len(relevant))
    return result.status == 0


def issue_case(base, output, capture, issue, versions, source, expected, *, stdin=None,
               semantic=False, vm_only=False):
    for revision in versions:
        tree = base / revision / "w15"
        folder = output / issue / revision
        folder.mkdir(parents=True)
        shutil.copyfile(source, folder / ("input.asm" if vm_only else "input.c"))
        if stdin:
            shutil.copyfile(stdin, folder / "stdin.txt")
        transcript = [f"Revision: {revision}; historical verification",
                      f"$ s={source.relative_to(ROOT)}", '$ cat "$s"',
                      source.read_text(encoding="utf-8")]
        if stdin:
            transcript += ['$ cat "$in"', stdin.read_text(encoding="utf-8")]
        transcript.append(f"Expected: {expected!r}")
        if vm_only:
            asm = source
            status = "N/A"
        elif semantic:
            result = command(tree, ["./parser", "--semantic-only", str(source)])
            log(folder / "compile.log", result)
            transcript += ['$ ./parser --semantic-only "$s"', *excerpt(result),
                           f"parser exit: {result.status}"]
            asm, status = folder / "program.asm", result.status
        else:
            result, asm = compiler(tree, {}, folder, source, transcript)
            status = result.status
        if not asm.is_file() or (status != 0 and not vm_only):
            transcript.append("VM: not run")
            description = f"{revision}: 컴파일러 종료 {status}, VM 미실행."
            record(folder, capture, f"{issue}/{revision}", transcript, description,
                   revision=revision, compiler_exit=status, vm_exit="미실행",
                   diagnostic="\n".join(excerpt(result)), expected=expected,
                   stx=len(STX.findall(asm.read_text())) if asm.is_file() else 0)
            continue
        result, block, body, _ = vm(tree, asm, folder, stdin, transcript,
                                    '"$s"' if vm_only else '"$d/program.asm"')
        stx = len(STX.findall(asm.read_text(encoding="utf-8")))
        transcript.append(f"Observed: {body!r}; generated STX: {stx if not vm_only else 'N/A'}")
        description = f"{revision}: 관측값 {body.strip()!r}, VM 종료 {result.status}."
        record(folder, capture, f"{issue}/{revision}", transcript, description,
               revision=revision, compiler_exit=status, vm_exit=result.status, expected=expected,
               observed=body, vm_block=block, stx=stx)


def replay_switch(base, output, capture, issue, old_folder, original, expected):
    folder = output / issue / "archive_replay"
    folder.mkdir(parents=True)
    preserve(folder, {p.name: p for p in original.iterdir() if p.is_file()})
    old_asm = original / "program.asm"
    transcript = ["Original compiler revision was not committed.",
                  "Replay of its archived ASM on the historical VM.",
                  f"$ cat {old_asm.relative_to(CH9)}", old_asm.read_text(encoding="utf-8"),
                  f"Expected: {expected!r}"]
    result, block, body, _ = vm(base / "1c36fb4/w15", old_asm, folder, None, transcript,
                               '"$archived_asm"')
    transcript.append(f"Observed archive result: {body!r}")
    record(folder, capture, f"{issue}/archive", transcript,
           f"수정 전 중간 소스는 Git에 없어 과거 ASM을 재실행했다. 관측값 {body.strip()!r}.",
           source_group=old_folder, expected=expected, observed=body, vm_block=block,
           vm_exit=result.status)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--worktrees", type=Path, required=True)
    parser.add_argument("--output", type=Path, default=HERE / "historical")
    parser.add_argument("--window", type=int)
    args = parser.parse_args()
    base, output = args.worktrees.resolve(), args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    capture = TerminalCapture(args.window)
    source = CH9 / "suite/cases"
    stage = output / "builds"

    # Deliberately repeat the recorded commands in the incorrect and correct cwd.
    path_issue = output / "01_vm_build_path"
    path_issue.mkdir()
    tree = base / "9496329/w15"
    transcript = ["cwd: w15"]
    for command_args in (["yacc", "-d", "interp.y"], ["lex", "interp.l"]):
        result = command(tree, command_args)
        log(path_issue / "wrong-cwd.log", result, "a")
        transcript += ["$ " + " ".join(command_args), *excerpt(result), f"exit: {result.status}"]
    record(path_issue, capture, "Historical VM build path", transcript,
           "상위 디렉터리에서 interp.y와 interp.l을 찾지 못하는 오류를 재현했다. 올바른 위치의 빌드 로그는 builds/9496329.")
    vm_build(base / "4ce0e8d/w15", output / "02_vm_clang_compat/before",
             capture, "Original VM build 4ce0e8d")
    vm_build(base / "fcc80bd/w15", output / "02_vm_clang_compat/after",
             capture, "Revised VM build fcc80bd")
    vm_build(base / "b17c5fa/w15", output / "02_vm_clang_compat/final",
             capture, "Revised VM build b17c5fa")

    ready = {}
    for revision in ("51585d4", "5c88426", "a1dd120", "88e6b94", "9496329", "197d2c5",
                     "8dd88ff", "e16cc2b", "1c36fb4", "9db2bf5", "7074bbc", "76b5c1c"):
        folder = stage / revision
        ready[revision], captures = build(base / revision / "w15", folder, capture,
                                         f"Historical build {revision}")
        write_json(folder / "captures.json", captures)
    for revision in ("51585d4", "5c88426"):
        folder = output / "03_pointer_integer_build" / revision
        folder.mkdir(parents=True)
        shutil.copyfile(stage / revision / "build.log", folder / "build.log")
        lines = (folder / "build.log").read_text(encoding="utf-8").splitlines()
        errors = [l for l in lines if "error:" in l]
        diagnostic = [l for l in errors if "pointer to integer conversion" in l]
        transcript = [f"Revision: {revision}", "$ make clean", "$ make",
                      f"compiler error lines: {len(errors)}", *errors]
        record(folder, capture, f"Pointer conversion/{revision}", transcript,
               f"빌드 오류 {len(errors)}건, pointer-to-integer 진단 {len(diagnostic)}건.",
               compiler_errors=len(errors), pointer_conversion=len(diagnostic), revision=revision)

    smoke = CH9 / "smoke.c"
    if ready["a1dd120"] and ready["9496329"]:
        issue_case(base, output, capture, "04_smoke_sto", ("a1dd120", "9496329"),
                   smoke, "result=42\n; end execution; exit 0")
    if ready["88e6b94"] and ready["9496329"]:
        issue_case(base, output, capture, "05_vm_exit_status", ("88e6b94", "9496329"),
                   smoke, "result=42\n; end execution; exit 0")
    historical_cases = [
        ("06_syntax_error", ("197d2c5", "76b5c1c"), source / "33_missing_semicolon.c", "syntax error", None),
        ("07_semantic_error", ("197d2c5", "76b5c1c"), source / "34_undeclared.c", "undefined identifier missing", None),
        ("08_struct_codegen", ("197d2c5", "8dd88ff"), source / "27_struct_fields.c", "7\n", None),
        ("09_scanf_string", ("197d2c5", "8dd88ff"), source / "31_scanf_string.c", "hello\n", CH9 / "suite/inputs/31_scanf_string.txt"),
        ("10_local_initializer", ("8dd88ff", "e16cc2b"), source / "25_initializer_local.c", "10\n", None),
        ("11_global_initializer", ("8dd88ff", "e16cc2b"), source / "26_initializer_global.c", "8\n", None),
        ("12_postfix_lvalue", ("1c36fb4", "9db2bf5"), CH9 / "stx_removal/cases/05_postfix_lvalue_effects.c", "10,20,2,11,19,30,40\n", None),
        ("13_stx_assignment", ("1c36fb4", "9db2bf5"), CH9 / "stx_removal/cases/01_chain.c", "7,7,7,8\n", None),
        ("14_old_switch", ("e16cc2b", "1c36fb4"), source / "23_switch.c", "20\n", None),
    ]
    for issue, versions, input_c, expected, stdin in historical_cases:
        usable = [rev for rev in versions if ready[rev]]
        issue_case(base, output, capture, issue, usable, input_c, expected, stdin=stdin)
    switch = CH9 / "switches"
    if ready["1c36fb4"]:
        for issue, group, case_id, expected in (
            ("15_char_case", "pre_char_fix", "10_case_constants_and_stack", "48000\n"),
            ("16_char_selector", "pre_selector_fix", "16_reused_char_selector", "256,20\n"),
            ("17_char_case_layout", "pre_char_fix", "12_char_selector_and_layout", "20,11,layout\n"),
        ):
            replay_switch(base, output, capture, issue, group, switch / group / case_id, expected)
            issue_case(base, output, capture, issue, ["1c36fb4"], switch / "cases" / (case_id + ".c"), expected)
    archived_duplicate = output / "18_duplicate_case_archive"
    archived_duplicate.mkdir()
    original = switch / "pre_char_fix/13_duplicate_case"
    preserve(archived_duplicate, {p.name: p for p in original.iterdir() if p.is_file()})
    if ready["1c36fb4"]:
        issue_case(base, output, capture, "18_duplicate_case_archive", ["1c36fb4"],
                   switch / "cases/13_duplicate_case.c", "duplicate case diagnostic")
    records = output / "original"
    records.mkdir(exist_ok=True)
    original_paths = {"smoke.log": CH9 / "smoke.log", "operand_fix.log": CH9 / "operand_fix.log",
                      "legacy_cli.log": CH9 / "stx_removal/legacy_make_test.log",
                      "pre_char_fix.tsv": switch / "pre_char_fix/results.tsv",
                      "pre_selector_fix.tsv": switch / "pre_selector_fix/results.tsv"}
    for name, path in original_paths.items():
        shutil.copyfile(path, records / name)


if __name__ == "__main__":
    main()
