#pragma once
#include "BaseObject.h"
#include "Light.h"

namespace Engine
{

	class Light;
	class Shader;
	class VIBufferRect;


	class LightManager final : public BaseObject
	{
	public:
		LightManager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~LightManager() override;
		static unique_ptr<LightManager>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		HRESULT							Initialize();
		HRESULT							Render(Shader* pShader, VIBufferRect* pVIBuffer);
		HRESULT							AddLight(const LIGHT_DESC& LightDesc);
		void							SetLightColors(_uint index, const _float4& ambient, const _float4& diffuse, const _float4& specular);
		void							ActiveLight(const string& strLightName);
		void							DeActiveLight(const string& strLightName);
		void							UpdateLightPos(const string& strLightName, _fvector vWorldPos);
		void							UpdatePointLightRange(const string& strLightName, _float fRange);
		void							Clear(_uint iLevelID);
		const LIGHT_DESC*				GetLightDesc(_uint iIdx) const;
		_bool							IsActiveLight(const string& strLightName);

	private:
		Light*							FindLight(const string& strLightName);
		ComPtr<ID3D11Device>			device;
		ComPtr<ID3D11DeviceContext>		deviceContext;
		list<unique_ptr<Light>>			lights;
	};

}
