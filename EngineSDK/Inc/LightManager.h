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

	public:
		const LIGHT_DESC*				GetLightDesc(_uint iIdx) const;

	public:
		HRESULT							Initialize();
		HRESULT							AddLight(const LIGHT_DESC& LightDesc);
		HRESULT							Render(Shader* pShader, VIBufferRect* pVIBuffer);

	public:
		_bool							IsActiveLight(const string& strLightName);
		void							ActiveLight(const string& strLightName);
		void							DeActiveLight(const string& strLightName);

		void							UpdateLightPos(const string& strLightName, _fvector vWorldPos);
		void							UpdatePointLightRange(const string& strLightName, _float fRange);

	private:
		Light*							FindLight(const string& strLightName);

	public:
		void							Clear(_uint iLevelID);

	private:
		ComPtr<ID3D11Device>			device;
		ComPtr<ID3D11DeviceContext>		deviceContext;
		list<unique_ptr<Light>>			lights;

	public:
		static unique_ptr<LightManager>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~LightManager() override;
	};

}