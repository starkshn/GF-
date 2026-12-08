#include "Level.h"

#pragma push_macro("new")
#undef new
#include "DirectXTK/ScreenGrab.h"
#pragma pop_macro("new")
#include "GameInstance.h"

Level::Level(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: device{ pDevice }

	, deviceContext{ pContext }
	, gameInstance{ GameInstance::GetInstance() }
{
}

HRESULT Level::Initialize()
{
	return S_OK;
}

void Level::Update(const _float& fTimeDelta)
{
}

HRESULT Level::Render()
{
	return S_OK;
}

HRESULT Level::ReadyGaraMaskTexture()
{
	ComPtr<ID3D11Texture2D> pTexture2D;
	D3D11_TEXTURE2D_DESC    TexDesc = {};

	// Texture의 가로 세로는 항상 2^N 으로 크기를 잡아주어야한다. 장치가 최적화 하기 때문ㅇ..?
	TexDesc.Width = 256;
	TexDesc.Height = 256;

	TexDesc.MipLevels = 1; // MipMap사용안한다.
	TexDesc.ArraySize = 1;
	TexDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM; // ABGR 다 써준다.
	TexDesc.SampleDesc.Quality = 0;
	TexDesc.SampleDesc.Count = 1;

	// 우리는 학습용 + Mask텍스쳐 만들 목적으로 만들고 나서도 텍스쳐의 색을 변경하고싶다. 따라서 동적인 용도로 만들어주어야한다.
	// 버퍼의 다이나믹으로 Usage를 설정해도 되는데 DYNAMIC의 용도를 정확히 알아야한다. DYNAMIC은 버퍼는 맞는데 갱신하는데 초점이 맞춰져있는 옵션이다.(DYNAMIC의 주 목적은 write이다)
	// 텍스쳐의 경우 DYNAMIC로 주면 터진다. 텍스쳐를 LOCK, UNLOCK하고싶다면 STAGING 옵션을 주어야한다/
	// STAGING은 텍스쳐를 읽고 쓰는데 최적화가 되어 있다.
	TexDesc.Usage = D3D11_USAGE_STAGING;
	TexDesc.BindFlags = 0;
	TexDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ | D3D11_CPU_ACCESS_WRITE;
	TexDesc.MiscFlags = 0;

	auto pPixelStorage = make_unique<_uint[]>(256 * 256);
	_uint* pPixel = pPixelStorage.get();
	ZeroMemory(pPixel, sizeof(_uint) * 256 * 256);

	for (_uint i = 0; i < 256; i++)
	{
		for (_uint j = 0; j < 256; j++)
		{
			_uint		iIndex = i * 256 + j;

			pPixel[iIndex] = 0xffffffff;
		}
	}

	/* a b g r */
	pPixel[0] = 0xff0000ff;

	D3D11_SUBRESOURCE_DATA		InitialData{};

	InitialData.pSysMem = pPixel;
	InitialData.SysMemPitch = 256 * 4;

	if (FAILED(device->CreateTexture2D(&TexDesc, &InitialData, &pTexture2D)))
		return E_FAIL;

	D3D11_MAPPED_SUBRESOURCE		Subresource{};

	deviceContext->Map(pTexture2D.Get(), 0, D3D11_MAP_READ_WRITE, 0, &Subresource);

	for (_uint i = 0; i < 256; i++)
	{
		for (_uint j = 0; j < 256; j++)
		{
			_uint		iIndex = i * 256 + j;

			if (j < 128)
				static_cast<_uint*>(Subresource.pData)[iIndex] = 0xffffffff;
			else
				static_cast<_uint*>(Subresource.pData)[iIndex] = 0xff000000;

		}
	}

	deviceContext->Unmap(pTexture2D.Get(), 0);

	if (FAILED(SaveDDSTextureToFile(deviceContext.Get(), pTexture2D.Get(), TEXT("../Bin/Resources/Textures/Terrain/Mask.dds"))))
		return E_FAIL;

	ResetRef(pTexture2D);



	return S_OK;
}

Level::~Level()
{

	gameInstance = nullptr;
	ResetRef(deviceContext);
	ResetRef(device);
}
