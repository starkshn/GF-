# 건파리의 큰 틀을 유지하는 정리 방향

2026-12-05. 코드 기준: D:/test/neu/GF-. 목적은 오래 지나 다시 열어도 담당 위치와 실행 순서를 빠르게 떠올리는 것이다.

## 이번에 허용한 범위

- 사용자가 승인한 함수/변수 네이밍을 선언, 정의, 호출, SDK 헤더에서 함께 변경했다.
- 네이밍 108개 파일은 이전 내용에 정해진 식별자 치환만 적용했을 때 현재 파일과 같은지 대조했다. 계산식, 분기, 자료구조는 바꾸지 않았다.
- 별도로 지적받은 Client.cpp의 시간 처리만 과거 원본의 Timer 누적 방식으로 복원했다.
- 이전 검토에서 발견한 소멸자, ResetRef, 생포인터/shared_ptr 왕복, 원형 저장소, 렌더 미리보기 구조는 변경하지 않았다. 이상해 보인다는 이유만으로 로직을 고치지 않는다.

## 현재 큰 틀과 담당 위치

```mermaid
flowchart LR
    A[Client.cpp: 메시지와 게임 루프] --> B[MainApp: 앱 시작과 프레임 실행]
    B --> C[GameInstance: 엔진 기능 접근]
    C --> D[LevelManager: 현재 Level]
    C --> E[ObjectManager: Layer 관리]
    E --> F[Layer: GameObject 묶음]
    F --> G[GameObject: 개별 동작]
    G --> H[Component: Transform, Model, Shader]
    G --> I[Renderer: 그릴 객체 등록]
    C --> I
    I --> J[RenderTargetManager와 Shader: 패스 실행]
```

위 화살표는 접근 관계다. 모두 한 줄로 차례대로 호출되는 계층이라는 뜻은 아니다.

| 위치 | 현재 책임 | 유지할 기준 |
| --- | --- | --- |
| Client.cpp | 창 생성, Windows 메시지, 실행할 프레임 결정 | 게임 동작이나 렌더 패스 로직을 넣지 않는다. |
| MainApp | 엔진/시작 씬 준비, 입력 옵션, Update/Render 연결 | 앱 차원의 시작과 종료를 확인하는 위치로 둔다. |
| GameInstance | 엔진 기능을 호출하는 공통 접근 창구 | 기존 호출 방식을 유지한다. 모든 기능을 이 클래스 안에서 구현하지 않는다. |
| LevelManager / Level | 현재 씬과 씬 구성 | 보스/게임플레이 씬의 준비 코드를 찾는 위치로 둔다. |
| ObjectManager / Layer | 레벨별 오브젝트 묶음과 순회 | 목록 관리와 오브젝트 동작을 구분한다. |
| GameObject | 캐릭터, 몬스터, 효과 등 개별 동작 | 기존 상속과 Update/LateUpdate/Render 틀을 유지한다. |
| Component | Transform, Model, Shader 등 기능 | 현재 Create/Clone 규약을 유지한다. |
| Renderer | 등록된 객체를 패스 순서로 그림 | 객체 동작 로직과 렌더 순서를 나눈다. |
| RenderTargetManager | 렌더 텍스처, 타겟 그룹, 뷰 연결 | DX11 생성/바인딩을 따라갈 수 있게 둔다. |

실제 GameInstance::UpdateEngine의 현재 순서는 다음과 같다. 이번 작업에서 순서를 바꾸지 않았다.

1. LevelManager 업데이트
2. Picking 업데이트, Height 최초 1회 업데이트
3. 입력 갱신
4. 오브젝트 PriorityUpdate
5. 카메라 행렬, 프러스텀 갱신
6. 오브젝트 Update
7. 오브젝트 LateUpdate
8. UIManager 업데이트

그리기는 MainApp::Render에서 프레임을 시작하고 GameInstance::Draw를 통해 Renderer와 Level 렌더를 실행한 뒤, 디버그 UI와 FPS를 그리고 화면을 출력한다.

## 원래 시간 처리

과거 b82a302의 Client.cpp에는 Timer_Default와 Timer_60 두 타이머가 있었다.

```cpp
fTimeAcc += pGameInst->GetTimeDelta(TEXT("Timer_Default"));
if (/*fTimeAcc > 1.f / 60.f*/1)
{
    fTimeAcc = 0.f;
    pGameInst->UpdateTimeDelta(TEXT("Timer_60"));
    pMainApp->Update(pGameInst->GetTimeDelta(TEXT("Timer_60")));
    pMainApp->Render();
}
```

시간 누적 조건이 주석 처리되고 1로 바뀌어 있어 제한 없이 실행되고 있었다. 원래의 Timer는 QueryPerformanceCounter로 이전 호출부터 지난 시간을 구한다.

이 타이머 계산을 고치거나 새 타이머를 만들 필요 없이, 다음처럼 원래 역할을 이름으로 드러낼 수 있다.

| 원래 이름 | 현재 이름 | 언제 갱신하는가 |
| --- | --- | --- |
| Timer_Default | LoopTimer | 메시지 처리 뒤, 루프를 돌 때마다 갱신하고 누적한다. |
| Timer_60 | FrameTimer | 실제 Update/Render를 실행할 때만 갱신한다. |
| fTimeAcc | elapsedTime | 마지막 프레임을 시작한 뒤 누적한 시간이다. |

## 시간 처리 방법 비교

| 방법 | 동작 | 장점 | 한계 | 이번 선택 |
| --- | --- | --- | --- | --- |
| 기존 Timer로 시간 누적 | 1/60초가 지나면 Update/Render | 원래 코드와 같고 변수/조건문만으로 읽힌다. | 대기 중에도 루프가 계속 돈다. CPU 절약용 제한이 아니며 정확히 60.000FPS를 보장하지 않는다. | 적용 |
| 누적 검사 + 짧은 Sleep | 다음 검사 전에 잠깐 CPU를 쉰다. | 원래 구조를 크게 바꾸지 않고 대기를 넣을 수 있다. | Windows가 늦게 깨우면 목표 FPS보다 낮아질 수 있다. 실제 측정이 필요하다. | 미적용 |
| 고해상도 대기 타이머 | 남은 시간만 운영체제에 대기 요청 | CPU를 쉬게 하며 목표 시각에 맞추기 유리하다. | HANDLE, 시간 단위 변환, 생성/종료 처리가 늘어난다. | 이번 요구에 따라 제거 |

모니터 동기화도 대기 방법이지만 모니터 주사율과 관련되므로, 사용자가 정한 60FPS 제한과 같은 기능으로 취급하지 않는다.

현재 Client.cpp의 실행 코드는 다음과 같다.

```cpp
gameInstance->UpdateTimeDelta(TEXT("LoopTimer"));
elapsedTime += gameInstance->GetTimeDelta(TEXT("LoopTimer"));

if (limitFrameRate && elapsedTime < 1.f / 60.f)
    continue;

elapsedTime = 0.f;
gameInstance->UpdateTimeDelta(TEXT("FrameTimer"));
app->Update(gameInstance->GetTimeDelta(TEXT("FrameTimer")));
app->Render();
```

계산이 20ms 걸리면 다음 게임 업데이트에는 실제 지난 시간을 전달한다. 고정된 16.67ms로 바꾸지 않는다. 누적값을 0으로 만드는 기본형도 원본처럼 유지했다. F8로 제한을 끄면 조건을 건너뛰고 계속 렌더링하며, FPS는 기존 표시에서 실제 실행 결과를 보여준다.

chrono, decltype, CreateWaitableTimerEx, WaitForNextFrame 함수는 Client.cpp에서 제거했다. 메시지 처리와 종료, 스마트 포인터 소유권 처리는 유지했다.

## 네이밍 기준

| 구분 | 기준 | 예 |
| --- | --- | --- |
| 클래스/파일 | 역할 명사, PascalCase | GameObject, RenderTarget, TimerManager |
| 함수 | 동사 + 대상, PascalCase | CreateComponents, BindShaderResources, SetViewport |
| 변수 | 역할 명사, camelCase | elapsedTime, mouseSensitivity, gameInstance |
| bool | 상태나 동작이 읽히는 이름 | settingsMode, gameInputEnabled, limitFrameRate |
| API/기술 이름 | 외부에서 정한 표기는 유지 | Texture2D, RTV, SRV, HRESULT, PS_MAIN, VS_MAIN |
| 템플릿 | 이미 합의한 공통 생성 위치에 한정 | CreateComponent 내부. 개별 게임 루프에 새 범용 기법을 넣지 않는다. |

변경한 주요 이름:

| 변경 전 | 변경 후 |
| --- | --- |
| Ready_Components | CreateComponents |
| Bind_ShaderResources | BindShaderResources |
| Ready_SwapChain | CreateSwapChain |
| Ready_BackBufferRenderTargetView | CreateBackBufferView |
| Ready_DepthStencilView / CreateDepthStencilBuffer | CreateDepthStencilTexture |
| Ready_Timer / Update_Timer | Initialize / Update |
| Get_TimeDelta | GetTimeDelta |
| Update_InputDev | Update |
| SetUpViewPort | SetViewport |
| CopyRTResource | CopyRenderTexture |
| Update_Bouding_Box / Render_Bounding_Box | UpdateBounds / DrawBounds |
| g_bSettingsMode / g_bGameInputEnabled | settingsMode / gameInputEnabled |
| g_limitFrameRate / g_mouseSensitivity | limitFrameRate / mouseSensitivity |

이름이 생성이라고 해서 새 생성 방식으로 바꾼 것은 아니다. 현재 원형에서 Clone하던 함수는 그 동작을 그대로 수행한다. CreateDepthStencilTexture의 두 오버로드도 이번에는 합치지 않았다.

## 구조를 정리하는 세 가지 수준

1. **이름과 표시만 정리**: 선언과 호출을 같은 이름으로 통일한다. 계산, 실행 순서, 소유권은 유지한다. 가장 먼저 적용한다.
2. **현재 클래스 안에서 역할별로 정리**: 필요성이 확인되면 함수 배치와 짧은 설명을 정리한다. 단순히 함수 이름 뒤로 복잡한 구현을 숨기는 작업은 하지 않는다. 새 Manager나 범용 프레임워크는 추가하지 않는다.
3. **새 아키텍처로 재설계**: ECS, 범용 작업 그래프, 새 생성 시스템 등으로 전환한다. 현재 목표에는 맞지 않으므로 진행하지 않는다.

추천은 1번을 기본으로 하고, 사용자가 읽다가 막히는 구체적인 곳만 2번으로 정리하는 것이다. 학원에서 사용한 큰 틀을 유지한다.

## 이후 변경 규약

- 이름 변경, 코드 배치, 실제 동작 변경을 서로 다른 작업으로 구분한다.
- 기존 동작이 이상해 보여도 임의로 고치지 않는다. 발견한 문제와 근거를 먼저 설명한다.
- 시간 처리처럼 사용자가 지목한 기능의 단순화는 적용 전에 달라지는 동작과 한계를 설명한다.
- 사용자가 직접 읽고 기억할 수 있는 기본 변수, if, for, 명시적인 호출을 우선한다.
- 이미 합의한 ComPtr/스마트 포인터, 로딩 동기화, 필요한 검증은 유지한다.
- 프로그램 실행 중 불필요한 상태 로그를 새로 넣지 않는다. 별도 프로파일링이 필요하면 범위와 제거 여부를 구분한다.
- 설명 목적의 비교 원본은 요청한 region에만 남긴다. 모든 함수에 이전 코드를 복제해 쌓지 않는다.
- 외부 라이브러리, shader 진입점과 그래픽 계산식을 이름 정리와 섞어 변경하지 않는다.

## 검증 기록

- 이름 변경 108개 파일의 식별자 외 변경 없음 대조 완료.
- 네이밍 단계 Debug 전체 솔루션 빌드 통과.
- 최종 Debug/Release 전체 솔루션 빌드 통과. Timer/GraphicDevice의 엔진 공개 헤더와 SDK 복사본 해시 일치를 확인했다.
- Debug 최초 12초 대기 테스트는 로딩 중 종료 대기 15초를 넘겨 테스트 프로세스를 정리했다. 40초 로딩 대기로 재확인한 실행에서는 게임플레이 창 제목을 확인했고 종료 코드 0으로 끝났다. 이 결과만으로 최초 지연의 원인을 단정하지 않는다.
- Release는 12초 실행 후 정상 종료 코드 0을 확인했다.
- 새 방식의 FPS/CPU 비교 계측은 수행하지 않았다. 이전 고해상도 타이머의 59.4FPS 수치를 이번 누적 방식의 측정값으로 재사용하지 않는다.
