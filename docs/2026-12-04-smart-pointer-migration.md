# 건파리 소유권 전환 현황 — 2026-12-04

성능 비교 기준: b89e76084a080e6c5ce8632e3442279bba506d21. 기존 단계 커밋: 22888c7, ba8654a.

## 이번 적용

- 자체 Free 선언과 구현을 소멸자로 전환. 부모 Free 호출과 BaseObject::Free 제거.
- GameObject의 컴포넌트 목록은 unique_ptr로 소유. Transform도 같은 목록에 보관.
- 컴포넌트 Clone은 unique_ptr 반환, CreateComponent로 생성. 초기화 실패 시 자동 정리.
- modelCom, shaderCom 등 접근 멤버와 모델/텍스처 배열의 중복 해제 제거.
- CellLine이 직접 생성하는 Shader와 VIBufferLine은 unique_ptr로 소유.
- GameInstance 자체를 unique_ptr로 소유. 접근 포인터의 AddRef/Release 제거. Loader 종료를 기다린 뒤 서비스 정리.
- GameObject와 Component의 공통 device/context를 ComPtr로 소유.

## 아직 남음

Layer, Renderer, 부품 목록, GameObject 원형과 Create/Clone은 수동 참조 경로가 남아 있다. 따라서 BaseObject::AddRef/Release와 EngineFunction의 SafeRelease 등은 실제 사용 중이다. 컴포넌트 원형, 다른 관리자, 일부 COM 자원, 모델 공유 데이터 분리도 전체 전환 완료가 아니다.

공유 소유 일괄 적용 스크립트 migrate_gameobject_shared.py는 자동 승인 검토에서 거절되어 적용하지 않았다. Layer/부품/렌더 큐/전체 팩토리의 연결 전제와 shared_from_this 및 해제 순서를 동시에 바꾸는 위험을 지적했다. 우회 실행하지 않는다.

## 확인

- 최종 Debug 솔루션 빌드 통과.
- Debug ComponentOwnership, RenderTargetOwnership 테스트 통과.
- Debug 클라이언트 초기 화면 실행 후 WM_CLOSE 정상 종료 코드 0.
- 최종 Release 솔루션 빌드와 ComponentOwnership, RenderTargetOwnership 테스트 통과.
- git diff --check 통과. 기존 컴파일 경고는 남아 있다.
- 전체 게임 플레이, 도구 실행과 성능 개선은 아직 확인하지 않았다.

앞선 건파리-소멸자-전환-검토.md의 미적용 기록은 당시 단계다. 현재 상태는 이 문서와 노션의 최신 작업 기록을 따른다.
