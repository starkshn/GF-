#include "ColBoundingBox.h"
#include "Shader.h"
#include "VIBufferColCube.h"
#include "Transform.h"


ColBoundingBox::ColBoundingBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Component(pDevice, pContext)
{
    // 기본 래스터라이저 상태 설정
    D3D11_RASTERIZER_DESC rasterDesc;
    ZeroMemory(&rasterDesc, sizeof(D3D11_RASTERIZER_DESC));
    rasterDesc.FillMode = D3D11_FILL_SOLID; // 기본 상태는 솔리드
    rasterDesc.CullMode = D3D11_CULL_BACK;
    rasterDesc.FrontCounterClockwise = FALSE;
    rasterDesc.DepthBias = 0;
    rasterDesc.DepthBiasClamp = 0.0f;
    rasterDesc.SlopeScaledDepthBias = 0.0f;
    rasterDesc.MultisampleEnable = FALSE;
    rasterDesc.AntialiasedLineEnable = FALSE;

    device->CreateRasterizerState(&rasterDesc, &defaultRasterizerState);
}

ColBoundingBox::ColBoundingBox(const ColBoundingBox& Prototype)
    :
    Component(Prototype),
    shaderCom(Prototype.shaderCom),
    viBufferCom(Prototype.viBufferCom),
    defaultRasterizerState(Prototype.defaultRasterizerState)

{
    SafeAddRef(shaderCom);
    SafeAddRef(viBufferCom);
    SafeAddRef(defaultRasterizerState);
}

HRESULT ColBoundingBox::InitializePrototype(BaseObject* pShader, BaseObject* pVIBuffer)
{
    shaderCom = dynamic_cast<Shader*>(pShader);
    viBufferCom = dynamic_cast<VIBufferColCube*>(pVIBuffer);

    if (nullptr == shaderCom || nullptr == viBufferCom)
        return E_FAIL;

    return S_OK;
}

HRESULT ColBoundingBox::Initialize(void* pArg)
{
    return S_OK;
}

void ColBoundingBox::Update_Bouding_Box(Transform* pTransform)
{
    _float3 vScale = pTransform->ComputeScaled();
    _vector vPos = pTransform->GetTransformState(Transform::STATE_POS);
    _float4 vPosTemp;
    XMStoreFloat4(&vPosTemp, vPos);
    boundingBox.Center = { vPosTemp.x, vPosTemp.y, vPosTemp.z };
    boundingBox.Extents = { 0.5f * vScale.x, 0.5f * vScale.y, 0.5f * vScale.z };
}

HRESULT ColBoundingBox::Render_Bounding_Box(Transform* pTransform, _matrix viewMat, _matrix projMat)
{
    if (FAILED(pTransform->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _float4x4 viewMatrix;
    _float4x4 projMatrix;

    XMStoreFloat4x4(&viewMatrix, viewMat);
    XMStoreFloat4x4(&projMatrix, projMat);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;
    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    _float3 vR = _float3(1.f, 0.f, 0.f);
    _float3 vG = _float3(0.f, 1.f, 0.f);

    if (curPicked == true)
        shaderCom->BindRawValue("g_Color", &vR, sizeof(_float3));
    else
        shaderCom->BindRawValue("g_Color", &vG, sizeof(_float3));

    // 0 default, 1 wireframe
    shaderCom->Begin(0);

    viBufferCom->BindBufferDesc();

    viBufferCom->Render();

    deviceContext->RSSetState(defaultRasterizerState);

    return S_OK;
}

_bool ColBoundingBox::Check_Picking(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos)
{
    if (!usePicking) return false;
    if (boundingBox.Intersects(vRayOrigin, vRayDir, fDist))
    {
        _vector vPickedPos = vRayOrigin + vRayDir * fDist;
        XMStoreFloat4(&vPickingPos, vPickedPos);

        curPicked = true;

        return true;
    }
    return false;
}

ColBoundingBox* ColBoundingBox::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, BaseObject* pShader, BaseObject* pVIBuffer)
{
    ColBoundingBox* pInst = new ColBoundingBox(pDevice, pContext);

    if (FAILED(pInst->InitializePrototype(pShader, pVIBuffer)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CColBoudingBox");
        SafeRelease(pInst);
    }

    return pInst;
}

Component* ColBoundingBox::Clone(void* pArg)
{
    ColBoundingBox* pInst = new ColBoundingBox(*this);

    if (FAILED(pInst->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CColBoudingBox");
        SafeRelease(pInst);
    }

    return pInst;
}

void ColBoundingBox::Free()
{
    __super::Free();

    SafeRelease(shaderCom);
    SafeRelease(viBufferCom);
    SafeRelease(defaultRasterizerState);
}
