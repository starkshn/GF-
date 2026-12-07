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
	public:
		LevelManager();

	public:
		HRESULT							OpenLevel(_int iLevelIndex, unique_ptr<Level> pNewLevel);
		void							Update(const _float& fTimeDelta);
		HRESULT							Render();

	public:
		Level*							GetCurrentLevel();
		_uint							GetCurrentLevelIndex() { return currentLevelID; }

	private:
		_int							currentLevelID = { -1 };
		unique_ptr<Level>				currentLevel;
		GameInstance*					gameInstance = { nullptr };

	public:
		static unique_ptr<LevelManager>	Create();
		~LevelManager() override;
	};

}