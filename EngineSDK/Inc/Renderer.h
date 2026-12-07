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
		enum RENDER_GROUP { RG_PRIORITY, RG_HEIGHT, RG_SHADOW, RG_NONBLEND, RG_NONPICKING, RG_NONLIGHT, RG_BLEND, RG_UI, RG_GLOW, RG_OUTER, RG_DISTORTION, RG_END, };

	public:
		Renderer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		HRESULT							Initialize();
		HRESULT							AddRenderObject(RENDER_GROUP eRenderGroup, const shared_ptr<GameObject>& object);
		HRESULT							RenderFrame();
		void							ClearRenderObjects();
	private:
		HRESULT							RenderPasses();
	public:


#ifdef _DEBUG

	public:
		HRESULT							AddDebugComponent(class Component* pDebugCom);

#endif

	public:
		void							SetToonEnabled(_bool enabled) { toonEnabled = enabled; }
		_bool							IsToonEnabled() const { return toonEnabled; }
		void							SetDistortionEnabled(_bool enabled) { distortionEnabled = enabled; }
		_bool							IsDistortionEnabled() const { return distortionEnabled; }
		_bool							IsSceneBlurEnabled() const { return adjustBlur; }
		void							SetGlowEnabled(_bool enabled) { glowEnabled = enabled; }
		_bool							IsGlowEnabled() const { return glowEnabled; }

		void							SetSceneBlurEnabled(_bool enabled) { adjustBlur = enabled; }

	private:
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

	private:
		ComPtr<ID3D11Device>			device;
		ComPtr<ID3D11DeviceContext>		deviceContext;
		GameInstance*					gameInstance = nullptr;

	private:
		unique_ptr<Shader>				shader;
		unique_ptr<VIBufferRect>		viBuffer;

	private:
		vector<shared_ptr<GameObject>>	renderParents;
		list<shared_ptr<GameObject>>	renderObjects[RG_END];
		_float4x4						worldMatrix = {};
		_float4x4						viewMatrix = {};
		_float4x4						projMatrix = {};
		_uint							viewportWidth;
		_uint							viewportHeight;
		ComPtr<ID3D11DepthStencilView>	shadowDepthStencilView;
		_bool							adjustBlur = false;
		_bool							toonEnabled = false;
		_bool							distortionEnabled = true;
		_bool							glowEnabled = true;

		ComPtr<ID3D11DepthStencilView>	glowDepthStencilView;

#ifdef _DEBUG

	private:
		list<shared_ptr<Component>>		debugComponents;

#endif

	private:
		HRESULT							CreateDepthStencilTexture(_uint iWidth, _uint iHeight, ComPtr<ID3D11DepthStencilView>& pDSV);
		HRESULT							SetViewport(_uint iWidth, _uint iHeight);


	public:
		static unique_ptr<Renderer>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~Renderer() override;
	};

}