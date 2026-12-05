# 2026-12-05 | 기존 틀을 유지한 나머지 코드 정리

## 목적

GameInstance → Manager → Level/Layer → GameObject → Component 틀을 유지하면서 자동으로 정리되는 자원을 다시 정리하거나, 이미 아는 자료형을 다시 검사하는 연결을 줄였다. 이름만 보고 소유 관계와 렌더 표시 방법을 읽을 수 있게 하는 것이 목표다. FPS 향상 작업으로 취급하지 않는다.

## 3단계 | 소멸과 원형 조회

| 이전 | 변경 | 이유와 의도 |
| --- | --- | --- |
| 주석과 공백만 있는 소멸자 105개 | cpp의 `~Type() = default;` | 별도 정리 작업이 없음을 한 줄로 표시. 기존 DLL 심볼과 불완전 타입의 소멸 위치는 유지 |
| ObjectManager/PrototypeManager에서 요소별 ResetRef 후 clear | 컨테이너 clear | 스마트 포인터 요소가 지워질 때 소유권을 내려놓음 |
| BaseObject* FindPrototype 후 dynamic_cast<Component*> | Component* FindComponentPrototype | 저장소 자체가 unique_ptr<Component>이므로 반환형에 실제 타입을 표시 |
| Component 소멸 직전 gameInstance를 nullptr로 대입 | 기본 소멸 | 접근용 포인터의 마지막 대입은 외부 포인터를 안전하게 만들지 않음 |
| Layer 소멸자에서 유일한 객체 목록 clear | 기본 소멸 | 목록 멤버의 소멸로 같은 정리 수행 |

GameObject의 components.clear는 남겼다. 컴포넌트가 정리되는 동안 소유자의 다른 멤버가 존재하도록 기존 시점을 유지하기 위해서다. GameInstance의 서비스 종료 순서, Loader의 스레드 종료 대기와 원자적 완료 상태, 렌더 도중 수명 보장은 변경하지 않았다. ResetRef 함수도 조기 해제 용도로 유지한다.

## 4단계 | 목록과 소유 관계

| 이전 | 변경 | 이유와 의도 |
| --- | --- | --- |
| 효과/파티클 초기화에서 shared_ptr 목록 → 생포인터 목록 복사 → shared_from_this | Layer::GetObjects()의 const 참조를 순회해 기존 shared_ptr 복사 | 중간 목록 생성과 제어 블록 재조회 제거 |
| 반복자 증가와 캐스팅을 한 식으로 처리 | 목록 끝 검사 → 캐스팅/저장 → ++iter | 읽는 순서 명확화. 데이터가 부족하면 범위 밖 역참조 대신 E_FAIL |
| Renderer와 UIManager가 생포인터를 받아 소유 참조를 다시 획득 | 보관 함수가 const shared_ptr<T>&를 받아 목록에 복사 | 매개변수에서 공유 수명을 유지한다는 의도 표시 |
| Component의 owner와 lifetimeOwner | collisionOwner와 componentOwner | 충돌 결과에 전달할 객체와 컴포넌트를 실제 소유하는 객체 구분 |
| 부품의 lifetimeOwner | parentObject | 부모/부품 관계 표시 |
| Renderer의 renderOwners | renderParents | 현재 프레임에 필요한 부모를 함께 유지하는 목록임을 표시 |

공개된 기본 호출 흐름을 전부 바꾸지 않도록 GameInstance의 생포인터 등록 진입점은 남겼다. 여기서 기존 weak_from_this().lock()으로 소유 참조를 얻고, Renderer/UIManager에 전달한다. 같은 주소로 새 shared_ptr 제어 블록을 만들지 않는다. 비소유 객체와 null 등록은 거부한다.

기존 GetGameObjectList는 기존 호출 시점의 생포인터 목록 복사본이 필요한 경로에 유지했다. 이번에는 순회 중 목록을 변경하지 않는 EffectManager/ParticleManager 초기화만 GetObjects로 옮겼다. const 목록 참조는 Layer 수명 안에서만 사용하고 목록을 변경하면서 순회하지 않는다.

스킬/전투 동작이나 효과 풀 크기는 바꾸지 않았다. 추가된 실패 조건은 풀 목록이 예상 개수보다 부족한 경우이며, 정상 데이터의 처리 순서는 같다.

## 5단계 | 렌더 생성과 미리보기

| 이전 | 변경 | 이유와 의도 |
| --- | --- | --- |
| 깊이 생성 함수 두 개, 하나는 내부에서 그림자 뷰에 저장 | CreateDepthStencilTexture(width, height, outputView) 하나 | 호출부에서 그림자/Glow 출력 대상이 보이도록 함 |
| mode/condition 숫자 | PreviewMode / PreviewPass enum | Color, LightDepth, CameraDepth, WorldPosition과 효과 활성 조건을 이름으로 표시 |
| ImGui 정점 색상의 R값에 mode/3을 저장 | 표시 모드별 픽셀 셰이더를 초기화 시 준비하고 DrawImage에서 선택 | 색상과 표시 모드를 혼용하지 않음 |
| 주석뿐인 Renderer::RenderRTVDebug와 미사용 중계 함수 | 구형 호출 체인 제거 | ImGui SRV 미리보기와 중복된 옛 경로 제거 |

네 표시 모드는 동일 HLSL의 PS_MAIN을 이름 있는 컴파일 매크로로 각각 준비한다. 셰이더의 깊이/위치 시각화 계산은 그대로다. 동적인 모드 상수 버퍼나 프레임별 할당은 추가하지 않았다. 콜백 데이터는 RenderTargetPreview의 고정 배열에 보관해 ImGui가 나중에 그릴 때도 유효하다. 각 이미지 후에는 기존 ImGui 렌더 상태 복원 콜백을 호출한다.

이 선택은 초기화 시 셰이더 4개를 생성하는 대신 프레임 중 모드 전달을 단순하게 한다. CPU/GPU 비용 증감을 측정한 것은 아니다. 출력 포맷, 해상도, Glow 계산, 게임용 VS_MAIN/PS_MAIN은 변경하지 않았다. 기존 게임 셰이더의 패스 인덱스를 흔들지 않도록 구형 DebugTexture 패스 자체는 유지했다.

## 검증

- 전체 솔루션 Engine/Client/Class/Map_Tool x64 Debug 및 Release 빌드 통과.
- 별도 Tool x64 Debug 및 Release 빌드 통과.
- SharedObjectOwnership, ComponentOwnership, RenderTargetOwnership을 Debug/Release 모두 통과.
- Layer 제거 뒤 렌더 수명, 부모/부품 수명, 만료된 부모 거부, 복제 독립성과 실패 정리, Debug 컴포넌트 소유자 유지 확인.
- 기존 모델/애니메이션 이벤트, GPU 버퍼와 파티클 독립성 검사 통과.
- 렌더 타겟 리소스 동일성, 출력 뷰 복원, 반복 생성/삭제와 초기화 실패 검사 통과.
- Debug 실행 40초 후 게임플레이 창 제목 확인, 동일 구성 Engine.dll 로드 및 종료 코드 0.
- Release 실행 40초 후 동일 구성 Engine.dll 로드 및 종료 코드 0. Release는 제목이 Client이므로 제목만으로 게임플레이 도달을 단정하지 않는다.
- 변경된 SDK 헤더와 자체 엔진 헤더 일치 확인. 외부 라이브러리 변경 없음. git diff --check 통과.

빈 소멸자 변경 중 87개 파일은 다른 변경 없이 소멸자 표현만 바뀐 것을 원본과 대조해 별도 커밋으로 분리했다. 나머지는 관련 API 이름 변경과 함께 들어간다.

SDK 동기화 도중 assimp의 동명 헤더가 자체 엔진 헤더 위치 4곳에 잘못 복사된 것을 발견했다. 기존 HEAD에서 원래 자체 엔진 헤더였음을 확인하고 해당 복사만 취소했다. 최종 변경에 포함되지 않는다.

모든 스테이지/공격/도구 화면, 미리보기의 육안 전후 비교와 FPS/CPU 측정은 수행하지 않았다. 새 성능 수치나 시각적 동일성 검증 완료로 표현하지 않는다.

## 유지한 개선 기준

기존 시간 누적과 F8 제한 전환, 게임 동작과 로딩 동기화는 유지했다. Renderer에서 패스마다 참조를 내려놓는 처리와 엔진 종료 순서는 무작정 삭제하지 않는다. 자료구조 변경이나 최적화는 실제 현상을 관찰한 뒤 별도 작업으로 진행한다.

## 커밋

- 6eb178f: 다른 변경 없는 빈 소멸자 파일 정리.
- c6f2069: 소유권 이름과 등록 API, 목록 조회, 원형 조회, 중복 정리 및 깊이 생성/구형 미리보기 경로 정리.
- dfc654b: 이름 있는 미리보기 모드와 셰이더 선택.
