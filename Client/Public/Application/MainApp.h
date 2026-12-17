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
#ifdef _DEBUG
	class LevelTrailTest;
#endif

	class MainApp final : public BaseObject
	{
	public:
		MainApp();

	public:
		HRESULT							Initialize();
		void							Update(_float fTimeDelta);
		HRESULT							Render();

	private:
		HRESULT							SetUpStartLevel(const LEVELID eLevelID);

	private:
		HRESULT							ReadyLoadUI();

	private:
		HRESULT							GenerateTestNavigation();
		HRESULT							LoadFonts();

	private:
		GameInstance*					gameInstance = { nullptr };
		ComPtr<ID3D11Device>			device;
		ComPtr<ID3D11DeviceContext>		deviceContext;

#ifdef _DEBUG
	private:
		bool							showOutlineStrip = false;
		int								stripMode = 0;
		int								stripSize = 100;
		unique_ptr<RenderTargetPreview>	renderTargetPreview;
		unique_ptr<LevelTrailTest>		trailTest;
		void							RenderImgui();
#endif
		_float							timeAcc = {};
		_tchar							fps[MAX_PATH] = TEXT("FPS : --");
		_uint							numDraw = {};

		_bool							distortionKeyDown = false;
		_bool							glowKeyDown = false;
		_bool							frameLimitKeyDown = false;
		_bool							fpsKeyDown = false;
		_bool							showFps = true;
		_bool							fpsLimitMode = true;
		GameObject*						back = nullptr;

	public:
		static unique_ptr<MainApp>		Create();
		~MainApp() override;
	};

}