#include "pch.h"
#include "SphereBounds.h"
#include "BossRock.h"
#include "GameInstance.h"
#include "Model.h"
#include "Collider.h"
#include "EffectManager.h"
#include "ParticleManager.h"
#include "Player.h"
#include "CameraFree.h"

BossRock::BossRock(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:
	Projectile(pDevice, pContext)
{
}

BossRock::BossRock(const BossRock& Prototype)
	:
	Projectile(Prototype)
{
}

HRESULT BossRock::InitializePrototype()
{
	return S_OK;
}

HRESULT BossRock::Initialize(void* pArg)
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

void BossRock::PriorityUpdate(_float fTimeDelta)
{

}

void BossRock::Update(_float fTimeDelta)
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
			gameInstance->DisablePointLight("BossRock");
		}

		ActiveFollowLighting(fTimeDelta);

		colliderRange->ActiveCol();
		colliderRange->Update(transformCom->GetWorldMatrix());
	}

	gameInstance->SetPointLightPosition("BossRock", vPos);
	colliderCom->Update(transformCom->GetWorldMatrix());
}

void BossRock::LateUpdate(_float fTimeDelta)
{
	if (active)
	{		
		if (false == colliderCom->IsEndCollision())
			gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);

		auto pObj = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("A"));
		if (pObj)
		{
			auto pCom = static_cast<Collider*>(pObj->GetComponent(TEXT("Com_Collider")));
			if (pCom)
			{
				if (colliderRange->Intersect(pCom))
				{
					if ("Player" == pCom->GetCollisionOwner()->GetObjectTag())
					{
						Player* pPlayer = static_cast<Player*>(pObj);
						pPlayer->SetDamage(20);
						colliderRange->DeActiveCol();

						auto pCam = gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("B"));
						if (pCam)
						{
							static_cast<CameraFree*>(pCam)->SetCameraEffectType(CameraFree::EFFECT_SHAKE);
						}
					}
				}
			}
		}
		// if (m_pColliderCom->Intersect())
	}
}

HRESULT BossRock::Render()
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
		colliderRange->Render();

#endif
	}

	return S_OK;
}

void BossRock::Active()
{
	active = true;

	if (colliderCom->IsEndCollision())
		colliderCom->ResetCol();


}

void BossRock::DeActvie()
{
	active = false;
	colliderCom->DeActiveCol(); // 충돌 안하겠다.
}

void BossRock::ActiveFollowLighting(_float fTimeDelta)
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

void BossRock::Fire()
{
	__super::Fire();
	colliderCom->ActiveCol();
}

HRESULT BossRock::ReadyComponents()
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

	// 바닥같은데 부딪히고 발동되는 Collider
	{

		SphereBounds::BOUND_SPHERE_DESC		ColliderDesc{};
		ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);
		ColliderDesc.fRadius = 3.f;

		if (FAILED(AddComponent(LEVEL_GLOBAL, TEXT("Prototype_Component_Collider_Sphere"), TEXT("Com_Collider_Range"), reinterpret_cast<Component**>(&colliderRange), &ColliderDesc)))
			return E_FAIL;

		if (colliderRange)
		{
			colliderRange->DeActiveCol();
		}
	}



	return S_OK;
}

HRESULT BossRock::BindShaderResources()
{
	
	if (FAILED(shaderCom->BindMatrix("g_WorldMatrix", transformCom->GetWorldMatrixPtr()))) return E_FAIL;

	_float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
	_float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

	if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix))) return E_FAIL;
	if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix))) return E_FAIL;

	return S_OK;
}

shared_ptr<BossRock> BossRock::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInstance = make_shared<BossRock>(pDevice, pContext);

	if (FAILED(pInstance->InitializePrototype()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBossRock");
		return nullptr;
	}

	return pInstance;
}

shared_ptr<GameObject> BossRock::Clone(void* pArg)
{
	auto pInstance = make_shared<BossRock>(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		SHOW_ERROR_MESSAGE("Failed to Cloned : CBossRock");
		return nullptr;
	}

	return pInstance;
}

BossRock::~BossRock()
{
	colliderRange = nullptr;
}
