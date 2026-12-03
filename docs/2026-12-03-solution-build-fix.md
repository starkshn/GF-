# 솔루션 전체 빌드 복구

작업일: 2026-12-03

## 발생한 문제

사용자가 전체 솔루션을 컴파일할 때 오류를 보고했다. DX11Framework.sln의 Debug x64 빌드로 재현했다. 기존 검증은 Engine과 Client 개별 빌드였으며, 같은 솔루션에 포함된 Map_Tool과 Class까지 확인하지 못했다.

## 확인한 원인

1. Class에는 이름 변경 전의 PipeLine, PlayAnimation, RenderBegin, Render_End, AdjustBlur 호출이 남아 있었다. 엔진의 최신 선언과 도구 호출부가 맞지 않았다.
2. Map_Tool과 Class가 사용하는 tinyxml2 헤더와 소스 의존성이 저장소에서 빠져 있었다. Map_Tool에는 존재하지 않는 tinyxml2.lib를 링크하라는 지시도 남아 있었다.
3. EngineDefines의 Debug new 매크로가 tinyxml2의 placement new 표현을 바꾸어 구문 오류를 만들었다.
4. 소비 프로젝트들은 수동 복사한 EngineSDK 헤더와 라이브러리를 사용했고 Engine 프로젝트 참조가 없었다. 엔진 변경 후 복사를 빠뜨리면 헤더, 라이브러리, 실행 DLL이 서로 다른 버전이 될 수 있었다.
5. Release에서 도구들이 Debug 전용 Collider::Render를 호출했다. 해당 보조선 그리기 호출에 Debug 조건을 맞췄다. 충돌 판정과 모델 렌더링은 변경하지 않았다. Release에서는 이 보조선은 표시하지 않는다.
6. SetSceneBlurEnabled 선언은 모든 구성에 공개돼 있지만 구현이 Debug 조건 안에 들어 있었다. 구현도 모든 구성에서 링크되도록 조건 밖으로 옮겼다.

## 변경 의도와 수정

프로젝트를 빌드에서 제외하거나 옛 이름의 별칭을 추가해서 오류를 가리지 않고, 현재 엔진 API에 도구 호출부를 맞췄다. AdjustBlur는 이전에 true를 설정하던 동작을 확인한 뒤 SetSceneBlurEnabled(true)로 대응했다.

Client, Map_Tool, Class에 Engine 프로젝트 참조를 추가했다. Engine/Public 헤더와 Engine/Bin 라이브러리를 우선 사용하고, 빌드 후 각 실행 폴더에 Engine.dll을 자동 복사한다. 엔진을 먼저 빌드하고 같은 결과물을 연결하는 것이 목적이다.

기존 로컬 TechShowDX11에서 사용하던 TinyXML2 10.0.0 소스와 라이선스를 저장소의 ThirdParty에 그대로 포함했다. 다른 프로젝트의 절대 경로를 참조하지 않는다. 두 도구는 이 소스를 직접 컴파일하므로 별도 tinyxml2.lib에 의존하지 않는다.

XmlParser 헤더에서 new 매크로를 잠시 보관하고 해제한 상태로 외부 헤더를 읽은 뒤 복원한다. 외부 라이브러리의 코드는 수정하지 않았다.

## 검증 범위

Engine, Client, Map_Tool, Class를 포함한 전체 솔루션의 x64 구성을 확인한다. 개별 프로젝트 성공과 전체 솔루션 성공을 구분해서 기록한다. x86과 도구의 실제 편집 기능은 이번 검증 범위에 포함하지 않는다.

- 전체 솔루션 Debug x64 빌드 통과.
- 전체 솔루션 Release x64 빌드 통과.
- Release 검증 후 Engine을 Debug로 Rebuild하고 전체 Debug 솔루션 빌드를 다시 통과했다. 현재 실행 폴더에는 Debug 결과가 있다.
- 최종 Client에서 로고 로딩 완료와 정상 종료(ExitCode 0)를 확인했다. 게임플레이 전체와 도구 편집 기능의 실행 검증을 대신하는 결과는 아니다.
- 기존 형 변환, 외부 라이브러리 PDB 누락 등의 경고는 남아 있다. 오류 0과 경고 0은 구분한다.

## 재발 방지 기준

공용 엔진 API나 헤더 이름을 바꾸면 Client뿐 아니라 같은 솔루션의 모든 소비 프로젝트를 검색한다. 전체 Debug x64 및 Release x64 빌드 결과를 확인한 뒤 완료로 기록한다. 소스와 의존성은 저장소 내부 상대 경로로 연결한다.
