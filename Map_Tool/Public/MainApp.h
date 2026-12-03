#pragma once

#include "ToolDefines.h"
#include "Base.h"

namespace Engine
{

class GameInstance;

}
namespace Tool
{

class MainApp final : public Base
{
private:
	MainApp();
	virtual ~MainApp() = default;

public:
	HRESULT					Initialize();
	void					Update(const _float& fTimeDelta);
	HRESULT					Render();

private:
	HRESULT					SetUp_StartLevel(const LEVELID eLevelID);

private:
	GameInstance*			gameInstance = { nullptr };
	ID3D11Device*			device = { nullptr };
	ID3D11DeviceContext*	deviceContext = { nullptr };

public:
	static MainApp*		Create();
	virtual void			Free() override;
};

}