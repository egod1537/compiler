# STX 코드 생성 제거

기준 커밋은 `1c36fb4274b025f9343bdfcb03689fb304f57d49`입니다. 수정 후 클린 빌드는 컴파일·링크 오류 없이 완료했습니다. 새로 생성한 ASM 74개를 검사해 `STX 0, 1` **0건**, 전체 `STX` **0건**을 확인했습니다. 검사기는 양성 대조군으로 변경 전 연쇄 대입 ASM의 `STX 0, 1` 네 건을 검출했습니다. [빌드 로그](build.log) · [자동 검사](check_asm.py) · [검사 결과](scan.log)

## 코드 생성 경로 및 변경

| 기존 AST 경로 | 기존 생성 | 변경 후 |
| --- | --- | --- |
| `N_EXP_ASSIGN` | 1바이트 `STXB`, 그 외 `STX 0, n`. 여러 워드 집합체의 실패 경로에서도 `STX 0, 2`가 부분 ASM에 남음 | 스칼라 우변을 임시 워드에 저장하고, `STO` 또는 `STOB`로 대상에 저장한 다음 결과를 스택에 복원. 집합체 대입은 코드 생성 진단 |
| `N_EXP_PRE_INC`, `N_EXP_PRE_DEC` | `LDX`/`LDXB`로 값을 읽고 증감한 뒤 `STX 0, 1` 또는 `STXB`로 저장과 결과 보존 | 대상 주소를 한 번 계산하고 값을 읽어 증감한 뒤 대입과 같은 결과 보존 경로 사용 |
| `N_EXP_POST_INC`, `N_EXP_POST_DEC` | 저장에는 이미 `STO`/`STOB` 사용. 기존 값을 읽을 때와 저장 주소를 구할 때 lvalue를 각각 평가 | 공통 증감 경로에서 주소와 이전 값을 각각 한 번만 계산하고, 저장 후 이전 값을 복원 |

`gen_declaration()`은 기존 매개변수·지역 변수 주소 뒤에 함수 프레임용 워드 하나를 예약합니다. 대입에서 우변이 평가되는 동안 바깥 대입은 대상 주소와 임시 워드 주소를 스택에 두고, 우변이 반환된 뒤에 임시 워드에 값을 기록합니다. 같은 함수 안의 연쇄 대입은 계산 순서대로 한 워드를 재사용하며, 재귀 호출의 워드는 각 호출 프레임에 속합니다. 부동소수점 값과 포인터 값도 변환 없이 워드로 보존합니다. [프레임 예약](../../../code_gen.c#L792) · [대입·증감 구현](../../../code_gen.c#L900)

단일 워드 대입에서 기존 `STX 0, 1`은 대상 주소와 값을 받아 저장한 다음 값을 스택에 남겼습니다. 변경 후 생성 순서에서는 다음과 같이 `STO 0, 0`과 `LOD`를 사용합니다. 아래 연쇄 대입 예의 임시 워드 주소는 프레임 기준 28입니다. [변경 전 ASM 전문](before.log) · [변경 후 연쇄 대입 ASM](generated/targeted/01_chain/program.asm#L12)

```asm
; 스택 입력: [대상 주소, 임시 주소, 값]
STO 0, 0
LOD 1, 28
STO 0, 0
LOD 1, 28
```

## 전후 실행 결과

| 실행군 | 수정 후 결과 |
| --- | --- |
| 9장 종합 | **35/35** · [결과표](generated/suite/results.tsv) |
| 종료·VM 피연산자 | **19/19**, a0·a1 동등성 **4/4** · [실행 로그](exit_retest.log) |
| 초기화 | **12/12** · [결과표](generated/initializers/results.tsv) |
| switch | **16/16** · [결과표](generated/switches/results.tsv) |
| 추가 대입·증감 | **12/12**, 정상 실행 11개와 집합체 진단 1개 · [고정 기대값](expected.json) · [결과표](generated/targeted/results.tsv) |

- **후위 증감 lvalue 중복 평가.** 변경 전 배열 인덱스와 포인터를 반환하는 함수가 각각 두 번 호출돼 `10,30,4,10,21,30,39`가 출력됐습니다. 변경 후 호출 횟수가 2회이고 실제 출력은 기대값 `10,20,2,11,19,30,40`과 일치합니다. [이전 로그](before.log) · [새 VM 로그](generated/targeted/05_postfix_lvalue_effects/vm.log)
- **다중 워드 집합체 대입.** 변경 전 `*** error at line 9: not implemented T_STRUCT for code generation`과 함께 `STX 0, 2`가 부분 ASM에 생성됐습니다. 변경 후 `*** error at line 9: not implemented aggregate assignment for code generation`과 컴파일러 종료 코드 1을 확인했습니다. 집합체 복사를 지원하려면 별도의 다중 원소 복사 구현이 필요합니다. [컴파일 로그](generated/targeted/12_aggregate_diagnostic/compile.log)
- **레거시 `make test`.** 격리된 두 작업 트리에서 같은 CH7 0/49, CH6 16/47, `make` 종료 코드 2가 재현됐습니다. 러너가 `parser`에 파일 인자 없이 표준 입력을 전달해 `usage: …/parser [-o output] source`가 출력됐습니다. 이 러너는 시멘틱 AST 출력도 요구하므로 해당 분석기 실행 경로를 연결하거나 현재 파일 인자 CLI 및 출력 계약에 맞춰 별도로 갱신해야 합니다. [전후 비교 로그](legacy_make_test.log)

## 재현

`w15/`에서 실행합니다. `generated/`에는 이 단계에서 수정 후 생성한 스모크·종합·초기화·switch·추가 테스트 ASM이 있으며, 진단 케이스의 부분 ASM도 검사합니다. 기존 VM 수동 ASM은 그대로 다시 실행했습니다. [스모크 및 VM 회귀](exit_retest.log)

```sh
make clean && make
PYTHONPATH=tests/ch9/suite python3 -B -c 'from pathlib import Path; import run; run.SUITE = Path("tests/ch9/stx_removal").resolve(); raise SystemExit(run.main())'
python3 tests/ch9/stx_removal/check_asm.py tests/ch9/stx_removal/generated
```
