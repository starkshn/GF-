# 2026-12-07 | 기본 Toon 조명과 설정 창 통합

## 1. Toon 조명

기존 DeferredRendering의 방향광과 점광은 표면 법선과 빛 방향의 내적으로 확산광 밝기를 연속적으로 계산했다. 기존 렌더 흐름을 유지하면서 명암이 단계로 나뉘는 표현을 비교하려고, 그 계산값에만 조건문을 추가했다.

- 0.3 미만: 0.1, 0.7 미만: 0.5, 나머지: 1.0.
- g_EnableToon, toonEnabled, SetToonEnabled, IsToonEnabled는 기존 Distortion/Glow 이름과 연결 방식을 따른다.
- Renderer의 RenderLights가 설정값을 셰이더에 전달한다. PS_MAIN_LIGHT_DIRECTIONAL, PS_MAIN_LIGHT_POINT의 이름과 패스는 유지한다.
- 주변광, 반사광, 점광 거리 감쇠, 그림자, 외곽선, Glow와 화면 합성 계산은 유지한다. 최종 화면 전체를 세 색으로 만드는 방식은 아니다.
- 추가 텍스처, 렌더 타겟과 렌더 패스는 없다. 기본값은 OFF다.

커밋: 5719a0a

## 2. ImGui 창 통합

기존에는 MainApp의 Render options, RenderTargetPreview의 Render passes, LevelGamePlay의 Debug가 각각 창을 생성했다. 같은 화면에서 설정을 찾아다녀야 하므로 MainApp의 RenderImgui가 Settings 창 하나를 만들도록 모았다.

- Options: FPS 제한, 마우스 감도, Toon shading, Distortion, Glow blur.
- Render passes: 기존 단계별 렌더 텍스처 미리보기, 크기 조절과 마우스 확대.
- Gameplay: 기존 플레이어 상태와 카메라 연결 버튼. 게임플레이 레벨에서만 표시한다.

RenderTargetPreview::Draw와 LevelGamePlay::RenderImgui는 탭 내부 내용만 그린다. 별도 창 생성과 고정 위치 코드는 제거했다. Settings는 이동과 크기 변경이 가능하며 기존 multi-viewport 처리는 유지한다. Tab으로 마우스를 풀고 창 제목을 게임 화면 밖으로 끌 수 있다.

Debug 설정 UI이며 Release에 새 UI는 추가하지 않았다. 게임 루프, 60 FPS 제한, 마우스 회전 계산과 전투 로직은 이번 변경 대상이 아니다.

커밋: f2f91a6

## 검증

- 전체 솔루션 x64 Debug/Release 빌드 통과.
- 실제 전체 Effects 셰이더를 Debug/Release 플래그로 각각 컴파일하고 D3D11 WARP에서 방향광/점광, 9개 각도, 4개 거리의 72조건씩 검증했다. 총 144조건에서 Toon OFF와 변경 전 결과의 일치, ON 밝기 단계, 점광 감쇠, 반사광 유지와 ON 후 OFF 복귀를 확인했다. 비교 허용 오차는 0.00002다.
- Debug 게임플레이에서 임시 캡처로 세 탭을 확인했다. 각 화면의 활성 일반 ImGui 창은 Settings 하나였고 정상 종료 코드 0을 확인했다. 임시 캡처/자동 탭 선택 코드는 제거하고 최종 Debug/Release를 다시 빌드했다.
- 최종 Release는 40초 실행 후 같은 구성의 Engine.dll 로드와 정상 종료 코드 0을 확인했다. 창 제목만으로 전체 게임 진행까지 확인한 것으로 보지는 않는다.
- 창을 밖으로 드래그하는 사용자 입력과 모든 카메라 버튼, 전체 전투를 이번에 다시 시험한 것은 아니다. 성능 개선 수치는 측정하지 않았다.

확인 순서: Debug 실행 → Tab → Settings의 Options → Toon shading ON/OFF. 같은 위치와 빛에서 명암 단계 차이를 확인하고 Render passes의 Lighting에서 확산광과 반사광을 나란히 볼 수 있다. 미리보기 창은 넓히면 여러 열로 표시된다.

## 기본값 변경 — 2026-12-07

사용자 요청에 따라 Renderer의 toonEnabled 기본값을 ON으로 변경했다. 대응하는 EngineSDK 헤더도 함께 반영했다. 현재 API 이름은 SetActiveToon과 IsActiveToon이다. Debug Settings > Options > Toon shading에서 OFF 비교가 가능하다. 위의 OFF 기본값 설명은 최초 구현 시점의 기록이다.
