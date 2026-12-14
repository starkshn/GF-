# 건파리 촬영과 파일 찾기

[RunDebug.bat](../Client/Bin/RunDebug.bat)로 실행하고 Tab을 눌러 Settings를 펼친다. Capture에서 한 번에 한 항목만 바꾸고 다시 Tab을 눌러 같은 장면을 촬영한다. 비교할 때 해상도, FOV, 카메라 위치와 방향을 유지한다.

| 촬영 대상 | 설정과 확인 방법 |
| --- | --- |
| 횃불 | Torch에서 Fixed와 Billboard를 선택하고 같은 횃불 옆을 지나며 불꽃의 폭을 비교한다. |
| 몬스터 | Freeze monsters and boss로 일반 몬스터와 보스의 행동과 애니메이션을 정지한다. 플레이어와 카메라, 이미 발사된 투사체, 이펙트는 계속 갱신된다. |
| 외곽선 | Red outline으로 붉은 선만 비교한다. 검은 선은 Options에 있다. |
| 사망 | 전투 전에 Fall and hide 또는 기본값 Fall and dissolve를 고른다. 각각 별도 전투에서 쓰러진 순간부터 승리 UI까지 녹화한다. |
| 파티클 | F8로 60 FPS 제한을 풀고 같은 효과를 반복한다. Individual은 입자별 DrawIndexed, Instanced는 버퍼별 DrawIndexedInstanced다. 같은 버퍼와 셰이더를 쓰므로 그리기 호출 차이를 비교할 수 있다. Submitted가 같은 구간에서 Draw calls, FPS와 ms를 기록한다. Submitted는 제출 수이며 화면에 보이는 수와 다를 수 있다. |
| 내비메시 | Green navigation mesh를 켜면 현재 플레이어가 사용하는 셀이 초록색 선으로 표시된다. 가려진 영역까지 보이는 디버그 표시이므로 성능 측정 중에는 끈다. |
| 트레일 | Trail test에서 Open trail test scene을 누르고 모델을 고른 후 Replay original trail로 현재 샘플링 방식을 재생한다. 비교용으로 모델, 시간 구간, 재생 속도, 카메라와 와이어프레임 상태를 기록한다. |

## 파일 위치

[구현](../Client/Private)과 [헤더](../Client/Public)는 같은 하위 경로를 사용한다. Visual Studio에서도 기능 이름으로 찾을 수 있다.

| 기능 | 위치 |
| --- | --- |
| 설정 창, 게임 실행 | [Application](../Client/Private/Application) |
| 로딩, 게임 플레이, 보스 맵 | [Levels](../Client/Private/Levels) |
| 플레이어, 일반 몬스터, 보스 | [Actors](../Client/Private/Actors) |
| 횃불, 트레일, 파티클 | [Torches](../Client/Private/Effects/Torches), [Trails](../Client/Private/Effects/Trails), [Particles](../Client/Private/Effects/Particles) |
| 카메라, 투사체, UI | [Camera](../Client/Private/Camera), [Projectiles](../Client/Private/Projectiles), [UI](../Client/Private/UI) |
| 배경과 트리거, 테스트 장면 | [World](../Client/Private/World), [Debug](../Client/Private/Debug) |
| 게임 데이터와 리소스 | [스테이지 데이터](../Client/Bin/DataFiles/README.md), [모델과 텍스처](../Client/Bin/Resources) |
| 공통 렌더링 | [렌더 순서](../Engine/Private/Renderer.cpp), [파티클 그리기](../Engine/Private/VIBufferParticleInstance.cpp), [내비메시](../Engine/Private/Navigation.cpp) |
| 셰이더 | [게임](../Client/Bin/ShaderFiles), [엔진](../Engine/Bin/ShaderFiles) |
