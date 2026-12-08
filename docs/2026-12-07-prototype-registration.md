# 원형 등록 함수 이름 구분 — 2026-12-07

## 목적

AddPrototype은 오브젝트와 컴포넌트 두 오버로드가 같은 이름이었다. 호출할 때 어떤 종류의 원형을 등록하는지 바로 보이도록 이름을 나누었다. Prototype 자체가 복제 기준 원형이라는 의미이므로 Origin은 붙이지 않는다.

| 기존 | 변경 | 의도 |
| --- | --- | --- |
| AddPrototype(..., shared_ptr<GameObject>) | RegisterObjectPrototype | 오브젝트 원형 등록 |
| AddPrototype(..., unique_ptr<Component>) | RegisterComponentPrototype | 컴포넌트 원형 등록 |

GameInstance와 PrototypeManager의 선언/정의, SDK 헤더, Client/Class/Map_Tool/Tool 호출처와 기존 소유권 테스트를 함께 수정했다. 렌더 목록에 객체를 추가하는 AddRenderObject는 유지했다.

## 보존한 동작

오브젝트와 컴포넌트의 기존 저장소, 소유권 이동/공유, 레벨 범위와 중복 태그 검사, 실패 반환값, Clone 처리를 그대로 유지했다. 새 래퍼나 추상화는 추가하지 않았다.

## 확인

변경 직전 소스와 비교하여 두 함수 이름 치환 외의 차이가 없음을 확인했다. 자체 코드에 이전 AddPrototype 이름이 남아 있지 않음을 확인했다.

- 전체 솔루션과 별도 Tool x64 Debug/Release 빌드 통과.
- SharedObjectOwnership와 ComponentOwnership 기존 테스트를 Debug/Release 각각 빌드·실행하여 모두 통과.
- 중복 등록 거부, 복제 실패 처리, 복제본 독립 상태, 원형 해제 이후 복제본의 리소스 유지 확인.
- SDK 대응 헤더 일치 및 git diff --check 통과. 게임 플레이 전체 재검증은 수행하지 않았다.
