#include "Collider.h"

#include "GameInstance.h"
#include "BoundingAABB.h"
#include "GameObject.h"


Collider::Collider(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Component(pDevice, pContext)
{
}

Collider::Collider(const Collider& Prototype)
    :
    Component(Prototype),
    type(Prototype.type)
#ifdef _DEBUG
    ,
    batch(Prototype.batch),
    effect(Prototype.effect),
    inputLayout(Prototype.inputLayout)
#endif
{
#ifdef _DEBUG
    SafeAddRef(inputLayout);
#endif
}

HRESULT Collider::InitializePrototype(COLLIDER_TYPE eType)
{
    type = eType;

#ifdef _DEBUG

    // 박스, 구를 그려내기 위한 객체들을 선언해 놓는다.
    batch = new PrimitiveBatch<VertexPositionColor>(deviceContext.Get());     // VB, IB를 대체하는 객체
    effect = new BasicEffect(device.Get());                             // Shader를 대체하는 객체

    const void* pShaderByteCode = nullptr;
    size_t      iShaderBytecodeLength = 0;

    // !텍스쳐가 우선시 되기 때문에 Color를 우선 하겠다고 GetVertexShaderBytecode를 호출하기 이전에 호출 해야한다.
    effect->SetVertexColorEnabled(true);
    effect->GetVertexShaderBytecode(&pShaderByteCode, &iShaderBytecodeLength);

    // 렌더링 파이프 라인을 거쳐서 충돌체도 렌더가 되어야 하기때문에 IA를 만들어준다.
    if (FAILED(device->CreateInputLayout(VertexPositionColor::InputElements, VertexPositionColor::InputElementCount, pShaderByteCode, iShaderBytecodeLength, &inputLayout)))
        return E_FAIL;

#endif

    return S_OK;
}

HRESULT Collider::Initialize(void* pArg)
{
    if (nullptr != pArg)
    {
        Bounding::BOUND_DESC* pDesc = static_cast<Bounding::BOUND_DESC*>(pArg);
        
        switch (type)
        {
        case Engine::Collider::TYPE_SPHERE:
            bounding = SphereBounds::Create(device.Get(), deviceContext.Get(), pDesc);
            break;
        case Engine::Collider::TYPE_AABB:
            bounding = BoundingAABB::Create(device.Get(), deviceContext.Get(), pDesc);
            break;
        case Engine::Collider::TYPE_OBB:
            bounding = BoundingOBB::Create(device.Get(), deviceContext.Get(), pDesc);
            break;
        case Engine::Collider::TYPE_END:
            break;
        default:
            break;
        }
    }

    return S_OK;
}

void Collider::Update(_fmatrix WorldMatrix)
{
    if (bounding == nullptr)
        return;

#ifdef _DEBUG
    if (nullptr == bounding)
        return;
#endif

    bounding->Update(WorldMatrix);
}

#ifdef _DEBUG

HRESULT Collider::Render()
{
    // 241115 기준으로 POINT INSTANCE에서 GS를 사용중이기 때문에 내가 직접만든 쉐이더를 통해서 Font는 렌더하지 않아 GS를 쓰지 않겠다고 명시함
    deviceContext->GSSetShader(nullptr, nullptr, 0);

    effect->SetWorld(XMMatrixIdentity());
    effect->SetView(gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_VIEW));
    effect->SetProjection(gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_PROJ));

    effect->Apply(deviceContext.Get());
    deviceContext->IASetInputLayout(inputLayout);

    batch->Begin();

    bounding->Render(batch);

    batch->End();

    return S_OK;
}

HRESULT Collider::Render(_fvector vColor)
{
    deviceContext->GSSetShader(nullptr, nullptr, 0);

    effect->SetWorld(XMMatrixIdentity());
    effect->SetView(gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_VIEW));
    effect->SetProjection(gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_PROJ));
    effect->SetEmissiveColor(vColor);

    effect->Apply(deviceContext.Get());
    deviceContext->IASetInputLayout(inputLayout);

    batch->Begin();

    bounding->Render(batch);

    batch->End();

    // m_pEffect->SetEmissiveColor(vColor);

    return S_OK;
}

#endif

_bool Collider::Intersect(const Collider* pOtherColiider)
{
    return bounding->Intersect(pOtherColiider->type, pOtherColiider->bounding);
}

// Bullet이 해당함수 호출시 pSrc는 상대방(Wall)이 된다. this = CBullet
_bool Collider::Intersect(const Collider* pSrc, HIT_RESULT& HitResult)
{
    if (bounding->Intersect(pSrc->type, pSrc->bounding, HitResult))
    {
        if (this->owner && pSrc->owner)
        {
            string strSrcObjTag = this->owner->GetObjectTag();
            string strOtherObjTag = pSrc->owner->GetObjectTag();

            if (strSrcObjTag == "WallAABB")
            {
                // TODO..??
                HitResult.pOther = (void*)(this->owner);

                if (strOtherObjTag == "PlayerBullet")
                    const_cast<Collider*>(pSrc)->SetEndCollision();
                return true;
            }
            else if (strSrcObjTag == "Monster")
            {
                HitResult.pOther = (void*)(this->owner);

                if (strOtherObjTag == "PlayerBullet")
                    const_cast<Collider*>(pSrc)->SetEndCollision();
                return true;
            }
            else if (strSrcObjTag == "Player")
            {
                HitResult.pOther = (void*)(this->owner);

                if (strOtherObjTag == "MonsterBullet")
                    const_cast<Collider*>(pSrc)->SetEndCollision();
                return true;
            }
            else
                return false;
        }
        else
        {
            if (!IsEndCollision())
            {
                HitResult.pOther = (void*)(pSrc->owner);
                SetEndCollision();
            }
            return true;
        }
    }
    return false;
}

_bool Collider::IntersectOnlyProjectile(Collider* pProjectileColiider, HIT_RESULT& HitResult)
{
    if (bounding->Intersect(pProjectileColiider->type, pProjectileColiider->bounding, HitResult))
    {
        if (pProjectileColiider->IsEndCollision())
            return false;

        HitResult.pOther = this->owner;
        pProjectileColiider->SetEndCollision();
        return true;
    }
    return false;
}

_bool Collider::Intersect(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos)
{
    return bounding->Intersect(vRayOrigin, vRayDir, fDist, vPickingPos);
}

Collider* Collider::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, COLLIDER_TYPE eType)
{
    Collider* pInstance = new Collider(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype(eType)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CCollider");
        SafeRelease(pInstance);
    }
    return pInstance;
}

unique_ptr<Component> Collider::Clone(void* pArg)
{
    auto pInstance = CreateComponent<Collider>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CCollider");
        return nullptr;
    }

    return pInstance;
}

Collider::~Collider()
{

    SafeRelease(bounding);

    if (false == isCloned)
    {
#ifdef _DEBUG
        SafeDelete(batch);
        SafeDelete(effect);
#endif
    }

#ifdef _DEBUG
    SafeRelease(inputLayout);
#endif
}
