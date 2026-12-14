#pragma once
#ifdef _DEBUG
#include "ClientDefines.h"
#include "Level.h"

namespace Client
{
	class TrailTestModel;

	class LevelTrailTest final : public Level
	{
	public:
		LevelTrailTest(ID3D11Device* device, ID3D11DeviceContext* context);
		~LevelTrailTest() override;
		HRESULT							Initialize() override;
		void							Update(const _float& deltaTime) override;
		HRESULT							Render() override;
		void							RenderImgui();
		void							UpdateCamera();
		void							RenderFloor();
		bool							IsCloseRequested() const { return closeRequested; }

	private:
		HRESULT							SelectModel(int index);
		shared_ptr<TrailTestModel>		model;
		int								modelIndex = 0;
		_float3							cameraPosition = { 0.f, 2.5f, 6.f };
		float							cameraYaw = 180.f;
		float							cameraPitch = -10.f;
		float							frameDeltaTime = 0.f;
		bool							rotatingCamera = false;
		bool							closeRequested = false;
		bool							savedState = false;
		_float4x4						savedView = {};
		_float4x4						savedProjection = {};
		LIGHT_DESC						savedLight = {};
	};
}
#endif
