#pragma once
#include "Component.h"


// 객체에 씌워야할 충돌체를 의미한다.
// Sphere, AABB, OBB


namespace Engine
{

	class Bounding;

	class ENGINE_API Collider final : public Component
	{
	public:
		enum COLLIDER_TYPE {TYPE_SPHERE, TYPE_AABB, TYPE_OBB, TYPE_END};

	public:
		Collider(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Collider(const Collider& Prototype);

	public:
		virtual HRESULT									InitializePrototype(COLLIDER_TYPE eType);
		virtual HRESULT									Initialize(void* pArg) override;
		virtual void									Update(_fmatrix WorldMatrix);

#ifdef _DEBUG

		virtual HRESULT									Render() override;
		virtual HRESULT									Render(_fvector vColor);

#endif

	public:
		_bool											Intersect(const Collider* pOtherColiider);
		_bool											Intersect(const Collider* pOtherColiider, HIT_RESULT& HitResult);
		_bool											IntersectOnlyProjectile(Collider* pProjectileColiider, HIT_RESULT& HitResult);

		// AABB <-> RAY
		_bool											Intersect(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos);

	public:
		const Bounding*									GetBounding() { return bounding.get(); };
		Bounding*										GetBoundingRaw() { return bounding.get(); };

	public:
		_bool											IsEndCollision() { return endCollision; }
		void											SetEndCollision() { endCollision = true; }

		_bool											IsActiveCol() { return activeCol; }
		void											ActiveCol() { activeCol = true; }
		void											DeActiveCol() { activeCol = false; }
		void											ResetCol() { endCollision = false; activeCol = false; }

	public:
		void											SetIsCanCol(_bool bIsCanCol) { isCanCol = bIsCanCol; }
		_bool											IsCanCol() { return isCanCol; }

	private:
		COLLIDER_TYPE									type = TYPE_END;
		unique_ptr<Bounding>							bounding;

		// 디버그용 멤버 변수
#ifdef _DEBUG
		shared_ptr<PrimitiveBatch<VertexPositionColor>>	batch;
		shared_ptr<BasicEffect>							effect;
		ComPtr<ID3D11InputLayout>						inputLayout;
#endif

	private:
		_bool											activeCol = true;;
		_bool											endCollision = false;

	private:
		_bool											isCanCol = false;

	public:
		static unique_ptr<Collider>						Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, COLLIDER_TYPE eType);
		virtual unique_ptr<Component>					Clone(void* pArg) override;
		~Collider() override;
	};

}