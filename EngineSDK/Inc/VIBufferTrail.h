#pragma once
#include "VIBuffer.h"
#include <deque>


namespace Engine
{

class ENGINE_API VIBufferTrail : public VIBuffer
{
public:
	typedef struct
	{
		_float fTrailLength;
		_uint iNumMaxVertices;
		_float fOffset;
		_float fLifeTime;

		_float3 vLocalHigh;
		_float3 vLocalLow;

	}	TRAIL_DESC;


private:
	VIBufferTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	VIBufferTrail(const VIBufferTrail& Prototype);
	virtual ~VIBufferTrail() override = default;

public:
	virtual HRESULT						InitializePrototype() override;
	virtual HRESULT						Initialize(void* pArg) override;

public:
	void								AddVertices(_fmatrix WorldMatrix, _float fTimeDelta);
	void								ResetTrailBuffers();

private:

	_float3								localTrailLow = { 0.0f, -0.5f,0.f };
	_float3								localTrailHigh = { 0.f, 0.5f, 0.f };

	std::deque<VTX_POSTEX_TIME>			trailVertices;
	_uint								usingCnt = 0; // 덱에서 사용하고 있는 실제 사이즈
	_uint								numMaxVertices = 0;
	_uint								trailLength = 0;

	_float								offset = 1.f;
	_float								lifeTime = 0.f;

public:
	static			VIBufferTrail*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual			Component*			Clone(void* pArg) override;
	virtual			void				Free() override;
};

}