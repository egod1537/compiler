# 종합 테스트 50개 확장

기존 34개(정상 31개, 기대 오류 3개)를 유지하고 독립적인 정상 C 프로그램 16개를 추가했다. 과거 switch 테스트(23_switch)는 기존과 같이 기본 실행에서 제외한다.

- 산술/대입: 우선순위, 연쇄 대입, 부호 있는 나눗셈
- 제어문: 중첩 if/else, 중첩 반복문, 반복 횟수 경계
- 함수: 중첩 호출, 피보나치 재귀, 지역 변수 이름 가리기
- 배열/포인터: 배열 매개변수, 포인터 교환, 행렬 대각합
- 구조체: 구조체 배열
- 기초 알고리즘: GCD, 단순 소수 판별, 버블 정렬

실제 검증: 종합 50/50(정상 47개, 기대 오류 3개), 추가 16개 모두 GCC 기준 출력 및 고정 기대값과 일치. 컴파일러 및 인터프리터 소스는 수정하지 않았다.

[전체 결과](results.tsv) | [추가 테스트 표준 C 비교](reference.tsv)

## 재현
w15/에서 기존 빌드 절차를 수행하고 python3 tests/ch9/suite/run.py 를 실행한다. 이번 검증 환경에는 bison/flex가 없어 저장소에 포함된 y.tab.c, y.tab.h, lex.yy.c를 사용하여 아래와 같이 직접 컴파일했다. 기존 타입 관련 GCC 진단은 소스를 변경하지 않고 경고로 유지했다.

```sh
cc -D_POSIX_C_SOURCE=200809L -I. -std=c11 -O0 -g -Wno-error=incompatible-pointer-types -Wno-error=int-conversion -Wno-error=implicit-function-declaration -o parser y.tab.c lex.yy.c support.c print.c semantic.c print_sem.c main.c code_gen.c
(cd interpreter && cc -D_POSIX_C_SOURCE=200809L -I. -std=gnu11 -O0 -g -Wno-error=incompatible-pointer-types -Wno-error=int-conversion -Wno-error=implicit-function-declaration -o a.out y.tab.c lex.yy.c interp.c lib.c)
python3 tests/ch9/suite/run.py
```

GCC 비교용 테스트는 원본 변경 없이 cc -std=c11 -include stdio.h 로 컴파일하고 실행하여 표준 출력 및 종료 상태를 확인했다.
