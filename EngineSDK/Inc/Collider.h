#pragma once

#pragma push_macro("new")
#undef new
#include "DirectXTK/PrimitiveBatch.h"
#include "DirectXTK/VertexTypes.h"
#include "DirectXTK/Effects.h"
#pragma pop_macro("new")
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
		Collider(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Collider(const Collider& Prototype);
		~Collider() override;
		static unique_ptr<Collider>						Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, COLLIDER_TYPE eType);
		virtual unique_ptr<Component>					Clone(void* pArg) override;
		virtual HRESULT									InitializePrototype(COLLIDER_TYPE eType);
		virtual HRESULT									Initialize(void* pArg) override;
		virtual void									Update(_fmatrix WorldMatrix);
#ifdef _DEBUG
		virtual HRESULT									Render() override;
		virtual HRESULT									Render(_fvector vColor);
#endif
		_bool											Intersect(const Collider* pOtherColiider);
		_bool											Intersect(const Collider* pOtherColiider, HIT_RESULT& HitResult);
		_bool											IntersectOnlyProjectile(Collider* pProjectileColiider, HIT_RESULT& HitResult);
		// AABB <-> RAY
		_bool											Intersect(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos);
		void											SetEndCollision() { endCollision = true; }
		void											ActiveCol() { activeCol = true; }
		void											DeActiveCol() { activeCol = false; }
		void											ResetCol() { endCollision = false; activeCol = false; }
		void											SetIsCanCol(_bool bIsCanCol) { isCanCol = bIsCanCol; }
		const Bounding*									GetBounding() { return bounding.get(); };
		Bounding*										GetBoundingRaw() { return bounding.get(); };
		_bool											IsEndCollision() { return endCollision; }
		_bool											IsActive() { return activeCol; }
		_bool											IsCanCol() { return isCanCol; }

	private:
		COLLIDER_TYPE									type = TYPE_END;
		unique_ptr<Bounding>							bounding;
#ifdef _DEBUG
		// 디버그용 멤버 변수
		shared_ptr<PrimitiveBatch<VertexPositionColor>>	batch;
		shared_ptr<BasicEffect>							effect;
		ComPtr<ID3D11InputLayout>						inputLayout;
#endif
		_bool											activeCol = true;;
		_bool											endCollision = false;
		_bool											isCanCol = false;
	};

}
