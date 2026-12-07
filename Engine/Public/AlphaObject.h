#pragma once
#include "GameObject.h"

namespace Engine
{

	class ENGINE_API AlphaObject abstract : public GameObject
	{
	public:
		AlphaObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		AlphaObject(const AlphaObject& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	protected:
		void							ComputeViewZ();

	public:
		_float							GetViewZ() const { return viewZ; }

	protected:
		_float							viewZ = 0.f;

	public:
		virtual shared_ptr<GameObject>	Clone(void* pArg) = 0;
		~AlphaObject() override;
	};

}