# 교수님 요구사항 충족표

| 요구사항 | 검증 결과 | 근거 |
| --- | --- | --- |
| 컴파일러·인터프리터 클린 빌드 | 컴파일러 `make clean`·`make`와 인터프리터 `yacc`·`lex`·`cc`가 모두 `0`으로 종료했습니다. 실행 테스트에는 이번에 빌드한 VM을 사용했습니다. | [빌드 로그](build.log) |
| 기본 CLI와 시멘틱 AST 계약 | `make test` 종료 코드 `0`. CH6 47/47, CH7 48/48. 재귀 포인터의 `--semantic-only` 출력에서 시멘틱 AST와 방문 완료 표시를 확인했습니다. 시멘틱 전용 실행에서 ASM은 생성되지 않았습니다. 기본 `a.asm` 및 `-o` 경로도 컴파일러·VM 종료 코드 `0`과 `result=42`를 확인했습니다. | [시멘틱 실행 로그](semantic/test.log) · [재귀 AST](cli/compile.log) · [기본 출력](vm/default_output/vm.log) · [지정 출력](vm/explicit_output/vm.log) |
| `switch`, `case`, `default` 미지원 | 세 문법 모두 명시적 미지원 진단으로 종료 코드 `1`, ASM 미생성. 중첩 반복문과 break·continue가 포함된 검증 6/6 통과. | [결과표](ch9/switch_removal/results.tsv) |
| 문장 함수에서 switch 전용 인자 제거 | `sem_statement*` 선언·정의·호출의 인자 수는 5개, `gen_statement*`는 3개입니다. 이전 switch 전용 인자·테이블·도우미 토큰을 확인하는 정적 검사도 통과했습니다. | [정적 검사 로그](scan.log) |
| `STX 0, 1` 및 `STX` 생성 금지 | 이번 실행의 신규 ASM 66개에서 모두 0건. STX 제거 C 회귀 12/12 통과. VM의 기존 수동 ASM은 입력으로 실행했습니다. | [전수 검사](scan.log) · [회귀 결과](ch9/stx_removal/results.tsv) |
| `sem_A_TYPE()` 재귀 처리 | 자기·상호 포인터, 정상 크기 및 재귀 함수 실행을 확인했습니다. 값 또는 배열 배치의 잘못된 순환에서 명시적 오류와 종료 코드 `1`을 확인했습니다. 12/12 통과. | [재귀 타입 결과](ch9/type_recursion/results.tsv) |
| 회귀와 제출 제외 범위 | 실행 191개 통과, 실패 0개. 제외 18개는 CH7 TC31, CH9 23번, 과거 switch 전용 16개입니다. 기존 입력·기대값·실행 결과를 보존했습니다. | [최종 요약](SUMMARY.md) · [제외 근거가 포함된 결과표](results.tsv) |

## CLI 계약 호환과 남은 범위

기존 러너는 파일 인자 없이 표준 입력으로 C 소스를 전달했고, 코드 생성 CLI는 파일 경로를 요구했습니다. `--semantic-only`와 파일 경로를 사용하도록 연결하고, 시멘틱 AST가 독립적으로 타입 방문 상태를 관리하도록 했습니다. 중간 검증에서 TC34만 기존 진단 문자열일치를 요구했습니다. 최종 진단에 `case label is not supported`와 기존의 `case label not within a switch statement`를 함께 남겨 원래 기대값을 충족했습니다. [중간 검증 원문](contract_probe.log) · [최종 TC34 원문](semantic/test.log)

최종 생성 ASM 66개는 시멘틱 전용 모드를 추가하기 전의 통합 결과와 바이트 단위로 일치했습니다. [이전 통합 실행](../ch9/type_recursion/generated/) · [최종 결과표](results.tsv)

컴파일러 빌드의 경고 진단 219건에는 Bison의 dangling-else 충돌 1건과 C 컴파일러의 구식 함수 선언, 포인터 타입, 미사용 변수 경고 등이 있습니다. VM 빌드의 경고 진단 40건에는 구식 함수 선언, 포인터 타입 및 형식 문자열 경고가 있습니다. 두 빌드의 컴파일·링크 오류는 0건입니다. [전체 경고 원문](build.log)

문자열을 이용한 배열 초기화, 공용체 초기화, 집합체 통째 복사와 switch-case는 현재 미지원 범위입니다. CH7의 일반 시프트 및 콤마 식 테스트는 시멘틱 AST를 검증합니다. 이 식의 일반 런타임 코드 생성은 현재 구현 범위에 포함되지 않습니다. enum·전역 초기화의 정수 상수식 처리는 별도의 경로입니다. [초기화 검증](ch9/initializers/results.tsv) · [집합체 진단](ch9/stx_removal/12_aggregate_diagnostic/compile.log) · [식 코드 생성](../../code_gen.c)
