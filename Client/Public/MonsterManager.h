#pragma once
#include "ClientDefines.h"
#include "BaseObject.h"


namespace Engine
{

class GameInstance;
class Layer;

}
namespace Client
{

class MonsterManager : public BaseObject
{
	DECLARE_SINGLETON_ACCESS(MonsterManager)

private:
	MonsterManager();
	virtual ~MonsterManager() = default;

public:
	HRESULT				Initialize();
	void				Update(_float fTimeDelta);

private:
	void				UpdateMonsterLayers();
	void				UpdatePlayerBulletLayers();
	void				UpdateMonsterHPUI();


private:
	void				CheckLayerSizes();
	void				FindAndSetLayers();
	void				FindDeadMonster();
	void				RemoveMonsterFromLayer();

	void				CheckBulletLayerSizes();
	void				FindAndSetBulletLayers();
	void				FindDeadBullet();
	void				RemoveBulletFromLayer();

	void				CheckUILayerSizes();
	void				FindAndSetUILayers();
	void				FindDeadMonsters();
	void				RemoveUIFromLayer();

public:
	void				SetUpdateDoor(_bool bActive) 
	{
		activeUpdate = bActive;
	}

private:
	void				UpdateMiniMapDoor();

	
public:
	void				RemoveAllMonsters();


public:
	void				Clear();

private:
	Layer*				monsterLayers[6] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
	_wstring			layerNames[6] =
	{
		TEXT("Layer_Monster01"), TEXT("Layer_Monster02"), TEXT("Layer_Monster03"), TEXT("Layer_Monster04"), TEXT("Layer_Monster05"), TEXT("Layer_Monster06")
	};
	const _int			iLoop = 6;


	Layer*				bossLayer = nullptr;
	_wstring			bossLayerName = TEXT("Layer_Boss");

	
	Layer*				bulletLayers[4] = { nullptr,nullptr };
	_wstring			bulletLayerNames[2] =
	{
		TEXT("Layer_PlayerBullet"), TEXT("Layer_MonsterBullet")
	};


	const _int			layerSize = 1;
	_wstring			uiLayerNames[1] = { TEXT("Layer_UI_MonsterHPBG")};
	Layer*				uiLayers[1] = { nullptr };


	_bool				activeUpdate = false;

private:
	const _float		miniMapSize = 250.f;



private:
	_bool				deadSoundOnce = true;

private:
	GameInstance*		gameInstance = nullptr;

public:
	virtual void		Free() override;
};

}