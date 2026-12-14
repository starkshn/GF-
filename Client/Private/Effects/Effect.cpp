#include "pch.h"
#include "Shader.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "Effect.h"
#include "GameInstance.h"


Effect::Effect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: 
	AlphaObject(pDevice, pContext)
{
}

Effect::Effect(const Effect& Prototype)
	:
	AlphaObject(Prototype)
{
}

HRESULT Effect::InitializePrototype()
{
	return S_OK;
}

HRESULT Effect::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		EFFECT_DESC* pDesc = static_cast<EFFECT_DESC*>(pArg);
		maxLifeTime = pDesc->fMaxLifeTime;
		useFrameEffect = pDesc->bUseFrameEffect;
	}
	
	return S_OK;
}

void Effect::PriorityUpdate(_float fTimeDelta)
{
	
}

void Effect::Update(_float fTimeDelta)
{
	if (useFrameEffect)
	{
		frame += 90.f * fTimeDelta;

		if (frame >= 90.f)
			frame = 0.f;

		ComputeViewZ();
	}
	else if (0.f != maxLifeTime)
	{
		if (IsActive())
		{
			accLifeTime += fTimeDelta;
			if (accLifeTime >= maxLifeTime)
			{
				accLifeTime = 0.f;
				DeActive();
			}
		}
	}
}

void Effect::LateUpdate(_float fTimeDelta)
{
	gameInstance->AddRenderObject(Renderer::RG_BLEND, this);
}

HRESULT Effect::Render()
{
	if (FAILED(BindShaderResources()))
		return E_FAIL;

	shaderCom->ApplyPass(SpriteEffectsPass::SoftIntersection);

	viBufferCom->BindBufferDesc();

	viBufferCom->Render();

	return S_OK;
}

void Effect::ForceDeActive()
{
	DeActive();
	accLifeTime = 0.f;
}

void Effect::BillBoard()
{
	_float4* pCamPos = const_cast<_float4*>(gameInstance->GetCameraPosition());
	_vector vCamPos = XMLoadFloat4(pCamPos);

	_vector vLook = XMVector3Normalize(vCamPos - transformCom->GetTransformState(Transform::STATE_POS));
	_vector vRight = XMVector3Normalize(XMVector3Cross(_vector{ 0.f, 1.f, 0.f }, vLook));
	_vector vUp = XMVector3Normalize(XMVector3Cross(vLook, vRight));

	transformCom->SetTransformState(Transform::STATE_RIGHT, vRight);
	transformCom->SetTransformState(Transform::STATE_UP, vUp);
	transformCom->SetTransformState(Transform::STATE_LOOK, vLook);
}

HRESULT Effect::ReadyComponents()
{
	/* Com_Shader */
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
		return E_FAIL;

	/* Com_VIBuffer */
	if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom))))
		return E_FAIL;

	/* Com_Texture */
	if (FAILED(AddComponent(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Texture_Effect"),
		TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
		return E_FAIL;

	return S_OK;
}

HRESULT Effect::BindShaderResources()
{
	if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
		return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
		return E_FAIL;

	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
		return E_FAIL;


	if (FAILED(textureCom->BindShaderResource(shaderCom, "g_Texture", static_cast<_uint>(frame))))
		return E_FAIL;

	if (FAILED(gameInstance->BindTextureToShader(shaderCom, "g_SceneDepthTexture", TEXT("SceneDepthTexture"))))
		return E_FAIL;

	return S_OK;
}

Effect::~Effect()
{


	shaderCom = nullptr;
	textureCom = nullptr;
	viBufferCom = nullptr;
}
