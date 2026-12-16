# `sem_A_TYPE()` 재귀 타입 검증

기준 커밋은 `7f5f84530e573aa6926a960f4c0f9f26fb7f91ca`입니다. 입력과 기대값을 먼저 확정해 수정 전후 동일한 12개를 실행했습니다. 컴파일러와 VM의 케이스별 타임아웃은 각각 5초입니다. 두 빌드가 성공했고, 비교 실행에서 타임아웃이나 크래시는 없었습니다. [기대값](expected.json) · [수정 전 빌드·실행](before_build.log) · [수정 후 빌드·실행](build.log)

## 호출 경로와 원인

- 수정 전 `makeType()`은 `check=FALSE`, 내장 타입 초기화는 크기와 함께 `check=TRUE`를 설정했습니다. `sem_A_TYPE()`도 진입 즉시 `check=TRUE`로 바꾸고, 이 값이 참이면 곧바로 `size`를 반환했습니다. 재진입이 무한히 이어지는 것은 막았지만, 분석 중인 타입의 초기 크기 `0`과 분석 완료 크기를 구별하지 못했습니다. 배열 길이 추론은 이 플래그를 보고 선언의 초기화 목록을 셉니다. AST 출력의 `prt`는 독립된 플래그입니다.
- 선언, 캐스트, `sizeof`는 타입 분석을 호출합니다. 구조체와 공용체는 필드마다 `sem_declaration()`을 호출해 다시 타입 분석으로 들어가고, 배열은 원소 크기와 상수 길이에 의존합니다. 길이와 열거자 상수의 `sizeof`도 타입 계산으로 돌아올 수 있습니다. 이전 포인터 분기는 크기 `4`를 확정하기 전에 대상 타입을 분석해, 포인터로 끊긴 정상 순환에서도 미완성 크기를 읽을 수 있었습니다. [기준 테스트 결과](before/results.tsv)
- 함수 타입의 반환형, 매개변수, 본문 분석 순서는 유지했습니다. 함수 본문의 일반 재귀 호출은 함수 타입 정보를 참조하며, VM 실행에서 호출 프레임을 사용합니다. [함수 타입 분석](../../../semantic.c#L671) · [재귀 함수 실행](generated/targeted/06_recursive_function/vm.log)

## 구현

`A_TYPE.check`를 `TYPE_UNCHECKED`, `TYPE_CHECKING`, `TYPE_CHECKED`로 구분했습니다. 내장 타입은 크기가 정해진 상태로 시작하며, 배열 길이 추론은 미분석 타입에서 수행합니다. 배치 진행 중 같은 타입의 완성 크기를 다시 요구하면 `recursive type requires a complete object size`를 기록합니다. [타입 상태](../../../type.h#L84) · [내장 타입 초기화](../../../support.c#L458) · [재진입 검사](../../../semantic.c#L604) · [배열 길이 추론](../../../semantic.c#L734)

포인터는 크기 `4`를 확정하고 미분석 대상만 목록에 둡니다. 진행 중인 값 배치가 끝난 뒤 대상 타입을 검사하므로 포인터를 통한 자기·상호 참조는 허용하면서, 포인터 선언으로만 도달한 잘못된 값 순환도 검출합니다. `sizeof`가 배열이나 구조체·공용체의 배치를 요구할 때는 즉시 그 타입을 검사합니다. [포인터 대상 지연 검사](../../../semantic.c#L682) · [sizeof 분석](../../../semantic.c#L219) · [상수식 sizeof 분석](../../../semantic.c#L1184)

## 전후 결과

| 재현 | 수정 전 | 수정 후 |
| --- | --- | --- |
| 자기참조 포인터·상호 참조 포인터 | 정상 크기와 필드 접근 | 동일한 출력과 종료 코드 `0` |
| 포인터 → 구조체 → 값 배열의 정상 순환 | `illegal type size in sizeof operaion`, 종료 코드 `1` | `Owner` 8바이트, `Child` 20바이트, 원소 배열 16바이트. `8,20,16,23` 출력과 종료 코드 `0` |
| 값 필드로 직접 자기참조 | `illegal type in struct or union field` | 명시적 재귀 타입 진단, 종료 코드 `1` |
| 자기·상호 값 배열 순환, 포인터에서만 발견되는 잘못된 대상 | 세 입력 모두 컴파일 종료 코드 `0`으로 통과 | 각각 명시적 재귀 타입 진단, 종료 코드 `1`, ASM 없음 |
| 자기 크기에 의존하는 배열 길이 | `illegal array size of type` | 재귀 타입 진단과 기존 배열 길이 오류, 종료 코드 `1`, ASM 없음 |
| 일반 구조체·공용체·배열·enum, 재귀 함수, 합법적인 `sizeof` 의존성 | 기대 출력 및 종료 코드 `0` | 동일한 출력과 종료 코드 `0` |

재현 테스트는 **수정 전 6/12 → 수정 후 12/12**입니다. 수정 후 정상 입력 7개는 컴파일러와 VM이 모두 `0`으로 종료했고, 음성 입력 5개는 ASM을 만들기 전에 종료 코드 `1`로 끝났습니다. 상호 참조 입력은 기존 파서의 전방 선언 방식을 사용했습니다. [수정 전 결과](before/results.tsv) · [수정 후 결과](generated/targeted/results.tsv) · [혼합 순환의 기존 오류](before/03_pointer_array_cycle/compile.log) · [새 진단 원문](scan.log)

| 회귀 | 결과 |
| --- | --- |
| 종합 · 초기화 | **34/34**, **12/12** · [종합](generated/suite/results.tsv) · [초기화](generated/initializers/results.tsv) |
| STX 제거 · switch 미지원 | **12/12**, **6/6** · [STX 제거](generated/stx_removal/results.tsv) · [switch 미지원](generated/switch_removal/results.tsv) |
| 스모크·VM 피연산자 | **19/19**, `a=0`·`a=1` 동등성 **4/4** · [로그](exit_retest.log) |
| 신규 ASM 검사 | 수정 전 9개와 수정 후 66개에서 `STX` 및 `STX 0, 1` **0건**. 기존 회귀의 결과표와 ASM은 이전 실행과 동일. [검사·비교 로그](scan.log) |

## 재현 명령

`w15/`에서 실행합니다. 테스트 러너는 기본으로 매번 새 산출물 경로를 만듭니다.

```sh
make clean && make
PYTHONPATH=tests/ch9/suite python3 -B -c 'from pathlib import Path; import run; run.SUITE = Path("tests/ch9/type_recursion").resolve(); raise SystemExit(run.main())'
python3 tests/ch9/stx_removal/check_asm.py tests/ch9/type_recursion/before tests/ch9/type_recursion/generated
```
