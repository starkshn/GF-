#pragma once
#include "Component.h"

namespace Engine
{

	class Shader;

	class ENGINE_API Texture final : public Component
	{
	public:
		Texture(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Texture(const Texture& Prototype);

	public:
		virtual HRESULT								InitializePrototype(const _tchar* pTextureFilePath, _uint iNumTexture);
		virtual HRESULT								Initialize(void* pArg) override;

	public:
		HRESULT										BindShaderResource(Shader* pShader, const _char* pConstantName, _uint iSRVIdx = 0);
		HRESULT										BindShaderResources(Shader* pShader, const _char* pConstantName);

	private:
		_uint										numSRVs = 0;
		vector<ComPtr<ID3D11ShaderResourceView>>	srVs;

	public:
		static unique_ptr<Texture>					Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pTextureFilePath, _uint iNumTextures = 1);
		virtual unique_ptr<Component>				Clone(void* pArg) override;
		~Texture() override;
	};

}