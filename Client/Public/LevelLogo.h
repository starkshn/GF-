#pragma once
#include "ClientDefines.h"
#include "Level.h"

namespace Client
{

class LevelLogo final : public Level
{
private:
	LevelLogo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~LevelLogo() = default;

public:
	virtual HRESULT			Initialize() override;
	virtual void			Update(const _float& fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	HRESULT					ReadyLayerBackGround(const _wstring& strLayerTag);

public:
	static LevelLogo*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void			Free() override;
};

}