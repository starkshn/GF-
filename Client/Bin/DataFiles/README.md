# 게임 데이터 폴더

Runtime은 실제 게임이 읽는 데이터, Tests는 개발용 생성 데이터다.

```text
DataFiles/
  Runtime/
    Stage01/
    Stage02/
    Stage03/
    Boss/
  Tests/
    NavigationSample.dat
  migration.json
```

스테이지 폴더 안에서 Collision은 충돌 영역, Navigation은 이동 영역, PointLights는 점광원, UITriggers는 UI 트리거, Spawns는 적 생성 트리거, Transitions는 스테이지 이동 데이터다.

33개 게임 DAT 파일은 파일 내용과 바이너리 형식을 바꾸지 않고 경로만 정리했다. migration.json에 이전 이름, 새 경로, SHA-256을 기록했다. 몬스터 조합의 정확한 의도를 확인하지 못한 파일은 원래 구분 이름을 보존했다.

Client의 Loader, LevelGamePlay, LevelBoss가 새 Runtime 경로를 읽는다. 경로 기준은 기존처럼 Client/Bin 실행 디렉터리다.

MainApp의 GenerateTestNavigation은 Tests/NavigationSample.dat만 생성한다. 정상 게임 초기화에서는 호출하지 않는다. Tests는 Git 추적 대상에서 제외한다.

별도 Map Tool의 내보내기 경로는 변경하지 않았다. 도구에서 생성한 데이터를 게임에 적용할 때는 용도와 스테이지를 확인한 후 대응하는 Runtime 파일에 반영한다. 모델과 텍스처 리소스 폴더는 이번 정리 범위에 포함하지 않는다.
