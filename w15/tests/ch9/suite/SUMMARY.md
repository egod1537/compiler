# 9장 통합 테스트 결과

기준 커밋은 9496329352cc4100bcc6bb2bd086dd2c7c095791입니다. [정상 종료 회귀](../exit_status_retest.log)는 **19개 모두 통과**했고, 피연산자 0·1의 실행 구간도 네 쌍 모두 동일했습니다. `make`와 인터프리터의 `yacc`, `lex`, `cc` 종료 코드는 모두 0입니다. 빌드 명령과 전체 출력은 회귀 로그에 있습니다.

종합 테스트는 **통과 30개, 실패 5개, 미실행 0개**입니다. 정상 입력 32개 중 27개, 음성 입력 3개 중 3개가 통과했습니다. 총 30개를 VM에서 실행했습니다. 코드 생성에 실패한 2개와 예상대로 컴파일이 거부된 음성 입력 3개는 컴파일 결과로 판정했습니다. [전체 결과표](results.tsv) · [사전 기대값](expected.json)

| 검증 범위 | 케이스 | 통과 | 실패 |
| --- | --- | ---: | ---: |
| 산술·대입·관계·논리 연산, 증감, 형변환, 열거형 | 01–07, 13, 20–22 | 11 | 0 |
| 분기와 반복 제어 | 08–12, 23 | 5 | 1 |
| 배열, 초기화, 구조체 | 16–17, 25–27 | 2 | 3 |
| 함수 호출·재귀, 포인터, 동적 할당 | 14–15, 18, 32 | 4 | 0 |
| 문자·문자열 출력 및 표준 입력 | 19, 24, 28–31 | 5 | 1 |
| 컴파일 오류 검출 | 33–35 | 3 | 0 |

## 실패 사례와 최소 수정 후보

| 케이스 | 확인된 결과 |
| --- | --- |
| [23 switch](cases/23_switch.c#L4) | 20을 기대했습니다. 입력 13행에서 `not implemented N_STMT_SWITCH for code generation`이 출력됐고 컴파일러가 1로 종료했습니다. [컴파일 로그](artifacts/23_switch/compile.log) |
| [25 지역 초기화](cases/25_initializer_local.c#L2) | 10을 기대했으나 VM은 0을 출력했습니다. 컴파일러와 VM 종료 코드는 모두 0입니다. [생성 ASM](artifacts/25_initializer_local/program.asm) · [VM 로그](artifacts/25_initializer_local/vm.log) |
| [26 전역 초기화](cases/26_initializer_global.c#L1) | 8을 기대했으나 VM은 0을 출력했습니다. 컴파일러와 VM 종료 코드는 모두 0입니다. [생성 ASM](artifacts/26_initializer_global/program.asm) · [VM 로그](artifacts/26_initializer_global/vm.log) |
| [27 구조체 필드](cases/27_struct_fields.c#L10) | 7을 기대했습니다. 입력 10행에서 `N_EXP_STRUCT`와 `T_STRUCT`가 각각 두 번 미구현으로 보고됐고 컴파일러가 1로 종료했습니다. [컴파일 로그](artifacts/27_struct_fields/compile.log) |
| [31 문자열 입력](cases/31_scanf_string.c#L3) | `hello`와 줄바꿈을 기대했으나 실행 표시 사이에 프로그램 출력이 없었습니다. 컴파일러와 VM 종료 코드는 모두 0입니다. [생성 ASM](artifacts/31_scanf_string/program.asm#L7) · [VM 로그](artifacts/31_scanf_string/vm.log) |

- **23 제어문 코드 생성 및 명령 규약.** `N_STMT_SWITCH` 분기가 오류를 기록하고 종료합니다. 주석에 있는 `SWITCH` 계열 명령은 코드 생성기에는 정의돼 있지만 인터프리터 명령 목록에는 없습니다. 수정 후보는 분기값을 한 번 평가하고, VM에서 이미 지원하는 비교·조건 분기 명령으로 각 case와 default에 연결하는 방식입니다. 기존 case 레이블과 break 처리도 재사용할 수 있습니다. [코드 생성 분기](../../../code_gen.c#L698) · [인터프리터 명령 목록](../../../interpreter/interp.y#L176)
- **25·26 초기화 코드 생성 누락.** 두 초기화 함수의 본문이 비어 있습니다. 지역 ASM은 첫 문장에서 초기화 저장 없이 변수를 읽고, 전역 ASM은 초기값 8을 적재하지 않은 채 주소 12의 값을 읽습니다. 수정 후보는 지역 초기화에서 기존 대입 저장 명령을 사용해 스칼라와 배열 원소를 저장하고, 전역 상수는 인터프리터가 지원하는 `.global_word` 데이터 지시문으로 내보내는 것입니다. 의미 분석기는 두 입력을 통과시켰습니다. [초기화 함수](../../../code_gen.c#L806) · [의미 분석](../../../semantic.c#L734) · [데이터 지시문](../../../interpreter/interp.y#L63)
- **27 구조체 필드 읽기 코드 생성.** 필드 쓰기는 이미 구조체 주소와 필드 오프셋을 사용합니다. 읽기 분기는 `N_EXP_STRUCT` 오류 후 다음 분기로 이어져 구조체 전체의 `T_STRUCT` 오류까지 냅니다. 부분 ASM에는 단일 워드 VM 규약을 벗어나는 `LDI 0, 2`가 들어 있습니다. 수정 후보는 필드 읽기에서 기존 좌변 주소 계산을 재사용하고, 필드 타입에 맞춰 바이트 또는 한 워드만 읽은 뒤 분기를 종료하는 것입니다. [필드 읽기](../../../code_gen.c#L243) · [필드 주소 계산](../../../code_gen.c#L565) · [VM의 LDI](../../../interpreter/interp.c#L93)
- **31 가변 인자 의미 분석과 호출 규약 불일치.** 가변 인자 분기가 배열을 포인터로 변환하지 않은 채 인자 크기를 합산합니다. 코드 생성기는 배열 주소 한 워드를 푸시하지만, `char[32]` 크기를 반영한 `POP 0, 12`로 프레임을 복구합니다. 포맷 주소와 배열 주소 두 워드인 호출에는 다른 성공 사례와 같은 `POP 0, 5`가 필요합니다. 같은 경로가 `scanf`와 `printf` 호출에 모두 적용됩니다. 수정 후보는 가변 인자의 크기를 계산하기 전에 기존 배열→포인터 변환을 적용하는 것입니다. [가변 인자 분석](../../../semantic.c#L423) · [포인터 변환](../../../semantic.c#L927) · [호출 코드 생성](../../../code_gen.c#L229)

음성 입력은 모두 컴파일러 종료 코드 1과 예상 진단을 확인했습니다. 33은 세미콜론 누락으로 3행에서 구문 오류가 났고, 34는 2행에서 미선언 식별자를 검출했습니다. 35는 2행의 잘못된 `break`를 의미 분석기가 거부했습니다. [33 로그](artifacts/33_missing_semicolon/compile.log) · [34 로그](artifacts/34_undeclared/compile.log) · [35 로그](artifacts/35_invalid_break/compile.log)

## 재현

`w15/`에서 빌드된 `parser`와 `interpreter/a.out`으로 실행합니다. 실행기는 기본으로 새 임시 디렉터리를 만들고 경로를 출력합니다. 각 케이스의 로그에 실제 컴파일·VM 명령이 기록되며, 필요한 표준 입력은 [inputs](inputs/)의 파일에서 전달합니다. 케이스별 프로세스 제한은 5초이고, 부동소수점 허용 오차는 절대값 `1e-5`입니다.

새 디렉터리에서 35개를 다시 실행해 결과표와 생성된 ASM 32개가 바이트 단위로 동일한 것을 확인했습니다.

```sh
python3 tests/ch9/suite/run.py
python3 tests/ch9/suite/run.py --case 23_switch --case 25_initializer_local \
    --case 26_initializer_global --case 27_struct_fields --case 31_scanf_string
```
