#include "Loader.h"
#include "Collider.h"
#include "Texture.h"
#include "VIBufferRect.h"
#include "VIBufferSkyBox.h"
#include "GameInstance.h"
#include "VIBufferTempWater.h"
#include "TempWater.h"
#include "VIBufferTerrain.h"
#include "ToolTerrain.h"
#include "ToolMainCamera.h"
#include "Model.h"


#include "VIBufferTempCube.h"
#include "TempCube.h"

#include "TestModel.h"
#include "TestModelBody.h"
#include "TestModelWeapon.h"

#include "ColCube.h"
#include "VIBufferColCube.h"


// Player
#include "ToolPlayer.h"

// ColBoudingBox
#include "ColBoundingBox.h"

// Monsters
#include "ToolDefaultMonster01.h"
#include "Monster02.h"
#include "Monster03.h"
#include "Monster04.h"
#include "Monster05.h"
#include "Monster06.h"
#include "Monster07.h"
#include "Monster08.h"

// Stages
#include "ToolStage01.h"
#include "ToolBossStage.h"


#include "Converter.h"


// 스테이지 밑 바닥 오브젝트
#include "ColFloor.h"

#include "CellLine.h"

#include "ToolPlayerBody.h"
#include "ToolPlayerWeapon.h"


// ===========================================
// Particles
// ===========================================
#include "VIBufferParticleRect.h"
#include "VIBufferParticlePoint.h"

#include "ParticleSnow.h"
#include "ParticleExplosion.h"

// ===========================================
// Effect
// ===========================================
#include "Effect.h"

// ===========================================
// SkyBox
// ===========================================
#include "SkyBox.h"

Loader::Loader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : device{ pDevice }
    , deviceContext{ pContext }
    , gameInstance{ GameInstance::GetInstance() }
{
}


_uint APIENTRY LoadingMain(void* pArg)
{
    Loader* pLoader = static_cast<Loader*>(pArg);

    // 비정상 종료 일때 return 1을 해준다.
    if (FAILED(pLoader->Loading()))
        return 1;

    return 0;
}

HRESULT Loader::Initialize(LEVELID eNextLevelID)
{
    nextLevelID = eNextLevelID;

    InitializeCriticalSection(&criticalSection);

    hThread = (HANDLE)_beginthreadex(nullptr, 0, LoadingMain, this, 0, nullptr);

    if (0 == hThread)
        return E_FAIL;

    return S_OK;
}

#ifdef _DEBUG

void Loader::Show_Debug()
{
    SetWindowText(g_hWnd, loadingText);
}

#endif

HRESULT Loader::Loading()
{
    EnterCriticalSection(&criticalSection);

    CoInitializeEx(nullptr, 0);

    HRESULT hr = {};

    switch (nextLevelID)
    {
    case Tool::LEVEL_TOOL:
        hr = LoadingLevelTool();
        break;
    case Tool::LEVEL_END:
        break;
    default:
        break;
    }

    LeaveCriticalSection(&criticalSection);

    return S_OK;
}

HRESULT Loader::ReadyModelPlayer()
{
    _matrix PreTransformMatrix = XMMatrixIdentity();



    return S_OK;
}

HRESULT Loader::ReadyModelMonsters()
{

    return S_OK;
}

HRESULT Loader::ReadyTerrain()
{
    // Terrain Textures
    {
        // 241025 Mask를 위해 dds파일 두장을 로드해준다.
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Terrain"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Terrain/Tile%d.dds"), 2)))) return E_FAIL;

        // Terrain Mask Texture
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Terrain_Mask"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Terrain/Mask.dds"), 1)))) return E_FAIL;

        /* For.Prototype_Component_Texture_Terrain_Brush */
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Terrain_Brush"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Terrain/Brush.png"), 1)))) return E_FAIL;

        // Terrain 높이맵 로드
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_Terrain"), VIBufferTerrain::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Terrain/Height.bmp"))))) return E_FAIL;
    }

    // Terrain Shader
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxNorTex_Terrain"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/Terrain.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements)))) return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxNorTex_Terrain_Brush"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/02TerrainBrush.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements)))) return E_FAIL;
    }


    // Terrain Proto
    {
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Terrain"), ToolTerrain::Create(device.Get(), deviceContext.Get())))) return E_FAIL;
    }

    return S_OK;
}

HRESULT Loader::ReadyTestModel()
{
    _matrix PreTransformMatrix;

    // Fiona
    vector<_int> Useless = { -1 };
    PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Model_Fiona"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_ANIM, "../Bin/resources/Models/Fiona/Fiona.dat", PreTransformMatrix, Useless, false, true, "Fiona")))) return E_FAIL;


    PreTransformMatrix = XMMatrixIdentity();

    // Weapon
    vector<_int> vec = { -1 };
    PreTransformMatrix = XMMatrixScaling(0.01f, 0.01f, 0.01f) * XMMatrixRotationY(XMConvertToRadians(180.f));
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Model_ForkLift"), Model::Create(device.Get(), deviceContext.Get(), Model::TYPE_NONANIM, "../Bin/resources/Models/ForkLift/ForkLift.fbx", PreTransformMatrix, vec, false, false))))
        return E_FAIL;


    // Test Model 로드
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_TestModel"), TestModel::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

    // Test Model 로드
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_TestModelBody"), TestModelBody::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

    // Test Model 로드
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_TestModelWeapon"), TestModelWeapon::Create(device.Get(), deviceContext.Get())))) return E_FAIL;


    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_ToolPlayerBody"), ToolPlayerBody::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

    // Test Model 로드
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_ToolPlayerWeapon"), ToolPlayerWeapon::Create(device.Get(), deviceContext.Get())))) return E_FAIL;


    return S_OK;
}

HRESULT Loader::ReadyBuffers()
{
    // For. Prototype_Component_VIBuffer_TempWater
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_TempWater"), VIBufferTempWater::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;


    // For. Prototype_Component_VIBuffer_TempCube
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_TempCube"), VIBufferTempCube::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;


    // For. Prototype_Component_VIBuffer_ColCube
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_ColCube"), VIBufferColCube::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::ReadyCompBoundingBox()
{
    // 컴포넌트 바운딩 박스 로드
    {
        // For. Prototype_Component_BoundingBox
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_BoundingBox"), ColBoundingBox::Create(device.Get(), deviceContext.Get(), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/VertexColor.hlsl"), VTX_POSCOLOR::Elements, VTX_POSCOLOR::iNumElements), VIBufferColCube::Create(device.Get(), deviceContext.Get())))))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT Loader::ReadyCollider()
{
    /* For.Prototype_Component_Collider_AABB */
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Collider_AABB"),
        Collider::Create(device.Get(), deviceContext.Get(), Collider::TYPE_AABB))))
        return E_FAIL;

    /* For.Prototype_Component_Collider_OBB */
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Collider_OBB"),
        Collider::Create(device.Get(), deviceContext.Get(), Collider::TYPE_OBB))))
        return E_FAIL;

    /* For.Prototype_Component_Collider_Sphere */
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Collider_Sphere"),
        Collider::Create(device.Get(), deviceContext.Get(), Collider::TYPE_SPHERE))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::ReadyCellLine()
{
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_CellLine"), CellLine::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::ReadyParticles()
{
    // Snow
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Snow"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/Snow/Snow.png"), 1))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxRectInstance"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/InstancedQuads.hlsl") , VTX_RECT_INSTANCE::Elements, VTX_RECT_INSTANCE::iNumElements))))
            return E_FAIL;

        VIBufferParticleInstance::PARTICLE_DESC			SnowDesc{};

        SnowDesc.iNumInstances = 5000;
        SnowDesc.vCenter = _float3(64.f, 20.f, 64.f);
        SnowDesc.vRange = _float3(128.f, 1.f, 128.f);
        SnowDesc.vSpeed = _float2(4.f, 10.f);
        SnowDesc.vLifeTime = _float2(2.f, 4.f);
        SnowDesc.vSize = _float2(0.1f, 0.5f);
        SnowDesc.bIsLoop = true;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_Particle_Snow"), VIBufferParticleRect::Create(device.Get(), deviceContext.Get(), SnowDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Particle_Snow"), ParticleSnow::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    // Explosion Rect
    {
       /* if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Explosion"), CTexture::Create(m_pDevice, m_pContext, TEXT("../Bin/Resources/Textures/ParticleExplosion.png"), 1))))
            return E_FAIL;


        CVIBufferParticleInstance::PARTICLE_DESC			ExplosionDesc{};

        ExplosionDesc.iNumInstances = 200;
        ExplosionDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ExplosionDesc.vRange = _float3(1.f, 1.f, 1.f);
        ExplosionDesc.vSpeed = _float2(1.f, 10.f);
        ExplosionDesc.vLifeTime = _float2(0.3f, 1.f);
        ExplosionDesc.vSize = _float2(0.1f, 0.8f);
        ExplosionDesc.vPivot = _float3(0.f, -1.0f, 0.f);
        ExplosionDesc.bIsLoop = true;

        if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_Particle_Explosion"), CVIBufferParticleRect::Create(m_pDevice, m_pContext, ExplosionDesc))))
            return E_FAIL;


        if (FAILED(m_pGameInst->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Particle_Explosion"), CParticleExplosion::Create(m_pDevice, m_pContext))))
            return E_FAIL;*/
    }

    // Explosion Point
    {
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Explosion"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/ParticleExplosion.png"), 1))))
            return E_FAIL;

         if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxPointInstance"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/InstancedParticles.hlsl"), VTX_POINT_INSTANCE::Elements, VTX_POINT_INSTANCE::iNumElements))))
            return E_FAIL;


        VIBufferParticleInstance::PARTICLE_DESC			ExplosionDesc{};

        ExplosionDesc.iNumInstances = 200;
        ExplosionDesc.vCenter = _float3(0.f, 0.f, 0.f);
        ExplosionDesc.vRange = _float3(10.f, 1.f, 10.f);
        ExplosionDesc.vSpeed = _float2(1.f, 10.f);
        ExplosionDesc.vLifeTime = _float2(0.3f, 1.f);
        ExplosionDesc.vSize = _float2(0.1f, 0.8f);
        ExplosionDesc.vPivot = _float3(0.f, -1.0f, 0.f);
        ExplosionDesc.bIsLoop = true;

        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_Particle_Explosion"), VIBufferParticlePoint::Create(device.Get(), deviceContext.Get(), ExplosionDesc))))
            return E_FAIL;

        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Particle_Explosion"), ParticleExplosion::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;
    }


    return S_OK;
}

HRESULT Loader::ReadyEffect()
{

    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_Rect"), VIBufferRect::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    /* For.Prototype_GameObject_Effect */
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Effect"), Effect::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Effect"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Explosion/Explosion%d.png"), 90))))
        return E_FAIL;

    return S_OK;
}

HRESULT Loader::ReadySkyBox()
{
    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxCube_SkyBox"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/shaderFiles/Skybox.hlsl"), VTXCUBE::Elements, VTXCUBE::iNumElements))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_SkyBox"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/Resources/Textures/SkyBox/Sky_%d.dds"), 4))))
        return E_FAIL;

    if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_VIBuffer_SkyBox"), VIBufferSkyBox::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;

    /* For.Prototype_GameObject_SkyBox */
    if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_SkyBox"), SkyBox::Create(device.Get(), deviceContext.Get()))))
        return E_FAIL;


    return S_OK;
}

HRESULT Loader::LoadingLevelTool()
{
    lstrcpy(loadingText, TEXT("Loading Textures..."));
    {
        // TempWater Tex
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Water"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/water.dds")))))
            return E_FAIL;


        // 로고 텍스쳐 로드
        if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Texture_Logo"), Texture::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/resources/Textures/Collider/Collider.png")))))
            return E_FAIL;
    }

    lstrcpy(loadingText, TEXT("Loading Sounds"));
    // TODO

    lstrcpy(loadingText, TEXT("Loading Shader"));
    {
        // 실제 Shader 로드 코드
        {
            // TempWater
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxNorTex_TempWater"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/ShaderVtxNorTexTempWater.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_00_Shader_VtxNorTex"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/00TexturedSurface.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_01_Shader_VtxNorTex"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/01TexturedSurface.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_02_Shader_VtxNorTex"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/02TexturedSurface.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements))))
                return E_FAIL;

            // 모델 테스트용 쉐이더 파일(241010 직접 만든 쉐이더 파일)
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_00_Shader_VtxMesh"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/00StaticMesh.hlsl"), VTX_MESH::Elements, VTX_MESH::iNumElements))))
                return E_FAIL;

            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_00_Shader_VtxNorTex_Cube"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/00TexturedCube.hlsl"), VTX_NORTEX::Elements, VTX_NORTEX::iNumElements))))
                return E_FAIL;

            // ColCube 전용 쉐이더
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxPosColor"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/VertexColor.hlsl"), VTX_POSCOLOR::Elements, VTX_POSCOLOR::iNumElements))))
                return E_FAIL;

            // AnimMesh 쉐이더
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxAnimMesh"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/00SkinnedMesh.hlsl"), VTX_ANIMMESH::Elements, VTX_ANIMMESH::iNumElements))))
                return E_FAIL;

            // AnimMesh 쉐이더
            if (FAILED(gameInstance->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Shader_VtxPosTex"), Shader::Create(device.Get(), deviceContext.Get(), TEXT("../Bin/ShaderFiles/SpriteEffects.hlsl"), VTX_POSTEX::Elements, VTX_POSTEX::iNumElements))))
                return E_FAIL;
        }
    }

    lstrcpy(loadingText, TEXT("Loading Models"));
    if (FAILED(ReadyModelPlayer()))
        return E_FAIL;

    if (FAILED(ReadyModelMonsters()))
        return E_FAIL;

    if (FAILED(ReadyTerrain()))
        return E_FAIL;

    if (FAILED(ReadyTestModel()))
        return E_FAIL;

    if (FAILED(ReadyBuffers()))
        return E_FAIL;

    if (FAILED(LoadStage()))
        return E_FAIL;

    if (FAILED(ReadyCompBoundingBox()))
        return E_FAIL;

    if (FAILED(ReadyCollider()))
        return E_FAIL;

    if (FAILED(ReadyCellLine()))
        return E_FAIL;

    if (FAILED(ReadyParticles()))
        return E_FAIL;

    if (FAILED(ReadyEffect()))
        return E_FAIL;

    if (FAILED(ReadySkyBox()))
        return E_FAIL;





    lstrcpy(loadingText, TEXT("Loading Buffer"));


    _matrix		PreTransformMatrix = XMMatrixIdentity();

    lstrcpy(loadingText, TEXT("Loading Objects"));

    PreTransformMatrix = XMMatrixIdentity();
    // 실제 객체 원형 로드
    {
        // Camera
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Camera"), ToolMainCamera::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;

        // Water
        if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_TempWater"), TempWater::Create(device.Get(), deviceContext.Get()))))
            return E_FAIL;




        // BoundingBox를 가지고 있는 객체들 로드
        {
            // CColFloor
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_ColFloor"), ColFloor::Create(device.Get(), deviceContext.Get()))))
                return E_FAIL;

            // CColCube
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_ColCube"), ColCube::Create(device.Get(), deviceContext.Get()))))
                return E_FAIL;

            // TempCube
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_TempCube"), TempCube::Create(device.Get(), deviceContext.Get()))))
                return E_FAIL;


            // Tool_Player
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Tool_Player"), ToolPlayer::Create(device.Get(), deviceContext.Get()))))
                return E_FAIL;


            // Prototype_GameObject_Monster01
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Monster01"), ToolDefaultMonster01::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

            // Prototype_GameObject_Monster02
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Monster02"), Monster02::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

            // Prototype_GameObject_Monster03
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Monster03"), Monster03::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

            // Prototype_GameObject_Monster04
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Monster04"), Monster04::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

            //// Prototype_GameObject_Monster05
            // 말 몬스터
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Monster05"), Monster05::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

            //// Prototype_GameObject_Monster06
            // 딱정 벌레
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Monster06"), Monster06::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

            //// Prototype_GameObject_Monster07
            // 폭탄 던지는 몬스터
            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Monster07"), Monster07::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Monster08"), Monster08::Create(device.Get(), deviceContext.Get())))) return E_FAIL;

            if (FAILED(gameInstance->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Monster09"), Monster08::Create(device.Get(), deviceContext.Get())))) return E_FAIL;


        }
    }



    lstrcpy(loadingText, TEXT("Finished Loading"));

    isFinished = true;

    return S_OK;
}



HRESULT Loader::LoadStage()
{
    // _matrix		PreTransformMatrix = XMMatrixIdentity();

    //// Stage01 컴포넌트 원형 추가
    //{
    //    _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f)) * XMMatrixTranslation(-19.f, 0.f, 3.f);
    //    // _matrix PreTransformMatrix = XMMatrixRotationY(XMConvertToRadians(180.f));

    //    // CConverter::GetInstance()->ExportAssetFile("../Bin/Resources/Models/GF_Stages/Stage01/Stage01.fbx", "../Bin/Resources/Models/GF_Stages/Stage01/Stage01.dat", CModel::TYPE_ANIM, PreTransformMatrix);

    //    vector<_int> Useless = { -1 };
    //    if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Stage01"), CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/GF_Stages/Stage01/Stage01.fbx", PreTransformMatrix, Useless, false)))) return E_FAIL;
    //}

    //// 보스 스테이지 컴포넌트 원형 추가.
    //{
    //    vector<_int> Useless = { -1 };
    //    _matrix PreTransformMatrix = XMMatrixIdentity();
    //    if (FAILED(m_pGameInst->RegisterComponentPrototype(LEVEL_TOOL, TEXT("Prototype_Component_Boss_Stage"), CModel::Create(m_pDevice, m_pContext, CModel::TYPE_NONANIM, "../Bin/Resources/Models/GF_Stages/Boss_Stage/Boss_Stage.dat", PreTransformMatrix, Useless, false, true))))
    //        return E_FAIL;
    //}

    //// 사용할 실 객체 추가.

    //if (FAILED(m_pGameInst->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Stage01"), CTool_Stage_01::Create(m_pDevice, m_pContext))))
    //    return E_FAIL;

    //// Prototype_GameObject_Boss_Stage
    //if (FAILED(m_pGameInst->RegisterObjectPrototype(LEVEL_TOOL, TEXT("Prototype_GameObject_Boss_Stage"), CTool_Boss_Stage::Create(m_pDevice, m_pContext))))
    //    return E_FAIL;

    return S_OK;
}



unique_ptr<Loader> Loader::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVELID eNextLevelID)
{
    auto pInst = make_unique<Loader>(pDevice, pContext);

    if (FAILED(pInst->Initialize(eNextLevelID)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CLoader");
        return nullptr;
    }

    return pInst;
}

Loader::~Loader()
{

    WaitForSingleObject(hThread, INFINITE);

    DeleteObject(hThread);
    // _endthread();

    // 끝으로 초기화 함수가 호출 되는 과정에서 할당된 리소스들이 존재하는데, 다음 함수를 사용해서 이를 반환 해야한다.
    DeleteCriticalSection(&criticalSection);

    ResetRef(device);
    ResetRef(deviceContext);
    gameInstance = nullptr;
}
