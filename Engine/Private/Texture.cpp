#include "Texture.h"
#include "Shader.h"

Texture::Texture(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Component(pDevice, pContext)
{
}

Texture::Texture(const Texture& Prototype)
    :
    Component(Prototype),
    numSRVs(Prototype.numSRVs),
    srVs{ Prototype.srVs }
{
    for (auto& pSRV : srVs)
        SafeAddRef(pSRV);
}

HRESULT Texture::InitializePrototype(const _tchar* pTextureFilePath, _uint iNumTexture)
{
    numSRVs = iNumTexture;

    _tchar			szTextureFilePath[MAX_PATH] = TEXT("");

    for (size_t i = 0; i < numSRVs; i++)
    {
        // https://www.notion.so/wsprintf-240930-1114bccaf9eb803a9782f255852318db?pvs=4
        // 형식화된 문자열을 생성하는 함수
        wsprintf(szTextureFilePath, pTextureFilePath, i);

        /* 드라이브경로, 디렉토리경로, 파일네임, 파일확장자. */
        // 드라이브 경로, 길이, dir 경로, 길이, 파일 이름, 길이, 파일 확장자, 길이
        _tchar		szEXT[MAX_PATH] = TEXT("");

        /* D:\정의훈\147\3d\Framework\Client\Bin\Resources\Textures\Default.jpg */
        _wsplitpath_s(szTextureFilePath, nullptr, 0, nullptr, 0, nullptr, 0, szEXT, MAX_PATH);

        HRESULT		hr = {};

        ID3D11ShaderResourceView* pSRV = { nullptr };

        if (false == lstrcmpW(szEXT, TEXT(".dds")))
        {
            hr = DirectX::CreateDDSTextureFromFile(device.Get(), szTextureFilePath, nullptr, &pSRV);
        }
        else if (false == lstrcmpW(szEXT, TEXT(".tga")))
        {

        }
        else
        {
            hr = DirectX::CreateWICTextureFromFile(device.Get(), szTextureFilePath, nullptr, &pSRV);
        }


        if (FAILED(hr))
            return E_FAIL;

        srVs.push_back(pSRV);
    }


    return S_OK;
}

HRESULT Texture::Initialize(void* pArg)
{
    return S_OK;
}


HRESULT Texture::BindShaderResource(Shader* pShader, const _char* pConstantName, _uint iSRVIdx)
{
    if (iSRVIdx >= numSRVs) return E_FAIL;
    
    return pShader->BindSRV(pConstantName, srVs[iSRVIdx]);
}

HRESULT Texture::BindShaderResources(Shader* pShader, const _char* pConstantName)
{
    // m_SRVs는 벡터니까 가장 앞주소를 front로, 벡터의 사이즈를 넘긴다.(241025, Terrain Mask)
    return pShader->BindSRVs(pConstantName, &srVs.front(), static_cast<_uint>(srVs.size()));
}

Texture* Texture::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pTextureFilePath, _uint iNumTextures)
{
    Texture* pInstance = new Texture(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype(pTextureFilePath, iNumTextures)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CTexture");
        SafeRelease(pInstance);
    }
    return pInstance;
}

unique_ptr<Component> Texture::Clone(void* pArg)
{
    auto pInstance = CreateComponent<Texture>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CTexture");
        return nullptr;
    }

    return pInstance;
}

Texture::~Texture()
{

    for (auto& pSRV : srVs)
        SafeRelease(pSRV);

    srVs.clear();
}
