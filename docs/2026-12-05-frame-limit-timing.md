# 2026-12-05 | 60FPS 제한 대기 시간 수정

## 현상과 목적
사용자 화면에서 약 35.9FPS가 표시됐다. 이전에 요청한 60FPS 제한을 유지하면서, 실제 처리 성능을 확인할 때 제한을 해제할 수 있도록 한다.

## 원인 확인
기존 루프는 sleep_until로 다음 프레임까지 기다린 뒤, 깨어난 시점에 다시 1/60초를 더했다. 측정에서는 대기만 평균 28.403ms를 차지했다. 업데이트와 Render/Present 호출은 합계 약 2.424ms였다. 늦게 깨어난 만큼 다음 목표 시각도 밀리는 구조였다.

같은 현재 코드에서 대기만 생략하자 354.3FPS가 측정됐다. 이번 35FPS 현상의 주원인은 프레임 제한 대기였으며, 이 측정으로 스마트 포인터 전환 전후 성능까지 비교한 것은 아니다.

## 변경
- Client/Default/Client.cpp: 고해상도 Win32 waitable timer로 남은 시간을 기다린다. 목표 시각은 이전 목표에 1/60초를 더해 유지하고, 한 프레임 이상 뒤처지면 현재 시점으로 재설정한다.
- 타이머 HANDLE은 unique_ptr와 CloseHandle로 정리한다. 고해상도 타이머를 만들지 못하면 일반 타이머, 생성 또는 설정 실패 시 기존 sleep_until로 대체한다.
- Client/Private/MainApp.cpp, Client/Public/MainApp.h, Client/Public/GameControls.h: 기본 60FPS 제한을 유지하고 F8로 전환한다. Debug 옵션에는 Limit to 60 FPS 체크박스를 추가한다.
- FPS 옆에 60 FPS limit 또는 Unlimited를 표시한다. 기존 렌더 효과나 몬스터 처리를 끄지 않았다.

## 동일 조건 측정
Debug x64, 1280 x 720, 같은 시작 장면과 렌더 설정, 숨김 창으로 새로 실행했다. 게임플레이 진입 후 첫 프레임을 제외한 360프레임을 측정했다.

| 방식 | 평균 대기 ms | Update ms | Render/Present ms | 전체 프레임 ms | FPS |
| --- | ---: | ---: | ---: | ---: | ---: |
| 기존 60FPS 제한 | 28.403 | 1.079 | 1.345 | 31.415 | 31.8 |
| 현재 코드에서 제한만 해제 | 0.000 | 0.848 | 1.823 | 2.822 | 354.3 |
| 수정한 60FPS 제한 | 13.893 | 1.046 | 1.685 | 16.833 | 59.4 |

전체 프레임 시간에는 메시지 처리 등도 포함된다. Render/Present는 CPU에서 호출 전후를 잰 경과 시간이며 GPU 전용 계측값이 아니다. 사용자 스크린샷과 정확히 같은 카메라 위치의 측정이나 전투 전체 성능 보장은 아니다.

## 확인
- 최종 Debug/Release 전체 솔루션 빌드 통과.
- 임시 계측 코드와 환경 변수 분기는 제거했다.
- F8은 Debug/Release 공통, 체크박스는 Debug에서 제공한다.


## 제한 없는 기본 코드와 표시 비교
- Client.cpp에 OriginalLoopWithoutFrameLimit region을 추가하고 대기 없는 Update/Render 기본 코드를 주석으로 보존했다. 실제 실행 코드는 바로 아래 FrameLoopWithOptional60FpsLimit region에 있다.
- F8로 제한을 해제하면 Unlimited와 실제 측정 FPS를 표시한다. 제한 중 무제한 FPS를 추정하는 방식은 사용하지 않는다.
- 모드를 변경하면 기존 평균 집계를 지우고 Measuring 상태를 거쳐 0.5초간 새 모드에서 측정한다. 전환 순간의 서로 다른 모드 프레임이 평균에 섞이지 않도록 한다.
- Debug/Release 전체 솔루션 빌드 통과. 이 추가 변경에서 실행 화면 재촬영이나 새 성능 비교는 수행하지 않았다.

## 게임 루프 읽기 단순화
- 루프에서 타이머 생성과 Windows API 처리를 제거하고, 제한이 켜져 있으면 WaitForNextFrame(60)을 호출하도록 정리했다. 아래에는 기존 Update/Render만 남긴다.
- 제한 없는 주석 원본은 FrameLimitOff, 현재 실행 코드는 FrameLimit60 region에 둔다.
- 같은 파일의 함수 하나에서 남은 시간 대기와 다음 목표 시각을 관리한다. 별도 클래스나 프레임워크는 추가하지 않는다.
- 긴 중첩 duration_cast 대신 남은 초를 구하고 Windows 타이머의 초당 10,000,000 단위로 변환한다. 고해상도 대기와 실패 시 대체 경로, HANDLE 자동 정리는 유지한다.
- F8, Debug 체크박스, 무제한 실제 FPS 표시는 유지했다. Debug/Release 전체 솔루션 빌드 통과. 이 변경에서 새 FPS 수치를 측정하지 않았다.

## 원래 Timer 누적 방식으로 복원
사용자 요청에 따라 고해상도 대기 함수와 chrono/decltype을 제거했다. 원본 b82a302의 Timer_Default/Timer_60 구조를 LoopTimer/FrameTimer라는 역할 이름으로 사용한다. 1/60초가 지났는지만 확인하고 실제 경과 시간으로 Update/Render를 실행한다. 이 기본형은 대기 중 CPU를 쉬게 하지 않는다. 앞 절의 고해상도 대기 방식 측정치는 현재 방식의 측정치가 아니다. 구조 및 선택 이유는 2026-12-05-simple-structure-and-timing.md에 기록했다.
