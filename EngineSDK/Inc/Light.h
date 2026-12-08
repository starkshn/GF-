#pragma once
#include "BaseObject.h"

namespace Engine
{

	class Shader;
	class VIBufferRect;

	class Light final : public BaseObject
	{
	public:
		Light(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~Light() override;
		static unique_ptr<Light>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const LIGHT_DESC& LightDesc);
		HRESULT						Initialize(const LIGHT_DESC& LightDesc);
		HRESULT						Render(Shader* pShader, VIBufferRect* pVIBuffer);
		void						ActiveLight() { active = true; }
		void						DeActiveLight() { active = false; }
		void						SetPointLightRange(_float fRange) { lightDesc.fRange = fRange; }
		void						SetPointLightPos(_fvector vWorldPos) { XMStoreFloat4(&lightDesc.vPosition, vWorldPos); }
		void						SetColors(const _float4& ambient, const _float4& diffuse, const _float4& specular);
		const LIGHT_DESC*			GetLightDesc() const { return &lightDesc; }
		_bool						IsActive() { return active; }

	private:
		ComPtr<ID3D11Device>		device;
		ComPtr<ID3D11DeviceContext>	deviceContext;
		LIGHT_DESC					lightDesc{};
		_bool						active = true;
		_float						maxActiveTime = 0.f;
		_float						curActivetime = 0.f;
	};

}
