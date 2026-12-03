# 건파리 개선 작업 기록 — 2026-12-03

게임 동작을 유지하면서 코드의 역할과 렌더 순서를 읽기 쉽게 정리했다. 기술 블로그가 아닌 개발 기록이며, 세부 내용은 [노션 개선 작업 기록](https://app.notion.com/p/42b4bccaf9eb801a910de89a909879e7)에 남겼다.

## 1. 렌더 구조와 디버그 화면

자체 클래스와 파일 이름, 셰이더 패스 이름을 정리했다. 텍스처 생성, 출력 그룹 구성, 렌더 단계 실행을 구분했다. Distortion과 Glow 번짐 옵션, Tab 마우스 전환, Esc 종료, ImGui 렌더 타겟 미리보기와 외부 창 이동을 연결했다. 종료 중 추가 프레임 실행과 UI 텍스처 포인터 초기화도 보완했다.

[단계 기록](https://app.notion.com/p/42b4bccaf9eb81ef95dfdae17e352a4c)

## 2. 60FPS와 카메라, 렌더 연결

메인 루프는 60FPS를 목표 상한으로 기다리고 실제 경과 시간을 전달한다. 1/60초로 갱신 시간을 잘라 버리는 처리는 제거했다. 무거운 장면에서도 60FPS를 보장한다는 의미는 아니다.

PipeLine은 CameraMatrices, BoundingSphere 파일은 SphereBounds, Model::PlayAnimation은 UpdateAnimation으로 이름을 맞췄다. RenderResourceNames에서 텍스처와 그룹 이름을 관리하고 BindFullscreenMatrices로 반복 연결을 모았다. Client Debug의 PCH 생성은 pch.cpp로 한정했다.

[단계 기록](https://app.notion.com/p/42b4bccaf9eb81fea107cae64306fe7c)

## 3. 함수 이름 통일

BeginFrame / EndFrame, LateUpdate, FindObjectInLayer / FindLastObjectInLayer, EnablePointLight / DisablePointLight, SetPointLightPosition, PlaySoundEffect, HandleInput으로 의도를 표현했다. SetPendingState로 중복 설정을 합치고 SetPlayerUIVisible(bool), SetSceneBlurEnabled(bool)로 반대 동작의 설정 함수를 통합했다.

ReadyGara는 GenerateTestNavigation과 LoadFonts로 분리했다. 테스트 내비게이션 생성 호출 자체는 기존 동작을 유지했다.

[단계 기록](https://app.notion.com/p/42b4bccaf9eb8130b627c097cdd09e39)

## 4. 매크로

BEGIN / END, USING은 C++ namespace 문법으로 바꿨다. ENGINE_API, SHOW_ERROR_MESSAGE, DISABLE_COPY, DECLARE_SINGLETON_ACCESS, DEFINE_SINGLETON_ACCESS로 이름을 정리했다. 키와 마우스 입력 매크로는 NONE / HOLD / PRESSED / RELEASED로 구분한다. 외부 라이브러리와 입력 판정 로직은 유지했다.

[단계 기록](https://app.notion.com/p/42b4bccaf9eb819a82d9d317382e862d)

## 5. 커밋과 산출물

기존 미커밋 작업과 후속 작업을 백업과 대조해 단계별 Git 인덱스로 구성했다. 현재 작업 파일은 덮어쓰지 않았다. 기존에 추적하던 엔진 DLL, import 라이브러리와 셰이더 산출물은 마지막 커밋으로 동기화한다. 신규 컴파일 셰이더, ImGui 배치 파일, 자동 생성 테스트 내비게이션은 제외한다.

[단계 기록](https://app.notion.com/p/42b4bccaf9eb815191ddd489d1e28ec9)

## 확인 범위

- 최종 Engine / Client Debug 및 Release 빌드 성공.
- Debug 실행에서 로딩 완료 확인, 정상 종료 코드 0 확인.
- 사용자가 Glow와 렌더 미리보기 화면을 확인했다.
- 각 중간 커밋을 개별 체크아웃하여 빌드한 것은 아니다.
- 전투 장면의 실제 FPS, 저프레임 이동 거리 비교와 모든 효과의 전후 화면 동일성은 미측정이다.
- Tool / Map_Tool / Class의 독립 빌드는 이번 최종 검증 범위에 포함하지 않았다.

## 빌드 순서

DX11Framework.sln에서 x64 구성을 선택하고 Engine을 먼저 빌드한다. 갱신된 Engine/Public의 헤더를 EngineSDK/Inc에, Engine.lib를 EngineSDK/Lib에, Engine.dll을 Client/Bin에 반영한 뒤 Client를 빌드한다. Debug와 Release 산출물은 혼합하지 않는다. 매크로 변경까지 검증한 로컬 기본 실행 파일은 Debug이며, Release 검증 산출물은 별도 경로에 보관했다.
