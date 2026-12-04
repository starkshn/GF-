# GameObject 공유 소유권 전환 — 2026-12-04

## 목적

Layer와 렌더 목록이 같은 객체를 보관하는 동안 수명을 함께 유지한다. 한 목록에서 빠졌다고 다른 목록의 포인터까지 무효가 되지 않도록, 수동 AddRef/Release 대신 하나의 shared_ptr 제어 블록을 사용한다. 생성은 make_shared, 컴포넌트의 단독 소유는 기존 단계의 unique_ptr를 유지한다.

이전 단계는 f8cbeac이다. 성능 비교용 최초 기준은 b89e76084a080e6c5ce8632e3442279bba506d21이다. 이번 작업은 수명과 정리 책임 변경이며 성능 향상을 측정한 작업은 아니다.

## 이전과 변경

| 위치 | 이전 | 변경과 이유 |
| --- | --- | --- |
| GameObject 파생 Create/Clone | raw pointer 생성 및 실패 시 SafeRelease | make_shared와 shared_ptr 반환. 실패하면 지역 소유자가 자동 정리 |
| PrototypeManager | BaseObject 원형을 타입 변환 후 Clone | GameObject 원형을 별도 shared_ptr 표에 등록하고 CloneGameObject로 조회. 컴포넌트 원형 표와 구분 |
| Layer | raw pointer 목록, 지울 때 Release | shared_ptr 목록. 지운 목록의 소유권만 반납 |
| Renderer | 등록 때 AddRef, 패스마다 Release | 기존 제어 블록을 잠가 큐에서 보유. RenderFrame이 실패해도 큐 전체 정리 |
| ContainerObject | 부품 raw pointer와 개별 해제 | shared_ptr 부품 목록. 부품에서 부모로 향하는 수명 참조는 weak_ptr |
| 부품 렌더링 | 부모와 부품의 수명이 별도 수동 참조로 연결 | 렌더 큐가 부품과 필요한 부모를 함께 유지. 부모가 이미 없어졌으면 등록 거부 |
| 디버그 컴포넌트 큐 | 컴포넌트를 별도로 AddRef | 컴포넌트를 소유한 GameObject의 제어 블록을 공유. unique_ptr 컴포넌트를 중복 삭제하지 않음 |
| UIManager/UIPanel | 등록 목록의 수동 참조 | UI 목록과 자식 목록은 shared_ptr. 죽은 UI는 Layer에서 제거한 다음 목록에서 제거 |
| UI 대상 및 Effect 대상 | 삭제 가능성이 있는 raw pointer | weak_ptr를 보관하고 사용할 동안 lock. 대상이 없으면 접근하지 않음 |
| Effect/Particle 풀 | 배열에 raw pointer를 보관하고 수동 참조 증가 | shared_ptr 배열. 실행 종료 시 풀 관리자도 정리 |
| Map_Tool 선택 객체 | raw pointer와 수동 AddRef/Release | 선택 중인 객체의 shared_ptr를 보관. 컴포넌트 멤버는 접근용 포인터 |
| 별도 Tool 빌드 | 옛 API 이름, C++14, 오래된 SDK 라이브러리 | 현재 API 및 C++17, Engine 프로젝트 참조와 DLL 복사 연결 |

## 지켜야 하는 전제

- GameObject는 make_shared로 만든 뒤 Initialize한다. 생성자에서 shared_from_this를 호출하지 않는다.
- raw pointer를 shared_ptr(raw)로 다시 감싸지 않는다. 기존 제어 블록을 weak_from_this().lock() 또는 shared_from_this()로 얻는다.
- 직접 소유한 컴포넌트는 GameObject의 unique_ptr 목록이 정리한다. modelCom, shaderCom, transformCom은 접근용이며 삭제하지 않는다.
- 부모가 부품을 소유하고 부품의 부모 참조는 weak_ptr다. 서로 shared_ptr로 붙잡는 순환을 만들지 않는다.
- 디버그 컴포넌트 큐의 aliasing shared_ptr는 컴포넌트를 새로 소유하는 것이 아니다. 실제 소유자인 GameObject의 수명을 유지하면서 컴포넌트 주소로 접근한다.
- Layer의 GetGameObjectList는 raw pointer 스냅샷을 반환한다. 목록 자체는 수명을 유지하지 않으므로 장기간 보관할 때는 별도 소유권 또는 weak_ptr가 필요하다.
- GameObject의 AddRef/Release는 삭제 선언으로 수동 참조 호출을 막았다. BaseObject 전체의 참조 카운트가 제거된 것은 아니다.

## 검증

- Debug / Release x64 전체 솔루션 빌드 통과: Engine, Client, Class, Map_Tool.
- 별도 Tool/Default/Tool.vcxproj도 Debug / Release x64 빌드 통과.
- Debug / Release의 ComponentOwnership, RenderTargetOwnership, SharedObjectOwnership 테스트 통과.
- 공유 수명 테스트: Layer 제거 후 여러 렌더 큐의 수명 유지, 32회 생성/삭제, 부모와 부품의 순환 없는 해제, 만료된 부모 거부, 원형 중복/범위 검사, Clone 실패 정리, Transform 독립 상태, 렌더 실패 시 큐 정리, UI 대상 만료.
- Debug에서는 unique_ptr 컴포넌트를 디버그 큐에서 관찰할 때 실제 소유자인 GameObject가 유지되는 것도 확인했다.
- Debug / Release 클라이언트 초기 실행 후 WM_CLOSE 정상 종료 코드 0. Debug는 로딩 완료 제목을 확인했다. Release는 실행 창과 정상 종료만 확인했으며 실제 플레이 확인으로 확대하지 않는다.
- git diff --check 통과. 로그: debug-shared-complete.log, debug-shared-tool-current.log, release-shared-complete.log, release-shared-tool.log.

## 아직 남은 경로

컴포넌트 원형, 모델이 공유하는 리소스, 다른 관리자와 일부 COM 자원은 수동 참조를 사용한다. 따라서 BaseObject의 AddRef/Release와 EngineFunction의 SafeRelease는 아직 실제 호출처가 있다. 전체 스마트 포인터 전환 완료로 표현하지 않는다. Free는 앞선 단계에서 소멸자로 전환했다.

게임 전체 플레이, 모든 스테이지 전환, 도구의 편집 및 저장 동작, 동일 조건의 성능 비교는 별도 확인 대상이다. 기존 반환 누락, 형변환, 외부 라이브러리 PDB 및 CRT 링크 경고는 남아 있다.
