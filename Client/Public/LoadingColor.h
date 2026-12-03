#pragma once
#include "ClientDefines.h"
#include "UIObject.h"

namespace Engine
{

class Shader;
class VIBufferRect;
class Texture;

}
namespace Client
{

class LoadingColor final : public UIObject
{
private:
	LoadingColor(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	LoadingColor(const LoadingColor& Prototype);
	virtual ~LoadingColor() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	HRESULT					Ready_Components();
	HRESULT					Bind_ShaderResources();	// <- Render에서 하나하나 바인딩 하는거 보기 흉하니까 따로 빼두자 240930(정)


public:
	void					SetTotLoadCnt(_int iCnt) { totalLoadCnt = iCnt; }
	_int					GetTotLoadcnt() { return totalLoadCnt; }
	void					SetcurLoadCnt(_int iCnt) { curLoadCnt = iCnt; }
	_int					GetcurLoadCnt() { return curLoadCnt; }

private:
	_int					totalLoadCnt = 0;
	_int					curLoadCnt = 0;

private:
	Shader* shaderCom = nullptr;
	VIBufferRect* viBufferCom = nullptr;
	Texture* textureCom = nullptr;


public:
	static LoadingColor* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject* Clone(void* pArg);
	virtual void			Free() override;
};

}