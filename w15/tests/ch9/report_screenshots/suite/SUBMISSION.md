# 제출용 9장 종합 테스트 캡처

`7a4b512fed0f179367bfb1238eab531fae5af75c`에서 격리된 작업 트리를 클린 빌드하고 활성 종합 테스트 50건을 다시 실행했다. `expected.json`의 01~51번 중 `23_switch`를 제외한 정상 프로그램 47건과 기대 오류 3건이다. 36~51번 추가 테스트 16건을 포함해 **50 PASS, 0 FAIL, 0 미실행**을 확인했다.

| 캡처 상태 | 테스트 수 |
| --- | ---: |
| 승인된 시범 원본 재사용 | 1 |
| 이전 종합 실캡처 재사용 | 49 |
| 새로 촬영 | 0 |
| 누락 | 0 |
| 전체 | 50 |

실캡처는 **92장**이다. [제출용 manifest](manifest.tsv)는 테스트마다 이미지 전체 경로·크기·SHA-256, 기준 실행과 VM의 실제 출력·종료 코드, 기대값, 판정, 한국어 설명 및 원본 로그를 연결한다. 경로는 `w15/` 기준이다. [01_arithmetic 승인본](../../../final/screenshots/01_arithmetic-macos.png)은 Google Docs 시범에 쓰인 502×824 맥 Terminal 원본이다.

새 실행의 입력, 실행 상태 및 ASM 바이트를 기존 기록과 비교했다. 전체 정상 케이스의 ASM 47개에서 `STX`와 `STX 0,1`은 0건이다. 기대 오류 3건은 기존 진단을 출력하고 비정상 종료했으며 ASM을 생성하지 않았다. 네 scanf 테스트는 저장된 stdin을 Clang과 VM에 각각 전달했다.

- 실수는 기존 절대 오차 `1e-5` 기준을 사용했다. 실수 테스트의 Clang·VM 원문과 고정 기대값은 manifest에 따로 표시했다.
- `21_cast_sizeof`의 Clang은 `size_t`에 `%d`를 사용했다는 진단을 냈다. 관측 출력은 보존했으며 `3,4`라는 VM 기대값을 판정에 사용했다.
- 빌드와 과거 오류, 초기화·STX·VM 회귀 증거는 [전체 실행 기록](../SUMMARY.md)에 있다. 제출용 50건은 해당 실행들을 중복 집계하지 않는다.

## 재현

저장소 루트에서 격리 작업 트리를 만들고, 이 브랜치의 검증 스크립트에 격리 트리의 `w15` 경로를 넘긴다. 새 빌드 및 모든 실행의 원본 로그는 지정한 작업 경로에 저장된다. [이번 재실행 명령과 종료 코드](recheck.log)

```sh
scratch=$(mktemp -d)
git worktree add --detach "$scratch/source" HEAD
python3 -B w15/tests/ch9/report_screenshots/submission.py \
  --tree "$scratch/source/w15" --work "$scratch/recheck"
```
