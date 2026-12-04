#pragma once
#include "BaseObject.h"

/* 1. 현재 화면에 보여줘야할 레벨객체를 들고 있는다. */
/* 2. 새로운 레벨로 교체하고 기존레벨을 삭제한다. */
/* - 2_1. 기존 레벨용 자원(리소스, 게임오브젝트)들을 삭제한다. */
/* 3. 활성화된 레벨의 반복적인 업데이트를 수행한다. */

namespace Engine
{

class Level;
class GameInstance;

class LevelManager : public BaseObject
{
private:
							LevelManager();
	virtual					~LevelManager() override = default;

public:
	HRESULT					OpenLevel(_int iLevelIndex, Level* pNewLevel);
	void					Update(const _float& fTimeDelta);
	HRESULT					Render();

public:
	Level*					GetCurrentLevel();
	_uint					GetCurrentLevelIndex() { return currentLevelID; }

private:
	_int					currentLevelID = { -1 };
	Level*					currentLevel = { nullptr };
	GameInstance*			gameInstance = { nullptr };

public:
	static LevelManager*	Create();
	virtual void			Free() override;
};

}