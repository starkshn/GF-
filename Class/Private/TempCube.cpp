#include "TempCube.h"
#include "GameInstance.h"
#include "Transform.h"
#include "LevelTool.h"
#include "ColBoundingBox.h"



TempCube::TempCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

TempCube::TempCube(const TempCube& Prototype)
    :
    GameObject(Prototype)
{
}

HRESULT TempCube::InitializePrototype()
{
    return S_OK;
}

HRESULT TempCube::Initialize(void* pArg)
{
    if (__super::Initialize(pArg))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    transformCom->SetTransformState(Transform::STATE_POS, _vector{ 5.f, 0.f, 0.f, 1.f });

    return S_OK;
}

void TempCube::PriorityUpdate(_float fTimeDelta)
{
    
}

void TempCube::Update(_float fTimeDelta)
{
    boundingBox->Update_Bouding_Box(transformCom);
}

void TempCube::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT TempCube::Render()
{
    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(boundingBox->Render_Bounding_Box(transformCom, XMLoadFloat4x4(&viewMatrix), XMLoadFloat4x4(&projMatrix))))
        return E_FAIL;

    return S_OK;
}

HRESULT TempCube::Ready_Components()
{
    // Com_Texture
    {
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Logo"), TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom))))
            return E_FAIL;
    }

    // Com_BoudingBox
    {
        if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_BoundingBox"), TEXT("Com_BoundingBox"), reinterpret_cast<Component**>(&boundingBox))))
            return E_FAIL;
    }


    return S_OK;
}

TempCube* TempCube::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    TempCube* pInst = new TempCube(pDevice, pContext);

    if (FAILED(pInst->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTempCube");
        SafeRelease(pInst);
    }

    return pInst;
}

GameObject* TempCube::Clone(void* pArg)
{
    TempCube* pInst = new TempCube(*this);

    if (FAILED(pInst->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTempCube");
        SafeRelease(pInst);
    }

    return pInst;
}

void TempCube::Free()
{
    __super::Free();

    SafeRelease(textureCom);
    SafeRelease(boundingBox);
}
