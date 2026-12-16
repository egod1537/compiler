# 최종 과제 테스트 실행·캡처

빌드 기준 커밋은 `ca09c47493c186975c57de8447427dbe1599c7ae`이다. macOS arm64에서 Apple Clang과 새로 빌드한 parser·VM으로 실행했다.
기존 83건과 최신 원격 w15 커밋에서 추가된 종합 36~51번 16건을 실행해 **99 PASS, 0 FAIL, 0 미실행**을 기록했다.
PNG는 전체 **235장**, 최종 99건의 실행 캡처는 **169장**이다.

| 실행군 | 실행 | 캡처 완료 케이스 | PASS | FAIL | PNG |
| --- | ---: | ---: | ---: | ---: | ---: |
| 9장 기본 종합 | 50 | 50 | 50 | 0 | 92 |
| 초기화 | 12 | 12 | 12 | 0 | 21 |
| STX 제거 | 12 | 12 | 12 | 0 | 28 |
| switch 미지원·반복문 | 6 | 6 | 6 | 0 | 9 |
| 스모크·VM 피연산자 | 19 | 19 | 19 | 0 | 19 |

C 정상 실행 72건, C 기대 오류 10건, 수동 ASM 17건이다. 수동 ASM은 정상 9건, 기대 피연산자 오류 8건이다.
스모크의 기본·지정 출력은 별도 실행했다. 종합 23번과 과거 정상 switch 테스트는 최종 집계에서 제외했다.
원격 커밋 ca09c47은 종합 입력 16개만 추가했으며 컴파일러·VM 소스와 기존 83건의 기대값은 같다. 새 커밋으로 클린 빌드하고 99건을 모두 다시 실행했다.
재귀 타입·CH6·CH7·CLI는 이번 범위 밖이며 기존 최종 검증 기록을 보존했다.
시범과 같은 입력을 새 클린 빌드에서 실행해 실캡처했다. 이전 Google Docs 시범 탭은 보존했다.

## 빌드와 검증

- 컴파일러와 VM 클린 빌드 성공. 기존 Bison 충돌 및 C 원형·형식 관련 경고를 포함해 `warning:` 진단 259건을 [빌드 로그](build/build.log)에 보존했다.
- 피연산자 a=0과 1의 ASM 차이 및 실행 구간 4쌍을 [별도 비교](smoke_vm/equivalence/comparison.log)에 기록했다.
- [생성 ASM 검사](scan.log)에서 생성 ASM 75개, STX 0건, STX 0,1 0건.
- [manifest.tsv](manifest.tsv)에 명령 로그, 입력, 기대값, 실제 출력·종료 코드, 이미지 경로·크기를 연결했다. TSV의 탭·줄바꿈·역슬래시는 이스케이프했다.
- 실제 macOS Terminal 창에서 자동 실행기가 기록한 명령과 출력이 표시된 화면을 macOS `screencapture`로 찍었다. 경로는 화면에서 변수로 줄였으며 전체 명령은 각 로그에 있다. PNG마다 디코딩, 크기, OCR 및 실제 글자 픽셀을 대조해 제목, 실행 내용, 판정 표기와 잘림 여부를 [검토](visual_review.tsv)했다.
- 현재 테스트를 처음 집계할 때 Clang 진단의 따옴표와 switch 기준 실행의 반환값 20 때문에 비교 규칙에서 5건을 오분류했다. [첫 비교 결과](build/comparison_corrections.log)를 보존하고 러너만 고친 뒤 같은 클린 빌드에서 해당 케이스를 재실행했다.

## 기준 실행과의 차이

- [suite/20_float](suite/20_float/result.txt) Clang 출력 '3.750000', VM 출력 '3.750000'. 종료 코드 Clang 0, VM 0. 원문 일치, 수치 비교 절대 오차 1e-5 적용.
- [suite/21_cast_sizeof](suite/21_cast_sizeof/result.txt) Clang 출력 '3,4', VM 출력 '3,4'. 종료 코드 Clang 0, VM 0. 호스트의 sizeof(int)는 size_t이며 %d와 타입이 다르므로 호스트 출력은 참고용이다. VM 기대값은 3,4이다.
- [suite/29_scanf_float](suite/29_scanf_float/result.txt) Clang 출력 '2.500000', VM 출력 '2.500000'. 종료 코드 Clang 0, VM 0. 원문 일치, 수치 비교 절대 오차 1e-5 적용.
- [initializers/02_local_float](initializers/02_local_float/result.txt) Clang 출력 '3.750000', VM 출력 '3.750000'. 종료 코드 Clang 0, VM 0. 원문 일치, 수치 비교 절대 오차 1e-5 적용.
- [initializers/07_global_constants](initializers/07_global_constants/result.txt) Clang 출력 '12,Z,4,3,8,14', VM 출력 '12,Z,4,3,4,14'. 종료 코드 Clang 0, VM 0. 호스트의 sizeof(3.75)는 double 크기 8이고 VM의 실수 워드는 4바이트다.
- 표준 C에서 실행되는 switch, 문자열 배열 초기화 및 구조체 통째 대입은 교육용 컴파일러의 기존 미지원 진단으로 별도 판정했다. switch 기준 프로그램이 반환하는 20은 입력에 명시된 값이다.
- 구문 오류, 미선언 변수, 반복문·switch 문맥 오류는 Clang과 제작 컴파일러의 진단 유형 및 비정상 종료를 함께 확인했다. C 음성 입력의 부분 ASM은 있을 때만 보존했고 VM에서 실행하지 않았다.
- 수동 ASM에는 역사적인 STX 입력이 포함된다. 생성 ASM 검사에서는 수동 입력을 제외했다.

## 과거 오류 기록

[역사적 결과표](historical/results.tsv)에 재빌드·실행 기록 35개를 정리했다. 이 기록은 최종 99건에 포함하지 않는다.
구문·의미 음성 입력의 기대 진단, 인터프리터 빌드 경로와 호환성, 포인터 변환 빌드 오류, STO·정상 종료, 구조체 코드 생성, 문자열 입력, 초기화, 후위 증감과 STX 변경을 커밋별로 비교했다.
커밋에 없는 switch char 중간 구현은 원본 로그·ASM으로 보존했다. 기록된 바이너리를 대체하지 않고, 과거 정상 switch 버전의 VM에서 보존 ASM을 재실행했다. switch 구현은 과거 검증 항목이다.

| 사례 | 수정 전 관측 | 수정 후 관측 |
| --- | --- | --- |
| 인터프리터 빌드 | 상위 디렉터리에서 입력 경로 오류. 4ce0e8d 호환성 오류 13건, fcc80bd 4건 | 올바른 경로에서 b17c5fa 빌드 종료 0 |
| 코드 생성기 포인터 변환 | 51585d4 오류 8건 | 5c88426 오류 0건 |
| STO 스모크·종료 상태 | a1dd120에서 출력 직후 PC 14의 피연산자 오류와 종료 1. 88e6b94에서 종료 14 | 9496329에서 result=42, 종료 0 |
| 구조체 및 문자열 입력 | 197d2c5 구조체 미구현 진단. 문자열은 빈 출력 | 8dd88ff에서 7, hello |
| 지역·전역 초기화 | 8dd88ff에서 두 값 모두 0 | e16cc2b에서 각각 10, 8 |
| 후위 증감과 STX | 1c36fb4에서 10,30,4,10,21,30,39. 연쇄 대입의 ASM에 STX 4건 | 9db2bf5에서 10,20,2,11,19,30,40, 연쇄 대입 ASM STX 0건 |
| 과거 switch char 상수·선택식 | 원본 중간 ASM 재실행에서 832000, 256,90, 90,11,layout | 1c36fb4에서 48000, 256,20, 20,11,layout |

## 재현

다음은 저장소 루트에서 새 격리 빌드와 결과를 여는 예다. `--window`에는 실행 중인 macOS Terminal 창의 ID를 넣는다. 창을 지정하지 않으면 로그만 기록한다.

```sh
scratch=$(mktemp -d)
git worktree add --detach "$scratch/source" ca09c47493c186975c57de8447427dbe1599c7ae
python3 -B w15/tests/ch9/report_screenshots/run.py --tree "$scratch/source/w15" --output "$scratch/report" --window <Terminal-window-id>
```

과거 검증은 `historical.py --worktrees`에 사용한 SHA별 격리 작업 트리의 상위 경로를 넘긴다. 캡처 PNG의 OCR 도구는 `inspect.swift`, 결과표 및 파일 검증은 `assemble.py`에 있다.
