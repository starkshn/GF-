#include "Model.h"
#include "Mesh.h"
#include "Shader.h"
#include "Bone.h"
#include <filesystem>
#include "Channel.h"

Model::Model(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :
    Component{ pDevice, pContext }
{
}

Model::Model(const Model& Prototype)
    :
    Component(Prototype),
    modelType(Prototype.modelType),
    aiScene(Prototype.aiScene),
    numMeshes(Prototype.numMeshes),
    meshes(Prototype.meshes),
    numMaterials(Prototype.numMaterials),
    materials(Prototype.materials),
    preTransformMatrix(Prototype.preTransformMatrix),
    // m_Bones(Prototype.m_Bones),  얕은 복사의 문제 때문에 깊은 복사를 진행해주기 위해서 주석처리
    numAnimations(Prototype.numAnimations)
    // m_Animations(Prototype.m_Animations) 얕은 복사의 문제 때문에 깊은 복사를 진행해주기 위해서 주석처리
{
    for (auto& Textures : materials)
        for (auto& SRVs : Textures)
            for (auto& pSRV : SRVs)
                SafeAddRef(pSRV);

    // 원형 객체로 부터의 복사 생성자를 호출하여 깊은 복사를 진행해준다.
    // - CBone의 경우 포인터 멤버 변수를 들고있지 않으므로 Default 복사 생성자를 호출하여 멤버 변수들을 얕은 복사 해준다.
    for (auto& pPrototypeBone : Prototype.bones)
        bones.push_back(pPrototypeBone->Clone());

    for (auto& pPrototypeBone : Prototype.tempOriginBones)
        tempOriginBones.push_back(pPrototypeBone->Clone());

    for (auto& pMesh : meshes)
        SafeAddRef(pMesh);

    // 원형 객체로 부터의 복사 생성자를 호출하여 깊은 복사를 진행해준다.
    // - CAnimation의 경우 모델마다 다른 CAnimation 객체 자체를 가지게 하기 위해서 깊은 복사를 해준다.
    // - CAnimation의 멤버 변수들은 다 얕은 복사를 진행해준다. (CChannel 포함 -> Safe_AddRef)
    for (auto& pAnimation : Prototype.animations)
        animations.push_back(pAnimation->Clone());

    modelName = Prototype.modelName;
}


_uint Model::GetBoneIndex(const _char* pBoneName) const
{
    _uint iBoneIndex = 0;

    auto	iter = find_if(bones.begin(), bones.end(), [&](Bone* pBone)->_bool
    {
        if (false == strcmp(pBone->GetName(), pBoneName))
            return true;

        ++iBoneIndex;

        return false;
    });


    if (iter == bones.end())
    {
        SHOW_ERROR_MESSAGE("없어");
    }

    return iBoneIndex;
}

const _float4x4* Model::GetBoneCombinedMatrix(const _char* pTargetBoneName) const
{
    auto iter = find_if(bones.begin(), bones.end(), [&](Bone* pBone)->_bool
        {
            if (false == strcmp(pBone->GetName(), pTargetBoneName))
                return true;

            return false;
        }
    );

    if (iter == bones.end())
        return nullptr;
    
    return (*iter)->GetCombinedTransformMatrixFloat4x4();
}

Bone* Model::GetBone(const _char* pTargetBoneName)
{
    auto iter = find_if(bones.begin(), bones.end(), [&](Bone* pBone)->_bool
        {
            if (false == strcmp(pBone->GetName(), pTargetBoneName))
                return true;

            return false;
        }
    );

    if (iter == bones.end())
        return nullptr;

    return *iter;
}

void Model::SetTransformationMatriciesFirstTime(_uint iTargetAnimationIndex, _float fTimeDelta)
{
    if (iTargetAnimationIndex >= animations.size())
        return;

    animations[iTargetAnimationIndex]->UpdateTransformationMatrices(bones, false, fTimeDelta);
}

void Model::SetAnimationName(_uint iAnimIndex, string strName)
{
    if (iAnimIndex >= animations.size())
    {
        SHOW_ERROR_MESSAGE("Anim Index가 범위를 벗어남");
        return;
    }

    animations[iAnimIndex]->SetAnimName(strName);
}

void Model::SetCurrentAnimationIndex(_int iAnimIndex)
{
    if (iAnimIndex >= numAnimations || animations[iAnimIndex]->IsUseless())
        return;

    currentAnimIndex = iAnimIndex;
}

void Model::SetInterpolationAnimationIndex(_int iFrom, _int iTo)
{
    // ResetCurrentAnimation();
    interpolateFromIndex = iFrom;
    interpolateToIndex = iTo;
    interpolateAnimation = true;
}

Animation* Model::GetAnimation(_int iAnimIndex)
{
    if (iAnimIndex >= animations.size())
        return nullptr;

    return animations[iAnimIndex];
}

_int Model::GetNextValidAnimationIndex()
{
    _int iNextValidAnimIndex = currentAnimIndex + 1;
    if (iNextValidAnimIndex >= animations.size()) return currentAnimIndex;

    while (iNextValidAnimIndex < animations.size())
    {
        if (!animations[iNextValidAnimIndex]->IsUseless()) 
            return iNextValidAnimIndex;
        else ++iNextValidAnimIndex;
    }

    return currentAnimIndex;
}

_int Model::GetPrevValidAnimationIndex()
{
    _int iNextValidAnimIndex = currentAnimIndex - 1;
    if (iNextValidAnimIndex < 0) return currentAnimIndex;

    while (iNextValidAnimIndex >= 0)
    {
        if (!animations[iNextValidAnimIndex]->IsUseless()) 
            return iNextValidAnimIndex;
        else --iNextValidAnimIndex;
    }

    return currentAnimIndex;
}

void Model::ReleaseLockAnim()
{
    lockAnimation = false;

    for (_int i = 0; i < bones.size(); ++i)
        bones[i]->SetTransformationMatrix(XMLoadFloat4x4(tempOriginBones[i]->GetTransformationMatrix()));
}

_vector Model::FindHitPos(_fvector vOriginPos, _fvector vRayDir, _float fDist, _matrix WorldMatrix)
{
    for (_int i = 0; i < meshes.size(); ++i)
    {
        _vector vHitPos = meshes[i]->FindHitPos(vOriginPos, vRayDir, fDist, WorldMatrix, XMLoadFloat4x4(&preTransformMatrix));

        if (XMVector3Equal(_vector{ 0.f, 0.f, 0.f }, vHitPos))
            continue;
        else
            return vHitPos;
    }
}

void Model::SetInterpolationWithSameAnim()
{
    InterpolationwithSameAnim = true;
}

HRESULT Model::InitializePrototype(TYPE eModelType, const _char* pModelFilePath, _fmatrix PreTransformMatrix, const vector<_int>& UselessAnimIndex, _bool bIsPlayer, _bool bReadFromFile, _bool bReverseLoad, string strName)
{
    modelType = eModelType;
    modelName = strName;

    // 파일로 부터 읽는 경우
    if (bReadFromFile)
    {
        XMStoreFloat4x4(&preTransformMatrix, PreTransformMatrix);

        if (FAILED(LoadDatFile(pModelFilePath, eModelType, UselessAnimIndex, PreTransformMatrix, bIsPlayer, bReverseLoad)))
            return E_FAIL;

        return S_OK;
    }
    // 직접 생성하는 경우
    else
    {
        // 241014
        // aiProcess_GlobalScale 이라는 플래그를 넣어주어서 큰 모델의 경우 스케일을 줄일 수 있지만 애초에 작은 모델들은 거의 보이지 않을 정도로 작아진다.
        // 따라서 PreTransformMatrix라는 멤버 변수들을 두어서 CMesh를 생성해 낼때 인자로 전달뒤 각각의 CMesh들이 정점, 법선, 탄젠트 벡터에 곱해 로컬의 위치를 양의 Z축을 바라도록 수정해준다.
        _uint   iFlag = { aiProcess_ConvertToLeftHanded | aiProcessPreset_TargetRealtime_Fast };

        if (eModelType == TYPE_NONANIM)
            iFlag |= aiProcess_PreTransformVertices;

        XMStoreFloat4x4(&preTransformMatrix, PreTransformMatrix);

        // 읽는다.
        aiScene = importer.ReadFile(pModelFilePath, iFlag);

        if (0 == aiScene)
            return E_FAIL;

        if (FAILED(ReadyBones(aiScene->mRootNode, -1)))
            return E_FAIL;

        if (FAILED(ReadyMeshes()))
            return E_FAIL;

        if (FAILED(ReadyAnimations()))
            return E_FAIL;

        if (FAILED(ReadyMaterials(pModelFilePath, bIsPlayer)))
            return E_FAIL;
    }

    return S_OK;
}

HRESULT Model::Initialize(void* pArg)
{
    return S_OK;
}

HRESULT Model::Render(_uint iMeshIndex)
{
    if (iMeshIndex >= numMeshes)
        return E_FAIL;

    meshes[iMeshIndex]->BindBufferDesc();
    meshes[iMeshIndex]->Render();

    return S_OK;
}

_bool Model::UpdateAnimation(_float fTimeDelta, _bool bIsPlayer)
{
    if (InterpolationwithSameAnim)
    {
        Animation* pTargetAnim = animations[currentAnimIndex];
        _bool bRet = animations[currentAnimIndex]->UpdateTransformationMatricesInterpolateWithSameAnim(bones, pTargetAnim, fTimeDelta, bIsPlayer);

        if (!bRet)
        {
            InterpolationwithSameAnim = true;
        }

        return bRet;
    }
    else if (interpolateAnimation)
    {
        isInterpolationing = InterpolateAnimation(fTimeDelta, bIsPlayer);

        // 보간이 끝났다면
        if (false == isInterpolationing)
        {
            if (false == bIsPlayer)
                ResetCurrentAnimation();

            // 보간이 끝났다면
            currentAnimIndex = interpolateToIndex;
            interpolateAnimation = false;
            interpolateFromIndex = -1;
            interpolateToIndex = -1;
            isInterpolationing = false;
        }
        else
        {
            for (auto& pBone : bones)
                pBone->UpdateCombinedTransformationMatrix(bones, XMLoadFloat4x4(&preTransformMatrix));
        }
    }
    else
    {
        // 표현하고자 하는 애니메이션에 따른, 뼈의 상태(TransformationMatrix)를 갱신해준다.
        if (!lockAnimation)
            isPlayingAnim = animations[currentAnimIndex]->UpdateTransformationMatrices(bones, isLoop, fTimeDelta);

        // 우리는 Ready_Bones에서 재귀적 호출로 mRootNode부터 모든 뼈들을 계층 구조로 만들어 주었다.
        // 이제 표현하고자 하는 애니매이션에 따라, 뼈의 상태(TransformationMatrix)를 갱신해 나가준다.
        // 뼈의 바뀐 TransformationMatrix를 활용하여 렌더링 하기 위한 최종 뼈의 CombinedTransformMatrix를 만들어 내준다.
        for (auto& pBone : bones)
            pBone->UpdateCombinedTransformationMatrix(bones, XMLoadFloat4x4(&preTransformMatrix));
    }

    return isPlayingAnim;
}

HRESULT Model::LoadAnimFile(LOADANIMTYPE eType, string strModelNameFrom)
{
    string strFilePath = "../Bin/Resources/Models/GF_Player/";
    string strModelName = modelName;
    string strAnimFileName;

    // TODO
    switch (eType)
    {
    case Engine::LOADANIM_IDLE:
        strAnimFileName = "IDLE";
        break;
    case Engine::LOADANIM_WALK:
        strAnimFileName = "WALK";
        break;
    case Engine::LOADANIM_PUT:
        strAnimFileName = "PUT";
        break;
    case Engine::LOADANIM_DRAW:
        strAnimFileName = "DRAW";
        break;
    case Engine::LOADANIM_JUMP:
        strAnimFileName = "JUMP";
        break;
    case Engine::LOADANIM_HOME:
        strAnimFileName = "HOME";
    case Engine::LOADANIM_END:
        break;
    default:
        break;
    }

    string retFilePath = strFilePath + strModelName + "/" + strAnimFileName + ".anim";

    filesystem::path path = filesystem::absolute(retFilePath);

    if (!std::filesystem::exists(path))
    {
        std::cerr << "Error: File does not exist at given path." << std::endl;
        return E_FAIL;
    }
    
    ifstream InFile(path.c_str(), ios::in | ios_base::binary);
    if (!InFile.is_open())
        return E_FAIL;

    AI_ANIMATION_INFO AnimInfo = {};
    InFile.read((_char*)&AnimInfo, sizeof(AI_ANIMATION_INFO));

    Animation* pAnimation = Animation::Create(AnimInfo);
    animations.push_back(pAnimation);
    numAnimations++;

    vector<Channel*>& Channels = pAnimation->GetChannelVector();
    vector<KEYFRAME>* pCurKeyframes = nullptr;

    for (_int i = 0; i < AnimInfo.iNumChannels; ++i)
    {
        AI_CHANNEL_INFO CHInfo = {};
        InFile.read((_char*)&CHInfo, sizeof(AI_CHANNEL_INFO));
        Channel* pCH = Channel::Create(CHInfo);
        Channels.push_back(pCH);

        vector<KEYFRAME>& KeyFrames = pCH->GetKeyFrameVector();
        pCurKeyframes = &KeyFrames;
        for (_uint j = 0; j < CHInfo.iNumKeyFrame; ++j)
        {
            KEYFRAME Keyframe = {};
            InFile.read((_char*)&Keyframe, sizeof(KEYFRAME));
            KeyFrames.push_back(Keyframe);
        }
    }

    return S_OK;
}

_bool Model::InterpolateAnimation(_float fTimeDelta, _bool bIsPlayer)
{
    Animation* pTargetAnim = animations[interpolateToIndex];
    return animations[currentAnimIndex]->UpdateTransformationMatricesInterpolate(bones, pTargetAnim, fTimeDelta, bIsPlayer);
}

HRESULT Model::BindBoneMatrices(Shader* pShader, const _char* pConstantName, _uint iMeshIndex)
{
    return meshes[iMeshIndex]->BindBoneMatrices(pShader, pConstantName, bones);
}

HRESULT Model::BindMaterial(Shader* pShader, const _char* pConstantName, _uint iMeshIndex, aiTextureType eType, _uint iTextureIndex)
{
    if (materials[meshes[iMeshIndex]->GetMaterialIndex()][eType].empty())
        return S_OK;

    // SRV를 바인딩한다. 어떤 ConstantName인지, m_Material의 [m_Meshes[iMeshIndex]가 쓰고있는 material 번호] : 텍스쳐를 뜻함 A라 하자.
    // - A텍스쳐들 중에 eType에 해당하는 텍스쳐들 중에 iTextureIndex번째 텍스쳐를 바인딩한다.
    return pShader->BindSRV(pConstantName, materials[meshes[iMeshIndex]->GetMaterialIndex()][_uint(eType)][iTextureIndex]);
}


HRESULT Model::ReadyMeshes()
{
    numMeshes = aiScene->mNumMeshes;

    for (_uint i = 0; i < numMeshes; ++i)
    {
        // 장치들, aiMesh*를 넘겨준다. 
        // 하나의 모델은 여러개의 메쉬를 가질 수 있기 때문이다.
        // (m_PreTransformMatrix도 같이 전달해준다. -> 양의 Z축을 바라 보는게 로컬이 되도록 241014)
        Mesh* pMesh = Mesh::Create(device.Get(), deviceContext.Get(), modelType, this, aiScene->mMeshes[i], XMLoadFloat4x4(&preTransformMatrix));
        if (nullptr == pMesh)
            return E_FAIL;

        meshes.push_back(pMesh);
    }

    return S_OK;
}

HRESULT Model::LoadDatFile(const _char* pModelFilePath, TYPE eModelType, const vector<_int>& UselessIndex, _fmatrix PreTransformMatrix, _bool bIsPlayer, _bool bReverseLoad)
{
    ifstream InFile(pModelFilePath, ios::in | ios_base::binary);

    if (!InFile.is_open())
        return E_FAIL;


    modelType = eModelType;

    if (eModelType == TYPE::TYPE_ANIM)
    {
        // 1. 뼈 전체 개수 읽기
        {
            _int iLenBone = 0;
            InFile.read((_char*)&iLenBone, sizeof(_int));

            // 뼈 전체 개수만큼 뼈를 생성하기
            for (_int i = 0; i < iLenBone; ++i)
            {
                // 1-1. 뼈 정보 읽기
                AI_BONE_INFO    vInfo;
                InFile.read((_char*)&vInfo, sizeof(AI_BONE_INFO));

                Bone* pBone = Bone::Create(vInfo.szBoneName, vInfo.iParentIndex, XMLoadFloat4x4(&vInfo.TransformMatrix), XMLoadFloat4x4(&vInfo.CombinedMatrix));

                if (nullptr == pBone)
                    return E_FAIL;

                // iLenBone개 만큼 m_Bones에 추가해준다.
                bones.push_back(pBone);
            }




            for (auto& Bone : bones)
                tempOriginBones.push_back(Bone);
        }

        // 2. 애니매이션 읽기
        {
            // 2-1. 애니매이션 개수 읽기
            InFile.read((_char*)&numAnimations, sizeof(_int));

            for (_int i = 0; i < numAnimations; ++i)
            {
                // 2-2. i번 애니매이션 정보 읽기
                AI_ANIMATION_INFO vAnimInfo;
                InFile.read((_char*)&vAnimInfo, sizeof(AI_ANIMATION_INFO));
                
                Animation* pAnimation = Animation::Create(vAnimInfo);
                animations.push_back(pAnimation);

                vector<Channel*>& Channels = pAnimation->GetChannelVector();
                for (_int j = 0; j < vAnimInfo.iNumChannels; ++j)
                {
                    // 2-3. i번째 애니매이션의 j번째 채널 정보 읽기
                    AI_CHANNEL_INFO ChannelInfo;
                    InFile.read((_char*)&ChannelInfo, sizeof(AI_CHANNEL_INFO));

                    Channel* pCH = Channel::Create(ChannelInfo);
                    Channels.push_back(pCH);

                    vector<KEYFRAME>& KeyFrames = pCH->GetKeyFrameVector();
                    for (_int k = 0; k < (_int)ChannelInfo.iNumKeyFrame; ++k)
                    {
                        // 2-4. i번째 애니매이션의 j번째 채널의 k개의 키프레임 정보를 읽는다.
                        KEYFRAME KeyFrame = {};
                        InFile.read((_char*)&KeyFrame, sizeof(KEYFRAME));
                        KeyFrames.push_back(KeyFrame);
                    }
                }
            }

            // 사용 못하는 애니매이션 처리, -1이라면 그냥 넘어가고 -1이 아니라 다른 인덱스가 있다면 인덱스에 해당하는 애니매이션을 사용하지 않겠다고 설정한다.
            for (_int i = 0; i < UselessIndex.size(); ++i)
            {
                if (-1 == UselessIndex[i]) break;
                animations[UselessIndex[i]]->SetUselessAnim();
            }
        }
        

        // 3. 메쉬 정보 읽기.
        {
            // 3-1. 전체 메쉬 개쉬 읽기
            InFile.read((_char*)&numMeshes, sizeof(_int));

            for (_int i = 0; i < (_int)numMeshes; ++i)
            {
                // 3-2. 메쉬 정보 읽기.
                AI_ANIM_MESH_INFO AnimMeshnfo = {};
                InFile.read((_char*)&AnimMeshnfo, sizeof(AI_ANIM_MESH_INFO));

                vector<VTX_ANIMMESH> vecVtxAnimMesh;
                for (_int j = 0; j < AnimMeshnfo.iAnimMeshVertices; ++j)
                {
                    VTX_ANIMMESH VtxAnimMesh;
                    InFile.read((_char*)&VtxAnimMesh, sizeof(VTX_ANIMMESH));
                    vecVtxAnimMesh.push_back(VtxAnimMesh);
                }

                vector<AI_NONANIM_INDEX> vecMeshIndexInfo;
                for (_int j = 0; j < AnimMeshnfo.iAnimMeshNumFaces; ++j)
                {
                    AI_NONANIM_INDEX VtxAnimIndices;
                    InFile.read((_char*)&VtxAnimIndices, sizeof(AI_NONANIM_INDEX));
                    vecMeshIndexInfo.push_back(VtxAnimIndices);
                }

                vector<AI_BONEINDEX_OFFSETMATRX> vecMeshBoneIndexOffsetMatrix;
                for (_int j = 0; j < AnimMeshnfo.iNumBones; ++j)
                {
                    AI_BONEINDEX_OFFSETMATRX MeshBoneIndexOffsetMatrix;
                    InFile.read((_char*)&MeshBoneIndexOffsetMatrix, sizeof(AI_BONEINDEX_OFFSETMATRX));
                    vecMeshBoneIndexOffsetMatrix.push_back(MeshBoneIndexOffsetMatrix);
                }

                Mesh* pMesh = Mesh::Create(device.Get(), deviceContext.Get(), PreTransformMatrix, AnimMeshnfo, vecVtxAnimMesh, vecMeshIndexInfo, vecMeshBoneIndexOffsetMatrix);

                meshes.push_back(pMesh);
            }
        }


    }
    // NONANIM인 경우
    else
    {
        _int iNumMeshes = {};
        InFile.read((char*)&iNumMeshes, sizeof(_int));                              // 1. 메쉬의 개수를 읽는다.
        numMeshes = iNumMeshes;

        for (_int i = 0; i < iNumMeshes; ++i)
        {
            _int iLen = 0;
            InFile.read((char*)&iLen, sizeof(_int));                                // 2. 메쉬 이름의 길이를 읽는다.

            _char szMeshName[MAX_PATH];
            InFile.read((char*)szMeshName, sizeof(char) * iLen);                    // 3. 메쉬 이름의 길이만큼 경로를 읽는다.

            _int iMeshMaterialIndex = 0;
            InFile.read((char*)&iMeshMaterialIndex, sizeof(_int));                  // 4. 메쉬의 material 인덱스를 읽는다.

            _int iNumVertices = 0;
            InFile.read((char*)&iNumVertices, sizeof(_int));                        // 6. 메쉬의 정점 개수를 읽는다.

            _int iNumFaces = 0;
            InFile.read((char*)&iNumFaces, sizeof(_int));                           // 6. 메쉬의 면의 개수를 읽는다.

            vector<AI_NONANIM_VTX> vecVtxNonAnimInfos;
            for (_int j = 0; j < iNumVertices; ++j)
            {
                AI_NONANIM_VTX vInfo;
                InFile.read((char*)&vInfo, sizeof(AI_NONANIM_VTX));                 // 7. 메쉬의 각 정점 정보를 읽는다.
                vecVtxNonAnimInfos.push_back(vInfo);                                // 7-1. 메쉬의 정점 정보 벡터에 추가.
            }

            vector<AI_NONANIM_INDEX> vecFaceIndicesNoneAnim;
            for (_int j = 0; j < iNumFaces; ++j)
            {
                AI_NONANIM_INDEX vInfo;
                InFile.read((char*)(&vInfo), sizeof(AI_NONANIM_INDEX));        // 8. 메쉬의 인덱스 정보를 쓴다.
                vecFaceIndicesNoneAnim.push_back(vInfo);                       // 8-1. 메쉬의 인덱스 벡터에 추가
            }

            Mesh* pMesh = Mesh::Create(device.Get(), deviceContext.Get(), szMeshName, iMeshMaterialIndex, vecVtxNonAnimInfos, vecFaceIndicesNoneAnim);
            if (nullptr == pMesh)
                return E_FAIL;

            meshes.push_back(pMesh);
            SafeAddRef(pMesh);
        }
    }


    // 9. Material 개수를 읽는다.
    _int iNumMaterials;
    InFile.read((char*)&iNumMaterials, sizeof(_int));
    materials.resize(iNumMaterials);

    // 플레이어인 경우 Material인덱스를 강제로 변경한다.
    if (bIsPlayer)
    {
        for (auto& pMesh : meshes)
        {
            // 팔 메쉬인 경우 해당 메쉬의 MaterialIndex를 0으로 변경한다.
            if (false == strcmp(pMesh->GetMeshName(), "hero_fpp_101_A_L") || false == strcmp(pMesh->GetMeshName(), "hero_fpp_101_A_R"))
                pMesh->SetMaterialIndex(0);
            // 팔 메쉬가 아닌경우 해당 메쉬의 MaterialIndex를 1로 변경한다.(총의 경우가 이 경우이다)
            else
                pMesh->SetMaterialIndex(1);
        }
    }
    
    // 플레이인 경우 예외적으로 읽어준다.
    if (bIsPlayer)
    {
        if (bReverseLoad)
        {
            materials[0].resize(AI_TEXTURE_TYPE_MAX);

            _char		szDrive[MAX_PATH] = "";
            _char		szDirectory[MAX_PATH] = "";
            _char		szFileName[MAX_PATH] = "hero_fpp_101_A_c";
            _char		szExt[MAX_PATH] = ".png";

            _char		szFullPath[MAX_PATH] = "";
            _splitpath_s(pModelFilePath, szDrive, MAX_PATH, szDirectory, MAX_PATH, nullptr, 0, nullptr, 0);

            strcpy_s(szFullPath, szDrive);
            strcat_s(szFullPath, szDirectory);
            strcat_s(szFullPath, szFileName);
            strcat_s(szFullPath, szExt);

            //DRIVE경로+ 디렉토리 경로 + 텍스처 이름 + 텍스처 확장자 (텍스처도 메시랑 같이 있어야됨)
            _tchar		szPerfectPath[MAX_PATH] = TEXT("");
            MultiByteToWideChar(CP_ACP, 0, szFullPath, _int(strlen(szFullPath)), szPerfectPath, MAX_PATH);
            ID3D11ShaderResourceView* pSRV = { nullptr };

            if (false == strcmp(szExt, ".dds"))
            {
                if (SUCCEEDED(CreateDDSTextureFromFile(device.Get(), szPerfectPath, nullptr, &pSRV)))
                    materials[0][1].push_back(pSRV);
            }
            else if (false == strcmp(szExt, ".tga"))
                int a = 10;
            else
            {
                if (SUCCEEDED(CreateWICTextureFromFile(device.Get(), szPerfectPath, nullptr, &pSRV)))
                    materials[0][1].push_back(pSRV);
            }
            
            for (_int i = 1; i < iNumMaterials; ++i)
            {
                materials[i].resize(AI_TEXTURE_TYPE_MAX);

                for (_int j = 0; j < AI_TEXTURE_TYPE_MAX; ++j)
                {
                    _int iNumTextures = 0;
                    InFile.read((char*)&iNumTextures, sizeof(_int));                   // 10. Material의 텍스쳐 개수를 읽는다.

                    if (0 == iNumTextures)
                    {
                        continue;
                    }
                    else
                    {
                        for (_int k = 0; k < iNumTextures; ++k)
                        {
                            _int iTexturePathLen = 0;
                            InFile.read((char*)&iTexturePathLen, sizeof(_int));                        // 11. 경로 길이를 읽는다.

                            _char szTexturePath[MAX_PATH];
                            InFile.read((char*)szTexturePath, sizeof(char) * iTexturePathLen);         // 12. 경로 읽는다.


                            std::filesystem::path pathObj(pModelFilePath);
                            std::string ext = pathObj.extension().string();
                            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

                            _tchar		szFinalFullPath[MAX_PATH] = TEXT("");
                            MultiByteToWideChar(CP_ACP, 0, szTexturePath, iTexturePathLen, szFinalFullPath, MAX_PATH);


                            ID3D11ShaderResourceView* pSRV = nullptr;

                            if (false == strcmp(ext.c_str(), ".dds"))
                            {
                                if (SUCCEEDED(CreateDDSTextureFromFile(device.Get(), szFinalFullPath, nullptr, &pSRV)))
                                    materials[i][j].push_back(pSRV);
                            }
                            else if (false == strcmp(ext.c_str(), ".tag"))
                            {
                                _int a = 10;
                            }
                            else
                            {
                                if (SUCCEEDED(CreateWICTextureFromFile(device.Get(), szFinalFullPath, nullptr, &pSRV)))
                                    materials[i][j].push_back(pSRV);
                            }
                        }
                    }
                }
            }
        }
        else
        {
            materials[0].resize(AI_TEXTURE_TYPE_MAX);

            _char		szDrive[MAX_PATH] = "";
            _char		szDirectory[MAX_PATH] = "";
            _char		szFileName[MAX_PATH] = "hero_fpp_101_A_c";
            _char		szExt[MAX_PATH] = ".png";

            _char		szFullPath[MAX_PATH] = "";
            _splitpath_s(pModelFilePath, szDrive, MAX_PATH, szDirectory, MAX_PATH, nullptr, 0, nullptr, 0);

            strcpy_s(szFullPath, szDrive);
            strcat_s(szFullPath, szDirectory);
            strcat_s(szFullPath, szFileName);
            strcat_s(szFullPath, szExt);

            //DRIVE경로+ 디렉토리 경로 + 텍스처 이름 + 텍스처 확장자 (텍스처도 메시랑 같이 있어야됨)
            _tchar		szPerfectPath[MAX_PATH] = TEXT("");
            MultiByteToWideChar(CP_ACP, 0, szFullPath, _int(strlen(szFullPath)), szPerfectPath, MAX_PATH);
            ID3D11ShaderResourceView* pSRV = { nullptr };
            if (false == strcmp(szExt, ".dds"))
            {
                if (SUCCEEDED(CreateDDSTextureFromFile(device.Get(), szPerfectPath, nullptr, &pSRV)))
                    materials[0][1].push_back(pSRV);
            }
            else if (false == strcmp(szExt, ".tga"))
                int a = 10;
            else
            {
                if (SUCCEEDED(CreateWICTextureFromFile(device.Get(), szPerfectPath, nullptr, &pSRV)))
                    materials[0][1].push_back(pSRV);
            }

            for (_int i = 0; i < iNumMaterials; ++i)
            {
                materials[i].resize(AI_TEXTURE_TYPE_MAX);

                for (_int j = 0; j < AI_TEXTURE_TYPE_MAX; ++j)
                {
                    _int iNumTextures = 0;
                    InFile.read((char*)&iNumTextures, sizeof(_int));                   // 10. Material의 텍스쳐 개수를 읽는다.

                    if (0 == iNumTextures) continue;

                    for (_int k = 0; k < iNumTextures; ++k)
                    {
                        _int iTexturePathLen = 0;
                        InFile.read((char*)&iTexturePathLen, sizeof(_int));                        // 11. 경로 길이를 읽는다.

                        _char szTexturePath[MAX_PATH];
                        InFile.read((char*)szTexturePath, sizeof(char) * iTexturePathLen);         // 12. 경로 읽는다.


                        std::filesystem::path pathObj(pModelFilePath);
                        std::string ext = pathObj.extension().string();
                        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

                        _tchar		szFinalFullPath[MAX_PATH] = TEXT("");
                        MultiByteToWideChar(CP_ACP, 0, szTexturePath, iTexturePathLen, szFinalFullPath, MAX_PATH);


                        ID3D11ShaderResourceView* pSRV = nullptr;

                        if (false == strcmp(ext.c_str(), ".dds"))
                        {
                            if (SUCCEEDED(CreateDDSTextureFromFile(device.Get(), szFinalFullPath, nullptr, &pSRV)))
                                materials[i][j].push_back(pSRV);
                        }
                        else if (false == strcmp(ext.c_str(), ".tag"))
                        {
                            _int a = 10;
                        }
                        else
                        {
                            if (SUCCEEDED(CreateWICTextureFromFile(device.Get(), szFinalFullPath, nullptr, &pSRV)))
                                materials[i][j].push_back(pSRV);
                        }
                    }
                }
            }
        }       
    }
    else
    {
        for (_int i = 0; i < iNumMaterials; ++i)
        {
            materials[i].resize(AI_TEXTURE_TYPE_MAX);

            for (_int j = 0; j < AI_TEXTURE_TYPE_MAX; ++j)
            {
                _int iNumTextures = 0;
                InFile.read((char*)&iNumTextures, sizeof(_int));                   // 10. Material의 텍스쳐 개수를 읽는다.

                if (0 == iNumTextures) continue;

                for (_int k = 0; k < iNumTextures; ++k)
                {
                    _int iTexturePathLen = 0;
                    InFile.read((char*)&iTexturePathLen, sizeof(_int));                        // 11. 경로 길이를 읽는다.

                    _char szTexturePath[MAX_PATH];
                    InFile.read((char*)szTexturePath, sizeof(char) * iTexturePathLen);         // 12. 경로 읽는다.


                    std::filesystem::path pathObj(pModelFilePath);
                    std::string ext = pathObj.extension().string();
                    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

                    _tchar		szFinalFullPath[MAX_PATH] = TEXT("");
                    MultiByteToWideChar(CP_ACP, 0, szTexturePath, iTexturePathLen, szFinalFullPath, MAX_PATH);


                    ID3D11ShaderResourceView* pSRV = nullptr;

                    if (false == strcmp(ext.c_str(), ".dds"))
                    {
                        if (SUCCEEDED(CreateDDSTextureFromFile(device.Get(), szFinalFullPath, nullptr, &pSRV)))
                            materials[i][j].push_back(pSRV);
                    }
                    else if (false == strcmp(ext.c_str(), ".tag"))
                    {
                        _int a = 10;
                    }
                    else
                    {
                        if (SUCCEEDED(CreateWICTextureFromFile(device.Get(), szFinalFullPath, nullptr, &pSRV)))
                            materials[i][j].push_back(pSRV);
                    }
                }
            }
        }
    }
    

    InFile.close();

    return S_OK;
}


// vector<vector<vector<ID3D11ShaderResourceView*>>>	m_Materials;
// - Material이라는 벡터가 Texture들을 들고 있다 0 ~ 18 번째 종류까지
// - 이 Texture(정확히는 Diffuse Map(Texture))들을 그리기 위한(쉐이딩 하기 위한) ShaderSRV를 Texture 벡터가 가지고 있는 형태이다.
// - (가독성이 많이 떨어지니 따로 클래스 분기 처리하는게 좋다.)
HRESULT Model::ReadyMaterials(const _char* pModelFilePath, _bool bIsPlayer)
{
    numMaterials = aiScene->mNumMaterials;

    materials.resize(numMaterials);

    // 플레이인 경우 예외
    if (bIsPlayer)
    {
        materials[0].resize(AI_TEXTURE_TYPE_MAX);

        _char		szDrive[MAX_PATH] = "";
        _char		szDirectory[MAX_PATH] = "";
        _char		szFileName[MAX_PATH] = "hero_fpp_101_A_c";
        _char		szExt[MAX_PATH] = ".png";

        _char		szFullPath[MAX_PATH] = "";
        _splitpath_s(pModelFilePath, szDrive, MAX_PATH, szDirectory, MAX_PATH, nullptr, 0, nullptr, 0);

        strcpy_s(szFullPath, szDrive);
        strcat_s(szFullPath, szDirectory);
        strcat_s(szFullPath, szFileName);
        strcat_s(szFullPath, szExt);

        //DRIVE경로+ 디렉토리 경로 + 텍스처 이름 + 텍스처 확장자 (텍스처도 메시랑 같이 있어야됨)
        _tchar		szPerfectPath[MAX_PATH] = TEXT("");
        MultiByteToWideChar(CP_ACP, 0, szFullPath, _int(strlen(szFullPath)), szPerfectPath, MAX_PATH);
        ID3D11ShaderResourceView* pSRV = { nullptr };
        if (false == strcmp(szExt, ".dds"))
        {
            if (SUCCEEDED(CreateDDSTextureFromFile(device.Get(), szPerfectPath, nullptr, &pSRV)))
                materials[0][1].push_back(pSRV);
        }
        else if (false == strcmp(szExt, ".tga"))
            int a = 10;
        else
        {
            if (SUCCEEDED(CreateWICTextureFromFile(device.Get(), szPerfectPath, nullptr, &pSRV)))
                materials[0][1].push_back(pSRV);
        }
    }
   

    for (_uint i = 0; i < numMaterials; ++i)
    {
        // AI_TEXTURE_TYPE_MAX 거의 모든 종류의 텍스쳐를 지원하는데 가장 마지막 인덱스를 뜻하는 메크로 이다 18이다.
        // - 0 : Dummy, 1 : Diffuse, 2: 어쩌구... 18 END
        materials[i].resize(AI_TEXTURE_TYPE_MAX);

        // 로드한 m_pAIScene으로 부터 Material을 가져오는데 몇번째 Material을 가져올 것인지.
        // - Material은 여러개 이다. 만약 4개라 가정하면 0번째 Material 부터 가져온다는 뜻이다.
        aiMaterial* pAIMaterial = aiScene->mMaterials[i];

        // 0 ~ 18번째 텍스쳐 종류를 순회한다.
        // - (0은 더미라 보통 1부터 시작하기도 한다.)
        for (_uint j = 1; j < AI_TEXTURE_TYPE_MAX; ++j)
        {
            // GetTextureCount : 어떤 종류의 텍스쳐의 개수를 가져 올 것이냐?
            // - 현재 Diffuse Material에 해당하는 텍스쳐 개수를 가져오고 싶다.
            // - (웬만하면 1개인데 지인짜 가끔 2개 이상씩 나오는 경우가 있다.)
            _uint   iNumTextures = pAIMaterial->GetTextureCount(aiTextureType(j));

           

            // j가 1이라 가정하면 '현재 Diffuse 텍스쳐에 해당하는 개수 만큼 가져온다' 는 뜻이 된다.
            for (_uint k = 0; k < iNumTextures; ++k)
            {
                aiString    strTexturePath;

                // aiTextureType(j) 타입에 해당하는 k 번째 텍스쳐를 가져오고, 이 경로를 strTexturePath에 담는다.
                if (FAILED(pAIMaterial->GetTexture(aiTextureType(j), k, &strTexturePath)))
                    break;

                _char       szDrive[MAX_PATH] = "";         // 드라이브 경로
                _char       szDirectory[MAX_PATH] = "";     // 디렉토리
                _char       szFileName[MAX_PATH] = "";      // file 이름
                _char       szExt[MAX_PATH] = "";             // 확장자

                _char       szFullPath[MAX_PATH] = "";      // 전체 경로


                _splitpath_s(pModelFilePath, szDrive, MAX_PATH, szDirectory, MAX_PATH, nullptr, 0, nullptr, 0);
                _splitpath_s(strTexturePath.data, nullptr, 0, nullptr, 0, szFileName, MAX_PATH, szExt, MAX_PATH);

                strcpy_s(szFullPath, szDrive);
                strcat_s(szFullPath, szDirectory);
                strcat_s(szFullPath, szFileName);
                strcat_s(szFullPath, szExt);

                _tchar		szFinalFullPath[MAX_PATH] = TEXT("");

                MultiByteToWideChar(CP_ACP, 0, szFullPath, _uint(strlen(szFullPath)), szFinalFullPath, MAX_PATH);

                ID3D11ShaderResourceView* pSRV = nullptr;

                if (false == strcmp(szExt, ".dds"))
                {
                    if (SUCCEEDED(CreateDDSTextureFromFile(device.Get(), szFinalFullPath, nullptr, &pSRV)))
                        materials[i][j].push_back(pSRV);
                }
                else if (false == strcmp(szExt, ".tag"))
                {
                    _int a = 10;
                }
                else
                {
                    if (SUCCEEDED(CreateWICTextureFromFile(device.Get(), szFinalFullPath, nullptr, &pSRV)))
                        materials[i][j].push_back(pSRV);
                }
            }
        }
    }

     return S_OK;
}

HRESULT Model::ReadyBones(const aiNode* pAINode, _int iParentBoneIndex)
{
    Bone* pBone = Bone::Create(device.Get(), deviceContext.Get(), pAINode, iParentBoneIndex);

    if (nullptr == pBone)
        return E_FAIL;

    // pBone을 추가한다.
    // 현재 CModel의 m_Bones에 모든 자식 본들을 다 추가해준다.
    bones.push_back(pBone);

    iParentBoneIndex = static_cast<_int>(bones.size() - 1);

    for (_int i = 0; i < _int(pAINode->mNumChildren); ++i)
    {
        ReadyBones(pAINode->mChildren[i], iParentBoneIndex);
    }

    return S_OK;
}


HRESULT Model::ReadyAnimations()
{
    numAnimations = aiScene->mNumAnimations;

    for (_int i = 0; i < numAnimations; ++i)
    {
        Animation* pAnimation = Animation::Create(aiScene->mAnimations[i], this);
        if (nullptr == pAnimation)
            return E_FAIL;

        animations.push_back(pAnimation);
    }

    return S_OK;
}

Model* Model::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, TYPE eModelType, const _char* pModelFilePath, _fmatrix PreTransformMatrix, const vector<_int>& UselessAnimIndex, _bool bIsPlayer, _bool bReadFromFile, _bool bReverseLoad, string strName)
{
    Model* pInstance = new Model(pDevice, pContext);

    if (FAILED(pInstance->InitializePrototype(eModelType, pModelFilePath, PreTransformMatrix, UselessAnimIndex, bIsPlayer, bReadFromFile, bReverseLoad, strName)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CModel");
        SafeRelease(pInstance);
    }
    return pInstance;
}


unique_ptr<Component> Model::Clone(void* pArg)
{
    auto pInstance = CreateComponent<Model>(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        SHOW_ERROR_MESSAGE("Failed to Cloned : CModel");
        return nullptr;
    }

    return pInstance;
}

Model::~Model()
{

    for (auto& Textures : materials)
    {
        for (auto& SRVs : Textures)
        {
            for (auto& pSRV : SRVs)
                SafeRelease(pSRV);

            SRVs.clear();
        }

        Textures.clear();
    }
    materials.clear();


    for (auto& pMesh : meshes)
        SafeRelease(pMesh);
    meshes.clear();


    for (auto& pAnimation : animations)
        SafeRelease(pAnimation);
    animations.clear();


    for (auto& pBone : bones)
        SafeRelease(pBone);
    bones.clear();

    if (false == tempOriginBones.empty())
    {
        for (auto& pBone : tempOriginBones)
            SafeRelease(pBone);
    }

    importer.FreeScene();
}
