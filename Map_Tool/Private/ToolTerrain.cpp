#include "ToolTerrain.h"
#include "GameInstance.h"
#include "CameraMatrices.h"
#include "Transform.h"
#include <DirectXCollision.h>
#include <DirectXMath.h>
#include <iostream>
using namespace DirectX::TriangleTests;

ToolTerrain::ToolTerrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    GameObject{ pDevice, pContext }
{

}

ToolTerrain::ToolTerrain(const ToolTerrain& Prototype)
    :
    GameObject(Prototype)
{

}

HRESULT ToolTerrain::InitializePrototype()
{
    return S_OK;
}

HRESULT ToolTerrain::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(nullptr)))
        return E_FAIL;

    if (FAILED(ReadyComponents()))
        return E_FAIL;

    return S_OK;
}

void ToolTerrain::PriorityUpdate(_float fTimeDelta)
{
    
}

void ToolTerrain::Update(_float fTimeDelta)
{
    transformCom->SetTransformState(Transform::STATE_POS, _vector{ 50.f, 0.f, 0.f, 1.f });
}

void ToolTerrain::LateUpdate(_float fTimeDelta)
{
    gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
}

HRESULT ToolTerrain::Render()
{
    if (FAILED(BindShaderResources()))
        return E_FAIL;

    shaderCom->Begin(0);

    viBufferCom->BindBufferDesc();

    viBufferCom->Render();

    return S_OK;
}

HRESULT ToolTerrain::ReadyComponents()
{
    /* Com_Shader */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxNorTex_Terrain_Brush"),
        TEXT("Com_Shader"), reinterpret_cast<Component**>(&shaderCom)))) return E_FAIL;

    /* Com_VIBuffer */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_Terrain"),
        TEXT("Com_VIBuffer"), reinterpret_cast<Component**>(&viBufferCom)))) return E_FAIL;

    /* Com_Texture */
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Terrain"),
        TEXT("Com_Texture"), reinterpret_cast<Component**>(&textureCom[TYPE_DIFFUSE])))) return E_FAIL;

    // Com_Texture_Mask
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Terrain_Mask"), TEXT("Com_Texture_Mask"), reinterpret_cast<Component**>(&textureCom[TYPE_MASK])))) return E_FAIL;

    // Com_Texture_Brush
    if (FAILED(AddComponent(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Terrain_Brush"), TEXT("Com_Texture_Brush"), reinterpret_cast<Component**>(&textureCom[TYPE_BRUSH])))) return E_FAIL;

    return S_OK;
}

HRESULT ToolTerrain::BindShaderResources()
{
    if (FAILED(transformCom->BindShaderResource(shaderCom, "g_WorldMatrix")))
        return E_FAIL;

    _float4x4 viewMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_VIEW);
    _float4x4 projMatrix = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::DTS::D3DTS_PROJ);

    if (FAILED(shaderCom->BindMatrix("g_ViewMatrix", &viewMatrix)))
        return E_FAIL;
    if (FAILED(shaderCom->BindMatrix("g_ProjMatrix", &projMatrix)))
        return E_FAIL;

    
    const LIGHT_DESC* pLightDesc = gameInstance->GetLightDesc(0);

    if (FAILED(shaderCom->BindRawValue("g_vLightDir", &pLightDesc->vDirection, sizeof(_float4))))
        return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_vLightDiffuse", &pLightDesc->vDiffuse, sizeof(_float4))))
        return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_vLightAmbient", &pLightDesc->vAmbient, sizeof(_float4))))
        return E_FAIL;
    if (FAILED(shaderCom->BindRawValue("g_vLightSpecular", &pLightDesc->vSpecular, sizeof(_float4))))
        return E_FAIL;

    if (FAILED(shaderCom->BindRawValue("g_vCamPosition", gameInstance->GetCameraPosition(), sizeof(_float4)))) return E_FAIL;

    if (FAILED(textureCom[TYPE_DIFFUSE]->BindShaderResources(shaderCom, "g_DiffuseTexture")))
        return E_FAIL;

    if (FAILED(textureCom[TYPE_MASK]->BindShaderResource(shaderCom, "g_MaskTexture")))
        return E_FAIL;

    if (FAILED(textureCom[TYPE_BRUSH]->BindShaderResource(shaderCom, "g_BrushTexture")))
        return E_FAIL;

    return S_OK;
}


_bool ToolTerrain::Check_Picking(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos, GameObject** ppObj)
{
    _uint       iVertexCntZ = viBufferCom->GetVerticesZ();
    _uint       iVertexCntX = viBufferCom->GetVerticesX();

    _vector vPos = transformCom->GetTransformState(Transform::STATE_POS);
    _float4 vPosTemp;
    XMStoreFloat4(&vPosTemp, vPos);

    // 결과
    _bool       bRet = false;

    const vector<VTX_NORTEX>& vertices = viBufferCom->GetVerticesVector();

    for (_uint z = 0; z < iVertexCntZ - 1; ++z)
    {
        for (_uint x = 0; x < iVertexCntX - 1; ++x)
        {
            _uint idx = z * iVertexCntX + x;
            _uint indices[] = { idx + iVertexCntX , idx + iVertexCntX + 1, idx + 1, idx };

            _vector p0 = XMVectorSet(vertices[indices[0]].vPosition.x, vertices[indices[0]].vPosition.y, vertices[indices[0]].vPosition.z, 1.f);
            _vector p1 = XMVectorSet(vertices[indices[1]].vPosition.x, vertices[indices[1]].vPosition.y, vertices[indices[1]].vPosition.z, 1.f);
            _vector p2 = XMVectorSet(vertices[indices[2]].vPosition.x, vertices[indices[2]].vPosition.y, vertices[indices[2]].vPosition.z, 1.f);
            _vector p3 = XMVectorSet(vertices[indices[3]].vPosition.x, vertices[indices[3]].vPosition.y, vertices[indices[3]].vPosition.z, 1.f);

            // inline bool XM_CALLCONV Intersects(FXMVECTOR Origin, FXMVECTOR Direction, FXMVECTOR V0, GXMVECTOR V1, HXMVECTOR V2, float& Dist)
            bRet = Intersects(vRayOrigin, vRayDir, p0, p1, p2, fDist);

            if (bRet)
            {
                _vector vColPos = vRayOrigin + vRayDir * fDist;
                XMStoreFloat4(&vPickingPos, vColPos);

                // debug
                {
                    _float4 vTempPos;
                    XMStoreFloat4(&vTempPos, vColPos);
                    cout << vTempPos.x << ' ' << vTempPos.y << ' ' << vTempPos.z << ' ' << endl;
                }

                *ppObj = this;
                return bRet;
            }


            bRet = Intersects(vRayOrigin, vRayDir, p0, p2, p3, fDist);

            if (bRet)
            {
                _vector vColPos = vRayOrigin + vRayDir * fDist;
                XMStoreFloat4(&vPickingPos, vColPos);

                // debug
                {
                    _float4 vTempPos;
                    XMStoreFloat4(&vTempPos, vColPos);
                    cout << vTempPos.x << ' ' << vTempPos.y << ' ' << vTempPos.z << ' ' << endl;
                }

                *ppObj = this;
                return bRet;
            }
        }
    }

    return false;
}

_bool ToolTerrain::Picking(_int iScreenX, _int iScreenY, _float4& vPickPos, _float& fDistance)
{
    // 뷰, 투영(원근) 행렬을 얻어온다.
    _matrix     viewMatrix = gameInstance->GetTransformMatrix(CameraMatrices::DTS::D3DTS_VIEW);
    _matrix     projMatrix = gameInstance->GetTransformMatrix(CameraMatrices::DTS::D3DTS_PROJ);

    // 마우스 클릭 위치를 NDC로 변환
    _float      mouseNDCX = (_float(iScreenX) / _float(g_iWinSizeX)) * 2.f - 1.f; // -1.0 ~ 1.0
    _float      mouseNDCY = 1.f - (_float(iScreenY) / _float(g_iWinSizeY)) * 2.f; // -1.0 ~ 1.0

    // 뷰, 투영 역행렬 계산
    _matrix     invV = XMMatrixInverse(nullptr, viewMatrix);
    _matrix     invP = XMMatrixInverse(nullptr, projMatrix);

    // _matrix     invVP = XMMatrixInverse(nullptr, XMMatrixMultiply(viewMatrix, projMatrix));
    _matrix     invVP = invP * invV;

    // NDC를 월드 공간으로 변환
    // NDC상에서 가장 가까운 곳과 가장 먼 곳의 좌표를 잡아준다.
    _vector     vNearPoint = XMVectorSet(mouseNDCX, mouseNDCY, 0.f, 1.f);
    _vector     vFarPoint = XMVectorSet(mouseNDCX, mouseNDCY, 1.f, 1.f);
    
    // 이 두 점을 빼면 Ray가 나온다.
    _vector     vWorldNear = XMVector3TransformCoord(vNearPoint, invVP);
    _vector     vWorldFar = XMVector3TransformCoord(vFarPoint, invVP);

    // 뷰 스페이스 변환 행렬의 역행렬의 3행 성분이 카메라 월드 위치이다.
    _matrix     vInvView = XMMatrixInverse(nullptr, viewMatrix);
    _vector     vRayOrigin = vInvView.r[3];
    XMVectorSetW(vRayOrigin, 1.f);

    _float4 vPos;
    XMStoreFloat4(&vPos, vRayOrigin);

    // Ray의 방향을 구해준다.
    _vector     vRayDir = XMVector3Normalize(XMVectorSubtract(vWorldFar, vWorldNear));

    _float4     vRayTemp;
    XMStoreFloat4(&vRayTemp, vRayDir);
    
    _uint       iVertexCntZ = viBufferCom->GetVerticesZ();
    _uint       iVertexCntX = viBufferCom->GetVerticesX();

    // 결과
    _bool       bRet = false;

    const vector<VTX_NORTEX>& vertices = viBufferCom->GetVerticesVector();

    _float      fDist = 0.f;

    for (_uint z = 0; z < iVertexCntZ - 1; ++z)
    {
        for (_uint x = 0; x < iVertexCntX - 1; ++x)
        {
            _uint idx = z * iVertexCntX + x;
            _uint indices[] = { idx + iVertexCntX , idx + iVertexCntX + 1, idx + 1, idx };
            
            _vector p0 = XMVectorSet(vertices[indices[0]].vPosition.x, vertices[indices[0]].vPosition.y, vertices[indices[0]].vPosition.z, 1.f);
            _vector p1 = XMVectorSet(vertices[indices[1]].vPosition.x, vertices[indices[1]].vPosition.y, vertices[indices[1]].vPosition.z, 1.f);
            _vector p2 = XMVectorSet(vertices[indices[2]].vPosition.x, vertices[indices[2]].vPosition.y, vertices[indices[2]].vPosition.z, 1.f);
            _vector p3 = XMVectorSet(vertices[indices[3]].vPosition.x, vertices[indices[3]].vPosition.y, vertices[indices[3]].vPosition.z, 1.f);

            // inline bool XM_CALLCONV Intersects(FXMVECTOR Origin, FXMVECTOR Direction, FXMVECTOR V0, GXMVECTOR V1, HXMVECTOR V2, float& Dist)
            bRet = Intersects(vRayOrigin, vRayDir, p0, p1, p2, fDist);

            if (bRet)
            {

                _vector vColPos = vRayOrigin + vRayDir * fDist;

                _float4 vTempPos;
                XMStoreFloat4(&vTempPos, vColPos);
                // TODO
                // - TempCube 스폰한다.

                cout << vTempPos.x << ' ' << vTempPos.y << ' ' << vTempPos.z << ' ' << endl;

                // m_pGameInstance->Add_GameObject_To_Layer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_TempCube"), _uint(LEVEL_TOOL), strLayerTag, nullptr)))

                gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_TempCube"), _uint(LEVEL_TOOL), TEXT("Layer_TempCube"), XMFLOAT3{ vTempPos.x, vTempPos.y, vTempPos.z }, nullptr);
            }


            bRet = Intersects(vRayOrigin, vRayDir, p0, p2, p3, fDist);

            if (bRet)
            {
                _vector vColPos = vRayOrigin + vRayDir * fDist;
                _float4 vTempPos;
                XMStoreFloat4(&vTempPos, vColPos);
                cout << vTempPos.x << ' ' << vTempPos.y << ' ' << vTempPos.z << ' ' << endl;

                gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_TempCube"), _uint(LEVEL_TOOL), TEXT("Layer_TempCube"), XMFLOAT3{ vTempPos.x, vTempPos.y, vTempPos.z }, nullptr);

                // TODO
                // - TempCube 스폰한다.
            }
        }
    }

    return bRet;
}

ToolTerrain* ToolTerrain::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    ToolTerrain* pInstance = new ToolTerrain(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTool_Terrain");
        SafeRelease(pInstance);
    }

    return pInstance;
}

GameObject* ToolTerrain::Clone(void* pArg)
{
    ToolTerrain* pInstance = new ToolTerrain(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTool_Terrain");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void ToolTerrain::Free()
{
    __super::Free();

    SafeRelease(shaderCom);

    for (auto& pTextureCom : textureCom)
        SafeRelease(pTextureCom);

    SafeRelease(viBufferCom);
}
