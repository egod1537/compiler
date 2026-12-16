# Step 9 switch 코드 생성 및 회귀

기준 커밋은 `e16cc2b76272959cca1dec41a6c0b47611b8c124`입니다. 최종 `make clean && make`는 컴파일·링크 오류 0개로 종료했습니다. 기존 인터프리터는 소스 및 생성물보다 최신이었고, 새 opcode 없이 테스트에 사용했습니다. [빌드와 실행 기록](build.log)

| 검증 | 결과 |
| --- | --- |
| 기존 23번 단독 | 전에는 `*** error at line 13: not implemented N_STMT_SWITCH for code generation`과 컴파일러 종료 코드 1. 수정 후 `20` 출력, 컴파일러·VM 종료 코드 0. [이전 로그](../suite/retest_02/23_switch/compile.log) · [우선 검증](first_23/results.tsv) · [최종 VM 로그](../suite/retest_03/23_switch/vm.log) |
| 기존 종합 | 34/35에서 **35/35**로 개선. [결과표](../suite/retest_03/results.tsv) |
| 기존 정상 종료·피연산자 | **19/19**, 피연산자 0·1 동등성 **4/4**. [회귀 로그](exit_retest.log) |
| 기존 초기화 | **12/12**, 기존 미지원 진단 2건 포함. [결과표](initializers_retest/results.tsv) |
| 추가 switch | **16/16**, 정상 프로그램 13개와 예상 진단 3개. [사전 기대값](expected.json) · [결과표](results.tsv) |

추가 정상 테스트는 case 일치, default 선택 또는 생략, fall-through, 앞쪽 default보다 뒤쪽 case 우선, 선택식 부작용 1회, 중첩 switch, 반복문의 break·continue, 재귀 호출 선택식, 음수·문자·열거자 case, 24,000회 반복에서의 스택 균형, 제어문 내부 라벨, 전역 데이터 배치, 스택을 재사용한 지역 문자 선택자를 검증했습니다. [개별 결과표](results.tsv)

## 변경 전후

변경 전에는 `N_STMT_SWITCH`에서 `gen_error(24, node->line, "N_STMT_SWITCH");`를 호출했습니다. 교수님 코드에 주석으로 남아 있던 `SWITCH`, `SWVALUE`, `SWDEFAULT`, `SWLABEL`, `SWEND`는 인터프리터 명령 목록에 없습니다. [기존 VM 명령 목록](../../../interpreter/interp.y#L176)

수정 후에는 선택값을 저장하고 dispatch 레이블로 이동합니다. 본문은 원래 순서로 생성되며 본문 끝에서 switch 종료 레이블로 점프합니다. 아래는 23번의 선택값 저장과 첫 비교를 발췌한 것입니다. [생성 코드](../../../code_gen.c#L721) · [23번 ASM](../suite/retest_03/23_switch/program.asm)

```asm
LDA   0, 20
LOD   1, 12
STO   0, 1
JMP   0, L1
```

```asm
L1:
LOD   0, 20
LITI  0, 1
EQLI  0, 0
JPT   0, L3
```

- `N_PROGRAM`의 `node->value`는 전역 변수와 리터럴 배치가 끝난 주소입니다. 함수의 문장 AST에서 switch가 발견될 때만 이 주소를 4바이트 경계에 올림하고, 첫 `INT`에 워드 하나를 추가합니다. 23번은 주소 20을 추가해 `INT 0, 20`이 `INT 0, 24`가 됐습니다. 배치 테스트에서는 전역 주소 12·16·20과 리터럴 주소 24·36이 보존됐고, 선택값 워드는 주소 52, 첫 `INT`는 56입니다. switch가 없는 기존 종합 테스트의 ASM 31개는 바이트 단위로 동일합니다. [예약 코드](../../../code_gen.c#L169) · [배치 ASM](artifacts/12_char_selector_and_layout/program.asm)
- `STO 0, 1`이 주소와 선택값을 스택에서 제거합니다. 비교마다 `LOD`, `LITI`, `EQLI`, `JPT`가 비교 결과까지 소비하며, 일치하는 case가 없을 때 default 또는 switch 끝으로 이동합니다. 선택식을 평가하는 동안 재귀 호출이 임시 워드를 사용할 수 있고, 바깥 선택값은 호출이 반환된 후에 저장합니다. 본문에 들어가면 해당 선택값을 다시 읽지 않습니다. [재귀 실행](artifacts/09_recursive_selector/vm.log) · [반복 실행](artifacts/10_case_constants_and_stack/vm.log)
- 중첩 switch마다 `A_SWITCH` 표와 종료 레이블을 생성합니다. case/default 문맥은 `if`, `while`, `do`, `for`로 전달하고, 반복문의 자체 break·continue 목적지는 기존 레이블을 사용합니다. 표는 0번을 비워 두므로 case/default 합계 99개까지 기록합니다. 중복 case/default와 표 초과는 코드 생성 오류로 보고합니다. 프로그램 전체에 적용되는 VM의 `SYMBOL_MAX`와 `CODE_MAX` 한도도 그대로 적용됩니다. [제어문 내부 라벨](artifacts/11_control_body_labels/vm.log) · [중복 case](artifacts/13_duplicate_case/compile.log) · [중복 default](artifacts/14_duplicate_default/compile.log) · [표 한도](artifacts/15_case_table_limit/compile.log)

## 재현한 오류 및 수정

| 재현 | 수정 전 실제 결과 | 수정과 최종 결과 |
| --- | --- | --- |
| `10_case_constants_and_stack` | `48000` 대신 `832000` 출력 | case 값으로 `lit.value.i`를 항상 읽던 코드를 문자형에서는 `lit.value.c`를 정수로 승격하도록 수정했습니다. 최종 `48000` 출력. |
| `12_char_selector_and_layout` | `20,11,layout` 대신 `90,11,layout` 출력 | 문자 case 상수의 승격을 수정해 case가 매칭됐습니다. |
| `13_duplicate_case` | `'A'`와 `65`가 다른 값으로 기록돼 컴파일러 종료 코드 0 | 문자 case를 정수화한 뒤 같은 값으로 판정했습니다. 최종 컴파일러 종료 코드 1과 `duplicate case label`. |
| `16_reused_char_selector` | `256,20` 대신 `256,90` 출력 | 지역 문자 변수 선택자를 워드로 읽어 이전 호출의 상위 바이트가 섞였습니다. switch에서 문자 식별자를 `LDA`와 `LDIB`로 읽은 후 한 워드로 저장합니다. 최종 `256,20` 출력. |

문자 상수는 `char` 멤버에만 기록됐는데 이전 의미 분석 분기가 같은 공용체의 `int` 멤버를 읽었습니다. 수정 전 ‘A’ 비교값으로 `89104449`가 생성된 실행을 보존했습니다. [의미 분석 수정](../../../semantic.c#L460) · [수정 전 결과](pre_char_fix/results.tsv) · [수정 전 ASM](pre_char_fix/10_case_constants_and_stack/program.asm#L91) · [스택 재사용 수정 전 로그](pre_selector_fix/16_reused_char_selector/vm.log) · [최종 바이트 로드](artifacts/16_reused_char_selector/program.asm#L19)

문자열을 이용한 배열 초기화, 공용체 초기화, 집합체 통째 복사 등은 이전 단계의 미지원 범위입니다. 초기화 테스트의 미지원·비상수 초기값 진단은 컴파일러 종료 코드 1을 기대로 집계했습니다. [이전 미지원 범위](../initializers/SUMMARY.md#남은-진단과-범위) · [초기화 재검증](initializers_retest/results.tsv)

## 재현 명령

`w15/`에서 실행합니다. 기본 산출물 경로는 실행할 때마다 새로 생성됩니다. 단계별 종료 코드와 표준 출력·표준 오류는 각 케이스의 컴파일 및 VM 로그에 있습니다.

```sh
make clean && make
python3 tests/ch9/suite/run.py --case 23_switch
PYTHONPATH=tests/ch9/suite python3 -B -c 'from pathlib import Path; import run; run.SUITE = Path("tests/ch9/switches").resolve(); raise SystemExit(run.main())' \
    --case 10_case_constants_and_stack --case 12_char_selector_and_layout \
    --case 13_duplicate_case --case 16_reused_char_selector
```
