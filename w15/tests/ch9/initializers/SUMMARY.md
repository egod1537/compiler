# Step 8 초기화 코드 생성

기준 커밋은 `8dd88ff89068af1bf3134861f62fa5f843af336b`입니다. 수정 전 `make clean && make`가 성공했고, 최신 상태인 인터프리터로 27번과 31번을 다시 실행해 컴파일러 및 VM 종료 코드 `0`을 확인했습니다. 문자열 테스트의 `scanf`와 `printf` 앞에는 각각 `POP 0, 5`가 생성됐습니다. [빌드 및 실행 기록](../initializer_build.log) · [선행 결과](../suite/retest_01/results.tsv) · [31번 ASM](../suite/retest_01/31_scanf_string/program.asm#L9)

## 전후 결과

| 케이스 | Step 7 | Step 8 선행 확인 | 초기화 구현 후 |
| --- | --- | --- | --- |
| 23 `switch` | 컴파일러 1 | — | 컴파일러 1, 동일 진단 |
| 25 지역 초기화 | `0` 출력, 실패 | — | `10` 출력, 통과 |
| 26 전역 초기화 | `0` 출력, 실패 | — | `8` 출력, 통과 |
| 27 구조체 필드 | 컴파일러 1 | `7` 출력, 통과 | `7` 출력, 통과 |
| 31 문자열 입력 | 출력 없음, 실패 | `hello` 출력, 통과 | `hello` 출력, 통과 |
| 전체 종합 테스트 | 30 통과, 5 실패 | — | 34 통과, 1 실패 |

기존 통과 30개가 모두 계속 통과했습니다. 종료 및 피연산자 회귀는 **19/19**, 초기화 추가 테스트는 **12/12**입니다. 추가 테스트 중 정상 입력 10개는 컴파일러와 VM이 모두 0으로 종료했고, 진단을 기대한 2개는 컴파일러가 1로 종료했습니다. [이전 결과](../suite/results.tsv) · [새 종합 결과](../suite/retest_02/results.tsv) · [초기화 추가 결과](results.tsv) · [종료 회귀 로그](../initializer_exit_retest.log)

## 초기화 구현

수정 전에는 `gen_declaration()`이 두 함수를 호출해도 본문이 비어 있었습니다.

```c
void gen_initializer_global(A_NODE *node, A_TYPE *t, int addr) {}
void gen_initializer_local(A_NODE *node, A_TYPE *t, int addr) {}
```

수정 후에는 두 진입점이 같은 AST 순회를 사용합니다. 호출 위치와 주소 할당 방식은 그대로입니다. [초기화 순회](../../../code_gen.c#L1104)

```c
void gen_initializer_global(A_NODE *node, A_TYPE *t, int addr) {
  gen_initializer(node, t, addr, TRUE);
}

void gen_initializer_local(A_NODE *node, A_TYPE *t, int addr) {
  gen_initializer(node, t, addr, FALSE);
}
```

- 지역 스칼라는 `LDA 1, addr`, 기존 `gen_expression()`, `STOB 0, 0` 또는 `STO 0, 1` 순으로 저장합니다. 배열은 원소 크기만큼 이동하고 구조체는 의미 분석이 정한 필드 오프셋을 사용합니다. 생략된 지역 원소와 필드에는 명시적으로 0을 저장합니다. 같은 스택 프레임을 다시 사용하는 테스트에서 두 번째 호출의 생략 원소가 0으로 돌아오는 것을 확인했습니다. [25번 ASM](../suite/retest_02/25_initializer_local/program.asm) · [부분 초기화 재사용 테스트](artifacts/03_local_partial_array/vm.log)
- 전역 초기값은 로더가 실행 전에 읽는 `.global_word`와 `.global_byte`로 기록합니다. 상수 계산은 의미 분석 후 AST의 `sizeof` 값과 `literal_table` 인덱스를 사용합니다. 기존 상수 평가기는 원본 실수 토큰과 `sizeof` 하위 AST를 기대하므로 그대로 호출할 수 없습니다. 실수 지시문은 VM 렉서가 받는 고정소수점 표기를 사용하며, 렉서가 부호 있는 실수 토큰을 받지 않아 음수 실수는 동일한 워드 비트 패턴을 부호 있는 정수 토큰으로 저장합니다. 미지정 전역 데이터는 로더 실행 전의 0 값을 사용합니다. [전역 스칼라 ASM](../suite/retest_02/26_initializer_global/program.asm) · [실수 ASM](artifacts/08_global_float/program.asm) · [포인터 및 리터럴 ASM](artifacts/10_global_pointers/program.asm)

## 남은 진단과 범위

- 23번의 오류 원문은 `*** error at line 13: not implemented N_STMT_SWITCH for code generation`입니다. 입력의 `switch`는 기존 코드 생성 분기에서 미구현 오류를 냅니다. 다음 단계에서 비교와 분기를 통해 VM이 지원하는 명령으로 바꿀 수 있습니다. [23번 로그](../suite/retest_02/23_switch/compile.log)
- 런타임 값에 의존하는 전역 초기값은 `*** error at line 2: not implemented global initializer constant for code generation`으로 보고합니다. 전역 로더는 정적 상수와 계산된 데이터 주소를 지원합니다. 함수 레이블에 대한 데이터 재배치나 런타임 함수 호출은 이 초기화 경로에서 지원하지 않습니다. [진단 로그](artifacts/11_nonconstant_global/compile.log)
- 문자열로 배열을 초기화하는 형태는 `*** error at line 2: not implemented aggregate initializer for code generation`으로 보고합니다. 의미 분석이 이 형태를 원소별 목록으로 정규화하지 않으므로, 후속 지원 시 문자열 길이와 종료 문자를 함께 다뤄야 합니다. 중첩 목록과 평탄한 다차원 목록은 처리하며, 의미 분석기가 정규화하지 않는 혼합 중괄호, 공용체 초기화 및 집합체 통째 복사는 지원 범위 밖입니다. [진단 로그](artifacts/12_string_array_initializer/compile.log)

추가 테스트는 기존 실행기의 케이스 디렉터리만 이 디렉터리로 지정해 재현할 수 있습니다. 기본 결과 경로는 매번 새로 생성됩니다.

```sh
PYTHONPATH=tests/ch9/suite python3 -B -c 'from pathlib import Path; import run; run.SUITE = Path("tests/ch9/initializers").resolve(); raise SystemExit(run.main())'
```
