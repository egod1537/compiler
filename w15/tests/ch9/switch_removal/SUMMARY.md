# 최종 과제 범위의 switch-case 제거

기준 커밋은 `9db2bf5f8fbdd1f24f6112a3d080367ea19f5827`입니다. `make clean && make`는 컴파일·링크 오류 없이 완료됐고, 소스와 생성물보다 최신인 `interpreter/a.out`으로 VM 회귀를 실행했습니다. [빌드 및 실행 로그](build.log)

## 구현

- 의미 분석기의 `sem_statement()`와 `sem_statement_list()`에서 `sw` 인자를 제거했습니다. `switch`, `case`, `default` AST를 만나면 해당 위치에서 의미 오류를 기록합니다. 오류가 기록되면 `main.c`는 종료 코드 `1`을 반환하므로 ASM 파일을 열기 전에 처리가 끝납니다. `sem_A_TYPE()`은 문장 분석 호출의 인자만 새 서명에 맞췄습니다. [의미 분석](../../../semantic.c#L454) · [의미 오류 처리](../../../main.c#L47)
- 코드 생성기의 `gen_statement()`와 `gen_statement_list()`에서 `A_SWITCH`와 `sn` 인자를 제거했습니다. switch 전용 레이블 수집, 선택값 임시 워드, ASM 분기 생성과 컴파일러의 미사용 `SWITCH` 계열 이름을 삭제했습니다. 문장 코드 생성 경로에도 미지원 진단을 둡니다. 프로그램 시작 `INT`는 기존 전역·리터럴 크기를 그대로 사용합니다. [코드 생성](../../../code_gen.c#L138) · [문장 처리](../../../code_gen.c#L551)
- `while`, `do/while`, `for`는 각 반복문의 종료 및 반복 레이블을 계속 사용합니다. 조건문은 둘러싼 반복문의 레이블을 전달합니다. 반복문 밖 `break` 진단은 `break statement not within a loop`로 갱신했습니다. [반복문 분석](../../../semantic.c#L497) · [반복문 분기](../../../code_gen.c#L593)

`23_switch`는 기존 기대값과 소스를 보존한 채 기본 종합 실행에서 제외했습니다. 이전 `tests/ch9/switches/`의 소스와 결과는 당시 구현의 기록으로 보존했습니다. [기본 테스트 목록](../suite/expected.json) · [이전 23번 결과](../suite/retest_03/results.tsv) · [과거 switch 회귀](../switches/results.tsv)

## 실제 검증 결과

| 실행군 | 결과 |
| --- | --- |
| 제출 범위 종합 | **34/34**. `23_switch` 제외, 기존 `break` 오류 문구 갱신. [결과표](generated/suite/results.tsv) |
| 초기화 | **12/12**, 이전 결과표와 동일. [결과표](generated/initializers/results.tsv) |
| STX 제거 | **12/12**, 이전 결과표와 동일. [결과표](generated/stx_removal/results.tsv) |
| 새 미지원·반복문 검사 | **6/6**. 문장 미지원 3개, 반복문 밖 `continue` 1개, 정상 반복문 2개. [결과표](generated/targeted/results.tsv) |
| 기존 스모크·VM 피연산자 | **19/19**, `a=0`·`a=1` 동등성 4/4. [회귀 로그](exit_retest.log) |
| 신규 ASM 자동 검사 | **59개, `STX 0, 1` 0건, 전체 `STX` 0건**. 기존 지원 입력의 ASM 57개는 이전 실행과 바이트 단위로 동일. [검사 로그](scan.log) |

미지원 입력 세 개는 모두 종료 코드 `1`, ASM 미생성, VM 미실행을 확인했습니다. [자동 비교](scan.log)

| 입력 | 진단 원문 |
| --- | --- |
| `switch` | `*** semantic error at line 7: switch statement is not supported` · [컴파일 로그](generated/targeted/01_unsupported_switch/compile.log) |
| 독립 `case` | `*** semantic error at line 4: case label is not supported` · [컴파일 로그](generated/targeted/02_unsupported_case/compile.log) |
| 독립 `default` | `*** semantic error at line 4: default label is not supported` · [컴파일 로그](generated/targeted/03_unsupported_default/compile.log) |

중첩 `while`·`for`와 `if`·`else`는 `248,3,4`, `do/while`의 break·continue는 `5,4`를 출력했습니다. 두 테스트의 컴파일러와 VM은 모두 `0`으로 종료했습니다. [중첩 반복문](generated/targeted/04_nested_loop_control/vm.log) · [do/while](generated/targeted/05_do_while_control/vm.log)

## 재현 명령

`w15/`에서 실행합니다. 테스트 러너의 기본 결과 경로는 실행마다 새로 생성됩니다.

```sh
make clean && make
python3 tests/ch9/suite/run.py
PYTHONPATH=tests/ch9/suite python3 -B -c 'from pathlib import Path; import run; run.SUITE = Path("tests/ch9/switch_removal").resolve(); raise SystemExit(run.main())'
python3 tests/ch9/stx_removal/check_asm.py tests/ch9/switch_removal/generated
```
