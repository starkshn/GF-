#pragma once
#include "VIBuffer.h"

namespace Engine
{

	class ENGINE_API VIBufferParticleInstance abstract : public VIBuffer
	{
	public:
		typedef struct particle_desc
		{
			_uint	iNumInstances = 0;		// 인스턴싱 개수
			_float3	vCenter;				// 중심 위치
			_float3	vRange;					// 범위
			_float3	vPivot;					// Pivot 방향 벡터
			_float2	vSpeed;					// 속도
			_float2	vLifeTime;				// 생명주기
			_float2	vSize;					// 크기
			_bool	bIsLoop;				// 루프 여부
		} PARTICLE_DESC;
		VIBufferParticleInstance(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferParticleInstance(const VIBufferParticleInstance& Prototype);
		~VIBufferParticleInstance() override;
		virtual unique_ptr<Component>	Clone(void* pArg) abstract;
		virtual HRESULT					InitializePrototype();
		virtual HRESULT					Initialize(void* pArg);
		virtual HRESULT					Render();
		virtual HRESULT					BindBufferDesc();
		void							DropParticles(_float fTimeDelta);
		void							SpreadParticles(_float fTimeDelta);
		void							ReverseSpreadParticles(_float fTimeDelta);
		void							ResetParticles();
		void							SetParticleCount(_uint count) { if (count && count <= instanceVertices.size()) numInstances = count; }
		void							Activate() { activate = true; }
		void							DeActivate() { activate = false; }
		void							SetPivot(_fvector vPivotDir) { XMStoreFloat3(&pivot, vPivotDir); }
		_bool							IsActivate() { return activate; }
		_bool							IsLoop() { return isLoopParticle; }

	protected:
		ComPtr<ID3D11Buffer>			vbInstance;
		D3D11_BUFFER_DESC				instanceBufferDesc = {};
		D3D11_SUBRESOURCE_DATA			instanceInitialDesc = {};
		_uint							numInstances = 0;
		_uint							numIndexPerInstance = 0;
		_uint							instanceStride = 0;
		vector<VTX_INSTANCE>			instanceVertices;
		_float3							pivot = _float3{ 0.f, 0.f, 0.f };
		_bool							isLoopParticle = false;
		vector<_float>					speeds;
		_float							maxLifeTime = 0.f;
		_bool							activate = false;
		vector<VTX_INSTANCE>			reverseVertices;
	};

}
