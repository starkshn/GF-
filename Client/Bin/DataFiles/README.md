# 건파리 스테이지 데이터

Runtime 아래 Stage01, Stage02, Stage03, Boss가 각 맵에 대응한다. 같은 맵의 파일을 한 폴더에 모아 촬영한 장면과 연결할 수 있게 했다.

| 폴더 | 내용 |
| --- | --- |
| Navigation/Walkable.dat | 이동 가능한 바닥의 삼각형. 꼭짓점 3개를 각각 float 4개로 저장하므로 한 셀이 48바이트다. |
| Lighting/PointLights.dat | 점광원 배치, 횃불 생성에 사용하는 데이터 |
| Collision | 벽, 바닥, 천장 또는 보스 경기장 충돌 영역 |
| Spawns | 몬스터 생성 트리거 |
| Triggers/UI.dat | 화면 안내가 나타나는 영역 |
| Transitions | 다음 스테이지로 넘어가는 영역 |

보스 맵에는 Triggers와 Transitions 폴더가 없다. Stage01부터 순서대로 내비메시 셀 수는 56, 58, 63개이고 Boss는 31개다.

Runtime의 33개 DAT는 게임 전용 바이너리다. 모델, 텍스처와 실행 파일은 포함하지 않는다. migration.json의 paths는 초기 파일명과 현재 경로의 대응표이며 sha256은 파일 무결성 확인용이다. Tests/NavigationSample.dat는 개발용 샘플로 이 묶음에서 제외한다.

게임은 Client/Bin을 기준으로 읽는다. Loader가 내비메시를 등록하고 LevelGamePlay와 LevelBoss가 맵별 배치를 읽는다. Map_Tool에서 새로 내보낸 파일은 용도에 맞는 Runtime 경로에 반영한다.
