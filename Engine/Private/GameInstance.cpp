#include "GameInstance.h"

#include "GraphicDevice.h"
#include "TimerManager.h"
#include "Level.h"
#include "LevelManager.h"
#include "ObjectManager.h"
#include "PrototypeManager.h"
#include "InputDevice.h"
#include "LightManager.h"
#include "FontManager.h"
#include "Layer.h"
#include "RenderTargetManager.h"
#include "RenderTarget.h"
#include "Picking.h"
#include "Frustum.h"
#include "UIManager.h"
#include "UIParent.h"
#include "UIPanel.h"
#include "UIElement.h"
#include "SoundManager.h"

unique_ptr<GameInstance> GameInstance::instance;

GameInstance* GameInstance::GetInstance()
{
    if (!instance)
        instance = make_unique<GameInstance>();
    return instance.get();
}

unsigned int GameInstance::DestroyInstance()
{
    ReleaseEngine();
    return 0;
}

GameInstance::GameInstance()
{
}

HRESULT GameInstance::InitializeEngine(const ENGINE_DESC& EngineDesc, ID3D11Device** ppDevice, ID3D11DeviceContext** ppContext)
{
	graphicDevice = GraphicDevice::Create(EngineDesc.hWnd, EngineDesc.isWindowed, EngineDesc.iViewportWidth, EngineDesc.iViewportHeight, ppDevice, ppContext);
	if (nullptr == graphicDevice)
		return E_FAIL;

	inputDevice = InputDevice::Create(EngineDesc.hInstance, EngineDesc.hWnd);
	if (nullptr == inputDevice)
		return E_FAIL;

	lightManager = LightManager::Create(*ppDevice, *ppContext);
	if (nullptr == lightManager)
		return E_FAIL;

	cameraMatrices = CameraMatrices::Create();
	if (nullptr == cameraMatrices)
		return E_FAIL;

	renderTargetManager = RenderTargetManager::Create(*ppDevice, *ppContext);
	if (nullptr == renderTargetManager)
		return E_FAIL;

	renderer = Renderer::Create(*ppDevice, *ppContext);
	if (nullptr == renderer)
		return E_FAIL;

	prototypeManager = PrototypeManager::Create(EngineDesc.iNumLevels);
	if (nullptr == prototypeManager)
		return E_FAIL;

	objectManager = ObjectManager::Create(EngineDesc.iNumLevels);
	if (nullptr == objectManager)
		return E_FAIL;

	timerManager = TimerManager::Create();
	if (nullptr == timerManager)
		return E_FAIL;

	levelManager = LevelManager::Create();
	if (nullptr == levelManager)
		return E_FAIL;

	fontManager = FontManager::Create(*ppDevice, *ppContext);
	if (nullptr == fontManager)
		return E_FAIL;

	picking = Picking::Create(*ppDevice, *ppContext, EngineDesc.hWnd);
	if (nullptr == picking)
		return E_FAIL;

	height = Height::Create(*ppDevice, *ppContext);
	if (nullptr == height)
		return E_FAIL;

	shadow = Shadow::Create(*ppDevice, *ppContext);
	if (nullptr == shadow)
		return E_FAIL;

	frustum = Frustum::Create();
	if (nullptr == frustum)
		return E_FAIL;

	uiManager = UIManager::Create();
	if (nullptr == uiManager)
		return E_FAIL;

	soundManager = SoundManager::Create();
	if (!soundManager)
		return E_FAIL;

	return S_OK;
}

void GameInstance::UpdateEngine(_float fTimeDelta)
{
	levelManager->Update(fTimeDelta);

	picking->Update();

	static _bool bFirst = false;
	if (!bFirst)
	{
		bFirst = true;
		height->Update();
	}

	inputDevice->Update();


	objectManager->PriorityUpdate(fTimeDelta);

	// 뷰, 투영이 완성된 시점이다.
	cameraMatrices->Update();

	frustum->Update();

	objectManager->Update(fTimeDelta);

	objectManager->LateUpdate(fTimeDelta);

	uiManager->Update(fTimeDelta);
}

HRESULT GameInstance::BeginFrame(const _float4 & vClearColor)
{
	// 241003
	// RTV를 ClearColor로 밀어준다.
	graphicDevice->Clear_BackBuffer_View(vClearColor);

	// DSV를 1으로 초기화 해준다. 깊이값을 재설정 하기 위해 -> 비교해야하기 때문이다.
	// VS 를 거치고 나면 카메라를 기준으로 한 Z값, NDC로 바뀌는데 0~1 사이의 값을 기록하기 때문이다.
	// 0은 카메라랑 가장 가까이에 있는 값이고 1은 가장 멀리 있는 값이다.
	graphicDevice->Clear_DepthStencil_View();

	return S_OK;
}

// Rendering과 똑같다.
HRESULT GameInstance::Draw()
{
	renderer->RenderFrame();

	levelManager->Render();

	return S_OK;
}

HRESULT GameInstance::EndFrame()
{
	return graphicDevice->Present();
}

void GameInstance::Clear(const _int iLevelID)
{
	// 특정 레벨용 객체들을 지운다.
	objectManager->Clear(iLevelID);
	prototypeManager->Clear(iLevelID);
	// m_pLightManager->Clear(iLevelID);
}

_float GameInstance::ComputeRandomNormal()
{
	return (_float)rand() / RAND_MAX;
}

_float GameInstance::ComputeRandom(_float fMin, _float fMax)
{
	return fMin + (fMax - fMin) * ComputeRandomNormal();
}

_float GameInstance::GetTimeDelta(const _wstring & strTimerTag)
{
	if (nullptr == timerManager)
		return 0.f;

	return timerManager->GetTimeDelta(strTimerTag);
}

HRESULT GameInstance::AddTimer(const _wstring & strTimerTag)
{
	if (nullptr == timerManager)
		return E_FAIL;

	return timerManager->AddTimer(strTimerTag);
}

void GameInstance::UpdateTimeDelta(const _wstring & strTimerTag)
{
	if (nullptr == timerManager)
		return;

	return timerManager->UpdateTimeDelta(strTimerTag);
}

void GameInstance::SetActiveBlackOutline(_bool enabled)
{
    if (renderer)
        renderer->SetActiveBlackOutline(enabled);
}

_bool GameInstance::IsActiveBlackOutline() const
{
    return renderer && renderer->IsActiveBlackOutline();
}

void GameInstance::SetActiveToon(_bool enabled)
{
	if (renderer)
		renderer->SetActiveToon(enabled);
}

_bool GameInstance::IsActiveToon() const
{
	return renderer && renderer->IsActiveToon();
}

void GameInstance::SetActiveDistortion(_bool enabled)
{
	if (renderer)
		renderer->SetActiveDistortion(enabled);
}

_bool GameInstance::IsActiveDistortion() const
{
	return renderer && renderer->IsActiveDistortion();
}

void GameInstance::SetActiveGlow(_bool enabled)
{
	if (renderer)
		renderer->SetActiveGlow(enabled);
}

_bool GameInstance::IsActiveGlow() const
{
	return renderer && renderer->IsActiveGlow();
}

HRESULT GameInstance::AddRenderObject(Renderer::RENDER_GROUP eRenderGroup, GameObject* pRenderObject)
{
	if (nullptr == renderer || nullptr == pRenderObject)
		return E_FAIL;

	return renderer->AddRenderObject(eRenderGroup, pRenderObject->weak_from_this().lock());
}

HRESULT GameInstance::OpenLevel(_int iLevelIndex, unique_ptr<Level> pNewLevel)
{
	if (nullptr == levelManager)
		return E_FAIL;

	return levelManager->OpenLevel(iLevelIndex, move(pNewLevel));
}

Level* GameInstance::GetCurLevel()
{
	if (nullptr == levelManager)
		return nullptr;

	return levelManager->GetCurLevel();
}

_uint GameInstance::GetCurLevelIndex()
{
	return levelManager->GetCurLevelIndex();
}

HRESULT GameInstance::RegisterComponentPrototype(_uint iLevelIdx, const _wstring& strProtoTypeTag, unique_ptr<Component> pProtoType)
{
	if (nullptr == prototypeManager)
		return E_FAIL;

	return prototypeManager->RegisterComponentPrototype(iLevelIdx, strProtoTypeTag, move(pProtoType));
}

shared_ptr<GameObject> GameInstance::CloneGameObject(_uint levelIndex, const _wstring& tag, void* arg)
{
    return prototypeManager ? prototypeManager->CloneGameObject(levelIndex, tag, arg) : nullptr;
}

HRESULT GameInstance::RegisterObjectPrototype(_uint levelIndex, const _wstring& tag, const shared_ptr<GameObject>& prototype)
{
    return prototypeManager ? prototypeManager->RegisterObjectPrototype(levelIndex, tag, prototype) : E_FAIL;
}

HRESULT GameInstance::AddGameObjectToLayer(_uint iProtoTypeLevelIdx, const _wstring& strProtoTypeTag, _uint iLevelIdx, const _wstring& strLayerTag, void* pArg)
{
	if (nullptr == objectManager)
		return E_FAIL;

	return objectManager->AddGameObjectToLayer(iProtoTypeLevelIdx, strProtoTypeTag, iLevelIdx, strLayerTag, pArg);
}

Layer* GameInstance::FindLayer(_uint iLevelIdx, const _wstring& strLayerTag)
{
	if (nullptr == objectManager)
		return nullptr;

	return objectManager->FindLayer(iLevelIdx, strLayerTag);
}

GameObject* GameInstance::GetPickedGameObject(_uint iLevelID, _fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos)
{
	if (nullptr == objectManager)
		return nullptr;

	return objectManager->GetPickedGameObject(iLevelID, vRayOrigin, vRayDir, fDist, vPickingPos);
}

_bool GameInstance::RemoveObject(_uint iLevelID, GameObject* pRemoveObject)
{
	if (nullptr == objectManager)
		return false;

	return objectManager->RemoveObject(iLevelID, pRemoveObject);
}

Component* GameInstance::GetComponent(_uint iLevelIndex, const _wstring& strLayerTag, const _wstring& strComponentTag, _uint iObjectIndex)
{
	if (nullptr == objectManager)
		return nullptr;

	return objectManager->GetComponent(iLevelIndex, strLayerTag, strComponentTag, iObjectIndex);
}

Component* GameInstance::GetComponent(_uint iLevelIndex, const _wstring& strLayerTag, _uint iPartObjetIndex, const _wstring& strPartComponentTag, _uint iObjectIndex)
{
	if (nullptr == objectManager)
		return nullptr;

	return objectManager->GetComponent(iLevelIndex, strLayerTag, iPartObjetIndex, strPartComponentTag, iObjectIndex);
}

void GameInstance::ActiveMonsters(_uint iLevelIndex, const _wstring& strLayerTag, const _uint iTriggerID)
{
	if (nullptr == objectManager)
		return;

	Layer* pLayer = objectManager->FindLayer(iLevelIndex, strLayerTag);
	if (nullptr != pLayer)
		pLayer->ActiveMonsters();
}

_bool GameInstance::CheckIntersectInLayer(_uint iLevelIndex, const _wstring& strLayerTag, const Collider* pSrc)
{
	if (nullptr == objectManager)
		return false;

	Layer* pLayer = objectManager->FindLayer(iLevelIndex, strLayerTag);
	if (nullptr != pLayer)
		return pLayer->CheckIntersect(pSrc);
	return false;
}

_bool GameInstance::CheckIntersectInLayer(_uint iLevelIndex, const _wstring& strLayerTag, const Collider* pSrcAABB, HIT_RESULT& HitResult)
{
	if (nullptr == objectManager)
		return false;

	Layer* pLayer = objectManager->FindLayer(iLevelIndex, strLayerTag);
	if (nullptr != pLayer)
		return pLayer->CheckIntersect(pSrcAABB, HitResult);
	return false;
}

_bool GameInstance::CheckIntersectInLayerOnlyProjectile(_uint iLevelIndex, const _wstring& strLayerTag, Collider* pProjectileCol, HIT_RESULT& HitResult)
{
	if (nullptr == objectManager)
		return false;

	Layer* pLayer = objectManager->FindLayer(iLevelIndex, strLayerTag);
	if (nullptr != pLayer)
		return pLayer->CheckIntersectOnlyProjectile(pProjectileCol, HitResult);
	return false;
}

GameObject* GameInstance::FindObjectInLayer(_uint iProtoTypeLevelIdx, _uint iLevelIdx, const _wstring& strLayerTag, const string& strObjectTag)
{
	if (nullptr == objectManager)
		return nullptr;

	return objectManager->GetGameObjectInLayer(iProtoTypeLevelIdx, iLevelIdx, strLayerTag, strObjectTag);
}

GameObject* GameInstance::FindLastObjectInLayer(_uint iProtoTypeLevelIdx, _uint iLevelIdx, const _wstring& strLayerTag)
{
	if (nullptr == objectManager)
		return nullptr;

	return objectManager->GetGameObjectInLayerBack(iProtoTypeLevelIdx, iLevelIdx, strLayerTag);
}

void GameInstance::UpdateCameraMatrices()
{
	cameraMatrices->Update();
}

void GameInstance::SetTransformMatrix(CameraMatrices::DTS eState, _fmatrix TransformMatrix)
{
	if (nullptr == cameraMatrices)
		return;

	return cameraMatrices->SetTransformMatrix(eState, TransformMatrix);
}

_matrix GameInstance::GetTransformMatrix(CameraMatrices::DTS eState)
{
	if (nullptr == cameraMatrices)
		return XMMatrixIdentity();

	return cameraMatrices->GetTransformMatrix(eState);
}

_float4x4 GameInstance::GetTransformMatrixFloat4x4(CameraMatrices::DTS eState)
{
	if (nullptr == cameraMatrices)
		return _float4x4();

	return cameraMatrices->GetTransformMatrixFloat4x4(eState);
}

const _float4* GameInstance::GetCameraPosition() const
{
	if (nullptr == cameraMatrices)
		return nullptr;

	return cameraMatrices->GetCamPosition();
}

const _float4* GameInstance::GetCameraState(CAMERA_STATE eState)
{
	if (nullptr == cameraMatrices)
		return nullptr;

	return cameraMatrices->GetCameraState(eState);
}

_matrix GameInstance::GetTransformMatrixInverse(CameraMatrices::DTS eState)
{
	if (nullptr == cameraMatrices)
		return XMMatrixIdentity();

	return cameraMatrices->GetTransformMatrixInverse(eState);
}

_float4x4 GameInstance::GetTransformMatrixFloat4x4Inverse(CameraMatrices::DTS eState)
{
	if (nullptr == cameraMatrices)
		return _float4x4();

	return cameraMatrices->GetTransformMatrixFloat4x4Inverse(eState);
}

HRESULT GameInstance::AddLight(const LIGHT_DESC& LightDesc)
{
	if (nullptr == lightManager)
		return E_FAIL;

	return lightManager->AddLight(LightDesc);
}

void GameInstance::SetLightColors(_uint index, const _float4& ambient, const _float4& diffuse, const _float4& specular)
{
	if (lightManager)
		lightManager->SetLightColors(index, ambient, diffuse, specular);
}

const LIGHT_DESC* GameInstance::GetLightDesc(_uint iIdx) const
{
	if (nullptr == lightManager)
		return nullptr;

	return lightManager->GetLightDesc(iIdx);
}

HRESULT GameInstance::RenderLights(Shader* pShader, VIBufferRect* pVIBuffer)
{
	if (nullptr == lightManager)
		return E_FAIL;

	return lightManager->Render(pShader, pVIBuffer);
}

HRESULT GameInstance::EnablePointLight(const string& strLightName)
{
	if (nullptr == lightManager)
		return E_FAIL;

	lightManager->ActiveLight(strLightName);
	return S_OK;
}

HRESULT GameInstance::DisablePointLight(const string& strLightName)
{
	if (nullptr == lightManager)
		return E_FAIL;

	lightManager->DeActiveLight(strLightName);
	return S_OK;
}

HRESULT GameInstance::SetPointLightPosition(const string& strLightName, _fvector vWorldPos)
{
	if (nullptr == lightManager)
		return E_FAIL;

	lightManager->UpdateLightPos(strLightName, vWorldPos);
	return S_OK;
}

HRESULT GameInstance::CreateTexture(const _wstring& strTargetTag, _uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor)
{
	if (nullptr == renderTargetManager)
		return E_FAIL;

	return renderTargetManager->CreateTexture(strTargetTag, iWidth, iHeight, ePixelFormat, vClearColor);
}

HRESULT GameInstance::AddRenderTargetToGroup(const _wstring& strMRTTag, const _wstring& strTargetTag)
{
	if (nullptr == renderTargetManager)
		return E_FAIL;

	return renderTargetManager->AddRenderTargetToGroup(strMRTTag, strTargetTag);
}

HRESULT GameInstance::BeginRenderTargetGroup(const _wstring& strMRTTag, ID3D11DepthStencilView* pDSV, _bool bIsClear)
{
	if (nullptr == renderTargetManager)
		return E_FAIL;

	return renderTargetManager->BeginRenderTargetGroup(strMRTTag, pDSV, bIsClear);
}

HRESULT GameInstance::EndRenderTargetGroup()
{
	if (nullptr == renderTargetManager)
		return E_FAIL;
	return renderTargetManager->EndRenderTargetGroup();
}

#ifdef _DEBUG
ID3D11ShaderResourceView* GameInstance::GetRenderTargetShaderResourceView(const _wstring& textureName)
{
    if (!renderTargetManager)
        return nullptr;
    RenderTarget* target = renderTargetManager->FindRenderTarget(textureName);
    return target ? target->GetShaderResourceView() : nullptr;
}

_bool GameInstance::IsActiveSceneBlur() const
{
    return renderer && renderer->IsActiveSceneBlur();
}
#endif

HRESULT GameInstance::BindTextureToShader(Shader* pShader, const _char* pConstantName, const _wstring& strRenderTargetTag)
{
	if (nullptr == renderTargetManager)
		return E_FAIL;

	return renderTargetManager->BindTextureToShader(pShader, pConstantName, strRenderTargetTag);
}

HRESULT GameInstance::CopyRenderTexture(const _wstring& strTargetTag, ID3D11Texture2D* pDest)
{
	if (nullptr == renderTargetManager)
		return E_FAIL;
	return renderTargetManager->CopyRenderTexture(strTargetTag, pDest);
}

void GameInstance::SetActiveSceneBlur(_bool enabled)
{
	if (nullptr == renderer)
		return;

	return renderer->SetActiveSceneBlur(enabled);
}

HRESULT GameInstance::SpawnObjectAtPickingPos(_uint iProtoTypeLevelIdx, const _wstring& strProtoTypeTag, _uint iLevelIdx, const _wstring& strLayerTag, _float3 vSpawnPos, string strName, void* pArg)
{
	if (nullptr == objectManager)
		return E_FAIL;

	return objectManager->SpawnObjectAtPickingPos(iProtoTypeLevelIdx, strProtoTypeTag, iLevelIdx, strLayerTag, vSpawnPos, strName, pArg);
}

HRESULT GameInstance::SpawnObject(_uint iProtoTypeLevelIdx, const _wstring& strProtoTypeTag, _uint iLevelIdx, const _wstring& strLayerTag, void* pArg)
{
	if (nullptr == objectManager)
		return E_FAIL;

	return objectManager->SpawnObject(iProtoTypeLevelIdx, strProtoTypeTag, iLevelIdx, strLayerTag, pArg);
}

HRESULT GameInstance::AddFont(const _wstring& strFontTag, const _tchar* pFontFilePath)
{
	return fontManager->AddFont(strFontTag, pFontFilePath);
}

HRESULT GameInstance::RenderFont(const _wstring& strFontTag, const _tchar* pText, const _float2& vPosition, _fvector vColor, _float fRotation, const _float2& vOrigin)
{
	return fontManager->RenderFont(strFontTag, pText, vPosition, vColor, fRotation, vOrigin);
}

_vector GameInstance::ConvertHitNormalToPivotPos(const _float3& vHitNormal)
{
	// AABB 왼쪽 면 맞은 경우
	if (XMVector3Equal(XMLoadFloat3(&vHitNormal), _vector{ -1.f, 0.f, 0.f }))
		return _fvector{ 1.f, 0.f, 0.f, 1.f };

	// 오른쪽 면 맞은 경우
	else if (XMVector3Equal(XMLoadFloat3(&vHitNormal), _vector{ 1.f, 0.f, 0.f }))
		return _fvector{ -1.f, 0.f, 0.f, 1.f };

	// 후면 맞은 경우, z축이 가장 작은 경우
	else if (XMVector3Equal(XMLoadFloat3(&vHitNormal), _vector{ 0.f, 0.f, -1.f }))
		return _fvector{ 0.f, 0.f, -1.f, 1.f };

	// 전면 맞은 경우
	else if (XMVector3Equal(XMLoadFloat3(&vHitNormal), _vector{ 0.f, 0.f, 1.f }))
		return _fvector{ 0.f, 0.f, 1.f, 1.f };

	// 윗면 맞은 경우 (땅바닥)
	else if (XMVector3Equal(XMLoadFloat3(&vHitNormal), _vector{ 0.f, 1.f, 0.f }))
		return _fvector{ 0.f, -1.f, 0.f, 1.f };

	// 밑면 맞은 경우 (천장)
	else if (XMVector3Equal(XMLoadFloat3(&vHitNormal), _vector{ 0.f, -1.f, 0.f }))
		return _fvector{ 0.f, 1.f, 0.f, 1.f };
}

_bool GameInstance::IsPicked(_float4* pWorldPos)
{
	return picking->IsPicked(pWorldPos);
}

const _float4x4* GameInstance::GetHeightTransform(Height::D3D_TRANSFORM_STATE eState)
{
	if (nullptr == height)
		return nullptr;

	return height->GetHeightTransform(eState);
}

void GameInstance::SetUpHeightTransformMatrix(Height::D3D_TRANSFORM_STATE eState, _fmatrix TransformMatrix)
{
	if (nullptr == height)
		return;

	height->SetUpTransformMatrix(eState, TransformMatrix);
}

_float GameInstance::ComputeHeight(_fvector vWorldPos)
{
	if (nullptr == height)
		return 0.f;

	return height->ComputeHeight(vWorldPos);
}

const _float4x4* GameInstance::GetShadowTransform(Shadow::D3D_TRANSFORM_STATE eState)
{
	if (nullptr == shadow)
		return nullptr;

	return shadow->GetShadowTransform(eState);
}

void GameInstance::SetUpShadowTransformMatrix(Shadow::D3D_TRANSFORM_STATE eState, _fmatrix TransformMatrix)
{
	if (nullptr == shadow)
		return;

	shadow->SetUpTransformMatrix(eState, TransformMatrix);
}

#ifdef _DEBUG
HRESULT GameInstance::AddDebugComponent(Component* pDebugCom)
{
	if (nullptr == renderer)
		return E_FAIL;
	return renderer->AddDebugComponent(pDebugCom);
}
#endif

HRESULT GameInstance::AddPanelUIToManager(string strName, UIPanel* pUI)
{
    if (!pUI) return E_FAIL;
    auto ui = static_pointer_cast<UIPanel>(pUI->weak_from_this().lock());
    if (!ui) return E_FAIL;
	if (uiManager->GetPanelUI(strName))
		return E_FAIL;

	if (FAILED(uiManager->AddPanelUI(strName, ui, pUI->GetShowType())))
		return E_FAIL;
	return S_OK;
}

HRESULT GameInstance::AddElementUIToManager(string strName, UIElement* pUI)
{
    if (!pUI) return E_FAIL;
    auto ui = static_pointer_cast<UIElement>(pUI->weak_from_this().lock());
    if (!ui) return E_FAIL;
	if (uiManager->GetElementUI(strName))
		return E_FAIL;

	if (FAILED(uiManager->AddElementUI(strName, ui)))
		return E_FAIL;
	return S_OK;
}

HRESULT GameInstance::AddElementUIToManagerVertical(string strName, UIElement* pUI)
{
    if (!pUI) return E_FAIL;
    auto ui = static_pointer_cast<UIElement>(pUI->weak_from_this().lock());
    if (!ui) return E_FAIL;
	uiManager->AddElementVertical(strName, ui);
	return S_OK;
}

UIElement* GameInstance::GetVerticalUI()
{
	return uiManager->GetElementVertical();
}

HRESULT GameInstance::AddElementToPanel(string strPanelName, string strEleName, _float fSX, _float fSY)
{
	UIPanel* pPanel = uiManager->GetPanelUI(strPanelName);
	if (!pPanel)
	{
		SHOW_ERROR_MESSAGE("pPanel not exist");
		return E_FAIL;
	}

	UIElement* pEle = uiManager->GetElementUI(strEleName);
	if (!pEle)
	{
		SHOW_ERROR_MESSAGE("pEle not exist");
		return E_FAIL;
	}

	if (FAILED(pPanel->AddChild(pEle, strEleName, fSX, fSY)))
		return E_FAIL;
	return S_OK;
}

UIElement* GameInstance::GetEleUIFromPanel(string strPanelName, string strEleName)
{
	if (!uiManager->GetPanelUI(strPanelName))
		return nullptr;
	return uiManager->GetPanelUI(strPanelName)->GetChildUI(strEleName);
}

UIElement* GameInstance::GetEleUI(string strEleName)
{
	return uiManager->GetElementUI(strEleName);
}

UIPanel* GameInstance::GetPanelUI(string strPanel)
{
	if (uiManager)
	{
		return uiManager->GetPanelUI(strPanel);
	}
	return nullptr;
}

void GameInstance::SetDamageFont(_int iDamage, _int iColor, _float fSX, _float fSY)
{
	if (!uiManager)
		return;

	uiManager->SetDamageFont(iDamage, iColor, fSX, fSY);
}

void GameInstance::AddPlayerUI(UIParent* pUI)
{
	if (!uiManager)
		return;
	uiManager->AddPlayerUI(pUI);
}

void GameInstance::SetPlayerUIVisible(_bool visible)
{
    if (uiManager)
        uiManager->SetPlayerUIVisible(visible);
}

_bool GameInstance::IsInFrustumWorldSpace(_fvector vWorldPos, _float fRange)
{
	if (nullptr == frustum)
		return false;
	return frustum->IsInWorldSpace(vWorldPos, fRange);
}

_bool GameInstance::IsInFrustumLocalSpace(_fvector vLocalPos, _float fRange)
{
	if (nullptr == frustum)
		return false;
	return frustum->IsInLocalSpace(vLocalPos, fRange);
}

void GameInstance::TransformFrustumToLocalSpace(_fmatrix WorldMatrix)
{
	if (nullptr == frustum)
		return;

	frustum->TransformToLocalSpace(WorldMatrix);
}

D3D11_VIEWPORT GameInstance::GetViewPortDesc()
{
	return picking->GetViewPortDesc();
}

void GameInstance::ReleaseEngine()
{
    if (!instance)
        return;
    // Join the loading thread while all engine services are still available.
    ResetRef(instance->levelManager);
    ResetRef(instance);
}

void GameInstance::PlaySoundEffect(const TCHAR* pSoundKey, float fVolume)
{
	soundManager->PlaySoundEffect(pSoundKey, fVolume);
}

void GameInstance::PlayBGM(const TCHAR* pSoundKey, float fVolume)
{
	soundManager->PlayBGM(pSoundKey, fVolume);
}

void GameInstance::PlayBGM(const TCHAR* pSoundKey, float fVolume, int iUpdate)
{
	soundManager->PlayBGM(pSoundKey, fVolume, iUpdate);
}

void GameInstance::Resume()
{
	soundManager->Resume();
}

void GameInstance::Pause()
{
	soundManager->Pause();
}

void GameInstance::StopBGM()
{
	soundManager->StopBGM();
}

void GameInstance::StopAll()
{
	soundManager->StopAll();
}

void GameInstance::SetBGMVolume(float fVolume)
{
	soundManager->SetBGMVolume(fVolume);
}

void GameInstance::SetBGMPitch(float fPitch)
{
	soundManager->SetBGMPitch(fPitch);
}

void GameInstance::UpdateBGM(const _float& fTimeDelta, const _float& fSpeed)
{
	soundManager->UpdateBGM(fTimeDelta, fSpeed);
}

void GameInstance::SetBGM(int iUpdate)
{
	soundManager->SetBGM(iUpdate);
}

void GameInstance::StopSound(_uint eID)
{
	soundManager->StopSound(eID);
}

_uint GameInstance::GetNowEffectID()
{
	return soundManager->Get_NowEffectID();
}

GameInstance::~GameInstance()
{

	ResetRef(renderer);
	ResetRef(renderTargetManager);
	ResetRef(inputDevice);
	ResetRef(uiManager);
	ResetRef(objectManager);
	ResetRef(prototypeManager);
	ResetRef(levelManager);
	ResetRef(timerManager);
	ResetRef(graphicDevice);
	ResetRef(cameraMatrices);
	ResetRef(lightManager);
	ResetRef(fontManager);
	ResetRef(picking);
	ResetRef(height);
	ResetRef(shadow);
	ResetRef(frustum);
	ResetRef(soundManager);
}

unique_ptr<Component> GameInstance::CloneComponent(_uint levelIndex, const _wstring& tag, void* arg)
{
    return prototypeManager ? prototypeManager->CloneComponent(levelIndex, tag, arg) : nullptr;
}
