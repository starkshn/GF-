#pragma once

#include "ToolDefines.h"
#include "BaseObject.h"

namespace Engine
{

	class GameInstance;

}
namespace Tool
{

	class MainApp final : public BaseObject
	{
	public:
		MainApp();

	public:
		HRESULT						Initialize();
		void						Update(const _float& fTimeDelta);
		HRESULT						Render();

	private:
		HRESULT						SetUp_StartLevel(const LEVELID eLevelID);

	private:
		GameInstance*				gameInstance = { nullptr };
		ComPtr<ID3D11Device>		device;
		ComPtr<ID3D11DeviceContext>	deviceContext;

	public:
		static unique_ptr<MainApp>	Create();
		~MainApp() override;
	};

}