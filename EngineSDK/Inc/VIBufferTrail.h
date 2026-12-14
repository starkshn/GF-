#pragma once
#include "VIBuffer.h"
#include <deque>


namespace Engine
{

	class ENGINE_API VIBufferTrail : public VIBuffer
	{
	public:
		struct TRAIL_DESC
		{
			_float	fTrailLength;
			_uint	iNumMaxVertices;
			_float	fOffset;
			_float	fLifeTime;
			_float3	vLocalHigh;
			_float3	vLocalLow;
			bool	useBezier = false;
		};
		VIBufferTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferTrail(const VIBufferTrail& Prototype);
		~VIBufferTrail() override;
		static unique_ptr<VIBufferTrail>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual unique_ptr<Component>		Clone(void* pArg) override;
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		void								AddVertices(_fmatrix WorldMatrix, _float fTimeDelta);
		void								TrimExpiredSamples();
		void								SetBezier(bool enabled);
		bool								IsBezier() const { return bezier; }
		void								SetLifeTime(_float seconds);
		_float								GetLifeTime() const { return lifeTime; }
		void								ResetTrailBuffers();

		void								SetLocalPositions(const _float3& high, const _float3& low);
		_float3								GetLocalHighPosition() const { return _float3(localTrailHigh.x, localTrailHigh.y * offset, localTrailHigh.z); }
		_float3								GetLocalLowPosition() const { return _float3(localTrailLow.x, localTrailLow.y * offset, localTrailLow.z); }

	private:
		void								UploadTrail();

		_float3								localTrailLow = { 0.0f, -0.5f,0.f };
		_float3								localTrailHigh = { 0.f, 0.5f, 0.f };
		std::deque<VTX_POSTEX_TIME>			trailVertices;
		_uint								usingCnt = 0; // 덱에서 사용하고 있는 실제 사이즈
		_uint								numMaxVertices = 0;
		_uint								trailLength = 0;
		_float								offset = 1.f;
		_float								lifeTime = 0.f;
		bool								bezier = false;
		vector<VTX_POSTEX_TIME>				frameVertices;
	};

}
