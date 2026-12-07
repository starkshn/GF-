#pragma once
#include "VIBuffer.h"

namespace Engine
{

	class ENGINE_API VIBufferTempWater final : public VIBuffer
	{
	public:
		VIBufferTempWater(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferTempWater(const VIBufferTempWater& Prototype);

	public:
		virtual HRESULT							InitializePrototype() override;
		virtual HRESULT							Initialize(void* pArg) override;

	public:
		HRESULT									ResetVtxCnt(_int iCntX, _int iCntZ);
		void									UpdateYPos(_float fDT, _float fSP);

	private:
		_uint									cntX, cntZ;
		_bool									up = true;

	public:
		static unique_ptr<VIBufferTempWater>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual unique_ptr<Component>			Clone(void* pArg) override;
		~VIBufferTempWater() override;
	};

}