#pragma once

#include "ClientDefines.h"
#include "BaseObject.h"
#include "GameObject.h"

namespace Engine
{
class GameInstance;
}
#ifdef _DEBUG
class RenderTargetPreview;
#endif

namespace Client
{

class MainApp final : public BaseObject
{
private:
	MainApp();
	virtual ~MainApp() = default;

public:
	HRESULT					Initialize();
	void					Update(_float fTimeDelta);
	HRESULT					Render();

private:
	HRESULT					SetUpStartLevel(const LEVELID eLevelID);

private:
	HRESULT					ReadyLoadUI();

private:
	HRESULT					GenerateTestNavigation();
    HRESULT LoadFonts();

private:
	GameInstance*			gameInstance = { nullptr };
	ID3D11Device*			device = { nullptr };
	ID3D11DeviceContext*	deviceContext = { nullptr };

#ifdef _DEBUG
private:
	RenderTargetPreview* renderTargetPreview = nullptr;
	bool showRenderTargets = true;
	_float						timeAcc = {};
	_tchar						fps[MAX_PATH] = {};
	_uint						numDraw = {};

#endif

	_bool distortionKeyDown = false;
	_bool glowKeyDown = false;
	GameObject*				back = nullptr;

public:
	static MainApp*		Create();
	virtual void			Free() override;
};

}