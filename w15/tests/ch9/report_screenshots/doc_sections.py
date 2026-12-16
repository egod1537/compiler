#!/usr/bin/env python3
"""Emit ordered sections and committed image paths for the report editor."""

import json
from pathlib import Path

from run import GROUPS, HERE, LABELS, ROOT, cases, read_json


def images(folder, entries):
    return [{"path": str((folder / item["file"]).relative_to(ROOT.parent)),
             "width": item["width"], "height": item["height"]} for item in entries]


def section(name, title, caption, folder, entries):
    return {"id": name, "title": title, "caption": caption,
            "images": images(folder, entries)}


def main():
    plan = [{"title": "클린 빌드와 실행 환경", "entries": []}]
    folder = HERE / "build"
    plan[0]["entries"].append(section(
        "build", "컴파일러와 인터프리터 빌드",
        "격리한 w15에서 컴파일러와 VM을 클린 빌드했다. 각 빌드 명령은 종료 코드 0을 반환했다. 기존 경고 전문은 저장소의 build.log에 보존했다.",
        folder, read_json(folder / "captures.json")))
    groups = {name: {"title": LABELS[name], "entries": []} for name in (*GROUPS, "smoke_vm")}
    for group, spec in cases():
        folder = HERE / group / spec["case"]
        row = read_json(folder / "result.txt")
        title = spec["case"]
        if spec["feature"] != title:
            title += " " + spec["feature"]
        extra = ""
        if row["kind"] == "negative C":
            extra = f" 기대 진단은 {row['expected']}이며 VM은 미실행했다."
        caption = row["description"] + extra + f" 판정 {row['status']}."
        groups[group]["entries"].append(section(spec["case"], title, caption, folder, row["captures"]))
    plan += list(groups.values())
    equivalence = HERE / "smoke_vm/equivalence"
    groups["smoke_vm"]["entries"].append(section(
        "equivalence", "0과 1 피연산자 동등성",
        "LDI, LDX, STO, STX의 수동 ASM은 해당 피연산자만 달랐다. 네 쌍의 실행 구간과 종료 코드가 각각 일치했다. 최종 실행 수에는 중복 집계하지 않았다.",
        equivalence, read_json(equivalence / "captures.json")))
    titles = {
        "01_vm_build_path": "인터프리터 빌드 위치",
        "02_vm_clang_compat": "초기 인터프리터의 Clang 호환성",
        "03_pointer_integer_build": "코드 생성기의 포인터 변환 오류",
        "04_smoke_sto": "스모크 실행의 STO 피연산자 오류",
        "05_vm_exit_status": "VM 정상 실행 종료 코드",
        "06_syntax_error": "세미콜론 누락 진단",
        "07_semantic_error": "미선언 변수 진단",
        "08_struct_codegen": "구조체 필드 코드 생성",
        "09_scanf_string": "문자열 가변인자와 scanf",
        "10_local_initializer": "지역 초기화",
        "11_global_initializer": "전역 초기화",
        "12_postfix_lvalue": "후위 증감의 lvalue 평가",
        "13_stx_assignment": "연쇄 대입과 STX 제거",
        "14_old_switch": "과거 switch 코드 생성",
        "15_char_case": "과거 switch의 char case 상수",
        "16_char_selector": "과거 switch의 char 선택식",
        "17_char_case_layout": "과거 switch의 char 선택식과 리터럴 배치",
        "18_duplicate_case_archive": "과거 switch 중복 case 진단",
    }
    history = HERE / "historical"
    entries = []
    for root_name, label in titles.items():
        checks = list((history / root_name).rglob("history.json"))
        order = {"before": 0, "after": 1, "final": 2, "a1dd120": 0, "88e6b94": 0,
                 "197d2c5": 0, "51585d4": 0, "archive_replay": 0,
                 "8dd88ff": 1, "e16cc2b": 2 if root_name != "14_old_switch" else 0}
        for path in sorted(checks, key=lambda p: (order.get(p.parent.name, 1), p.parent.name)):
            variant = path.parent.name if path.parent.name != root_name else ""
            shown = {"before": "4ce0e8d 원본", "after": "fcc80bd 중간", "final": "b17c5fa 수정 후",
                     "archive_replay": "과거 ASM 재실행"}.get(variant, variant)
            info = read_json(path)
            entries.append(section(root_name + "/" + variant, f"{label} {shown}".strip(),
                                   info["description"], path.parent, info["captures"]))
    plan.append({"title": "과거 오류 재현과 수정 이력", "entries": entries})
    versions = []
    for path in sorted((history / "builds").glob("*/captures.json")):
        counts = (path.parent / "build.log").read_text(encoding="utf-8").count(": error:")
        versions.append(section(
            path.parent.name, f"{path.parent.name} 격리 빌드",
            f"해당 커밋의 빌드 명령, 종료 코드와 진단을 확인했다. 오류 진단은 {counts}건이다.",
            path.parent, read_json(path)))
    plan.append({"title": "과거 비교용 빌드 기록", "entries": versions})
    objects = [item["path"] for group in plan for entry in group["entries"] for item in entry["images"]]
    expected = {str(p.relative_to(ROOT.parent)) for p in HERE.rglob("*.png")}
    assert len(objects) == len(expected) and set(objects) == expected
    print(json.dumps(plan, ensure_ascii=False))


if __name__ == "__main__":
    main()
