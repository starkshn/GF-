# Debug / Release 전환 후 링크 오류 수정 — 2026-12-04

## 관찰한 문제

Release 빌드 후 Debug로 돌아오면 Client, Class, Map_Tool에서 LNK2019, LNK2001이 발생했다. AddDebugComponent, GetRenderTargetShaderResourceView, IsSceneBlurEnabled, Collider의 디버그 Render 함수가 대표적인 누락 심볼이었다. 기존 상태에서 Debug 증분 빌드를 실행해 재현했다.

## 원인

두 구성이 Engine/Bin/Engine.lib와 Engine.dll을 함께 썼다. Release가 마지막으로 기록되면 Debug 전용 함수가 없는 라이브러리가 그 자리에 남는다. Debug의 이전 중간 빌드 기록은 그대로 있으므로 엔진을 다시 링크하지 않고 Release 산출물을 연결할 수 있었다. 실행 프로젝트도 동일한 Bin/실행파일 경로를 공유했다.

이전 검증에서는 각 구성의 빌드 성공을 확인했지만, Release에서 다시 Debug로 돌아오는 증분 빌드는 확인하지 못했다. 이번 검증은 그 순서를 포함한다.

## 수정

| 항목 | 이전 | 변경 |
| --- | --- | --- |
| 엔진 출력 | Engine/Bin/Engine.lib, Engine.dll | Engine/Bin/x64/Debug 또는 Release 아래에 분리 |
| 실행 파일 | 각 프로젝트의 Bin에 덮어쓰기 | Bin/x64/Debug 또는 Release 아래에 분리 |
| 중간 파일 | Default 아래 기존 중간 폴더 | 각 프로젝트의 Obj/x64/구성 폴더 |
| 링크 경로 | 공용 Engine/Bin | 선택한 플랫폼 및 구성의 Engine/Bin 하위 폴더 |
| 엔진 DLL 복사 | 공용 Engine.dll | 같은 구성의 Engine.dll만 복사 |
| 외부 DLL | 공용 실행 폴더에 배치 | 각 구성의 실행 폴더로 복사. 공용 Engine.dll은 제외 |
| 테스트 프로젝트 | 직전 빌드의 엔진 사용 | Engine 프로젝트 참조로 같은 구성의 엔진을 먼저 빌드 |
| 디버거 | 기본 실행 위치 | 선택 구성의 TargetPath 실행, 기존 Bin을 작업 폴더로 사용 |
| 수동 SDK 갱신 | 공용 라이브러리와 DLL 덮어쓰기 | UpdateLib.bat Debug 또는 Release로 해당 구성만 갱신 |

리소스와 셰이더 원본은 기존 Bin 폴더에 둔다. 상대 경로를 유지하기 위해 Visual Studio 작업 폴더도 기존 Bin으로 지정한다. 직접 실행할 때는 각 프로젝트 Bin/RunDebug.bat 또는 RunRelease.bat를 사용한다. 예전 Bin 바로 아래의 실행 파일은 새 빌드 출력이 아니다.

## 확인 결과

- 변경 전 Debug 증분 빌드에서 사용자 캡처와 같은 디버그 함수 링크 오류 재현: debug-link-repro.log.
- 변경 후 Debug → Release → Debug 순서로 전체 솔루션 빌드 성공. 마지막은 정리나 강제 재빌드 없이 일반 Build로 실행했다.
- 별도 Tool도 두 구성 빌드 성공.
- ComponentOwnership, RenderTargetOwnership, SharedObjectOwnership 테스트를 Debug / Release 모두 통과.
- Debug / Release 클라이언트를 각각 실행해 같은 구성 폴더의 Engine.dll이 로드되는 것을 확인. 둘 다 WM_CLOSE 후 종료 코드 0.
- Debug DLL에 캡처의 AddDebugComponent, GetRenderTargetShaderResourceView, IsSceneBlurEnabled 심볼이 실제 export됨을 확인.
- Visual Studio가 평가한 TargetPath와 LocalDebuggerCommand는 Client/Bin/x64/Debug/Client.exe, 작업 폴더는 기존 Client/Bin이다.
- git diff --check 통과. 기존 소스 및 외부 라이브러리 경고는 남아 있다. 이 작업에서 게임 로직과 소유권 코드는 변경하지 않았다.

확인 로그: debug-config-isolated.log, release-config-isolated.log, debug-after-release-isolated.log, tool-debug-config-isolated.log, tool-release-config-isolated.log.
