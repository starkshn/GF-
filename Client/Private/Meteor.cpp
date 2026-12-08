#include "pch.h"
#include "SphereBounds.h"
#include "Meteor.h"
#include "GameInstance.h"
#include "Model.h"
#include "Collider.h"
#include "EffectManager.h"
#include "ParticleManager.h"

Meteor::Meteor(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	Projectile(pDevice, pContext)
{
}

Meteor::Meteor(const Meteor& Prototype)
	:
	Projectile(Prototype)
{
}

HRESULT Meteor::InitializePrototype()
{
	return S_OK;
}

HRESULT Meteor::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(ReadyComponents()))
		return E_FAIL;

	transformCom->SetTransformState(Transform::STATE_RIGHT, _vector{ 1.f, 0.f, 0.f, 1.f });
	transformCom->SetTransformState(Transform::STATE_UP, _vector{ 0.f, 1.f, 0.f, 1.f });
	transformCom->SetTransformState(Transform::STATE_LOOK, _vector{ 0.f, 1.f, 0.f, 1.f });
	transformCom->SetTransformState(Transform::STATE_POS, _vector{ 0.f, 0.f, 0.f, 1.f });

	colliderCom->DeActiveCol();
	return S_OK;
}

void Meteor::PriorityUpdate(_float fTimeDelta)
{

}

void Meteor::Update(_float fTimeDelta)
{
	_vector vPos = transformCom->GetTransformState(Transform::STATE_POS);

	if (fire)
	{
		colliderCom->ActiveCol();
		accTime += fTimeDelta;
		if (maxMoveTime > accTime)
		{
			vPos = vPos + XMLoadFloat3(&dir) * fTimeDelta * transformCom->GetSpeed();
			transformCom->SetTransformState(Transform::STATE_POS, vPos);
		}
		else
		{
			fire = false;
			accTime = 0.f;
			DeActvie();
			gameInstance->DisablePointLight(lightName);
		}

		ActiveFollowLighting(fTimeDelta);
	}

	gameInstance->SetPointLightPosition(lightName, vPos);
	colliderCom->Update(transformCom->GetWorldMatrix());
}

void Meteor::LateUpdate(_float fTimeDelta)
{
	if (active)
	{
		if (false == colliderCom->IsEndCollision())
			gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
	}
}

HRESULT Meteor::Render()
{
	if (active)
	{
		if (FAILED(BindShaderResources()))
			return E_FAIL;

		_uint		iNumMeshes = modelCom->GetNumMeshes();
		for (_uint i = 0; i < iNumMeshes; i++)
		{
			if (FAILED(modelCom->BindMaterial(shaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE, 0))) return E_FAIL;
			shaderCom->ApplyPass(StaticMeshPass::GBuffer);
			modelCom->Render(i);
		}

#ifdef _DEBUG

		colliderCom->Render();

#endif

	}

	return S_OK;
}

void Meteor::Active()
{
	active = true;

	if (colliderCom->IsEndCollision())
		colliderCom->ResetCol();


}

void Meteor::DeActvie()
{
	active = false;
	colliderCom->DeActiveCol(); // 충돌 안하겠다.
}

void Meteor::ActiveFollowLighting(_float fTimeDelta)
{
	static _float fAcc = 0.f;
	if (fire && !colliderCom->IsEndCollision())
	{
		fAcc += fTimeDelta;
		if (fAcc >= activeCycle)
		{
			fAcc = 0.f;
			_vector vPos = transformCom->GetTransformState(Transform::STATE_POS);

			HIT_RESULT Hit = {};
			XMStoreFloat3(&Hit.vHitPos, vPos);

			Hit.vHitPos.y += 5.f;
			EffectManager::GetInstance()->ActiveEffect(EffectManager::FOLLOW_LIGHTING, Hit);

			Hit.vHitPos.y = 0.2f;
			ParticleManager::GetInstance()->ActiveParticle(ParticleManager::FOLLOW_LIGHTING_DUST, Hit);
		}
	}
}

void Meteor::Fire()
{
	__super::Fire();
	colliderCom->ActiveCol();
}

HRESULT Meteor::ReadyComponents()
{
	// Com_Shader
	{
		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Shader_VtxMesh"), TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom))))
			return E_FAIL;
	}

	// Com_Model
	{
		if (FAILED(AddComponent(LEVEL_BOSS, TEXT("Prototype_Component_Model_BossRock"), TEXT("Com_Model"), reinterpret_cast<Component**>(&modelCom))))
			return E_FAIL;
	}

	// Collider
	{
		SphereBounds::BOUND_SPHERE_DESC		ColliderDesc{};
		ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);
		ColliderDesc.fRadius = 1.5f;

		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_Sphere"), TEXT("Com_Collider"), reinterpret_cast<Component**>(&colliderCom), &ColliderDesc)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT Meteor::BindShaderResources()
{

	if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", transformCom->GetWorldMatrixPtr()))) return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix))) return E_FAIL;
	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix))) return E_FAIL;

	return S_OK;
}

shared_ptr<Meteor> Meteor::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<Meteor>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CMeteor");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> Meteor::Clone(void* pArg)
{
	auto pInstance = make_shared<Meteor>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CMeteor");
		return nullptr;
	}

	return pInstance;
}

Meteor::~Meteor() = default;
