#pragma once
#include "BaseObject.h"

namespace Engine
{

	// forward declarations...
	class GameObject;
	class GameInstance;
	class Shader;
	class VIBufferRect;

	class ENGINE_API Renderer final : public BaseObject
	{
	public:
		struct CaptureSettings
		{
			bool redOutline = true;
			bool particleInstancing = true;
			bool showNavigation = false;
			unsigned char outlineMode = 0; // Combined, Depth, Normal
			_uint particleDraws = 0;
			_uint particleCount = 0;
		};
		static CaptureSettings&			Capture();

		enum RENDER_GROUP { RG_PRIORITY, RG_HEIGHT, RG_SHADOW, RG_NONBLEND, RG_NONPICKING, RG_NONLIGHT, RG_BLEND, RG_UI, RG_GLOW, RG_OUTER, RG_DISTORTION, RG_END, };
		Renderer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~Renderer() override;
		static unique_ptr<Renderer>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		HRESULT							Initialize();
		HRESULT							RenderFrame();
		HRESULT							AddRenderObject(RENDER_GROUP eRenderGroup, const shared_ptr<GameObject>& object);
		void							ClearRenderObjects();
#ifdef _DEBUG
		HRESULT							AddDebugComponent(class Component* pDebugCom);
#endif
		void							SetActiveToon(_bool enabled) { toonEnabled = enabled; }
		void							SetActiveBlackOutline(_bool enabled) { blackOutlineEnabled = enabled; }
		void							SetActiveDistortion(_bool enabled) { distortionEnabled = enabled; }
		void							SetActiveGlow(_bool enabled) { glowEnabled = enabled; }
		void							SetActiveSceneBlur(_bool enabled) { adjustBlur = enabled; }
		_bool							IsActiveToon() const { return toonEnabled; }
		_bool							IsActiveBlackOutline() const { return blackOutlineEnabled; }
		_bool							IsActiveDistortion() const { return distortionEnabled; }
		_bool							IsActiveSceneBlur() const { return adjustBlur; }
		_bool							IsActiveGlow() const { return glowEnabled; }

	private:
		HRESULT							RenderPasses();
		HRESULT							BindFullscreenMatrices();
		HRESULT							CreateTextures();
		HRESULT							CreateDepthStencilTextures();
		HRESULT							ConfigureRenderTargetGroups();
		HRESULT							CreateSurfaceDataTextures();
		HRESULT							CreateLightingTextures();
		HRESULT							CreateShadowTextures();
		HRESULT							CreateOutlineTextures();
		HRESULT							CreateGlowTextures();
		HRESULT							CreateDistortionTextures();
		HRESULT							CreateSceneBlurTextures();
		HRESULT							RenderPriority();
		HRESULT							RenderHeight();
		HRESULT							RenderShadow();
		HRESULT							RenderSurfaceData();
		// 빛 연산을 수행한다. 결과를 DiffuseLightTexture에다가 렌더링 해 둔다.
		HRESULT							RenderLights();
		HRESULT							RenderScene();
		HRESULT							CombineScene();
		HRESULT							BlurSceneHorizontal();
		HRESULT							BlurSceneVertical();
		HRESULT							RenderOutline();
		HRESULT							RenderOutlineObjects();
		HRESULT							RenderOutlineEdges();
		HRESULT							RenderGlow();
		HRESULT							RenderGlowObjects();
		HRESULT							DownsampleGlow();
		HRESULT							BlurGlowHorizontal();
		HRESULT							BlurGlowVertical();
		HRESULT							UpsampleGlow();
		HRESULT							RenderDistortion();
		HRESULT							RenderDistortionObjects();
		HRESULT							RenderNonLight();
		HRESULT							RenderBlend();
		HRESULT							RenderUI();
		HRESULT							CreateDepthStencilTexture(_uint iWidth, _uint iHeight, ComPtr<ID3D11DepthStencilView>& pDSV);
		HRESULT							SetViewport(_uint iWidth, _uint iHeight);
		ComPtr<ID3D11Device>			device;
		ComPtr<ID3D11DeviceContext>		deviceContext;
		GameInstance*					gameInstance = nullptr;
		unique_ptr<Shader>				shader;
		unique_ptr<VIBufferRect>		viBuffer;
		vector<shared_ptr<GameObject>>	renderParents;
		list<shared_ptr<GameObject>>	renderObjects[RG_END];
		_float4x4						worldMatrix = {};
		_float4x4						viewMatrix = {};
		_float4x4						projMatrix = {};
		_uint							viewportWidth;
		_uint							viewportHeight;
		static constexpr _uint			shadowWidth = 2048;
		static constexpr _uint			shadowHeight = 1152;
		ComPtr<ID3D11DepthStencilView>	shadowDepthStencilView;
		ComPtr<ID3D11DepthStencilView>	heightDepthStencilView;
		_bool							adjustBlur = false;
		_bool							toonEnabled = true;
		_bool							blackOutlineEnabled = true;
		_bool							distortionEnabled = true;
		_bool							glowEnabled = true;
		ComPtr<ID3D11DepthStencilView>	glowDepthStencilView;
#ifdef _DEBUG
		list<shared_ptr<Component>>		debugComponents;
#endif
	};

}
