#include "CellLine.h"
#include "GameInstance.h"
#include "Shader.h"
#include "VIBufferLine.h"

_float4x4 CellLine::worldMatrix = {};

CellLine::CellLine(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject(pDevice, pContext)
{
}

CellLine::CellLine(const CellLine& Prototype)
    : GameObject(Prototype)
{
    if (Prototype.shader)
        shader = CreateComponent<Shader>(*Prototype.shader);
    viBuffer = CreateComponent<VIBufferLine>(device.Get(), deviceContext.Get());
    if (FAILED(viBuffer->InitializePrototype()))
        ResetRef(viBuffer);
}

HRESULT CellLine::InitializePrototype()
{
    shader = CreateComponent<Shader>(device.Get(), deviceContext.Get());
    if (FAILED(shader->InitializePrototype(TEXT("../../EngineSDK/hlsl/DebugLines.hlsl"), VTX_POS::Elements, VTX_POS::iNumElements)))
        return E_FAIL;
    viBuffer = CreateComponent<VIBufferLine>(device.Get(), deviceContext.Get());
    return viBuffer->InitializePrototype();
}

HRESULT CellLine::Initialize(void* pArg)
{
    return shader && viBuffer ? S_OK : E_FAIL;
}

void CellLine::Update(_fmatrix vWorld)
{
    XMStoreFloat4x4(&worldMatrix, vWorld);
}

void CellLine::UpdateLine(const _fvector& vStart, const _fvector& vEnd)
{
    viBuffer->UpdateLineVertices(vStart, vEnd);
}

void CellLine::SetStartEndLinePos(_fvector vStart, _fvector vEnd)
{
    XMStoreFloat3(&start, vStart);
    XMStoreFloat3(&end, vEnd);
    viBuffer->SetStartEnd(vStart, vEnd);
}

#ifdef _DEBUG
HRESULT CellLine::Render()
{
    if (FAILED(shader->BindMatrix("g_WorldMatrix", &worldMatrix)))
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shader->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;

    if (FAILED(shader->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    shader->ApplyPass(DebugLinesPass::Default);

    viBuffer->BindBufferDesc();
    viBuffer->Render();

    return S_OK;
}
#endif

shared_ptr<CellLine> CellLine::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    auto pInstance = make_shared<CellLine>(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CCellLine");
        return nullptr;
    }
    return pInstance;
}

shared_ptr<GameObject> CellLine::Clone(void* pArg)
{
    auto pInstance = make_shared<CellLine>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CCellLine");
        return nullptr;
    }

    return pInstance;
}

CellLine::~CellLine() = default;
