#pragma once
#include "BaseObject.h"
#include "GameInstance.h"


namespace Engine
{


class ENGINE_API Level : public BaseObject
{
protected:
	Level(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~Level() = default;

public:
	virtual HRESULT			Initialize();
	virtual void			Update(const _float& fTimeDelta);
	virtual HRESULT			Render();


public:
	HRESULT					ReadyGaraMaskTexture();

protected:
	ID3D11Device*			device = { nullptr };
	ID3D11DeviceContext*	deviceContext = { nullptr };
	GameInstance*			gameInstance = { nullptr };

public:
	virtual void			Free() override;
};

}