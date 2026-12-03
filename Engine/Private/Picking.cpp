#include "Picking.h"
#include "GameInstance.h"
#include "GlobalFuncs.h"

Picking::Picking(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    device(pDevice),
    deviceContext(pContext),
    gameInstance(GameInstance::GetInstance())
{
    SafeAddRef(device);
    SafeAddRef(deviceContext);
    SafeAddRef(gameInstance);
}

HRESULT Picking::Initialize(HWND hWnd)
{
    windowHandle = hWnd;
    
    _uint           inumViewPort = 1;
    D3D11_VIEWPORT  ViewPortDesc = {};
    
    deviceContext->RSGetViewports(&inumViewPort, &ViewPortDesc);

    D3D11_TEXTURE2D_DESC TexDesc = {};

    TexDesc.Width = width    = (_uint)ViewPortDesc.Width;
    TexDesc.Height = height  = (_uint)ViewPortDesc.Height;
    TexDesc.MipLevels = 1;
    TexDesc.ArraySize = 1;
    TexDesc.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;

    TexDesc.SampleDesc.Quality = 0;
    TexDesc.SampleDesc.Count = 1;

    TexDesc.Usage = D3D11_USAGE_STAGING;
    TexDesc.BindFlags = 0;
    TexDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ | D3D11_CPU_ACCESS_WRITE;
    TexDesc.MiscFlags = 0;

    if (FAILED(device->CreateTexture2D(&TexDesc, nullptr, &pickingTexture)))
        return E_FAIL;

    return S_OK;
}

void Picking::Update()
{
    if (FAILED(gameInstance->CopyRTResource(TEXT("WorldPositionTexture"), pickingTexture)))
        return;
}

_bool Picking::IsPicked(_float4* pWorldPos)
{
    _bool   bIsPicked = false;
    POINT   MousePos = {};
    GetCursorPos(&MousePos);
    ScreenToClient(windowHandle, &MousePos);

    // 픽셀의 인덱스를 구해준다.
    // 마우스 Y 좌표 * 화면의 가로 너비(픽셀 개수) + 마우스 X 좌표
    _uint iPixelIndex = MousePos.y * width + MousePos.x;
    
    D3D11_MAPPED_SUBRESOURCE    SubResource = {};
    
    deviceContext->Map(pickingTexture, 0, D3D11_MAP_READ_WRITE, 0, &SubResource);
    _float4* pPixels = static_cast<_float4*>(SubResource.pData);
    
    // 원래 PickingTarget의 w값을 0으로 채워두었는데 0 초과라면 뭔가 값이 기록된 것이라 간주가 가능하다.
    // - 수업에서는 0보다 크다고 했는데 나는 1과 거의 같은지 아닌지 함수를 통해서 비교한다.
    //if (AlmostEqual(1.f, pPixels[iPixelIndex].w))
    //{
    //    bIsPicked = true;
    //    *pWorldPos = pPixels[iPixelIndex];
    //}

    if (0.f < pPixels[iPixelIndex].w)
    {
        bIsPicked = true;
        *pWorldPos = pPixels[iPixelIndex];
    }

    deviceContext->Unmap(pickingTexture, 0);
    
    return bIsPicked;
}

D3D11_VIEWPORT Picking::GetViewPortDesc()
{
    _uint iNumViewPorts = 1;
    D3D11_VIEWPORT ViewportDesc = {};
    deviceContext->RSGetViewports(&iNumViewPorts, &ViewportDesc);
    return ViewportDesc;
}


Picking* Picking::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, HWND hwnd)
{
    Picking* pInstance = new Picking(pDevice, pContext);

    if (FAILED(pInstance->Initialize(hwnd)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CPicking");
        SafeRelease(pInstance);
    }

    return pInstance;
}

void Picking::Free()
{
    __super::Free();

    SafeRelease(pickingTexture);
    SafeRelease(device);
    SafeRelease(deviceContext);
    SafeRelease(gameInstance);
}
