#pragma once
#include "BaseObject.h"
#include "GameInstance.h"


namespace Engine
{
	class ENGINE_API Level : public BaseObject
	{
	public:
		~Level() override;
		virtual HRESULT				Initialize();
		virtual void				Update(const _float& fTimeDelta);
		virtual HRESULT				Render();
		HRESULT						ReadyGaraMaskTexture();

	protected:
		Level(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ComPtr<ID3D11Device>		device;
		ComPtr<ID3D11DeviceContext>	deviceContext;
		GameInstance*				gameInstance = { nullptr };
	};
}
