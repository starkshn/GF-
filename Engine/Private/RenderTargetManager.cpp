#include "RenderTargetManager.h"
#include "RenderTarget.h"

RenderTargetManager::RenderTargetManager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    device(pDevice),
    deviceContext(pContext)
{
    SafeAddRef(device);
    SafeAddRef(deviceContext);
}

HRESULT RenderTargetManager::Initialize()
{
    return S_OK;
}

HRESULT RenderTargetManager::CreateTexture(const _wstring& strTargetTag, _uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor)
{
    if (nullptr != FindRenderTarget(strTargetTag))
        return E_FAIL;

    RenderTarget* pRenderTarget = RenderTarget::Create(device, deviceContext, iWidth, iHeight, ePixelFormat, vClearColor);
    if (nullptr == pRenderTarget)
        return E_FAIL;

    renderTargets.emplace(strTargetTag, pRenderTarget);
    return S_OK;
}

HRESULT RenderTargetManager::AddRenderTargetToGroup(const _wstring& strMRTTag, const _wstring& strTargetTag)
{
    RenderTarget* pRenderTarget = FindRenderTarget(strTargetTag);
    if (nullptr == pRenderTarget)
        return E_FAIL;
    
    list<RenderTarget*>* pMRTList = FindRenderTargetGroup(strMRTTag);
    if (nullptr == pMRTList)
    {
        list<RenderTarget*> MRTList = { pRenderTarget };
        renderTargetGroups.emplace(strMRTTag, MRTList);
    }
    else
        pMRTList->push_back(pRenderTarget);

    SafeAddRef(pRenderTarget);

    return S_OK;
}

HRESULT RenderTargetManager::BeginRenderTargetGroup(const _wstring& strMRTTag, ID3D11DepthStencilView* pDSV, _bool bIsClear)
{
    // 모아놓은 RTV들을 장치에 바인딩한다.
    list<RenderTarget*>* pMRTList = FindRenderTargetGroup(strMRTTag);
    if (nullptr == pMRTList || pMRTList->empty() || pMRTList->size() > D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT)
        return E_FAIL;

    // 현재 1번의 RTV, DSV를 가져온다.
    deviceContext->OMGetRenderTargets(1, &previousRenderTargetView, &previousDepthStencilView);

    ID3D11RenderTargetView* pRenderTargets[8] = { nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr };
    
    _uint iNumRenderTargets = 0;
    
    for (auto& pRT : *pMRTList)
    {
        // 그리기전에 vClearColor로 밀어야한다.
        if (bIsClear)
            pRT->Clear();
        pRenderTargets[iNumRenderTargets++] = pRT->GetRTV();
    }

    if (nullptr != pDSV)
        deviceContext->ClearDepthStencilView(pDSV, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);
    
    deviceContext->OMSetRenderTargets(iNumRenderTargets, pRenderTargets, nullptr == pDSV ? previousDepthStencilView : pDSV);

    return S_OK;
}

HRESULT RenderTargetManager::EndRenderTargetGroup()
{
    // 그리는게 끝났으면 원래대로 되돌려준다.
    deviceContext->OMSetRenderTargets(1, &previousRenderTargetView, previousDepthStencilView);

    // BeginMRT를 호출하면 자동적으로 Ref 카운트가 증가 하기 때문에 EndMRT에서 내려준다.
    // - 내려주지 않으면 무한히 증가한다.
    SafeRelease(previousDepthStencilView);
    SafeRelease(previousRenderTargetView);

    return S_OK;
}

HRESULT RenderTargetManager::BindTextureToShader(Shader* pShader, const _char* pConstantName, const _wstring& strRenderTargetTag)
{
    RenderTarget* pRT = FindRenderTarget(strRenderTargetTag);

    if (nullptr == pRT)
        return E_FAIL;

    return pRT->BindTextureToShader(pShader, pConstantName);
}

HRESULT RenderTargetManager::CopyRTResource(const _wstring& strTargetTag, ID3D11Texture2D* pDst)
{
    RenderTarget* pRT = FindRenderTarget(strTargetTag);

    if (nullptr == pRT)
        return E_FAIL;

    return pRT->CopyResource(pDst);
}

#ifdef _DEBUG
HRESULT RenderTargetManager::ReadyRTVDebug(const _wstring& strTargetTags, _float fScreenX, _float fScreenY, _float fSizeX, _float fSizeY)
{
    RenderTarget* pRT = FindRenderTarget(strTargetTags);
    if (nullptr == pRT)
        return E_FAIL;

    return pRT->ReadyRTVDebug(fScreenX, fScreenY, fSizeX, fSizeY);
}

HRESULT RenderTargetManager::RenderRTVDebug(const _wstring& strMRTTag, Shader* pShader, VIBufferRect* pVIBufferRect)
{
    list<RenderTarget*>* pMRTList = FindRenderTargetGroup(strMRTTag);
    if (nullptr == pMRTList || pMRTList->empty() || pMRTList->size() > D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT)
        return E_FAIL;

    for (auto& pRT : *pMRTList)
        pRT->RenderRTVDebug(pShader, pVIBufferRect);

    return S_OK;
}
#endif

RenderTarget* RenderTargetManager::FindRenderTarget(const _wstring& strTargetTag)
{
    auto iter = renderTargets.find(strTargetTag);
    if (iter == renderTargets.end())
        return nullptr;
    return iter->second;
}

list<RenderTarget*>* RenderTargetManager::FindRenderTargetGroup(const _wstring& strMRTTag)
{
    auto	iter = renderTargetGroups.find(strMRTTag);

    if (iter == renderTargetGroups.end())
        return nullptr;

    return &iter->second;
}

RenderTargetManager* RenderTargetManager::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    RenderTargetManager* pInstance = new RenderTargetManager(pDevice, pContext);

    if (FAILED(pInstance->Initialize()))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CRenderTargetManager");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void RenderTargetManager::Free()
{
    __super::Free();

    SafeRelease(deviceContext);
    SafeRelease(device);

    for (auto& Pair : renderTargets)
        SafeRelease(Pair.second);

    for (auto& Pair : renderTargetGroups)
    {
        for (auto& pRenderTarget : Pair.second)
            SafeRelease(pRenderTarget);

        Pair.second.clear();
    }
    renderTargetGroups.clear();

    renderTargets.clear();
}
