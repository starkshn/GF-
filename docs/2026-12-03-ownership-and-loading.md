# 건파이어 리본: 생성, 참조, 종료 구조

2026-12-03 현재 소스 기준. 4번 소유권 구조는 분석만 했으며 아직 변경하지 않았다.

## 1. 실제 게임 오브젝트는 어디에 있는가

```mermaid
flowchart LR
    GI[GameInstance] --> PM[PrototypeManager]
    GI --> OM[ObjectManager]
    PM --> P[등록된 원형]
    P -->|Clone| O[게임 오브젝트]
    OM --> L[레벨별 Layer]
    L -->|목록에 보관| O
    O --> C[컴포넌트 목록]
    C --> M[Model / Shader / Collider]
```

원형은 새 오브젝트를 만드는 기준이다. 화면에서 움직이는 복제본은 ObjectManager의 Layer 목록에 들어간다. PrototypeManager가 복제본까지 계속 보관하는 구조는 아니다.

Layer는 목록에서 오브젝트를 꺼내 Update와 LateUpdate를 호출한다. 레벨 정리 시에는 그 목록을 순회하며 Release한다. 원형의 보관과 실행 중인 복제본의 보관은 서로 다른 책임이다.

## 2. Renderer에도 같은 오브젝트가 들어가는 이유

```mermaid
flowchart LR
    L[Layer] -->|실행 목록에 보관| O[같은 오브젝트]
    O -->|LateUpdate에서 등록| Q[Renderer의 그릴 목록]
    Q -->|등록 시 AddRef| O
    Q --> R[Render 호출]
    R --> E[Release 후 그릴 목록 비우기]
```

Renderer는 새 오브젝트를 복제하지 않는다. 이미 존재하는 오브젝트의 포인터를 받아 이번 프레임에 그릴 때까지 참조를 하나 더 잡는다. 렌더링이 끝나면 그 참조를 내려놓는다.

따라서 “Layer에 있으니 Renderer의 AddRef는 필요 없다”라고 바로 삭제하면 안 된다. Layer에서 제거된 오브젝트가 아직 렌더 목록에 남아 있는 경우의 수명을 확인해야 한다.

## 3. 현재 참조 카운트는 0에서 시작한다

```mermaid
flowchart LR
    A[생성: 0] -->|추가 보관 AddRef| B[1]
    B -->|추가 보관 해제 Release| C[0: 아직 살아 있음]
    C -->|마지막 Release| D[Free 후 delete]
```

이 프로젝트의 Base는 카운트가 이미 0인 상태에서 Release를 호출해야 삭제한다. 1에서 0으로 내려가는 호출에서는 삭제하지 않는다. 일반적인 COM 객체의 참조 카운트와 같은 숫자로 해석하면 안 된다.

SafeRelease도 Release 반환값이 0일 때만 전달받은 포인터를 nullptr로 바꾼다. 참조를 하나 내려놓았지만 포인터 값은 남는 경우가 있으므로, “포인터가 남아 있으니 아직 내가 소유한다”고 판단해서도 안 된다.

## 4. 컴포넌트는 목록과 멤버에서 같은 주소를 사용한다

```mermaid
flowchart LR
    P[컴포넌트 원형] -->|Clone| C[컴포넌트 하나]
    G[GameObject] --> A[components 목록]
    A -->|생성 시 참조 보관| C
    G --> B[shaderCom 등 멤버]
    B -->|AddComponent에서 AddRef| C
```

AddComponent는 복제한 컴포넌트를 목록에 넣고, 호출자가 빠르게 사용할 멤버 포인터에도 같은 주소를 전달한다. 이때 추가 AddRef를 한다. 목록과 멤버 각각의 Release를 짝지어 살펴봐야 한다.

**Transform은 별도 확인이 필요하다.** GameObject::Initialize는 직접 생성한 Transform을 멤버와 목록에 넣지만 이 경로에는 추가 AddRef가 없다. 반면 GameObject::Free에서는 멤버와 목록 양쪽에 Release가 있다. 일반 AddComponent 경로와 맞지 않는 부분이며, 다른 외부 참조가 없는 경우 중복 해제 접근으로 이어질 수 있다. 해당 종료 경로를 실행해 재현한 결과는 아직 없다.

## 5. 렌더 텍스처도 그룹에서 같은 대상을 참조한다

```mermaid
flowchart LR
    M[RenderTargetManager] --> D[이름별 RenderTarget 목록]
    M --> G[렌더 타겟 그룹]
    D --> T[RenderTarget 하나]
    G -->|추가 AddRef| T
    T --> TEX[Texture2D]
    T --> RTV[RTV]
    T --> SRV[SRV]
```

그룹에 넣을 때 텍스처를 한 장 더 만들지 않는다. 같은 RenderTarget을 그룹에서도 참조한다. Manager::Free는 이름별 목록과 그룹에서 잡은 참조를 각각 해제한다. Texture2D, RTV, SRV는 RenderTarget 내부에서 따로 보관하는 Direct3D COM 객체다.

## 6. GameInstance로 돌아가는 참조가 있다

```mermaid
flowchart LR
    G[GameInstance] -->|생성하고 보관| R[Renderer]
    G -->|생성하고 보관| O[ObjectManager]
    G -->|생성하고 보관| L[LevelManager]
    G -->|생성하고 보관| U[UIManager]
    R -->|AddRef| G
    O -->|AddRef| G
    L -->|AddRef| G
    U -->|AddRef| G
```

GameObject, Component, Loader도 GameInstance를 AddRef한다. GameInstance의 Release 한 번만으로 전체가 자연스럽게 정리되는 단순한 트리는 아니다.

현재 ReleaseEngine은 GameInstance::Free를 직접 호출한 다음 DestroyInstance를 호출한다. 직접 정리하는 경로와 참조 카운트로 삭제하는 경로가 함께 있다. 현재 게임 종료가 항상 중복 해제된다고 확정한 것은 아니지만, 종료를 이해하고 검증하기 어렵게 하는 구조다.

## 7. 현재 종료 순서에서 확인할 부분

```mermaid
flowchart LR
    A[MainApp 종료] --> B[ReleaseEngine]
    B --> C[GameInstance::Free 직접 호출]
    C --> D[Renderer]
    D --> E[ObjectManager]
    E --> F[PrototypeManager]
    F --> G[LevelManager]
    G --> H[현재 Level]
    H -->|로딩 레벨이면| I[Loader: 작업 스레드 대기]
```

그림은 관련 순서만 추린 것이다. 실제 함수에는 입력, 타이머, 그래픽 장치 등 다른 정리도 있다.

| 현재 코드에서 확인한 점 | 확인 또는 개선이 필요한 이유 |
| --- | --- |
| GameInstance::Free에 RenderTargetManager, UIManager 해제가 없음 | 생성한 관리자를 종료 경로에서 정리하지 않는다. |
| UIManager는 패널/요소를 AddRef하지만 Free의 정리 일부가 주석 처리됨 | 보관한 참조를 어디에서 반환하는지 대조해야 한다. 주석을 무작정 해제하면 안 된다. |
| Loader 대기는 현재 Level 해제 시 이루어짐 | 로딩 도중 종료하면 작업 스레드가 사용하는 관리자보다 대기가 늦을 수 있다. 로고 종료 검증만으로 이 경우가 안전하다고 할 수 없다. |
| Transform의 등록/해제 경로가 일반 컴포넌트와 다름 | 참조를 추가한 횟수와 해제 횟수를 맞춰야 한다. |
| Free 직접 호출과 Release 기반 삭제가 공존 | 종료 진입점과 책임을 한 곳에서 추적할 수 있도록 정리할 필요가 있다. |

## 8. 다음에 적용할 단순한 방향

```mermaid
flowchart LR
    A[종료 시작] --> B[로딩 작업 완료 대기]
    B --> C[렌더 대기 목록 정리]
    C --> D[UI 등 추가 참조 반환]
    D --> E[레벨과 게임 오브젝트 정리]
    E --> F[원형과 렌더 리소스 정리]
    F --> G[관리자와 그래픽 장치 정리]
```

이 순서는 **제안**이며 아직 구현하지 않았다. 먼저 생성, AddRef, Release의 짝을 맞추고 로딩 중 종료와 레벨 반복 진입을 확인하는 것이 목표다. 그다음 상위 소유자를 오래 살려야 할 필요가 없는 역방향 포인터를 단순 참조로 바꿀지 판단한다. 스마트 포인터로 전체를 한꺼번에 바꾸는 작업은 필요하지 않다.

## 이번 1~3번 변경과 검증

- Loader의 완료 결과와 진행 값은 atomic으로 전달한다. 표시 문구는 변경 가능한 공유 배열 대신 문자열 리터럴의 포인터를 atomic으로 교체한다. UI 객체 갱신은 메인 스레드가 한다.
- 로딩 HRESULT 실패를 성공으로 덮지 않는다. 성공한 COM 초기화는 같은 작업 스레드에서 해제한다. 스레드 핸들은 대기 후 CloseHandle한다.
- 이는 상태 전달 부분의 수정이다. 모든 관리자 접근과 Direct3D 컨텍스트 사용을 통째로 스레드 안전하게 만든 것은 아니다.
- PrototypeManager는 타입 검사 성공 후 Clone한다. null 원형 등록도 거부한다.
- 실제 게임 DAT 33개를 Runtime의 스테이지별 폴더로 옮기고 Client 코드 경로를 맞췄다. 테스트 Navigation 1개는 Tests로 분리했다. 모델, 텍스처 및 별도 Map Tool 출력 경로는 이번 이동 범위가 아니다.
- 게임 시작 시 테스트 Navigation을 자동 생성하던 호출을 제거했다. 생성 함수는 Tests 출력 전용으로 남아 있다.
- Debug 엔진/클라이언트 빌드 통과. 로고 로딩 완료와 정상 종료(ExitCode 0) 확인. 실제 PrototypeManager 소스를 연결한 검사에서 두 타입의 잘못된 Clone, 정상 Clone, null 등록, 없는 원형, 범위 밖 레벨을 확인했다.
- Client Release 빌드도 통과했다. 실행 후 DAT 34개의 SHA-256이 그대로이며, 주석을 제외한 Client DAT 경로 참조 34곳이 모두 존재함을 확인했다. 기존 외부 라이브러리 PDB 누락 경고는 남아 있다.
- 전체 스테이지 플레이, 로딩 중 종료, 반복 레벨 전환은 이번 실행 검증 범위에 포함하지 않았다.

## 확인한 소스

Engine/Private의 Base, GameInstance, GameObject, Component, Layer, PrototypeManager, ObjectManager, Renderer, LevelManager, UIManager, RenderTargetManager, Transform.

Client/Private의 MainApp, Loader, LevelLoading, LevelGamePlay, LevelBoss. 내부 확인 기록이며 공개 기술 블로그 본문용 자료는 아니다.
