#pragma once
#include "Component.h"
#include "ShaderPass.h"

namespace Engine
{

	class ENGINE_API Shader final : public Component
	{
	public:
		Shader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Shader(const Shader& Prototype);

	public:
		virtual HRESULT						InitializePrototype(const _tchar* pShaderFilePath, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements);
		virtual HRESULT						Initialize(void* pArg) override;

	public:
		HRESULT								Begin(_uint iPassIdx);

		template <typename TPass>
		HRESULT								ApplyPass(TPass pass) { return Begin(static_cast<_uint>(pass)); }

		HRESULT								BindRawValue(const _char* pConstantName, const void* pData, _uint iLenth); // 상수 이름, pData(아무 데이터나 받겠다), 데이터의 길이 (241080)
		HRESULT								BindMatrix(const _char* pConstantName, const _float4x4* pMatrix);
		HRESULT								BindMatrices(const _char* pConstantName, const _float4x4* pMatrix, _uint iNumMatrices);
		HRESULT								BindSRV(const _char* pConstantName, ID3D11ShaderResourceView* pSRV);
		HRESULT								BindSRVs(const _char* pConstantName, ID3D11ShaderResourceView** ppSRV, _uint NumSRVs);




	public:
		// Temp
		HRESULT								Bind_Val(const _char* pConstantName, const _float fVal);
		HRESULT								Bind_Val_Test(const _char* pConstantName, _fvector vDir);

	private:
		ComPtr<ID3DX11Effect>				effect;
		_uint								numLayouts = 0;				// pass의 개수와 같다 생각해도 된다.
		vector<ComPtr<ID3D11InputLayout>>	inputLayouts;

	public:
		static unique_ptr<Shader>			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pShaderFilePath, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements);
		virtual unique_ptr<Component>		Clone(void* pArg) override;
		~Shader() override;
	};

}