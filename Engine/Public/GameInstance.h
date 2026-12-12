#pragma once

#include "Renderer.h"
#include "CameraMatrices.h"
#include "InputDevice.h"
#include "Height.h"
#include "Shadow.h"

/* 1. 클라이언트 개발자가 사용할 만한 엔진에서 제공해주는 기능들을 보여준다 .*/
/* 2. 엔진의 기능을 원활하게 사용할 수 있도록 엔진을 초기화한다.Initialize_Engine */
/* 3. 사용 종료시에 엔진 기능 구현을 위해서 할당했던 모든 데이터를 삭제한다. Release_Engine*/
/* 4. 엔진에서 갱신이 필요한 모든 객체를 한곳에 모아서 갱신해 준다. */

namespace Engine
{

	// forward declarations...
	class Level;
	class GraphicDevice;
	class TimerManager;
	class LevelManager;
	class PrototypeManager;
	class ObjectManager;
	class BaseObject;
	class LightManager;
	class Layer;
	class FontManager;
	class RenderTargetManager;
	class Picking;
	class Collider;
	class Frustum;
	class UIManager;
	class UIParent;
	class UIPanel;
	class UIElement;
	class SoundManager;

	class ENGINE_API GameInstance final : public BaseObject
	{
		DISABLE_COPY(GameInstance)
	public:
		GameInstance();
		virtual ~GameInstance();
		static GameInstance*			GetInstance();
		static unsigned int				DestroyInstance();
		shared_ptr<GameObject>			CloneGameObject(_uint levelIndex, const _wstring& tag, void* arg);
		unique_ptr<Component>			CloneComponent(_uint levelIndex, const _wstring& tag, void* arg);
		/* For.GameInstance */
		HRESULT							InitializeEngine(const ENGINE_DESC& EngineDesc, ID3D11Device** ppDevice, ID3D11DeviceContext** ppContext);
		void							UpdateEngine(_float fTimeDelta);
		HRESULT							BeginFrame(const _float4& vClearColor = _float4(0.f, 0.f, 1.f, 1.f));
		HRESULT							Draw();
		HRESULT							EndFrame();
		void							Clear(const _int iLevelID);
		_float							ComputeRandomNormal();
		_float							ComputeRandom(_float fMin, _float fMax);
		HRESULT							AddTimer(const _wstring& strTimerTag);
		void							UpdateTimeDelta(const _wstring& strTimerTag);
		// For Renderer
		HRESULT							AddRenderObject(Renderer::RENDER_GROUP eRenderGroup, class GameObject* pRenderObject);
		void							SetActiveToon(_bool enabled);
		void							SetActiveBlackOutline(_bool enabled);
		void							SetActiveDistortion(_bool enabled);
		void							SetActiveGlow(_bool enabled);
		// For Level MGR
		HRESULT							OpenLevel(_int iLevelIndex, unique_ptr<Level> pNewLevel);
		// For Proto MGR
		HRESULT							RegisterComponentPrototype(_uint iLevelIdx, const _wstring& strProtoTypeTag, unique_ptr<Component> pProtoType);
		HRESULT							RegisterObjectPrototype(_uint levelIndex, const _wstring& tag, const shared_ptr<GameObject>& prototype);
		// For Obj MGR
		HRESULT							AddGameObjectToLayer(_uint iProtoTypeLevelIdx, const _wstring& strProtoTypeTag, _uint iLevelIdx, const _wstring& strLayerTag, void* pArg = nullptr);
		_bool							RemoveObject(_uint iLevelID, GameObject* pRemoveObject);
		void							ActiveMonsters(_uint iLevelIndex, const _wstring& strLayerTag, const _uint iTriggerID);
		// 단순 충돌만 확인하는 함수
		_bool							CheckIntersectInLayer(_uint iLevelIndex, const _wstring& strLayerTag, const Collider* pSrc);
		// 충돌 정보도 함께 받는 함수
		_bool							CheckIntersectInLayer(_uint iLevelIndex, const _wstring& strLayerTag, const Collider* pSrc, HIT_RESULT& HitResult);
		_bool							CheckIntersectInLayerOnlyProjectile(_uint iLevelIndex, const _wstring& strLayerTag, Collider* pProjectileCol, HIT_RESULT& HitResult);
		// For CameraMatrices
		void							UpdateCameraMatrices();
		void							SetTransformMatrix(CameraMatrices::DTS eState, _fmatrix TransformMatrix);
		// For Light Manager
		HRESULT							AddLight(const LIGHT_DESC& LightDesc);
		void							SetLightColors(_uint index, const _float4& ambient, const _float4& diffuse, const _float4& specular);
		HRESULT							RenderLights(Shader* pShader, VIBufferRect* pVIBuffer);
		HRESULT							EnablePointLight(const string& strLightName);
		HRESULT							DisablePointLight(const string& strLightName);
		HRESULT							SetPointLightPosition(const string& strLightName, _fvector vWorldPos);
		// For RenderTargetManager
		HRESULT							CreateTexture(const _wstring& strTargetTag, _uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor);
		HRESULT							AddRenderTargetToGroup(const _wstring& MRTTaag, const _wstring& strTargetTag);
		HRESULT							BeginRenderTargetGroup(const _wstring& strMRTTag, ID3D11DepthStencilView* pDSV = nullptr, _bool bIsClear = true);
		HRESULT							EndRenderTargetGroup();
		HRESULT							BindTextureToShader(Shader* pShader, const _char* pConstantName, const _wstring& strRenderTargetTag);
		HRESULT							CopyRenderTexture(const _wstring& strTargetTag, ID3D11Texture2D* pDest);
		void							SetActiveSceneBlur(_bool enabled);
		HRESULT							SpawnObjectAtPickingPos(_uint iProtoTypeLevelIdx, const _wstring& strProtoTypeTag, _uint iLevelIdx, const _wstring& strLayerTag, _float3 vSpawnPos, string strName, void* pArg = nullptr);
		HRESULT							SpawnObject(_uint iProtoTypeLevelIdx, const _wstring& strProtoTypeTag, _uint iLevelIdx, const _wstring& strLayerTag, void* pArg = nullptr);
		_bool							KeyCheck(KEY eKey, KEY_STATE eKeyState) { return GetKeyState(eKey) == eKeyState; }
		_bool							KeyPressing(KEY eKey) { return KeyCheck(eKey, KEY_STATE::PRESSING); }
		_bool							KeyDown(KEY eKey) { return KeyCheck(eKey, KEY_STATE::DOWN); }
		_bool							KeyUp(KEY eKey) { return KeyCheck(eKey, KEY_STATE::UP); }
		_bool							MouseCheck(MOUSE_KEY eKey, KEY_STATE eKeyState) { return GetMouseState(eKey) == eKeyState; }
		_bool							MousePressing(MOUSE_KEY eKey) { return MouseCheck(eKey, KEY_STATE::PRESSING); }
		_bool							MouseDown(MOUSE_KEY eKey) {return MouseCheck(eKey, KEY_STATE::DOWN); }
		_bool							MouseUp(MOUSE_KEY eKey) { return MouseCheck(eKey, KEY_STATE::UP); }
		/* Font_Manager */
		HRESULT							AddFont(const _wstring& strFontTag, const _tchar* pFontFilePath);
		HRESULT							RenderFont(const _wstring& strFontTag, const _tchar* pText, const _float2& vPosition, _fvector vColor, _float fRotation = 0.f, const _float2& vOrigin = _float2(0.f, 0.f));
		// Utils
		_vector							ConvertHitNormalToPivotPos(const _float3& vHitNormal);
		void							SetUpHeightTransformMatrix(Height::D3D_TRANSFORM_STATE eState, _fmatrix TransformMatrix);
		_float							ComputeHeight(_fvector vWorldPos);
		void							SetUpShadowTransformMatrix(Shadow::D3D_TRANSFORM_STATE eState, _fmatrix TransformMatrix);
#ifdef _DEBUG
		HRESULT							AddDebugComponent(class Component* pDebugCom);
#endif
		// UI
		HRESULT							AddPanelUIToManager(string strName, UIPanel* pUI);
		HRESULT							AddElementUIToManager(string strName, UIElement* pUI);
		HRESULT							AddElementToPanel(string strPanelName, string strEleName, _float fSX, _float fSY);
		void							SetDamageFont(_int iDamage, _int iColor, _float fSX, _float fSY);
		void							AddPlayerUI(UIParent* pUI);
		void							SetPlayerUIVisible(_bool visible);
		HRESULT							AddElementUIToManagerVertical(string strName, UIElement* pUI);
		void							TransformFrustumToLocalSpace(_fmatrix WorldMatrix);
		/* For SoundManager*/
		void							PlaySoundEffect(const TCHAR* pSoundKey, float fVolume);
		void							PlayBGM(const TCHAR* pSoundKey, float fVolume);
		void							PlayBGM(const TCHAR* pSoundKey, float fVolume, int iUpdate);
		void							Resume();
		void							Pause();
		void							StopBGM();
		void							StopAll();
		void							SetBGMVolume(float fVolume);
		void							SetBGMPitch(float fPitch);
		void							UpdateBGM(const _float& fTimeDelta, const _float& fSpeed);
		void							SetBGM(int iUpdate);
		void							StopSound(_uint eID);
		static void						ReleaseEngine();
		// For Time MGR
		_float							GetTimeDelta(const _wstring& strTimerTag);
		_bool							IsActiveToon() const;
		_bool							IsActiveBlackOutline() const;
		_bool							IsActiveDistortion() const;
		_bool							IsActiveGlow() const;
		Level*							GetCurLevel();
		_uint							GetCurLevelIndex();
		Layer*							FindLayer(_uint iLevelIdx, const _wstring& strLayerTag);
		GameObject*						GetPickedGameObject(_uint iLevelID, _fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos);
		Component*						GetComponent(_uint iLevelIndex, const _wstring& strLayerTag, const _wstring& strComponentTag, _uint iObjectIndex = 0);
		Component*						GetComponent(_uint iLevelIndex, const _wstring& strLayerTag, _uint iParObjetIndex, const _wstring& strPartComponentTag, _uint iObjectIndex = 0);
		// For Tool Project
		// 현재 레이어에 등록된 오브젝트중 가장 뒤에 녀석 빼옴.
		GameObject*						FindObjectInLayer(_uint iProtoTypeLevelIdx, _uint iLevelIdx, const _wstring& strLayerTag, const string& strObjectTag);
		GameObject*						FindLastObjectInLayer(_uint iProtoTypeLevelIdx, _uint iLevelIdx, const _wstring& strLayerTag);
		_matrix							GetTransformMatrix(CameraMatrices::DTS eState);
		_float4x4						GetTransformMatrixFloat4x4(CameraMatrices::DTS eState);
		_float4x4						GetTransformMatrixFloat4x4Inverse(CameraMatrices::DTS eState);
		const _float4*					GetCameraPosition() const;
		const _float4*					GetCameraState(CAMERA_STATE eState);
		_matrix							GetTransformMatrixInverse(CameraMatrices::DTS eState);
		const LIGHT_DESC*				GetLightDesc(_uint iIdx) const;
#ifdef _DEBUG
		ID3D11ShaderResourceView*		GetRenderTargetShaderResourceView(const _wstring& textureName);
		_bool							IsActiveSceneBlur() const;
#endif
		_long							GetMouseMove(MOUSE_MOVE eMouseMove) { return inputDevice->Get_DIMouseMove(eMouseMove); }
		/* Picking */
		_bool							IsPicked(_Inout_ _float4* pWorldPos);
		// Height
		const _float4x4*				GetHeightTransform(Height::D3D_TRANSFORM_STATE eState);
		// Shadow
		const _float4x4*				GetShadowTransform(Shadow::D3D_TRANSFORM_STATE eState);
		UIElement*						GetEleUIFromPanel(string strPanelName, string strEleName);
		UIElement*						GetEleUI(string strEleName);
		UIPanel*						GetPanelUI(string strPanel);
		UIElement*						GetVerticalUI();
		// Frustum
		_bool							IsInFrustumWorldSpace(_fvector vWorldPos, _float fRange = 0.f);
		_bool							IsInFrustumLocalSpace(_fvector vLocalPos, _float fRange = 0.f);
		D3D11_VIEWPORT					GetViewPortDesc();
		_uint							GetNowEffectID();

	private:
		// Key Manager
		const KEY_STATE					GetKeyState(KEY eKey) { return inputDevice->GetKeyState(eKey); }
		const KEY_STATE					GetMouseState(MOUSE_KEY eKey) { return inputDevice->GetMouseKeyState(eKey); }
		static unique_ptr<GameInstance>	instance;
		unique_ptr<GraphicDevice>		graphicDevice;
		unique_ptr<InputDevice>			inputDevice;
		unique_ptr<TimerManager>		timerManager;
		unique_ptr<LevelManager>		levelManager;
		unique_ptr<PrototypeManager>	prototypeManager;
		unique_ptr<ObjectManager>		objectManager;
		unique_ptr<Renderer>			renderer;
		unique_ptr<CameraMatrices>		cameraMatrices;
		unique_ptr<LightManager>		lightManager;
		unique_ptr<FontManager>			fontManager;
		unique_ptr<RenderTargetManager>	renderTargetManager;
		unique_ptr<Picking>				picking;
		unique_ptr<Height>				height;
		unique_ptr<Shadow>				shadow;
		unique_ptr<Frustum>				frustum;
		unique_ptr<UIManager>			uiManager;
		unique_ptr<SoundManager>		soundManager;
	};

}
