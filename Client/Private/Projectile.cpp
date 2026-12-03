#include "pch.h"
#include "Projectile.h"
#include "GameInstance.h"
#include "WallAABB.h"
#include "Player.h"

Projectile::Projectile(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

Projectile::Projectile(const Projectile& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT Projectile::InitializePrototype()
{
    return S_OK;
}

HRESULT Projectile::Initialize(void* pArg)
{
    if (nullptr != pArg)
    {
        PROJECTILE_DESC* pDesc = static_cast<PROJECTILE_DESC*>(pArg);
        XMStoreFloat3(&dir, XMLoadFloat3(&pDesc->vDir));

        if (true == XMVector3Equal(XMLoadFloat3(&dir), _vector{ 0.f, 0.f, 0.f }))
            return E_FAIL;

        type = pDesc->ePJType;
    }

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    transformCom->SetTransformState(Transform::STATE_LOOK, XMLoadFloat3(&dir));

    return S_OK;
}

void Projectile::PriorityUpdate(_float fTimeDelta)
{

}


void Projectile::Update(_float fTimeDelta)
{

}

void Projectile::LateUpdate(_float fTimeDelta)
{

}

HRESULT Projectile::Render()
{
    return S_OK;
}

_bool Projectile::MoveProjectile(_float fTimeDelta)
{
    transformCom->GoFoward(fTimeDelta);
    return false;
}

void Projectile::CheckColWall()
{
    if (fire)
    {
        if (gameInstance->CheckIntersectInLayerOnlyProjectile(levelIndex, TEXT("Layer_WallAABB"), colliderCom, hitRet))
        {
            Transform* pPlayerCom = static_cast<Transform*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("A"))->GetComponent(TEXT("Com_Transform")));

            _vector vPlayerPos = pPlayerCom->GetTransformState(Transform::STATE_POS);
            _vector vBulletPos = transformCom->GetTransformState(Transform::STATE_POS);
            _vector vDir = XMVector3Normalize(vBulletPos - vPlayerPos);

            if (hitRet.pOther)
            {
                WallAABB* pWall = static_cast<WallAABB*>(hitRet.pOther);
                pWall->CalHitPosAndNormalWithType(vPlayerPos, vDir, type); 
            }
        }
    }
}

void Projectile::CheckColMonster()
{
    if (fire)
    {
        for (_int i = 0; i < 7; ++i)
        {
            if (gameInstance->CheckIntersectInLayerOnlyProjectile(levelIndex, monsterLayers[i], colliderCom, hitRet))
            {
                Transform* pPlayerCom = static_cast<Transform*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("A"))->GetComponent(TEXT("Com_Transform")));
                _vector vPlayerPos = pPlayerCom->GetTransformState(Transform::STATE_POS);
                _vector vBulletPos = transformCom->GetTransformState(Transform::STATE_POS);
                _vector vDir = XMVector3Normalize(vBulletPos - vPlayerPos);

                if (hitRet.pOther)
                {
                    MonsterBase* pMonster = static_cast<MonsterBase*>(hitRet.pOther);
                    pMonster->CalHitPosAndNormal(vPlayerPos, vDir, type);
                }
            }
        }
       
    }
}

void Projectile::CheckColPlayer()
{
    if (fire && !colliderCom->IsEndCollision())
    {
        if (gameInstance->CheckIntersectInLayerOnlyProjectile(levelIndex, TEXT("A"), colliderCom, hitRet))
        {
            if (hitRet.pOther)
            {
                Player * pPlayer = static_cast<Player*>(gameInstance->FindLastObjectInLayer(LEVEL_GLOBAL, levelIndex, TEXT("A")));

                if (pPlayer && hitRet.pOther == pPlayer)
                {
                    colliderCom->SetEndCollision();
                    pPlayer->SetDamage(10);
                }
                else
                {
                    SHOW_ERROR_MESSAGE("CProjectile::CheckColPlayer CPlayer Is NULL Error!!!");
                }
            }
        }
    }
}

void Projectile::Free()
{
    __super::Free();

    if (nullptr != shaderCom)
        SafeRelease(shaderCom);

    if (nullptr != textureCom)
        SafeRelease(textureCom);
}
