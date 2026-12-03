#pragma once
#include "VIBuffer.h"

namespace Engine
{

class ENGINE_API VIBufferTempWater final : public VIBuffer
{
private:
	VIBufferTempWater(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	VIBufferTempWater(const VIBufferTempWater& Prototype);
	virtual ~VIBufferTempWater() override = default;

public:
	virtual HRESULT					InitializePrototype() override;
	virtual HRESULT					Initialize(void* pArg) override;

public:
	HRESULT							ResetVtxCnt(_int iCntX, _int iCntZ);
	void							UpdateYPos(_float fDT, _float fSP);

private:
	_uint							cntX, cntZ;
	_bool							up = true;

public:
	static VIBufferTempWater*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual Component*				Clone(void* pArg) override;
	virtual void					Free() override;
};

}