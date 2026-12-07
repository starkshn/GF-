#pragma once

#include "Renderer.h"
#include "CameraMatrices.h"
#include "PrototypeManager.h"
#include "InputDevice.h"
#include "Height.h"
#include "Shadow.h"

#include "UIObject.h"
#include "UIParent.h"
#include "UIPanel.h"
#include "UIElement.h"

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
	class Frustum;
	class UIManager;
	class SoundManager;

	class ENGINE_API GameInstance final : public BaseObject
	{
		DISABLE_COPY(GameInstance)
	private:
		static unique_ptr<GameInstance>	instance;
	public:
		static GameInstance*			GetInstance();
		static unsigned int				DestroyInstance();

	public:
		GameInstance();
		virtual ~GameInstance();

	public: /* For.GameInstance */
		HRESULT							InitializeEngine(const ENGINE_DESC& EngineDesc, ID3D11Device** ppDevice, ID3D11DeviceContext** ppContext);
		void							UpdateEngine(_float fTimeDelta);
		HRESULT							BeginFrame(const _float4& vClearColor = _float4(0.f, 0.f, 1.f, 1.f));
		HRESULT							Draw();
		HRESULT							EndFrame();
		void							Clear(const _int iLevelID);

	public:
		_float							ComputeRandomNormal();
		_float							ComputeRandom(_float fMin, _float fMax);

		// For Time MGR
	public:
		_float							GetTimeDelta(const _wstring& strTimerTag);
		HRESULT							AddTimer(const _wstring& strTimerTag);
		void							UpdateTimeDelta(const _wstring& strTimerTag);


		// For Renderer
	public:
		HRESULT							AddRenderObject(Renderer::RENDER_GROUP eRenderGroup, class GameObject* pRenderObject);
		void							SetToonEnabled(_bool enabled);
		_bool							IsToonEnabled() const;
		void							SetDistortionEnabled(_bool enabled);
		_bool							IsDistortionEnabled() const;
		void							SetGlowEnabled(_bool enabled);
		_bool							IsGlowEnabled() const;


		// For Level MGR
	public:
		HRESULT							OpenLevel(_int iLevelIndex, unique_ptr<Level> pNewLevel);
		Level*							GetCurrentLevel();
		_uint							GetCurrentLevelIndex();

		// For Proto MGR
	public:
		HRESULT							AddPrototype(_uint iLevelIdx, const _wstring& strProtoTypeTag, unique_ptr<Component> pProtoType);
		shared_ptr<GameObject>			CloneGameObject(_uint levelIndex, const _wstring& tag, void* arg);
		HRESULT							AddPrototype(_uint levelIndex, const _wstring& tag, const shared_ptr<GameObject>& prototype);
		unique_ptr<Component>			CloneComponent(_uint levelIndex, const _wstring& tag, void* arg);


		// For Obj MGR
	public:
		HRESULT							AddGameObjectToLayer(_uint iProtoTypeLevelIdx, const _wstring& strProtoTypeTag, _uint iLevelIdx, const _wstring& strLayerTag, void* pArg = nullptr);
		Layer*							FindLayer(_uint iLevelIdx, const _wstring& strLayerTag);
		GameObject*						GetPickedGameObject(_uint iLevelID, _fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos);
		_bool							RemoveObject(_uint iLevelID, GameObject* pRemoveObject);
		Component*						GetComponent(_uint iLevelIndex, const _wstring& strLayerTag, const _wstring& strComponentTag, _uint iObjectIndex = 0);
		Component*						GetComponent(_uint iLevelIndex, const _wstring& strLayerTag, _uint iParObjetIndex, const _wstring& strPartComponentTag, _uint iObjectIndex = 0);

		void							ActiveMonsters(_uint iLevelIndex, const _wstring& strLayerTag, const _uint iTriggerID);

		// 단순 충돌만 확인하는 함수
		_bool							CheckIntersectInLayer(_uint iLevelIndex, const _wstring& strLayerTag, const Collider* pSrc);

		// 충돌 정보도 함께 받는 함수
		_bool							CheckIntersectInLayer(_uint iLevelIndex, const _wstring& strLayerTag, const Collider* pSrc, HIT_RESULT& HitResult);

		_bool							CheckIntersectInLayerOnlyProjectile(_uint iLevelIndex, const _wstring& strLayerTag, Collider* pProjectileCol, HIT_RESULT& HitResult);

		// For Tool Project
	public:
		// 현재 레이어에 등록된 오브젝트중 가장 뒤에 녀석 빼옴.
		GameObject*						FindObjectInLayer(_uint iProtoTypeLevelIdx, _uint iLevelIdx, const _wstring& strLayerTag, const string& strObjectTag);
		GameObject*						FindLastObjectInLayer(_uint iProtoTypeLevelIdx, _uint iLevelIdx, const _wstring& strLayerTag);

		// For CameraMatrices
	public:
		void							SetTransformMatrix(CameraMatrices::DTS eState, _fmatrix TransformMatrix);
		_matrix							GetTransformMatrix(CameraMatrices::DTS eState);
		_float4x4						GetTransformMatrixFloat4x4(CameraMatrices::DTS eState);
		_float4x4						GetTransformMatrixFloat4x4Inverse(CameraMatrices::DTS eState);
		const _float4*					GetCameraPosition() const;
		const _float4*					GetCameraState(CAMERA_STATE eState);
		_matrix							GetTransformMatrixInverse(CameraMatrices::DTS eState);

		// For Light Manager
	public:
		HRESULT							AddLight(const LIGHT_DESC& LightDesc);
		const LIGHT_DESC*				GetLightDesc(_uint iIdx) const;
		HRESULT							RenderLights(Shader* pShader, VIBufferRect* pVIBuffer);
		HRESULT							EnablePointLight(const string& strLightName);
		HRESULT							DisablePointLight(const string& strLightName);
		HRESULT							SetPointLightPosition(const string& strLightName, _fvector vWorldPos);

		// For RenderTargetManager
	public:
		HRESULT							CreateTexture(const _wstring& strTargetTag, _uint iWidth, _uint iHeight, DXGI_FORMAT ePixelFormat, const _float4& vClearColor);
		HRESULT							AddRenderTargetToGroup(const _wstring& MRTTaag, const _wstring& strTargetTag);
		HRESULT							BeginRenderTargetGroup(const _wstring& strMRTTag, ID3D11DepthStencilView* pDSV = nullptr, _bool bIsClear = true);
		HRESULT							EndRenderTargetGroup();
		HRESULT							BindTextureToShader(Shader* pShader, const _char* pConstantName, const _wstring& strRenderTargetTag);
		HRESULT							CopyRenderTexture(const _wstring& strTargetTag, ID3D11Texture2D* pDest);

#ifdef _DEBUG
		ID3D11ShaderResourceView*		GetRenderTargetShaderResourceView(const _wstring& textureName);
		_bool							IsSceneBlurEnabled() const;
#endif

		void							SetSceneBlurEnabled(_bool enabled);


	public:
		HRESULT							SpawnObjectAtPickingPos(_uint iProtoTypeLevelIdx, const _wstring& strProtoTypeTag, _uint iLevelIdx, const _wstring& strLayerTag, _float3 vSpawnPos, string strName, void* pArg = nullptr);
		HRESULT							SpawnObject(_uint iProtoTypeLevelIdx, const _wstring& strProtoTypeTag, _uint iLevelIdx, const _wstring& strLayerTag, void* pArg = nullptr);

		// Key Manager
	private:
		const KEY_STATE					GetKeyState(KEY eKey) { return inputDevice->GetKeyState(eKey); }
		const KEY_STATE					GetMouseState(MOUSE_KEY eKey) { return inputDevice->GetMouseKeyState(eKey); }

	public:
		_bool							KeyCheck(KEY eKey, KEY_STATE eKeyState) { return GetKeyState(eKey) == eKeyState; }
		_bool							KeyPressing(KEY eKey) { return KeyCheck(eKey, KEY_STATE::PRESSING); }
		_bool							KeyDown(KEY eKey) { return KeyCheck(eKey, KEY_STATE::DOWN); }
		_bool							KeyUp(KEY eKey) { return KeyCheck(eKey, KEY_STATE::UP); }


		_bool							MouseCheck(MOUSE_KEY eKey, KEY_STATE eKeyState) { return GetMouseState(eKey) == eKeyState; }
		_bool							MousePressing(MOUSE_KEY eKey) { return MouseCheck(eKey, KEY_STATE::PRESSING); }
		_bool							MouseDown(MOUSE_KEY eKey) {return MouseCheck(eKey, KEY_STATE::DOWN); }
		_bool							MouseUp(MOUSE_KEY eKey) { return MouseCheck(eKey, KEY_STATE::UP); }

		_long							GetMouseMove(MOUSE_MOVE eMouseMove) { return inputDevice->Get_DIMouseMove(eMouseMove); }


	public: /* Font_Manager */
		HRESULT							AddFont(const _wstring& strFontTag, const _tchar* pFontFilePath);
		HRESULT							RenderFont(const _wstring& strFontTag, const _tchar* pText, const _float2& vPosition, _fvector vColor, _float fRotation = 0.f, const _float2& vOrigin = _float2(0.f, 0.f));

	public:
		// Utils
		_vector							ConvertHitNormalToPivotPos(const _float3& vHitNormal);

	public: /* Picking */
		_bool							IsPicked(_Inout_ _float4* pWorldPos);

		// Height
	public:
		const _float4x4*				GetHeightTransform(Height::D3D_TRANSFORM_STATE eState);
		void							SetUpHeightTransformMatrix(Height::D3D_TRANSFORM_STATE eState, _fmatrix TransformMatrix);
		_float							ComputeHeight(_fvector vWorldPos);

		// Shadow
	public:
		const _float4x4*				GetShadowTransform(Shadow::D3D_TRANSFORM_STATE eState);
		void							SetUpShadowTransformMatrix(Shadow::D3D_TRANSFORM_STATE eState, _fmatrix TransformMatrix);

#ifdef _DEBUG
	public:
		HRESULT							AddDebugComponent(class Component* pDebugCom);

#endif

		// UI
	public:
		HRESULT							AddPanelUIToManager(string strName, UIPanel* pUI);
		HRESULT							AddElementUIToManager(string strName, UIElement* pUI);

		HRESULT							AddElementToPanel(string strPanelName, string strEleName, _float fSX, _float fSY);

		UIElement*						GetEleUIFromPanel(string strPanelName, string strEleName);
		UIElement*						GetEleUI(string strEleName);

		UIPanel*						GetPanelUI(string strPanel);

		void							SetDamageFont(_int iDamage, _int iColor, _float fSX, _float fSY);


		void							AddPlayerUI(UIParent* pUI);
		void							SetPlayerUIVisible(_bool visible);

		HRESULT							AddElementUIToManagerVertical(string strName, UIElement* pUI);
		UIElement*						GetVerticalUI();

		// Frustum
	public:
		_bool							IsInFrustumWorldSpace(_fvector vWorldPos, _float fRange = 0.f);
		_bool							IsInFrustumLocalSpace(_fvector vLocalPos, _float fRange = 0.f);
		void							TransformFrustumToLocalSpace(_fmatrix WorldMatrix);


	public:
		D3D11_VIEWPORT					GetViewPortDesc();


	public:/* For SoundManager*/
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
		_uint							GetNowEffectID();

	private:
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

	public:
		static void						ReleaseEngine();
	};

}