#pragma once
#include "Component.h"

namespace Engine
{

class Shader;

class ENGINE_API Texture final : public Component
{
private:
	Texture(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Texture(const Texture& Prototype);
	virtual ~Texture() override = default;

public:
	virtual HRESULT						InitializePrototype(const _tchar* pTextureFilePath, _uint iNumTexture);
	virtual HRESULT						Initialize(void* pArg) override;
	
public:
	HRESULT								BindShaderResource(Shader* pShader, const _char* pConstantName, _uint iSRVIdx = 0);
	HRESULT								BindShaderResources(Shader* pShader, const _char* pConstantName);

private:
	_uint								numSRVs = 0;
	vector<ID3D11ShaderResourceView*>	srVs;

public:
	static Texture*					Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pTextureFilePath, _uint iNumTextures = 1);
	virtual Component*					Clone(void* pArg) override;
	virtual void						Free() override;
};

}