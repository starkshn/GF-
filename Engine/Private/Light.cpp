#include "Light.h"
#include "Shader.h"
#include "VIBufferRect.h"

Light::Light(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	device{ pDevice },

	deviceContext{ pContext }
{
}

HRESULT Light::Initialize(const LIGHT_DESC& LightDesc)
{
	lightDesc = LightDesc;

	return S_OK;
}

void Light::SetColors(const _float4& ambient, const _float4& diffuse, const _float4& specular)
{
	lightDesc.vAmbient = ambient;
	lightDesc.vDiffuse = diffuse;
	lightDesc.vSpecular = specular;
}

HRESULT Light::Render(Shader* pShader, VIBufferRect* pVIBuffer)
{
	DeferredRenderingPass lightPass = DeferredRenderingPass::DirectionalLight;

	if (LIGHT_DESC::TYPE_DIRECTIONAL == lightDesc.eType)
	{
		if (FAILED(pShader->BindRawValue("g_vLightDir", &lightDesc.vDirection, sizeof _float4)))
			return E_FAIL;

		lightPass = DeferredRenderingPass::DirectionalLight;
	}
	else if (LIGHT_DESC::TYPE_POINT == lightDesc.eType)
	{
		if (FAILED(pShader->BindRawValue("g_vLightPos", &lightDesc.vPosition, sizeof _float4)))
			return E_FAIL;

		if (FAILED(pShader->BindRawValue("g_fLightRange", &lightDesc.fRange, sizeof _float)))
			return E_FAIL;

		lightPass = DeferredRenderingPass::PointLight;
	}

	if (FAILED(pShader->BindRawValue("g_vLightDiffuse", &lightDesc.vDiffuse, sizeof _float4)))
		return E_FAIL;

	if (FAILED(pShader->BindRawValue("g_vLightAmbient", &lightDesc.vAmbient, sizeof _float4)))
		return E_FAIL;

	if (FAILED(pShader->BindRawValue("g_vLightSpecular", &lightDesc.vSpecular, sizeof _float4)))
		return E_FAIL;

	if (FAILED(pShader->ApplyPass(lightPass)))
		return E_FAIL;

	return pVIBuffer->Render();;
}

unique_ptr<Light> Light::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const LIGHT_DESC& LightDesc)
{
	auto pInstance = make_unique<Light>(pDevice, pContext);

	if (FAILED(pInstance->Initialize(LightDesc)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CLight");
		return nullptr;
	}

	return pInstance;
}

Light::~Light() = default;
