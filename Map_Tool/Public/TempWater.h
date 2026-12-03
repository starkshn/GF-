#pragma once
#include "ToolDefines.h"
#include "GameObject.h"

namespace Engine
{

class Shader;
class VIBufferTempWater;
class Texture;

}
namespace Tool
{

class TempWater final : public GameObject
{
private:
	TempWater(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	TempWater(const TempWater& Prototype);
	virtual ~TempWater() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	HRESULT					Ready_Components();
	HRESULT					Bind_ShaderResources();

public:
	void					Reset_Vtx_Cnt(_int iCntX, _int iCntZ);

	
	void					Set_Light_Direction(_fvector vDir) { XMStoreFloat4(&lightDir, vDir); }
	void					Set_Light_Diffuse(_fvector vDiffuse) { XMStoreFloat4(&lightDiffuse, vDiffuse); }
	void					Set_Light_Ambient(_fvector vAmbient) { XMStoreFloat4(&lightAmbient, vAmbient); }
	void					Set_Light_Specular(_fvector vSpecular) { XMStoreFloat4(&lightSpecular, vSpecular); }
	void					Set_Light_Specular_P(_float fP) { p = fP; }

	void					Set_TempWater_Ambient(_fvector vAmbient) { XMStoreFloat4(&tempWaterAmbient, vAmbient); }


private:
	Shader*				shaderCom = nullptr;
	VIBufferTempWater*	viBufferCom = nullptr;
	Texture*				textureCom = nullptr;

private:
	_float4					lightDir = { 0.f, 0.f, 0.f, 0.f };
	_float4					lightDiffuse = { 1.f, 1.f, 1.f, 1.f };
	_float4					lightAmbient = { 1.f, 1.f, 1.f, 1.f };
	_float4					lightSpecular = { 1.f, 1.f, 1.f, 1.f };

	_float4					tempWaterAmbient = { 1.f, 1.f, 1.f, 1.f };

	_float					p = 50.f;


public:
	static TempWater*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;
};

}