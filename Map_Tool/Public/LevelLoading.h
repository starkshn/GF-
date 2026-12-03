#pragma once

#include "ToolDefines.h"
#include "Level.h"


namespace Tool
{

class Loader;

class LevelLoading final : public Level
{
private:
	LevelLoading(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~LevelLoading() override = default;

public:
	virtual HRESULT			Initialize(const LEVELID eNextLevelID);
	virtual void			Update(const _float& fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	LEVELID					nextLevelID = LEVEL_END;
	Loader*				loader = nullptr;

public:
	static LevelLoading*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVELID eNextLevelID);
	virtual void			Free() override;
};

}