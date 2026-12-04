# 건파리 소유권 전환 마무리 — 2026-12-04

## 목적

객체마다 수동으로 맞추던 AddRef와 Release를 소유 관계로 표현한다. 단독 소유, 공유 수명, 접근만 하는 포인터를 구분해 생성 실패와 종료 때 같은 객체를 중복 정리하지 않도록 한다. C++17 기준이며 외부 라이브러리는 변경하지 않았다.

## 이전과 변경

| 대상 | 이전 | 변경 | 의도 |
| --- | --- | --- | --- |
| 관리자, 레벨, 로더 | raw pointer와 수동 해제 | unique_ptr, make_unique | 소유자를 하나로 고정 |
| 컴포넌트 원형 | BaseObject 포인터 목록, 수동 참조 | unique_ptr<Component> 목록, 등록 때 move | 등록 성공과 실패 모두 소유권을 명확히 처리 |
| GameObject | Layer와 렌더 목록의 수동 참조 | 기존 단계의 shared_ptr 유지 | 렌더가 끝날 때까지 필요한 객체 수명 유지 |
| 모델 자원 | 메시와 채널의 수동 참조 | shared_ptr, 재질 SRV는 ComPtr | 원형을 지워도 사용 중인 복제본의 자원 유지 |
| 애니메이션 실행 상태 | raw pointer로 복제와 해제 관리 | Bone과 Animation을 unique_ptr로 별도 생성 | 본 행렬, 재생 시간, 키프레임 위치를 인스턴스별로 유지 |
| 파티클 실행 상태 | 동적 배열과 포인터 | 값 배열, 복제본별 인스턴스 GPU 버퍼 | 한 파티클의 활성화와 초기화가 다른 복제본을 바꾸지 않게 함 |
| DirectX 자원 | 수동 AddRef, Release | ComPtr | 초기화 실패와 정상 종료를 같은 소유 규칙으로 정리 |
| BaseObject | 참조 카운터와 Release | 기본 가상 소멸자 | 자체 참조 카운터와 스마트 포인터의 이중 관리 제거 |
| EngineFunction | SafeRelease, SafeAddRef, SafeDelete 계열 | 기존 함수 제거, CreateComponent와 ResetRef 유지 | 생성과 조기 해제의 의도를 분리 |

생성은 make_unique, make_shared와 DirectX 생성 함수를 사용한다. modelCom, shaderCom과 같은 접근용 포인터는 소유하지 않는다. 셰이더의 technique/pass 포인터도 effect가 제공하는 접근용 포인터다. FMOD의 외부 핸들은 FMOD의 해제 API를 유지한다.

ResetRef는 레벨 교체나 종료 순서를 제어할 때 사용한다. 단순 자원 클래스는 기본 소멸자로 정리한다. Loader의 작업 종료를 기다리는 처리와 엔진 서비스의 종료 순서는 보존했다.

## 코드에서 확인한 수정

- 모델 복제본은 원형의 Assimp scene 주소를 보관하지 않는다. 실제 사용하는 메시, 재질, 키프레임과 개별 본 상태로 동작한다.
- Animation 소유권을 vector로 넘긴 다음에는 비워진 지역 unique_ptr를 사용하지 않고 목록의 객체에 접근한다.
- 파티클 버퍼 생성 시 초기 데이터 포인터가 해당 복제본의 배열을 가리키도록 다시 연결했다.
- GraphicDevice가 호출자에게 device/context를 돌려줄 때 CopyTo로 호출자의 COM 참조를 확보한다.
- SoundManager의 FMOD 종료는 Close 후 Release 순서로 정리했다.

## 검증 범위

- Engine, Client, Class, Map_Tool 전체 솔루션과 별도 Tool의 Debug/Release x64 빌드 통과.
- Release 검증 이후 Clean이나 Rebuild 없이 일반 Debug Build와 링크 통과.
- ComponentOwnership, RenderTargetOwnership, SharedObjectOwnership 테스트를 두 구성 모두 통과.
- 원형 삭제 후 복제본의 GPU 버퍼 사용, 서로 다른 파티클 인스턴스 버퍼, 복제본별 활성화와 초기화 독립성을 확인했다.
- 실제 Model 바이너리 로더로 테스트 모델을 읽어 두 복제본의 Bone과 Animation은 서로 다르고 Channel은 공유되는 것을 확인했다. 원형 삭제 후 첫 복제본의 본 위치가 2.5로 바뀌어도 두 번째는 0을 유지하고, 두 번째를 5로 바꿔도 첫 번째는 2.5를 유지했다. 이 수치는 테스트용 모델의 검증값이다.
- Layer와 렌더 목록의 공유 수명, 부모와 부품의 순환 없는 해제, UI 대상 만료, 초기화 실패, 반복 생성과 삭제 테스트를 통과했다.
- Debug와 Release 클라이언트 초기 실행에서 같은 구성의 Engine.dll 로드를 확인하고 WM_CLOSE로 정상 종료 코드 0을 확인했다.
- git diff --check 통과. Engine/Public과 SDK의 대응 헤더가 일치한다. 기존 사용자 변경인 EngineTypedef의 공백 수정은 이번 커밋에서 제외한다.

기존 컴파일 경고는 남아 있다. 전체 스테이지 플레이, 모든 도구의 화면 동작, 장시간 메모리 사용량과 FPS 비교는 이번 확인 범위에 포함하지 않는다.

## 단계와 성능 비교 기준

- 2c216c5: 관리자, 레벨, 로더의 단독 소유 전환.
- 후속 커밋: 모델과 COM 자원 전환, BaseObject의 수동 참조 제거, 회귀 테스트.
- 성능 비교 기준: b89e76084a080e6c5ce8632e3442279bba506d21.

이번 변경의 목적은 소유권과 정리 책임을 명확히 하는 것이다. FPS 향상이나 메모리 절감 수치는 측정하지 않았다. 기존 컴포넌트 원형 조회와 Clone 진입점은 유지하며 내부 생성과 소유 방식을 전환했다. 별도 리소스 저장소로 로딩 구조 전체를 재설계한 것은 아니다.
